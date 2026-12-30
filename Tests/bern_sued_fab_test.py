"""Rendered shore accessories. Bounds from the installed source meshes, in cm."""
import itertools
import math
import re
import struct
import unittest
from unittest.mock import patch

if __package__:
    from . import phototour_test as photos
else:
    import phototour_test as photos

bern = photos.bern
SRC = bern.SRC
SHORE = (SRC/'SLEichholzUfer.inl').read_text()
CAMP = (SRC/'SLCampingEichholz.inl').read_text()
BUILDER = (SRC/'SLBernStreet.h').read_text()
KIT = (SRC/'SLCafeWander.inl').read_text()
FAB = (SRC/'SLFab.h').read_text()
SERINI = photos.frame(28319,151523,29044,151261)
TABLES = re.findall(r'\{([\d.,-]+)\}', CAMP.split('const V Tables[]={')[1].split('};')[0])
MESH = {
    # full width, depth, height, LOD0 triangle count, instances
    'BankLantern': (55.7132,30.,222.5006,480,2),
    'Teak': (143.,58.8034,91.6832,1450,1),
    'Fern': (62.69,57.87,31.89,56,7),
    'Crate': (49.26,34.02,17.45,816,1),
    'Woven': (44.,48.72,90.01,548,6),
    'Parasol': (276.,276.,264.1126,414,3),
    'Mug': (11.859,8.887,9.5,220,2),
    'Jug': (15.538,13.523,17.2,220,1),
    'Tarts': (47.,30.,5.6,544,1),
    'Kettle': (24.047,13.137,17.8,308,1),
    'Saucer': (14.682,14.682,7.4,280,2),
    'Napkin': (16.5,16.5,.53,10,1),
    'Paperback': (13.56,20.03,2.47,168,1),
    'Glass': (7.4,7.39,7.41,876,1)
}


def block_corners():
    """Project each newly solid footprint through the active builder frame."""
    pattern = r'Frame\(V\(([-.\d,]+)\),V\(([-.\d,]+)\)\);|Block\(([-.\d,]+)\);'
    for origin, axis, block in re.findall(pattern, SHORE):
        if origin:
            a,b,_ = photos.vector(origin)
            c,d,_ = photos.vector(axis)
            basis = photos.frame(a,b,c,d)
        else:
            x,y,z,w,h,t = photos.vector(block)
            yield [basis(x+i*w,y+j*h,0)[:2] for i,j in itertools.product((-1,0,1),repeat=2)],z-t,z+t


def gap(q,name):
    return min(photos.distance_to_ray(q,a,b) for a,b in bern.segments(bern.points('BernPreview.h',name)))


