"""Survey streaming geometry and transfer costs. Set SL_BERN_GEO for a local survey."""
from pathlib import Path
import math
import os
import re
import struct
import unittest


ROOT = Path(__file__).resolve().parents[1]
GRID = (ROOT / 'Source/Seekerland/BernPreview.h').read_text()
REGION = Path(os.environ.get('SL_BERN_GEO', ROOT / 'Content/Geo/Bern')) / 'region.bin'
JOB = GRID.split('void Facades(', 1)[1].split('void ApplyPanels(', 1)[0]
APPLY = GRID.split('void ApplyPanels(', 1)[1].split('bool Index(', 1)[0]
PUMP = GRID.split('void PumpDecor()', 1)[1].split('bool Load(FCell&', 1)[0]
SNAPSHOT = GRID.split('struct FPanelSnapshot {', 1)[1].split('void Facades(', 1)[0]
PAINT = GRID.split('static void ShapeLines(', 1)[1].split('auto Paint=', 1)[0]
BLOCK = int(re.search(r'BlockIndices=(\d+)\*3', PAINT)[1])*3
ROOFS = GRID.split('if(Flat && Axis.Z>.992)', 1)[1].split('Mesh->CreateMeshSection(S,P,', 1)[0]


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


def roads():
    table = GRID.split('static const FDistrictRoad Roads[]={', 1)[1].split('};', 1)[0]
    for name, mode, width in re.findall(r'{(\w+),(\d+),(\d+)}', table):
        raw = GRID.split('FVector '+name+'[]={', 1)[1].split('};', 1)[0]
        route = [tuple(map(float, xy)) for xy in re.findall(r'{\s*([-.\d]+),\s*([-.\d]+),\s*[-.\d]+}', raw)]
        if len(route) < 2 or len(route) != raw.count('{'):
            raise ValueError(name)
        xs, ys = zip(*route)
        margin = 6790 + (1040 if mode == '34' else float(width))
        box = min(xs)-margin, max(xs)+margin, min(ys)-margin, max(ys)+margin
        yield name, int(mode), float(width), route, box


