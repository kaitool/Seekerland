"""Bern's map-wide look, weather cycle and transactional renderer config update."""
import contextlib
import hashlib
import io
import os
from pathlib import Path
import re
import runpy
import shutil
import subprocess
import tempfile
import unittest
from unittest.mock import Mock, patch


ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "Source/Seekerland"
ENGINE = "Config/DefaultEngine.ini"
PROFILES = "Config/DefaultDeviceProfiles.ini"
CXX = shutil.which("c++") or shutil.which("clang++") or shutil.which("g++")


def settings(path, section):
    # Unreal appends several +CVars entries per section. Last override wins.
    current, values = None, {}
    for line in (ROOT / path).read_text(encoding="utf-8-sig").splitlines():
        line = line.split(";", 1)[0].strip()
        if line.startswith("["):
            current = line
        elif current == "[" + section + "]" and "=" in line:
            if line.startswith("+CVars="):
                line = line[len("+CVars="):]
            key, value = line.split("=", 1)
            values[key.strip()] = value.strip()
    return values


def code(name):
    return "".join(re.sub(r"//[^\n]*", "", (SRC / name).read_text()).split())


class Lighting(unittest.TestCase):
    def test_renderer_defaults_and_device_overrides(self):
        base = settings(ENGINE, "/Script/Engine.RendererSettings")
        for key, value in {"r.DefaultFeature.AutoExposure.ExtendDefaultLuminanceRange": "True",
                           "r.DefaultFeature.Bloom": "True", "r.GenerateMeshDistanceFields": "True",
                           "r.AllowStaticLighting": "False", "r.DynamicGlobalIlluminationMethod": "1",
                           "r.ReflectionMethod": "1", "r.Shadow.Virtual.Enable": "1"}.items():
            self.assertEqual(base[key], value, key)
        target = settings(ENGINE, "/Script/WindowsTargetPlatform.WindowsTargetSettings")
        self.assertEqual(target["DefaultGraphicsRHI"], "DefaultGraphicsRHI_DX12")
        self.assertEqual(target["+D3D12TargetedShaderFormats"], "PCD3D_SM6")
        windows = dict(base, **settings(PROFILES, "Windows DeviceProfile"))
        mac = dict(base, **settings(PROFILES, "Mac DeviceProfile"))
        self.assertEqual(windows["r.DynamicGlobalIlluminationMethod"], "1")
        for key, win, metal in (("r.ReflectionMethod", "1", "2"), ("r.Shadow.Virtual.Enable", "1", "0"),
                                ("sg.GlobalIlluminationQuality", "3", "1"), ("sg.ShadowQuality", "3", "2"),
                                ("sg.ReflectionQuality", "3", "2")):
            self.assertEqual((windows[key], mac[key]), (win, metal), key)
        self.assertEqual(mac["r.Nanite"], "0")
        self.assertEqual(mac["r.Shadow.CSM.MaxCascades"], "2")
        self.assertEqual(mac["r.SSR.Quality"], "3")
        self.assertEqual(mac["r.SSR.HalfResSceneColor"], "0")
        self.assertLess(int(mac["r.ScreenPercentage"]), int(windows["r.ScreenPercentage"]))

    def test_one_global_grade_without_camera_reapplication(self):
        field = code("SLField.cpp").split("if(bSurveyLoaded){")[-1]
        spawn = "SpawnActor<APostProcessVolume>"
        self.assertEqual(field.count(spawn), 1)
        guard = "if(FApp::CanEverRender()&&GetNetMode()!=NM_DedicatedServer)"
        self.assertIn(guard, field.split(spawn)[0])
        for term in ("Look->bUnbound=true;", "Look->Priority=-10.f;", "Look->BlendWeight=1.f;",
                     "Look->bEnabled=true;", "ASLRunner::ConfigureBernView(Look->Settings);"):
            self.assertIn(term, field)
        runner = code("SLRunner.cpp")
        self.assertEqual(runner.count("ConfigureBernView("), 1)
        grade = runner.split("ASLRunner::ConfigureBernView(")[1].split("}")[0]
        actual = dict(re.findall(r"Grade\.(\w+)=([^;]+);", grade))
        for key in actual:
            if not key.startswith("bOverride_"):
                self.assertEqual(actual["bOverride_" + key], "true", key)
        for key, value in {"AutoExposureMethod": "AEM_Histogram",
                           "AutoExposureMinBrightness": "4.f", "AutoExposureMaxBrightness": "13.5f",
                           "HistogramLogMin": "-4.f", "HistogramLogMax": "16.f", "AutoExposureBias": "-.17f",
                           "ColorContrast": "FVector4(1.f,1.f,1.f,1.095f)",
                           "ColorSaturation": "FVector4(1.f,1.f,1.f,.957f)",
                           "AmbientOcclusionIntensity": "1.04f", "AmbientOcclusionRadiusInWS": "true",
                           "AmbientOcclusionRadius": "68.f", "ScreenSpaceReflectionQuality": "85.f",
                           "BloomIntensity": ".235f", "BloomThreshold": "1.38f"}.items():
            self.assertEqual(actual[key], value, key)

    def test_reuse_sky_once_and_refresh_from_server_clock(self):
        weather = code("SLWeather.h")
        build = weather.split("inlineboolBuildSurvey(")[1]
        self.assertIn("NM_DedicatedServer||!FApp::CanEverRender())returnBuildBern(", build.split("B.BuildSky")[0])
        self.assertEqual(build.count("B.BuildSky(Clock)"), 1)
        self.assertLess(build.index("B.BuildSky("), build.index("CreateWeakLambda(Clock,"))
        self.assertIn("SetTimer(Handle,Refresh,.5f,true)", build)
        self.assertEqual(build.count('B.Apply(Clock->GetServerWorldTimeSeconds(),Clock->ActorHasTag(TEXT("SL_Dusk")))'), 2)
        for actor, var in (("AVolumetricCloud", "Bank"), ("AExponentialHeightFog", "Fog")):
            spawn = f"SpawnActor<{actor}>"
            self.assertEqual(weather.count(spawn), 1)
            self.assertIn(f"TActorIterator<{actor}>", weather.split(spawn)[0])
            self.assertIn(f"if(!{var}){var}=World->{spawn}", weather)
        for term in ("SetViewSampleCountScale(.58f)", "SetReflectionViewSampleCountScale(.20f)",
                     'TEXT("Cloud_GlobalCoverage")', 'BaseCoverage+.048f+.17f*S.CloudCover,-1.f,1.f',
                     'SetDirectionalInscatteringColor(FLinearColor(.018f,.014f,.010f))',
                     "SetFogMaxOpacity(.32f)", "SetVolumetricFog(false)", "SetStartDistance(4200.f)",
                     "SetFogDensity(S.HazeDensity)", "SetFogInscatteringColor(", "SetDirectionalInscatteringColor(",
                     "bDusk?FRotator(-5.5,7.,0.):FRotator(-24.,-47.,0.)",
                     "FLinearColor(1.f,.902f+.043f*S.CloudCover,.787f+.082f*S.CloudCover)",
                     "SetIntensity(bDusk?260.f:S.SunLux*.98f)", "SetIntensity(S.SkyScale*",
                     "std::fmod(std::max(0.0,ServerSeconds)+232.0,420.0)", "AtPhase(Phase)"):
            self.assertIn(term, weather)

    @unittest.skipUnless(CXX, "C++17 required to evaluate the production weather cycle")
    def test_full_cycle_at_actual_timer_cadence(self):
        result = subprocess.run([CXX, "-std=c++17", "-fsyntax-only", "-I", str(SRC), "-x", "c++", "-"],
                                capture_output=True, text=True, input="""
#include "SeekerAtmosphere.h"
using SLWeather::AtPhase;
constexpr bool valid_cycle() {
    auto prev = AtPhase(420.f);
    for (int i = 0; i <= 840; ++i) {
        auto s = AtPhase(i * .5f);
        if (!(s.CloudCover >= 0 && s.CloudCover <= 1 && s.SunLux >= 6500 && s.SunLux <= 28000 &&
              s.SkyScale > .8f && s.SkyScale <= 1 && s.HazeDensity > .0029f && s.HazeDensity < .0081f &&
              s.Soil >= 0 && s.Soil <= 1 && s.Roof >= 0 && s.Roof <= 1 && s.Stone >= 0 && s.Stone <= 1))
            return false;
        auto lux = s.SunLux - prev.SunLux, haze = s.HazeDensity - prev.HazeDensity;
        if (lux < -200 || lux > 200 || haze < -.00007f || haze > .00007f) return false;
        prev = s;
    }
    return true;
}
static_assert(valid_cycle());
constexpr auto clear = AtPhase(0), cloudy = AtPhase(95), rain = AtPhase(150), start = AtPhase(232);
static_assert(clear.SunLux > cloudy.SunLux && cloudy.SunLux > rain.SunLux);
static_assert(clear.HazeDensity < cloudy.HazeDensity && cloudy.HazeDensity < rain.HazeDensity);
static_assert(start.SunLux > rain.SunLux && start.Soil > .9f && start.Stone > .5f);
static_assert(AtPhase(420).SunLux == clear.SunLux && AtPhase(420).HazeDensity == clear.HazeDensity);
""")
        self.assertEqual(result.returncode, 0, result.stderr)


