"""Apply the f82c239f Bern update from an extracted source archive to an existing project.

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

# Each entry describes a single file in the public f82c239f source tree
# and the corresponding file in this update. None denotes a new file.
FILES = {
    "Source/Seekerland/BernPreview.h": [
        "140f88a2b078970287d5213328dd3fc1c4db2babd538cbf9c5a83a24537f04ff",
        "62be63585b7f59712e3c1ee24b5a24670a9e9356b7f67256365fe27cb060d7b4"
    ],
    "Source/Seekerland/SLBernStreet.h": [
        "6cb532c7003a244abfa045a25feee223fbc424cf1272b1c73b084167a9e5846a",
        "b70008ae0b4b5a82593d9be29f1ae3543d661ade88e59f6f2c9646dcb43f1c56"
    ],
    "Source/Seekerland/SLField.cpp": [
        "57b5531447b00a4c080cb4a03f363a52c4f626d048adfee5e26ccfd72f12e783",
        "ef61a15d747cbeda90132ac69c17d8a85b0d14f4b1def3bbe1cf0808f711d806"
    ],
    "Source/Seekerland/SLBernMesh.h": [
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc",
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc"
    ],
    "Source/Seekerland/SLRunner.cpp": [
        "7113b4f2af8367ad4c8c6db7fdef13f02690912d2e1969afe41c3c060d2e4a56",
        "7113b4f2af8367ad4c8c6db7fdef13f02690912d2e1969afe41c3c060d2e4a56"
    ],
    "Tests/riverside_test.py": [
        "fcc827d38abcbc7d0b68b170fdfe9d9d96e0b3b21eb23576fbde8da9a288baef",
        "cb8e35ff4e90de6980722ea8d9083297aa18d794b1d28f638d0ae93f85bf6581"
    ],
    "Config/DefaultEditor.ini": [
        "f1305a85c3e178bfa6d617d4ec249329415d4f359473cff8eb71d5c255e8bffd",
        "b02f9a9a739f9e9349bac156492582bf10561ecafa8a258d2e083816ed667863"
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
