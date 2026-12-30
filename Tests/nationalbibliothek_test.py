"""Hallwylstrasse 15. Validate visitor paths, bikes and sightlines in the LV95 model."""
from functools import lru_cache
from math import cos, dist, hypot, radians, sin, tan
import os
from pathlib import Path
import re
import struct
import unittest
from unittest.mock import patch

if __package__:
    from . import walks_test as guide, phototour_test as photos, street_routes_test as street
else:
    import walks_test as guide
    import phototour_test as photos
    import street_routes_test as street

bern = guide.bern
site = (bern.SRC/'SLNationalbibliothek.inl').read_text()
region = Path(os.environ.get('SL_BERN_GEO', bern.REGION.parent))/'region.bin'
jobs = (bern.SRC/'SLTownLife.inl').read_text()
origin = (-17992, 60238)
c, s = (v/hypot(3950, 680) for v in (3950, -680))
cycle = [(4290+int(row), 1954-46) for row in re.findall(r'Cycle\(0,(\d+),', site)]
stops = guide.field.split('static const FStop Stops[]={')[1].split('};', 1)[0]
starts = {name: tuple(map(float, xyz.split(','))) for xyz, name in
          re.findall(r'\{\{([-.\d,]+)\},[-.\d]+,TEXT\("([^"]+)"\)', stops)}
route = guide.path(next(i for i, p in enumerate(guide.starts)
                        if p[-1]=='Hallwyl' and p[2]=='Velodach Hallwyl'))
reader = [tuple(map(float, xyz.split(','))) for xyz in re.search(
    r'Job\(TEXT\("SL.LibraryReader"\),\{([^}]+)\},\{([^}]+)\}', jobs).groups()]


def local(point):
    x, y = point[0]-origin[0], point[1]-origin[1]
    return c*x+s*y, c*y-s*x


def world(u, d):
    return origin[0]+c*u-s*d, origin[1]+s*u+c*d


@lru_cache(None)
def triangles(cell, layer):
    with patch.object(bern, 'REGION', region):
        return bern.survey_section(cell, layer)


