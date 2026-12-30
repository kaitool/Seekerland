"""Florapark. Verify path, sightlines, gate and surveyed terrain in centimetres."""
from collections import Counter, defaultdict
from math import atan2, ceil, cos, dist, hypot, radians, sin, tan
from pathlib import Path
import os
import re
import struct
import unittest
from unittest.mock import patch

if __package__:
    from . import walks_test as walks
else:
    import walks_test as walks

bern = walks.bern
region = Path(os.environ.get('SL_BERN_GEO',bern.REGION.parent))/'region.bin'
code = (bern.SRC/'SLFlora.inl').read_text()


def vec(row):
    return tuple(map(float,row.split(',')))


gate, spring = [vec(re.search(name+r'\(([-.,\d]+)\)',code)[1]) for name in ('Gate','Spring')]
vertices = [(x+gate[0],y+gate[1],z) for x,y,z in
            (vec(row) for row in re.findall(r'\{([-.,\d]+)\}',code.split('PathPoints[][3]={')[1].split('};')[0]))]
indices = list(map(int,re.findall(r'\d+',code.split('Tri[]={')[1].split('};')[0])))
faces = [indices[i:i+3] for i in range(0,len(indices),3)]
route = [(-115360,38200,2613.67),(-115060,38300,2584.85),(-114450,38500,2582.58),
         (-113620,39200,2542.2),(-112200,39360,2540),(-111660,39900,2558.6),
         (-111400,40530,2600.45),(-111270,40800,2673.35),(-111133,41080,2770.18),
         (-111050,41250,2809.83)]
resident = [(-113540,39330,2535.55),(-112400,39460,2538.83)]


def points(line):
    for a,b in bern.segments(line):
        n = ceil(dist(a,b)/10)
        for i in range(n):
            yield tuple(u+(v-u)*i/n for u,v in zip(a,b))
    yield line[-1]


def gap(p,a,b):
    x,y = p[0]-a[0],p[1]-a[1]
    u,v = b[0]-a[0],b[1]-a[1]
    t = max(0,min(1,(x*u+y*v)/(u*u+v*v)))
    return hypot(x-u*t,y-v*t)


