"""Von-Werdt-Passage geometry in cm. Run python3 -B Tests/werdt_detail_test.py."""
import math
import re
import unittest

if __package__:
    from . import sulgenau_test as shop
else:
    import sulgenau_test as shop

bern = shop.bern
text = (bern.SRC/'SLWerdt.inl').read_text()
sill, rest = text.split('void WerdtPrint')
body = rest.split('void WerdtPassage')[1]
portal = body.split('auto StreetFront=')[1]
edges = [tuple(map(int,row)) for row in re.findall(
    r'Segment\(FVector\((-\d+),(-\d+),0\),FVector\((-\d+),(-\d+),0\),73[5-8]', text)]
left,right = shop.numbers(r'constexpr double L=(\d+)\.,R=(\d+)\.;', sill)
top,start,drop,run = shop.numbers(r'V\(X,D,(\d+)\.-\(D-(\d+)\.\)\*(\d+)\./(\d+)\.', sill)


def point(a,b,u,d):
    c,s = [(q-p)/math.dist(a,b) for p,q in zip(a,b)]
    return a[0]+u*c-d*s,a[1]+u*s+d*c


class Details(unittest.TestCase):
    def test_walder_sill_and_display_clearance(self):
        self.assertIn('Box(Stone,1000,1550,-438,12,4086,4141)',body)
        self.assertLess(body.index('WerdtSill(false)'),body.index('if(!FApp::CanEverRender()'))
        self.assertIn('Face(Stone,P(L,12,0),P(R,12,0),P(R,116,0),P(L,116,0)',sill)
        self.assertEqual((start,start+run,top),(12,116,4141))
        self.assertLess(drop/run,.25)
        self.assertGreater(right-left,2*shop.radius+100)
        self.assertIn('for(double X:{1220.,1420.})',body)
        self.assertTrue(1220+4 < left < right < 1420-4)
        self.assertGreater(4360-top,2*shop.half_height+30)
        self.assertGreater(-94-(-215),2*shop.radius+40)

    def test_entrance_labels_and_materials(self):
        self.assertIn('TEXT("ZUR NEUENGASSE")',portal)
        self.assertIn('TEXT("ZUR SPITALGASSE")',portal)
        self.assertIn('Beam-29,Beam-27',portal)
        self.assertIn('Beam,Beam+35',portal)
        self.assertNotRegex(text.split('void WerdtSill')[1].split('void WerdtPassage')[0],
                            r'NewObject|LoadObject|QuartierProp|Glow\(|Letter\(|Commit\(')


@unittest.skipUnless(bern.REGION.is_file(),'local Bern region not installed')
class Survey(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.survey = bern.Survey()
        cls.survey.grid = bern.terrain()

    def test_walder_ramp_meets_ground_without_a_lip(self):
        # The wedge starts at the stone floor and ends just below the mesh.
        for u in range(int(left),int(right)+1,5):
            heights=[]
            for d in range(int(start),int(start+run)+1):
                x,y = point((-77444,-20667),(-78113,-23439),u,d)
                grade = self.survey.floor(x,y)[0]
                ramp = top-(d-start)*drop/run
                heights.append(max(ramp,grade))
            self.assertEqual(heights[0],top)
            self.assertTrue(0 < heights[-1]-ramp < 4)
            self.assertLess(max(abs(a-b) for a,b in bern.segments(heights)),.25)

    def test_north_displays_inside_party_walls(self):
        depth, = shop.numbers(r'const double Y=D\*(\d+)\.;',portal)
        self.assertGreater(depth-10,shop.radius+65)
        self.assertIn('Inset(DeepGlass,U-65,U+65,4,4104,4344)',portal)
        a,b = (-77563,-27265),(-77834,-25279)
        c,s = [(y-x)/math.dist(a,b) for x,y in zip(a,b)]
        walls = set()
        for tri in bern.survey_section((-88200,-37800),2):
            for x,y,z in tri:
                u,d = (x-a[0])*c+(y-a[1])*s,(y-a[1])*c-(x-a[0])*s
                if -5 < u < 2008 and 3760 < z <= 4408 and abs(d)<140:
                    walls.add((u,d))
        self.assertTrue({d>0 for _,d in walls}=={False,True})
        self.assertGreater(min(abs(d) for _,d in walls),depth+4)

    def test_way_both_directions_and_beam_headroom(self):
        self.assertEqual(len(edges),5)
        south,north = shop.numbers(r'Beam=South\?(\d+)\.:(\d+)\.;',portal)
        for i,(x,y,a,b) in enumerate(edges):
            start,end=(x,y),(a,b)
            length=math.dist(start,end)
            for side in (-60,0,60):
                for u in range(0,math.ceil(length),8):
                    ground,nz = self.survey.floor(*point(start,end,u,side))
                    self.assertGreater(nz,.91)
                    if i==0 or i==4:
                        offset=abs(u-300) if i==0 else abs(length-u-276)
                        ceiling=(north if i==0 else south)-(29 if offset<35 else 6)
                        self.assertGreater(ceiling-ground,2*shop.half_height+18)


if __name__ == '__main__':
    unittest.main()
