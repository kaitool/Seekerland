"""Native UE 5.9.0 build, map creation, play and packaging entry point."""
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
DEFAULT = "/Users/Shared/Epic Games/UE_5.9" if MAC else r"C:\Program Files\Epic Games\UE_5.9"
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


SHADER = """#include <metal_stdlib>
using namespace metal;
kernel void sl_probe(device float* output [[buffer(0)]], uint i [[thread_position_in_grid]]) {
    output[i] = 1.0f;
}
"""


def version_key(text):
    parts = [int(i) for i in text.split(".")]
    return tuple((parts + [0, 0])[:3])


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
    expect([info.get(k+"Version") for k in ("Major","Minor","Patch")] == [5,9,0], "UE 5.9.0")
    expect(os.access(ROOT,os.W_OK), "Writable project root")
    if MAC:
        ENV.setdefault("DEVELOPER_DIR", "/Applications/Xcode.app/Contents/Developer")
        def probe(*args):
            run = subprocess.run(args,env=ENV,capture_output=True,text=True)
            return run.stdout.strip() if not run.returncode else ""
        installed = probe("xcodebuild","-version")
        match = re.search(r"Xcode (\d+\.\d+(?:\.\d+)?)", installed)
        sdk = ENGINE / "Config/Apple/Apple_SDK.json"
        if sdk.is_file() and match:
            bounds = json.loads(sdk.read_text(encoding="utf-8-sig"))
            low, high = bounds["MinVersion"], bounds["MaxVersion"]
            expect(version_key(low) <= version_key(match[1]) <= version_key(high),
                   f"UE Xcode range {low}–{high}, found {match[1]}")
        else:
            expect(False, "Full Xcode and engine Apple SDK configuration")
        metal = subprocess.run(
            ["xcrun", "--sdk", "macosx", "metal", "-x", "metal", "-fsyntax-only", "-"],
            input=SHADER, capture_output=True, text=True, env=ENV)
        expect(metal.returncode == 0, "Compile Metal probe via Xcode")
        if metal.returncode:
            print(metal.stderr.strip()[-800:])
    else:
        expect(bool(shutil.which("cl.exe")), "MSVC in a Visual Studio x64 Native Tools prompt")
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
    command(sys.executable, "Tests/start_test.py", legacy, *mode)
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
    if MAP.exists() or MAP.with_suffix(".receipt").exists():
        raise RuntimeError("Unconfirmed map exists. Inspect it in the editor. Back it up and move it before regenerating.")
    script = ROOT / "Content/Python/bootstrap_bern.py"
    LOGS.mkdir(parents=True,exist_ok=True)
    log = LOGS / ("BernSetup-" + str(time.time_ns()) + ".log")
    command(EDITOR,PROJECT,"-ExecutePythonScript="+str(script),"-unattended","-nop4","-nosplash","-abslog="+str(log))
    if not ready() or not log.is_file() or "SL_BERN_MAP_SAVED" not in log.read_text(errors="replace"):
        raise RuntimeError("Map creation did not complete. Check " + str(log))


def prepare_ground():
    # Check the graph source and packages. File existence alone misses regenerated finishes.
    targets = [ROOT / ("Content/Seekerland/Materials/M_Bern" + part +
                       ("_V3.uasset" if part in ("Ufer","Gaskessel","Fahrbahn","Haustein","Becken") else "_V5.uasset" if part in ("Aare","Gassen") else "_V4.uasset"))
               for part in ("Ufer","Aare","Vorplatz","Hallenboden","Gaskessel","Fahrbahn","Markierung","Trottoir","Gassen","Fenstertiefe","Haustein","Becken","Tramlack")]
    def ready():
        return all(p.is_file() and p.stat().st_size > 0 for p in targets)
    script = ROOT / "Content/Python/sl_prepare_ground.py"
    targets.extend(ROOT / ("Content/Seekerland/Materials/M_Bern" + name + "_V3.uasset")
                   for name in ("Shop", "Glass", "DeepGlass"))
    receipt = ROOT / "Saved/BernSurfaces.sha256"

    def signature():
        h = hashlib.sha256()
        for path in [script, script.with_name("sl_art.py"), *targets]:
            h.update(hashlib.sha256(path.read_bytes()).digest())
        return h.hexdigest()

    if (ready() and receipt.is_file() and receipt.read_text().strip() == signature()
            and os.environ.get("SL_CITY_PROPS") != "1"):
        return
    LOGS.mkdir(parents=True, exist_ok=True)
    log = LOGS / ("BernGround-" + str(time.time_ns()) + ".log")
    command(EDITOR, PROJECT, "-ExecutePythonScript=" + str(script),
            "-unattended", "-nop4", "-nosplash", "-abslog=" + str(log))
    if not ready() or not log.is_file() or "SL_UFER_READY" not in log.read_text(errors="replace"):
        raise RuntimeError("Ground preparation failed. Check " + str(log))
    receipt.write_text(signature() + "\n")
    if os.environ.get("SL_CITY_PROPS") == "1":
        for line in log.read_text(errors="replace").splitlines():
            if "SL_CITY_" in line or "SL_PROPS" in line:
                print(line, flush=True)


