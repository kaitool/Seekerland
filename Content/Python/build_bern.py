"""Interactive, offline editor import. Run explicitly in a clean Seekerland session."""
import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile

ROOT = Path(__file__).resolve().parents[2]
PIN = "3f60f92c0cf603e5ac670593f2b803a9d7472251d5d5c8153bb158a8cb8ad080"


def local_module(path):
    if path.resolve() != path or not path.is_file():
        raise RuntimeError("Expected an unmodified checkout at " + str(path))
    spec = importlib.util.spec_from_file_location("sl_" + path.stem, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def collect():
    source = ROOT / "Saved/BernInputs"
    if source.resolve() != source:
        raise ValueError("Use a local Saved/BernInputs folder.")
    if not source.is_dir():
        raise ValueError("Copy Bern_1009x505.r16 and build.json to Saved/BernInputs first.")
    world = local_module(ROOT / "Tools/prepare_world.py")
    relief = local_module(ROOT / "Tools/field_map.py")
    blob, report = world.prepare(source, flat=(source / "build.json").is_file())
    if report["sha256"] != PIN or hashlib.sha256(blob).hexdigest() != PIN:
        raise ValueError("Unexpected Bern cells")
    image, roofs = relief.render(blob)
    if roofs != 80999:
        raise ValueError("Phone map coverage mismatch")
    return {"preview.bin": bytes(blob), "field.png": image,
            "manifest.json": json.dumps(report, indent=2).encode("utf8")}


def publish(files):
    target = ROOT / "Content/Geo/Bern"
    if target.resolve() != target or target.is_symlink():
        raise ValueError("Invalid survey destination")
    if target.exists():
        for name, data in files.items():
            entry = target / name
            if entry.is_symlink() or not entry.is_file() or entry.read_bytes() != data:
                raise FileExistsError("Conflicting survey data. Review " + str(target))
        return
    target.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=target.parent) as temp:
        working = Path(temp) / "Bern"
        working.mkdir()
        for name, data in files.items():
            (working / name).write_bytes(data)
        if target.exists():
            raise FileExistsError("Concurrent survey creation")
        working.rename(target)


def run():
    from unreal import ScopedSlowTask, log
    bootstrap = local_module(ROOT / "Content/Python/bootstrap_bern.py")
    bootstrap.check_session()
    with ScopedSlowTask(3, "Bern wird vorbereitet") as task:
        task.make_dialog(True)
        task.enter_progress_frame(1, "Vermessung und Stadtplan prüfen")
        files = collect()
        if task.should_cancel():
            return
        task.enter_progress_frame(1, "Lokale Geländedaten bereitstellen")
        publish(files)
        if task.should_cancel():
            return
        task.enter_progress_frame(1, "Materialien und Level erstellen")
        bootstrap.generate()
    log("Bern ist bereit für den Test im Editor. Mit Play starten.")


if __name__ == "__main__":
    run()
