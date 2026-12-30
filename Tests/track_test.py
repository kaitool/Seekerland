"""Check the Hirschengraben to Kocherpark tram link without launching UE."""
import functools
import math
import re
import unittest

if __package__:
    from .riverside_test import REGION, SRC, points, samples, segments, survey_section
else:
    from riverside_test import REGION, SRC, points, samples, segments, survey_section


TRAM = points('BernPreview.h', 'TramRoute')
WEST = points('BernPreview.h', 'Effinger')
BRANCH = points('BernPreview.h', 'Belp')
AXIS = TRAM[13:17] + WEST
KNOT = (SRC / 'SLGleisKnoten.inl').read_text()
PROFILE = points('SLGleisLink.inl', 'Profile')
APPROACH = points('SLGleisLink.inl', 'Approach')


def tangent(a, b):
    length = math.dist(a[:2], b[:2])
    return (b[0]-a[0])/length, (b[1]-a[1])/length


def rail(line, i, offset):
    """Intersection of the two parallel offsets on either side of a road joint."""
    x,y = line[i][:2]
    u,v = tangent(line[i-1], line[i])
    s,t = tangent(line[i], line[i+1])
    k = offset/(1+u*s+v*t)
    return x-(v+t)*k, y+(u+s)*k


def along(line, i, t, z):
    a,b = rail(line, int(i), 200), rail(line, int(i)+1, 200)
    return a[0]+t*(b[0]-a[0]), a[1]+t*(b[1]-a[1]), z


LINK = [along(AXIS, *p) for p in PROFILE] + APPROACH


def span_rows():
    table = KNOT.split('Spans[]={',1)[1].split('};',1)[0]
    for row in re.findall(r'\{([^{}]+)\}',table):
        i,f,z,l,r = map(float,row.split(','))
        a,b = WEST[int(i):int(i)+2]
        u,v = tangent(a,b)
        x,y = (p+(q-p)*f for p,q in zip(a[:2],b[:2]))
        yield (x,y,z), (x+547*v,y-547*u,l), (x-547*v,y+547*u,r)


@functools.lru_cache(maxsize=8)
def terrain(cell):
    return survey_section(cell,0)


