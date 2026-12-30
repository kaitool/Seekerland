"""Café and florist to the east-side line 19 stop, in centimetres.

Run python3 -B Tests/sulgenau_test.py. Model the authored geometry, not UE physics.
"""
import math
import re
import unittest

if __package__:
    from . import riverside_test as bern
    from . import town_life_test as town
    from .tram_museum_test import area, clip
else:
    import riverside_test as bern
    import town_life_test as town
    from tram_museum_test import area, clip


def numbers(pattern, text):
    return tuple(map(float, re.search(pattern, text).groups()))


shops = (bern.SRC / 'SLQuartiere.inl').read_text()
room, front = shops.split('void SulgenRoom(', 1)[1].split('void SulgenauFront()', 1)
street = (bern.SRC / 'SLBernStreet.h').read_text().split('void MonbijouStop(', 1)[1].split('void Eigerplatz()', 1)[0]
grid = (bern.SRC / 'BernPreview.h').read_text()
runner = (bern.SRC / 'SLRunner.cpp').read_text()
radius, half_height = numbers(r'InitCapsuleSize\((\d+), (\d+)\)', runner)
walker, = numbers(r'WalkerRadius=([\d.]+)', (bern.SRC/'SLRide.inl').read_text())
x, y, level, x1, y1 = numbers(r'Frame\(V\(([-\d]+),(\d+),(\d+)\),V\(([-\d]+),(\d+),', front)
span = math.hypot(x1-x, y1-y)
c, s = (x1-x)/span, (y1-y)/span
split, = numbers(r'SulgenRoom\(0\.,([.\d]+),false\)', front)
florist, cafe = numbers(r'Z=Flowers\?([.\d]+):([.\d]+)', room)
fraction, = numbers(r'Half=([.\d]+)\*W', room)
doors = [(split-split/8, split/4, cafe), (split+(span-split)/8, (span-split)/4, florist)]


def local(east, south, h=0):
    return (east-x)*c+(south-y)*s, (south-y)*c-(east-x)*s, h-level


def world(u, d):
    return x+c*u-s*d, y+s*u+c*d


def route(door):
    # Cross between the tree and menu board. Pass in front of the shelter,
    # then turn towards the actual door marker derived from both axles.
    a, b, end = bern.points('SLBus.inl', 'Route')[-3:]
    ax, ay = [(p-q)/math.dist(a[:2], b[:2])+(q-r)/math.dist(b[:2], end[:2])
              for p, q, r in zip(a, b, end)][:2]
    length = math.hypot(ax, ay)
    du, dd = numbers(r'FPlatform\{Base,Along,Out,Base\+Along\*([.\d]+)\+Out\*([.\d]+)\}',
                     (bern.SRC/'SLTramService.inl').read_text())
    pad = local(b[0]+(du*ax+dd*ay)/length, b[1]+(du*ay-dd*ax)/length)[:2]
    aisle = 440 if door < split else 1466
    return [(aisle, -350), (door, -350), (door, 330), (1298, 330), (1298, 750), (pad[0]-200, 750), pad]


def rectangle_gap(u, d, block):
    x0, y0, w, depth = block
    return math.hypot(max(0, abs(u-x0)-w), max(0, abs(d-y0)-depth))


def bounds(a, b):
    return ((a[0]+b[0])/2, (a[1]+b[1])/2, abs(a[0]-b[0])/2, abs(a[1]-b[1])/2)


