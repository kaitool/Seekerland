"""Native UE 5.7.4 build, map creation, play and packaging entry point."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import shutil
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[1]
PROJECT = ROOT / "Seekerland.uproject"
OUT = ROOT / "Content/Geo/Bern"
MAP = ROOT / "Content/Seekerland/Generated/Bern.umap"
MAP_URL = "/Game/Seekerland/Generated/Bern"
MAC = sys.platform == "darwin"
TARGET = "Mac" if MAC else "Win64"
DEFAULT = "/Users/Shared/Epic Games/UE_5.7" if MAC else r"C:\Program Files\Epic Games\UE_5.7"
ENGINE = Path(os.environ.get("UE_ROOT", DEFAULT)) / "Engine"
BATCH = ENGINE / "Build/BatchFiles"
EDITOR = ENGINE / ("Binaries/Mac/UnrealEditor.app/Contents/MacOS/UnrealEditor" if MAC
                   else "Binaries/Win64/UnrealEditor.exe")
BUILD = BATCH / ("Mac/Build.sh" if MAC else "Build.bat")
UAT = BATCH / ("RunUAT.sh" if MAC else "RunUAT.bat")
LOGS = ROOT / "Saved/Logs"
ENV = os.environ.copy()


def command(*args, launch=False):
    argv = [str(x) for x in args]
    if MAC and argv[0].endswith(".sh"):
        argv.insert(0, "/bin/bash")
    print("+", subprocess.list2cmdline(argv), flush=True)
    if launch:
        return subprocess.Popen(argv, cwd=ROOT, env=ENV)
    subprocess.run(argv, cwd=ROOT, env=ENV, check=True)


def doctor():
    errors = []
    def expect(condition, label):
        print(("OK    " if condition else "FAIL  ") + label)
        if not condition:
            errors.append(label)
    expect(MAC or sys.platform == "win32", "Native macOS or Windows build host")
    expect(platform.machine().lower() in (["arm64"] if MAC else ["amd64","x86_64"]), "Native CPU architecture")
    expect(PROJECT.is_file(), str(PROJECT))
    for required in (BUILD, UAT, EDITOR, ENGINE/"Build/InstalledBuild.txt"):
        expect(required.is_file(), str(required))
    version = ENGINE/"Build/Build.version"
    info = json.loads(version.read_text(encoding="utf-8-sig")) if version.is_file() else {}
    expect([info.get(k+"Version") for k in ("Major","Minor","Patch")] == [5,7,4], "UE 5.7.4")
    expect(os.access(ROOT,os.W_OK), "Writable project root")
    if MAC:
        default_dev = "/Applications/Xcode.app/Contents/Developer"
        pinned_dev = "/Applications/Xcode_26.6.app/Contents/Developer"
        ENV.setdefault("DEVELOPER_DIR", pinned_dev if Path(pinned_dev).is_dir() else default_dev)
        def probe(*args):
            run = subprocess.run(args,env=ENV,capture_output=True,text=True)
            return run.stdout.strip() if not run.returncode else ""
        installed = probe("xcodebuild","-version")
        match = re.search(r"Xcode (\d+)\.(\d+)",installed)
        version_pair = tuple(map(int,match.groups())) if match else (0,0)
        expect((15,2) <= version_pair <= (26,9), "Xcode 15.2–26.9, found " + (installed or "no full Xcode"))
        expect(bool(probe("xcrun","--sdk","macosx","--find","metal")), "Metal compiler")
    else:
        expect(bool(shutil.which("cl.exe")), "MSVC in a VS 2022 x64 Native Tools prompt")
    print("Free GiB", shutil.disk_usage(ROOT).free//(1024**3))
    if errors:
        raise RuntimeError("Preflight failed. Resolve the FAIL entries above.")


def stage(args):
    legacy = args.legacy
    if not legacy:
        legacy = ROOT / "Saved/BernInputs"
        command(sys.executable, "Tools/survey_inputs.py", legacy/"geodata", "--fetch", "--out", legacy)
    command(sys.executable, "Tests/national_test.py", legacy/"geodata")
    mode = ["--full"] if args.full else []
    command(sys.executable, "Tests/geo_test.py", legacy, *mode)
    command(sys.executable, "Tools/prepare_world.py", legacy, "--out", OUT, *mode)
    verify_data()
    command(sys.executable, "Tools/field_map.py", OUT)


def verify_data():
    info = json.loads((OUT/"manifest.json").read_text(encoding="utf8"))
    digest = hashlib.sha256((OUT/"preview.bin").read_bytes()).hexdigest()
    if info["sha256"] != digest or digest not in (
        "3f60f92c0cf603e5ac670593f2b803a9d7472251d5d5c8153bb158a8cb8ad080",
        "dd68602f92ecdf56a522e4831cb9337b56b1b4ae5ebad54b5692e2ad048308fe"):
        raise ValueError("Unverified survey. Run stage again.")
    print("Verified",len(info["groups"]),"Bern cells")


def compile_editor():
    command(BUILD, "SeekerlandEditor", TARGET, "Development", "-Project="+str(PROJECT),
            "-WaitMutex", "-NoHotReloadFromIDE", *(["-architecture=arm64"] if MAC else []))


def ready():
    receipt = MAP.with_suffix(".receipt")
    return MAP.is_file() and receipt.is_file() and receipt.read_text().strip() == "SL_BERN_MAP_SAVED"


def create_level():
    if ready():
        return
    if MAP.exists():
        raise RuntimeError("Unconfirmed map exists. Inspect it in the editor. Back it up and move it before regenerating.")
    script = ROOT / "Content/Python/bootstrap_bern.py"
    LOGS.mkdir(parents=True,exist_ok=True)
    log = LOGS / ("BernSetup-" + str(time.time_ns()) + ".log")
    command(EDITOR,PROJECT,"-ExecutePythonScript="+str(script),"-unattended","-nop4","-nosplash","-abslog="+str(log))
    if not MAP.is_file() or not log.is_file() or "SL_BERN_MAP_SAVED" not in log.read_text(errors="replace"):
        raise RuntimeError("Map creation did not complete. Check " + str(log))
    MAP.with_suffix(".receipt").write_text("SL_BERN_MAP_SAVED\n")


def test():
    command(sys.executable,"-B","-m","unittest","discover","-s","Tests","-p","gtfs_test.py","-v")
    folder = ROOT/"Saved/Tests"
    folder.mkdir(exist_ok=True,parents=True)
    for src in sorted((ROOT/"Tests").glob("*.cpp")):
        if MAC:
            binary = folder/src.stem
            command("clang++","-std=c++20","-Wall","-Wextra","-Werror","-ISource/Seekerland",src,"-o",binary)
        else:
            binary = folder/(src.stem+".exe")
            command("cl.exe","/nologo","/std:c++20","/EHsc","/utf-8","/ISource/Seekerland",src,
                    "/Fo"+str(folder/(src.stem+".obj")),"/Fe"+str(binary))
        command(binary)


def play(duel):
    args = ["-game","-windowed","-ResX=1024","-ResY=640","-nosplash","-nop4"]
    if not duel:
        command(EDITOR,PROJECT,MAP_URL,*args)
        return
    LOGS.mkdir(parents=True,exist_ok=True)
    attempt = str(time.time_ns())
    log = LOGS/("Listen-"+attempt+".log")
    server = command(EDITOR,PROJECT,MAP_URL+"?listen","-port=7777","-WinX=10","-abslog="+str(log),*args,launch=True)
    until = time.monotonic()+300
    while time.monotonic() < until:
        if server.poll() is not None:
            raise RuntimeError("Listen host exited. Review " + str(log))
        if log.exists() and re.search(r"listening on port\s*7777",log.read_text(errors="replace"),re.I):
            command(EDITOR,PROJECT,"127.0.0.1:7777","-WinX=560",
                    "-abslog="+str(LOGS/("Join-"+attempt+".log")),*args)
            return
        time.sleep(1)
    raise RuntimeError("No verified listen event within 5 minutes. Host left open. Check " + str(log))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action",choices=["doctor","stage","test","compile","setup","solo","duel","smoke","package"])
    parser.add_argument("--legacy",type=Path,help="Existing read-only Bern project root instead of downloading survey data")
    parser.add_argument("--full",action="store_true",help="Stage all 128 padded cells")
    args = parser.parse_args()
    if args.legacy:
        args.legacy = args.legacy.expanduser().resolve(strict=True)
    if args.action == "stage":
        return stage(args)
    if args.action == "test":
        return test()
    doctor()
    if args.action == "doctor":
        return
    if args.action == "compile":
        return compile_editor()
    if args.action == "setup":
        test()
        stage(args)
        compile_editor()
        return create_level()
    verify_data()
    if not ready():
        raise RuntimeError("No confirmed map. Run setup first.")
    if args.action == "smoke":
        LOGS.mkdir(parents=True,exist_ok=True)
        log = LOGS / ("SurveyTest-" + str(time.time_ns()) + ".log")
        command(EDITOR,PROJECT,MAP_URL,"-game","-unattended","-nop4","-nosplash",
                "-ExecCmds=Automation RunTests Seekerland.Bern.Survey",
                "-TestExit=Automation Test Queue Empty","-abslog="+str(log))
        text = log.read_text(errors="replace")
        if not any("Result={Success}" in line and "Seekerland.Bern.Survey" in line for line in text.splitlines()):
            raise RuntimeError("No successful automation result. Review " + str(log))
        return
    if args.action in ("duel","solo"):
        return play(args.action=="duel")
    command(UAT,"BuildCookRun","-project="+str(PROJECT),"-platform="+TARGET,"-clientconfig=Development",
            "-map="+MAP_URL,"-build","-cook","-stage","-pak","-archive","-nop4","-utf8output",
            "-archivedirectory="+str(ROOT/"Builds"/TARGET))


if __name__ == "__main__":
    try:
        main()
    except (OSError,RuntimeError,ValueError,subprocess.CalledProcessError) as exc:
        sys.exit(str(exc))