def ground(p):
    x, y = p[:2]
    tile = x//12600*12600, y//12600*12600
    mesh = triangles(tile, 0)
    class Terrain:
        grid = {(x//200, y//200): mesh}
    return bern.Survey.floor(Terrain, x, y)


class Court(unittest.TestCase):
    def test_atlas_and_walk_endpoints_are_distinct(self):
        self.assertEqual(len(route), 8)
        self.assertLess(abs(sum(dist(a,b) for a,b in bern.segments(route))-2782), 1)
        for p, name in zip((route[0], route[-1]), ('Velodach Hallwyl', 'Nationalbibliothek')):
            self.assertGreater(dist(p, starts[name]), 300)
        # Leave at least 195 cm of boom behind the top landing with a 14 cm probe.
        u, d = local(route[-1])
        self.assertGreater(d-26-14, 195)
        self.assertLess(d+90, 330)
        self.assertGreater(u-2519, 2*90)
        self.assertIn('Zone.Nationalbibliothek()', (bern.SRC/'SLBernStreet.h').read_text())

    def test_cycle_footprints_and_handlebar_reach(self):
        self.assertEqual(len(cycle), 4)
        self.assertIn('Frame(Back,Aisle)', site)
        self.assertIn('Cycle(double X,double Y,int32 Enamel', (bern.SRC/'SLBernStreet.h').read_text())
        self.assertIn('Box(Stone,4300,5240,1710,2060,2850,2913)', site)
        self.assertIn('Box(Slate,4280,5260,1690,2074,3158,3167)', site)
        for x,d in cycle:
            self.assertTrue(4300<x-32<x+32<5240)
            self.assertTrue(1710<d-95<d+95<2060)
            self.assertLess(d+95, 2010)
            for other in (4324,4770,5216):
                self.assertGreater(abs(other-x), 8+32)
            for other,_ in cycle:
                if x!=other:
                    self.assertGreater(abs(x-other), 2*32)
            # At the lane edge one can reach the bike and pull it clear at zero offset.
            hand = 1670
            self.assertLess(hypot(d-hand-95*.82,29), 174)
            self.assertLess(hand+29, 1710)
            self.assertGreater(3158-2913, 2*92+14)

    def test_sign_under_the_canopy(self):
        eye, target, fov = photos.views['Nationalbibliothek']
        eu, ed = local(eye)
        tu, td = local(target)
        self.assertAlmostEqual(eu, 2700, delta=.1)
        self.assertAlmostEqual(tu, 2700, delta=.1)
        # Sight at front canopy edge. Even top of the name clears the soffit.
        h = eye[2]+(target[2]+16-eye[2])*(ed-386)/(ed-td)
        self.assertLess(h, 3304-10)
        self.assertGreater(h, 3079)
        self.assertLess(590, (ed-386)*tan(radians(fov/2)))
        self.assertEqual(site.count('Cycle('),4)
        self.assertNotRegex(site, r'LoadObject|SetTimer|Glow\(')

    @unittest.skipUnless(region.exists(), 'local Bern survey')
    def test_measured_fronts_and_no_intersection(self):
        fronts = [(-17992,60238),(-14042,59558),(-21671,61161),(-17981,60500),
                  (-12544,59521),(-8892,58863)]
        tiles = {(-25200,50400),(-12600,50400)}
        for p in fronts:
            self.assertIn('V(%d,%d,0)'%p, site)
            self.assertLess(min(dist(v[:2],p) for tile in tiles for tri in triangles(tile,2)
                                for v in tri), .1)
        # Buildings are assigned to entire survey cells. Check both sides of the seam.
        for a,b in bern.segments(route):
            for tile in tiles:
                for layer in (1,2):
                    for tri in triangles(tile,layer):
                        if max(p[1] for p in tri)<59000 or min(p[1] for p in tri)>62500:
                            continue
                        self.assertTrue(street.clear(tri,a,b,41), (tri,a,b))

    @unittest.skipUnless(region.exists(), 'local Bern survey')
    def test_five_risers_on_the_survey(self):
        self.assertIn('Box(Slate,2120,3280,-4,330,2800,Landing)',site)
        self.assertIn('J<=4;++J',site)
        self.assertIn('330.+34.*J,2800,Landing-14.*J',site)
        for u in range(2120,3281,20):
            for j in range(5):
                height = 2985-14*j
                for d in (330+34*j-32,330+34*j):
                    self.assertGreater(height,ground(world(u,d))[0]+1)
            h = ground(world(u,466))[0]
            self.assertTrue(1 < 2929-h < 43)
        for p in bern.samples(route,8):
            u,d = local(p)
            if d<467:
                self.assertTrue(2519+90 < u < 3280-90)
            else:
                h,nz=ground(p)
                self.assertGreater(nz,.87)
                self.assertLess(abs(p[2]-h),25)
        for name in ('Nationalbibliothek','Velodach Hallwyl'):
            h,nz=ground(starts[name])
            self.assertGreater(nz,.87)
            self.assertAlmostEqual(h,starts[name][2],delta=.1)

    @unittest.skipUnless(region.exists(), 'local Bern survey')
    def test_pedestrians_rack_and_trees(self):
        for p in bern.samples(reader,16):
            h,nz=ground(p)
            self.assertGreater(nz,.87)
            self.assertLess(abs(p[2]-h),7)
            self.assertGreater(photos.distance_to_ray(p,(route[-1]),route[0]),800)
        raw=(region.parent/'crowns.bin').read_bytes()
        trees=[((x-1000)*200,(y-250)*200) for x,y,_ in struct.iter_unpack('<HHB',raw[2250008:])]
        close=[p for p in trees if dist(p,origin)<6900]
        for a,b in bern.segments(route):
            self.assertGreater(min(photos.distance_to_ray(p,a,b) for p in close),300)
        for u,d in cycle:
            self.assertGreater(min(dist(world(u,d),p) for p in close),420)
            for offset in (-105,0,105):
                self.assertTrue(0<2913-ground(world(u,d+offset))[0]<35)


if __name__=='__main__':
    unittest.main()
