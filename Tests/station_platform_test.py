"""Perrons 5/6 ↔ 7/8. Static checks in cm, without running Unreal."""
import math
import re
import unittest

if __package__:
    from . import station_shell_test as shell, station_walk_test as walk
else:
    import station_shell_test as shell, station_walk_test as walk


guide = walk.w
rail = guide.station
bern = guide.bern
cuts = rail.rows(rail.PREVIEW, 'PerronCuts[]=')
centres = rail.rows(rail.PERRONS, 'Mid[][9]=')
code = walk.code.split('static void TransferPath', 1)[1].split('void PlatformWaiting', 1)[0]
detail = (bern.SRC/'SLPerrondetail.inl').read_text()
hall = (-92110, -21346), (5659, -1393)
west = (-115764, -21138), (964, -268)
routes = [j for j, stop in enumerate(guide.starts) if stop[-1] == 'Transfer']


def bay(i, j):
    """Physical section endpoints from ThroughPerrons and EastPerrons."""
    z = cuts[i][2] + 3.5
    if j == len(rail.ROWS) - 1:
        return guide.from_axis(*hall, (rail.U[0], centres[i][0], z))
    row = rail.ROWS[j]
    return guide.from_axis(*west, (row[0], row[6-i], z))


def obstacles():
    """Return the frame, centre and half-extents of all solid props at walking height."""
    for i in (2, 3):
        for j in range(7, 11):
            a, b = bay(i, j), bay(i, j+1)
            axis = b[0]-a[0], b[1]-a[1]
            x = math.hypot(*axis)/2
            yield a, axis, (x, -148, 14, 14)
            if j == 7:
                yield a, axis, (510, -148, 93, 24)
                yield a, axis, (x-105, -148, 91, 11)
                yield a, axis, (x-189, -148, 6, 6)
            if j == 8:
                yield a, axis, (x+97, -148, 73, 25)
        for j in range(3):
            a, b = [guide.from_axis(*hall, (rail.U[k], centres[i][k], 0)) for k in (j, j+1)]
            axis = b[0]-a[0], b[1]-a[1]
            x = math.hypot(*axis)/2
            yield a, axis, (x, 0, 25, 25)
            if j == 1:
                yield a, axis, (x-135, 0, 74, 21)


def clear_stair(poly, cut):
    low, high, _ = cut

    def d(p):
        return p[1]-low-(2550-p[0])*(high-low)/730

    return shell.difference(poly, (lambda p: p[0]-1820, lambda p: 2550-p[0],
                                   lambda p: 150+d(p), lambda p: 150-d(p)))


def portal(poly):
    """The two facade planes traversed just east of row 7 in BernPreview.h."""
    for bit in (128, 256):
        u, tol = rail.numbers(rail.PREVIEW, rf'Abs\(U-([\d.]+)\)<([\d.]+)\)Bits\|={bit};')
        if all(abs(x-u) < tol and 6740 <= x <= 19210 and -9580 <= y <= 166 and 3716 <= z <= 6401
               for x, y, z in poly):
            if bit == 128:
                body = rail.PREVIEW.split('if(Bits==128){', 1)[1].split('}else{', 1)[0]
                return [tuple(map(float, m)) for m in re.findall(r'Portal\([^;]*?,(-[\d.]+),([\d.]+)\)', body)]
            a, b, half = rail.numbers(rail.PREVIEW, r'Bits==64\?-5017\.:(-[\d.]+);\s*'
                                    r'const double B=[^;]*?Bits==64\?-2953\.:(-[\d.]+);\s*'
                                    r'const double H=[^;]*?Bits==256\?([\d.]+):')
            return [(a, half), (b, half)]
    return []


