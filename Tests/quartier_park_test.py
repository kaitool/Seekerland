"""Monbijoupark. Both atlas approaches, the walking surface and a passing NPC in cm."""
from collections import Counter, defaultdict
from math import atan2, ceil, cos, dist, hypot, radians, sin, tan
import os
from pathlib import Path
import re
import struct
import unittest
from unittest.mock import patch

if __package__:
    from . import walks_test as guide
else:
    import walks_test as guide

bern = guide.bern
region = Path(os.environ.get('SL_BERN_GEO', bern.REGION.parent)) / 'region.bin'
park = (bern.SRC/'SLQuartierPark.inl').read_text()
jobs = (bern.SRC/'SLTownLife.inl').read_text()
photos = (bern.SRC/'SLReitRoute.inl').read_text()
start, finish = sorted((j for j, stop in enumerate(guide.starts) if stop[-1] == 'Monbijou'),
                       key=lambda j: guide.starts[j][0][0])
route = guide.path(start)


def xyz(s):
    return tuple(map(float, s.split(',')))


def centre(name):
    return xyz(re.search(name+r'\(([-.,\d]+)\)', park)[1])


spring = centre('Spring')
table = centre('Picnic')
hearth = centre('Hearth')
bench = xyz(re.search(r'Place\(V\(([-.,\d]+)\)\);', park)[1])
passer = [xyz(row) for row in re.search(
    r'Job\(TEXT\("SL.ParkWalk"\),\{([^}]+)\},\{([^}]+)\}', jobs).groups()]
vertices = [(x+spring[0], y+spring[1], z) for x, y, z in
            (xyz(s) for s in re.findall(r'\{([-.,\d]+)\}', park.split('Walk[][3]={')[1].split('};')[0]))]
indices = list(map(int, re.findall(r'\d+', park.split('Tri[]={')[1].split('};')[0])))
faces = [indices[k:k+3] for k in range(0, len(indices), 3)]


def sample(points, step=10):
    for a, b in bern.segments(points):
        n = ceil(dist(a[:2], b[:2])/step)
        for k in range(n):
            yield tuple(i+(j-i)*k/n for i, j in zip(a, b))
    yield points[-1]


def outside(point, a, b):
    x, y = point[0]-a[0], point[1]-a[1]
    u, v = b[0]-a[0], b[1]-a[1]
    t = min(1, max(0, (x*u+y*v)/(u*u+v*v)))
    return hypot(x-u*t, y-v*t)


def clearance(p):
    return min(hypot(max(0, abs(p[0]-c[0])-width), max(0, abs(p[1]-c[1])-depth))
               for c, width, depth in ((spring, 59, 188), (bench, 100, 30),
                                       (table, 108, 92), (hearth, 66, 44)))


def cameras():
    for i in (start, finish):
        p, yaw, name = guide.starts[i][:3]
        atlas = guide.field.split('static const FStop Stops[]={')[1].split('};')[0]
        pos, view = re.search(r'\{\{([-.,\d]+)\},([-.\d]+),TEXT\("'+re.escape(name)+r'"\)', atlas).groups()
        assert xyz(pos) == p
        for angle in (yaw, float(view)):
            dx, dy = cos(radians(angle)), sin(radians(angle))
            for side in (-1, 1):
                eye = p[0]-420*dx-99*side*dy, p[1]-420*dy+99*side*dx
                yield from sample((p[:2], eye))


