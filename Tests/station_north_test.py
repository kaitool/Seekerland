"""Northern islands at Bern HB. Check the actual terrain and both stair cuts in cm."""
import math
import re
import unittest

if __package__:
    from . import station_platform_test as platforms
else:
    import station_platform_test as platforms

rail, bern, guide = platforms.rail, platforms.bern, platforms.guide
walk, shell, hall, west = platforms.walk, platforms.shell, platforms.hall, platforms.west
north = (bern.SRC/'SLBahnhofNord.inl').read_text()
rows = bern.points('SLBahnhofWeg.inl', 'NorthCentres')
cuts = platforms.cuts


def leg(i):
    low, high, top = cuts[i]
    mid = rows[i-4]
    lane, = rail.numbers(platforms.code, r'constexpr double Lane=([\d.]+)')
    z = top+3.5
    approach = [guide.from_axis(*west, (row[0], row[6-i]+d, z))
                for row, d in zip(rail.ROWS[7:11], (0, 0, lane/3, lane))]
    east = [(u, v+lane, z) for u, v in zip(rail.U[:3], mid)]
    east.extend((u, mid[2]+(high-mid[2])*(u-1000)/820+shift, z)
                for u, shift in ((1540, lane), (1740, 0)))
    east.extend(((1820, high, top), (2550, low, 3654), (3100, low, 3654)))
    return approach+[guide.from_axis(*hall, point) for point in east]


line = leg(4)+leg(5)[::-1]


def fragments(cell, layer):
    """Apply the existing pair of facade openings in the Welle frame and
    the oblique DEM cuts in the separate east hall frame."""
    preview = rail.PREVIEW
    slope, offset, tol = rail.numbers(preview, r'Abs\(U-([\d.]+)\*D-([\d.]+)\)<([\d.]+)\)Bits\|=4;')
    gates = rail.numbers(preview, r'Bits==4\?(-[\d.]+):.*\s+.*Bits==4\?(-[\d.]+):')
    half, = rail.numbers(preview, r'Bits==256\?630\.:(\d+)\.;')
    for tri in bern.survey_section(cell, layer):
        x, y, z = zip(*tri)
        if (min(x) > -93000 or max(y) < -42200 or min(y) > -31000 or
                max(z) < 3654 or min(z) > 4532):
            continue
        if layer == 0:
            poly = [walk.local(p, *hall) for p in tri]
            parts = [poly]
            for cut in cuts[4:]:
                parts = [piece for part in parts for piece in platforms.clear_stair(part, cut)]
            for part in parts:
                yield [guide.from_axis(*hall, p) for p in part]
        elif layer == 2 and cell[1] == -37800:
            poly = [walk.local(p, *west) for p in tri]
            parts = [poly]
            if all(6740 <= u <= 19210 and -9580 <= d <= 166 and 3716 <= h <= 6401
                   and abs(u-slope*d-offset) < tol for u, d, h in poly):
                for mid in gates:
                    clip = (lambda p: p[2]-3997, lambda p: 4532-p[2],
                            lambda p: p[1]-mid+half, lambda p: mid+half-p[1])
                    parts = [piece for part in parts for piece in shell.difference(part, clip)]
            for part in parts:
                yield [guide.from_axis(*west, p) for p in part]
        else:
            yield list(tri)


