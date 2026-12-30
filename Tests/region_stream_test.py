"""Bern survey and streaming invariants. Set SL_BERN_GEO to test other local survey files."""
import math
import os
from pathlib import Path
import re
import struct
import unittest


ROOT = Path(__file__).resolve().parents[1]
GEO = Path(os.environ.get('SL_BERN_GEO', ROOT / 'Content/Geo/Bern'))
GRID = (ROOT / 'Source/Seekerland/BernPreview.h').read_text()
SMOKE = (ROOT / 'Source/Seekerland/SLAutomation.cpp').read_text()
STREAM = GRID.split('void Stream()', 1)[1].split('inline TWeakPtr<FGrid> Active', 1)[0]
LOAD = GRID.split('bool Load(FCell& C', 1)[1].split('void DetailCell(', 1)[0]
REQUIRED = GRID.split('static bool Required(', 1)[1].split('bool Focus(', 1)[0]
START = tuple(map(float, re.search(r'StartPoint\{([-\d]+),([-\d]+),0\}', GRID).groups()))
BOOT = float(re.search(r'FMath::Square\(([\d.]+)\)', REQUIRED)[1])
PREFETCH = float(re.search(r'Best=FMath::Square\(([\d.]+)\)', STREAM)[1])
URGENT = float(re.search(r'Best<FMath::Square\(([\d.]+)\)', STREAM)[1])
PINNED = {(-37800, -25200), (-63000, -12600), (-63000, 0)}


def index(path):
    """Read SL01 section sizes, skipping vertices and triangles in place."""
    locations = set()
    with path.open('rb') as f:
        magic, n = struct.unpack('<4sI', f.read(8))
        if magic != b'SL01' or n not in (16, 128, 576):
            raise ValueError('Unsupported survey')
        for _ in range(n):
            origin = struct.unpack('<ii', f.read(8))
            if origin in locations:
                raise ValueError(f'Duplicate survey origin {origin}')
            locations.add(origin)
            for section in range(3):
                nv, ni = struct.unpack('<II', f.read(8))
                if nv > 500000 or ni % 3 or (not section and not ni) or bool(nv) != bool(ni):
                    raise ValueError((origin, section, nv, ni))
                f.seek(nv*32 + ni*4, 1)
        if f.tell() != path.stat().st_size:
            raise ValueError('Survey extent mismatch')
    return locations


def ring(origins, radius):
    result = set()
    for x, y in origins:
        center = (x+6300, y+6300)
        if max(map(abs, center)) < 25200 or (x, y) in PINNED or math.dist(center, START) <= radius:
            result.add((x, y))
    return result


class Survey(unittest.TestCase):
    def test_owners_and_required_cells_are_independent_of_prefetch(self):
        self.assertNotIn('Expected survey cells', SMOKE)
        self.assertNotRegex(SMOKE, r'Cells\s*==\s*\d+')
        self.assertNotIn('TActorIterator<AActor>', SMOKE)
        self.assertIn('Locations.Contains(FIntPoint(X,Y))', GRID)
        self.assertIn('if(!Required(C,P,Boot))continue;', GRID)
        self.assertIn('C.bCore || C.bLandmark', REQUIRED)
        for check in ('GridFor(World)', 'PreviewCells.Find(', 'Cells->Num(),Declared',
                      'FGrid::Required(Cell,SLRegion::FGrid::StartPoint,true)',
                      'if (!Owner && !Mandatory) continue;', 'Owners.Num(),Loaded',
                      'Ready,Required', 'Mesh->IsRegistered()', 'Mesh->GetMaterial(0)',
                      'Ground->bEnableCollision', 'Mesh->IsPhysicsStateCreated()',
                      'ECC_Pawn)==ECR_Block', 'ECC_Camera)==ECR_Block', 'SL_SURVEY declared='):
            self.assertIn(check, SMOKE)

    @unittest.skipUnless((GEO/'region.bin').is_file(), 'local Bern region unavailable')
    def test_actual_start_ring(self):
        cells = index(GEO/'region.bin')
        start = ring(cells, BOOT)
        streamed = ring(cells, PREFETCH)
        self.assertLessEqual(start, streamed)
        if len(cells) == 576:
            self.assertEqual((len(start), len(streamed)), (46, 65))
            self.assertLessEqual(PINNED, start)
            # The old fixed count could not catch an unrelated cell replacing a mandatory one.
            wrong = (start - {(-63000, 0)}) | {min(streamed - start)}
            self.assertEqual(len(wrong), len(start))
            self.assertFalse(start <= wrong)

    @unittest.skipUnless((GEO/'preview.bin').is_file(), 'local Bern preview unavailable')
    def test_static_preview(self):
        preview = index(GEO/'preview.bin')
        # Both stage and stage --full emit a preview. Only the central 16
        # cells are guaranteed resident for the smaller of the two packages.
        self.assertIn(len(preview), (16, 128))
        core = {(x, y) for x in range(-25200,25200,12600) for y in range(-25200,25200,12600)}
        self.assertTrue(core <= ring(preview, BOOT))

    def test_collision_precedes_optional_work(self):
        apron = float(re.search(r'Abs\(P.X-C.Centre.X\)>([\d.]+)', REQUIRED)[1])
        self.assertGreater(URGENT, math.sqrt(2)*apron)
        self.assertIn('if(!Load(C,!Boot)) return false;', GRID)
        self.assertIn('Mesh->bUseAsyncCooking = false;', LOAD)
        self.assertLess(LOAD.index('FinishBernCollision'), LOAD.index('Mesh->RegisterComponent()'))
        self.assertLess(STREAM.index('Load(*Next)'), STREAM.index('Before<NextOptionalAt'))
        self.assertIn('(!Next || Best>=FMath::Square(15000.))', STREAM)
        self.assertIn('SL_CELL_COST', LOAD)

    def test_expensive_tile_cannot_immediately_schedule_another_optional_tile(self):
        # Kornhaus sample. 34.86 ms spent loading one tile, then another timer 15 ms later.
        delay = re.search(r'if\(Cost>=([\d.]+)\).*Clamp\(([\d.]+)\*Cost,([\d.]+),([\d.]+)\)', GRID)
        threshold, scale, minimum, maximum = map(float, delay.groups())
        self.assertLessEqual(threshold, .03486)
        for cost in (.03486, .23053):
            cooldown = min(max(cost*scale, minimum), maximum)
            self.assertGreater(cooldown, .015)
            self.assertLess(cooldown, .150)
        self.assertIn('EndTileWork(Before,After)', STREAM)
        self.assertIn('LastWorkFrame==GFrameCounter || Before<NextOptionalAt', STREAM)

    def test_one_worker_and_no_road_fallback_on_travel(self):
        pump = GRID.split('void PumpDecor()', 1)[1].split('bool Load(FCell& C', 1)[0]
        self.assertIn('if(LastWorkFrame==GFrameCounter)return;', pump)
        self.assertIn('while(!Decor && !RoadQueue.IsEmpty())', pump)
        self.assertIn('!Base->IsRegistered() || !IsValid(Base->GetOwner())', pump)
        self.assertIn('QueueRoad(Mesh,P,Indices,X,Y)', LOAD)
        self.assertIn('Vtx=MoveTemp(Pending.Points),Ix=MoveTemp(Pending.Indices)', pump)
        self.assertNotIn('DecorTask.Wait', GRID)
        self.assertNotIn('UMaterialInstanceDynamic::Create', GRID.split('void ApplyLines(', 1)[1].split('void PumpDecor()', 1)[0])


if __name__ == '__main__':
    unittest.main()
