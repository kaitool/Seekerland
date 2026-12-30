"""Local cm checks for the Bern bakery, café, Reithalle and Kocherpark.

Run python3 -B Tests/fab_stadtleben_test.py. Model half extents are from the
UE 5.9 static mesh bounds (30 Dec 2026), so source-only checkouts work too.
These tests do not launch Unreal or require a copy of the Fab packs.
"""
import itertools
import math
from pathlib import Path
import re
import unittest

SRC = Path(__file__).resolve().parents[1] / 'Source' / 'Seekerland'
hall, cafe, park, reit = [(SRC / ('SL' + name + '.inl')).read_text()
                          for name in ('Bahnhofhalle', 'CafeWander', 'KocherLaube', 'ReitProps')]
street = (SRC / 'SLBernStreet.h').read_text()
pond = (SRC / 'SLKocherWeiher.inl').read_text()
MACHINE = (41.5, 28.5638, 22.25)
KETTLE = (12.0237, 6.5683, 8.9)
GLASS = (3.7013, 3.6966, 3.7029)
CRATE = (24.63, 17.01, 8.7225)


def numbers(pattern, text):
    return tuple(map(float, re.search(pattern, text).groups()))


def footprint(extent, height, yaw, width):
    """QuartierProp scales about the centre of the lower face, then rotates."""
    x, y, z = extent
    scale = min(height/(2*z), width/(2*max(x, y)))
    c, s = abs(math.cos(math.radians(yaw))), abs(math.sin(math.radians(yaw)))
    return scale*(c*x+s*y), scale*(s*x+c*y)


def placements(source, name, extent):
    rows = re.findall(r'QuartierProp\(' + name + r',V\(([-\d.,]+)\),([-\d.,]+)\)', source)
    if not rows:
        raise ValueError("No placement for " + name)
    for pos, args in rows:
        x, y, z = map(float, pos.split(','))
        w, d = footprint(extent, *map(float, args.split(',')))
        yield x-w, x+w, y-d, y+d, z