class North(unittest.TestCase):
    def test_northern_passengers_leave_the_map_and_guide_open(self):
        town = (bern.SRC/'SLTownLife.inl').read_text()
        jobs = town.split('for(int Island:{4,5}){', 1)[1].split('}', 1)[0]
        self.assertCountEqual(re.findall(r'TEXT\("SL\.Bern(\w+)"\)', jobs),
                              [name+role for name in ('910', '1213') for role in ('Change', 'Board')])
        self.assertEqual(re.findall(r'ECue::(\w+)', jobs), ['CheckTime', 'Monitor'])
        self.assertEqual(jobs.count('Job('), 2)
        ends = [tuple(map(int, m.split(','))) for m in re.findall(r'Platform\(Island,([\d,-]+)\)', jobs)]
        self.assertEqual(len(ends), 4)
        routes = []
        for i in (4, 5):
            start, next_bay = leg(i)[:2]
            sight = next_bay[0]-start[0], next_bay[1]-start[1]
            for first, last in zip(ends[::2], ends[1::2]):
                j = first[0]
                self.assertEqual(last[0], j)
                self.assertIn(j, (8, 9))
                a, b = platforms.bay(i, j), platforms.bay(i, j+1)
                axis = b[0]-a[0], b[1]-a[1]
                length = math.hypot(*axis)
                route = [guide.from_axis(a[:2], axis, (u, d, a[2])) for _, u, d in (first, last)]
                routes.append(route)
                obstacles = [(length/2, -148, 14, 14)]
                if j == 8:
                    obstacles.append((length/2+97, -148, 73, 25))
                for p in bern.samples(route, 10):
                    u, d, _ = walk.local(p, a, axis)
                    # Both routes lie beyond the far end of the marked bay.
                    self.assertGreater(walk.local(p, start, sight)[0], 2019+rail.RADIUS)
                    self.assertTrue(90 < u < length-90)
                    self.assertLess(abs(d)+rail.RADIUS+5, 320*1000/length-70)
                    for box in obstacles:
                        self.assertGreater(guide.cafe.rectangle_gap(u, d, box), rail.RADIUS+5)
                    # Distance to the entire guided walk, including the turns.
                    for left, right in bern.segments(leg(i)):
                        direction = right[0]-left[0], right[1]-left[1]
                        s, offset, _ = walk.local(p, left, direction)
                        gap = math.hypot(offset, max(-s, s-math.hypot(*direction), 0))
                        self.assertGreater(gap, 2*rail.RADIUS+20)
        if bern.REGION.is_file():
            for section in range(3):
                for poly in fragments((-100800, -37800), section):
                    for a, b in routes:
                        self.assertFalse(shell.crossing(poly, a, b), (section, a, b, poly))

    def test_stair_landings_and_guide(self):
        self.assertEqual(rows, [m[:3] for m in platforms.centres[4:]])
        self.assertIn('NorthPlatformPath(Transfer)', walk.code)
        self.assertIn('SLBernStreet::FBuilder::NorthPlatformPath(Points)', guide.guide)
        self.assertEqual([s[2] for s in guide.starts if s[-1] == 'NorthPlatform'],
                         ['Perron 9/10', 'Perron 12/13'])
        self.assertIn('Leg(North?5:3,true)', walk.code)
        self.assertAlmostEqual(sum(math.dist(a, b) for a, b in bern.segments(line)), 22252.39, delta=.01)
        for low, high, top in cuts[4:]:
            self.assertLess((top-3654)/26, shell.step)
            self.assertGreater(139/math.hypot(1, (high-low)/730), rail.RADIUS+10)
        for i, entry in enumerate(guide.starts):
            if entry[2] in ('Perron 9/10', 'Perron 12/13'):
                expected = line if entry[2] == 'Perron 9/10' else line[::-1]
                path = guide.path(i)
                self.assertEqual(len(path), len(expected))
                self.assertLess(max(math.dist(a, b) for a, b in zip(path, expected)), .01)
                for point in walk.follow(i, 13):
                    x, y, _ = walk.local(point, *hall)
                    if 1820 <= x <= 2550:
                        err = min(abs(y-lo-(hi-lo)*(2550-x)/730) for lo, hi, _ in cuts[4:])
                        self.assertLess(err+math.hypot(1, 700/730)*(rail.RADIUS+10), 139)

    def test_waiting_zone_and_passage(self):
        self.assertIn('Block(1565,-149,106,221,21,106)', north)
        self.assertIn('I==5?12:I*2+1', platforms.code)
        self.assertIn('if(!Visible)return;', north)
        self.assertNotIn('Glow(', north)
        self.assertEqual(north.count('Block('), 1)
        self.assertEqual(north.count('Letter('), 1)
        for i in (4, 5):
            a, b = leg(i)[:2]
            length = math.dist(a, b)
            # Leave the 70 cm edge band, the central passage and the
            # 9/10 facade corner clear on both sides of the marked bay.
            self.assertGreater(310*2000/length-70, 170)
            self.assertGreater(149-21, rail.RADIUS+rail.SHOULDER+rail.PROBE)
            self.assertGreater(1160-10, .48*length+110*abs(rail.ROWS[8][6-i]-rail.ROWS[7][6-i])/2000)
            self.assertLess(cuts[i][2]+3.5+439, 4532)
            self.assertLess(2019, length)
            for q in bern.samples(leg(i)[:4], 10):
                for j in range(7, 10):
                    u, v = platforms.bay(i, j), platforms.bay(i, j+1)
                    axis = v[0]-u[0], v[1]-u[1]
                    x, y, _ = walk.local(q, u, axis)
                    half = math.hypot(*axis)/2
                    boxes = [(1330 if j == 7 else half, -148, 14, 14)]
                    if j == 7:
                        boxes.append((1565, -149, 221, 21))
                    if j == 8:
                        boxes.append((half+97, -148, 73, 25))
                    for box in boxes:
                        self.assertGreater(guide.cafe.rectangle_gap(x, y, box), rail.RADIUS+5)

    @unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
    def test_sign_and_station_plan_visible_beside_wall(self):
        shots = (bern.SRC/'SLReitRoute.inl').read_text()
        walls = list(fragments((-100800, -37800), 2))
        for i, key in ((4, 'Perron910'), (5, 'Perron1213')):
            a, b = leg(i)[:2]
            axis = b[0]-a[0], b[1]-a[1]
            data = shots.split(f'TEXT("{key}"),', 1)[1].split('}', 3)
            eye, aim = [tuple(map(float, re.findall(r'-?[\d.]+', part))) for part in data[:2]]
            width = math.tan(math.radians(float(data[2].split(',')[1].rstrip('f'))/2))
            forward = aim[0]-eye[0], aim[1]-eye[1]
            pitch = math.atan2(aim[2]-eye[2], math.hypot(*forward))
            for x, y, z in [(1150, s, h) for s in (-178, 178) for h in (262, 348)]+[
                    (1584, -147, 63), (1767, -147, 200)]:
                corner = guide.from_axis(a[:2], axis, (x, y, a[2]+z))
                u, side, _ = walk.local(corner, eye, forward)
                h = corner[2]-eye[2]
                depth = u*math.cos(pitch)+h*math.sin(pitch)
                self.assertLess(max(abs(side), abs(h*math.cos(pitch)-u*math.sin(pitch))*16/9), depth*width)
                # Clip walls against a four-centimetre-wide view ray.
                dx, dy, dz = (v-u for u, v in zip(eye, corner))
                length = math.hypot(dx, dy)
                for wall in walls:
                    clip = [walk.local(p, eye, (dx, dy)) for p in wall]
                    for plane in (lambda p: p[0], lambda p: length-p[0],
                                  lambda p: p[1]+2, lambda p: 2-p[1],
                                  lambda p: p[2]-eye[2]-dz*p[0]/length+2,
                                  lambda p: eye[2]+dz*p[0]/length+2-p[2]):
                        clip = shell.clip(clip, plane)
                        if not clip:
                            break
                    self.assertFalse(clip, (key, x, y, z, clip))

    @unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
    def test_shoulder_camera_across_western_cell_seam(self):
        # At 12/13 the player is only 85 cm from the western tile edge.
        # Check both shoulder positions, including the full camera probe.
        for i in (4, 5):
            a, b = leg(i)[:2]
            axis = b[0]-a[0], b[1]-a[1]
            width = rail.SHOULDER+rail.PROBE+12
            for cell in ((-100800, -37800), (-113400, -37800)):
                for layer in range(3):
                    for tri in bern.survey_section(cell, layer):
                        x, y, z = zip(*tri)
                        if min(z) > 4300 or max(z) < 4160 or max(x) < a[0]-500 or min(x) > a[0]+500:
                            continue
                        clip = [walk.local(p, a, axis) for p in tri]
                        for plane in (lambda p: p[0]+rail.BOOM+75, lambda p: -p[0],
                                      lambda p: p[1]+width, lambda p: width-p[1],
                                      lambda p: p[2]-4160, lambda p: 4300-p[2]):
                            clip = shell.clip(clip, plane)
                            if not clip:
                                break
                        self.assertFalse(clip, (i, cell, layer, clip))

    @unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
    def test_two_survey_cells_all_sections(self):
        for x, y, _ in line:
            self.assertTrue(-100800+rail.RADIUS < x < -93000-rail.RADIUS)
            self.assertTrue(-42200+rail.RADIUS < y < -31000-rail.RADIUS)
        for cell in ((-100800, -37800), (-100800, -50400)):
            for layer in range(3):
                for poly in fragments(cell, layer):
                    for a, b in bern.segments(line):
                        self.assertFalse(shell.crossing(poly, a, b), (cell, layer, a, b, poly))


if __name__ == '__main__':
    unittest.main()
