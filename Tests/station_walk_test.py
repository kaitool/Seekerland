"""Offline projections for two continuous, bidirectional Bern walks. All units in cm."""
import math
import re
import unittest
from itertools import accumulate

if __package__:
    from . import walks_test as w
else:
    import walks_test as w

station = w.station
cafe = w.cafe
code = (w.bern.SRC/'SLBahnhofWeg.inl').read_text(encoding='utf-8')
hall = w.bern.points('SLBahnhofWeg.inl', 'HallRoute')
west = w.bern.points('SLBahnhofWeg.inl', 'WestReturn')


def local(p, origin, axis):
    dx,dy=p[0]-origin[0],p[1]-origin[1]
    a,b=(v/math.hypot(*axis) for v in axis)
    return a*dx+b*dy,a*dy-b*dx,p[2]


def follow(i, step, arrival=90):
    """Model following the displayed direction, including corner cutting."""
    line=w.path(i)
    lengths=list(accumulate([0]+[math.dist(a,b) for a,b in w.bern.segments(line)]))
    lead=float(re.search(r'Min\(Progress\+([\d.]+),Distance.Last',w.guide)[1])
    pos=line[0]
    for _ in range(math.ceil(lengths[-1]/step)+100):
        yield pos
        if math.dist(pos[:2],line[-1][:2])<arrival and abs(pos[2]-line[-1][2])<45:
            return
        gap,along=w.project(pos,line,lengths)
        if gap>40:
            raise AssertionError(('arrow left corridor',i,pos,gap))
        ahead=min(along+lead,lengths[-1])
        k=next(k for k,s in enumerate(lengths) if s>=ahead)
        t=(ahead-lengths[k-1])/(lengths[k]-lengths[k-1])
        aim=[a+(b-a)*t for a,b in zip(line[k-1],line[k])]
        length=math.dist(pos,aim)
        pos=[a+(b-a)*step/length for a,b in zip(pos,aim)]
    raise AssertionError(('did not arrive',i,pos))


