"""Welle deck, flights and eastbound bypasses. Run python3 -B Tests/welle_access_test.py.

Centimetres in the local Welle frame. These checks sample static geometry,
not Unreal movement, moving pedestrians or camera recovery.
"""
import math
from pathlib import Path
import re
import struct
import unittest


ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'Source' / 'Seekerland'
REGION = ROOT / 'Content' / 'Geo' / 'Bern' / 'region.bin'
STREET = (SRC / 'SLBernStreet.h').read_text()
WELLE = STREET.split('void Welle()', 1)[1].split('WelleDetail();', 1)[0]
STAIRS = STREET.split('void Platforms()', 1)[1].split('// Southern concourse', 1)[0]
DETAIL = (SRC / 'SLWelleDetail.inl').read_text()
CLOCK = DETAIL.split('void WelleClock(', 1)[1].split('void WelleHallGuides()', 1)[0]
RUNNER = (SRC / 'SLRunner.cpp').read_text()
PREVIEW = (SRC / 'BernPreview.h').read_text()
GUIDES = DETAIL.split('void WelleHallGuides()', 1)[1].split('void WelleDetail()', 1)[0]
PERRONS = STREET.split('void EastPerrons()', 1)[1].split('void PassengerTunnel()', 1)[0]


def numbers(body, pattern):
    return tuple(map(float, re.search(pattern, body).groups()))


def values(body, label):
    data = body.split(label + '[]=', 1)[1].split(';', 1)[0]
    return tuple(map(float, data.strip('{}').split(',')))


def rows(body, label):
    table = body.split(label, 1)[1].split(';', 1)[0]
    return [tuple(map(float, row.split(','))) for row in re.findall(r'\{([^{}]+)\}', table)]


def samples(path, spacing=10):
    for a, b in zip(path, path[1:]):
        count = math.ceil(math.dist(a, b)/spacing)
        for j in range(count):
            yield tuple(x + (y-x)*j/count for x, y in zip(a, b))
    yield path[-1]


TRACKS = STREET.split('static double Island(', 1)[1]
MID, WEST, EAST = (values(TRACKS, name) for name in ('Mid', 'West', 'East'))
RADIUS, HALF = numbers(RUNNER, r'InitCapsuleSize\((\d+),\s*(\d+)\)')
PROBE, = numbers(RUNNER, r'Arm->ProbeSize = (\d+)')
BOOM, = numbers(RUNNER, r'Arm->TargetArmLength = (\d+)')
SHOULDER, = numbers((SRC / 'SeekerCamera.h').read_text(), r'double shoulder = (\d+)')
TOP, RUN, RISE, LAST, COUNT = numbers(
    STAIRS, r'X=(-?[\d.]+)-([\d.]+)\*K,H=([\d.]+)\*\((\d+)-K\)/([\d.]+)')
BOTTOM = TOP - COUNT * RUN
DECK, = numbers(WELLE, r'Frame\(V\(-115764,-21138,(\d+)\)')
LEVEL, = numbers(STAIRS, r'Frame\(V\(-115764,-21138,(\d+)\)')
LANE, WIDTH = numbers(DETAIL, r'Arrow\(X,(\d+),(\d+)\)')
ROWS = rows(PREVIEW, 'ThroughRows[][6]=')
LOW, HIGH, ELEVATION = rows(PREVIEW, 'PerronCuts[]=')[1]
OFFSET, = numbers(GUIDES, r'constexpr double Offset=([\d.]+)')
U = values(PERRONS, 'U')
CENTRES = rows(PERRONS, 'Mid[][9]=')[1]


def station_path():
    """Last approach on tracks 3/4 in the east station frame."""
    path = [(float(x), float(y)+OFFSET) for x, y in re.findall(r'Hall\((-?\d+),(-?\d+)\+Offset\)', GUIDES)]
    turn, finish = numbers(GUIDES, r'Approach\((\d+),Offset\),Approach\((\d+),0\)')
    for x, offset in ((turn, OFFSET), (finish, 0), (U[3], 0)):
        path.append((x, CENTRES[2]+(HIGH-CENTRES[2])*(x-U[2])/(U[3]-U[2])+offset))
    return path


def east_join(x, y):
    return 22845.41015+.99955593*x-.02979838*y, 6135.32518+.02979838*x+.99955593*y


