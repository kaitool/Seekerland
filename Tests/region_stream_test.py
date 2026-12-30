"""Bern survey and streaming invariants. Set SL_BERN_GEO to test other local survey files."""
import math
import os
from pathlib import Path
import re
import struct
import unittest
from itertools import product


ROOT = Path(__file__).resolve().parents[1]
GEO = Path(os.environ.get('SL_BERN_GEO', ROOT / 'Content/Geo/Bern'))
GRID = (ROOT / 'Source/Seekerland/BernPreview.h').read_text()
SMOKE = (ROOT / 'Source/Seekerland/SLAutomation.cpp').read_text()
STREAM = GRID.split('void Stream()', 1)[1].split('inline TWeakPtr<FGrid> Active', 1)[0]
LOAD = GRID.split('bool Load(FCell& C', 1)[1].split('void DetailCell(', 1)[0]
REQUIRED = GRID.split('static bool Required(', 1)[1].split('bool Focus(', 1)[0]
PUMP = GRID.split('void PumpDecor()', 1)[1].split('bool Load(FCell& C', 1)[0]
FOCUS = GRID.split('inline bool Focus(UWorld*', 1)[1].split('inline bool BuildBern(', 1)[0]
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


def ring(origins, radius, static_preview=False):
    if static_preview and 'C.bStaticPreview' in REQUIRED:
        return set(origins)
    result = set()
    for x, y in origins:
        center = (x+6300, y+6300)
        if max(map(abs, center)) < 25200 or (x, y) in PINNED or math.dist(center, START) <= radius:
            result.add((x, y))
    return result


