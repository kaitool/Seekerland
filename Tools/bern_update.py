"""Apply the fb3996a4 Bern update from an extracted source archive to an existing project.

Run with Python 3 from the installed Seekerland project root. No binary assets, maps,
Fab packages or saved games are replaced. Use --check for a read-only preflight.
Use --install-only to back up, apply and test without starting Unreal.
"""
import argparse
import hashlib
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory, mkdtemp

# Each entry describes a single file in the public fb3996a4 source tree
# and the corresponding file in this update. None denotes a new file.
FILES = {
    "Source/Seekerland/SLBernStreet.h": [
        "b70008ae0b4b5a82593d9be29f1ae3543d661ade88e59f6f2c9646dcb43f1c56",
        "68164ae3623db1bc19c481082610eebad31b931addb81024bcb910b6ad18d5f7"
    ],
    "Source/Seekerland/BernPreview.h": [
        "62be63585b7f59712e3c1ee24b5a24670a9e9356b7f67256365fe27cb060d7b4",
        "ee03ac64ac74845f317eab2aa84cd5de41fd86f1bc9dd527e2e0460bda7fd1db"
    ],
    "Source/Seekerland/SLField.cpp": [
        "ef61a15d747cbeda90132ac69c17d8a85b0d14f4b1def3bbe1cf0808f711d806",
        "f8a01b94e62c267082940f94c0119cc24f465b496dc167c0a61369b7af380df1"
    ],
    "Source/Seekerland/SLRunner.cpp": [
        "7113b4f2af8367ad4c8c6db7fdef13f02690912d2e1969afe41c3c060d2e4a56",
        "5e6575ad45a5269bcb6dbb840777c90d97ae522a47ab40251190054fc4126228"
    ],
    "Tests/riverside_test.py": [
        "cb8e35ff4e90de6980722ea8d9083297aa18d794b1d28f638d0ae93f85bf6581",
        "8d2f0bfdf44c74734eb8d38ad1b5b82ed65f2aab32e62f0082617f14e7b23613"
    ],
    "Source/Seekerland/SLBernMesh.h": [
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc",
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc"
    ],
    "Config/DefaultEditor.ini": [
        "b02f9a9a739f9e9349bac156492582bf10561ecafa8a258d2e083816ed667863",
        "57a5db398451c8cfd673125bd52c680ee85c9ff0d8fca11193cd726449ab9d6d"
    ],
    "Source/Seekerland/SLRunner.h": [
        "badf529701d2d994ce9c908f5dc24cb3f9fd669bd9e55b5a50b494ce8b716ee5",
        "e9bfa6fc7a7b0eca42e46fb103b67e782eaae1977e9439118debbcb0b9912547"
    ],
    "Source/Seekerland/Seekerland.Build.cs": [
        "9f7d238bf9a74e6f44366f80c12b84b46c89e358c748d86bd8f69c8953565c43",
        "ceba7a3ec197feba35eae94c4e8df42713d8589f584a490179621420bf0e078e"
    ],
    "Seekerland.uproject": [
        "bf1044914daa5fed96f4286b1f398fdaeab922fd803ca2eea08032f6a11d0be6",
        "5c105b5c16b4f52efdd4569f4f18972bce379b52f95ab1181a6e439fd6e4db38"
    ],
    "Content/Python/sl_art.py": [
        "3f2cdecf09cd3a824a7da70a79e2d26ce77fa6a0d014a0a8e0fca86c15526df3",
        "70086e3bc354281c3c88b7e8ec39bae82566802d0e0d7f411164f0e8470b64dc"
    ],
    "Tools/studio.py": [
        "c7d868219f83e3ed74b87d4df196f7535b5d95d17b0c4348005f4d3bd0916abd",
        "652ad8c1a42e055d68ac3e3688ba5e7649aeae692e4868e4b12a8c89892dcc36"
    ],
    "Source/Seekerland/SLBahnhofFassade.inl": [
        None,
        "8fcd4fb0245d1f9451aec4edcfdddb5e951bf84d0cad9436f3a6a0c2aaccb4f8"
    ],
    "Source/Seekerland/SLDampfGarten.inl": [
        None,
        "1df50872774365dc58286daacbcf4d525ce2c3ac312f8df4f58c61f14a822c97"
    ],
    "Source/Seekerland/SLStepMotion.inl": [
        None,
        "214a257f9ba69182e54045459bf40d6ef8c3256997b5aa2d61159af468357004"
    ],
    "Content/Python/sl_prepare_ground.py": [
        None,
        "84671659551c7160a70ee17570b0497f604ce7742fa68633347509116252ad68"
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
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--check", action="store_true")
    mode.add_argument("--install-only", action="store_true")
    args = parser.parse_args()
    source = Path(__file__).resolve().parents[1]
    root = Path.cwd().resolve()
    if not (root/"Seekerland.uproject").is_file() or not (root/"Content/Seekerland/Generated/Bern.umap").is_file():
        raise SystemExit("Im bestehenden Unreal-Projekt Seekerland ausführen.")
    changes = plan(source, root)
    print("Zu aktualisierende Dateien", len(changes), flush=True)
    if args.check:
        return
    if not args.install_only:
        run(root, "Tools/studio.py", "doctor")
    if changes:
        install(source, root, changes)
    else:
        run(root, "Tests/riverside_test.py")
    if args.install_only:
        print("Quellcode und Tests aktuell. Kein Build gestartet.", flush=True)
        return
    run(root, "Tools/studio.py", "compile")
    run(root, "Tools/studio.py", "prepare-ground")
    run(root, "Tools/studio.py", "solo")


if __name__ == "__main__":
    main()
