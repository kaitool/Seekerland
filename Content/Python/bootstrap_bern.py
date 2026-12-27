"""Execute via -ExecutePythonScript in a fresh editor session. Never overwrite a map."""
import sys
from pathlib import Path
import unreal as u

if str(Path(__file__).resolve().parent) not in sys.path:
    sys.path.insert(0, str(Path(__file__).resolve().parent))
from sl_art import material, daylight, surfaces

MAP = "/Game/Seekerland/Generated/Bern"
STARTS = [(3200, -8400, 3480), (3400, -8000, 3490)]


def check_session():
    levels = u.get_editor_subsystem(u.LevelEditorSubsystem)
    saves = u.EditorLoadingAndSavingUtils
    if levels.is_in_play_in_editor() or saves.get_dirty_map_packages() or saves.get_dirty_content_packages():
        raise RuntimeError("Stop Play and save your work before creating Bern.")
    project = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve()
    if project != Path(__file__).resolve().parents[2] or not (project / "Seekerland.uproject").is_file():
        raise RuntimeError("Open the Seekerland project containing this script.")
    target = project / "Content/Seekerland/Generated/Bern.umap"
    if target.resolve() != target or target.exists() or target.with_suffix(".receipt").exists():
        raise RuntimeError("Inspect the existing Bern map and receipt before rebuilding.")
    if u.EditorAssetLibrary.does_asset_exist(MAP):
        raise RuntimeError("Map already exists. Back up and rename it in the editor before rebuilding.")
    return target


def generate():
    target = check_session()
    levels = u.get_editor_subsystem(u.LevelEditorSubsystem)
    actors = u.get_editor_subsystem(u.EditorActorSubsystem)
    material("M_BernSandstone", False)
    material("M_BernSetts", True)
    surfaces()
    if not levels.new_level(MAP):
        raise RuntimeError("Cannot create Bern level")
    daylight()
    for i, xyz in enumerate(STARTS):
        spawn = actors.spawn_actor_from_class(
            u.PlayerStart, u.Vector(*xyz), u.Rotator(pitch=0, yaw=-100, roll=0))
        if not spawn:
            raise RuntimeError("Cannot create player start")
        spawn.set_actor_label("Muensterplattform " + str(i+1))
    if not levels.save_current_level() or not target.is_file():
        raise RuntimeError("Cannot save Bern level")
    with target.with_suffix(".receipt").open("x", encoding="ascii") as receipt:
        receipt.write("SL_BERN_MAP_SAVED\n")
    u.log("SL_BERN_MAP_SAVED")


if __name__ == "__main__":
    generate()
