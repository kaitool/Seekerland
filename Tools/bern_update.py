"""Apply the Bern source update to a local project at the cbf708ce baseline.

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

# Each entry describes a single file in the public cbf708ce source tree
# and the corresponding file in this update. None denotes a new file.
FILES = {
    "Source/Seekerland/SLBernStreet.h": [
        "6feef1e48165476fdf8bb3aa6dd72dd001b280c1cb3c25947a1fa78df51c2c1a",
        "e40b37b6518b9518af16bae09248bdc5f029b93c705fa20e3749fdf3646254d9"
    ],
    "Source/Seekerland/BernPreview.h": [
        "ac1ff5a98d6ef70ca82f48e57321ef93d1afeee31489237cf3ddd33684bc2d76",
        "00afa3bfc2a806c55e8768e9407e13acbfdac4d16ec1c043f7e26e1ebbc2ada6"
    ],
    "Source/Seekerland/SLField.cpp": [
        "f8a01b94e62c267082940f94c0119cc24f465b496dc167c0a61369b7af380df1",
        "bf50011588264ac8ec42bf8c123df56298d610ceb8c4bda484d8768a64b34749"
    ],
    "Source/Seekerland/SLRunner.cpp": [
        "5e6575ad45a5269bcb6dbb840777c90d97ae522a47ab40251190054fc4126228",
        "8d1f9bf8f3169b662b7185711aafa157ca5125960a53d985d9989ec159463699"
    ],
    "Tests/riverside_test.py": [
        "1cb06ab12f84bb9e3d5d4e94c5693afd68acd242f9b41c8cfc07421f95e9e2af",
        "9c6c666c73a900def894b8a29c6fbc17137966fcd54778be806d6f7ef132c06b"
    ],
    "Source/Seekerland/SLBernMesh.h": [
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc",
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc"
    ],
    "Config/DefaultEditor.ini": [
        "26c6ed179c76e5b9e931e8eb3cb9b433f40979d66f67aa873a3b999a6d444a71",
        "76bd9ae29d8ae40dcda2d11ecc1d24c7257fb65dc8ef82db342d084d60c675ef"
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
        "2a65797ea6b63b0d992d6f9e2838b191f75e0e305507caab96577bbc89ef5af5",
        "2a65797ea6b63b0d992d6f9e2838b191f75e0e305507caab96577bbc89ef5af5"
    ],
    "Source/Seekerland/SLDampfGarten.inl": [
        "9f7288d395ada846d49dee48c2ed3be33d43d819422e9ac6bd97a9a03086c9e1",
        "9f7288d395ada846d49dee48c2ed3be33d43d819422e9ac6bd97a9a03086c9e1"
    ],
    "Source/Seekerland/SLStepMotion.inl": [
        "449091366403101db1cca9181effe2c2a2306fc9d2e884d9215bfd5777a9a075",
        "449091366403101db1cca9181effe2c2a2306fc9d2e884d9215bfd5777a9a075"
    ],
    "Content/Python/sl_prepare_ground.py": [
        "84671659551c7160a70ee17570b0497f604ce7742fa68633347509116252ad68",
        "84671659551c7160a70ee17570b0497f604ce7742fa68633347509116252ad68"
    ],
    "Source/Seekerland/SLWelleDetail.inl": [
        "2bdc5083de4ec32c333505d0d9935249a819168761ef64de4829e3f7154f3c04",
        "e669606755c6274b541d3203e7d63e3d7d051266ede890e8372ab26cb60660f4"
    ],
    "Source/Seekerland/SLKramDetails.inl": [
        "59076ca0af61c7d24a5013e14512e39a1271874fd0027ed4db2c01d4b8dd4a3b",
        "59076ca0af61c7d24a5013e14512e39a1271874fd0027ed4db2c01d4b8dd4a3b"
    ],
    "Source/Seekerland/SLZytWest.inl": [
        "2b233b6a3149210e74b640c240943b4b22e8be3f84844d4dcc1d52931289fc64",
        "2b233b6a3149210e74b640c240943b4b22e8be3f84844d4dcc1d52931289fc64"
    ],
    "Source/Seekerland/SLHirschStop.inl": [
        "b353cb09535a4377a56c00983f84d727db3ef1e750ffe08ffec3d8a815ec7e90",
        "ff94f7dd2053911d054d41d9c8bd6e4cfaa5ff40f0d6e9e321b4077195e72a59"
    ],
    "Source/Seekerland/SLBaerenSeats.inl": [
        "fac11325f73e98523cacf71d5f8fa9488fe408957a50d00b520b4294133b913c",
        "fac11325f73e98523cacf71d5f8fa9488fe408957a50d00b520b4294133b913c"
    ],
    "Source/Seekerland/SLMillDetail.inl": [
        "29780bef2e4989130ee25f28696fa67ecdede7d6614f96faf66b825bcd6a853c",
        "38d3877c074c24d5a803b4a26a3d8990e3ee7d38c570135e3868632cadecf32b"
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
