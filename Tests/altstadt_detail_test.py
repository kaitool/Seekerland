"""Kornhaus relief, terrace and entrance steps. All dimensions in centimetres."""
import math
import re
import unittest

if __package__:
    from . import phototour_test as tour, station_shell_test as shell, station_walk_test as walk
else:
    import phototour_test as tour, station_shell_test as shell, station_walk_test as walk


bern = tour.bern
site = (bern.SRC/'SLKornhausFoyer.inl').read_text()
model = site.split('void KornhausRelief()', 1)[1].split('void KornhausFoyer()', 1)[0]
terrace = site.split('void KornhausTerrasse()', 1)[1]
radius = shell.rail.RADIUS
start = next(i for i, stop in enumerate(walk.w.starts) if stop[2] == 'Kornhaus · Stadtmodell')
world = tour.frame(-33792, -21827, -32533, -27624)


def local(point):
    return walk.local(point, (-33792, -21827), (1259, -5797))


class Kornhaus(unittest.TestCase):
    def test_relief_case_and_sightline(self):
        self.assertEqual(model.count('Block('), 1)
        self.assertLess(model.index('Block('), model.index('!FApp::CanEverRender()'))
        self.assertNotRegex(model, r'NewObject|LoadObject|Glow\(|Letter\(|Commit\(|\((Stone|Slate),')
        u,d,z,a,b,c = map(float, re.search(r'Block\(([-\d.,]+)\)', model)[1].split(','))
        self.assertEqual((u-a,u+a,d-b,d+b,z-c,z+c), (1858,1995,-840,-560,3924,4166))
        self.assertIn('SolidKH(WarmAshlar,1995,2042', site)
        # Include the far edges of the gold frame in the 16:9 tripod view.
        for x in (u-a-1,u+a):
            for y in (d-b,d+b):
                for h in (4011,z+c):
                    self.assertTrue(tour.in_frame('Stadtmodell', world(x,y,h)))
        self.assertGreater(u-a-local(walk.w.starts[start][0])[0], radius+90)

    def test_relief_river_uses_the_playable_bend(self):
        self.assertIn('SLRegion::Aare::Main', model)
        self.assertIn('SLRegion::Aare::Upper', model)
        u0,scale_y,d0,scale_x = map(float, re.search(
            r'return V\(([\d.]+)-P.Y/([\d.]+),(-[\d.]+)\+P.X/([\d.]+),4019.4\)', model).groups())
        river = bern.points('BernPreview.h', 'Main')
        river += [p for p in bern.points('BernPreview.h', 'Upper') if p[0]<=-24500 and p[1]<=25500]
        self.assertGreater(len(river), 20)
        for x,y,z in river:
            self.assertTrue(1861+5 < u0-y/scale_y < 1993-5)
            self.assertTrue(-837+5 < d0+x/scale_x < -563-5)
        self.assertEqual(len(set(river)), len(river))

    def test_arrow_takes_both_doors_and_misses_planters(self):
        self.assertIn('KornhausPlaques();', site)
        self.assertIn('KornhausRelief();', site)
        self.assertIn('Block(U,Y,Z+31,30,30,32)', terrace)
        moved,outer,inner = map(float, re.search(
            r'const double Y=K==2\?([\d.]+):K%2\?([\d.]+):([\d.]+);', terrace).groups())
        pots = [(759.5+631*k, moved if k==2 else outer if k%2 else inner) for k in range(2,8)]
        tables = [float(v) for v in terrace.split('for(double U:{')[1].split('})')[0].split(',')]
        self.assertIn('At(V(U,393,3875))', terrace)
        self.assertIn('Along*78.', terrace)
        self.assertEqual(walk.w.path(start), walk.w.path(start+1)[::-1])
        for i in (start,start+1):
            for step in (4,12,18):
                doors = []
                for point in walk.follow(i,step):
                    u,d,z = local(point)
                    if -164 < d < 45:
                        centre = min((1706,2968),key=lambda x: abs(x-u))
                        if not doors or doors[-1]!=centre:
                            doors.append(centre)
                        self.assertLess(abs(centre-u)+radius, 119-8-2)
                        self.assertGreater(4184-z, shell.height+40)
                    if 1920 < u < 2760:
                        self.assertGreater(d-75, radius+50)
                    # Include the full leafy crown, then chairs on either side of each table.
                    self.assertGreater(min(math.dist((u,d),p) for p in pots), radius+66)
                    self.assertGreater(min(math.hypot(u-x-shift,d-393)
                                           for x in tables for shift in (-78,0,78)), radius+43)
                self.assertEqual(doors,[1706,2968] if i==start else [2968,1706])


@unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
class Survey(unittest.TestCase):
    def test_terrace_and_both_stair_landings(self):
        grid = bern.Survey()
        grid.grid = bern.terrain()
        for x,y,z in bern.samples(walk.w.path(start)[4:8],4):
            height,normal = grid.floor(x,y)
            self.assertGreater(normal,.98)
            self.assertLess(abs(z-height),3)
        for centre,landing in ((1706,3891),(2968,3898)):
            for dx in range(-100,101,5):
                u = centre+dx
                edge = grid.floor(*world(u,165,0)[:2])[0]
                self.assertTrue(0<landing-edge<24)
                for d in range(40,165,3):
                    self.assertLess(grid.floor(*world(u,d,0)[:2])[0], landing if d>=98 else 3908)
                for d in range(-800,40,9):
                    self.assertLess(grid.floor(*world(u,d,0)[:2])[0],3924)

    def test_survey_door_openings_clear_the_player(self):
        self.assertIn('UKh+220.:EdgeKH==1?220.-UKh:EdgeKH==2?SampleKH.Z-3880.:4400.-SampleKH.Z',site)
        hits = []
        for section in (1,2):
            for tri in bern.survey_section((-37800,-25200),section):
                x,y,z = zip(*tri)
                if max(x)<-34565 or min(x)>-32600 or max(y)<-25200 or min(y)>-23000:
                    continue
                for a,b in bern.segments(walk.w.path(start)):
                    if not shell.crossing(tri,a,b):
                        continue
                    self.assertEqual(section,2)
                    centre = round(local(a)[0])
                    hits.append(centre)
                    self.assertTrue(all(-55<local(p)[1]<-16 for p in tri))
                    cuts = [lambda p: local(p)[0]-centre+220,lambda p: centre+220-local(p)[0],
                            lambda p: p[2]-3880,lambda p: 4400-p[2]]
                    for poly in shell.difference(tri,cuts):
                        self.assertFalse(shell.crossing(poly,a,b))
        self.assertCountEqual(hits,[1706,2968])


if __name__ == '__main__':
    unittest.main()
