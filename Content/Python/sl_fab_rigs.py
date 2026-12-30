"""Read-only Seekerland cycling pose check for UE 5.9's PythonScript commandlet.

The reference comes from the installed Fab Control Rig. The source skeleton is
the one that drives Seekerland before MetaHuman retargeting. Nothing is baked,
keyed, recompiled or saved in Content. Each run writes a new JSON worksheet
under Saved/Seekerland/RigChecks. Values are in centimetres in each rig's own
global space, with the pelvis fixed at its reference position.

This tests two-bone reach on the reference pose. It cannot check the animated
base pose, retargeted fingers, vehicle alignment or collisions in gameplay.
"""
import datetime
import json
import math
from pathlib import Path

RIDER = "/Game/Characters/UEFN_Mannequin/Meshes/SKM_UEFN_Mannequin"
SAMPLE = "/Game/ControlRig/Characters/Mannequins/Rigs/CR_Mannequin_Body"
SIDES = (("l", 1.), ("r", -1.))
BONES = ("pelvis", "spine_01", "spine_03") + tuple(
    joint + "_" + side for side, _ in SIDES
    for joint in ("thigh", "calf", "foot", "upperarm", "lowerarm", "hand")
)


def _tuple(v):
    return v.x, v.y, v.z


def _add(a, b):
    return tuple(x + y for x, y in zip(a, b))


def _sub(a, b):
    return tuple(x - y for x, y in zip(a, b))


def _mul(v, k):
    return tuple(x * k for x in v)


def _unit(v):
    length = math.hypot(*v)
    if not math.isfinite(length) or length < 1e-6:
        raise ValueError("Invalid reference axis or pole direction")
    return _mul(v, 1. / length)


def _rotate(point, pivot, axis, radians):
    # X, then Y, then Z rotations in the same order as the runtime quaternions.
    a = list(_sub(point, pivot))
    i, j = (axis + 1) % 3, (axis + 2) % 3
    c, s = math.cos(radians), math.sin(radians)
    a[i], a[j] = a[i]*c - a[j]*s, a[i]*s + a[j]*c
    return _add(pivot, a)


def _solve(base, target, pole, upper, lower):
    # USLStrokeMesh::FinalizeBoneTransform in SLRunner.cpp. Keep the same
    # 1 mm limit on extension and flexion. Report any unreachable target.
    if min(upper, lower) < 1.:
        raise ValueError("Invalid limb lengths in reference pose")
    direction = _unit(_sub(target, base))
    distance = math.dist(base, target)
    reach = min(upper + lower - .1, max(abs(upper - lower) + .1, distance))
    along = (reach*reach + upper*upper - lower*lower) / (2. * reach)
    projection = sum(x*y for x, y in zip(direction, pole))
    bend = _unit(_sub(pole, _mul(direction, projection)))
    offset = math.sqrt(max(0., upper*upper - along*along))
    joint = _add(base, _add(_mul(direction, along), _mul(bend, offset)))
    return joint, _add(base, _mul(direction, reach)), abs(distance - reach)


def cycle(reference, pedal_load=.66, bank_degrees=0., steps=24, source_frame=False):
    """Return editable target positions and solved joints for one closed cycle."""
    if not 0 <= pedal_load <= 1 or steps < 4 or steps % 4:
        raise ValueError("Use a 0..1 load and a positive multiple of four steps")
    # Work in the source +Y-forward frame even on a differently oriented rig.
    pelvis = reference["pelvis"]
    delta = _sub(reference["thigh_l"], reference["thigh_r"])
    c, s, _ = _unit((delta[0], delta[1], 0.))
    if source_frame:  # Never hide swapped left and right on the actual source.
        c, s = 1., 0.

    def global_cm(local):
        x, y, z = local
        return tuple(round(v, 4) for v in _add(pelvis, (x*c-y*s, x*s+y*c, z)))

    rest = {}
    for name in BONES:
        x, y, z = _sub(reference[name], pelvis)
        rest[name] = (x*c+y*s, y*c-x*s, z)

    frames, worst, extension = [], {}, {}
    for index in range(steps + 1):
        phase = 2. * math.pi * index / steps
        twist = pedal_load * math.sin(phase + .43)
        drive = pedal_load * (.064 + .017 * math.cos(2. * phase))
        roll = math.radians(bank_degrees) * .22 + .047 * twist

        def lean(point):
            p = _rotate(point, rest["spine_01"], 0, -.52 - drive)
            return _rotate(p, rest["spine_01"], 1, roll)

        spine = lean(rest["spine_03"])
        joints, goals, errors = {}, {}, {}
        for side, sign in SIDES:
            t = phase + (0. if side == "l" else math.pi)
            boot = (12.*sign, 9. + 16.*math.sin(t), -62. + 16.*math.cos(t))
            grip = (24.*sign, 49., 9.)
            for chain, goal, pole in (
                (("thigh", "calf", "foot"), boot, (.09*sign, 1., .33)),
                (("upperarm", "lowerarm", "hand"), grip, (.42*sign, -.36, -1.))
            ):
                a, b, end = (bone + "_" + side for bone in chain)
                base = rest[a]
                if chain[0] == "upperarm":
                    base = _rotate(lean(base), spine, 2, .054 * twist)
                upper, lower = math.dist(rest[a], rest[b]), math.dist(rest[b], rest[end])
                middle, actual, error = _solve(base, goal, pole, upper, lower)
                margin = upper + lower - .1 - math.dist(base, goal)
                if end not in extension or margin < extension[end]["reserve_cm"]:
                    extension[end] = dict(reserve_cm=round(margin, 4), phase_degrees=360.*index/steps)
                joints.update({a: global_cm(base), b: global_cm(middle), end: global_cm(actual)})
                goals[end] = global_cm(goal)
                errors[end] = round(error, 4)
                worst[end] = max(errors[end], worst.get(end, 0.))
        frames.append(dict(phase_degrees=360.*index/steps, target_cm=goals,
                           solved_cm=joints, clamp_cm=errors))
    return dict(pedal_load=pedal_load, bank_degrees=bank_degrees, peak_clamp_cm=worst,
                closest_to_extension=extension, frames=frames)


