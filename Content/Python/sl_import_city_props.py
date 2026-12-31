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


def create(archive, model, folder, temp, dest, inputs=None):
    lib = u.EditorAssetLibrary
    tools = u.AssetToolsHelpers.get_asset_tools()
    if inputs is None:
        inputs = list(sources(model, folder))
    decal = model.startswith("Paint_")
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
            out.write(archive[source] if isinstance(archive, dict) else archive.read(source))
        items[channel] = import_one(tools, file, key, channel)

    mesh = items.pop("", None)
    slots = mesh.get_editor_property("static_materials") if mesh else []
    if not decal and not slots:
        raise RuntimeError("No material slots " + model)
    material = tools.create_asset(name, ROOT, u.Material, u.MaterialFactoryNew())
    if not material or material.get_path_name() != ROOT + "/" + name + "." + name:
        raise RuntimeError(name)
    if decal:
        props(material, material_domain=u.MaterialDomain.MD_DEFERRED_DECAL,
              blend_mode=u.BlendMode.BLEND_TRANSLUCENT)
        props(items["NORMAL"], flip_green_channel=True)
        # Keep aspect on the physical projector. Power-of-two GPU storage enables mip streaming.
        mode = getattr(getattr(u, "TexturePowerOfTwoSetting", None), "STRETCH_TO_POWER_OF_TWO", None)
        if mode is not None:
            for tex in items.values():
                props(tex, power_of_two_mode=mode)
    edit = u.MaterialEditingLibrary
    sampler = u.MaterialSamplerType
    for i, (channel, texture) in enumerate(items.items()):
        sample = edit.create_material_expression(material, u.MaterialExpressionTextureSample, -420, i * 256)
        mode = sampler.SAMPLERTYPE_COLOR if channel == "BASE_COLOR" else (
            sampler.SAMPLERTYPE_NORMAL if channel == "NORMAL" else sampler.SAMPLERTYPE_MASKS)
        props(sample, texture=texture, sampler_type=mode)
        output = "" if channel in ("BASE_COLOR", "NORMAL") else "R"
        if model.startswith("Paint_Site_Tap_") and channel == "ROUGHNESS":
            # The HDRP mask packs smoothness into alpha. Unreal expects roughness.
            inverse = edit.create_material_expression(material, u.MaterialExpressionOneMinus, -158, i * 256)
            if not edit.connect_material_expressions(sample, "A", inverse, ""):
                raise RuntimeError("Missing smoothness channel")
            sample, output = inverse, ""
        if not edit.connect_material_property(sample, output, getattr(u.MaterialProperty, "MP_" + channel)):
            raise RuntimeError("Cannot connect " + channel)
        if decal and channel == "BASE_COLOR":
            output_node, pin = sample, "A"
            if model.startswith("Paint_Site_"):
                amount = edit.create_material_expression(material, u.MaterialExpressionScalarParameter, -390, -205)
                props(amount, parameter_name="PatinaAmount", default_value=1.0)
                mix = edit.create_material_expression(material, u.MaterialExpressionMultiply, -135, -115)
                if not (edit.connect_material_expressions(sample, "A", mix, "A") and
                        edit.connect_material_expressions(amount, "", mix, "B")):
                    raise RuntimeError("Cannot wire patina strength")
                output_node, pin = mix, ""
            if not edit.connect_material_property(output_node, pin, u.MaterialProperty.MP_OPACITY):
                raise RuntimeError("Cannot connect decal opacity")
    # Repeated street furniture uses SLReitProps' instanced draw path. Enable
    # that permutation on creation, before cook freezes the material usage.
    if mesh and (model.startswith("Wooden_Pallet_") or model in
                 ("Bench", "Bike_Rack", "Bus_Stop_Sign", "Suitcase", "RecyclingStation", "BrokenBollard")):
        props(material, used_with_instanced_static_meshes=True)
    edit.recompile_material(material)
    for i in range(len(slots)):
        mesh.set_material(i, material)
    for obj in [*items.values(), material] + ([mesh] if mesh else []):
        if not lib.save_loaded_asset(obj, False):
            raise RuntimeError("Cannot save " + obj.get_name())
    u.log("SL_PROPS ready " + material.get_name())
    return True


