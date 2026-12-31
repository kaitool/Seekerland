"""Near-camera lawn batches, centimetres, including optional Swiss survey inputs."""
import math
import os
from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "Source/Seekerland"
GRID = (SRC / "BernPreview.h").read_text()
GRASS = (SRC / "SLGrass.inl").read_text()
FLORA = (SRC / "SLFlora.inl").read_text()
POND = (SRC / "SLKocherWeiher.inl").read_text()
GEO = Path(os.environ.get("SL_BERN_GEO", ROOT / "Content/Geo/Bern"))
CROWNS = GEO / "crowns.bin"
SPAN, SIDE, SAMPLES = map(int, re.search(
    r'GrassSpan=(\d+),GrassSide=(\d+),GrassSamples=(\d+)', GRASS).groups())


class GrassFinish(unittest.TestCase):
    def test_bounded_ring_wraps_at_negative_district_coordinates(self):
        self.assertEqual(12600 % SPAN, 0)
        self.assertEqual(SIDE % 2, 1)
        self.assertLessEqual((SIDE * SAMPLES) ** 2, 1225)
        def ring(x, y):
            radius = range(-(SIDE // 2), SIDE // 2 + 1)
            return {((x+i) % SIDE + SIDE*((y+j) % SIDE)): (x+i, y+j)
                    for i in radius for j in radius}
        for x, y in [(-130, 42), (-1, -1), (0, 0), (94, 206)]:
            a, b = ring(x, y), ring(x + 1, y)
            self.assertEqual(len(a), SIDE**2)
            self.assertEqual(sum(a[k] != b[k] for k in a), SIDE)
        start, end = map(int, re.search(r'SetCullDistances\((\d+),(\d+)\)', GRASS).groups())
        self.assertLess(start, end)
        self.assertLessEqual(end, SPAN * (SIDE // 2))
        self.assertIn("Old->DestroyComponent()", GRASS)
        self.assertIn("Existing.Tile.IsValid()", GRASS)

    def test_shared_foliage_palette_and_editor_check(self):
        asset = "/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_03_SM"
        paths = GRID.split('TreePaths[]={', 1)[-1].split('};', 1)[0]
        self.assertEqual(re.findall(r'TEXT\("([^"]+)"\)', paths)[9].split('.')[0], asset)
        self.assertIn("+Map=" + asset, (ROOT / 'Config/DefaultEditor.ini').read_text())
        self.assertIn(asset, (ROOT / 'Content/Python/sl_prepare_ground.py').read_text())
        self.assertIn('DistrictAsset<UStaticMesh>(TreePaths[9])', GRASS)
        for costly in ("LoadObject", "SpawnActor", "SetTimer(", "SetMaterial("):
            self.assertNotIn(costly, GRASS)
        for guard in ("NM_DedicatedServer", "SetCanEverAffectNavigation(false)",
                      "SetCollisionEnabled(ECollisionEnabled::NoCollision)",
                      "SetWorldPositionOffsetDisableDistance", "SetCastShadow(false)",
                      "AddInstances(Batch,false,false,false)", "IsLocalController()"):
            self.assertIn(guard, GRASS)

    def test_mixed_plots_keep_the_same_sample_budget(self):
        self.assertIn('(Pick.X+2*Pick.Y)%GrassSide==0', GRASS)
        for x in range(-SIDE, SIDE):
            for y in range(-SIDE, SIDE):
                mixed = [j for j in range(y,y+SIDE) for i in range(x,x+SIDE)
                         if (i+2*j) % SIDE == 0]
                self.assertEqual(len(mixed), SIDE)
                self.assertEqual({j % 2 for j in mixed}, {0,1})
        self.assertRegex(GRASS, r'Plants\.Emplace\([^;]+;\s*\}else Blades\.Emplace')
        self.assertEqual(GRASS.count('LineTraceSingleByObjectType('), 1)
        self.assertIn('Herbs.Get())Old->DestroyComponent()', GRASS)
        self.assertIn('TreePaths[Flowers?10:8]', GRASS)

    def test_rotated_clumps_clear_stone_and_gravel(self):
        small, growth = map(float, re.search(
            r'Scale=\(([\d.]+)\+([\d.]+)\*Tuft\)/Width', GRASS).groups())
        radius = (small+growth)/math.sqrt(2)
        self.assertGreater(small+growth, SPAN/SAMPLES)
        self.assertLess(radius, float(re.search(r'Verge=([\d.]+)', GRASS)[1]))
        limits = tuple(map(float, re.search(
            r'Q.X\+146039.\)<([\d.]+).*Q.Y-2241.\)<([\d.]+)', FLORA).groups()))
        rim = POND.split('FEdgePoint Rim[]={')[1].split('};')[0]
        for x,y in re.findall(r'\{(-?\d+),(-?\d+),',rim):
            self.assertLess(abs(int(x))+radius,limits[0])
            self.assertLess(abs(int(y))+radius,limits[1])

    def test_ground_and_hardscape_filter(self):
        self.assertIn("ReservePaving(FIntPoint(X,Y),Layer)", GRID)
        self.assertIn("DecorBase.Get()==Mesh && Decor->Street", GRASS)
        self.assertIn("Job.Base.Get()==Mesh", GRASS)
        self.assertIn("LastWorkFrame!=GFrameCounter", GRID.split("void Stream()", 1)[1])
        self.assertEqual(GRID.count("StreamGrass(W);"), 1)
        for gate in ("Hit.GetComponent()!=Mesh", "Hit.FaceIndex<0", "Ground->ProcIndexBuffer",
                     "Aare::Surface(", "InRoad(", "FloraPaving(Top)", "NearestSeat(",
                     "FMath::ComputeBaryCentric2D", "A.UV1.X", "Leaf<.52"):
            self.assertIn(gate, GRASS)
        path = FLORA.split('static const FVector Path[]={', 1)[1].split('};', 1)[0]
        axis = [tuple(map(int, p)) for p in re.findall(r'\{(-?\d+),(-?\d+),0\}', path)]
        self.assertGreaterEqual(len(axis), 8)
        ribbon = FLORA.split('PathPoints[][3]={', 1)[1].split('};', 1)[0]
        def distance(p, a, b):
            dx, dy = b[0] - a[0], b[1] - a[1]
            u = ((p[0]-a[0])*dx + (p[1]-a[1])*dy)/(dx**2+dy**2)
            t = min(1, max(0, u))
            return math.dist(p, (a[0]+dx*t, a[1]+dy*t))
        for x, y in re.findall(r'\{(-?[\d.]+),(-?[\d.]+),', ribbon):
            p = (float(x)-116100, float(y)+38200)
            if (p[0] < -115947-116 or math.dist(p, (-110400,41645)) < 508-116 or
                    math.dist(p, (-111050,41250)) < 443-116):
                continue
            self.assertLess(min(distance(p, a, b) for a, b in zip(axis, axis[1:])), 305-116)

    @unittest.skipUnless(CROWNS.is_file(), "optional Bern canopy raster")
    def test_green_candidates_at_distinct_camera_sites(self):
        data = CROWNS.read_bytes()
        self.assertEqual(data[:4], b"SLC1")
        for x, y in [(-115360, 38200), (-129930, 46250), (-142515, 82347)]:
            i = 8 + round(x/200) + 1000 + 1500*(round(y/200)+250)
            samples = [data[i+a+1500*b] for a in range(-7, 8) for b in range(-7, 8)]
            self.assertGreater(sum(s >= .52*255 for s in samples), 50)


if __name__ == '__main__':
    unittest.main()
