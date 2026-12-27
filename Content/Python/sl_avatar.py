"""Read-only avatar preflight for the Seekerland 5.7 editor. No gameplay proof."""
import json
import math
import unreal as u

ROOT = "/Game/Seekerland/People/"
MESH = ROOT + "SK_Resident"
BLUEPRINT = ROOT + "ABP_Resident"
GENERATED = BLUEPRINT + ".ABP_Resident_C"

# Required joints can have additional twist, spine and control bones between them.
CHAINS = [
    ("root", "pelvis", "spine_01", "neck_01", "head"),
    *[("pelvis", "thigh_" + s, "calf_" + s, "foot_" + s) for s in ("l", "r")],
    *[("spine_01", "upperarm_" + s, "lowerarm_" + s, "hand_" + s) for s in ("l", "r")],
]


def _rig(component, names, errors):
    count = component.get_num_bones()
    parent = {}
    for i in range(count):
        bone = component.get_bone_name(i)
        parent[str(bone).lower()] = str(component.get_parent_bone(bone)).lower()
    required = {joint for chain in CHAINS for joint in chain}
    if set(names) - required:
        raise ValueError("Unknown joint roles " + str(sorted(set(names) - required)))
    mapped = {k: str(names.get(k, k)).lower() for k in required}
    if len(set(mapped.values())) != len(required):
        errors.append("Each required joint must be distinct")
    for role, bone in sorted(mapped.items()):
        if bone not in parent:
            errors.append(f"Missing {role} joint ({bone})")
    for chain in CHAINS:
        for a, b in zip(chain, chain[1:]):
            upper, lower = mapped[a], mapped[b]
            if upper not in parent or lower not in parent:
                continue
            cursor = parent[lower]
            for _ in range(count):
                if cursor == upper or cursor not in parent:
                    break
                cursor = parent[cursor]
            if cursor != upper:
                errors.append(f"{lower} must descend from {upper}")
    return count


def _clips(component, skeleton, report):
    registry = u.AssetRegistryHelpers.get_asset_registry()
    opts = u.AssetRegistryDependencyOptions(
        include_hard_package_references=True, include_game_package_references=True)
    kinds = {"AnimSequence", "AnimMontage", "AnimComposite", "BlendSpace",
             "BlendSpace1D", "AimOffsetBlendSpace", "AimOffsetBlendSpace1D"}
    pending, seen = [BLUEPRINT], set()
    notes = report["warnings"]
    while pending and len(seen) < 128:
        package = pending.pop()
        if package in seen:
            continue
        seen.add(package)
        for dep in registry.get_dependencies(package, opts) or []:
            for info in registry.get_assets_by_package_name(dep) or []:
                if str(info.asset_class_path.asset_name) in kinds and str(dep) not in seen:
                    pending.append(str(dep))
        if package == BLUEPRINT:
            continue
        clip = u.EditorAssetLibrary.load_asset(package)
        if not isinstance(clip, u.AnimationAsset):
            notes.append("Could not load animation " + package)
            continue
        if clip.get_editor_property("skeleton") != skeleton:
            notes.append("Review retargeting of " + package)
            continue
        if not isinstance(clip, u.AnimSequenceBase):
            continue
        length = clip.get_editor_property("sequence_length")
        if not math.isfinite(length) or length <= 0:
            report["errors"].append("Empty animation " + package)
            continue
        report["clips"].append(package)
        if not hasattr(u, "AnimationLibrary"):
            continue
        for event in u.AnimationLibrary.get_animation_notify_events(clip):
            step = event.get_editor_property("notify")
            if not isinstance(step, u.SLFootstepNotify):
                continue
            socket = step.get_editor_property("socket")
            bank = step.get_editor_property("bank")
            if not component.does_socket_exist(socket):
                notes.append(f"Missing step socket {socket} on {package}")
            elif not bank or not any(t.get_editor_property("clip")
                                     for t in bank.get_editor_property("takes")):
                notes.append("Empty step bank in " + package)
            else:
                report["bound_step_notifies"] += 1
    if pending:
        notes.append("Animation dependency scan capped at 128 packages")
    if not report["clips"]:
        notes.append("No matching hard-referenced animation sequences found. Inspect dynamic providers.")
    if not report["bound_step_notifies"]:
        notes.append("No bound SL Footstep notify found in the inspected clips")


def validate(names=None):
    report = {"errors": [], "warnings": [], "clips": [], "bound_step_notifies": 0}
    errors, notes = report["errors"], report["warnings"]
    assets = u.EditorAssetLibrary
    mesh = assets.load_asset(MESH) if assets.does_asset_exist(MESH) else None
    bp = assets.load_asset(BLUEPRINT) if assets.does_asset_exist(BLUEPRINT) else None
    if not isinstance(mesh, u.SkeletalMesh) or mesh.get_path_name() != MESH + ".SK_Resident":
        errors.append("Expected a skeletal mesh at " + MESH)
    if not isinstance(bp, u.AnimBlueprint) or bp.get_path_name() != BLUEPRINT + ".ABP_Resident":
        errors.append("Expected an animation Blueprint at " + BLUEPRINT)
    if errors:
        return report

    skeleton = mesh.get_editor_property("skeleton")
    if not skeleton or bp.get_editor_property("target_skeleton") != skeleton:
        errors.append("Use an AnimBP targeting the exact resident skeleton")
    cls = bp.generated_class()
    if (not cls or cls.get_path_name() != GENERATED
            or not isinstance(u.get_default_object(cls), u.AnimInstance)):
        errors.append("Compile and save the resident AnimBP to generate " + GENERATED)

    bounds = mesh.get_imported_bounds()
    height = 2.0 * bounds.box_extent.z
    base = bounds.origin.z - bounds.box_extent.z
    report.update(height_cm=round(height, 2), base_cm=round(base, 2))
    if not math.isfinite(height) or not 145 <= height <= 210:
        errors.append("Check imported height against the adult test character and centimetre scale")
    if not math.isfinite(base) or abs(base) > 10:
        errors.append("Place the reference mesh origin at sole height")
    if abs(height - 180) > 10:
        notes.append("Inspect clearance against the 180 cm capsule and selfie framing")
    slots = mesh.get_editor_property("materials")
    if not slots or any(not slot.material_interface for slot in slots):
        errors.append("Resolve empty material slots")
    if hasattr(u, "SkeletalMeshEditorSubsystem"):
        report["lods"] = u.SkeletalMeshEditorSubsystem.get_lod_count(mesh)
        if report["lods"] < 1:
            errors.append("Mesh has no usable LOD")
        elif report["lods"] == 1:
            notes.append("Provide additional LODs before crowd testing")

    probe = u.SkeletalMeshComponent()
    probe.set_skeletal_mesh_asset(mesh)
    report["bones"] = _rig(probe, names or {}, errors)
    if not errors:
        _clips(probe, skeleton, report)
    return report


def check(names=None):
    result = validate(names)
    u.log("SL_AVATAR_REPORT " + json.dumps(result, sort_keys=True))
    if result["errors"]:
        raise RuntimeError("Resident structural checks failed. See SL_AVATAR_REPORT.")
    return result


if __name__ == "__main__":
    check()