class ConfigUpdate(unittest.TestCase):
    old = b"[Renderer]\nBloom=False\n"
    new = b"[Renderer]\nBloom=True\n"
    local = b"\n[/Script/AndroidFileServerEditor.AndroidFileServerRuntimeSettings]\r\nDevice=local\r\n"

    def setUp(self):
        # Load functions only. All paths and hashes below belong to a private fixture.
        updater = runpy.run_path(os.environ.get("SL_TEST_UPDATER", str(ROOT / "Tools/bern_update.py")))
        self.plan, self.install = updater["plan"], updater["install"]
        self.split, self.managed = updater["split_engine_settings"], updater["managed_digest"]
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        base = Path(temp.name).resolve()
        self.src, self.dst = base / "patch", base / "game"
        for folder in (self.src, self.dst):
            (folder / "Config").mkdir(parents=True)
        (self.dst / "Saved").mkdir()
        (self.src / ENGINE).write_bytes(self.new + self.local.replace(b"local", b"foreign"))
        (self.dst / ENGINE).write_bytes(self.old + self.local)
        (self.src / PROFILES).write_bytes(b"[Mac DeviceProfile]\n")
        files = {ENGINE: (self.sha(self.old), self.sha(self.new)),
                 PROFILES: (None, self.sha((self.src / PROFILES).read_bytes()))}
        self.verify = Mock()
        fixture = patch.dict(self.plan.__globals__, FILES=files, INTERMEDIATE={}, verify_exploration=self.verify)
        fixture.start()
        self.addCleanup(fixture.stop)

    @staticmethod
    def sha(data):
        return hashlib.sha256(data).hexdigest()

    def apply(self, changes):
        with contextlib.redirect_stdout(io.StringIO()):
            self.install(self.src, self.dst, changes)

    def test_only_the_final_device_section_is_unmanaged(self):
        engine = self.dst / ENGINE
        raw = engine.read_bytes()
        self.assertEqual(self.split(raw), (self.old, self.local))
        self.assertEqual(self.split(self.old), (self.old, b""))
        self.assertEqual(self.managed(ENGINE, engine), self.sha(self.old))
        self.assertEqual(self.managed(PROFILES, engine), self.sha(raw))
        for changed in (raw + b"  [More]\nX=1\n", raw + self.local, self.old + b"[Other]\n"):
            self.assertEqual(self.split(changed), (changed, b""))
            engine.write_bytes(changed)
            with self.assertRaises(SystemExit):
                self.plan(self.src, self.dst)
            self.assertEqual(engine.read_bytes(), changed)

    def test_install_keeps_local_bytes_and_never_imports_source_device_settings(self):
        changes = self.plan(self.src, self.dst)
        self.assertEqual(changes, {ENGINE: self.sha(self.old + self.local), PROFILES: None})
        self.apply(changes)
        self.verify.assert_called_once_with(self.dst)
        self.assertEqual((self.dst / ENGINE).read_bytes(), self.new + self.local)
        self.assertEqual((self.dst / PROFILES).read_bytes(), (self.src / PROFILES).read_bytes())
        backup, = (self.dst / "Saved").iterdir()
        self.assertEqual((backup / ENGINE).read_bytes(), self.old + self.local)
        self.assertFalse(self.plan(self.src, self.dst))
        (self.dst / ENGINE).write_bytes(self.old)
        self.apply(self.plan(self.src, self.dst))
        self.assertEqual((self.dst / ENGINE).read_bytes(), self.new)

    def test_device_input_mappings_are_accepted_only_in_place(self):
        name = "Config/DefaultInput.ini"
        expected = ("[/Script/Engine.InputSettings]\n"
                    "DefaultPlayerInputClass=/Script/EnhancedInput.EnhancedPlayerInput\n"
                    "DefaultInputComponentClass=/Script/EnhancedInput.EnhancedInputComponent\n")
        file = self.dst / name
        file.write_text(expected + "Device=local\n")
        with patch.dict(self.plan.__globals__, FILES={name: (None, self.sha(expected.encode()))}):
            self.assertFalse(self.plan(self.dst, self.dst))
            with self.assertRaises(SystemExit):
                self.plan(self.dst, self.src)
            file.write_text(expected + "DefaultPlayerInputClass=Unknown\n")
            with self.assertRaises(SystemExit):
                self.plan(self.dst, self.dst)

    def test_suffix_change_after_preflight_stops_install(self):
        changes = self.plan(self.src, self.dst)
        concurrent = self.old + self.local + b"New=1\r\n"
        (self.dst / ENGINE).write_bytes(concurrent)
        with self.assertRaises(SystemExit):
            self.apply(changes)
        self.assertEqual((self.dst / ENGINE).read_bytes(), concurrent)
        self.assertFalse((self.dst / PROFILES).exists())
        self.verify.assert_not_called()

    def test_failed_verification_rolls_back_existing_and_new_files(self):
        def fail(root):
            self.assertEqual((root / ENGINE).read_bytes(), self.new + self.local)
            self.assertTrue((root / PROFILES).is_file())
            raise SystemExit("deliberate verification failure")

        self.verify.side_effect = fail
        with self.assertRaisesRegex(SystemExit, "deliberate verification failure"):
            self.apply(self.plan(self.src, self.dst))
        self.assertEqual((self.dst / ENGINE).read_bytes(), self.old + self.local)
        self.assertFalse((self.dst / PROFILES).exists())
        backup, = (self.dst / "Saved").iterdir()
        self.assertEqual((backup / ENGINE).read_bytes(), self.old + self.local)

    def test_rollback_preserves_edits_after_replacement(self):
        concurrent = self.new + self.local + b"Changed=1\r\n"

        def edit(root):
            (root / ENGINE).write_bytes(concurrent)
            raise OSError("deliberate write failure")

        self.verify.side_effect = edit
        with self.assertRaisesRegex(OSError, "deliberate write failure"):
            self.apply(self.plan(self.src, self.dst))
        self.assertEqual((self.dst / ENGINE).read_bytes(), concurrent)
        self.assertFalse((self.dst / PROFILES).exists())


if __name__ == "__main__":
    unittest.main()