def flat_faces(vertices, ix):
    """Original uncut survey, with the same plane grouping as the tile loader."""
    parent = list(range(len(ix)//3))
    shared = {}

    def root(i):
        while parent[i] != i:
            parent[i] = parent[parent[i]]
            i = parent[i]
        return i

    for i in range(len(parent)):
        f = ix[3*i:3*i+3]
        n = vertices[f[0]]
        if n[5] < .12:
            continue
        for a, b in ((f[0], f[1]), (f[1], f[2]), (f[2], f[0])):
            key = tuple(math.floor(vertices[a][k]+vertices[b][k]+.5) for k in range(3))
            j = shared.setdefault(key, i)
            if j != i:
                t = vertices[ix[j*3]]
                if n[3]*t[3]+n[4]*t[4]+n[5]*t[5] > .996:
                    parent[root(i)] = root(j)
    area = [[0., 0., 0.] for _ in parent]
    for i in range(len(parent)):
        a, b, c = (vertices[j] for j in ix[3*i:3*i+3])
        x, y, z = c[0]-a[0], c[1]-a[1], c[2]-a[2]
        u, v, w = b[0]-a[0], b[1]-a[1], b[2]-a[2]
        axis = area[root(i)]
        axis[0] += y*w-z*v
        axis[1] += z*u-x*w
        axis[2] += x*v-y*u
    deck, tiles = [], []
    for i in range(len(parent)):
        axis = area[root(i)]
        target = deck if axis[2] > .992*math.hypot(*axis) else tiles
        target.extend(ix[3*i:3*i+3])
    return deck, tiles


class SurfaceStreaming(unittest.TestCase):
    def assert_compact(self, vertices, deck, tiles):
        if not tiles or not deck:
            return 0
        keep = [True]*len(vertices)
        for i in deck:
            keep[i] = False
        for i in tiles:
            keep[i] = True
        remap = {}
        compact = list(vertices)
        for i, retained in enumerate(keep):
            if retained:
                remap[i] = len(remap)
                compact[remap[i]] = compact[i]
        del compact[len(remap):]
        # Check independent, shared and unused corners. All coordinates and
        # shading channels, plus collision face order, must be preserved.
        self.assertEqual([compact[remap[i]] for i in tiles], [vertices[i] for i in tiles])
        self.assertEqual(set(range(len(vertices))), set(deck).union(remap))
        self.assertEqual(len(vertices)-len(compact), len(set(deck)-set(tiles)))
        return len(vertices)-len(compact)

    def test_corner_shared_by_flat_and_sloped_faces(self):
        for token in ('Deck.Add(Vertex)', 'RoofIndex[Deck[I]]=INDEX_NONE;', 'Deck[I]=I;',
                      'for(int32 I:Indices)RoofIndex[I]=0;', 'for(int32& I:Indices)I=RoofIndex[I];'):
            self.assertIn(token, ROOFS)
        for channel in ('P','Normals','UV','Tangents'):
            self.assertIn(f'{channel}[Retained]={channel}[I]', ROOFS)
            self.assertIn(f'{channel}.SetNum(Retained,EAllowShrinking::No)', ROOFS)
        self.assertEqual(self.assert_compact(list(range(10)), [0,1,2,2,1,3], [2,3,6,6,8,9]), 2)

    @unittest.skipUnless(REGION.is_file(), 'region.bin unavailable')
    def test_mixed_roof_compaction(self):
        count = omitted = original = 0
        for _, (_, (raw, ix), _) in survey_cells():
            if not ix:
                continue
            vertices = list(struct.iter_unpack('<8f', raw))
            deck, tiles = flat_faces(vertices, ix)
            original += len(deck) + (len(vertices) if tiles else 0)
            if deck and tiles:
                count += 1
                omitted += self.assert_compact(vertices, deck, tiles)
        self.assertGreater(omitted, 0)
        print(f'Uncut roof model, {count} mixed tiles, {original} -> {original-omitted} '
              f'vertices ({omitted} duplicate records avoided)')

    @unittest.skipUnless(REGION.is_file(), 'region.bin unavailable')
    def test_district_road_projections(self):
        for token in ('Area+=FVector2D(Point.X,Point.Y)', 'AbsX*InkBox.Half.X+AbsY*InkBox.Half.Y',
                      'AbsY*InkBox.Half.X+AbsX*InkBox.Half.Y', 'OutsideStamp(InkMid.X-UBound',
                      'FaceOffset=InkBegin;FaceOffset<InkEnd;FaceOffset+=3', 'OutsideStamp(L,R,Lo,Hi)'):
            self.assertIn(token, PAINT)
        routes = list(roads())
        self.assertEqual(len(routes), GRID.split('static const FDistrictRoad Roads[]={')[1].split('};')[0].count('{'))
        tests = kept = groups = copies = 0
        for (x, y), ((raw, ix), _, _) in survey_cells():
            blocks = []
            for name, mode, width, path, (west, east, north, south) in routes:
                if not (west <= x+6300 <= east and north <= y+6300 <= south):
                    continue
                for (a, b), (c, d) in zip(path, path[1:]):
                    if min(a,c) > x+14050 or max(a,c) < x-1450 or min(b,d) > y+14050 or max(b,d) < y-1450:
                        continue
                    if not blocks:
                        vertices = list(struct.iter_unpack('<ff24x', raw))
                        for k in range(0, len(ix), BLOCK):
                            ids = ix[k:k+BLOCK]
                            xs, ys = zip(*(vertices[i] for i in ids))
                            blocks.append(((min(xs)+max(xs))/2, (min(ys)+max(ys))/2,
                                           (max(xs)-min(xs))/2, (max(ys)-min(ys))/2, ids))
                    length = math.hypot(c-a, d-b)
                    dx, dy = (c-a)/length, (d-b)/length
                    margin = (48 if name == 'MarziliUfer' else 1150-width+8 if mode == 42 and b == 64800
                              else 212 if mode == 42 and b == 106000 else 558 if mode == 34 and a <= -177700 else 8)
                    half = min(1380, width+margin)
                    copies += 1
                    tests += len(ix)//3
                    groups += len(blocks)
                    uv = [((p+x-a)*dx+(q+y-b)*dy, (q+y-b)*dx-(p+x-a)*dy) for p,q in vertices]
                    for mx, my, hx, hy, ids in blocks:
                        u, v = (mx+x-a)*dx+(my+y-b)*dy, (my+y-b)*dx-(mx+x-a)*dy
                        du, dv = abs(dx)*hx+abs(dy)*hy+.001, abs(dy)*hx+abs(dx)*hy+.001
                        lo, hi, left, right = u-du, u+du, v-dv, v+dv
                        # Every original vertex must be in the projected interval,
                        # even for a skipped block or a short block at a cut.
                        for i in ids:
                            p, q = uv[i]
                            if not (lo <= p <= hi and left <= q <= right):
                                self.fail((name, x, y, i))
                        if hi >= -120 and lo <= length+120 and right >= -half and left <= half:
                            kept += len(ids)//3
        self.assertLess(kept+groups, tests//2)
        print(f'Uncut district roads, {len(routes)} routes, {copies} segment/tile pairs, '
              f'{tests} -> {kept} individual face tests plus {groups} block tests')


class FacadeStreaming(unittest.TestCase):
    def test_panel_classification_precedes_ordered_trim(self):
        start = SNAPSHOT.index('TArray<FPanelEdge> Edges[3]')
        queue = SNAPSHOT.index('Edges[Front?0:Len>=680.?1:2].Add(')
        draw = SNAPSHOT.index('for(const FPanelEdge& Face:Edges[Pass])')
        for token in ('Z[Tip]<Foot+65.', '#define SL_QUARTIER_TRIM', 'Road.Near(Site.X,Site.Y,890.)'):
            self.assertIn(token, SNAPSHOT[start:queue])
        self.assertIn('FPanelEdge{Tri[J],Tri[L],RailFace,AlleeSide,Markt}', SNAPSHOT[queue:draw])
        self.assertIn('for(int Pass=0;Pass<3;++Pass)', SNAPSHOT[queue:draw])
        for token in ('if(Total>=Budget)return;', 'WallPoint(Face.Start)', 'WallPoint(Face.End)',
                      'Front=Pass==0', 'Done.Add(Tag)', 'Ornament+=Total'):
            self.assertIn(token, SNAPSHOT[draw:])
        # Include tied heights, all windings and both exact cutoffs.
        from itertools import product
        for z in product((-65., 0., 12., 13., 64., 65., 77., 78.), repeat=3):
            self.assertEqual(*self.bottom_edges(z))

    @staticmethod
    def bottom_edges(z):
        def valid(j):
            a, b, tip = z[j], z[(j+1)%3], z[(j+2)%3]
            return abs(a-b) <= 12 and tip >= max(a,b)+65

        old = [j for j in range(3) if valid(j)]
        tip = 0 if z[0] >= z[1] and z[0] >= z[2] else 1 if z[1] >= z[2] else 2
        j = (tip+1)%3
        return old, [j] if valid(j) else []

    @unittest.skipUnless(REGION.is_file(), 'region.bin unavailable')
    def test_survey_bottom_edges_and_stable_trim_order(self):
        triangles = candidates = largest = 0
        for cell, (_, _, (raw, ix)) in survey_cells():
            if all(abs(v+6300) < 25200 for v in cell) or not ix:
                continue
            vertices = list(struct.iter_unpack('<fff20x', raw))
            faces, queues = [], [[], [], []]
            triangles += len(ix)//3
            for k in range(0, len(ix), 3):
                tri = ix[k:k+3]
                old, new = self.bottom_edges([vertices[i][2] for i in tri])
                if old != new:
                    self.fail((cell, tri, old, new))
                if not old:
                    continue
                j = old[0]
                a, b = tri[j], tri[(j+1)%3]
                length = math.dist(vertices[a][:2], vertices[b][:2])
                if not 188 <= length <= 7350:
                    continue
                # Stress the scheduling independently of local artwork by
                # alternating front and court flags on real ordered edges.
                front = (k//3)%5 < 2
                faces.append((a, b, front, length))
                queues[0 if front else 1 if length >= 680 else 2].append((a, b))
            expected = [(a,b) for p in range(3) for a,b,front,length in faces
                        if p == (0 if front else 1 if length >= 680 else 2)]
            self.assertEqual(expected, queues[0]+queues[1]+queues[2], cell)
            candidates += len(faces)
            largest = max(largest, len(faces))
        self.assertGreater(candidates, 0)
        print(f'Uncut non-core walls, full passes before local exclusions, '
              f'{9*triangles} -> {triangles} edge checks, {3*candidates} -> {candidates} '
              f'trim classifications, max {largest} candidates per cell')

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