class Stadtleben(unittest.TestCase):
    def test_optional_models(self):
        registered = set(re.findall(r'TEXT\("(/Game/[^".]+)"\)', (SRC/'SLFab.h').read_text()))
        text = '\n'.join((hall, cafe, park, pond, reit))
        refs = set(re.findall(r'TEXT\("(/Game/(?:TerrazzoCafeCounterStarter|PatioGardenCafe8|'
                              r'ParisianStreet)/Meshes/[^.]+)\.([^"]+)"\)', text))
        self.assertGreaterEqual(len(refs), 18)
        for path, name in refs:
            self.assertEqual(name, path.split('/')[-1])
            self.assertIn(path, registered)
        self.assertNotRegex(text, r'LoadObject<UStaticMesh>|NewObject<AActor>')
        self.assertNotRegex(hall, r'\bBlock\(')

    def test_cafe_counter(self):
        room = cafe.split('void CafeWander()')[1]
        left, right, rear, lip, surface = numbers(
            r'Box\(WalnutSeat,(\d+),(\d+),(-\d+),(-\d+),3199,(\d+)\)', room)
        cutting_mat, = numbers(r'Box\(Oak,(\d+),747,-451,-396,3205,3209\)', cafe)
        props = {'Machine': MACHINE, 'Rack': (28., 11., 15.1), 'Jug': (7.7688, 6.7615, 8.6),
                 'Kettle': KETTLE, 'Saucer': (7.341, 7.341, 3.7), 'FCafeKit::Glass': GLASS}
        boxes = [next(placements(room, k, v)) for k, v in props.items()]
        for l, r, back, front, z in boxes:
            self.assertEqual(z, surface)
            self.assertTrue(left < l < r < cutting_mat < right and rear < back < front < lip)
        for a, b in itertools.combinations(boxes, 2):
            self.assertTrue(a[1] < b[0] or a[0] > b[1] or a[3] < b[2] or a[2] > b[3], (a, b))

    def test_canvas_chairs_face_their_tables_clear_of_steps(self):
        row = cafe.split('for(const V& P:{V(45,130')[1].split('const bool First')[0]
        seats = [(45., 130.)] + [(float(x), float(y)) for x, y in re.findall(r'V\((\d+),(\d+),\d+\)', row)]
        self.assertEqual(len(seats), 5)
        h, limit = numbers(r'QuartierProp\(BistroSeat,P-V\(0,0,2\),([\d.]+),D.Rotation\(\).Yaw-90.,([\d.]+)\)', cafe)
        edge, = numbers(r'Box\(Stone,(\d+),475,0,58,3036,3107\)', cafe)
        chair = (22., 24.3581, 45.0049)
        for x, y in seats:
            tx, ty = (103., 145.) if x < 166. else (196., 211.)
            yaw = math.degrees(math.atan2(ty-y, tx-x))-90.
            width, _ = footprint(chair, h, yaw, limit)
            self.assertLess(x+width, edge)
            self.assertGreater(math.hypot(tx-x, ty-y), 32.+footprint(chair, h, 0, limit)[1])

    def test_bakery_windows_and_service_lane(self):
        for name, shape in [('Dome', (15.2, 15.2, 14.8)), ('Tray', (24.6, 15.6, 3.4)),
                            ('Flowerpot', (17.1265, 17.1265, 14.1928)), ('Fern', (31.3461, 28.9368, 15.9473))]:
            for l, r, back, front, _ in placements(hall, name, shape):
                self.assertTrue(-533 < l < r < -179 or 179 < l < r < 533)
                self.assertTrue(324 < back < front < 378)
        for name, shape in [('Espresso', MACHINE), ('Mug', (5.9294, 4.4433, 4.75)), ('Kettle', KETTLE)]:
            for l, r, back, front, z in placements(hall, name, shape):
                self.assertTrue(260 < l < r < 532 and 63 < back < front < 157)
                self.assertEqual(z, 96)

    def test_crust_and_central_tray(self):
        bands = hall.split('FSection Bands[]=')[1].split('};')[0]
        profile = [tuple(map(float, p.split(','))) for p in re.findall(r'\{([.\d,-]+)\}', bands)]
        self.assertEqual(profile[0][1], 0.)
        self.assertEqual(max(r for r, _, _ in profile), 1.)
        for a, b in zip(profile, profile[1:]):
            self.assertTrue(a[1] < b[1] < 1. and a[2] < b[2])
        step, = numbers(r'BakeryLoaf\(X-101\.\+(\d+)\.\*J,116,98', street)
        centres = [-101.+step*i for i in range(6)]
        gap, = numbers(r'Front && FMath::Abs\(X\)<([\d.]+)', hall)
        self.assertEqual([x for x in centres if abs(x)<gap], [-21., 19.])
        args = numbers(r'QuartierProp\(Tarts,V\(0,D,H\),([\d.]+),([-.\d]+),([\d.]+)\)', hall)
        half, depth = footprint((23.5, 15., 2.8), *args)
        self.assertLess(half+18., min(abs(x) for x in centres if abs(x)>=gap))
        self.assertTrue(81. < 116.-depth and 116.+depth < 148.)

    def test_reithalle_bottle_crates(self):
        cases = list(placements(reit, 'FCafeKit::Crate', CRATE))
        self.assertEqual(len(cases), 2)
        for l, r, back, front, z in cases:
            self.assertTrue(-323. < back < front < 519. and z == 104.)
            x = math.copysign(1219., l)
            j = 0 if x > 0 else -2
            for k in range(4):
                y = 96. + j*110. - 30. + k*14.
                self.assertTrue(l < x-4.6 < x+4.6 < r and back < y-4.6 < y+4.6 < front)

    def test_park_endgame(self):
        rows = park.split('int Position[][3]=')[1].split('};')[0]
        pieces = [tuple(map(int, pos.split(','))) for pos in re.findall(r'\{([\d,]+)\}', rows)]
        self.assertEqual(len(pieces), len({(x,y) for x,y,_ in pieces}))
        self.assertTrue(all(1 <= x <= 8 and 1 <= y <= 8 for x,y,_ in pieces))
        for side in (pieces[:6], pieces[6:]):
            self.assertEqual(sum(kind == 2 for _,_,kind in side), 1)
        l, r, back, front, top = numbers(r'Box\(GreenCedar,(\d+),(\d+),(\d+),(\d+),2909,(\d+)\)', park)
        a, b, y, z, base = numbers(r'Box\(WalnutSeat,(\d+),(\d+),(\d+),(\d+),(\d+),2915.3\)', park)
        self.assertTrue(l < a < b < r and back < y < z < front and top == base)

    def test_pond_scarf_and_spill(self):
        x, y, z, height, yaw, width = numbers(
            r'QuartierProp\(FCafeKit::Atlas,P\(([\d.]+),([\d.]+),([\d.]+)\),([\d.]+),Degrees\+([\d.]+),([\d.]+)\)', pond)
        u, v = footprint((7.6296, 9.9181, 1.679), height, yaw, width)
        self.assertTrue(-15. < x-u < x+u < 15. and -12. < y-v < y+v < 13. and z >= 46.)
        rim, reach, high, drop = numbers(
            r'Jet\+U\*\(([\d.]+)\+([\d.]+)\*T\)\+Up\*\(([\d.]+)-([\d.]+)\*T\*T\)', pond)
        landing, = numbers(r'Splash=Jet\+U\*([\d.]+)\+Up', pond)
        self.assertAlmostEqual(rim+reach, landing)
        self.assertTrue(-1. < high-drop < 0.)


if __name__ == '__main__':
    unittest.main()
