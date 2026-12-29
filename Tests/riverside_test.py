"""Geometry checks for the Bern riverside and station. Run python3 -B Tests/riverside_test.py.

Route checks also work in a source-only checkout. Survey checks require the local
region.bin. These checks do not replace gameplay tests with Unreal collision.
"""
from collections import defaultdict
import math
from pathlib import Path
import re
import struct
import unittest

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'Source' / 'Seekerland'
REGION = ROOT / 'Content' / 'Geo' / 'Bern' / 'region.bin'


def points(file, name):
    """Read the actual authored anchor lists. Do not maintain a second copy."""
    text = (SRC / file).read_text(encoding='utf-8')
    body = text.split(name + '[]=', 1)[1].split('};', 1)[0]
    rows = re.findall(r'\{\s*([-+\d.]+)\s*,\s*([-+\d.]+)\s*,\s*([-+\d.]+)\s*\}', body)
    if not rows:
        raise ValueError(name)
    return [tuple(map(float, row)) for row in rows]


MAIN = points('BernPreview.h', 'AarePath')
BRANCH = points('BernPreview.h', 'Bypass')
SEATS = points('BernPreview.h', 'Seats')[8:15]
POSTS = points('SLBernStreet.h', 'Posts')


def segments(path):
    return zip(path, path[1:])


def samples(path, step=20):
    for a, b in segments(path):
        n = math.ceil(math.dist(a[:2], b[:2]) / step)
        for i in range(n):
            yield tuple(start + (end - start) * i / n for start, end in zip(a, b))
    yield path[-1]


class Route(unittest.TestCase):
    def test_connections(self):
        for path, metres in ((MAIN, 304.18), (BRANCH, 45.73)):
            self.assertTrue(all(a[0] < b[0] for a, b in segments(path)))
            self.assertAlmostEqual(sum(math.dist(a[:2], b[:2]) for a, b in segments(path)) / 100,
                                   metres, delta=.05)
        for x, y, _ in (BRANCH[0], BRANCH[-1]):
            a, b = next((a, b) for a, b in segments(MAIN) if a[0] <= x <= b[0])
            centre = a[1] + (b[1] - a[1]) * (x - a[0]) / (b[0] - a[0])
            self.assertLess(abs(y - centre), 2.)

    def test_furniture_clearance(self):
        self.assertEqual(len(SEATS), 7)
        self.assertEqual(len(POSTS), 7)
        for path in (MAIN, BRANCH):
            for x, y, _ in samples(path, 5):
                for px, py, _ in POSTS:
                    self.assertGreater(math.hypot(x - px, y - py), 50, (x, y, px, py))
                for sx, sy, _ in SEATS:
                    # Same horizontal frame as FBuilder::Bench, plus the player's capsule.
                    u, v = x - sx, y - sy
                    along = abs(u - .09 * v) / math.hypot(1, .09)
                    across = abs(.09 * u + v) / math.hypot(1, .09)
                    self.assertGreater(math.hypot(max(0, along - 94), max(0, across - 35)), 35)


