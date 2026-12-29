"""Apply the 774aedf2 Bern update from an extracted source archive to an existing project.

Run with Python 3 from the installed Seekerland project root. No content, maps,
Fab packages or saved games are replaced. Use --check for a read-only preflight.
"""
import argparse
import hashlib
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory, mkdtemp

# Each entry describes a single file in the public 774aedf2 source tree
# and the corresponding file in this update. None denotes a new file.
FILES = {
    "Source/Seekerland/BernPreview.h": [
        "ba9f9f321542da5a57090a4b86eebbbcde3918bd7b8d9b8c1d4716eae4c489e7",
        "92bf8028946093e6ede5b078fb407e8c44680dc7e53a856fa6b2d2eeb4af9246"
    ],
    "Source/Seekerland/SLBernStreet.h": [
        "8f4168b8cffc614ca341b3d7b97c236c03f6fe4531665eb68591f35c91a7efac",
        "6cb532c7003a244abfa045a25feee223fbc424cf1272b1c73b084167a9e5846a"
    ],
    "Source/Seekerland/SLField.cpp": [
        "aac0b6c347c3d890719d4ac44631784b77726a7e673644665764937a1c3ff858",
        "57b5531447b00a4c080cb4a03f363a52c4f626d048adfee5e26ccfd72f12e783"
    ],
    "Source/Seekerland/SLBernMesh.h": [
        None,
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc"
    ],
    "Source/Seekerland/SLRunner.cpp": [
        "363e6ab7267e2a94a751218f3119119d6727514a12846143328b766bcc657273",
        "347fb4c5f2dee052eaed7c875dee164e293d03cb1d8e55415e01b5a87349bdfb"
    ],
    "Tests/riverside_test.py": [
        "4535fb446a9f7e378eda3d51ea729396d42ed1a207be93a11ab53396ae69e925",
        "b3d8123251709b165b9cc4175bbf97e4a31cf9b88f0e55208af37941e26ad45a"
    ],
    "Config/DefaultEditor.ini": [
        "215200fceb52b2c7b009ff73abd7abadcef709ba2579c82daa9b66aaf6cff156",
        "f1305a85c3e178bfa6d617d4ec249329415d4f359473cff8eb71d5c255e8bffd"
    ]
}


def digest(path):
    if path.is_symlink():
        raise SystemExit(f"Verknüpfung übersprungen, Update gestoppt: {path}")
    return hashlib.sha256(path.read_bytes()).hexdigest() if path.exists() else None


def plan(source, root):
    changes = []
    for name, (old, new) in FILES.items():
        src, dst = source/name, root/name
        if src.resolve() != src or dst.resolve() != dst:
            raise SystemExit(f"Unerwartete Pfadumleitung: {name}")
        if digest(src) != new:
            raise SystemExit(f"Falsche Update-Version: {name}")
        current = digest(dst)
        if current == new:
            continue
        if current != old:
            raise SystemExit(f"Lokale Änderung, nichts überschrieben: {name}")
        changes.append(name)
    return changes


def install(source, root, changes):
    saved = root/"Saved"
    if saved.resolve() != saved or not saved.is_dir():
        raise SystemExit("Projektordner Saved überprüfen.")
    backup = Path(mkdtemp(prefix="Bern-Backup-", dir=str(saved)))
    print("Sicherung", backup, flush=True)
    installed = []
    with TemporaryDirectory(dir=str(saved)) as work:
        for name in changes:
            dst, tmp = root/name, Path(work)/name
            tmp.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(source/name, tmp)
            if digest(tmp) != FILES[name][1]:
                raise SystemExit(f"Fehler beim Kopieren: {name}")
            if FILES[name][0] is not None:
                (backup/name).parent.mkdir(parents=True, exist_ok=True)
                shutil.copy2(dst, backup/name)
                if digest(backup/name) != FILES[name][0]:
                    raise SystemExit(f"Sicherung prüfen: {name}")
        try:
            for name in changes:
                if digest(root/name) != FILES[name][0]:
                    raise SystemExit(f"Datei inzwischen geändert: {name}")
                (Path(work)/name).replace(root/name)
                installed.append(name)
            if plan(source, root):
                raise SystemExit("Versionsprüfung fehlgeschlagen.")
            run(root, "Tests/riverside_test.py")
        except BaseException:
            for name in reversed(installed):
                dst = root/name
                if digest(dst) == FILES[name][1]:
                    if FILES[name][0] is None:
                        dst.unlink()
                    else:
                        shutil.copy2(backup/name, dst)
            raise


def run(root, *args):
    subprocess.run([sys.executable, "-B", *args], cwd=root, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    source = Path(__file__).resolve().parents[1]
    root = Path.cwd().resolve()
    if not (root/"Seekerland.uproject").is_file() or not (root/"Content/Seekerland/Generated/Bern.umap").is_file():
        raise SystemExit("Im bestehenden Unreal-Projekt Seekerland ausführen.")
    changes = plan(source, root)
    print("Zu aktualisierende Dateien", len(changes), flush=True)
    if args.check:
        return
    run(root, "Tools/studio.py", "doctor")
    if changes:
        install(source, root, changes)
    else:
        run(root, "Tests/riverside_test.py")
    run(root, "Tools/studio.py", "compile")
    run(root, "Tools/studio.py", "solo")


if __name__ == "__main__":
    main()
