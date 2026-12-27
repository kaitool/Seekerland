"""Validate local recorded footsteps with CPython or import them inside UE 5.9."""
from hashlib import sha256
import json
from pathlib import Path
import re
import wave

ROOT = "/Game/Seekerland/Audio/Steps"
TAG = "SeekerlandSource"


def validate(manifest):
    source = Path(manifest).resolve(strict=True)
    data = json.loads(source.read_text(encoding="utf-8"))
    if not isinstance(data, dict) or set(data) != {"bank", "takes"}:
        raise ValueError("Expected bank and takes")
    bank = data["bank"]
    if not isinstance(bank, str) or not re.fullmatch(r"DA_Steps_[A-Za-z0-9_]{1,48}", bank):
        raise ValueError("Invalid bank name")
    rows = data["takes"]
    if not isinstance(rows, list) or not 1 <= len(rows) <= 64:
        raise ValueError("Provide 1 to 64 original or licensed takes")
    keys = {"file", "surface", "creator", "source", "license", "credit",
            "rights_confirmed", "sha256"}
    names, hashes = set(), set()
    for index, row in enumerate(rows):
        if not isinstance(row, dict) or set(row) != keys:
            raise ValueError(f"Invalid metadata at take {index}")
        name = row["file"]
        if not isinstance(name, str) or not re.fullmatch(r"SW_[A-Za-z0-9_]{1,55}\.wav", name):
            raise ValueError("Use SW_Name.wav next to the manifest")
        if row["rights_confirmed"] is not True:
            raise ValueError("Review rights for " + name)
        for field in ("creator", "source", "license", "credit"):
            if not isinstance(row[field], str) or not row[field].strip():
                raise ValueError(f"Missing {field} for {name}")
        surface = row["surface"]
        if type(surface) is not int or not 0 <= surface <= 62:
            raise ValueError("Invalid physical surface index")
        path = source.parent / name
        if path.is_symlink() or not path.is_file() or path.stat().st_size > 512000:
            raise ValueError("Expected a local unlinked WAV up to 512000 bytes")
        digest = sha256(path.read_bytes()).hexdigest()
        if digest != row["sha256"]:
            raise ValueError("Source digest mismatch for " + name)
        if name.casefold() in names or digest in hashes:
            raise ValueError("Duplicate recording or name")
        names.add(name.casefold())
        hashes.add(digest)
        with wave.open(str(path), "rb") as wav:
            n = wav.getnframes()
            if (wav.getnchannels() != 1 or wav.getsampwidth() != 2
                    or wav.getframerate() != 48000 or wav.getcomptype() != "NONE"
                    or not 1440 <= n <= 96000):
                raise ValueError("Use mono 48 kHz 16-bit PCM, 30 ms to 2 s")
            raw = wav.readframes(n)
            if len(raw) != 2*n or not any(raw):
                raise ValueError("Truncated or silent recording")
    return data


def _record(value):
    return json.dumps(value, sort_keys=True, ensure_ascii=True, separators=(",", ":"))


def import_bank(manifest):
    """Preflight every recording. Never replace an existing package."""
    import unreal as u

    data = validate(manifest)
    tools, assets = u.AssetToolsHelpers.get_asset_tools(), u.EditorAssetLibrary
    name = data["bank"]
    folder = ROOT + "/" + name
    bank_path = folder + "/" + name
    directory = Path(manifest).resolve().parent
    bank_class = u.SLFootstepBank
    if assets.does_asset_exist(bank_path):
        raise ValueError("Bank already exists. Choose a new bank version.")
    pending = []
    for row in data["takes"]:
        filename = directory / row["file"]
        package = folder + "/" + filename.stem
        clip = None
        if assets.does_asset_exist(package):
            clip = assets.load_asset(package)
            if (not isinstance(clip, u.SoundWave) or clip.get_editor_property("looping")
                    or assets.get_metadata_tag(clip, TAG) != _record(row)):
                raise ValueError("Conflicting asset " + package)
        pending.append((row, filename, package, clip))

    takes = []
    for row, filename, package, clip in pending:
        if clip is None:
            if sha256(filename.read_bytes()).hexdigest() != row["sha256"]:
                raise ValueError("Source changed during import")
            task = u.AssetImportTask()
            for key, value in dict(filename=str(filename), automated=True, save=False,
                                   replace_existing=False, destination_path=folder,
                                   destination_name=filename.stem).items():
                task.set_editor_property(key, value)
            tools.import_asset_tasks([task])
            waves = [obj for obj in task.get_objects() if isinstance(obj, u.SoundWave)]
            if len(waves) != 1 or waves[0].get_path_name().split(".")[0] != package:
                raise RuntimeError("Verify the imported wave for " + package)
            clip = waves[0]
            clip.set_editor_property("looping", False)
            assets.set_metadata_tag(clip, TAG, _record(row))
            if not assets.save_loaded_asset(clip, False):
                raise RuntimeError("Cannot save " + package)
        take = u.SLFootstepTake()
        take.set_editor_property("surface_index", row["surface"])
        take.set_editor_property("clip", clip)
        takes.append(take)

    factory = u.DataAssetFactory()
    factory.set_editor_property("data_asset_class", bank_class)
    bank = tools.create_asset(name, folder, bank_class, factory)
    if not bank:
        raise RuntimeError("Cannot create " + bank_path)
    bank.set_editor_property("takes", takes)
    assets.set_metadata_tag(bank, TAG, _record(data))
    if not assets.save_loaded_asset(bank, False):
        raise RuntimeError("Cannot save " + bank_path)
    return bank


if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description="Validate a local footstep bank without importing")
    parser.add_argument("manifest")
    info = validate(parser.parse_args().manifest)
    print(info["bank"], "validated takes", len(info["takes"]))