class Park(unittest.TestCase):
    def test_registered_bench_faces_the_open_strip(self):
        catalogue = bern.points('BernPreview.h','Seats')
        self.assertEqual(catalogue[64], bench)
        self.assertIn('if(Seat==ParkSeat)return 90.', (bern.SRC/'BernPreview.h').read_text())
        x,y,z = bench
        # Standing capsule at 67 cm in front of the seat, facing south.
        self.assertGreater(67-(4+24), 34)
        self.assertGreater(dist((x,y+67),spring[:2]), 59+34)
        self.assertGreater(min(dist((x,y+67),p[:2]) for p in sample(route)), 90)

    def test_single_batch_and_limited_collision(self):
        self.assertIn('Zone.QuartierPark();', (bern.SRC/'SLBernStreet.h').read_text())
        self.assertIn('Points.Append(MonbijouTurns);', guide.guide)
        self.assertNotRegex(park, r'(LoadObject|SetTimer|NewObject|RegisterComponent|\.Commit)\(')
        setup, draw = park.split('if(!Draw)return;')
        self.assertNotIn('Block(', draw)
        self.assertNotRegex(draw, r'(Face|Box)\((Stone|Slate),')
        self.assertLessEqual(setup.count('Block(')+1, 8)
        self.assertLessEqual(len(faces), 200)
        self.assertEqual(set(indices), set(range(len(vertices))))
        self.assertLess(max(indices), 256)

    def test_walkway_topology_and_passage_in_both_directions(self):
        self.assertEqual(guide.path(finish), route[::-1])
        self.assertAlmostEqual(sum(dist(a[:2], b[:2]) for a, b in bern.segments(route)), 3539, delta=2)
        edges = Counter()
        for i, j, k in faces:
            a, b, c = (vertices[n] for n in (i, j, k))
            self.assertGreater(abs((b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0])), 1.)
            for edge in ((i, j), (j, k), (k, i)):
                edges[tuple(sorted(edge))] += 1
        self.assertEqual(max(edges.values()), 2)
        self.assertEqual(len(vertices)-len(edges)+len(faces), 1)
        boundary = [(vertices[i], vertices[j]) for (i, j), n in edges.items() if n == 1]
        for x, y, _ in sample(route):
            self.assertGreater(min(outside((x, y), a, b) for a, b in boundary), 70)
            # A point inside this walkable polygon crosses its perimeter once to the east.
            crosses = sum(x < a[0]+(b[0]-a[0])*(y-a[1])/(b[1]-a[1])
                          for a, b in boundary if (a[1] > y) != (b[1] > y))
            self.assertEqual(crosses % 2, 1)

    def test_player_camera_and_resident_clearances(self):
        for p in sample(route):
            self.assertGreater(clearance(p), 130)
            self.assertGreater(outside(p, *passer), 150)
        for p in cameras():
            self.assertGreater(clearance(p), 43)
            self.assertGreater(outside(p, *passer), 65)
        for p in sample(passer):
            self.assertGreater(clearance(p), 125)

    def test_phototour_composition(self):
        for label, position, bounds in (
                ('Parkbrunnen', route[0], [(spring, 59, 188, 2330, 2508)]),
                ('Grillplatz', route[-1], [(table, 108, 92, 2156, 2273), (hearth, 66, 44, 2181, 2281)])):
            viewer, aim, fov = re.search(r'TEXT\("'+label+r'"\),\{([^}]+)\},\{([^}]+)\},([\d.]+)f', photos).groups()
            eye, target = xyz(viewer), xyz(aim)
            self.assertEqual(eye[:2], position[:2])
            self.assertAlmostEqual(eye[2]-position[2], 160.)
            yaw = atan2(target[1]-eye[1], target[0]-eye[0])
            pitch = atan2(target[2]-eye[2], dist(eye[:2], target[:2]))
            for point, u, v, z0, z1 in bounds:
                for x in (point[0]-u, point[0]+u):
                    for y in (point[1]-v, point[1]+v):
                        for z in (z0, z1):
                            dx, dy, dz = x-eye[0], y-eye[1], z-eye[2]
                            ahead, side = dx*cos(yaw)+dy*sin(yaw), dy*cos(yaw)-dx*sin(yaw)
                            depth = ahead*cos(pitch)+dz*sin(pitch)
                            up = dz*cos(pitch)-ahead*sin(pitch)
                            self.assertLess(max(abs(side), abs(up)*16/9), depth*tan(radians(float(fov)/2)))


@unittest.skipUnless(region.is_file(), 'local Bern region not installed')
class ParkSurvey(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.grid = defaultdict(list)
        cell = (-138600, 37800)
        with patch.object(bern, 'REGION', region):
            for tri in bern.survey_section(cell, 0):
                x, y, _ = zip(*tri)
                for i in range(int(min(x)//200), int(max(x)//200)+1):
                    for j in range(int(min(y)//200), int(max(y)//200)+1):
                        cls.grid[i, j].append(tri)
            cls.walls = bern.survey_section(cell, 1)+bern.survey_section(cell, 2)

    def test_surface_seams_and_actual_walkable_slope(self):
        for face in faces:
            pts = [vertices[i] for i in face]
            centrepoint = tuple(sum(axis)/3 for axis in zip(*pts))
            for x, y, z in pts+[centrepoint]:
                floor, slope = bern.Survey.floor(self, x, y)
                self.assertAlmostEqual(z-floor, 1.15, delta=.076)
                self.assertGreater(slope, .97)
        for x, y, z in route+list(sample(passer)):
            self.assertAlmostEqual(z, bern.Survey.floor(self, x, y)[0], delta=.6)
        for centrepoint in (bench, hearth, table):
            self.assertAlmostEqual(centrepoint[2], bern.Survey.floor(self, *centrepoint[:2])[0], delta=1)

    def test_walls_and_measured_tree_centres(self):
        for tri in self.walls:
            x, y, _ = zip(*tri)
            self.assertTrue(min(x) > -126800 or max(x) < -131150 or min(y) > 50100 or max(y) < 45750)
        raw = (region.parent/'crowns.bin').read_bytes()
        self.assertEqual(raw[:4], b'SLC1')
        trees = [((x-1000)*200, (y-250)*200) for x, y, _ in struct.iter_unpack('<HHB', raw[2250008:])
                 if -132000 <= (x-1000)*200 <= -126000 and 44500 <= (y-250)*200 <= 50500]
        for tree in trees:
            self.assertGreater(clearance(tree), 250)
            self.assertGreater(outside(tree, *passer), 250)
            self.assertGreater(min(dist(tree, q) for q in cameras()), 130)
            self.assertGreater(min(outside(tree, a, b) for a, b in bern.segments(route)), 350)


if __name__ == '__main__':
    unittest.main(verbosity=2)
