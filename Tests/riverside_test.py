"""Geometry checks for the Bern riverside. Run python3 -B Tests/riverside_test.py.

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
SEATS = points('BernPreview.h', 'Seats')[8:]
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


if __name__ == '__main__':
    unittest.main(verbosity=2)
