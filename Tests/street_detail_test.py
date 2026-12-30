"""Street details in Sulgenau and at Wildhainweg 3, in centimetres.

Run python3 -B Tests/street_detail_test.py. The optional survey cases read
the local region.bin. These checks do not simulate Unreal rendering.
"""
import math
import re
import unittest

if __package__:
    from . import sulgenau_test as shop
    from .tram_museum_test import area, clip
else:
    import sulgenau_test as shop
    from tram_museum_test import area, clip

bern = shop.bern
details = shop.shops.split('void SulgenStopHouses(){')[1].split('void SulgenRoom(')[0]
houses, fittings = details.split('void SulgenCafeDetails(')
wild = (bern.SRC / 'SLWildhain.inl').read_text()


def values(row):
    return tuple(map(float, row.split(',')))


def local(a, b, p):
    length = math.dist(a[:2], b[:2])
    c, s = (b[0]-a[0])/length, (b[1]-a[1])/length
    dx, dy = p[0]-a[0], p[1]-a[1]
    return c*dx+s*dy, c*dy-s*dx, p[2]-a[2]


fronts = [(values(a), values(b)) for a, b in re.findall(
    r'(?:Frame|StairBay)\(V\(([-.\d,]+)\),V\(([-.\d,]+)\)\)', houses)]


class Details(unittest.TestCase):
    def test_no_new_collision_or_object_load(self):
        self.assertIn('SulgenStopHouses();', shop.front)
        self.assertIn('SulgenCafeDetails(Z+108);', shop.room)
        self.assertNotRegex(houses+fittings, r'Block\(|(?:Face|Box|Rod)\((?:Stone|Slate),')
        self.assertNotRegex(houses+fittings, r'NewObject|LoadObject|QuartierProp\(|Letter\(|Glow\(')
        # The runtime text font rendered the old bullet as an empty rectangle.
        self.assertNotIn('•', shop.room+shop.front.split('SulgenStopHouses();')[0])

    def test_counter_and_pastry_case(self):
        box = shop.numbers(r'Block\((\d+),(-\d+),Z\+\d+,(\d+),(\d+),\d+\)', shop.room.split('}else{')[1])
        left, right, back, front = shop.numbers(
            r'Box\(HonedLimestone,(\d+),(\d+),(-\d+),(-\d+),Z\+102,Z\+108\)', shop.room)
        l, r, b, f = shop.numbers(
            r'constexpr double L=([.\d]+),R=([.\d]+),Back=([-.\d]+),Front=([-.\d]+)', fittings)
        # Include the case posts and the stone overhang in the bounds.
        self.assertTrue(left <= l-2 < r+2 <= right)
        self.assertTrue(back <= b-2 < f+2 <= front)
        self.assertEqual(shop.bounds((left, back), (right, front)), box)
        self.assertGreater(l-2, 366+12)  # tip bowl
        for i in range(5):
            x, d = l+20+i*32, f-26
            self.assertTrue(l+2 < x-10 < x+10 < r-2)
            self.assertTrue(b+2 < d-6-13 < d+13 < f-10)
        for u, d in bern.samples(shop.route(shop.doors[0][0]), 2):
            self.assertGreater(shop.rectangle_gap(u, d, box), shop.radius+40)
            self.assertGreater(u-24.5, shop.radius+40)  # framed prints

    def test_centres_and_stair_bays(self):
        self.assertEqual(len(fronts), 3)
        sill, = shop.numbers(r'GraniteBase,2,Span-2,6,12,-48,(\d+)\)', houses)
        door, = shop.numbers(r'Bronze,C-61,C\+61,6,12,(\d+),288\)', houses)
        self.assertEqual(sill, door)  # flush panels must not overlap
        a, b = fronts[-1]
        seam = values(re.search(r'Joint=\(V\(([-.\d,]+)\)-Origin\)\|Along', houses)[1])
        joint, depth, _ = local(a, b, seam)
        self.assertLess(abs(depth), 1)
        for lo, hi in ((0, joint), (joint, math.dist(a, b))):
            pitch = (hi-lo)/4
            self.assertGreater(pitch/2-(87+17), 6.5)  # shutter to gutter
        for west, east in fronts[:2]:
            self.assertGreater(math.dist(west, east)/2-61, 20)
        # No trim intrudes into the shared footway or the open door swings.
        for a, b in fronts:
            ends = [shop.local(*p)[:2] for p in (a, b)]
            for door, _, _ in shop.doors:
                for p in bern.samples(shop.route(door), 4):
                    self.assertGreater(shop.rectangle_gap(*p, shop.bounds(*ends)), shop.radius+36)


