"""Weihergasse. Check the furnishing footprints against the existing route."""
from itertools import combinations
from math import cos, sin, radians
from pathlib import Path
import re
import struct
import unittest
from unittest.mock import patch

if __package__:
    from . import weihergasse_test as courtyard, phototour_test as camera
else:
    import weihergasse_test as courtyard, phototour_test as camera


SRC = courtyard.bern.SRC
SITE = courtyard.site
DECOR = SITE.split('// Breakfast on', 1)[1]
LIBRARY = (SRC/'SLCafeWander.inl').read_text()
CONTENT = courtyard.region.resolve().parents[2]
# UE mesh measurements. Full size in cm, then LOD0 triangle budget.
MESHES = {
    'Umbrella': (276., 276., 264.1126, 414),
    'FCafeKit::Tarts': (47., 30., 5.6, 544),
    'Saucer': (14.682, 14.682, 7.4, 280),
    'FCafeKit::Jug': (15.5376, 13.523, 17.2, 220),
    'Tray': (49.2, 31.2, 6.8, 564),
    'Mug': (11.8588, 8.8866, 9.5, 220),
    'FCafeKit::Paperback': (13.558, 20.0298, 2.4692, 168),
    'FCafeKit::Glass': (7.4026, 7.3932, 7.4058, 876),
}


def items():
    for name, pos, args in re.findall(r'QuartierProp\(([\w:]+),V\(([^)]+)\),([-\d.,]+)\)', DECOR):
        x, y, z = courtyard.vec(pos)
        h, yaw, cap = courtyard.vec(args)
        w, d, height, _ = MESHES[name]
        scale = min(h/height, cap/max(w, d))
        c, s = abs(cos(radians(yaw))), abs(sin(radians(yaw)))
        yield name, x, y, z, .5*scale*(w*c+d*s), .5*scale*(d*c+w*s)


class Breakfast(unittest.TestCase):
    def test_everything_sits_on_a_trestle(self):
        bounds = [(870, 608, 7, 7), (827, 608, 10, 5), (1307, 608, 10, 5),
                  (1418, 625, 22, 14)]  # pole, two menus and open map
        for name, x, y, z, w, d in items():
            if name == 'Umbrella':
                continue
            self.assertEqual(z, 425.)
            self.assertLess(min(abs(x-870), abs(x-1350))+w, 105.)
            self.assertLess(abs(y-608)+d, 39.)
            bounds.append((x, y, w, d))
        self.assertEqual(len(bounds), 13)
        for a, b in combinations(bounds, 2):
            self.assertTrue(abs(a[0]-b[0]) > a[2]+b[2] or abs(a[1]-b[1]) > a[3]+b[3], (a, b))

    def test_umbrella_outside_both_routes(self):
        name, x, y, z, w, d = next(items())
        self.assertEqual((name, x, y, z, w, d), ('Umbrella', 870., 608., 349.6, 138., 138.))
        centre = (courtyard.x0+x, courtyard.y0+y)
        for route in (courtyard.route, courtyard.guest):
            for a, b in zip(route, route[1:]):
                self.assertGreater(camera.distance_to_ray(centre, a, b)-w, 85.)
        self.assertNotRegex(DECOR, r'Block\(|LoadObject|NewObject')
        self.assertIn('if(SLFab::Exists(Umbrella))', DECOR)
        self.assertIn('Point(J,135.,569.)', DECOR)

    def test_photograph(self):
        frame = re.search(r'TEXT\("HofFruehstueck"\),\{([-\d.,]+)\},\{([-\d.,]+)\},([\d.]+)f,(\d+)', camera.code)
        eye, aim, lens = courtyard.vec(frame[1]), courtyard.vec(frame[2]), float(frame[3])
        stops = camera.field.split('static const FStop Stops[]={', 1)[1].split('};', 1)[0]
        stop = re.findall(r'TEXT\("([^"]+)"\)', stops)[int(frame[4])]
        self.assertEqual(stop, 'Weihergasse · Hof')
        with patch.dict(camera.views, {'Hof': (eye, aim, lens)}):
            for x, y, z in [(870., 608., 615.), (870., 608., 349.), (1350., 608., 425.),
                            (1455., 647., 425.), (1245., 647., 425.), (380., 274., 632.)]:
                self.assertTrue(camera.in_frame('Hof', (courtyard.x0+x, courtyard.y0+y, z)))
        crowns = courtyard.region.parent/'crowns.bin'
        if crowns.is_file():
            for i, j, _ in struct.iter_unpack('<HHB', crowns.read_bytes()[2250008:]):
                p = ((i-1000)*200, (j-250)*200)
                if -52000 < p[0] < -48000 and 9000 < p[1] < 11100:
                    for target in ((-50820, 9524), (-50330, 9858), (-49850, 9858)):
                        self.assertGreater(camera.distance_to_ray(p, eye, target), 350.)

    def test_assets_and_budget(self):
        paths = (SRC/'SLFab.h').read_text()
        total = 0
        for name, *rest in items():
            match = re.search(r'\b'+name.split('::')[-1]+r'=TEXT\("(/Game/[^.]+)\.([^"]+)"\)', DECOR+LIBRARY)
            path, stem = match.groups()
            self.assertEqual(Path(path).name, stem)
            self.assertIn('TEXT("'+path+'")', paths)
            cost = MESHES[name][-1]
            total += cost
            asset = CONTENT / (path[len('/Game/'):] + '.uasset')
            if asset.is_file():
                data = asset.read_bytes()
                for field, expected in [(b'Triangles', cost), (b'LODs', 4 if 'Parisian' in path else 3)]:
                    self.assertEqual(int(re.findall(field+rb'\x00....(\d+)\x00', data, re.DOTALL)[-1]), expected)
        self.assertLess(total, 4000)


if __name__ == '__main__':
    unittest.main()
