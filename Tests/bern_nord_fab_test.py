"""Campus inserts. Set SL_BERN_GEO to the installed Content/Geo/Bern for the survey."""
from itertools import combinations, product
import math
import os
from pathlib import Path
import re
import unittest
from unittest.mock import patch

if __package__:
    from . import phototour_test as photos
    from .fab_stadtleben_test import placements, MACHINE, GLASS
else:
    import phototour_test as photos
    from fab_stadtleben_test import placements, MACHINE, GLASS

bern = photos.bern
GEO = Path(os.environ.get('SL_BERN_GEO', bern.REGION.parent))
UNI = (bern.SRC / 'SLUniHoefe.inl').read_text()
CAFE = (bern.SRC / 'SLFalkenplatz.inl').read_text()
WEST, EAST = [tuple(map(int,row)) for row in re.findall(
    r'Frame\(V\((-?\d+),(-?\d+),0\),V\((-?\d+),(-?\d+),0\)\);', UNI)]
PADS = [photos.vector(r) for r in re.findall(r'Box\(Stone,([\d.,]+)\)', UNI)]
PATHS = re.findall(r'TEXT\("(/Game/[^.]+)\.([^"]+)"\)', UNI)


def surface(x, y, triangles):
    for (a,b,z), (c,d,h), (e,f,k) in triangles:
        den = (c-a)*(f-b)-(d-b)*(e-a)
        if abs(den)<1e-6:
            continue
        s = ((x-a)*(f-b)-(y-b)*(e-a))/den
        t = ((y-b)*(c-a)-(x-a)*(d-b))/den
        if min(s,t,1-s-t)>=-1e-7:
            return z+(h-z)*s+(k-z)*t
    raise AssertionError((x,y))


class Campus(unittest.TestCase):
    def test_optional_packages_and_setup(self):
        manifest = (bern.SRC / 'SLFab.h').read_text()
        self.assertEqual(len(set(PATHS)), 8)
        for package, obj in PATHS:
            self.assertEqual(package.rsplit('/',1)[-1],obj)
            self.assertIn('TEXT("'+package+'")', manifest)
        source = (bern.SRC / 'SLLanggasse.inl').read_text()
        for name in ('UniTeegarten','UniBuecherhof'):
            self.assertIn(name+'();', source)
        self.assertIn('#include "SLUniHoefe.inl"', CAFE)
        self.assertNotRegex(UNI, r'LoadObject|Tick\(|NewObject|SetTimer\(')
        self.assertIn('FCafeKit::Espresso,V(746,-307,6296)', CAFE)

    def test_cups_books_and_tea_service(self):
        # Source half-extents from the installed meshes. Confirm every turned
        # corner is supported by the circular tabletop and boxes stay separate.
        dims = {'Cup':(7.341,7.341), 'Kettle':(12.024,6.569), 'Jug':(7.769,6.762),
                'Folio':(7.63,9.919)}
        items = re.findall(r'QuartierProp\(F\w+Kit::(\w+),V\((\d+),(\d+),6188.3\),[\d.]+,([-\d.]+),', UNI)
        self.assertCountEqual([item[0] for item in items], ['Cup','Cup','Kettle','Jug','Folio'])
        bounds = []
        for name,x,y,turn in items:
            u,v = dims[name]
            x,y = int(x)-576,int(y)-130
            a = math.radians(float(turn))
            c,s = math.cos(a),math.sin(a)
            for i,j in product((-u,u),(-v,v)):
                self.assertLess(math.hypot(x+c*i-s*j,y+s*i+c*j),43.2)
            bounds.append((x,y,abs(u*c)+abs(v*s),abs(u*s)+abs(v*c)))
        for a,b in combinations(bounds,2):
            self.assertTrue(any(abs(a[i]-b[i])>a[i+2]+b[i+2] for i in (0,1)),(a,b))
        self.assertIn('FUniKit::Table,V(576,130,6114.3),74.', UNI)
        self.assertLess(43.2+24.891,70.)  # chair to table

    def test_falken_counter_and_kiosk(self):
        for wood,items in [
            ('HonedLimestone', {'FCafeKit::Espresso':MACHINE, 'FCafeKit::Glass':GLASS,
                                'FCafeKit::Tarts':(23.5,15.,2.8), 'FUniKit::Cup':(7.341,7.341,3.7)}),
            ('WalnutSeat', {'FUniKit::Folio':(7.63,9.919,1.679), 'FUniKit::Novel':(7.233,10.018,1.411)})]:
            bounds = [next(placements(CAFE,name,size)) for name,size in items.items()]
            shelves = [photos.vector(row) for row in re.findall(r'Box\('+wood+r',([-\d.,]+)\)', CAFE)]
            for left,right,back,lip,z in bounds:
                self.assertTrue(any(x<left<right<u and y<back<lip<v and z==top
                                    for x,u,y,v,_,top in shelves))
            for a,b in combinations(bounds,2):
                self.assertTrue(a[1]<b[0] or b[1]<a[0] or a[3]<b[2] or b[3]<a[2])

    def test_tripod_coverage(self):
        frames = {name:(photos.vector(eye),photos.vector(look),float(fov))
                  for name,eye,look,fov in re.findall(
                      r'TEXT\("(\w+)"\),\{([-\d.,]+)\},\{([-\d.,]+)\},([\d.]+)f',photos.code)}
        with patch.dict(photos.views,frames):
            for name,site,points in (
                ('Buecherhof',WEST,[(453,76,6224),(1679,76,6236),(1067,36,6349)]),
                ('Teegarten',EAST,[(135,124,6241),(337,78,6145),(576,130,6188),(737,64,6336)]),
                ('FalkenKaffee',(-124016,-47125,-125698,-49026),
                 [(603,-305,6340),(746,-307,6340),(841,-296,6304)])):
                for p in points:
                    self.assertTrue(photos.in_frame(name,photos.frame(*site)(*p)),(name,p))

    @unittest.skipUnless((GEO/'region.bin').is_file(),'region.bin missing')
    def test_survey_support(self):
        with patch.object(bern,'REGION',GEO/'region.bin'):
            for site,foot,top in ((WEST,5835,6789),(EAST,5816,7773)):
                a,b,c,d = site
                # Crossing facades are owned by the same building cell.
                cell = (-113400,-50400)
                self.assertTrue(any((a,b,foot) in tri and (c,d,foot) in tri and
                                    max(p[2] for p in tri)==top for tri in bern.survey_section(cell,2)))
            triangles = [t for x in (-113400,-100800) for t in bern.survey_section((x,-50400),0)
                         if min(p[0] for p in t)<-99800 and max(p[0] for p in t)>-101100
                         and min(p[1] for p in t)<-45000 and max(p[1] for p in t)>-46050]
            self.assertEqual(len(PADS),2)
            for left,right,back,front,base,top in PADS:
                for i,j in product(range(25),range(9)):
                    pt = photos.frame(*EAST)(left+(right-left)*i/24,back+(front-back)*j/8,0)
                    z = surface(*pt[:2],triangles)
                    self.assertLess(base,z)
                    self.assertGreater(top,z)
                    self.assertLess(top-z,24.)
                self.assertLessEqual(front,216)


if __name__ == '__main__':
    unittest.main()
