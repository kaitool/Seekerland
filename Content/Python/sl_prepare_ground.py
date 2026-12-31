"""Create missing versioned Bern materials in a fresh editor. Never save a map."""
import os
import sys
from pathlib import Path

import unreal as ue

here = Path(__file__).resolve().parent
project = Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_dir())).resolve()
if here != project / "Content" / "Python":
    raise RuntimeError("Wrong project for the Bern material")
sys.path.insert(0, str(here))
import sl_art
from sl_art import material

sl_art.refresh_surfaces()


def check_grass_source():
    """Validate the optional grass already cooked for the Bern canopy palette."""
    mesh = "/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_03_SM"
    if not ue.EditorAssetLibrary.does_asset_exist(mesh):
        ue.log_warning("SL_GRASS optional mesh absent, retaining ground shading")
        return
    source = ue.EditorAssetLibrary.load_asset(mesh)
    if not isinstance(source, ue.StaticMesh):
        raise RuntimeError("Unexpected grass mesh type " + mesh)
    bounds = source.get_bounding_box()
    span = bounds.max - bounds.min
    if min(span.x, span.y, span.z) < .1:
        raise RuntimeError("Invalid grass bounds " + mesh)
    ue.log("SL_GRASS source={} lods={} height_cm={:.1f}".format(
        source.get_name(), source.get_num_lods(), span.z))


check_grass_source()

terrain = material("M_BernUfer", family="commons")
if terrain.get_name() != "M_BernUfer_V3":
    raise RuntimeError("Unexpected Bern material")
tram = material("M_BernTramlack", family="tram")
if tram.get_name() != "M_BernTramlack_V4":
    raise RuntimeError("Unexpected tram paint")
paint = material("M_BernMarkierung", family="stripe")
if paint.get_name() != "M_BernMarkierung_V4":
    raise RuntimeError("Unexpected traffic marking")
road = material("M_BernFahrbahn", family="carriage")
if road.get_name() != "M_BernFahrbahn_V3":
    raise RuntimeError("Unexpected road finish")
footway = material("M_BernTrottoir", family="footway")
if footway.get_name() != "M_BernTrottoir_V4":
    raise RuntimeError("Unexpected footway finish")
paving = material("M_BernGassen", family="gasse")
if paving.get_name() != "M_BernGassen_V5":
    raise RuntimeError("Unexpected cobblestone finish")
basin = material("M_BernBecken", family="basin")
if basin.get_name() != "M_BernBecken_V3":
    raise RuntimeError("Unexpected pool material")
wall = material("M_BernHaustein", family="facade")
if wall.get_name() != "M_BernHaustein_V3":
    raise RuntimeError("Unexpected wall finish")
windows = material("M_BernFenstertiefe", family="interior")
if windows.get_name() != "M_BernFenstertiefe_V4":
    raise RuntimeError("Unexpected window finish")
bell = material("M_BernGaskessel", family="gasbell")
if bell.get_name() != "M_BernGaskessel_V3":
    raise RuntimeError("Unexpected Gaskessel finish")
for finish, kind in [("Aare","aare"), ("Vorplatz","forecourt"), ("Hallenboden","hallfloor")]:
    surface = material("M_Bern" + finish, family=kind)
    if surface.get_name() != "M_Bern" + finish + ("_V5" if kind=="aare" else "_V4"):
        raise RuntimeError("Missing material " + finish)
if os.environ.get("SL_CITY_PROPS") == "1":
    try:
        import sl_import_city_props
        sl_import_city_props.run_extras()
        sl_import_city_props.run()
    except Exception as problem:
        ue.log_warning("SL_CITY_SKIP " + str(problem))
ue.log("SL_UFER_READY")
