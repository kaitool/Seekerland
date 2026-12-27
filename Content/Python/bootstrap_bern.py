"""Execute via -ExecutePythonScript in a fresh editor session. Never overwrite a map."""
import sys
from pathlib import Path
import unreal as u

sys.path.insert(0, str(Path(u.Paths.project_content_dir()).resolve() / "Python"))
from sl_art import material, daylight, surfaces

MAP = "/Game/Seekerland/Generated/Bern"
STARTS = [(3200, -8400, 3480), (3400, -8000, 3490)]


def generate():
    if u.EditorAssetLibrary.does_asset_exist(MAP):
        raise RuntimeError("Map already exists. Back up and rename it in the editor before rebuilding.")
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
            u.PlayerStart, u.Vector(*xyz), u.Rotator(pitch=0, yaw=170, roll=0))
        if not spawn:
            raise RuntimeError("Cannot create player start")
        spawn.set_actor_label("Muensterplattform " + str(i+1))
    if not levels.save_current_level():
        raise RuntimeError("Cannot save Bern level")
    u.log("SL_BERN_MAP_SAVED")


if __name__ == "__main__":
    generate()
