"""Create one new terrain material in a fresh editor. Never save a map."""
import sys
from pathlib import Path

import unreal as ue

here = Path(__file__).resolve().parent
project = Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_dir())).resolve()
if here != project / "Content" / "Python":
    raise RuntimeError("Wrong project for the Bern material")
sys.path.insert(0, str(here))
from sl_art import material

terrain = material("M_BernUfer", family="commons")
if terrain.get_name() != "M_BernUfer_V3":
    raise RuntimeError("Unexpected Bern material")
ue.log("SL_UFER_READY")