class Flora(unittest.TestCase):
    def test_contiguous_walk_on_both_sides_of_tile_boundary(self):
        self.assertEqual(set(indices),set(range(len(vertices))))
        self.assertLess(max(indices),256)
        edges = Counter()
        for i,j,k in faces:
            a,b,c = [vertices[q] for q in (i,j,k)]
            self.assertGreater(abs((b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0])),.01)
            for a,b in ((i,j),(j,k),(k,i)):
                edges[tuple(sorted((a,b)))] += 1
        self.assertEqual(max(edges.values()),2)
        self.assertEqual(len(vertices)-len(edges)+len(faces),1)
        rim = [(vertices[i],vertices[j]) for (i,j),count in edges.items() if count==1]
        for p in points(route):
            self.assertGreater(min(gap(p,a,b) for a,b in rim),100)
            self.assertGreater(gap(p,*resident),100)
        for p in points(resident):
            self.assertGreater(min(gap(p,a,b) for a,b in rim),40)

    def test_camera_arm_clears_both_approaches(self):
        # A 420 cm boom and both shoulder offsets in the atlas and on foot.
        for origin,look in ((route[0],gate),(route[0],route[1]),
                            (route[-1],spring),(route[-1],route[-2])):
            angle = atan2(look[1]-origin[1],look[0]-origin[0])
            c,s = cos(angle),sin(angle)
            for offset in (-99,0,99):
                lens = (origin[0]-420*c-offset*s,origin[1]-420*s+offset*c)
                for p in points((origin[:2],lens)):
                    self.assertGreater(dist(p,spring[:2]),227+43)
                    self.assertGreater(abs(p[0]-gate[0]),33+43)
                    self.assertGreater(gap(p,*resident),90)

    def test_gate_and_material_budget(self):
        setup,draw = code.split('if(!Draw)return;')
        self.assertIn('Block(0,S*186,120,31,31,144)',setup)
        self.assertGreater(2*(186-31),300)
        self.assertNotRegex(draw,r'(Block|NewObject|LoadObject|Commit)\(')
        self.assertNotRegex(draw,r'(Box|Rod|Face)\((Stone|Slate),')
        self.assertLess(len(faces),160)

    def test_photo_framing_at_16_by_9(self):
        photos = (bern.SRC/'SLReitRoute.inl').read_text()
        for key,stop,centre,extents in (
                ('FloraTor',route[0],gate,[(33,461,0),(33,461,277)]),
                ('Florabrunnen',route[-1],spring,[(212,212,0),(227,227,356),(14,14,450)])):
            shot = re.search(r'TEXT\("'+key+r'"\),\{([^}]+)\},\{([^}]+)\},([\d.]+)f',photos)
            eye,target = map(vec,shot.groups()[:2])
            self.assertEqual(eye[:2],stop[:2])
            self.assertEqual(target[:2],centre[:2])
            self.assertAlmostEqual(eye[2]-stop[2],160,delta=2)
            distance = dist(eye[:2],target[:2])
            pitch = atan2(target[2]-eye[2],distance)
            for radius,width,h in extents:
                z = centre[2]+h-eye[2]
                depth = (distance-radius)*cos(pitch)+z*sin(pitch)
                vertical = z*cos(pitch)-(distance-radius)*sin(pitch)
                self.assertLess(max(abs(vertical)*16/9,width),depth*tan(radians(float(shot[3])/2)))

    def test_walk_matches_both_stops(self):
        ids = [i for i,s in enumerate(walks.starts) if s[-1]=='Flora']
        self.assertEqual(len(ids),2)
        self.assertEqual(sorted((walks.path(i) for i in ids),key=lambda r:r[0][0]),[route,route[::-1]])
        life = (bern.SRC/'SLTownLife.inl').read_text()
        job = re.search(r'Job\(TEXT\("SL.FloraWalk"\),\{([^}]+)\},\{([^}]+)\}',life)
        self.assertEqual([vec(v) for v in job.groups()],resident)


@unittest.skipUnless(region.is_file(),'local Bern region not installed')
class FloraSurvey(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.grid = defaultdict(list)
        cls.walls = []
        with patch.object(bern,'REGION',region):
            for tile in ((-126000,37800),(-113400,37800)):
                cls.walls.extend(bern.survey_section(tile,2))
                for tri in bern.survey_section(tile,0):
                    x,y,_ = zip(*tri)
                    for i in range(int(min(x)//200),int(max(x)//200)+1):
                        for j in range(int(min(y)//200),int(max(y)//200)+1):
                            cls.grid[i,j].append(tri)

    def test_path_is_on_ground_at_triangles_and_guide_points(self):
        for face in faces:
            triangle = [vertices[i] for i in face]
            centre = tuple(sum(axis)/3 for axis in zip(*triangle))
            for x,y,z in triangle+[centre]:
                ground,slope = bern.Survey.floor(self,x,y)
                self.assertAlmostEqual(z-ground,1.25,delta=.03)
                self.assertGreater(slope,.89)
        for x,y,z in route+resident+[gate,spring]:
            self.assertAlmostEqual(bern.Survey.floor(self,x,y)[0],z,delta=.5)
        for x,y,z in points(route):
            self.assertLess(abs(bern.Survey.floor(self,x,y)[0]-z),12)

    def test_no_building_or_trunk_in_the_corridor(self):
        for tri in self.walls:
            x,y,_ = zip(*tri)
            self.assertTrue(max(x)<-116360 or min(x)>-110155 or max(y)<37800 or min(y)>41900)
        raw = (region.parent/'crowns.bin').read_bytes()
        for i,j,_ in struct.iter_unpack('<HHB',raw[2250008:]):
            p = ((i-1000)*200,(j-250)*200)
            if -117000<p[0]<-109500 and 37000<p[1]<42600:
                self.assertGreater(min(gap(p,a,b) for a,b in bern.segments([gate]+route+[spring])),350)
                self.assertGreater(gap(p,*resident),350)


if __name__ == '__main__':
    unittest.main(verbosity=2)