def survey(east=False):
    """Read the local survey once. Apply the platform ridge cut from BernPreview.h."""
    with REGION.open('rb') as stream:
        magic, cells = struct.unpack('<4sI', stream.read(8))
        if magic != b'SL01':
            raise ValueError(magic)
        for _ in range(cells):
            ox, oy = struct.unpack('<ii', stream.read(8))
            for section in range(3):
                nv, ni = struct.unpack('<II', stream.read(8))
                if not (-126000 <= ox <= -88200 and -37800 <= oy <= -12600):
                    stream.seek(32*nv + 4*ni, 1)
                    continue
                points = []
                for x, y, z, *_ in struct.iter_unpack('<8f', stream.read(32*nv)):
                    a, b = x + ox + 115764, y + oy + 21138
                    u, v = .963460613*a - .267850046*b, .267850046*a + .963460613*b
                    if (section == 0 and -124000 < x+ox < -107000 and 3870 < z < 4120
                            and -5660 <= u <= 6670 and -5850 <= v <= 4670):
                        z = 3999
                    if (east and section == 0 and -112000 < x+ox < -94000
                            and -39700 < y+oy < -19500 and 3999 < z < 4088):
                        for left, right in zip(ROWS, ROWS[1:]):
                            if left[0] <= u <= right[0]:
                                t = (u-left[0])/(right[0]-left[0])
                                if (left[1]+t*(right[1]-left[1])-825 <= v
                                        <= left[5]+t*(right[5]-left[5])+825):
                                    z = 3999
                                break
                    points.append((u, v, z))
                for indices in struct.iter_unpack('<3I', stream.read(4*ni)):
                    triangle = [points[i] for i in indices]
                    xx, yy, zz = zip(*triangle)
                    if east:
                        if (max(xx) >= 5900 and min(xx) <= 25300 and max(yy) >= -5580
                                and min(yy) <= 2300 and max(zz) >= ELEVATION and min(zz) < 4450):
                            yield section, triangle
                    elif (max(xx) >= -2700 and min(xx) <= 6050 and max(yy) >= -5200
                            and min(yy) <= 4200 and max(zz) >= LEVEL and min(zz) < DECK + 600):
                        yield triangle


def heights(faces, x, y):
    for (a, b, h), (c, d, m), (e, f, n) in faces:
        det = (d-f)*(a-e) + (e-c)*(b-f)
        if abs(det) < .0001:
            continue
        s = ((d-f)*(x-e) + (e-c)*(y-f))/det
        t = ((f-b)*(x-e) + (a-e)*(y-f))/det
        if min(s, t, 1-s-t) >= -1e-6:
            yield s*h + t*m + (1-s-t)*n


