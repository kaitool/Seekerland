"""Apply the Bern source update to a local project at the 68f54003 baseline.

Run with Python 3 from the installed Seekerland project root. No binary assets, maps,
Fab packages or saved games are replaced. Use --check for a read-only preflight.
Use --mac for a local, verified Mac app with a fresh cook. The previous app is kept under Builds for recovery.
Use --install-only to back up, apply and test without starting Unreal.
"""
import argparse
import hashlib
import os
import json
import time
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory, mkdtemp

# Each entry describes a single file in the public 68f54003 source tree
# and the corresponding file in this update. None denotes a new file.
FILES = {
    "Source/Seekerland/SLBernStreet.h": [
        "e40b37b6518b9518af16bae09248bdc5f029b93c705fa20e3749fdf3646254d9",
        "3329ea903bf27294301460d66c4dd8a83a8964421a5d61e9cc4f4a5fc4ec1564"
    ],
    "Source/Seekerland/BernPreview.h": [
        "00afa3bfc2a806c55e8768e9407e13acbfdac4d16ec1c043f7e26e1ebbc2ada6",
        "00afa3bfc2a806c55e8768e9407e13acbfdac4d16ec1c043f7e26e1ebbc2ada6"
    ],
    "Source/Seekerland/SLField.cpp": [
        "bf50011588264ac8ec42bf8c123df56298d610ceb8c4bda484d8768a64b34749",
        "bf50011588264ac8ec42bf8c123df56298d610ceb8c4bda484d8768a64b34749"
    ],
    "Source/Seekerland/SLRunner.cpp": [
        "8d1f9bf8f3169b662b7185711aafa157ca5125960a53d985d9989ec159463699",
        "8d1f9bf8f3169b662b7185711aafa157ca5125960a53d985d9989ec159463699"
    ],
    "Tests/riverside_test.py": [
        "9c6c666c73a900def894b8a29c6fbc17137966fcd54778be806d6f7ef132c06b",
        "aeadfd4a171be69e3160f215d89a34102494a3f7a4f67d8ecdc7c80c3cfb389e"
    ],
    "Source/Seekerland/SLBernMesh.h": [
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc",
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc"
    ],
    "Config/DefaultEditor.ini": [
        "76bd9ae29d8ae40dcda2d11ecc1d24c7257fb65dc8ef82db342d084d60c675ef",
        "3854345ae0fbf8c8f0ec73fba4fbe89d4b9884fe4210a996316a4cbfb43ac976"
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
        "e669606755c6274b541d3203e7d63e3d7d051266ede890e8372ab26cb60660f4",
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
        "ff94f7dd2053911d054d41d9c8bd6e4cfaa5ff40f0d6e9e321b4077195e72a59",
        "ff94f7dd2053911d054d41d9c8bd6e4cfaa5ff40f0d6e9e321b4077195e72a59"
    ],
    "Source/Seekerland/SLBaerenSeats.inl": [
        "fac11325f73e98523cacf71d5f8fa9488fe408957a50d00b520b4294133b913c",
        "fac11325f73e98523cacf71d5f8fa9488fe408957a50d00b520b4294133b913c"
    ],
    "Source/Seekerland/SLMillDetail.inl": [
        "38d3877c074c24d5a803b4a26a3d8990e3ee7d38c570135e3868632cadecf32b",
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


def cook_targets(folder):
    cfg = (folder/"Config/DefaultEditor.ini").read_text(encoding="utf-8-sig")
    targets = {line[5:].strip() for line in cfg.splitlines() if line.startswith("+Map=")}
    targets.add("/Game/Seekerland/Generated/Bern")
    return targets


def check_inputs(root, source, engine):
    if sys.platform != "darwin":
        raise SystemExit("--mac ist für macOS bestimmt.")
    plugins = {p.stem: p.parent/"Content" for p in (root/"Plugins").rglob("*.uplugin")}
    bases = {"Engine": engine/"Content", "Game": root/"Content", **plugins}
    missing = []
    for name in sorted(cook_targets(source)):
        mount, path = name.lstrip("/").split("/", 1)
        if name == "/Game/Seekerland/Materials/M_BernUfer_V3":
            continue  # prepare-ground creates this before cooking.
        if mount not in bases or not any((bases[mount]/(path+ext)).is_file()
                                         for ext in (".uasset", ".umap")):
            missing.append(name)
    geo = root/"Content/Geo/Bern"
    for item in ("region.bin", "preview.bin", "crowns.bin", "manifest.json"):
        if not (geo/item).is_file() or not (geo/item).stat().st_size:
            missing.append(item)
    if missing:
        raise SystemExit("Fehlende Eingaben: " + ", ".join(missing))
    if hashlib.sha256((geo/"preview.bin").read_bytes()).hexdigest() != json.loads(
            (geo/"manifest.json").read_text(encoding="utf8"))["sha256"]:
        raise SystemExit("Die Karten-Prüfsumme stimmt nicht mit dem Manifest überein.")
    old = root/"Saved/StagedBuilds/Mac"
    footprint = sum(f.stat().st_size for f in old.rglob("*") if f.is_file() and not f.is_symlink())
    free = shutil.disk_usage(root).free
    print("Frei %.1f GiB, bisheriger Mac-Build %.1f GiB, ohne Archivkopie." %
          (free/2**30, footprint/2**30), flush=True)
    # UAT regenerates the stage. Do not count the old app as reclaimable.
    app = old/"Seekerland.app"
    previous = sum(f.stat().st_size for f in app.rglob("*") if f.is_file() and not f.is_symlink())
    return free, previous


def verify_stage(root, stage, targets, started):
    out = stage/"Mac"
    app = out/"Seekerland.app"
    exe = app/"Contents/MacOS/Seekerland"
    if app.resolve() != app or not os.access(exe, os.X_OK):
        raise SystemExit("Ausführbare App fehlt: " + str(exe))
    ref = root/"Saved/Cooked/Mac/Seekerland/Metadata/ReferencedSet.txt"
    if not ref.is_file() or ref.stat().st_mtime + 2 < started:
        raise SystemExit("Keine aktuelle Liste der aufbereiteten Assets.")
    cooked = {line.strip().casefold() for line in ref.read_text(encoding="utf-8-sig").splitlines()}
    missing = sorted(name for name in targets if name.casefold() not in cooked)
    manifest = out/"Manifest_UFSFiles_Mac.txt"
    staged = {line.split("\t")[0].replace("\\","/").casefold()
              for line in manifest.read_text(encoding="utf-8-sig").splitlines()}
    for path in ("Seekerland/Generated/Bern.umap", "Geo/Bern/region.bin",
                 "Geo/Bern/preview.bin", "Geo/Bern/crowns.bin", "Geo/Bern/manifest.json"):
        if ("Seekerland/Content/"+path).casefold() not in staged:
            missing.append(path)
    packs = app/"Contents/UE/Seekerland/Content/Paks"
    for ext in ("pak", "utoc", "ucas"):
        f = packs/("Seekerland-Mac."+ext)
        if not f.is_file() or not f.stat().st_size:
            missing.append(f.name)
    if missing:
        raise SystemExit("Paket unvollständig: " + ", ".join(missing))
    # Finder may mark the root of a newly generated bundle with FinderInfo.
    # Never strip quarantine, entitlements, or the signature. Only touch new output.
    if started > 0 and app.stat().st_mtime + 2 >= started and not app.is_symlink():
        attrs = subprocess.check_output(["/usr/bin/xattr", str(app)], text=True).splitlines()
        if "com.apple.FinderInfo" in attrs:
            subprocess.run(["/usr/bin/xattr", "-d", "com.apple.FinderInfo", str(app)], check=True)
    subprocess.run(["/usr/bin/codesign", "--verify", "--strict", str(app)], check=True)
    print("Mac-App geprüft", app, flush=True)
    return app


def package_mac(root, engine):
    builds = root/"Builds"
    if builds.resolve() != builds:
        raise SystemExit("Bitte den Ausgabeordner Builds prüfen.")
    builds.mkdir(exist_ok=True)
    stage = root/"Saved/StagedBuilds"
    old = stage/"Mac/Seekerland.app"
    if old.resolve() != old or (old.exists() and not old.is_dir()):
        raise SystemExit("Unerwarteter Pfad für die bisherige App.")
    logs = Path(mkdtemp(prefix="Bern-Mac-", dir=str(builds)))
    if old.exists():
        previous = logs/"Vorherige Version"
        previous.mkdir()
        old.rename(previous/old.name)
        print("Bisherige App gesichert", previous/old.name, flush=True)
    args = ["/bin/bash", str(engine/"Build/BatchFiles/RunUAT.sh"), "BuildCookRun",
            "-project="+str(root/"Seekerland.uproject"), "-platform=Mac",
            "-clientconfig=Development", "-target=Seekerland",
            "-map=/Game/Seekerland/Generated/Bern", "-build", "-cook", "-stage",
            "-pak", "-iostore", "-compressed", "-nop4", "-unattended",
            "-stagingdirectory="+str(stage)]
    print("Neuer Mac-Build", stage, "Protokoll", logs/"Build.log", flush=True)
    started = time.time()
    env = os.environ.copy()
    env.setdefault("DEVELOPER_DIR", "/Applications/Xcode.app/Contents/Developer")
    with (logs/"Build.log").open("w", encoding="utf8") as log:
        with subprocess.Popen(args, cwd=root, env=env, stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT, text=True, errors="replace") as proc:
            for line in proc.stdout:
                log.write(line)
                log.flush()
                print(line, end="", flush=True)
            if proc.wait():
                raise SystemExit("Build fehlgeschlagen. Protokoll " + str(logs/"Build.log"))
    app = verify_stage(root, stage, cook_targets(root), started)
    subprocess.run(["/usr/bin/open", str(app)], check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--check", action="store_true")
    mode.add_argument("--install-only", action="store_true")
    parser.add_argument("--mac", action="store_true", help="Eigenständige Mac-App erstellen und öffnen")
    args = parser.parse_args()
    if args.mac and args.install_only:
        parser.error("--mac und --install-only schliessen sich aus.")
    source = Path(__file__).resolve().parents[1]
    root = Path.cwd().resolve()
    if not (root/"Seekerland.uproject").is_file() or not (root/"Content/Seekerland/Generated/Bern.umap").is_file():
        raise SystemExit("Im bestehenden Unreal-Projekt Seekerland ausführen.")
    changes = plan(source, root)
    print("Zu aktualisierende Dateien", len(changes), flush=True)
    if args.mac:
        engine = Path(os.environ.get("UE_ROOT", "/Users/Shared/Epic Games/UE_5.9"))/"Engine"
        free, previous = check_inputs(root, source, engine)
        if not args.check and free <= previous:
            raise SystemExit("Weniger Platz frei als die bisherige App benötigt.")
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
    if args.mac:
        package_mac(root, engine)
    else:
        run(root, "Tools/studio.py", "solo")


if __name__ == "__main__":
    main()
