"""Light budgets and physical fits for the optional Bern shop and platform kit."""
import ast
import math
from pathlib import Path
import re
import unittest


ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "Source" / "Seekerland"
FAB = (SRC / "SLFab.h").read_text()
CAFE = (SRC / "SLCafeWander.inl").read_text()
HALL = (SRC / "SLBahnhofhalle.inl").read_text()
STREET = (SRC / "SLBernStreet.h").read_text()
BAY = (SRC / "SLPerrondetail.inl").read_text()
WAY = (SRC / "SLBahnhofWeg.inl").read_text()
PROP = (SRC / "SLQuartiere.inl").read_text()


class InteriorFinish(unittest.TestCase):
    def test_fixture_budget(self):
        for component in ("USpotLightComponent", "URectLightComponent"):
            factory = FAB.split("NewObject<" + component + ">", 1)[0].rsplit("inline void", 1)[1]
            self.assertIn("FApp::CanEverRender()", factory)
            self.assertIn("NM_DedicatedServer", factory)
        for item in ("SetMaxDrawDistance(Distance)", "SetMaxDistanceFadeRange(", "SetCastShadows(Key)",
                     "ContactShadowLengthInWS=true", "ContactShadowLength=15.f", "ELightUnits::Lumens"):
            self.assertIn(item, FAB)
        self.assertNotIn("SetTimer(", FAB)
        self.assertEqual(CAFE.count("SLFab::Spot("), 2)
        self.assertEqual(BAY.count("SLFab::Strip("), 1)
        self.assertIn("if(WithClock)", BAY.split("SLFab::Strip(")[0])
        self.assertNotIn("385000.f", STREET)
        # The gallery, escalator and lower concourse have short shadow ranges.
        self.assertIn("890.f,4010.f,2430.f,true", STREET)
        self.assertIn("J==2?1540.f:2290.f,J==2", HALL)
        self.assertIn("1630.f,true", STREET)

    def test_track_gravel_uses_the_survey_path_profile(self):
        bed = BAY.split('void PerronTrackBed(', 1)[1].split('void PerronCeiling(', 1)[0]
        self.assertEqual(bed.count('Face(TrackGravel,'), 2)
        self.assertNotIn('Face(Asphalt,', bed)
        profile = STREET.split('if(Id==TrackGravel){', 1)[1].split('if(Id==Asphalt', 1)[0]
        self.assertIn('M_BernUfer_V3', profile)
        self.assertIn('FVector2D(0.,-1.)', profile)
        self.assertIn('Mesh->SetMaterial(Slot,Soil)', profile)
        self.assertIn('B.T,false)', profile)

    def test_cafe_displays_and_spot_cones(self):
        self.assertIn("if(HasMugs && X==741.", CAFE)
        self.assertIn("V(741.+20.*I,-533,3194)", CAFE)
        # Maximum rotated cup extent given its 15 cm width limit.
        for i in (-1, 0, 1):
            a = math.radians(-27 + i * 34)
            r = 7.5 * (abs(math.sin(a)) + abs(math.cos(a)))
            self.assertLess(abs(20*i)+r, 58)
            self.assertLess(r, 15)
        lights = re.findall(r'SLFab::Spot\(Host,At\(V\(([\d,-]+)\)\),At\(V\(([\d,-]+)\)\),\d+\.f,(\d+)\.f', CAFE)
        self.assertEqual(len(lights), 2)
        for origin, end, radius in lights:
            fixture = list(map(float, origin.split(',')))
            focus = list(map(float, end.split(',')))
            self.assertLess(math.dist(fixture, focus), float(radius))
            self.assertLess(fixture[2], 3340)
            self.assertLess(focus[2], fixture[2])

    def test_recycling_stays_inside_original_block(self):
        self.assertIn("Block(X,-148,50,73,25,50);", WAY)
        self.assertIn("if(Visible && !PerronRecycling(X))", WAY)
        self.assertIn("if(!SLFab::Exists(SLFab::Recycling))return false;", BAY)
        self.assertIn("if(R.Y>R.X)Facing.Yaw+=90.;", PROP)
        self.assertIn("DepthLimit/(2.*", PROP)
        self.assertIn("SetCanEverAffectNavigation(false)", PROP)
        self.assertIn("SetCollisionEnabled(ECollisionEnabled::NoCollision)", PROP)
        limits = re.search(r'V\(X,-148,([\d.]+)\),([\d.]+),0.,([\d.]+),([\d.]+)\)', BAY)
        z, h, w, d = map(float, limits.groups())
        # Local Subway FBX bounds, both horizontal conventions, and a wider revision.
        for x, y, height in ((120,42.6,100.62), (42.6,120,100.62), (83,73,119)):
            scale = min(w/max(x,y), d/min(x,y), h/height)
            self.assertLess(max(x,y)*scale, 146)
            self.assertLess(min(x,y)*scale, 50)
            self.assertLess(z+height*scale, 100)

    def test_cold_cafe_counter_is_batched_and_occupied(self):
        station = CAFE.split("auto Ready=[]", 1)[1]
        self.assertIn(".ResolveObject()", station)
        self.assertIn("Mesh && Mesh->GetRenderData()", station)
        for name in ("Machine", "Rack", "Jug", "Kettle", "Saucer", "FCafeKit::Glass"):
            self.assertIn("if(Ready(" + name + "))QuartierProp(" + name, "".join(station.split()))
        self.assertNotRegex(station, r"\b(Block|LoadObject|RequestAsyncLoad)\(")
        for term in ("Demitasse(V(X,-414,3214)", "Beans(V(506,-436,3240))",
                     "Turned(ClearPane,P,6.,13.,9.7)", "Turned(Brass,Vase,", "Turned(Honey,Socket,"):
            self.assertIn(term, station)
        # Collider-free cold-start props in cm. All must fit the original slab,
        # clear the paper stand, and stay out of each other's footprints.
        boxes = [(519,595,-452,-400), (497,516,-448,-410), (415,437,-419,-397),
                 (372,392,-414,-394), (395,415,-440,-420), (449,481,-445,-431),
                 (461,475,-412,-398), (606,620,-439,-425), (604,612,-405,-397)]
        boxes += [(x-6.8, x+6.8, -397.8, -384.2) for x in (509,525,541,581)]
        for i, (left, right, back, front) in enumerate(boxes):
            self.assertTrue(371 < left < right < 632 and -459 < back < front < -381)
            for l, r, b, f in boxes[:i]:
                self.assertTrue(right <= l or r <= left or front <= b or f <= back)

    def test_pendant_focus_and_colour(self):
        self.assertIn("Glow(V(496,-348,3300)", CAFE)
        keys = re.findall(r"SLFab::Spot\(Host,At\(V\(496,-348,(\d+)\)\),At\(V\([^)]+\)\),"
                          r"(\d+)\.f,\d+\.f,(\d+)\.f,\d+\.f,true\)", CAFE)
        self.assertEqual(len(keys), 1)
        z, lm, kelvin = map(int, keys[0])
        self.assertLess(z, 3310 - 11.4)
        self.assertTrue(2500 <= kelvin <= 3000)
        self.assertTrue(4000 <= lm <= 8000)

    def test_city_props_only_enable_instancing_for_meshes(self):
        code = (ROOT/'Content/Python/sl_import_city_props.py').read_text()
        ast.parse(code)
        self.assertIn("if mesh and (model.startswith", code)
        self.assertLess(code.index("used_with_instanced_static_meshes=True"),
                        code.index("edit.recompile_material(material)"))
        self.assertIn("replace_existing=False", code)


if __name__ == "__main__":
    unittest.main()
