#!/bin/zsh -f
# Run from an unpacked Seekerland source archive. --check is read-only.
set -eu
exec /usr/bin/python3 -I -B -u - "${0:A:h:h}" "$@" <<'PY'
import ctypes
import fcntl
import hashlib
import os
from pathlib import Path
import stat
import subprocess
import sys
import tempfile
import time

HOME = Path.home()
ORIGINAL = HOME / "Documents/Unreal Projects/Seekerland"
OUTPUT = HOME / "Seekerland-Builds"
UPDATER = Path(sys.argv[1]) / "Tools/bern_update.py"
INPUTS = ("Seekerland.uproject", "Config", "Content", "Plugins", "Source", "Tests", "Tools", "Build")

# macOS SDK sys/clonefile.h and sys/stat.h. Never follow links, hydrate a
# cloud placeholder, make hard links or silently fall back to a full copy.
CLONE_NOFOLLOW_ANY = 0x0008
SF_DATALESS = 0x40000000
clone = ctypes.CDLL(None, use_errno=True).clonefile
clone.argtypes = (ctypes.c_char_p, ctypes.c_char_p, ctypes.c_uint32)
clone.restype = ctypes.c_int


def mirror(src, dst=None):
    info = src.lstat()
    if info.st_flags & SF_DATALESS:
        raise SystemExit(f"Bitte zuerst im Finder vollständig laden — {src}")
    if stat.S_ISDIR(info.st_mode):
        if dst is not None:
            dst.mkdir()
        for child in src.iterdir():
            if child.name not in (".DS_Store", "__pycache__"):
                mirror(child, dst / child.name if dst is not None else None)
        return
    if not stat.S_ISREG(info.st_mode):
        raise SystemExit(f"Verknüpfung oder Spezialdatei im Projekt — {src}")
    if dst is None:
        return
    if clone(os.fsencode(src), os.fsencode(dst), CLONE_NOFOLLOW_ANY):
        err = ctypes.get_errno()
        raise OSError(err, os.strerror(err), str(src))
    out = dst.lstat()
    if not stat.S_ISREG(out.st_mode) or out.st_ino == info.st_ino or out.st_size != info.st_size:
        raise SystemExit(f"APFS-Kopie prüfen — {dst}")


def catalogue(directory):
    hasher=hashlib.sha256()
    for item in sorted(directory.glob('*.uasset')):
        if item.is_symlink() or not item.is_file() or item.stat().st_flags & SF_DATALESS:
            return None
        hasher.update(item.name.encode()+b'\\0'+hashlib.sha256(item.read_bytes()).digest())
    return hasher.hexdigest()


def extra_props():
    # Supplement only the reviewed local set and only in a fresh APFS clone.
    path = Path("Content/Seekerland/CityProps")
    pool = HOME / "Documents/Codex"
    for directory in pool.glob("*/*/work/QuickBern/" + str(path)):
        if directory.resolve() != directory or catalogue(directory) != "e9db6489715546bfc4ba9dcdb6900e35c3fd891b7746f53851a0baa5a0921f35":
            continue
        missing = []
        for asset in sorted(directory.glob("*.uasset")):
            current = ORIGINAL / path / asset.name
            if not current.exists():
                missing.append((asset, path / asset.name))
            elif current.read_bytes() != asset.read_bytes():
                raise SystemExit(f"Geändertes lokales Material bitte prüfen — {current.name}")
        return missing
    return []


def main():
    if sys.argv[2:] not in ([], ["--check"]):
        raise SystemExit("Bern-Build.command [--check]")
    if not UPDATER.is_file() or UPDATER.resolve() != UPDATER:
        raise SystemExit("Bitte das gesamte GitHub-Archiv entpacken.")
    if ORIGINAL.resolve() != ORIGINAL or OUTPUT.resolve() != OUTPUT:
        raise SystemExit("Projekt oder Ziel ist umgeleitet. Bitte Pfade prüfen.")
    if not (ORIGINAL / "Content/Seekerland/Generated/Bern.umap").is_file():
        raise SystemExit(f"Lokales Unreal-Projekt mit Bern-Karte fehlt — {ORIGINAL}")
    if ORIGINAL.stat().st_dev != (OUTPUT if OUTPUT.exists() else HOME).stat().st_dev:
        raise SystemExit("Projekt und Build müssen auf demselben APFS-Volume liegen.")
    print("Prüfe die lokalen Dateien und die Update-Version …")
    for name in INPUTS:
        mirror(ORIGINAL / name)
    supplement = extra_props()
    print("Zusätzliche lokale Stadt-Assets für die Kopie", len(supplement))
    command = [sys.executable, "-I", "-B", "-u", str(UPDATER), "--mac"]
    subprocess.run(command + ["--check"], cwd=ORIGINAL, check=True)
    if sys.argv[2:]:
        print("Vorprüfung abgeschlossen. Projekt unverändert.")
        return

    OUTPUT.mkdir(mode=0o700, exist_ok=True)
    flags = os.O_RDWR | os.O_CREAT | os.O_NOFOLLOW
    with os.fdopen(os.open(OUTPUT / ".bern-build.lock", flags, 0o600), "r+") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            raise SystemExit("Es läuft bereits ein Bern-Build.")
        folder = Path(tempfile.mkdtemp(prefix=time.strftime("Bern-%Y%m%d-%H%M%S-"), dir=str(OUTPUT)))
        project = folder / "Seekerland"
        print("Neue APFS-Projektkopie", project)
        project.mkdir()
        (project / "Saved").mkdir()
        for name in INPUTS:
            print("Kopiere", name)
            mirror(ORIGINAL / name, project / name)
        for asset, relative in supplement:
            target = project / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            mirror(asset, target)
        print("Tests und Build in der Kopie. Das Original bleibt erhalten.")
        subprocess.run(command, cwd=project, check=True)
        print("Geprüfte App", project / "Saved/StagedBuilds/Mac/Seekerland.app")


try:
    main()
except subprocess.CalledProcessError as error:
    raise SystemExit(f"Seekerland wurde gestoppt. Fehlercode {error.returncode}. Siehe Ausgabe oben.")
except OSError as error:
    raise SystemExit(f"Dateizugriff oder APFS-Kopie fehlgeschlagen — {error}")
PY