def terrain():
    """Index just the relevant two-metre triangles, preserving the actual diagonal."""
    cells = defaultdict(list)
    with REGION.open('rb') as stream:
        magic, count = struct.unpack('<4sI', stream.read(8))
        if (magic, count) != (b'SL01', 576):
            raise ValueError('Expected the 3 km Bern region')
        for _ in range(count):
            ox, oy = struct.unpack('<ii', stream.read(8))
            for section in range(3):
                nv, ni = struct.unpack('<II', stream.read(8))
                if section or not (-50400 <= ox <= -25200 and 0 <= oy <= 12600):
                    stream.seek(32 * nv + 4 * ni, 1)
                    continue
                pts = [(ox + x, oy + y, z) for x, y, z, *_ in
                       struct.iter_unpack('<8f', stream.read(nv * 32))]
                for idx in struct.iter_unpack('<3I', stream.read(ni * 4)):
                    tri = [pts[j] for j in idx]
                    xx, yy, _ = zip(*tri)
                    cells[min(xx) // 200, min(yy) // 200].append(tri)
    return cells


@unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
class Survey(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.grid = terrain()

    def floor(self, x, y):
        for a, b, c in self.grid[x // 200, y // 200]:
            ux, uy, uz = (v - w for v, w in zip(b, a))
            vx, vy, vz = (v - w for v, w in zip(c, a))
            d = ux * vy - uy * vx
            s = ((x - a[0]) * vy - (y - a[1]) * vx) / d
            t = (ux * (y - a[1]) - uy * (x - a[0])) / d
            if min(s, t, 1 - s - t) >= -1.e-7:
                slope = math.hypot(uz * vy - vz * uy, ux * vz - vx * uz) / abs(d)
                return a[2] + s * uz + t * vz, 1 / math.hypot(1, slope)
        self.fail(f'Missing ground at {(x, y)}')

    def test_swimming_crossing(self):
        # Compare the two shortcuts and five lanes of the approach to the raw survey.
        field = (SRC / 'SLField.cpp').read_text(encoding='utf-8')
        stops = re.findall(r'\{\{(-?\d+),(-?\d+),([\d.]+)\},[-.\d]+,TEXT\("(?:Aaretreppe|Aareschwimmen)"\)', field)
        self.assertEqual(len(stops), 2)
        (bank_x, bank_y, bank_z), (swim_x, swim_y, swim_z) = [tuple(map(float, s)) for s in stops]
        self.assertEqual(bank_x, swim_x)
        for x, y, z in ((bank_x, bank_y, bank_z), (swim_x, swim_y, swim_z)):
            self.assertAlmostEqual(self.floor(x, y)[0], z, delta=1.)
        upper = points('BernPreview.h', 'Upper')
        a, b = next((a, b) for a, b in segments(upper) if b[0] <= bank_x <= a[0])
        self.assertEqual(a[2], b[2])
        surface = a[2] + 5.0
        self.assertLess(swim_z + 2.15, surface)
        self.assertGreater(bank_z, surface + 100.)
        for offset in range(-70, 71, 35):
            wet, changes = False, []
            for y in range(int(bank_y), 6199, -5):
                height, normal = self.floor(bank_x + offset, y)
                self.assertGreater(normal, math.cos(math.radians(47)), (offset, y))
                state = surface - 82. <= height + 2.15 <= surface + (11. if wet else 1.5)
                if state != wet:
                    changes.append(y)
                    wet = state
            self.assertEqual(len(changes), 2, offset)
            self.assertGreater(changes[0], swim_y)
            self.assertLess(changes[1], swim_y)
            self.assertAlmostEqual(changes[0] - changes[1], 3825., delta=35.)

    def test_path_surface(self):
        for path, half_width in ((MAIN, 150), (BRANCH, 112)):
            for x, y, z in samples(path):
                for lane in range(-4, 5):
                    floor, normal_z = self.floor(x, y + lane * half_width / 4)
                    self.assertGreater(normal_z, .78, (x, y))
                    self.assertLess(abs(floor - z), 50, (x, y))
                    self.assertGreater(floor, 80, (x, y))

    def test_stand_up(self):
        yaw = math.radians(-95.143)
        for x, y, z in SEATS:
            floor, normal_z = self.floor(x + 67 * math.cos(yaw), y + 67 * math.sin(yaw))
            self.assertLess(abs(floor - z), 28, (x, y))
            self.assertGreater(normal_z, .8, (x, y))


class Station(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        code = (SRC / 'SLBernStreet.h').read_text(encoding='utf-8')
        cls.station = code.split('void Station()', 1)[1].split('void Parliament()', 1)[0]

    def test_promenade(self):
        seats = points('BernPreview.h', 'Seats')[15:]
        trees = points('BernPreview.h', 'Allee')
        self.assertEqual((len(seats), len(trees)), (8, 25))
        # The two rows face the pedestrian corridor, with clear space to stand up.
        for i, (x, y, z) in enumerate(seats):
            side = 1 if i < 4 else -1
            distance = -((x+105700)*.967727 + (y+3800)*.252)*side
            self.assertAlmostEqual(distance, 352, delta=1.)
            self.assertTrue(3860 < z < 4130)
            # At 67 cm in front of the seat the capsule must be closer to the centreline.
            self.assertLess(abs(distance - 67), distance)
            for east, along, _ in trees:
                a = -105550 + (4*east-along)/math.sqrt(17)
                b = -4400 + (east+4*along)/math.sqrt(17)
                self.assertGreater(math.hypot(a-x, b-y), 130)
        for _, _, height in trees:
            self.assertTrue(500 < height < 1650)

    def test_rail_mitres(self):
        for route, edge in (('TramRoute', 470.), ('RoadRoute', 544.)):
            path = points('BernPreview.h', route)
            self.assertGreater(len(path), 7)
            def direction(a, b):
                d = math.dist(a[:2], b[:2])
                self.assertGreater(d, 300.)
                self.assertLess(abs(a[2]-b[2])/d, .09)
                return (b[0]-a[0])/d, (b[1]-a[1])/d
            for p, q, r in zip(path, path[1:], path[2:]):
                a, b = direction(p,q)
                c, d = direction(q,r)
                k = (a*d-b*c)/(1+a*c+b*d)
                self.assertLess(abs(k)*edge, 490.)
                for t in (-edge, -250., -150., 150., 250., edge):
                    incoming = (-t*(b+k*a), t*(a-k*b))
                    outgoing = (t*(k*c-d), t*(k*d+c))
                    self.assertLess(math.dist(incoming, outgoing), 1e-5)

    def test_roof_and_tram_clearance(self):
        tiles = self.station.split('Tiles[]={', 1)[1].split('}', 1)[0]
        widths = list(map(int, tiles.split(',')))
        self.assertEqual((len(widths), sum(widths)), (66, 528))
        posts = self.station.split('Supports[][5]=', 1)[1].split(';', 1)[0]
        pairs = [list(map(float, row.split(','))) for row in re.findall(r'\{([\d,]+)\}', posts)]
        self.assertEqual(len(pairs), 6)
        route = self.station.split('void Tram()', 1)[1].split('Frame(A,B)', 1)[0]
        a, b = [(float(x), float(y)) for x, y in re.findall(r'At\(V\(([\d.]+),([\d.]+),0\)\)', route)]
        dx, dy = b[0] - a[0], b[1] - a[1]
        self.assertAlmostEqual(math.hypot(dx, dy), 3814, delta=1)
        for x1, y1, x2, y2, h in pairs:
            self.assertGreater(h, 500)
            for x, y in ((x1, y1), (x2, y2)):
                offset = abs((x - a[0]) * dy - (y - a[1]) * dx) / math.hypot(dx, dy)
                self.assertGreater(offset, 136 + 29 + 70, (x, y))  # mirror, column, pedestrian

    @unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
    def test_station_survey(self):
        # Decode local survey triangles in the same frame as the hand-modelled roof.
        step = math.hypot(964, 268)
        def local(x, y, z):
            u, v = x + 115764, y + 21138
            return (u * 964 - v * 268) / step, (u * 268 + v * 964) / step, z
        triangles, lows = [], []
        with REGION.open('rb') as stream:
            magic, count = struct.unpack('<4sI', stream.read(8))
            self.assertEqual(magic, b'SL01')
            for _ in range(count):
                ox, oy = struct.unpack('<ii', stream.read(8))
                for section in range(3):
                    nv, ni = struct.unpack('<II', stream.read(8))
                    wave = section and -126000 <= ox <= -100800 and -37800 <= oy <= -12600
                    plaza = not section and -100800 <= ox <= -75600 and -25200 <= oy <= 0
                    if not wave and not plaza:
                        stream.seek(32 * nv + 4 * ni, 1)
                        continue
                    pts = [(x+ox, y+oy, z) for x, y, z, *_ in struct.iter_unpack('<8f', stream.read(32 * nv))]
                    if plaza:
                        stream.seek(ni * 4, 1)
                        for x, y, z in pts:
                            u = .971014*(x+92110) - .239022*(y+21346)
                            v = .239022*(x+92110) + .971014*(y+21346)
                            if 2440 < u < 4540 and 11920 < v < 13300 and z < 4215:
                                self.assertTrue(-92200 < x < -82500 and -17500 < y < -9000)
                                lows.append(z)
                        continue
                    pts = [local(*p) for p in pts]
                    for ids in struct.iter_unpack('<3I', stream.read(ni * 4)):
                        tri = [pts[j] for j in ids]
                        xx, yy, zz = zip(*tri)
                        if min(xx) < 2050 and max(xx) > -700 and max(zz) > 4745 and min(yy) < 4400 and max(yy) > -4500:
                            triangles.append(tri)
        self.assertTrue(lows)
        self.assertLess(min(lows), 4000)
        patch = (SRC / 'BernPreview.h').read_text(encoding='utf-8')
        self.assertIn('U>2440 && U<4540 && L>11920 && L<13300', patch)
        self.assertIn('P.Last().Z=4226.-(U-3200.)*.006', patch)
        def heights(x, y):
            for a, b, c in triangles:
                ux, uy, uz = (v - w for v, w in zip(b, a))
                vx, vy, vz = (v - w for v, w in zip(c, a))
                det = ux * vy - uy * vx
                if abs(det) < .00001:
                    continue
                s = ((x - a[0]) * vy - (y - a[1]) * vx) / det
                t = (ux * (y - a[1]) - uy * (x - a[0])) / det
                if min(s, t, 1-s-t) >= -1e-6:
                    yield a[2] + s * uz + t * vz
        field = (SRC / 'SLField.cpp').read_text(encoding='utf-8')
        spawn, = re.findall(r'[-{](-?\d+),(-?\d+),(\d+)\},[-.\d]+,TEXT\("Welle Bern"\)', field)
        u, v, level = local(*map(float, spawn))
        self.assertAlmostEqual(v, 3100, delta=2)
        self.assertIn('Lane(Slate,1900,3600,-6500,5200,0)', self.station)
        self.assertIn('Rail(660,-4400,2780); Rail(660,3420,4450)', self.station)
        for offset in (-35, 0, 35):
            path = [(u + offset, y) for y in range(-4190, 4101, 35)]
            path += [(x, v + offset) for x in range(-300, 1901, 20)]
            for x, y in path:
                hits = list(heights(x, y))
                self.assertTrue(any(abs(z-level) < 1 for z in hits), (x, y, hits))
                self.assertFalse(any(level+2 < z < level+205 for z in hits), (x, y, hits))


    def test_passage_and_stairs(self):
        # Read the same controls that determine the rails and platform edge on each end.
        span = self.station.split('static double Island(', 1)[1].split('void Concourse()', 1)[0]
        def values(label):
            decl = label + ('[][2]=' if label == 'Nodes' else '[]=')
            body = span.split(decl, 1)[1].split(';', 1)[0]
            return [float(x) for x in re.findall(r'-?\d+(?:\.\d+)?', body)]
        banks = [values(label) for label in ('West', 'Mid', 'East')]
        for bank in banks:
            self.assertEqual(len(bank), 6)
            for a, b in segments(bank):
                # Adjacent tracks are offset by 457 cm from the island centre.
                self.assertGreater(b-a-2*457, 360)
        centres = list(zip(values('Nodes')[::2], values('Nodes')[1::2]))
        self.assertEqual(centres[0], (6000, banks[2][-1]))
        self.assertTrue(all(x2>x1 for (x1,_),(x2,_) in segments(centres)))
        # Transform east end from Welle basis to the axis of the station hall.
        a,b = centres[-1]
        east = -115764 + .963460613*a + .267850046*b
        south = -21138 - .267850046*a + .963460613*b
        u = .971014*(east+92110) - .239022*(south+21346)
        v = .239022*(east+92110) + .971014*(south+21346)
        self.assertTrue(2450<u<3400 and -7300<v<-6070, (u,v))
        for centre, west in zip(banks[1], banks[0]):
            shift = abs(centre-west)*2078/5000
            # A 70 cm capsule must have a path past both stair edges.
            self.assertGreater(286-139-shift, 70)
        self.assertLess(658/38, 18)
        self.assertAlmostEqual(-710-38*36, -2078)

    def test_hall_assets_are_packaged(self):
        config = (ROOT / 'Config' / 'DefaultEditor.ini').read_text().splitlines()
        models = self.station.split('UStaticMesh* Decor[]={', 1)[1].split('};', 1)[0]
        paths = re.findall(r'Prop\(TEXT\("(/Game/[^."]+)\.', models)
        self.assertEqual(len(set(paths)), 15)
        for asset in paths:
            self.assertEqual(config.count('+Map=' + asset), 1, asset)
            if (ROOT / 'Content/RestaurantScene').is_dir():
                self.assertTrue((ROOT / 'Content' / (asset[6:] + '.uasset')).is_file(), asset)

    def test_gallery_opening(self):
        hall = self.station.split('void Atrium()', 1)[1].split('void Concourse()', 1)[0]
        centre, deck, top = map(float, re.search(r'C=([\d.]+),Deck=([\d.]+),Top=([\d.]+)', hall).groups())
        rail_l, rail_r = map(float, re.search(r'E=S<0\?([\d.]+):([\d.]+)', hall).groups())
        left, right = map(float, re.search(r'Box\(Lead,C-([\d.]+),C\+([\d.]+),Y-33', hall).groups())
        self.assertGreater(centre-left, rail_l + 12)
        self.assertLess(centre+right, rail_r - 12)
        east = hall.split('if(S>0. && Z==Top){')[1].split('}else Box(Slate', 1)[0]
        opening = re.findall(r'Box\(Slate,(?:E|\d+),(?:X|\d+),(-?\d+),(-?\d+),Z-38,Z\)', east)
        self.assertEqual(len(opening), 4)
        self.assertEqual(opening[2], opening[3])
        count, entry, run, divisor = map(float, re.search(
            r'J<(\d+);\+\+J\)\{\s+const double D=(-?[\d.]+)-([\d.]+)\*J,H=Deck\+\(Top-Deck\)\*\(J\+1\)/([\d.]+)', east).groups())
        self.assertEqual(count, divisor)
        self.assertEqual((entry-count*run, entry), tuple(map(float, opening[2])))
        self.assertEqual(opening[0][1], opening[2][0])
        self.assertEqual(opening[1][0], opening[2][1])
        self.assertLess((top-deck)/count, 18.)
        self.assertGreater(run, 29.)

    def test_atrium_access(self):
        hall = self.station.split('void Atrium()', 1)[1].split('void Concourse()', 1)[0]
        stairs = self.station.split('void CityStairs()', 1)[1].split('void ServiceHall()', 1)[0]
        field = (SRC / 'SLField.cpp').read_text()
        count, go, floor, rise, divisor = map(float, re.search(
            r'K<(\d+);\+\+K\)\{\s*const double Y=Start\+Dir\*([\d.]+)\*K,Z=([\d.]+)\+([\d.]+)\*\(K\+1\)/([\d.]+)', stairs).groups())
        self.assertEqual(count, divisor)
        self.assertLess(rise/count, 18.)
        self.assertGreater(go, 29.)
        self.assertAlmostEqual(floor+rise, float(re.search(r'Deck=([\d.]+)', hall)[1]))
        fixed = [tuple(map(float, r)) for r in re.findall(r'Flight\(([\d.]+),([\d.]+),(-[\d.]+),(-?[\d.]+),false\)', stairs)]
        self.assertEqual(len(fixed), 3)
        starts, width, foot = re.search(r'for\(double X:\{([\d.,]+)\}\)Flight\(X,X\+([\d.]+),(-[\d.]+),1.,true', stairs).groups()
        front = [(float(x), float(x)+float(width)) for x in starts.split(',')]
        self.assertEqual(len(front), 4)
        for left, right, start, direction in fixed:
            self.assertGreater(right-left, 160.)
            self.assertAlmostEqual(start+direction*go*count, -1550. if direction>0 else -4800.)
            if direction>0:
                self.assertEqual(start, float(foot))
                front.append((left, right))
        front.sort()
        for (_, end), (start, _) in segments(front):
            self.assertGreater(start, end)
        self.assertGreater(front[0][0], 2158.)
        self.assertLess(front[-1][1], 3674.)
        # North pair, above the underpass. The former left pair is now the information desk.
        treads, start, run, base, dz, n = map(float, re.search(
            r'for\(int K=0;K<(\d+);\+\+K\)\{\s+double Y=(-?[\d.]+)-([\d.]+)\*K,Z=([\d.]+)\+([\d.]+)\*\(K\+1\)/([\d.]+)', hall).groups())
        self.assertEqual(treads,n)
        self.assertAlmostEqual(start-treads*run, -4800.)
        self.assertEqual((base,dz),(floor,rise))
        self.assertLess(dz/treads, 18.)
        self.assertGreater(run, 29.)
        self.assertIn('if(Z==Deck)', hall)
        self.assertIn('Rear?-6066.:Y', hall)
        self.assertIn('Rear?Y:-1061.', hall)
        self.assertIn('Box(Slate,2099,3733,-1096,32,-58,7)', self.station)
        self.assertIn('Origin.Z-=443.', self.station.split('void Concourse()',1)[1].split('Atrium();',1)[0])
        # Project the approach heading to the door plane. The central pier, returns and handrails need capsule clearance.
        for name, z in [('Bahnhofplatz',4158.2), ('Bahnhofhalle',4090.+floor-rise)]:
            x,y,h,yaw=map(float,re.search(r'\{\{(-[\d.]+),(-[\d.]+),([\d.]+)\},(-[\d.]+),TEXT\("'+name+r'"\)',field).groups())
            self.assertEqual(h,z)
            u=.971014*(x+92110)-.239022*(y+21346)
            v=.239022*(x+92110)+.971014*(y+21346)
            if name=='Bahnhofplatz':
                self.assertGreater(v,3000.)
                landing=u+(v+1550.)*math.tan(math.radians(yaw+103.83))
                self.assertGreater(landing,front[3][0]+48.)
                self.assertLess(landing,front[3][1]-48.)
                assets=self.station.split('void StationAssets()',1)[1]
                signs=map(float,re.search(r'const double U=J\?([\d.]+):([\d.]+);',assets).groups())
                fixture=assets.split('Place(Decor[2],V(U,',1)[1].split('const V Datum=',1)[0]
                depth,half=map(float,re.search(r'Block\(U,(-\d+),\d+,(\d+),\d+,\d+\)',fixture).groups())
                lane=u+(v-depth)*math.tan(math.radians(yaw+103.83))
                for board in signs:
                    self.assertGreater(abs(lane-board),half+35+10)
            else:
                self.assertTrue(fixed[2][0]+48 < u < fixed[2][1]-48)
                self.assertTrue(-3750. < v < -2620.)

    @unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
    def test_hall_terrain_clearance(self):
        # Include triangles crossing slab edges even when their centres are outside.
        preview = (SRC/'BernPreview.h').read_text().split('This recess is entirely',1)[1]
        u0,u1,v0,v1,recess = map(float, re.search(
            r'U>=([\d.]+) && U<=([\d.]+) && L>=(-[\d.]+) && L<=(-[\d.]+)\)\{\s*P.Last\(\).Z=([\d.]+)', preview).groups())
        hall = self.station.split('void Concourse()',1)[1]
        top,drop,left,right,back,front,bottom = map(float, re.search(
            r'Frame\(V\(-92110,-21346,(\d+)\).*?Origin.Z-=([\d.]+);\s*Box\(Slate,(\d+),(\d+),(-\d+),(-\d+),(-\d+),', hall, re.S).groups())
        self.assertLess(recess, top-drop+bottom)
        hits = 0
        with REGION.open('rb') as stream:
            _, count = struct.unpack('<4sI',stream.read(8))
            for _ in range(count):
                ox,oy = struct.unpack('<ii',stream.read(8))
                for section in range(3):
                    nv,ni = struct.unpack('<II',stream.read(8))
                    if section or not (-113400 <= ox <= -75600 and -50400 <= oy <= -12600):
                        stream.seek(32*nv+4*ni,1)
                        continue
                    verts=[]
                    for x,y,*_ in struct.iter_unpack('<8f',stream.read(32*nv)):
                        a,b=x+ox+92110,y+oy+21346
                        verts.append((.971014*a-.239022*b,.239022*a+.971014*b))
                    for i,j,k in struct.iter_unpack('<3I',stream.read(4*ni)):
                        tri=verts[i],verts[j],verts[k]
                        us,vs=zip(*tri)
                        if max(us)<left or min(us)>right or max(vs)<back or min(vs)>front:
                            continue
                        hits+=1
                        for u,v in tri:
                            self.assertTrue(u0<=u<=u1 and v0<=v<=v1, (u,v))
        self.assertGreater(hits, 800)

    def test_underground_routes(self):
        cuts = points('BernPreview.h', 'PerronCuts')
        self.assertEqual(len(cuts), 6)
        self.assertIn('PassengerTunnel();', self.station)
        self.assertIn('Box(Slate,2670,3530,Y-17,Y+17,287,412)', self.station)
        self.assertIn('Box(Slate,2656,3544,-20748,-6065,-48,7)', self.station)
        last = -6045
        for i, (lower, upper, level) in enumerate(cuts):
            n = 26 if i else 25
            length = math.hypot(730, upper-lower)
            self.assertGreater(last - upper, 500)
            self.assertGreater(lower - 150, -20700)
            self.assertGreater(300 * 730 / length, 185)
            self.assertGreater(length / n, 35)
            self.assertLess((level - 3654) / n, 17)
            last = lower

    def test_street_corridors(self):
        names = ['SpitalLine','MarktLine','KramLine'] + ['Alley'+str(i) for i in range(1,8)]
        code = (SRC / 'BernPreview.h').read_text()
        total = 0
        for name in names:
            self.assertIn('Corridor('+name+',', code)
            path = points('BernPreview.h', name)
            for a,b in segments(path):
                # Segment clipper must cover every participating cell.
                self.assertGreater(b[0],a[0])
                self.assertTrue(-113400 < a[0] < b[0] <= 37800)
                self.assertTrue(-37800 < min(a[1],b[1]) < 0)
                total += math.dist(a,b)
            for a,b,c in zip(path,path[1:],path[2:]):
                # Largest mitre must stay inside the 490 cm broad-phase margin.
                v,w = math.atan2(b[1]-a[1],b[0]-a[0]),math.atan2(c[1]-b[1],c[0]-b[0])
                self.assertLess(abs(math.tan((w-v)*.5))*800,490)
        self.assertTrue(220000 < total < 250000, total)

    @unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
    def test_six_landings(self):
        # Sample both edges and centre in the actual DEM, including the next 2 m of each platform.
        probes = {(1820-d, upper+(upper-lower)*d/730+s, z): []
                  for lower,upper,z in points('BernPreview.h','PerronCuts')
                  for s in (-140,0,140) for d in (0,100,200)}
        self.probe_station(probes)
        # The final tread is level. Beyond it the measured platform falls towards the track.
        # Bound the local slope for each 1 m station-axis interval, not the accumulated fall.
        for lower,upper,z in points('BernPreview.h','PerronCuts'):
            for offset in (-140,0,140):
                previous=None
                for d in (0,100,200):
                    probe=(1820-d,upper+(upper-lower)*d/730+offset,z)
                    hits=probes[probe]
                    self.assertTrue(hits,probe)
                    self.assertLess(max(hits)-min(hits),.05)
                    if previous is None or offset==0:
                        self.assertAlmostEqual(hits[0],z,delta=1)
                    if previous is not None:
                        distance=math.dist(probe[:2],previous[:2])
                        self.assertLess(abs(hits[0]-previous[2])/distance,.05,probe)
                    previous=(*probe[:2],hits[0])

    @staticmethod
    def probe_station(probes):
        us, vs, _ = zip(*probes)
        u0, u1, v0, v1 = min(us), max(us), min(vs), max(vs)
        with REGION.open('rb') as stream:
            _, count = struct.unpack('<4sI', stream.read(8))
            for _ in range(count):
                ox,oy = struct.unpack('<ii',stream.read(8))
                for section in range(3):
                    nv,ni = struct.unpack('<II',stream.read(8))
                    if section or not (-100800 <= ox <= -88200 and -50400 <= oy <= -25200):
                        stream.seek(32*nv+4*ni,1)
                        continue
                    pts=[]
                    for x,y,z,*_ in struct.iter_unpack('<8f',stream.read(32*nv)):
                        a,b=x+ox+92110,y+oy+21346
                        pts.append((.971014*a-.239022*b,.239022*a+.971014*b,z))
                    for i,j,k in struct.iter_unpack('<3I',stream.read(4*ni)):
                        (a,b,h),(c,d,m),(e,f,n) = pts[i],pts[j],pts[k]
                        if max(a,c,e)<u0 or min(a,c,e)>u1 or max(b,d,f)<v0 or min(b,d,f)>v1:
                            continue
                        den=(d-f)*(a-e)+(e-c)*(b-f)
                        if abs(den)<1e-6:
                            continue
                        for (u,v,z),hits in probes.items():
                            s=((d-f)*(u-e)+(e-c)*(v-f))/den
                            t=((f-b)*(u-e)+(a-e)*(v-f))/den
                            if min(s,t,1-s-t)>=-1e-6:
                                hits.append(s*h+t*m+(1-s-t)*n)

    def east_geometry(self):
        cuts = points('BernPreview.h', 'PerronCuts')
        block = self.station.split('void EastPerrons()', 1)[1].split('void PassengerTunnel()', 1)[0]
        self.assertIn('Tracks.EastPerrons();', (SRC / 'SLBernStreet.h').read_text(encoding='utf-8'))
        def numbers(text):
            return list(map(float, re.findall(r'-?\d+(?:\.\d+)?', text)))
        def table(name):
            rows = block.split(name + '[][9]=', 1)[1].split(';', 1)[0]
            return [numbers(row) for row in re.findall(r'\{([^{}]+)\}', rows)]
        along = numbers(block.split(' U[]=', 1)[1].split(';', 1)[0])
        ends = numbers(block.split(' Ends[]=', 1)[1].split(';', 1)[0])
        centre, half = table('Mid'), table('Half')
        return cuts, along, ends, centre, half

    @staticmethod
    def station_scale(row, along, j):
        a, b = max(0, j-1), min(j+1, len(row)-1)
        return math.hypot(1, (row[b]-row[a])/(along[b]-along[a]))

    @unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
    def test_track_bed_clearance(self):
        _, along, _, centre, half = self.east_geometry()
        probes = {}
        for i, row in enumerate(centre):
            for j in range(2 if i == 0 else 0, len(row)):
                offset = half[i][j] + 173 * self.station_scale(row, along, j)
                for side in (-1, 1):
                    probes[along[j], row[j] + side * offset, 4006] = []
        self.assertEqual(len(probes), 90)
        self.probe_station(probes)
        for position, heights in probes.items():
            self.assertTrue(heights, position)
            self.assertLessEqual(max(heights), position[2] + .5, position)

    def test_east_islands_match_stair_wells(self):
        cuts, along, ends, centre, half = self.east_geometry()
        self.assertEqual(along[3:5], [1820, 2550])
        self.assertTrue(all(b > a for a, b in zip(along, along[1:])))
        self.assertEqual([len(rows) for rows in (centre, half, ends, cuts)], [6]*4)
        for i, (lower, upper, elevation) in enumerate(cuts):
            self.assertEqual(centre[i][3:5], [upper, lower])
            self.assertEqual(len(centre[i]), ends[i] + 1)
            self.assertEqual(len(half[i]), len(centre[i]))
            self.assertLessEqual(len(centre[i]), len(along))
            self.assertGreater(min(half[i]), 150)
            self.assertGreater(elevation, 4006)
            if i:
                for j in range(min(len(centre[i-1]), len(centre[i]))):
                    gap = centre[i-1][j] - half[i-1][j] - centre[i][j] - half[i][j]
                    # In the station frame, offsets along the normal expand on bends.
                    scale = sum(self.station_scale(centre[k], along, j) for k in (i-1, i)) / 2
                    distance = gap / scale - 2 * 173
                    self.assertGreater(distance, 300, (i, j, distance))

    def test_fab_station_models(self):
        block=self.station.split('UStaticMesh* More[]={',1)[1].split('};',1)[0]
        names=re.findall(r'Prop\(TEXT\("(/Game/[^."]+)\.([^"]+)"',block)
        self.assertEqual(len(set(names)),26)
        config=(ROOT/'Config'/'DefaultEditor.ini').read_text().splitlines()
        for package,asset in names:
            self.assertEqual(package.rsplit('/',1)[1],asset)
            self.assertEqual(config.count('+Map='+package),1)
            if (ROOT/'Content/RestaurantScene').exists():
                self.assertTrue((ROOT/'Content'/(package[6:]+'.uasset')).is_file(),package)
        for index in re.findall(r'Furnish\((\d+),',self.station):
            self.assertLess(int(index),len(names))

    def test_platform_labels(self):
        self.assertIn('(S>0?11:12)-2*I+(I==0?1:0)',self.station)
        self.assertIn('11-2*I+(I==0?1:0),12-2*I+(I==0?1:0)',self.station)
        self.assertIn('TrackNo+(TrackNo>10)', self.station)
        self.assertNotIn('1 - 12',self.station)
        tracks=[start-2*i+(i==0) for i in range(5,-1,-1) for start in (11,12)]
        self.assertEqual(tracks,list(range(1,11))+[12,13])

    @unittest.skipUnless(REGION.exists(), 'local Bern region not installed')
    def test_station_roof_cut(self):
        # The roof and the Baldachin share a survey section. Only two old faces are replaced.
        region = (SRC / 'BernPreview.h').read_text().split('auto OldCeiling=', 1)[1].split('return true;', 1)[0]
        height, eps, left, right, back, front = map(float, re.search(
            r'Q.Z-([\d.]+)\)>([\d.]+).*?U<([\d.]+).*?U>([\d.]+).*?D< *(-[\d.]+).*?D> *(-[\d.]+)', region).groups())
        hits = []
        with REGION.open('rb') as stream:
            magic, count = struct.unpack('<4sI', stream.read(8))
            self.assertEqual(magic, b'SL01')
            for _ in range(count):
                ox, oy = struct.unpack('<ii', stream.read(8))
                for section in range(3):
                    nv, ni = struct.unpack('<II', stream.read(8))
                    if section != 1 or not (-113400 <= ox <= -63000 and -50400 <= oy <= 0):
                        stream.seek(nv*32 + ni*4, 1)
                        continue
                    inside = []
                    for x, y, z, *_ in struct.iter_unpack('<8f', stream.read(nv*32)):
                        x, y = x + ox + 92110, y + oy + 21346
                        u, v = .971014*x - .239022*y, .239022*x + .971014*y
                        inside.append(abs(z-height)<=eps and left<=u<=right and back<=v<=front)
                    for a,b,c in struct.iter_unpack('<III', stream.read(ni*4)):
                        if inside[a] and inside[b] and inside[c]:
                            hits.append((ox,oy))
        self.assertEqual(hits, [(-100800, -37800)] * 2)

    def test_vehicle_spawn_and_lanes(self):
        source = (SRC / 'SLField.cpp').read_text(encoding='utf-8')
        x,y,z = map(int, re.search(r'\{\{(-?\d+),(-?\d+),(\d+)\},[-.\d]+,TEXT\("Schanzenbrücke"\)', source).groups())
        u = .963460613*(x+115764) - .267850046*(y+21138)
        v = .267850046*(x+115764) + .963460613*(y+21138)
        self.assertTrue(3290+35<u<3588-35, (u,v))
        self.assertLess(abs(5294-(v+6500)*629/11700-z), 6)
        gate = float(re.search(r'Dist2D\(Local->GetActorLocation\(\),P\)>([0-9.]+)',source).group(1))
        hide = float(re.search(r'DistSquared2D\(P,Local->GetActorLocation\(\)\)<FMath::Square\(([0-9.]+)',source).group(1))
        self.assertLess(hide, gate)
        for end in (-17400,13400):
            for lane in (2299,2571,2929,3201):
                self.assertGreater(math.hypot(lane-u,end-v)-40,gate)
        profile = source.split('Profile[][2]=', 1)[1].split(';',1)[0]
        pairs = [tuple(map(int, row)) for row in re.findall(r'(-?\d+),(\d+)',profile)]
        self.assertIn((-6500,5294), pairs)
        self.assertIn((5200,4665), pairs)
        for (a,h),(b,k) in segments(pairs):
            self.assertGreater(b,a)
            self.assertLess(abs(k-h)/(b-a), .085)

    def test_articulated_route(self):
        survey = points('BernPreview.h', 'TramRoute')
        def direction(a,b):
            length = math.dist(a[:2], b[:2])
            return ((b[0]-a[0])/length, (b[1]-a[1])/length)
        legs = [direction(a,b) for a,b in segments(survey)]
        pos = [(-86663.30,-11770.21)]
        for i,(x,y,_) in enumerate(survey[:16]):
            a,b = legs[max(0,i-1)]
            c,d = legs[i]
            factor = 200/(1+a*c+b*d)
            pos.append((x-(b+d)*factor,y+(a+c)*factor))
        route = sum(math.dist(a,b) for a,b in segments(pos[:-1]))
        self.assertAlmostEqual(route,28185,delta=9)
        self.assertGreater(math.dist(*pos[-2:]), 3*538+269)
        for p,q,r in zip(pos,pos[1:],pos[2:]):
            a,b=direction(p,q)
            c,d=direction(q,r)
            # Opposite corners cannot intersect and the extended bellows cover the gap.
            gap=114*math.hypot(c-a,d-b)
            self.assertLess(gap,29)
            self.assertLess(30+gap,59)


if __name__ == '__main__':
    unittest.main(verbosity=2)