def _control_rig(u, asset):
    # 5.9 supports Blueprint and Blueprint-independent control rig assets.
    library = getattr(u, "ControlRigBlueprintLibrary", None)
    hierarchy = library.get_hierarchy(asset) if library else asset.get_editor_property("hierarchy")
    if not hierarchy:
        raise ValueError("Control Rig hierarchy unavailable for " + asset.get_path_name())
    keys = hierarchy.get_all_keys(True)
    bones = {str(k.name).lower(): k for k in keys if k.type == u.RigElementType.BONE}
    controls = {str(k.name).lower(): k for k in keys if k.type == u.RigElementType.CONTROL}
    missing = sorted(set(BONES) - bones.keys())
    handles = {f"{part}_{side}_ik_ctrl" for part in ("foot", "hand") for side, _ in SIDES}
    missing_controls = sorted(handles - controls.keys())
    if missing or missing_controls:
        raise ValueError(f"Incomplete Control Rig, missing bones {missing}, controls {missing_controls}")

    def position(key):
        return _tuple(hierarchy.get_global_transform(key, True).translation)

    return ({n: position(bones[n]) for n in BONES},
            {n: position(controls[n]) for n in sorted(handles)})


def _rider(u, asset):
    probe = u.SkeletalMeshComponent()
    probe.set_skeletal_mesh_asset(asset)
    ids = {str(probe.get_bone_name(i)).lower(): i for i in range(probe.get_num_bones())}
    missing = sorted(set(BONES) - ids.keys())
    if missing:
        raise ValueError(f"Missing source bones {missing}")
    result = {}
    for name in BONES:
        i = ids[name]
        point = probe.get_ref_pose_transform(i).translation
        parent = str(probe.get_parent_bone(probe.get_bone_name(i))).lower()
        while parent in ids:
            i = ids[parent]
            point = probe.get_ref_pose_transform(i).transform_location(point)
            parent = str(probe.get_parent_bone(probe.get_bone_name(i))).lower()
        result[name] = _tuple(point)
    return result


def run(sample=SAMPLE):
    """Use a Fab rig by package path, or check another rig explicitly in the editor."""
    import unreal as u
    project = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir()))
    # A Python commandlet may run before the asynchronous asset registry scan.
    # Check the optional package on disk, then ask UE to load only this object.
    if not sample.startswith("/Game/") or ".." in sample:
        raise ValueError("Expected a /Game/... Control Rig package path")
    if not (project / "Content" / (sample[6:] + ".uasset")).is_file():
        u.log_warning("SL_RIG_SKIPPED optional Control Rig missing " + sample)
        return None
    rig = u.load_asset(sample)
    mesh = u.load_asset(RIDER)
    if not rig or not isinstance(mesh, u.SkeletalMesh):
        raise RuntimeError("Cannot load " + sample + " and " + RIDER)
    reference, controls = _control_rig(u, rig)
    rider = _rider(u, mesh)
    report = {
        "units": "cm, rig-global positions at fixed reference pelvis, before MetaHuman retargeting",
        "reference_controls_cm": controls,
        "guide": "IK handle translations use the initial control-to-bone offset at fixed orientation.",
        "source": "USLStrokeMesh::FinalizeBoneTransform, TravelPose=1, Blend=1",
    }
    summary = {}
    for role, path, pose in (("sample", sample, reference), ("rider", RIDER, rider)):
        # Two steady loads from SLRide.inl. The crank is periodic, frame 24
        # repeats frame 0 so either range can serve as a closed editing guide.
        checks = {key: cycle(pose, load, source_frame=(role == "rider"))
                  for key, load in (("pedal", .66), ("sprint", 1.))}
        if role == "sample":
            for check in checks.values():
                for frame in check["frames"]:
                    # This is a global handle guide, not a local Sequencer channel.
                    frame["ik_guide_cm"] = {
                        key: tuple(round(v, 4) for v in _add(controls[key], _sub(goal, pose[bone])))
                        for bone, goal in frame["target_cm"].items()
                        for key in (bone + "_ik_ctrl",)
                    }
        report[role] = dict(asset=path, reference_cm=pose, cycles=checks)
        summary[role] = {key: data["peak_clamp_cm"] for key, data in checks.items()}

    folder = project / "Saved" / "Seekerland" / "RigChecks"
    folder.mkdir(parents=True, exist_ok=True)
    stamp = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%S%fZ")
    dest = folder / ("Cycle-" + stamp + ".json")
    text = json.dumps(report, allow_nan=False, indent=2)
    with dest.open("x", encoding="utf-8") as output:
        output.write(text + "\n")
    u.log("SL_RIG_CHECK " + json.dumps(dict(file=str(dest), sample=sample, controls=len(controls),
                                           peak_clamp_cm=summary)))
    return report


if __name__ == "__main__":
    run()