class Welle(unittest.TestCase):
    def test_clock_orientation_and_geometry(self):
        self.assertIn('for(double Side:{-1.,1.})', CLOCK)
        self.assertIn('Side*FMath::Sin(A),0,FMath::Cos(A)', CLOCK)
        self.assertIn('Minute*UE_DOUBLE_PI/30.', CLOCK)
        self.assertIn('Index(Recess,50.+Minute/12.', CLOCK)
        self.assertIn('Disc(Vermilion,Tip+N*.2', CLOCK)
        minute, = numbers(CLOCK, r'constexpr double Minute=([\d.]+)')
        marks, = numbers(CLOCK, r'K<(\d+);\+\+K\)Index\(Recess,K')
        self.assertEqual(marks, 60)
        for face in (-1, 1):
            for slot, degrees in ((0, 0), (15, 90), (minute, 54), (50+minute/12, 304.5)):
                radians = slot*2*math.pi/marks
                x, z = face*math.sin(radians), math.cos(radians)
                # A pedestrian approaching from the opposite side sees
                # the opposite local X as screen right.
                self.assertAlmostEqual(math.degrees(math.atan2(face*x, z)) % 360, degrees)
        self.assertNotRegex(CLOCK, r'\b(?:Block|Glow|Letter|SetTimer|NewObject)\b')
        self.assertEqual(CLOCK.count('Rod('), 2)  # only the suspension

    def test_clock_mounts_and_headroom(self):
        self.assertIn('if(I!=1)WelleClock(Y,Point(15,.5,115));', WELLE)
        self.assertNotIn('Tick(53', WELLE)
        x, z = numbers(CLOCK, r'Centre\((-?\d+),Y,(\d+)\)')
        radius, depth = numbers(CLOCK, r'Radius=([\d.]+),Depth=([\d.]+)')
        board, = numbers(WELLE, r'Box\(Zinc,(-?\d+),-100,Y-13')
        self.assertLess(x+radius, board)
        self.assertGreater(z-radius, 2*HALF+BOOM*math.sin(math.radians(18))+3+PROBE)
        h = rows(WELLE, 'H[][8]=')
        for i, y in enumerate(values(DETAIL, 'Junction')):
            if i == 1:
                continue
            # K=15 is the node at the third roof span, directly on the middle rib.
            fix = h[i][15//5]-DECK-115
            self.assertGreater(fix-5, z+radius)
            # From the white path six metres either way, neither the board
            # nor the west column covers even the outer edge of the dial.
            for side in (-1, 1):
                eye = y+side*600
                face = y+side*depth
                for u, v in samples([(-315, eye), (x-radius, face)], 3):
                    if abs(v-MID[i]-193) <= 13:
                        self.assertGreater(u, -582+13)
                for u, v in samples([(-315, eye), (x+radius, face)], 3):
                    if abs(v-y) <= 17:
                        self.assertLess(u, board)

    @unittest.skipUnless(REGION.is_file(), 'local Bern region not installed')
    def test_clock_faces_clear_the_survey(self):
        if __package__:
            from .station_shell_test import clip
        else:
            from station_shell_test import clip
        faces = list(survey())
        x, z = numbers(CLOCK, r'Centre\((-?\d+),Y,(\d+)\)')
        radius, depth = numbers(CLOCK, r'Radius=([\d.]+),Depth=([\d.]+)')
        for i, y in enumerate(values(DETAIL, 'Junction')):
            if i == 1:
                continue
            for tri in faces:
                poly = tri
                for k, center, half in ((0, x, radius), (1, y, depth+2), (2, DECK+z, radius)):
                    poly = clip(poly, lambda p: p[k]-center+half)
                    poly = clip(poly, lambda p: center+half-p[k])
                    if not poly:
                        break
                self.assertFalse(poly, (i, tri))

    def test_eastern_signs_and_frame(self):
        self.assertNotRegex(GUIDES, r'\bFrame\(|\b(?:Origin|Along|Out|Span)\s*=')
        self.assertNotRegex(GUIDES, r'\bBlock\(|\b(?:Slate|Stone)\b')
        self.assertIn('V(Q|Along,Q|Out,Z)', GUIDES)
        self.assertIn('MakeFromXZ(V::UpVector,Axis(Heading))', GUIDES)
        self.assertIn('Heading=ToWelle?-Run:Run', GUIDES)
        self.assertIn('ToHall?TEXT("Halle"):TEXT("Welle")', GUIDES)
        self.assertIn('J==2 || J==7,ToWelle=J==4 || J==6', GUIDES)
        self.assertEqual([r[0] for r in ROWS[8:11]], [20000, 21000, 22000])
        self.assertEqual(station_path()[:3], [(U[j], CENTRES[j]+OFFSET) for j in range(3)])
        self.assertEqual((U[3], CENTRES[3], CENTRES[4]), (1820, HIGH, LOW))
        # Independent world projection across the two skewed builder frames.
        dx, dy = numbers(GUIDES, r'East=V\((\d+),(-?\d+),0\)')
        a, b = numbers(GUIDES, r'Q=V\((-?\d+),(-?\d+),0\)')
        for x, y in station_path():
            u, v = east_join(x, y)
            station = (a+(dx*x-dy*y)/math.hypot(dx, dy), b+(dy*x+dx*y)/math.hypot(dx, dy))
            welle = (-115764+.963460613*u+.267850046*v, -21138-.267850046*u+.963460613*v)
            self.assertLess(math.dist(station, welle), .05)

    def test_eastern_posts_and_bench_both_directions(self):
        # The three columns lie on the exact platform centreline. The bench
        # preceding the second column uses that column's rotated frame.
        post, = numbers(PERRONS, r'Block\(0,0,175,(\d+),20,176\)')
        seat, depth, width = numbers(PERRONS, r'Block\((-?\d+),0,22,(\d+),(\d+),22\)')
        columns = []
        for j in range(3):
            x, y = U[j], CENTRES[j]
            dx, dy = U[j+1]-x, CENTRES[j+1]-y
            length = math.hypot(dx, dy)
            columns.append((x+dx/2, y+dy/2, dx/length, dy/length))
        for path in (station_path(), station_path()[::-1]):
            for a, b in zip(path, path[1:]):
                dx, dy = ((v-u)/math.dist(a, b) for u, v in zip(a, b))
                for x, y in samples([a, b], 5):
                    for j, (u, v, c, s) in enumerate(columns):
                        along, across = (x-u)*c+(y-v)*s, (y-v)*c-(x-u)*s
                        self.assertGreater(math.hypot(max(0, abs(along)-post), max(0, abs(across)-post)), RADIUS)
                        if j == 1:
                            self.assertGreater(math.hypot(max(0, abs(along-seat)-depth), max(0, abs(across)-width)), RADIUS)
                        # Nearest point on a level spring-arm sweep, both shoulders.
                        for shoulder in (-SHOULDER, SHOULDER):
                            p, q = -BOOM*dx-shoulder*dy, -BOOM*dy+shoulder*dx
                            t = max(0, min(1, ((u-x)*p+(v-y)*q)/(p*p+q*q)))
                            self.assertGreater(math.hypot(x+t*p-u, y+t*q-v), 25+PROBE)

    @unittest.skipUnless(REGION.is_file(), 'local Bern region not installed')
    def test_eastern_survey_and_portals(self):
        floor = ELEVATION+3.5
        path = [(row[0], row[5], max(floor, LEVEL+(floor-LEVEL)*j/2)) for j, row in enumerate(ROWS[:9])]
        path.extend([(20500, (ROWS[8][5]+ROWS[9][5])/2, floor),
                     (21000, ROWS[9][5]+OFFSET/3, floor), (22000, ROWS[10][5]+OFFSET, floor)])
        path.extend((*east_join(u, d), floor) for u, d in station_path())
        faces = list(survey(east=True))
        terrain = [tri for sec, tri in faces if sec != 2]
        self.assertTrue(terrain)
        for x, y, z in samples(path):
            for dy in (-RADIUS, 0, RADIUS):
                self.assertFalse(any(z+.5 < h < z+270 for h in heights(terrain, x, y+dy)), (x, y+dy, z))
        # Vertical facade triangles evade downward height probes. Check the
        # first crossing against the rail cut, the second against PassengerDoor.
        gate, tol = numbers(PREVIEW, r'Abs\(U-([\d.]+)\)<([\d.]+)\)Bits\|=128')
        clip = PREVIEW.split('if(Bits==128){', 1)[1].split('}else{', 1)[0]
        centre, half = numbers(clip, r'Portal\(Second.GetData\(\)\+K,Kept,(-?[\d.]+),([\d.]+)\)')
        door = numbers(PREVIEW, r'Abs\(A-([\d.]+)\)<=([\d.]+) && B>=([-.\d]+) && B<=([-.\d]+)\) Open\|=8;')
        for plane, tolerance, lower, upper in ((gate, tol, centre-half, centre+half), door):
            left, right = next((a, b) for a, b in zip(path, path[1:]) if a[0] < plane < b[0])
            y = left[1] + (right[1]-left[1])*(plane-left[0])/(right[0]-left[0])
            self.assertTrue(lower+RADIUS < y < upper-RADIUS)
            walls = [tri for sec, tri in faces if sec == 2 and
                     all(abs(u-plane) <= tolerance and (d <= 166 if plane == gate else lower <= d <= upper)
                         for u, d, z in tri)]
            self.assertTrue(any(min(d for u, d, z in tri) < y < max(d for u, d, z in tri)
                                and min(z for u, d, z in tri) < floor < max(z for u, d, z in tri)
                                for tri in walls), (plane, y))

    def test_map_starts_face_the_same_stairs(self):
        walks = (SRC / 'SLField.cpp').read_text().split('FWalk Walks[]=', 1)[1].split('};', 1)[0]
        destinations = re.findall(r'\{([-.\d]+),([-.\d]+),([-.\d]+)\},([-.\d]+),TEXT\("[^"]+"\),([-.\d]+)', walks)
        seen = set()
        for east, south, z, yaw, pitch in (map(float, row) for row in destinations):
            a, b = east + 115764, south + 21138
            x, y = .963460613*a - .267850046*b, .267850046*a + .963460613*b
            if not (-2700 < x < 0 and abs(y-MID[4]) < 300):
                continue
            seen.add(z)
            self.assertAlmostEqual(y, MID[4], delta=1)
            aim = math.radians(yaw) + math.atan2(268, 964)
            self.assertAlmostEqual(math.cos(aim), -1 if z == DECK else 1, places=6)
            self.assertLess(abs(y-MID[4]) + abs(math.tan(aim))*2300 + SHOULDER + PROBE, 132)
            if z == DECK:
                self.assertGreater(x, -641+RADIUS)
                self.assertTrue(-18 <= pitch < 0)
                # Behind the upper start, the lift block begins at X = 86 - 137.
                self.assertIn('Block(C,(L+R)*.5,158,137,141,159)', WELLE)
                self.assertLess(x + BOOM*math.cos(math.radians(pitch)) + PROBE, 86-137)
            else:
                self.assertLess(x, BOTTOM-RADIUS)
                self.assertTrue(0 < pitch < 20)
        self.assertEqual(seen, {DECK, LEVEL})

    def test_guide_to_first_drop(self):
        def rows(name):
            body = WELLE.split(name + '[][8]=', 1)[1].split(';', 1)[0]
            return [float(row.split(',')[4]) for row in re.findall(r'\{([^{}]+)\}', body)]

        junctions = values(DETAIL, 'Junction')
        self.assertEqual(junctions, tuple((a+b)/2 for a, b in zip(rows('North'), rows('South'))))
        self.assertEqual(len(junctions), len(MID))
        left, right = numbers(DETAIL, r'A\((-?\d+),Y\+D,1.13\),B\((-?\d+),Junction\[I\]\+D,1.13\)')
        self.assertEqual(right, -315 - 34)
        self.assertIn(f'Pave(GraniteBase,-652,{left:g},Y-142,Y+142', DETAIL)
        for start, end in zip(junctions, MID):
            self.assertLess(abs(start-end)/(right-left), .3)
        lip, end, half = numbers(DETAIL, r'Pave\(Chalk,(-?\d+),(-?\d+),Y-(\d+)')
        self.assertEqual((lip, end-lip), (TOP, 5))
        self.assertLessEqual(half, 135-3)  # Inside the handrail blocks.
        self.assertIn('Box(Slate,-713,-641,D-139,D+139,640,658)', STAIRS)
        self.assertEqual(LAST, COUNT-1)
        self.assertEqual(RISE, DECK-LEVEL)
        step, = numbers(RUNNER, r'MaxStepHeight = (\d+)')
        self.assertLess(RISE/COUNT, min(18, step))
        depth, = numbers(DETAIL, r'constexpr double Platform=(-?[\d.]+)')
        self.assertEqual(DECK+depth, LEVEL)
        start, end = numbers(DETAIL, r'Pave\(GraniteBase,(-?\d+),(-?\d+),Y-137')
        self.assertTrue(start < end < BOTTOM)
        self.assertIn('Face(Canvas,A-W,B-W,B+W,A+W,V::UpVector)', DETAIL)

    def test_bypass_before_white_edge_stripe(self):
        self.assertIn(f'Side=RailY(I,{BOTTOM:g}.)>Y?1.:-1.', DETAIL)
        self.assertIn('MakeFromXZ(V::UpVector,-Along)', DETAIL)
        self.assertIn('Block(X-Run,D+135*S,H+23.,Run,3.,77.)', STAIRS)
        stripe, = numbers(STAIRS, r'Strip\(Chalk,(\d+)\*S')
        self.assertGreater(LANE-RADIUS, 139)
        # Both the player and every chevron must fit past the flight. The
        # outermost paint must also stay clear of the raised edge guide.
        for mid, west in zip(MID, WEST):
            side = 1 if west > mid else -1
            for x in range(-2112, -519):
                rail = mid+(west-mid)*(-x/5000)
                offset = abs(mid+side*LANE-rail)
                self.assertLess(offset+RADIUS, stripe)
                self.assertLess(offset+WIDTH, 204)

    @unittest.skipUnless(REGION.is_file(), 'local Bern region not installed')
    def test_survey_headroom_to_eastern_platform_join(self):
        faces = list(survey())
        # Camera probe at -18 degrees, including a 3 cm character floor gap.
        clearance = 2*HALF + BOOM*math.sin(math.radians(18)) + 3
        lamp, radius = numbers(WELLE, r'Rod\(Honey,V\(-462,Y,(\d+)\),V\(-110,Y,272\),([\d.]+)')
        self.assertGreater(lamp-radius, clearance)
        for mid, west, east in zip(MID, WEST, EAST):
            side = 1 if west > mid else -1
            for dy in (-RADIUS, 0, RADIUS):
                def check(x, y, floor):
                    hits = list(heights(faces, x, y+dy))
                    self.assertFalse(any(floor+1 < z < floor+clearance for z in hits),
                                     (x, y+dy, floor, hits))
                    return hits

                for x in range(-370, -2631, -10):
                    k = min(COUNT, max(0, math.ceil((TOP-x)/RUN)))
                    hits = check(x, mid, DECK-k*RISE/COUNT)
                    if x >= -641:  # Deck replaces the short slate landing.
                        self.assertTrue(any(abs(z-DECK) < .1 for z in hits), (x, mid+dy, hits))
                for turn in range(0, int(LANE), 10):
                    check(-2300, mid + side*turn, LEVEL)
                for x in range(-2300, 6001, 20):
                    # Rejoin the centre before the first benches and sign posts.
                    y = mid + side*LANE*min(1, -x/520) if x < 0 else mid+(east-mid)*x/6000
                    check(x, y, LEVEL)


if __name__ == '__main__':
    unittest.main()
