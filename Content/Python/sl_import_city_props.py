"""Opt-in, local-only Little Arts City Props import. Never save maps or replace packages."""
import hashlib
import os
import tempfile
import zipfile
from pathlib import Path

import unreal as u

SHA256 = "e98e949c3b810bb4e060025749f8f83aa14e42cc1ece250142600dcbbd5b9072"
ROOT = "/Game/Seekerland/CityProps"
PACK = "City_Props_Pack_Free_Sample_"
MODELS = {
    "Bench": "Bench",
    "Bike_Rack": "Bike Rack/Rusty",
    "Bus_Stop_Sign": "Bus Stop Sign",
    "Wooden_Pallet_Double_Deck": "Wooden Pallets/Double Deck Pallet",
    "Wooden_Pallet_Short_Double_Deck": "Wooden Pallets/Short Double Deck Pallet",
    "Wooden_Pallet_Single_Deck": "Wooden Pallets/Single Deck Pallet",
}


def sources(model, folder):
    yield "SM_" + model, PACK + "FBX/" + model + "_FBX.fbx", ""
    prefix = "Rusty_Bike_Rack" if model == "Bike_Rack" else folder.split("/")[-1].replace(" ", "_")
    path = PACK + "Textures/" + folder + "/1024 x 1024/" + prefix + "_1024px_"
    standard = model in ("Bench", "Bus_Stop_Sign")
    maps = {"BASE_COLOR": "Base_Color" if standard else "Albedo", "NORMAL": "Normal",
            "ROUGHNESS": "Roughness", "AMBIENT_OCCLUSION": "AO"}
    if not model.startswith("Wooden_"):
        maps["METALLIC"] = "Metallic" if standard else "Metalness"
    for channel, stem in maps.items():
        yield "T_" + model + "_" + stem, path + stem + ".png", channel


def props(obj, **values):
    for name, value in values.items():
        obj.set_editor_property(name, value)
    return obj


def import_one(tools, file, key, channel):
    task = props(u.AssetImportTask(), filename=str(file), destination_name=key,
                 destination_path=ROOT, automated=True, replace_existing=False, save=False)
    if channel:
        props(task, factory=u.TextureFactory())
    else:
        opts = props(u.FbxImportUI(), automated_import_should_detect_type=False, import_mesh=True,
                     import_as_skeletal=False, mesh_type_to_import=u.FBXImportType.FBXIT_STATIC_MESH,
                     import_animations=False, import_materials=False, import_textures=False)
        props(opts.get_editor_property("static_mesh_import_data"), combine_meshes=True,
              convert_scene_unit=True, auto_generate_collision=False, build_nanite=False)
        props(task, factory=u.FbxFactory(), options=opts)
    tools.import_asset_tasks([task])
    objects = task.get_objects()
    if len(objects) != 1 or objects[0].get_path_name() != ROOT + "/" + key + "." + key:
        raise RuntimeError("Unexpected import result for " + key)
    obj = objects[0]
    if not isinstance(obj, u.Texture2D if channel else u.StaticMesh):
        raise TypeError(key)
    if channel:
        tc = u.TextureCompressionSettings
        setting = tc.TC_DEFAULT if channel == "BASE_COLOR" else tc.TC_NORMALMAP if channel == "NORMAL" else tc.TC_MASKS
        props(obj, compression_settings=setting, srgb=channel == "BASE_COLOR")
    return obj


def create(archive, model, folder, temp, dest):
    lib = u.EditorAssetLibrary
    tools = u.AssetToolsHelpers.get_asset_tools()
    inputs = list(sources(model, folder))
    name = "M_" + model
    for key in [name] + [item[0] for item in inputs]:
        if lib.does_asset_exist(ROOT + "/" + key) or os.path.lexists(dest / (key + ".uasset")):
            u.log_warning("SL_PROPS existing package, skip " + model)
            return False

    items = {}
    for key, source, channel in inputs:
        # No archive file name is used as a destination path.
        file = temp / (key + Path(source).suffix)
        with file.open("xb") as out:
            out.write(archive.read(source))
        items[channel] = import_one(tools, file, key, channel)

    mesh = items.pop("")
    slots = mesh.get_editor_property("static_materials")
    if not slots:
        raise RuntimeError("No material slots " + model)
    material = tools.create_asset(name, ROOT, u.Material, u.MaterialFactoryNew())
    if not material or material.get_path_name() != ROOT + "/" + name + "." + name:
        raise RuntimeError(name)
    edit = u.MaterialEditingLibrary
    sampler = u.MaterialSamplerType
    for i, (channel, texture) in enumerate(items.items()):
        sample = edit.create_material_expression(material, u.MaterialExpressionTextureSample, -420, i * 256)
        mode = sampler.SAMPLERTYPE_COLOR if channel == "BASE_COLOR" else (
            sampler.SAMPLERTYPE_NORMAL if channel == "NORMAL" else sampler.SAMPLERTYPE_MASKS)
        props(sample, texture=texture, sampler_type=mode)
        output = "" if channel in ("BASE_COLOR", "NORMAL") else "R"
        if not edit.connect_material_property(sample, output, getattr(u.MaterialProperty, "MP_" + channel)):
            raise RuntimeError("Cannot connect " + channel)
    edit.recompile_material(material)
    for i in range(len(slots)):
        mesh.set_material(i, material)
    for obj in [*items.values(), material, mesh]:
        if not lib.save_loaded_asset(obj, False):
            raise RuntimeError("Cannot save " + obj.get_name())
    u.log("SL_PROPS ready " + mesh.get_name())
    return True


def run():
    if os.environ.get("SL_CITY_PROPS") != "1":
        return
    root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve()
    dest = root / "Content" / "Seekerland" / "CityProps"
    if Path(__file__).resolve().parent != root / "Content" / "Python" or dest.resolve() != dest:
        raise RuntimeError("Unexpected project location")
    file = Path.home() / "Downloads" / "city_props_pack_free_sample_fbx_with_textures.zip"
    if not file.is_file() or file.is_symlink():
        u.log_warning("SL_PROPS no local ZIP")
        return
    count = 0
    with file.open("rb") as stream:
        digest = hashlib.sha256()
        for block in iter(lambda: stream.read(1048576), b""):
            digest.update(block)
        if digest.hexdigest() != SHA256:
            u.log_warning("SL_PROPS unexpected ZIP revision, skipping")
            return
        stream.seek(0)
        with zipfile.ZipFile(stream) as archive, tempfile.TemporaryDirectory(prefix="sl_props_") as tmp:
            for model, folder in MODELS.items():
                try:
                    count += int(create(archive, model, folder, Path(tmp), dest))
                except Exception as exc:
                    u.log_warning("SL_PROPS skipped " + model + " " + str(exc))
    u.log("SL_PROPS new=%d total=%d" % (count, len(MODELS)))