def test():
    for pattern in ("gtfs_test.py","editor_test.py","runtime_test.py","region_stream_test.py"):
        command(sys.executable,"-B","-m","unittest","discover","-s","Tests","-p",pattern,"-v")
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


def verify_survey_log(text):
    """UE can exit cleanly even when the requested automation test failed."""
    result = re.findall(r"Test Completed\. Result=\{([^}]+)\} Name=\{([^}]+)\} Path=\{([^}]+)\}", text)
    if result != [("Success", "Survey", "Seekerland.Bern.Survey")]:
        raise RuntimeError(f"Expected one successful Bern survey, got {result!r}")
    start = "Test Started. Name={Survey} Path={Seekerland.Bern.Survey}"
    if text.count("Test Started. Name=") != 1 or start not in text or text.count("Test Completed. Result=") != 1:
        raise RuntimeError("Expected one complete survey run")
    end = text.index("Test Completed. Result=")
    counts = re.findall(r"Automation Test Queue Empty (\d+) tests performed\.", text)
    if counts != ["1"] or end > text.index("Automation Test Queue Empty 1 tests performed."):
        raise RuntimeError("Missing or inconsistent test count at end of survey")
    fields = "declared indexed required ready loaded owners registered surfaces blocking".split()
    pattern = r"\bSL_SURVEY " + " ".join(key + r"=(\d+)" for key in fields) + r"\b"
    matches = list(re.finditer(pattern, text))
    if len(matches) != 1 or not text.index(start) < matches[0].start() < end:
        raise RuntimeError("Missing, repeated or misplaced survey counters")
    values = tuple(map(int, matches[0].groups()))
    declared, indexed, required, ready, loaded, owners, registered, surfaces, blocking = values
    if not (0 < required == ready <= loaded <= indexed == declared and
            loaded == owners == registered == surfaces == blocking):
        raise RuntimeError("Inconsistent survey counters " + str(dict(zip(fields, values))))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action",choices=["doctor","stage","test","compile","prepare-ground","setup","solo","duel","smoke","package","check-survey-log"])
    parser.add_argument("--log",type=Path,help="Existing automation log for check-survey-log")
    parser.add_argument("--legacy",type=Path,help="Existing read-only Bern project root instead of downloading survey data")
    parser.add_argument("--full",action="store_true",help="Stage all 128 padded cells")
    args = parser.parse_args()
    if args.action == "check-survey-log":
        if not args.log:
            parser.error("check-survey-log requires --log")
        verify_survey_log(args.log.read_text(errors="replace"))
        print("Seekerland.Bern.Survey passed")
        return
    if args.log:
        parser.error("--log is only valid for check-survey-log")
    if args.legacy:
        args.legacy = args.legacy.expanduser().resolve(strict=True)
    if args.action == "stage":
        return stage(args)
    if args.action == "test":
        return test()
    doctor()
    if args.action == "doctor":
        return
    if args.action == "prepare-ground":
        return prepare_ground()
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
        try:
            verify_survey_log(log.read_text(errors="replace"))
        except RuntimeError as exc:
            raise RuntimeError(f"{exc}. Review {log}") from exc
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