class Connections(unittest.TestCase):
    def test_station_landings_follow_the_walking_surface(self):
        table=w.field.split('static const FStop Stops[]={',1)[1].split('};',1)[0]
        stops={name:(tuple(map(float,xyz.split(','))),float(yaw)) for xyz,yaw,name in re.findall(
            r'\{\{([-\d.,]+)\},([-\d.]+),TEXT\("([^"]+)"\),[\d.]+,true\}',table)}
        line=w.path(12)
        lengths=list(accumulate([0]+[math.dist(a,b) for a,b in w.bern.segments(line)]))
        for place,z in (('Hauptunterführung',3654),('Perron 3/4',station.ELEVATION+3.5)):
            start,yaw=stops[place]
            self.assertEqual(start[2],z)
            forward=math.radians(yaw)
            # Include the first two metres in the indicated direction.
            for step in range(0,201,10):
                p=(start[0]+step*math.cos(forward),start[1]+step*math.sin(forward),z)
                self.assertLess(w.project(p,line,lengths)[0],.1,place)

    def test_both_doorways_via_pavement(self):
        expected=cafe.route(cafe.doors[0][0])[:3]+cafe.route(cafe.doors[1][0])[2::-1]
        for p,uv in zip(w.path(14),expected):
            self.assertLess(math.dist(p[:2],cafe.world(*uv)),.02)
        for i in (14,15):
            doors=[]
            for point in follow(i,5):
                x,y,_=cafe.local(*point)
                if abs(y-8)<cafe.radius:
                    door,width,z=min(cafe.doors,key=lambda row:abs(row[0]-x))
                    self.assertLess(abs(x-door)+cafe.radius+16,width*cafe.fraction)
                    if not doors or doors[-1]!=door:
                        doors.append(door)
                if abs(x-cafe.split)<cafe.radius+18:
                    self.assertGreater(y,180)
            self.assertEqual(doors,[d[0] for d in cafe.doors][::1 if i==14 else -1])

    def test_hall_and_two_stair_axes(self):
        self.assertIn('SLBernStreet::FBuilder::StationPath(Points)',w.guide)
        self.assertIn('HallDirections();',station.STREET)
        self.assertIn('Flight(3060.,3370.,-2495.,1.,false)',station.STREET)
        self.assertEqual(hall[1:3],[(3215,-1550,4097),(3215,-2495,3654)])
        self.assertEqual(hall[-1],(2550,station.LOW,3654))
        self.assertIn('Hall(1820,Cut.Upper,Cut.Elevation)',code)
        self.assertIn('V(5659,-1393,0)',code)
        self.assertIn('V(964,-268,0)',code)
        self.assertIn('Rows[J][5]',code)
        self.assertIn('J=8;J>=0;--J',code)
        self.assertIn('West(21000,Rows[9][5]+Offset/3.,Floor)',code)
        self.assertIn('Hall(-500,-9280+Offset,Floor)',code)
        self.assertEqual(station.numbers(code,r'Offset=([\d.]+);'),(station.OFFSET,))
        self.assertEqual(west[0],(0,station.MID[4],station.LEVEL))
        self.assertEqual(west[-2:],[(station.BOTTOM,station.MID[4],station.LEVEL),
                                   (station.TOP,station.MID[4],station.DECK)])
        self.assertEqual(west[2][1]-station.MID[4],station.LANE)

    def test_guide_clears_hall_underpass_and_stair_return(self):
        # Capsule and actual pillars, meeting point, stairs, and platform handrails.
        radius=station.RADIUS
        meet=station.numbers(station.STREET,r'Block\((3800),(-3100),29,(\d+),(\d+),22\)')
        posts=[(3810,-1350-850*k,24,24) for k in range(6)]
        for i in (12,13):
            sections=set()
            for point in follow(i,12):
                x,y,z=local(point,(-92110,-21346),(5659,-1393))
                if abs(y+109)<40 and x>2000:
                    sections.add('portal')
                    half=math.hypot(5659,1393)/2
                    self.assertTrue(133+radius < x-half < 600-radius)
                if -2495<y<-1550 and x>2400:
                    sections.add('front')
                    self.assertTrue(3060+radius+5<x<3370-radius-5)
                if -6000<y<-2550 and z<3800:
                    sections.add('hall')
                    for block in [meet,*posts,(3170,-4328,472,478)]:
                        self.assertGreater(cafe.rectangle_gap(x,y,block),radius,(x,y,block))
                    self.assertLess(x+radius,4450)
                if -11800<y<-6030 and z<3700:
                    sections.add('tunnel')
                    self.assertTrue(2760+radius<x<3530-radius)
                if 1820<x<2550 and y<-11000:
                    sections.add('east')
                    axis=station.LOW+(station.HIGH-station.LOW)*(2550-x)/730
                    self.assertLess(abs(y-axis)+math.sqrt(2)*(radius+5),150)
                u,d,h=local(point,(-115764,-21138),(964,-268))
                if -2078<=u<=-710 and abs(d-station.MID[4])<350:
                    side=abs(d-station.MID[4])
                    if side<132:
                        sections.add('west')
                        self.assertLess(side+radius,132)
                    else:
                        sections.add('bypass')
                        self.assertGreater(side-radius,138)
                        self.assertLess(side+radius,286)
            self.assertEqual(sections,{'portal','front','hall','tunnel','east','west','bypass'})

    def test_camera_below_signs_and_platforms(self):
        runner=station.RUNNER
        limit,=station.numbers(runner,r'Min\(([\d.]+),ArcadeLength\),Underpass')
        self.assertIn('1.-FMath::SmoothStep(3780.,4050.,PawnBase.Z)',runner)
        self.assertLess(4050,min(row[2] for row in station.rows(station.PREVIEW,'PerronCuts[]=')))
        self.assertIn('Underpass=Lane*Tunnel*',runner)
        # The collision box covers the printed faces as well as the panel.
        x,y,z,dx,dy,dz=station.numbers(station.STREET,
            r'Block\((2917.5),Y\+([\d.]+),([\d.]+),([\d.]+),([\d.]+),([\d.]+)\)')
        self.assertEqual((x-dx,x+dx,z-dz,z+dz),(2690,3145,239,284))
        self.assertTrue(y-dy<=235 and y+dy>=264)
        self.assertGreater(z-dz-7,2*station.HALF+5)
        # Standing capsule, normal downward pitch and a 3 cm floor gap.
        self.assertLess(2*station.HALF+3+limit*math.sin(math.radians(14)),z-dz-7)


if __name__=='__main__':
    unittest.main()
