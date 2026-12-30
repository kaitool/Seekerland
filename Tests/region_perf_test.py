"""Facade streaming geometry and transfer costs. Set SL_BERN_GEO for a local survey."""
from pathlib import Path
import os
import struct
import unittest


ROOT = Path(__file__).resolve().parents[1]
GRID = (ROOT / 'Source/Seekerland/BernPreview.h').read_text()
REGION = Path(os.environ.get('SL_BERN_GEO', ROOT / 'Content/Geo/Bern')) / 'region.bin'
JOB = GRID.split('void Facades(', 1)[1].split('void ApplyPanels(', 1)[0]
APPLY = GRID.split('void ApplyPanels(', 1)[1].split('bool Index(', 1)[0]
PUMP = GRID.split('void PumpDecor()', 1)[1].split('bool Load(FCell&', 1)[0]
SNAPSHOT = GRID.split('struct FPanelSnapshot {', 1)[1].split('void Facades(', 1)[0]


def survey_cells():
    with REGION.open('rb') as f:
        signature, count = struct.unpack('<4sI', f.read(8))
        if signature != b'SL01' or count not in (16, 128, 576):
            raise ValueError('unsupported grid')
        for _ in range(count):
            location = struct.unpack('<ii', f.read(8))
            sections = []
            for layer in range(3):
                n, m = struct.unpack('<II', f.read(8))
                if n > 500000 or m % 3 or bool(n) != bool(m) or (layer == 0 and not m):
                    raise ValueError('invalid section')
                vertices = f.read(n*32)
                indices = struct.unpack(f'<{m}I', f.read(m*4))
                sections.append((vertices, indices))
            yield location, sections
        if f.read(1):
            raise ValueError('unexpected survey tail')


