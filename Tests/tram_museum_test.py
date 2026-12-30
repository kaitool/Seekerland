"""Remise Weissenbühl. Run python3 -B Tests/tram_museum_test.py.

Distances in cm. The tests use the authored blocks and both survey cells.
They check geometric clearance, not Unreal physics or locomotion.
"""
import math
import re
import unittest

if __package__:
    from .riverside_test import REGION, SRC, samples, survey_section
else:
    from riverside_test import REGION, SRC, samples, survey_section

CODE = (SRC / 'SLTramMuseum.inl').read_text(encoding='utf-8')
A, B, LEVEL, X, Y, _ = map(float, re.search(
    r'OriginNE\(([-.\d,]+)\),EndNW\(([-.\d,]+)\)', CODE
).expand(r'\1,\2').split(','))
LENGTH = math.hypot(X-A, Y-B)
E, S = (X-A)/LENGTH, (Y-B)/LENGTH


def local(point):
    x, y, z = point
    return (x-A)*E+(y-B)*S, (y-B)*E-(x-A)*S, z


def clip(triangles, left, right, back, front):
    """Sutherland-Hodgman intersection with the rectangle cut by WellFragments."""
    for polygon in triangles:
        for axis, boundary, sign in ((0,left,1), (0,right,-1), (1,back,1), (1,front,-1)):
            if not polygon:
                break
            out = []
            a = polygon[-1]
            for b in polygon:
                da, db = sign*(a[axis]-boundary), sign*(b[axis]-boundary)
                if da*db < 0:
                    out.append(tuple(u+(v-u)*da/(da-db) for u,v in zip(a,b)))
                if db >= 0:
                    out.append(b)
                a = b
            polygon = out
        if polygon:
            yield polygon


def area(polygons):
    return sum(abs(sum(x*p[i-1][1]-y*p[i-1][0] for i,(x,y,z) in enumerate(p)))/2 for p in polygons)


class Museum(unittest.TestCase):
    def test_loop(self):
        # Trace the entry, both outer aisles, rear exhibit and return. Include
        # visual clearances of the chair, cart, buffers and display plaques.
        solids = [list(map(float,row.split(','))) for row in
                  re.findall(r'Solid\(\w+,([-.\d,]+)\);',CODE)]
        self.assertIn([-23,1701,-3540,34,-164,0],solids)
        self.assertIn([294,1384,34,650,-47,-5],solids)
        obstacles = [row[:4] for row in solids if row[5] > 0]
        obstacles.extend([(50,212,-503,-326),(1395,1481,-3138,-3052)])
        track, nose, length = [[float(v) for v in re.search(name+r'\[\]=\{([^}]+)',CODE)[1].split(',')]
                               for name in ('Track','Nose','Length')]
        self.assertEqual([len(track),len(nose),len(length)],[3,3,3])
        for i,(x,d,n) in enumerate(zip(track,nose,length)):
            w = 110 if i==2 else 119
            obstacles.extend([(x-w,x+w,d-n-2,d+47),(x-125,x-73,d+66,d+106)])
        loop = [(800,890),(840,230),(860,-340),(1448,-360),(1448,-2420),
                (1009,-2420),(1009,-3050),(435,-3050),(435,-2390),
                (224,-2390),(258,-546),(310,-471),(795,-402),(815,313)]
        for x,d in samples(loop,4):
            gap = min(math.hypot(max(l-x,0,x-r),max(b-d,0,d-f)) for l,r,b,f in obstacles)
            self.assertGreater(gap,55,(x,d))

    @unittest.skipUnless(REGION.is_file(),'region.bin unavailable')
    def test_survey(self):
        self.assertIn('X==-151200 && (Y==113400 || Y==126000)',CODE)
        self.assertIn('Gates==3',CODE)
        self.assertEqual(CODE.count('WellFragments(Tri,Kept,'),2)
        self.assertIn('K.X-310.:Edge==1?1368.-K.X:Edge==2?K.Z-4180.:4625.-K.Z',CODE)
        self.assertIn('K.X+10.:Edge==1?1688.-K.X:Edge==2?K.Y+3524.:-72.-K.Y',CODE)
        wall = [[local(p) for p in tri] for tri in survey_section((-151200,126000),2)]
        gate = [[(u,z,d) for u,d,z in t] for t in wall
                if all(-.1<u<1676 and abs(d)<.1 for u,d,z in t)]
        self.assertEqual(len(gate),3)
        self.assertAlmostEqual(area(clip(gate,310,1368,4180,4625)),1058*445,delta=.02)
        terrain = [[local(p) for p in tri] for y in (113400,126000)
                   for tri in survey_section((-151200,y),0)]
        removed = list(clip(terrain,-10,1688,-3524,-72))
        self.assertEqual(len(removed),88)
        self.assertAlmostEqual(area(removed),1698*3452,delta=.02)
        self.assertGreater(max(z for t in removed for _,_,z in t),LEVEL+90)
        for rect,h in [((12,1667,-72,34),0), ((294,1384,34,650),-5),
                       ((-23,10,-3540,0),121), ((1668,1701,-3540,0),121),
                       ((-23,1701,-3540,-3508),121)]:
            rim = clip(terrain,*rect)
            self.assertLess(max(z for t in rim for _,_,z in t),LEVEL+h-1,rect)

    @unittest.skipUnless(REGION.is_file(),'region.bin unavailable')
    def test_forecourt(self):
        triangles = survey_section((-151200,113400),0)
        def check(x,y,z):
            for (a,b,c),(p,q,r),(u,v,w) in triangles:
                den = (p-a)*(v-b)-(q-b)*(u-a)
                if abs(den)<1e-8:
                    continue
                f = ((x-a)*(v-b)-(y-b)*(u-a))/den
                g = ((y-b)*(p-a)-(x-a)*(q-b))/den
                if min(f,g,1-f-g)>=-1e-7:
                    self.assertAlmostEqual(c+f*(r-c)+g*(w-c),z,delta=1.5)
                    return
            self.fail((x,y))
        for i in range(16):
            check(-142709+48*math.cos(i*math.pi/8),124182+48*math.sin(i*math.pi/8),4192.67)
        for path in [[(-143745,124199,4190.87),(-143391,123847,4199)],
                     [(-142761,125171,4192.85),(-142466,124901,4191.51)]]:
            for p in samples(path,8):
                check(*p)
                u,d,_ = local(p)
                self.assertTrue((u<200 or u>1470) and d>120)


if __name__ == '__main__':
    unittest.main()
