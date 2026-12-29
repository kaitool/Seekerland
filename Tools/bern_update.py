"""Update Bern from the 0caadbe7 baseline from an extracted source archive to an existing project.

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

# Each entry describes a single file in the public 0caadbe7 source tree
# and the corresponding file in this update. None denotes a new file.
FILES = {
    "Source/Seekerland/SLBernStreet.h": [
        "68164ae3623db1bc19c481082610eebad31b931addb81024bcb910b6ad18d5f7",
        "578cdef80856af6de5b126a4697a21346d5f159346da281807d9af9477149841"
    ],
    "Source/Seekerland/BernPreview.h": [
        "ee03ac64ac74845f317eab2aa84cd5de41fd86f1bc9dd527e2e0460bda7fd1db",
        "3b019a860ceea24c8052ae77dd07b4df4c43fd546dd38446efbda2ffa5086aa1"
    ],
    "Source/Seekerland/SLField.cpp": [
        "f8a01b94e62c267082940f94c0119cc24f465b496dc167c0a61369b7af380df1",
        "f8a01b94e62c267082940f94c0119cc24f465b496dc167c0a61369b7af380df1"
    ],
    "Source/Seekerland/SLRunner.cpp": [
        "5e6575ad45a5269bcb6dbb840777c90d97ae522a47ab40251190054fc4126228",
        "5e6575ad45a5269bcb6dbb840777c90d97ae522a47ab40251190054fc4126228"
    ],
    "Tests/riverside_test.py": [
        "8d2f0bfdf44c74734eb8d38ad1b5b82ed65f2aab32e62f0082617f14e7b23613",
        "09875d3d8c514f967a4d626fb87ad4873ecda5f3f940092b5b0232c332b3b49f"
    ],
    "Source/Seekerland/SLBernMesh.h": [
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc",
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc"
    ],
    "Config/DefaultEditor.ini": [
        "57a5db398451c8cfd673125bd52c680ee85c9ff0d8fca11193cd726449ab9d6d",
        "c14e10fc9eb50cb3d84a48460dd2e765105965e8e420522c63dd7ece8c32bd92"
    ],
    "Source/Seekerland/SLRunner.h": [
        "e9bfa6fc7a7b0eca42e46fb103b67e782eaae1977e9439118debbcb0b9912547",
        "e9bfa6fc7a7b0eca42e46fb103b67e782eaae1977e9439118debbcb0b9912547"
    ],
    "Source/Seekerland/Seekerland.Build.cs": [
        "ceba7a3ec197feba35eae94c4e8df42713d8589f584a490179621420bf0e078e",
        "ceba7a3ec197feba35eae94c4e8df42713d8589f584a490179621420bf0e078e"
    ],
    "Seekerland.uproject": [
        "5c105b5c16b4f52efdd4569f4f18972bce379b52f95ab1181a6e439fd6e4db38",
        "5c105b5c16b4f52efdd4569f4f18972bce379b52f95ab1181a6e439fd6e4db38"
    ],
    "Content/Python/sl_art.py": [
        "70086e3bc354281c3c88b7e8ec39bae82566802d0e0d7f411164f0e8470b64dc",
        "70086e3bc354281c3c88b7e8ec39bae82566802d0e0d7f411164f0e8470b64dc"
    ],
    "Tools/studio.py": [
        "652ad8c1a42e055d68ac3e3688ba5e7649aeae692e4868e4b12a8c89892dcc36",
        "652ad8c1a42e055d68ac3e3688ba5e7649aeae692e4868e4b12a8c89892dcc36"
    ],
    "Source/Seekerland/SLBahnhofFassade.inl": [
        "8fcd4fb0245d1f9451aec4edcfdddb5e951bf84d0cad9436f3a6a0c2aaccb4f8",
        "8fcd4fb0245d1f9451aec4edcfdddb5e951bf84d0cad9436f3a6a0c2aaccb4f8"
    ],
    "Source/Seekerland/SLDampfGarten.inl": [
        "1df50872774365dc58286daacbcf4d525ce2c3ac312f8df4f58c61f14a822c97",
        "1df50872774365dc58286daacbcf4d525ce2c3ac312f8df4f58c61f14a822c97"
    ],
    "Source/Seekerland/SLStepMotion.inl": [
        "214a257f9ba69182e54045459bf40d6ef8c3256997b5aa2d61159af468357004",
        "449091366403101db1cca9181effe2c2a2306fc9d2e884d9215bfd5777a9a075"
    ],
    "Content/Python/sl_prepare_ground.py": [
        "84671659551c7160a70ee17570b0497f604ce7742fa68633347509116252ad68",
        "84671659551c7160a70ee17570b0497f604ce7742fa68633347509116252ad68"
    ],
    "Source/Seekerland/SLWelleDetail.inl": [
        None,
        "2bdc5083de4ec32c333505d0d9935249a819168761ef64de4829e3f7154f3c04"
    ],
    "Source/Seekerland/SLKramDetails.inl": [
        None,
        "daf47a8dd5ca5160e60ac21250104ec301043a50b13a5d1957a483c8222562b2"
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