def roof_level(triangles, x, y):
    for (ax, ay, az), (bx, by, bz), (cx, cy, cz) in triangles:
        dx, dy, ex, ey = bx-ax, by-ay, cx-ax, cy-ay
        den = dx*ey-dy*ex
        if abs(den) < 1e-8:
            continue
        u, v = ((x-ax)*ey-(y-ay)*ex)/den, ((y-ay)*dx-(x-ax)*dy)/den
        if min(u, v, 1-u-v) >= -1e-7:
            return az + u*(bz-az) + v*(cz-az)
    raise AssertionError(f'Soffit outside measured roof at {(x, y)}')


@unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
class SurveyDetails(unittest.TestCase):
    def test_fronts_follow_actual_walls_and_reach_ground(self):
        walls, terrain = (bern.survey_section((-126000, 63000), layer) for layer in (2, 0))
        for i, (a, b) in enumerate(fronts):
            span = math.dist(a, b)
            triangles = [[local(a, b, p) for p in t] for t in walls]
            panel = [[(u, z, d) for u, d, z in t] for t in triangles
                     if all(-.1 < u < span+.1 and abs(d) < 1 for u, d, z in t)]
            self.assertEqual(len(panel), 25 if i == 2 else 2)
            top, base = (1703, -85) if i == 2 else (1632, -48)
            filled = area(clip(panel, 1, span-1, 0, top))
            self.assertAlmostEqual(filled, (span-2)*top, delta=.01)
            floor = clip([[local(a, b, p) for p in t] for t in terrain], 1, span-1, 0, 30)
            heights = [z for patch in floor for _, _, z in patch]
            self.assertLess(base, min(heights))
            self.assertGreater(47, max(heights))

    def test_auto_facades_removed_only_on_measured_run(self):
        self.assertIn('Site.Y>67715. && Site.Y<69695. && N.X<-.98', shop.shops)
        self.assertIn('Site.X+120477.-(Site.Y-67715.)*241./1980.)<1.', shop.shops)
        a, b = fronts[-1]
        intervals = []
        for tri in bern.survey_section((-126000, 63000), 2):
            for i in range(3):
                p, q, tip = tri[i:]+tri[:i]
                length = math.dist(p[:2], q[:2])
                if abs(p[2]-q[2]) > 12 or tip[2] < max(p[2], q[2])+65 or length < 188:
                    continue
                x, y = (p[0]+q[0])/2, (p[1]+q[1])/2
                if 67715 < y < 69695 and (p[1]-q[1])/length < -.98 and abs(x+120477-(y-67715)*241/1980) < 1:
                    intervals.append((local(a, b, p)[0], local(a, b, q)[0]))
        intervals.sort()
        self.assertEqual(len(intervals), 5)
        self.assertAlmostEqual(intervals[0][0], 0)
        self.assertAlmostEqual(intervals[-1][1], math.dist(a, b))
        for (_, hi), (lo, _) in bern.segments(intervals):
            self.assertAlmostEqual(hi, lo)

    def test_gable_and_west_soffit_below_existing_roof(self):
        nw, ne = (values(s) for s in re.search(r'NW\(([-\d,]+)\),NE\(([-\d,]+)\)', wild).groups())
        roof = [[local(ne, nw, p) for p in tri] for tri in bern.survey_section((-151200, -37800), 1)]
        roof = [t for t in roof if all(5000 < z < 5650 and -20 < u < 1360 for u, d, z in t)]
        drop, = shop.numbers(r'Drop\(0,0,(\d+)\),Return\(A.X,-2,A.Z\)', wild)
        self.assertTrue(0 < drop < 23)
        self.assertIn('V(B.X,-2,B.Z)-Drop,Return-Drop,-V::UpVector', wild)
        self.assertIn('End+Inset-Drop,Return+Inset-Drop,-V::UpVector', wild)
        ridge = values(re.search(r'A\(X,X<0[^;]+,B\(([-\d,]+)\)', wild)[1])
        for edge in ((-13, 88, 5175), (1354, 109, 5171)):
            for x, y, z in bern.samples([edge, ridge], 18):
                for depth in (5, y/2, y-3):
                    gap = roof_level(roof, x, depth) - (z-drop)
                    self.assertTrue(13 < gap < 21, (x, depth, gap))
        far = values(re.search(r'const V End\(([-.\d,]+)\)', wild)[1])
        for x, y, z in bern.samples([(1354, -2, 5171), far], 38):
            if y < far[1]+3:
                continue
            for inset in (2, 60, 119):
                underside = z-drop+inset*(ridge[2]-5171)/(1354-ridge[0])
                gap = roof_level(roof, x-inset, y) - underside
                self.assertTrue(13 < gap < 21, (x, y, gap))


if __name__ == '__main__':
    unittest.main()