class Shore(unittest.TestCase):
    def test_nearby_groups_and_footpath_clearance(self):
        self.assertIn('Schoenau.SchoenauBrunnen(); Schoenau.PumpwerkGarten();', BUILDER)
        self.assertIn('Grove.Eichholz(); Grove.KiesuferRast();', BUILDER)
        blocks = list(block_corners())
        self.assertEqual(len(blocks),5)
        for samples,_,_ in blocks:
            for q in samples:
                for path,half in [('EichUfer',108),('EichKies',125)]:
                    self.assertGreater(gap(q,path)-half,90.,(q,path))
                for point in [(43150,135245),(-44994,140280),(-45288,139917)]:
                    self.assertGreater(math.dist(point,q),180.)
        self.assertEqual(len(TABLES),8)
        for row in TABLES[5:]:
            x,y,_ = photos.vector(row)
            self.assertGreater(gap(SERINI(x,y-91,0),'EichZugang')-138-95,300.)
        self.assertNotRegex(SHORE+CAMP,r'LoadObject|NewObject|Tick\(|SetTimer\(')

    def test_shore_projection(self):
        points = {
            'KiesuferBoote': ('Kiesufer',[(43513+x,134500+y,z) for x in (-198,198,241)
                                          for y in (-44,44) for z in (497,737)]),
            'SchoenauPumpe': ('Pumpwerk',[(-44994+x,140795+y,z) for x in (-467,-210,164)
                                         for y in (-155,-30) for z in (540,782)]),
            'SeriniGarten': ('Camping Eichholz',[SERINI(x,-1470,z) for x in (-1100,-727,-350)
                                                 for z in (664,738,915)])
        }
        stops = photos.field.split('static const FStop Stops[]={')[1].split('};')[0]
        for name,(stop,items) in points.items():
            row = re.search(r'TEXT\("'+name+r'"\),\{([-.\d,]+)\},\{([-.\d,]+)\},([\d.]+)f,(\d+)', photos.code)
            self.assertEqual(re.findall(r'TEXT\("([^"]+)"\)', stops)[int(row[4])],stop)
            frame = photos.vector(row[1]),photos.vector(row[2]),float(row[3])
            with patch.dict(photos.views,{name:frame}):
                for p in items:
                    self.assertTrue(photos.in_frame(name,p),(name,p))

    def test_tabletop_clearances(self):
        tables = CAMP.split('}else if(Index==5){')[1].split('const V P=Q-V(0,91,0);')[0]
        for area, count in zip(re.split(r'\}else(?: if\(Index==6\))?\{',tables),[3,4,3]):
            boxes = []
            for name,pos,opts in re.findall(r'QuartierProp\((?:FCafeKit::)?(\w+),Q\+V\(([^)]+)\),([-.\dS*,]+)\);',area):
                for side in ['','-'] if 'S*' in pos else ['']:
                    x,y,z = photos.vector(pos.replace('S*',side))
                    height,yaw,limit = photos.vector(opts.replace('*S',''))
                    self.assertEqual(z,75)
                    a,b,c,*_ = MESH[name]
                    scale = min(height/c,limit/max(a,b))*.5
                    f,g = abs(math.cos(math.radians(yaw))),abs(math.sin(math.radians(yaw)))
                    w,d = (a*f+b*g)*scale,(b*f+a*g)*scale
                    self.assertLess(abs(x)+w,43.)
                    self.assertLess(abs(y)+d,38.)
                    boxes.append((x,y,w,d))
            self.assertEqual(len(boxes),count)
            for a,b in itertools.combinations(boxes,2):
                self.assertTrue(abs(a[0]-b[0])>a[2]+b[2] or abs(a[1]-b[1])>a[3]+b[3],(a,b))

    def test_pack_registration_and_cost(self):
        total=0
        for name,(_,_,_,triangles,count) in MESH.items():
            m=re.search(r'\b'+name+r'=TEXT\("(/Game/[^.]+)\.([^"]+)"\)',SHORE+CAMP+KIT)
            path,stem=m.groups()
            self.assertTrue(path.endswith('/'+stem))
            self.assertIn('TEXT("'+path+'")', FAB)
            self.assertRegex(SHORE+CAMP,r'SLFab::Exists\((FCafeKit::)?'+name+r'\)')
            asset=bern.REGION.parents[2]/(path[6:]+'.uasset')
            if asset.is_file():
                raw=asset.read_bytes()
                for field,expected in ((b'Triangles',triangles),(b'LODs',4 if 'Parisian' in path else 3)):
                    self.assertEqual(int(re.findall(field+rb'\x00....(\d+)\x00',raw,re.DOTALL)[-1]),expected)
            total+=triangles*count
        self.assertLess(total,12500)

    def test_hull_separation(self):
        self.assertIn('Sections=22,Sides=12',SHORE)
        self.assertIn('H=Boat?618.:549.',SHORE)
        self.assertIn('Hull(U,A+.015)-Hull(U,A-.015)',SHORE)
        for u in range(-198,199):
            t=u/198
            r=.022+.978*(1.-t*t)**.68
            bottom=549-15.5*r+17*t*t+4*t*t*t
            top=549+15.5*r+17*t*t+4*t*t*t
            self.assertGreaterEqual(bottom,533.49)
            self.assertGreater(bottom+69-top,37.)
            self.assertLess(34*r,39.)
            if abs(u)<=56:self.assertLess(top,570.)
        self.assertIn('if(Parts[Mat].N.Num()!=First+4)continue',SHORE)


@unittest.skipUnless(bern.REGION.is_file(),'Bern survey required')
class Contact(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.floor=bern.Survey()
        cls.floor.grid=bern.terrain()

    def test_ground_and_tree_clearance(self):
        crowns=bern.REGION.with_name('crowns.bin')
        trees=[]
        if crowns.is_file():
            trees=[((i-1000)*200,(j-250)*200) for i,j,_ in struct.iter_unpack('<HHB',crowns.read_bytes()[2250008:])]
        for corners,base,top in block_corners():
            for q in corners:
                z,n=self.floor.floor(*q)
                self.assertGreater(n,.965)
                self.assertLessEqual(base-z,4.)
                self.assertGreater(top-z,65.)
                for tree in trees:self.assertGreater(math.dist(q,tree),380.)

    def test_serini_on_grade(self):
        for row in TABLES[5:]:
            x,y,h=photos.vector(row)
            for side in (-1.,1.):
                for i,j in itertools.product((-1,1),repeat=2):
                    p=SERINI(x+side*68+i*20,y+j*18,0)
                    z,_=self.floor.floor(*p[:2])
                    self.assertTrue(-.1<z-(h-1.3)<2.6)
            z,_=self.floor.floor(*SERINI(x,y-91,0)[:2])
            self.assertAlmostEqual(z,h-3.6,delta=.5)


if __name__=='__main__':
    unittest.main()