class Survey(unittest.TestCase):
    def test_index_rejects_unpaired_geometry_before_travel(self):
        indexer=GRID.split('bool Index(bool StaticPreview)',1)[1].split('R.Seek(R.Tell()+',1)[0]
        self.assertIn('(S==0 && !M)',indexer)
        self.assertIn('((N==0)!=(M==0))',indexer)

    def test_recurring_grid_timers_expire_with_world_on_travel(self):
        setup = GRID.split('inline bool BuildBern(', 1)[1]
        self.assertNotIn('CreateLambda([Grid]', setup)
        callbacks = re.findall(r'FTimerDelegate::CreateWeakLambda\(World,\[Grid\]\(\)\{\s*Grid->(\w+)\(', setup)
        self.assertCountEqual(callbacks, ['Stream','PumpDecor'])
        self.assertIn('inline TWeakPtr<FGrid> Active;', GRID)
        self.assertIn('TWeakObjectPtr<UWorld>,TWeakPtr<FGrid>> EditorGrids', GRID)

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
        self.assertIn(len(preview), (16, 128))
        self.assertEqual(ring(preview, BOOT, static_preview=True), preview)

    def test_full_and_small_preview_without_stream_timer(self):
        # Reproduce both export lattices even when the local preview is the small one.
        self.assertIn('Grid->Index(!Regional)', GRID)
        self.assertIn('C.bStaticPreview=StaticPreview', GRID)
        self.assertIn('C.bCore || C.bLandmark || C.bStaticPreview', REQUIRED)
        self.assertIn('C.bStaticPreview) DetailCell(C)', LOAD)
        self.assertNotIn('WITH_DEV_AUTOMATION_TESTS', GRID.split('inline TWeakPtr<FGrid> Active', 1)[1])
        self.assertIn('if(!Regional)SLRegion::PreviewCells.Add(', GRID)
        self.assertIn('PreviewCells.Find(TWeakObjectPtr<UWorld>(W))', FOCUS)
        for guard in ('Owner->GetWorld()!=W', 'Mesh->IsRegistered()', 'Mesh->IsPhysicsStateCreated()',
                      'Mesh->IsQueryCollisionEnabled()', 'ECC_Pawn)==ECR_Block'):
            self.assertIn(guard, FOCUS)
        halves = list(map(float, re.findall(r'Abs\(P\.[XY]-C\.Centre\.[XY]\)>([\d.]+)', FOCUS)))
        self.assertEqual(halves, [6300, 6300])
        for w, d in ((2, 2), (8, 4)):
            origins = {(x*12600, y*12600) for x in range(-w, w) for y in range(-d, d)}
            loaded = ring(origins, BOOT, static_preview=True)
            self.assertEqual(loaded, origins)
            self.assertEqual(len(origins - ring(origins, BOOT)), 82 if w == 8 else 0)
            def covered(east, south):
                return any(abs(east-x-6300) <= halves[0] and abs(south-y-6300) <= halves[1] for x,y in loaded)
            for x,y in origins:
                self.assertTrue(covered(x+6300, y+6300))
            self.assertFalse(covered(w*12600+1, 0))
            self.assertFalse(covered(0, -d*12600-1))
            loaded.remove((-w*12600, -d*12600))
            self.assertFalse(covered(-w*12600+6300, -d*12600+6300))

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
        self.assertIn('if(LastWorkFrame==GFrameCounter)return;', PUMP)
        self.assertIn('while(!Decor && !RoadQueue.IsEmpty())', PUMP)
        self.assertIn('!Base->IsRegistered() || !IsValid(Base->GetOwner())', PUMP)
        self.assertIn('QueueRoad(Mesh,P,Indices,X,Y)', LOAD)
        self.assertIn('Vtx=MoveTemp(Pending.Points),Ix=MoveTemp(Pending.Indices)', PUMP)
        self.assertNotIn('DecorTask.Wait', GRID)
        self.assertNotIn('UMaterialInstanceDynamic::Create', GRID.split('void ApplyLines(', 1)[1].split('void PumpDecor()', 1)[0])

    def test_recovery_allows_collision_and_makes_progress_at_low_fps(self):
        self.assertIn('PaceVisuals(W,SweepStart)',STREAM)
        self.assertIn('PaceVisuals(WeakWorld.Get(),Start)',PUMP)
        self.assertIn('SweepStart>=NextOptionalAt',STREAM)
        self.assertIn('if(Dropped && SweepMs>=1.8)EndTileWork',STREAM)
        self.assertLess(STREAM.index('Load(*Next)'),STREAM.index('Before<NextOptionalAt'))
        limit,delay,hold,scale=map(float,re.search(
            r'GetDeltaSeconds\(\)>([\d.]+)f.*?NextOptionalAt,Now\+([\d.]+).*?NextRecoveryAt=Now\+FMath::Max\(([\d.]+),([\d.]+)\*',
            GRID,re.S).groups())
        for dt in (1/120,1/60,1/30,1/25,1/15,.12,.21,.3):
            recovery=optional=0
            frames=[]
            for i in range(200):
                now=i*dt
                if dt>limit and now>=recovery:
                    optional=max(optional,now+delay)
                    recovery=now+max(hold,scale*dt)
                frames.append(now>=optional)
            self.assertEqual(frames[0],dt<=limit)
            self.assertGreater(sum(frames),95)

    def test_bulk_reader_preserves_vertex_and_index_boundaries(self):
        self.assertLess(LOAD.index('R.TotalSize()-R.Tell() < 32LL*N + 4LL*M'),LOAD.index('VertexBytes=Bytes.GetData()'))
        self.assertIn('R.Seek(R.Tell()+32LL*N)',LOAD)
        self.assertIn('FMemory::Memcpy(V,VertexBytes+I*sizeof(V),sizeof(V))',LOAD)
        self.assertIn('for (float A : V) if (!FMath::IsFinite(A))',LOAD)
        self.assertIn('if (!P.IsValidIndex(Index)) return Abort()',LOAD)
        self.assertNotIn('R.Serialize(V,sizeof(V))',LOAD)
        # Simulate the unaligned offset of an embedded SL01 section.
        records=[tuple(float(i+j) for j in range(8)) for i in range(73)]
        raw=b'abc'+b''.join(struct.pack('<8f',*v) for v in records)+struct.pack('<3i',0,12,72)
        self.assertEqual(records,[struct.unpack_from('<8f',raw,3+32*i) for i in range(len(records))])
        self.assertEqual(struct.unpack_from('<3i',raw,3+32*len(records)),(0,12,72))

    def test_approach_order_after_travel(self):
        self.assertIn('RoadQueue.StableSort(', GRID)
        self.assertIn('A.Distance2<B.Distance2', GRID)
        self.assertIn('PrioritiseRoads(MakeArrayView(&P,1))', GRID)
        self.assertIn('PrioritiseRoads(Players)', STREAM)
        self.assertIn('FMath::Min(Job.Distance2,FVector::DistSquared2D(P,Centre))', GRID)
        self.assertIn('MoveTemp(RoadQueue[0])', PUMP)
        self.assertNotIn('RoadQueue.Reset(', GRID)
        self.assertIn('PreferTrim=AllowTrim && (!Next || (TrimCell && TrimDist<Best) || (Grove && Near<Best))', STREAM)
        self.assertIn('Buildings=PreferTrim && TrimCell', STREAM)
        self.assertIn('Trees=PreferTrim && !Buildings && Grove', STREAM)
        # The landing tile comes first even if the last trip had two unpainted tiles.
        arrival = (-115223, -18071)
        pending = [(0, 63000), (-12600, 63000), (-113400, -25200), (-126000, -25200)]
        ordered = sorted(pending, key=lambda xy: math.dist(arrival, (xy[0]+6300, xy[1]+6300)))
        self.assertEqual(ordered[0], (-126000, -25200))
        self.assertCountEqual(ordered, pending)

    def test_remote_jobs_do_not_hold_up_new_collision_or_erase_return_trip(self):
        radius = float(re.search(r'RoadQueue\[0\].Distance2<=FMath::Square\(([\d.]+)\)', GRID)[1])
        eviction = float(re.search(r'else if\(D>FMath::Square\(([\d.]+)\)', STREAM)[1])
        self.assertEqual(radius, eviction)
        self.assertGreater(radius, PREFETCH)
        self.assertLess(PUMP.index('if(!RoadReady())break;'), PUMP.index('MoveTemp(RoadQueue[0])'))
        self.assertIn('if(Decor || !DelayedGroves.IsEmpty() || RoadReady())', STREAM)
        self.assertNotIn('!RoadQueue.IsEmpty()){\n            if(Next', STREAM)
        self.assertIn('return !Base || !Base->IsRegistered() || !IsValid(Base->GetOwner())', GRID)
        west = (-115223, -18071)
        south = (3000, 155400)
        pending = [(-119700, -18900), (6300, 157500)]
        def visible(*players):
            return [cell for cell in pending if min(math.dist(cell, p) for p in players) <= radius]
        self.assertEqual(visible(west), pending[:1])
        self.assertEqual(visible(south), pending[1:])
        self.assertEqual(visible(west, south), pending)
        self.assertEqual(visible((0, 0)), [])
        self.assertEqual(visible(west), pending[:1])

    def test_painter_takes_original_buffers_after_collision_section_copy(self):
        self.assertIn('Pending.Points=MoveTemp(Points); Pending.Indices=MoveTemp(Indices);', GRID)
        self.assertNotIn('Pending.Points=Points;', GRID)
        self.assertLess(LOAD.index('Mesh->CreateMeshSection(S,P,SplitGround?PlazaRemainder:Indices'),
                        LOAD.index('QueueRoad(Mesh,P,Indices,X,Y)'))
        self.assertEqual(LOAD.count('SplitGround=true;'), 2)
        self.assertIn('if(J)PlazaRemainder.Append(Indices.GetData(),J);', LOAD)
        self.assertIn('else if(!Square.IsEmpty())PlazaRemainder.Append(Indices.GetData()+J,3)', LOAD)
        # A lazy remainder must preserve winding and triangle order on both
        # sides of the plaza cut, including the uncut and fully paved cases.
        for mask in product((False, True), repeat=7):
            triangles = list(range(len(mask)*3))
            plaza, remainder = [], []
            for index, paved in enumerate(mask):
                offset = index*3
                if paved:
                    if not plaza:
                        remainder.extend(triangles[:offset])
                    plaza.extend(triangles[offset:offset+3])
                elif plaza:
                    remainder.extend(triangles[offset:offset+3])
            ground = remainder if plaza else triangles
            self.assertEqual(ground, [i for i in triangles if not mask[i//3]])
            self.assertEqual(plaza, [i for i in triangles if mask[i//3]])
        self.assertLess(PUMP.index('if(Decor->Cursor==13){DecorBase.Reset();Decor.Reset();return;}'),
                        PUMP.index('Layer=NewObject<UProceduralMeshComponent>'))

    def test_visual_assets_never_gate_collision(self):
        warm = GRID.split('void WarmDistrict()', 1)[1].split('void PlantCell(', 1)[0]
        plant = GRID.split('void PlantCell(', 1)[1].split('struct FInk {', 1)[0]
        wear = GRID.split('void RoadWear(', 1)[1].split('static void ShapeLines(', 1)[0]
        self.assertIn('DistrictWarmup=UAssetManager::GetStreamableManager().RequestAsyncLoad(', warm)
        self.assertIn('DistrictWarmup->HasLoadCompleted() || DistrictWarmup->WasCanceled()', warm)
        self.assertLess(warm.index('bDistrictStreaming=true'),warm.index('return;'))
        self.assertIn('if(bDistrictStreaming)return FindObject<T>(nullptr,Path)', warm)
        self.assertIn('if(TreesReady && C.Owner.IsValid()', STREAM)
        self.assertNotIn('DistrictReady()', LOAD)
        self.assertIn('if(Slice)C.WearPending=true;', LOAD)
        self.assertLess(LOAD.index('Mesh->RegisterComponent()'), LOAD.index('C.WearPending=true'))
        self.assertIn('if(!Decor && NextWear!=INDEX_NONE && DistrictReady())', PUMP)
        self.assertIn('C.WearPending && C.Owner.IsValid() && D<WearDist', STREAM)
        self.assertIn('C.WearPending=false;', STREAM)
        self.assertIn('Cell.WearPending=false;', PUMP)
        self.assertNotIn('DelayedWear', GRID)
        self.assertLess(PUMP.index('Start<NextOptionalAt'), PUMP.index('RoadWear(Base,'))
        self.assertIn('EndTileWork(Start,End)', PUMP)
        for path in (plant, wear, PUMP):
            self.assertNotIn('LoadObject<', path)
            self.assertNotIn('WaitUntilComplete', path)


if __name__ == '__main__':
    unittest.main()