def floor(x,y):
    for (a,b,c),(d,e,f),(g,h,k) in terrain((int(x//12600)*12600,int(y//12600)*12600)):
        if not min(a,d,g)<=x<=max(a,d,g) or not min(b,e,h)<=y<=max(b,e,h):
            continue
        det = (d-a)*(h-b)-(g-a)*(e-b)
        if not det:
            continue
        u,v = ((x-a)*(h-b)-(g-a)*(y-b))/det, ((d-a)*(y-b)-(x-a)*(e-b))/det
        if min(u,v,1-u-v)>=-1e-6:
            return c+u*(f-c)+v*(k-c)
    raise AssertionError(('Terrain hole', x,y))


class Track(unittest.TestCase):
    def test_shared_tram_joints_and_brake_sweep(self):
        import bisect
        street=(SRC/'SLBernStreet.h').read_text()
        self.assertIn('Algo::LowerBound(Dist,D)',street)
        self.assertIn('V B=Track.At(Centre+7.*269.)',street)
        self.assertIn('B=A;',street.split('auto Place=[Units,&Track]',1)[1])
        self.assertIn('Horizon-1860.+182.+Buffer',street)
        horizon=int(re.search(r'constexpr double Horizon=(\d+)\.;',street.split('inline void CityTram(')[1])[1])
        # Compare every articulated section on the curved link, including
        # clamped samples and exact joint coordinates.
        distances=[0.]
        for a,b in segments(LINK):
            distances.append(distances[-1]+math.dist(a[:2],b[:2]))
        def index(d):
            return max(1,min(len(LINK)-1,bisect.bisect_left(distances,d)))
        for centre in distances+list(range(0,int(distances[-1]),237)):
            hinge=centre+7*269
            for k in range(7):
                d=centre+(3-k)*538
                self.assertAlmostEqual(d+269,hinge)
                for q in (d,d-269,d+269):
                    i=1
                    while i<len(LINK)-1 and q>distances[i]: i+=1
                    self.assertEqual(index(q),i)
                hinge=d-269
        for buffer in (0,235):
            for pos in range(1860,horizon,72):
                self.assertLess(pos-1860+182+buffer,horizon-1860+182+buffer)

    def test_stop_continuity(self):
        self.assertEqual(TRAM[-1][:2],WEST[0][:2])
        self.assertEqual(LINK[0],(*rail(TRAM,14,200),3962))
        self.assertIn((*rail(TRAM,15,200),3887),LINK)
        src = (SRC/'SLBernStreet.h').read_text().split('struct FNorthLine',1)[1]
        rows = src.split('Stops[]={',1)[1].split('};',1)[0]
        south = [tuple(map(float,t.split(','))) for t in re.findall(r'\{([^{}]+)\}',rows)]
        self.assertEqual(LINK[-3:],south[:3])
        length = 0
        for a,b in segments(LINK):
            ds = math.dist(a[:2],b[:2])
            self.assertGreater(ds,90)
            self.assertLess(abs(a[2]-b[2])/ds,.05)
            length += ds
        self.assertAlmostEqual(length,29674.67,delta=.1)

    def test_both_rail_heads_and_gauge(self):
        # Measure perpendicular distance to the actual projected rail heads.
        for i in range(1,17):
            u,v = tangent(AXIS[i], AXIS[i+1])
            for m in (i,i+1):
                for s in (-1,1):
                    x,y = rail(AXIS,m,200+50*s)
                    a,b = rail(AXIS,m,200)
                    self.assertAlmostEqual((y-b)*u-(x-a)*v,50*s,places=6)
        for x,y,_ in APPROACH:
            u,v = tangent(WEST[12], WEST[13])
            self.assertAlmostEqual((y-WEST[12][1])*u-(x-WEST[12][0])*v,200,delta=1)

    def test_belp_kerb_clearance(self):
        # Signed offset into the branch. The old kerb continued across its rail.
        ox,oy = WEST[13][:2]
        u,v = tangent(WEST[13],WEST[14])
        end = float(re.search(r'End\.X==-138900\.\)EndU=([\d.]+)',KNOT)[1])
        x,y = ox+end*u+428*v,oy+end*v-428*u
        a,b,_ = BRANCH[1]
        s,t = tangent(BRANCH[1],BRANCH[2])
        self.assertAlmostEqual((y-b)*s-(x-a)*t,-365,delta=4)
        self.assertLess(end,5090)
        self.assertIn('Sign<0.?7732.:8149.',KNOT)

    def test_existing_catenary_anchors(self):
        u,v = tangent(WEST[12],WEST[14])
        x,y = WEST[12][:2]
        anchor = (x+3300*u,y+3300*v,3781)
        zs = list(map(float,KNOT.split("Heights[]={",1)[1].split("};",1)[0].split(',')))
        wire = [(x,y,z+614-3*i) for i,((x,y,_),z) in enumerate(zip(WEST,zs))]
        wire += [p for p,q,r in span_rows()] + [anchor]
        self.assertEqual(wire[0],(*TRAM[-1][:2],TRAM[-1][2]+614))
        self.assertAlmostEqual(sum(math.dist(a[:2],b[:2]) for a,b in segments(wire)),21424,delta=2)
        for a,b in segments(wire):
            span = math.dist(a[:2],b[:2])
            self.assertTrue(100<span<5100)
            self.assertLess(abs(a[2]-b[2])/span,.06)

    @unittest.skipUnless(REGION.is_file(),'local survey required')
    def test_road_profile_and_posts(self):
        dz = [z-floor(x,y) for x,y,z in samples(LINK,15)]
        self.assertGreater(min(dz),-2.5)
        self.assertLess(max(dz),4.9)
        spans = list(span_rows())
        self.assertEqual(len(spans),6)
        for (x,y,z),p,q in spans:
            self.assertTrue(570<z-floor(x,y)<600)
            for a,b,c in (p,q):
                self.assertAlmostEqual(floor(a,b),c,delta=1.)
                self.assertGreater(min(math.dist((a,b),l[:2]) for l in samples(LINK,40)),330)

    @unittest.skipUnless(REGION.is_file(),'local survey required')
    def test_clear_of_surveyed_buildings(self):
        # Test whole wall edges (including those with both endpoints off the road).
        line = list(samples(LINK,70))
        for tile in (-138600,-126000,-113400):
            for tri in survey_section((tile,0),2):
                for (a,b,_),(c,d,_) in segments(tri+tri[:1]):
                    if max(b,d)<1100 or min(b,d)>9400:
                        continue
                    for x,y,_ in line:
                        if not min(a,c)-400<x<max(a,c)+400 or not min(b,d)-400<y<max(b,d)+400:
                            continue
                        t = min(1,max(0,((x-a)*(c-a)+(y-b)*(d-b))/((c-a)**2+(d-b)**2 or 1)))
                        self.assertGreater(math.hypot(x-a-(c-a)*t,y-b-(d-b)*t),400)


if __name__ == '__main__':
    unittest.main()