class FacadeStreaming(unittest.TestCase):
    def test_worker_owns_geometry_without_material_or_actor_references(self):
        self.assertIn('Data=FPanelSnapshot(*Ground,*Wall,Roof)', JOB)
        self.assertIn('Origin,nullptr,nullptr,nullptr,&Data', JOB)
        self.assertIn('ShapePanels(Sync.Panels,Origin,Ground,Wall,Roof)', JOB)
        self.assertNotIn('G=*Ground', JOB)
        data = SNAPSHOT.split('static void ShapePanels(', 1)[0]
        for field in ('TArray<double> Heights', 'TArray<FVector> Walls,RoofFaces',
                      'WallIndices=Wall.ProcIndexBuffer', 'for(uint32 I:Roof->ProcIndexBuffer)',
                      'Walls.Add(V.Position)', 'Heights.Add(Ground.ProcVertexBuffer[I].Position.Z)'):
            self.assertIn(field, data)
        for token in ('UObject', 'MeshComponent', 'UV0', 'Tangent', 'Normal', 'Ground.ProcIndexBuffer'):
            self.assertNotIn(token, data)
        for token in ('Snapshot?Snapshot->Heights[X+Y*Side]', 'Snapshot?Snapshot->Walls[I]',
                      'Snapshot?Snapshot->WallIndices', 'Snapshot?Snapshot->RoofFaces[Index+I]'):
            self.assertIn(token, SNAPSHOT)

    def test_sparse_slots_have_exact_bounds_and_index_order(self):
        self.assertIn('!Trim->IsRegistered()', APPLY)
        self.assertIn('Trim->GetCollisionEnabled()==ECollisionEnabled::NoCollision', APPLY)
        self.assertIn('if(!Mat){R.Reset();continue;}', APPLY)
        self.assertIn('if(Only>=0 && Only+1<int(UE_ARRAY_COUNT(Panels)))return;', APPLY)
        self.assertEqual(APPLY.count('Trim->SetProcMeshSection('), 1)
        self.assertLess(APPLY.index('Bounds.SectionLocalBox+=Panels[I].SectionLocalBox'),
                        APPLY.index('Trim->SetProcMeshSection(Last,Bounds)'))
        self.assertIn('*Trim->GetProcMeshSection(I)=MoveTemp(Panels[I])', APPLY)
        self.assertLess(JOB.index('ApplyPanels('), JOB.index('Trim->RegisterComponent()'))
        self.assertLess(PUMP.index('ApplyPanels('), PUMP.index('Layer->RegisterComponent()'))
        self.assertIn('if(Decor->Cursor==13)', PUMP)
        # Every combination of empty, populated and omitted material slots.
        # Missing materials remove the slot before the final bounds reduction.
        boxes = [(i*3-31, 101-i*4, (-1)**i*i, i*4+3, 111-i*2, 16+i) for i in range(13)]
        for mask in range(1 << len(boxes)):
            before = {i: box for i,box in enumerate(boxes) if mask & 1 << i}
            if not before:
                self.assertIn('if(Last==INDEX_NONE)return;', APPLY)
                continue
            last = -1
            bounds = [float('inf')]*3 + [float('-inf')]*3
            for i,box in before.items():
                last = i
                for axis in range(6):
                    select = min if axis < 3 else max
                    bounds[axis] = select(bounds[axis], box[axis])
            slots = [None]*(last+1)
            for i in range(last+1):
                if i in before:
                    slots[i] = before[i]
            self.assertEqual({i:b for i,b in enumerate(slots) if b}, before)
            self.assertEqual(bounds, [(min if j<3 else max)(column)
                                      for j,column in enumerate(zip(*before.values()))])

    def test_unreferenced_eaves_and_empty_roof(self):
        points = [(10.,12.,14.), (19.,21.,25.), (10.,12.,47.000000001)]
        ix = (1,0,1)
        roof = []
        wall = list(points)
        self.assertEqual(max(p[2] for p in wall if p[:2] == (10.,12.)), 47.000000001)
        self.assertNotEqual(wall, [points[i] for i in ix])
        self.assertFalse(roof)
        self.assertIn('if(RoofCount>=3)', SNAPSHOT)
        self.assertIn('for(int32 I=0;I<WallCount;++I)', SNAPSHOT)
        self.assertIn('if(Samples<Side*Side)return;', SNAPSHOT)
        self.assertLess(SNAPSHOT.index('if(RoofCount>=3)'), SNAPSHOT.index('if(Core)return;'))
        self.assertLess(SNAPSHOT.index('if(Core)return;'), SNAPSHOT.index('Corners.FindOrAdd('))
        self.assertLess(SNAPSHOT.index('if(WallIndices.IsEmpty())return;'), SNAPSHOT.index('Corners.FindOrAdd('))
        self.assertLess(APPLY.index('if(!Usable(Mat))Mat=LoadObject'), APPLY.index('FString::Printf('))

    @unittest.skipUnless(REGION.is_file(), 'region.bin unavailable')
    def test_survey_heights_triangles_and_transfer_volume(self):
        # Pre-trim input model, not a measured runtime allocation. Count only
        # vertex payload (no padding), assuming FVector and FVector2D are doubles.
        full_vertex = 3*24 + 4*16 + 4 + 1  # position, normal, tangent, UVs, colour, flip
        before = after = cells = corners = heights = core_points = 0
        for location, sources in survey_cells():
            cells += 1
            ground,roof,wall = sources
            if all(abs(value+6300)<25200 for value in location):
                core_points += len(wall[0])//32
            side = 64 if len(ground[0])//32 >= 4096 else 22
            self.assertGreaterEqual(len(ground[0]), side*side*32, location)
            raster = [z for z, in struct.iter_unpack('<8xf20x', ground[0][:side*side*32])]
            # All possible row-major Grade() accesses, including the last sample.
            for i,value in enumerate(raster):
                self.assertEqual(value, struct.unpack_from('<fff',ground[0],i*32)[2])
            heights += len(raster)
            for raw,ix in (roof,wall):
                pts = list(struct.iter_unpack('<fff20x', raw))
                self.assertEqual([pts[i] for i in ix],
                                 [struct.unpack_from('<fff',raw,i*32) for i in ix],location)
                corners += len(ix)
            before += sum(len(raw)//32*full_vertex + 4*len(ix) for raw,ix in sources)
            after += len(raster)*8 + len(roof[1])*24 + len(wall[0])//32*24 + len(wall[1])*4
        self.assertLess(after, before*.2)
        print(f'{cells} cells, {heights} elevations, {corners} face corners, '
              f'pre-trim payload model {before/2**20:.2f} -> {after/2**20:.2f} MiB '
              f'({100*(1-after/before):.1f}% less), {core_points} core wall points')


if __name__ == '__main__':
    unittest.main()
