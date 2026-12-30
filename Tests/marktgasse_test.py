"""Market street anchors, walking clearances and photo framing. Units are cm."""
import math
import re
import unittest

if __package__:
    from . import walks_test as walk, phototour_test as tour
else:
    import walks_test as walk, phototour_test as tour

bern = walk.bern
code = (bern.SRC/'SLMarktgasse.inl').read_text()
street = (bern.SRC/'SLBernStreet.h').read_text()
line = bern.points('BernPreview.h', 'MarktLine')
north = bern.points('BernPreview.h', 'KaeNord')
south = bern.points('BernPreview.h', 'KaeTor')
rows = code.split('const FSpan Anchors[]=', 1)[1].split('};', 1)[0]
anchors = [tuple(map(float, row.split(','))) for row in re.findall(r'\{([-\d.,]+)\}',rows)]
bases = [tour.vector(row) for row in re.findall(r'V\(([-\d,]+)\)',code.split('const V Foot=')[1].split(';')[0])]
sizes = list(zip(*[map(float, re.search(field+r'=Seiler\?([\d.]+):([\d.]+)',code).groups())
                   for field in ('Long','Wide')]))
market = [i for i, stop in enumerate(walk.starts) if stop[-1]=='Markt']


def near(x,y,path):
    """Signed lateral projection onto the closest segment of a track."""
    best = (math.inf, 0.)
    for (u,v,_),(a,b,_) in bern.segments(path):
        dx,dy=a-u,b-v
        t=max(0.,min(1.,((x-u)*dx+(y-v)*dy)/(dx*dx+dy*dy)))
        best=min(best,(math.hypot(x-u-t*dx,y-v-t*dy), ((y-v)*dx-(x-u)*dy)/math.hypot(dx,dy)))
    return best


def wall_at(polys,x,y,z):
    """Intersect a horizontal line at the actual bolt height, not a roof projection."""
    for a,b,c in polys:
        if not min(a[0],b[0],c[0])<=x<=max(a[0],b[0],c[0]):
            continue
        u,v,w=[k-j for k,j in zip(b,a)]
        g,h,i=[k-j for k,j in zip(c,a)]
        d=u*i-w*g
        if abs(d)<1.e-5:
            continue
        s=((x-a[0])*i-(z-a[2])*g)/d
        r=((z-a[2])*u-(x-a[0])*w)/d
        if min(s,r,1-s-r)>=-1.e-6:
            yield a[1]+s*v+r*h-y


class Markt(unittest.TestCase):
    def test_photos_include_the_feet_and_finials(self):
        self.assertEqual(len(bases),2)
        self.assertEqual(len(sizes),2)
        for i,(name,top) in enumerate((('Seilerbrunnen',496),('Schuetzenbrunnen',543))):
            x,y,z=bases[i]
            self.assertTrue(tour.in_frame(name,(x,y,z+top)))
            for sign in (-1,1):
                self.assertTrue(tour.in_frame(name,(x+sign*(sizes[i][0]+17),y,z+12)))
            self.assertLess(math.dist(tour.views[name][0][:2],walk.starts[market[i]][0][:2]),1.)
        self.assertIn('Detail?3750.f:16500.f',street)
        self.assertNotIn('Block(',code.split('// Keep small-scale')[1])

    def test_basins_are_between_existing_metre_gauge_tracks(self):
        for i,((x,y,z),(length,width)) in enumerate(zip(bases,sizes)):
            direction=(1000,279 if i==0 else 61)
            for sign in (-1,1):
                for k in range(-10,11):
                    side=width+17.-max(0.,abs(k*length/10)-length+27.)*36./44.
                    a,b,_=walk.from_axis((x,y),direction,(k*length/10,sign*side,z))
                    # The inner rail is 50 cm from its track axis, plus 8 cm for the groove.
                    free=min(near(a,b,north)[0],near(a,b,south)[0]) if i==0 else 200-abs(near(a,b,line)[1])
                    self.assertGreater(free,58.,(i,sign,k,free))

    def test_walk_avoids_tracks_and_all_bollards(self):
        self.assertEqual(len(market),2)
        self.assertIn('Points.Append(MarktTurns)',walk.guide)
        route=walk.path(market[0])
        self.assertEqual(route,walk.path(market[1])[::-1])
        for x,y,z in bern.samples(route,10):
            free=near(x,y,south)[0] if x<-56000 else near(x,y,line)[1]-200.
            self.assertGreater(free,50+8+35,(x,y))
            for (xx,yy,_),(length,width) in zip(bases,sizes):
                self.assertGreater(math.hypot(x-xx,y-yy),length+78+9+35)

    def test_wire_suspension_and_walk_headroom(self):
        self.assertEqual(len(anchors),11)
        self.assertIn('200./FMath::Abs(Bolt.Y-Mid.Y)',code)
        self.assertIn('Prev.Z+579.',code)
        for x,y,z,n,s in anchors:
            self.assertTrue(n+200<y<s-200)
            if x>=-56000:
                self.assertLess(near(x,y,line)[0],1.)
        for x,y,z in bern.samples(walk.path(market[0]),20):
            a,b=next((a,b) for a,b in bern.segments(anchors) if a[0]<=x<=b[0])
            underside=a[2]+579+(x-a[0])*(b[2]-a[2])/(b[0]-a[0])
            self.assertGreater(underside-z,540)


@unittest.skipUnless(bern.REGION.is_file(),'local survey')
class MarktSurvey(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.ground=bern.Survey()
        cls.ground.grid=bern.terrain()
        cls.walls=[poly for x in (-63000,-50400,-37800) for y in (-25200,-12600)
                   for poly in bern.survey_section((x,y),2)]

    def test_all_hangers_reach_first_wall(self):
        for x,y,z,n,s in anchors:
            hits=list(wall_at(self.walls,x,y,z+736))
            self.assertLess(abs(max(v for v in hits if v<0)+y-n),1.)
            self.assertLess(abs(min(v for v in hits if v>0)+y-s),1.)

    def test_guide_on_real_ground_and_clear_of_facades(self):
        route=walk.path(market[0])
        for x,y,z in bern.samples(route,20):
            for offset in (-35,0,35):
                h,nz=self.ground.floor(x,y+offset)
                self.assertLess(abs(h-z),30.,(x,y,h,z))
                self.assertGreater(nz,.87)
        for x,y,z in bern.samples(route,120):
            gap=min((abs(d) for d in wall_at(self.walls,x,y,z+105)),default=math.inf)
            self.assertGreater(gap,100.,(x,y,gap))

    def test_steps_reach_the_ground_under_both_basins(self):
        for i,((x,y,z),(length,width)) in enumerate(zip(bases,sizes)):
            for u in range(-4,5):
                for s in (-1,1):
                    a,b,_=walk.from_axis((x,y),(1000,279 if i==0 else 61),(u*(length+17.)/4,s*width,z))
                    h,nz=self.ground.floor(a,b)
                    self.assertLess(z-19,h)
                    self.assertLess(h,z+12)
                    self.assertGreater(nz,.87)


if __name__=='__main__':
    unittest.main()