# Only import assets from the original local Fab archives. The generated
# packages remain under /Game/Seekerland and never go into the source archive.
def extra_packs():
    marker = "Broken_Cement_Bollard_sdhxp_Mid"
    maps = [("BASE_COLOR", "BaseColor"), ("NORMAL", "Normal"), ("ROUGHNESS", "Roughness")]
    bollard = [("SM_BrokenBollard", marker + ".fbx", "")]
    for channel, suffix in maps + [("AMBIENT_OCCLUSION", "AO")]:
        bollard.append(("T_BrokenBollard_" + suffix, marker + "_2K_" + suffix + ".jpg", channel))
    yield ("broken_cement_bollard_sdhxp_mid.zip",
           "4d3f450d72c15bd0d795f94ff863830bc3b4d945c628953d978d4f9f9fcd69c3", {"BrokenBollard": bollard})
    rail = {}
    for source in ("Railway_Suitcase", "Waiting_RecyclingStation", "Waiting_SecurityBin"):
        model = source.split("_")[-1]
        stem = "SM_SW_" + source + "_clean"
        base = "FreeSubwayStationProps-fbx/"
        rail[model] = [("SM_" + model, base + "fbx/" + stem + ".fbx", "")]
        for channel, suffix in maps + [("METALLIC", "Metallic")]:
            filename = "T_" + stem + "_" + suffix + (".png" if channel == "NORMAL" or (model == "SecurityBin" and channel == "BASE_COLOR") else ".jpg")
            rail[model].append(("T_" + model + "_" + suffix, base + "textures/" + filename, channel))
    yield ("freesubwaystationprops_fbx.zip",
           "b5d924b39340a21e37426b1e00474ecbe0c485039c10b303aa03c7858fb8a2be", rail)
    paint = {}
    for art in ("BuffedOver_02", "Drips_03", "PieceWide_01", "ScratchTag_02",
                "TagCluster_03", "Throwup_01", "Marker_02", "StencilFigure_01"):
        model = "Paint_" + art
        stem = "Textures/Wall/Decal_Wall_Graffiti" + art
        paint[model] = [("T_" + model + "_" + suffix, stem + "_" + suffix + ".png", channel)
                        for channel, suffix in maps]
    yield ("citydecalpack_v20_vol_graffiti.zip",
           "fe6fee1f6ffab0bbe5eeb0d02e17a63da0a5b0fb80b0921784abd272c6823c9d", paint)
    # Only the specified PNGs from the Fab archive are read. No scripts or project files.
    wear = {}
    for group, keys in (
            ("Wall", ("WaterStain_01", "WaterStain_02", "WaterStain_03", "PlasterPeelBrickM_01",
                      "PlasterPeelBrickM_02", "FlyerTearTabs_01", "PosterTorn_01", "PosterTorn_03")),
            ("Utility", ("ManholeRound_01", "ManholeRound_02", "ManholeRound_03")),
            ("Asphalt", ("Pothole_02",))):
        for key in keys:
            model = "Paint_Site_" + key
            stem = "Textures/" + group + "/Decal_" + group + "_" + key
            wear[model] = [("T_" + model + "_" + suffix, stem + "_" + suffix + ".png", channel)
                           for channel, suffix in maps]
    yield ("citydecalpack_v20_fab_freesampler.zip",
           "788bbe1321dfa271a98e0bc172c8d843bd296f27e7a4ac8dba77b3ad5c2a82c7", wear)


def surface_pngs(path):
    """Read the nine known texture streams from the local Free Surface Decals pack."""
    import hashlib
    import io
    import tarfile
    if not path.is_file() or path.is_symlink() or path.stat().st_size != 2074986:
        return {}
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != "8eaf06caaf5c11eb992950db1d4b6e189774f858694af3e5d0e76a2b9b35e808":
        return {}
    prefix = "Assets/FreeSurfaceDecals5Pack/Textures/T_Decal_"
    allow = {prefix + key + "_" + suffix + ".png"
             for key in ("ConcreteCrack", "LeakStain", "PaintSplatter")
             for suffix in ("Albedo", "Normal", "MaskMap")}
    images = {}
    with tarfile.open(fileobj=io.BytesIO(data), mode="r:*") as package:
        members = {obj.name.lstrip("./"): obj for obj in package.getmembers() if obj.isfile()}
        for name, entry in members.items():
            if not name.endswith("/pathname") or entry.size > 256:
                continue
            source = package.extractfile(entry).read().decode("utf8").strip()
            if source not in allow:
                continue
            obj = members[name.rsplit("/", 1)[0] + "/asset"]
            image = package.extractfile(obj).read(5 * 1024 * 1024)
            signature = b"\x89PNG\r\n\x1a\n\x00\x00\x00\rIHDR\x00\x00\x04\x00\x00\x00\x04\x00\x08"
            colour = 2 if source.endswith("_Normal.png") else 6
            if len(image) != obj.size or not image.startswith(signature + bytes([colour])):
                raise ValueError("Unexpected surface PNG")
            images[source[len(prefix):]] = image
    if len(images) != len(allow):
        raise ValueError("Incomplete surfaces")
    return images


def run_surfaces(dest):
    images = surface_pngs(Path.home() / "Downloads" / "freesurfacedecals5pack.unitypackage")
    if not images:
        return
    with tempfile.TemporaryDirectory(prefix="sl_surfaces_") as temp:
        for motif in ("ConcreteCrack", "LeakStain", "PaintSplatter"):
            model = "Paint_Site_Tap_" + motif
            inputs = [("T_" + model + "_" + suffix, motif + "_" + suffix + ".png", channel)
                      for channel, suffix in (("BASE_COLOR", "Albedo"), ("NORMAL", "Normal"),
                                              ("ROUGHNESS", "MaskMap"))]
            try:
                create(images, model, None, Path(temp), dest, inputs)
            except Exception as exc:
                u.log_warning("SL_PROPS skipped " + model + " " + str(exc))


def run_extras():
    root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve()
    dest = root / "Content" / "Seekerland" / "CityProps"
    if Path(__file__).resolve().parent != root / "Content" / "Python" or dest.resolve() != dest:
        raise RuntimeError("Unexpected project location")
    try:
        run_surfaces(dest)
    except Exception as exc:
        u.log_warning("SL_PROPS skipped optional surfaces " + str(exc))
    for filename, expected, models in extra_packs():
        file = Path.home() / "Downloads" / filename
        if not file.is_file() or file.is_symlink():
            continue
        with file.open("rb") as stream:
            h = hashlib.sha256()
            for block in iter(lambda: stream.read(1048576), b""):
                h.update(block)
            if h.hexdigest() != expected:
                u.log_warning("SL_PROPS unrecognised version " + filename)
                continue
            stream.seek(0)
            with zipfile.ZipFile(stream) as archive, tempfile.TemporaryDirectory(prefix="sl_fab_") as temp:
                for model, inputs in models.items():
                    try:
                        create(archive, model, None, Path(temp), dest, inputs)
                    except Exception as exc:
                        u.log_warning("SL_PROPS skipped " + model + " " + str(exc))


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
