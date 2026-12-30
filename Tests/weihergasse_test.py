"""Public terrace at Weihergasse 4. All dimensions in centimetres."""
from collections import defaultdict
from math import dist, hypot, radians, tan
import re
import struct
import unittest
from unittest.mock import patch

if __package__:
    from .flora_test import bern, walks, region, points, gap, vec
    from .phototour_test import views
else:
    from flora_test import bern, walks, region, points, gap, vec
    from phototour_test import views

site = (bern.SRC/'SLWeihergasse.inl').read_text()
life = (bern.SRC/'SLTownLife.inl').read_text()
guest = [vec(x) for x in re.search(r'Job\(TEXT\("SL.HostelGuest"\),\{([^}]+)\},\{([^}]+)\}',life).groups()]
index = next(i for i,start in enumerate(walks.starts) if start[-1]=='Weiher')
route = walks.path(index)
x0,y0,_ = vec(re.search(r'Frame\(V\(([^)]+)\)',site)[1])
left,right,back,front,base,level = vec(re.search(r'Box\(Slate,([^)]*)\)',site)[1])


class Terrace(unittest.TestCase):
    def test_walk_has_room_beside_tables_and_guest(self):
        self.assertEqual(route,walks.path(index+1)[::-1])
        self.assertEqual(route[0],views['Weihergasse'][0][:2]+(321.5,))
        self.assertIn('for(double X:{870.,1350.})Block(X,608,382,105,104,43)',site)
        for x,y,z in list(points(route))+list(points(guest)):
            for table in (870,1350):
                self.assertGreater(hypot(max(abs(x-x0-table)-105,0),max(abs(y-y0-608)-104,0)),50)
            self.assertGreater(y-y0,68+50)
        for p in points(route):
            self.assertGreater(gap(p,*guest),110)
        for x,y,z in route[1:]+guest:
            self.assertEqual(z,level)
            self.assertGreater(min(x-x0-left,right-x+x0,y-y0-back,front-y+y0),50)

    def test_single_walkable_slab_under_boards(self):
        solid,ornaments = site.split('if(!FApp::CanEverRender()')
        self.assertEqual(solid.count('Box(Slate,'),1)
        self.assertNotRegex(ornaments,r'Block\(|Box\((Stone|Slate),')
        self.assertIn('I<34',ornaments)
        self.assertAlmostEqual(34*19.9,front-back,delta=1)
        self.assertIn('Box(Stone,140,620,12,268,609,651)',solid)
        self.assertGreater(605-level,245)
        self.assertLess(349.6-level,1)

    def test_canopy_fits_and_terrace_camera_clears_the_tables(self):
        eye,aim,fov = views['Jugendherberge']
        self.assertEqual(eye,(x0+380,y0+660,level+160))
        self.assertEqual(aim[0],eye[0])
        self.assertEqual(aim[2],eye[2])
        half = (eye[1]-y0-274)*tan(radians(fov*.5))
        self.assertGreater(half,244)
        self.assertGreater(half*9/16,653-eye[2])
        self.assertGreater(870-105-380,99+43)
        self.assertLess(eye[1]-y0+50,front)


@unittest.skipUnless(region.is_file(),'local Bern region not installed')
class Courtyard(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.grid = defaultdict(list)
        cls.walls = []
        with patch.object(bern,'REGION',region):
            for tile in ((-63000,0),(-50400,0)):
                cls.walls.extend(bern.survey_section(tile,2))
                for tri in bern.survey_section(tile,0):
                    x,y,_ = zip(*tri)
                    for i in range(int(min(x)//200),int(max(x)//200)+1):
                        for j in range(int(min(y)//200),int(max(y)//200)+1):
                            cls.grid[i,j].append(tri)

    def test_doorway_follows_survey_and_both_approaches_clear_trunks(self):
        edges = [(a,b) for tri in self.walls for a,b in zip(tri,tri[1:]+tri[:1])
                 if dist(a[:2],(-51166,9253))<2 and dist(b[:2],(-49167,9259))<2]
        self.assertTrue(edges)
        for a,b in edges:
            for x,y,_ in (a,b):
                self.assertTrue(0<y-y0<20)
        for i,j,_ in struct.iter_unpack('<HHB',(region.parent/'crowns.bin').read_bytes()[2250008:]):
            p = ((i-1000)*200,(j-250)*200)
            if -52000<p[0]<-48000 and 9000<p[1]<11100:
                self.assertGreater(min(gap(p,a,b) for a,b in bern.segments(route)),350)

    def test_approach_and_step_up_at_east_edge(self):
        x,y,z=route[0]
        self.assertAlmostEqual(bern.Survey.floor(self,x,y)[0],z,delta=.1)
        for x,y,z in points(route):
            ground = bern.Survey.floor(self,x,y)[0]
            self.assertLess(abs(ground-level),39)
            if x<x0+right:
                self.assertGreater(level-ground,1)
        for u in range(int(left),int(right),30):
            for d in range(int(back)+40,int(front),30):
                ground = bern.Survey.floor(self,x0+u,y0+d)[0]
                self.assertLess(ground,level)
                self.assertGreater(ground,base)


if __name__ == '__main__':
    unittest.main()
