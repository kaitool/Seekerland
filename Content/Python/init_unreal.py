"""Opt-in local Bern inspection. An ordinary editor launch does no generation."""
from pathlib import Path
import sys


def requested(root, command_line):
    request = root / "Saved/PlayBern"
    if any(flag in command_line.lower() for flag in
           ("-run=", "-game", "-server", "-unattended", "-executepythonscript", "-nullrhi", "-execcmds")):
        return False
    return (request.is_dir() and request.resolve() == request and not any(p.name != ".DS_Store" for p in request.iterdir())
            and (root / "Seekerland.uproject").is_file())


def timing(intervals):
    """Wall clock between editor ticker calls. Includes editor scheduling and background stalls."""
    if len(intervals) != 120 or min(intervals) <= 0:
        raise ValueError("Expected 120 positive editor tick intervals")
    values = sorted(intervals)
    return {"intervals": len(values), "elapsed_s": round(sum(values), 3),
            "ticks_s": round(len(values)/sum(values), 2),
            "median_ms": round(500*(values[59]+values[60]), 2),
            "p95_ms": round(1000*values[113], 2),
            "p99_ms": round(1000*values[118], 2),
            "max_ms": round(1000*values[119], 2)}


def arm():
    import unreal as u
    root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve()
    if not u.is_editor() or not requested(root, u.SystemLibrary.get_command_line()):
        return

    from time import monotonic
    import traceback
    deadline = monotonic() + 120
    levels = u.get_editor_subsystem(u.LevelEditorSubsystem)
    editor = u.get_editor_subsystem(u.UnrealEditorSubsystem)
    saves = u.EditorLoadingAndSavingUtils
    report = root / "Saved/PlayBern/inspection.txt"

    def check_view(dt):
        try:
            world = editor.get_game_world()
            if not world or not levels.is_in_play_in_editor():
                return False
            pawn = u.GameplayStatics.get_player_pawn(world, 0)
            if not pawn or pawn.get_class().get_name() != "SLRunner":
                raise RuntimeError("No possessed Seekerland runner")
            u.SystemLibrary.execute_console_command(world, "Shot filename=BernSurvey")
            actors = u.GameplayStatics.get_all_actors_of_class(world, u.Actor)
            cells = [a.get_component_by_class(u.ProceduralMeshComponent) for a in actors]
            cells = [c for c in cells if c]
            starts = [a for a in actors if isinstance(a, u.PlayerStart)]
            pos = pawn.get_actor_location()
            yaw = u.GameplayStatics.get_player_controller(world, 0).get_control_rotation().yaw
            status = (f"cells={len(cells)} starts={len(starts)} pawn={pawn.get_class().get_name()} "
                      f"x={pos.x:.1f} y={pos.y:.1f} z={pos.z:.1f} yaw={yaw:.1f}")
            with report.open("a", encoding="utf8") as out:
                out.write(status + "\n")
            u.log("SL_BERN_VIEW " + status)
            if len(cells) not in (16, 128) or len(starts) != 2 or not 3450 < pos.z < 3490:
                raise RuntimeError("Unexpected Bern geometry or spawn height")
            if not all(c.get_material(0) and c.get_num_sections() for c in cells):
                raise RuntimeError("Unassigned terrain")
            u.log("SL_BERN_INSPECTION_OK")
            samples = []
            last = None
            warmup = 20

            def profile(delta):
                nonlocal last, warmup
                if not levels.is_in_play_in_editor():
                    return False
                now = monotonic()
                if warmup > 0:
                    warmup -= 1
                    last = now
                    return True
                samples.append(now - last)
                last = now
                if len(samples) < 120:
                    return True
                import json
                result = json.dumps(timing(samples), sort_keys=True)
                with report.with_name("ticks.json").open("x", encoding="ascii") as out:
                    out.write(result + "\\n")
                u.log("SL_BERN_EDITOR_TICKS " + result)
                return False

            u.register_ticker_callback(profile)
        except Exception:
            u.log_error(traceback.format_exc())
        return False

    def setup(dt):
        try:
            if monotonic() > deadline:
                raise RuntimeError("Timed out waiting for the asset registry")
            if u.AssetRegistryHelpers.get_asset_registry().is_loading_assets():
                return True
            if not requested(root, u.SystemLibrary.get_command_line()):
                return False
            if levels.is_in_play_in_editor() or saves.get_dirty_map_packages() or saves.get_dirty_content_packages():
                raise RuntimeError("Save your changes and stop play before inspecting Bern.")
            if editor.get_editor_world().get_path_name() != "/Engine/Maps/Entry.Entry":
                raise RuntimeError("Expected an untouched Entry level")
            with report.open("x", encoding="utf8") as out:
                out.write("Requested Bern in-editor inspection\n")
            target = root / "Content/Seekerland/Generated/Bern.umap"
            if target.is_file() and target.with_suffix(".receipt").read_bytes().strip() == b"SL_BERN_MAP_SAVED":
                # Use new package names, preserving any earlier materials and authored map.
                import sl_art
                sl_art.material("M_BernSandstone")
                sl_art.material("M_BernSetts", True)
                sl_art.surfaces()
                if not levels.load_level("/Game/Seekerland/Generated/Bern"):
                    raise RuntimeError("Failed to open Bern")
            else:
                import build_bern
                if build_bern.ROOT != root:
                    raise RuntimeError("Unexpected import path")
                build_bern.run()
            if editor.get_editor_world().get_path_name() != "/Game/Seekerland/Generated/Bern.Bern":
                raise RuntimeError("No saved Bern level to inspect")
            settings = levels.get_play_settings()
            settings.set_editor_property("play_net_mode", u.PlayNetMode.PIE_STANDALONE)
            settings.set_editor_property("launch_separate_server", False)
            settings.set_editor_property("play_number_of_clients", 1)
            settings.set_editor_property("run_under_one_process", True)
            levels.editor_request_begin_play_with_settings(settings)
            # Wait in game frames. Import time can count towards an engine ticker delay.
            frames = 0

            def settle(delta):
                nonlocal frames
                if monotonic() > deadline + 90:
                    u.log_error("Timed out waiting for a stable Bern view")
                    return False
                if not levels.is_in_play_in_editor():
                    return frames == 0
                frames += 1
                return True if frames < 100 else check_view(delta)

            u.register_ticker_callback(settle)
            u.log("SL_BERN_PLAY_REQUESTED")
        except Exception:
            u.log_error(traceback.format_exc())
        return False

    u.log("SL_BERN_INSPECTION_REQUESTED")
    u.register_ticker_callback(setup, 2.0)


if "unreal" in sys.modules:
    arm()
