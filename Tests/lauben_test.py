"""Kramgasse and Gerechtigkeitsgasse. Run python3 -B Tests/lauben_test.py.

Check the local geometry and the optional survey in cm, without launching Unreal.
"""
import math
import re
import unittest

if __package__:
    from . import riverside_test as bern
    from .tram_museum_test import clip
else:
    import riverside_test as bern
    from tram_museum_test import clip


street = (bern.SRC / 'SLBernStreet.h').read_text()
runner = (bern.SRC / 'SLRunner.cpp').read_text()
radius, half = map(float, re.search(r'InitCapsuleSize\((\d+), (\d+)\)', runner).groups())
rows = street.split('KramRows[]={', 1)[1].split('};', 1)[0]
fronts = [tuple(map(int, row.split(','))) for row in re.findall(r'\{([^{}]+)\}', rows)]
cases = street.split('void Kramlauben(', 1)[1].split('LaubenPosters(', 1)[0].rsplit('if(', 1)[1]
keys = list(map(int, re.findall(r'T.X==(-?\d+)\.', cases)))
left, right, back, front, base, top = map(float, re.search(
    r'Box\(Stone,Mid-(\d+),Mid\+(\d+),(\d+),(\d+),(-?\d+),(\d+)\)', cases).groups())


def arcades():
    for x, y, u, w, z, _, _, style, count in fronts:
        if x not in keys:
            continue
        length = math.hypot(u-x, w-y)
        yield x, (x+u)/2, (y+w)/2, z, (u-x)/length, (w-y)/length, length/count


def escape(bay, sign):
    return [(0, 101), (sign*bay/2, 101), (sign*bay/2, 430)]


def paired_walks():
    atlas = (bern.SRC / 'SLField.cpp').read_text().split('FWalk Walks[]=', 1)[1].split('};', 1)[0]
    stops = {name: tuple(map(float, xyz.split(','))) + (float(yaw),) for xyz, yaw, name in re.findall(
        r'\{\{\{([-\d.,]+)\},([-\d.]+),TEXT\("([^"]+)"\)', atlas)}
    for name in ('Kramgasse', 'Gerechtigkeitsgasse'):
        yield stops[name+' West'], stops[name+' Ost']


class Lauben(unittest.TestCase):
    def test_map_walks_face_each_other_inside_the_arcade(self):
        for west, east in paired_walks():
            self.assertTrue(any(math.dist(west[:2], (x-s*101, y+c*101)) < .02
                                for _, x, y, _, c, s, _ in arcades()))
            for start, end in ((west, east), (east, west)):
                yaw = math.degrees(math.atan2(end[1]-start[1], end[0]-start[0]))
                self.assertAlmostEqual(start[3], yaw, delta=.01)
            for a, b in bern.samples([west[:2], east[:2]], 4):
                # Test against each parcel's own orientation at the lot seams.
                depths = []
                for x, y, u, w, *_ in fronts:
                    length = math.hypot(u-x, w-y)
                    c, s = (u-x)/length, (w-y)/length
                    d = (b-y)*c-(a-x)*s
                    if -5 <= (a-x)*c+(b-y)*s <= length+5 and abs(d) < 400:
                        depths.append(d)
                self.assertTrue(depths, (a, b))
                for d in depths:
                    self.assertGreater(min(d-45, 162-d), radius+10, (a, b))

    def test_two_open_archways_at_each_case(self):
        self.assertEqual(len(keys), 5)
        self.assertCountEqual(keys, [r[0] for r in arcades()])
        self.assertIn('Mid=Span*.5', cases)
        self.assertIn('FinishBernCollision({Stone,Slate})', street)
        for x, *_, style, count in fronts:
            if x in keys:
                self.assertEqual(count % 2, 0, x)  # centred on an interior pier
                self.assertNotIn(style, (3, 9))    # no café tables in the exits
        # Include the metal drip edge, the shop glass and the stepped end plinths.
        self.assertLessEqual(max(left, right), 81)
        self.assertTrue(169 < back < 222 < front <= 240)
        for x, *_, bay in arcades():
            self.assertGreater(bay-32-81, 200, x)
            for sign in (-1, 1):
                for u, d in bern.samples(escape(bay, sign), 2):
                    gap = min(d-45, bay-32-abs(u),
                              math.hypot(max(0, abs(u)-29), max(0, 162-d, d-229)),
                              math.hypot(max(0, abs(u)-81), max(0, 205-d, d-240)))
                    self.assertGreater(gap, radius+10, (x, u, d))

    def test_street_sight_and_reappearance(self):
        # Both observers are within the duel's range. Their rays to the centre
        # slipped past the original 46 cm shaft. The new backing must cover even
        # the far corners of the runner's footprint at the rear plane of the case.
        self.assertLess(math.hypot(125, 430-101), 550)
        self.assertGreater(125*(169-101)/(430-101), 23)
        for side in (-1, 1):
            for u in (-radius, radius):
                for d in (101-radius, 101+radius):
                    at_back = u+(125*side-u)*(back-d)/(430-d)
                    self.assertTrue(-left < at_back < right)
            for x, *_, bay in arcades():
                # The whole ray to the neighbouring opening clears both piers.
                self.assertGreater(min(125, bay/2)-radius, max(left, right), x)
                self.assertLess(max(125, bay/2)+radius, bay-32, x)


@unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
class Survey(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.grid = bern.terrain()

    floor = bern.Survey.floor

    def test_map_walk_ground_and_survey_walls(self):
        for west, east in paired_walks():
            for a, b, z, _ in (west, east):
                self.assertAlmostEqual(self.floor(a, b)[0], z, delta=.02)
            x, y = west[:2]
            length = math.dist(west[:2], east[:2])
            c, s = (east[0]-x)/length, (east[1]-y)/length
            for offset in (-radius, 0, radius):
                line = [self.floor(a-s*offset, b+c*offset) for a,b in bern.samples([west[:2], east[:2]], 3)]
                self.assertGreater(min(n for _, n in line), .90)
                self.assertLess(max(abs(q[0]-p[0]) for p,q in bern.segments(line)), 1.5)
            cell = (math.floor(x/12600)*12600, math.floor(y/12600)*12600)
            walls = [[((a-x)*c+(b-y)*s, (b-y)*c-(a-x)*s, h) for a,b,h in tri]
                     for tri in bern.survey_section(cell, 2) if min(p[2] for p in tri) < west[2]+250]
            self.assertFalse(list(clip(walls, -radius, length+radius, -radius, radius)))

    def test_survey_exits_and_sight_height(self):
        for key, x, y, z, c, s, bay in arcades():
            def grade(u, d):
                height, normal = self.floor(x+c*u-s*d, y+s*u+c*d)
                self.assertGreater(normal, .90, (key, u, d))
                return height-z

            cell = (math.floor(x/12600)*12600, math.floor(y/12600)*12600)
            walls = [[((a-x)*c+(b-y)*s, (b-y)*c-(a-x)*s, h-z) for a,b,h in tri]
                     for tri in bern.survey_section(cell, 2)
                     if min(p[2] for p in tri) <= z+250 and max(p[2] for p in tri) >= z-50]
            width = bay/2+radius
            self.assertFalse(list(clip(walls, -width, width, 101-radius, 430+radius)), key)
            for u in (-left, 0, right):
                for d in (back, front):
                    self.assertLess(base, grade(u, d), key)
            for side in (-1, 1):
                # Even a ray to the top of the standing capsule meets solid stone.
                target = grade(0, 101)
                observer = grade(125*side, 430)
                self.assertLess(base, min(target, observer))
                self.assertGreater(top, max(target, observer)+2*half+3)
                for offset in (-radius, 0, radius):
                    path = [(u+offset, d+offset) for u,d in escape(bay, side)]
                    heights = [grade(u, d) for u,d in bern.samples(path, 2)]
                    self.assertLess(max(heights)+2*half+3, 223, key)
                    self.assertLess(max(abs(a-b) for a,b in bern.segments(heights)), 1., key)


if __name__ == '__main__':
    unittest.main()