def survey(section):
    """Clip the two existing platform portals and both matching stair footprints."""
    for tri in bern.survey_section((-100800, -37800), section):
        poly = [walk.local(p, *hall) for p in tri]
        x, y, z = zip(*poly)
        if (max(x) < -5300 or min(x) > 3200 or max(y) < -16000 or min(y) > -8500
                or max(z) < 3654 or min(z) > 4300):
            continue
        parts = [poly]
        if section == 0:
            for cut in cuts[2:4]:
                parts = [part for piece in parts for part in clear_stair(piece, cut)]
        elif section == 2:
            wall = [walk.local(p, *west) for p in tri]
            parts = [wall]
            for mid, half in portal(wall):
                planes = (lambda p: p[2]-3997, lambda p: 4532-p[2],
                          lambda p: p[1]-mid+half, lambda p: mid+half-p[1])
                parts = [part for piece in parts for part in shell.difference(piece, planes)]
            parts = [[walk.local(guide.from_axis(*west, p), *hall) for p in piece] for piece in parts]
        yield from parts


class Transfer(unittest.TestCase):
    def test_both_landings_and_stair_lips(self):
        self.assertEqual(len(routes), 2)
        self.assertEqual(bern.points('SLBahnhofWeg.inl', 'TransferCentres'), [c[:3] for c in centres[2:4]])
        self.assertIn('SLBernStreet::FBuilder::TransferPath(Points)', guide.guide)
        self.assertIn('West(8,0),West(9,Lane/3.),West(10,Lane)', code)
        self.assertIn('Hall(1820,Cut.Upper,Cut.Elevation),Hall(2550,Cut.Lower,3654)', code)
        self.assertEqual(guide.path(routes[0]), guide.path(routes[1])[::-1])
        for i, index in enumerate(routes, 2):
            line = guide.path(index)
            self.assertLess(math.dist(line[0], bay(i, 7)), .01)
            self.assertLess(math.dist(line[1], bay(i, 8)), .01)
            self.assertEqual(guide.starts[index][2], f'Perron {2*i+1}/{2*i+2}')
            yaw = math.degrees(math.atan2(line[1][1]-line[0][1], line[1][0]-line[0][0]))
            self.assertAlmostEqual(yaw, guide.starts[index][1], delta=.01)
            low, high, top = cuts[i]
            for expected in ((1820, high, top), (2550, low, 3654), (3100, low, 3654)):
                self.assertLess(min(math.dist(walk.local(p, *hall), expected) for p in line), .01)
            self.assertLess((top-3654)/26, shell.step)
            self.assertAlmostEqual(sum(math.dist(a, b) for a, b in bern.segments(line)), 22013.05, delta=.02)

    def test_guide_in_both_directions(self):
        self.assertEqual(len(routes), 2)
        blocks = list(obstacles())
        for index in routes:
            flights = set()
            for p in walk.follow(index, 13):
                x, y, z = walk.local(p, *hall)
                if x < 1820:
                    for origin, axis, rect in blocks:
                        u, d, _ = walk.local(p, origin, axis)
                        gap = guide.cafe.rectangle_gap(u, d, rect)
                        self.assertGreater(gap, rail.RADIUS+5, (p, rect))
                if 1820 <= x < 2550:
                    low, high, _ = min(cuts[2:4], key=lambda cut: abs(y-cut[0]-(2550-x)*(cut[1]-cut[0])/730))
                    flights.add(low)
                    slope = (high-low)/730
                    # 11 cm handrail inset, 4.5 cm rail and a 5 cm reserve.
                    self.assertLess(abs(y-low-(2550-x)*slope)+(rail.RADIUS+9.5)*math.hypot(1, slope), 139)
                if 2550 <= x <= 2675:
                    self.assertLess(min(abs(y-cut[0]) for cut in cuts[2:4])+rail.RADIUS, 150)
                if x > 2675:
                    # The guide projects ahead in 3D when rounding the last
                    # stair. Stay inside the standard 3 cm floor tolerance.
                    self.assertTrue(x+rail.RADIUS < 3530 and abs(z-3654) < 3)
            self.assertEqual(flights, {cut[0] for cut in cuts[2:4]})

    def test_cover_and_furniture(self):
        self.assertIn('TransferPlatforms();', walk.code)
        self.assertNotIn('Glow(', code)
        self.assertIn('NM_DedicatedServer', code)
        self.assertIn('Block(X,-148,204,14,14,205)', code)
        self.assertIn('Block(X-105,-148,124,91,11,72)', code)
        self.assertIn('Block(X,-148,50,73,25,50)', code)
        half = rail.values(code, 'Half')
        self.assertEqual(half, rail.values(rail.STREET.split('void ThroughPerrons()', 1)[1], 'Width')[7:])
        for i in (2, 3):
            self.assertLess(cuts[i][2]+3.5+439, 4532)  # top of portal
            for j in (7, 8):
                a, b = bay(i, j), bay(i, j+1)
                # The bins, case and posts fit behind all three safety stripes.
                width = half[j-7]*(rail.ROWS[j+1][0]-rail.ROWS[j][0])/math.dist(a, b)
                self.assertGreater(width-70, 148+25)
        height, depth = rail.numbers(code, r'Block\(X,0,(\d+),10,178,(\d+)\)')
        self.assertGreater(height-depth, 2*rail.HALF+rail.PROBE)

    def test_detail_clearance_and_tracks(self):
        """Visual surface layers may not change the collision or route graph."""
        self.assertNotRegex(detail, r'\b(Block|Glow|NewObject|SetTimer|Letter)\(')
        self.assertNotRegex(detail, r'\b(Face|Box|Rod|Band|Tile)\((Stone|Slate),')
        self.assertIn('PerronSurface(I,J,Bay(J,-1),Bay(J,1),P,Q)', code)
        self.assertIn('PerronCeiling(L,R,P,Q)', code)
        self.assertIn('PerronTrackBed(U,W,F,Side,Sleepers,J==7)', code)
        low, top, half = rail.numbers(detail, r'Low=Up\*([\d.]+),Top=Up\*([\d.]+),Half=Side\*([\d.]+)')
        shoulder, = rail.numbers(detail, r'B=Side\*\(([\d.]+)\*S\)-Low')
        self.assertLess(4006, 4019-low)  # no z-fighting on the original bed
        self.assertLess(4019-low, 4019-top)
        self.assertLess(4019-top, 4019)
        self.assertLess(half, 121)
        self.assertGreater(shoulder, 121)
        self.assertLess(shoulder+9, 173)  # clear of the cable duct and coping
        self.assertLess(70*max(rail.values(rail.STREET.split('void ThroughPerrons()', 1)[1],
                                           'Stretch')), 97)  # outer course only
        for i in range(2, 6):
            for j in range(7, 11):
                self.assertGreater(math.dist(bay(i,j), bay(i,j+1)), 2*153)

    def test_sector_clock_mounts(self):
        self.assertIn('PerronBoard(X,J==7)', code)
        self.assertNotIn('for(double Y:{-62.,62.})', code)
        centre, z = rail.numbers(rail.CLOCK, r'Centre\((-?\d+),Y,(\d+)\)')
        radius, depth = rail.numbers(rail.CLOCK, r'Radius=([\d.]+),Depth=([\d.]+)')
        offset, shift = rail.numbers(detail, r'Origin=At\(V\(X,([\d.]+)-([\d.]+),0\.\)\)')
        self.assertEqual(centre, -shift)
        self.assertIn('Origin=Saved;Along=Fwd;Out=Side;', detail)
        self.assertGreater(offset-radius, 178)
        self.assertGreater(z-radius, 2*rail.HALF+rail.PROBE)
        self.assertLess(z+radius, 405)
        for i in range(2,6):
            # Inverse rotation into the skew roof frame. Check the full dial
            # against the eaves, including the short 9/10 canopy.
            dx, dy = 2000, rail.ROWS[8][6-i]-rail.ROWS[7][6-i]
            length = math.hypot(dx,dy)
            x = 510 if i < 4 else 1160
            self.assertLess(offset+radius, 310*dx/length-10)
            self.assertGreater(((x-depth)*dx-(offset-radius)*dy)/length, 960 if i == 4 else 0)
            self.assertLess(((x+depth)*dx-(offset+radius)*dy)/length, dx)

    def test_seating_and_passing_space(self):
        self.assertIn('for(int Seat:{62,63})', code)
        self.assertIn('Block(0,0,24,93,24,22)', code)
        stand, = rail.numbers(rail.RUNNER, r'Seats\[Seat\]\+Face.Vector\(\)\*([\d.]+)')
        seats = bern.points('BernPreview.h', 'Seats')
        angles = rail.values(rail.PREVIEW, 'PlatformYaw')
        for i, seat in ((2, 62), (3, 63)):
            a, b = bay(i, 7), bay(i, 8)
            axis = b[0]-a[0], b[1]-a[1]
            yaw = math.radians(angles[seat-59])
            x, y, z = seats[seat]
            u, d, _ = walk.local((x, y, z), a, axis)
            self.assertAlmostEqual(u, 510, delta=.01)
            self.assertAlmostEqual(d, -148, delta=.01)
            self.assertEqual(z, a[2])
            for reach in (stand, 110, 148):
                p = x+reach*math.cos(yaw), y+reach*math.sin(yaw), z
                u, d, _ = walk.local(p, a, axis)
                self.assertAlmostEqual(u, 510, delta=.01)
                self.assertAlmostEqual(d, reach-148, delta=.01)
                if reach == stand:
                    self.assertGreater(abs(d), 2*rail.RADIUS)
                for origin, direction, rect in obstacles():
                    r, s, _ = walk.local(p, origin, direction)
                    self.assertGreater(guide.cafe.rectangle_gap(r, s, rect), rail.RADIUS)

    def test_photo_framing_at_16_9(self):
        """Fit the full sector board and the bench into both stills."""
        views = (bern.SRC/'SLReitRoute.inl').read_text()
        for i, key in ((2, 'Perron56'), (3, 'Perron78')):
            row = views.split(f'TEXT("{key}"),', 1)[1].split('}', 3)
            eye, aim = [tuple(map(float, re.findall(r'-?[\d.]+', field))) for field in row[:2]]
            half_width = math.tan(math.radians(float(row[2].split(',')[1].rstrip('f'))/2))
            dx, dy, dz = (v-u for u, v in zip(eye, aim))
            yaw, pitch = math.atan2(dy, dx), math.atan2(dz, math.hypot(dx, dy))
            a, b = bay(i, 7), bay(i, 8)
            axis = b[0]-a[0], b[1]-a[1]
            self.assertLess(math.dist(eye[:2], a[:2]), 1)
            for x, y, z in ((501, -178, 348), (501, 178, 348), (416, -182, 0),
                            (604, -182, 0), (502, 270, 320), (502, 228, 362)):
                point = guide.from_axis(a[:2], axis, (x, y, z+a[2]))
                u, side, _ = walk.local(point, eye, (math.cos(yaw), math.sin(yaw)))
                h = point[2]-eye[2]
                depth = u*math.cos(pitch)+h*math.sin(pitch)
                up = h*math.cos(pitch)-u*math.sin(pitch)
                self.assertLess(max(abs(side), abs(up)*16/9), half_width*depth)

    @unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
    def test_survey_capsule_through_both_portals_and_underpass(self):
        self.assertEqual(len(routes), 2)
        line = guide.path(routes[0])
        for x, y, _ in line:
            self.assertTrue(-100800+rail.RADIUS < x < -88200-rail.RADIUS)
            self.assertTrue(-37800+rail.RADIUS < y < -25200-rail.RADIUS)
        line = [walk.local(p, *hall) for p in line]
        for section in (0, 1, 2):
            for poly in survey(section):
                for a, b in bern.segments(line):
                    self.assertFalse(shell.crossing(poly, a, b), (section, a, b, poly))


if __name__ == '__main__':
    unittest.main()