class Access(unittest.TestCase):
    def test_pavement_ends_at_both_returns(self):
        start, end = bern.points('BernPreview.h', 'MonbijouTram')[1:3]
        length = math.dist(start[:2], end[:2])
        a, b = [(q-p)/length for p, q in zip(start[:2], end[:2])]
        edge, = numbers(r'ShopEdge=([.\d]+)', grid)
        left, right = numbers(r'if\(Sulgenau && Side<0\.\)Strip\(8,([.\d]+),([.\d]+),Far,ShopEdge\)', grid)
        self.assertIn('Sulgenau?ShopEdge-Road->Outer+8.', grid)
        for u, stop in ((0, left), (span, right)):
            px, py = world(u, 0)
            dx, dy = px-start[0], py-start[1]
            self.assertAlmostEqual(dx*a+dy*b, stop, delta=.15)
            # Never extend through the facade. The stone floor projects 8 cm.
            self.assertTrue(0 < dx*b-dy*a-edge < 8)
        self.assertIn('Box(Stone,L,R,-660,8,Z-42,Z)', room)
        self.assertIn('ShopRamp(Stone,0.)', room.split('if(!FApp::CanEverRender()')[0])
        footway = float(grid.split('const double Levels[]={', 1)[1].split('}', 1)[0].split(',')[8])
        self.assertEqual(numbers(r'ShopRamp\(PolishedSill,([.\d]+)\)', room), (footway,))

    def test_door_to_bus_clearance(self):
        ox, oy = numbers(r':V\(([-.\d]+),(\d+),2056\)', street)
        k, = numbers(r'South\?\.178:([.\d]+),1\.', street)
        unit = math.hypot(k, 1)
        # Solid back, side, bin, board and bench rectangles, excluding the roof.
        base, = numbers(r'A=Ground\(U,([-.\d]+)\)', street)
        seats = numbers(r'for\(double X:\{([-.\d]+),([-.\d]+)\}\)', street)
        blocks = []
        for block in re.findall(r'Block\(([^()]+)\);', street.split('const V Sales')[0]):
            u, d, z, w, depth, h = block.split(',')
            if z.isnumeric() and float(z)-float(h) > 2*half_height+30:
                continue
            for offset in seats if u == 'X' else [float(u)]:
                blocks.append((offset, float(d)+base, float(w), float(depth)))
        self.assertEqual(len(blocks), 6)
        tree = numbers(r'Bed\(([-\d]+),(\d+),0\); Bed\(-120884', (bern.SRC/'SLCafeWander.inl').read_text())
        probe, = numbers(r'Arm->ProbeSize = (\d+)', runner)
        waiting = [bounds(a, b) for a, b in town.platform_jobs()]
        for door, width, z in doors:
            # Handle projects 9 cm past the open leaf pivot. Allow the shoulder camera.
            self.assertGreater(width*fraction-4-9-2.1, max(radius, 42+probe))
            self.assertGreater(279-z, 2*half_height)
            for u, d in bern.samples(route(door), 2):
                px, py = world(u, d)
                self.assertGreater(math.dist((px,py), tree), radius+math.hypot(31,31))
                # Project back to stop coordinates so oriented blocks retain their extents.
                a = ((px-ox)*k+py-oy)/unit
                b = ((py-oy)*k-(px-ox))/unit
                self.assertLess(b, -334-radius)
                for block in blocks:
                    self.assertGreater(rectangle_gap(a, b, block), radius, (u, d, block))
                for job in waiting:
                    self.assertGreater(rectangle_gap(a, b, job), radius+walker+5)

    def test_aisles_and_visitors(self):
        # Use the actual furniture colliders, including the two sets of booths.
        tables = numbers(r'for\(double X:\{([.\d]+),([.\d]+)\}\)Block', room)
        fixtures = []
        for row in re.findall(r'Block\(([^()]+)\);', room.split('if(Flowers){', 1)[1]):
            u, d, _, w, depth, _ = row.split(',')
            for centre in tables if u == 'X' else [float(u)]:
                fixtures.append((centre, float(d), float(w), float(depth)))
        self.assertEqual(len(fixtures), 6)
        # Bound every random stop of the café pair and the full florist route.
        spread, = town.numbers(r'Break=Rng.FRandRange\(-([\d.]+)f,')
        people = [(float(a),float(b),spread,0) for a,b in
                  re.findall(r'Shop\((\d+)\+Break,(\d+),', town.TOWN)]
        a,b,p,q = town.numbers(r'Shop\((\d+),(\d+),\d+\),Shop\((\d+),(\d+),\d+\)')
        people.append(bounds((a, b), (p, q)))
        self.assertEqual(len(people), 3)
        for door, _, _ in doors:
            for u, d in bern.samples(route(door), 2):
                for block in fixtures:
                    self.assertGreater(rectangle_gap(u,d,block), radius)
                for person in people:
                    self.assertGreater(rectangle_gap(u,d,person), radius+walker+5)


@unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
class SurveyAccess(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.grid = bern.terrain()

    floor = bern.Survey.floor

    def test_survey_wall_openings(self):
        self.assertIn('Q.Z-2016.:Edge==1?2340.-Q.Z', shops)
        walls = [[local(*p) for p in tri] for tri in bern.survey_section((-126000,63000), 2)]
        gate = [t for t in walls if all(-2 <= u <= 1975 and abs(d)<2.1 for u,d,z in t)
                and min(p[2] for p in t)<2340-level]
        self.assertEqual(len(gate), 5)
        self.assertIn('WellFragments(T,Kept', shops.split('auto SulgenFace', 1)[1].split('Indices=MoveTemp(Kept)', 1)[0])
        face = [[(u,z,d) for u,d,z in t] for t in gate]
        for door, width, z in doors:
            left, right = door-width*fraction, door+width*fraction
            self.assertAlmostEqual(area(clip(face,left,right,z,z+2*half_height)), (right-left)*2*half_height, delta=.01)
            # No uncut return or party wall crosses the main aisle.
            rest = [t for t in walls if t not in gate and min(p[2] for p in t) < z+2*half_height]
            self.assertFalse(list(clip(rest,left,right,-400,280)))

    def test_thresholds_and_ground_to_stop(self):
        length, drop = numbers(r'Run\(0,([.\d]+),-([.\d]+)\)', room)
        angle, = numbers(r'SetWalkableFloorAngle\(([.\d]+)f', runner)
        self.assertIn('A(Door-Half,8,Z+Lift),B(Door+Half,8,Z+Lift)', room)
        self.assertIn('Outer(Door+S*W*.5,8,Z+Lift-14)', room)
        for door, width, z in doors:
            half = fraction*width
            self.assertLess(math.hypot(drop/length,14/(width/2-half)),math.tan(math.radians(angle)))
            self.assertLess(drop/length, .10)
            for i in range(61):
                u = door+width*(i/60-.5)
                foot = self.floor(*world(u, 8))[0]-level
                self.assertLess(0, z-foot)
                self.assertGreater(foot, z-14)
                self.assertLess(z-drop, self.floor(*world(u,8+length))[0]-level)
            for offset in (-radius, 0, radius):
                last = z
                for u, d in bern.samples(route(door+offset), 1):
                    h, nz = self.floor(*world(u,d))
                    h -= level
                    if d <= 8+length:
                        ramp = z-drop*max(0,d-8)/length
                        if d <= 8:
                            self.assertLess(h,z)
                        h = max(h,ramp)
                    self.assertGreater(nz, .9)
                    self.assertLess(abs(h-last), .15, (u,d,h,last))
                    last = h


if __name__ == '__main__':
    unittest.main()
