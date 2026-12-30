"""Check the station exit and the two shop walks, using the survey if available."""
import math
import re
import unittest

if __package__:
    from . import station_walk_test as route, station_shell_test as shell
else:
    import station_walk_test as route, station_shell_test as shell

w=route.w
bern=w.bern
street=route.station.STREET
passage=(bern.SRC/'SLWerdt.inl').read_text()
grocery=(bern.SRC/'SLSpital34.inl').read_text()


def hall(p):
    return route.local(p,(-92110,-21346),(5659,-1393))


def walder(p):
    return route.local(p,(-77444,-20667),(-669,-2772))


def shop(p):
    return route.local(p,(-75724,-16144),(1015,-239))


def south(p):
    return route.local(p,(-76553,-15949),(-941,-4084))


def followed(i):
    return route.follow(i,6,48 if i==19 else 90)


class Passage(unittest.TestCase):
    def test_shared_path_and_doors_both_ways(self):
        self.assertIn('Points.Append(PassageSouth,Count)',w.guide)
        self.assertIn('Route==EWalkPath::Walder && Up)ArrivalRadius=48.',w.guide)
        self.assertEqual(w.path(16)[-11:],w.path(18)[4:15])
        self.assertIn('const bool Exact=LocalStart || Stop.bShopFloor',w.field)
        self.assertIn('if(Exact || Stop.bStationFloor)',w.field)
        self.assertIn('Block(6610,-5456,54,494,54,55)',street)
        self.assertIn('Block(X,Centre,260.5,12,232,17.5)',street)
        self.assertIn('for(double L:{10.,599.})',grocery)
        self.assertIn('for(double X:{361.,649.})Block(X,-465,4345,33,38,160)',grocery)
        radius=route.cafe.radius
        for i in (16,17,18,19):
            seen=[]
            for p in followed(i):
                u,d,z=hall(p)
                stage=None
                if 4904<u<10095 and abs(d+5200)<320:
                    self.assertLess(abs(d+5200)+radius,147)
                    stage='stairs' if u>9290 else 'hall'
                u,d,z=south(p)
                if 0<u<4108 and abs(d)<170:
                    self.assertLess(abs(d)+radius+7.4,125)
                    self.assertGreater(4400-z,2*route.cafe.half_height+15)
                    stage='gallery'
                u,d,z=walder(p)
                if -170<d<116 and 1000<u<1550:
                    self.assertLess(abs(u-1320)+radius,95)
                    self.assertGreater(d-radius,-215)
                    stage='walder'
                u,d,z=shop(p)
                if -1150<d<50 and 0<u<1000:
                    self.assertLess(abs(u-505)+radius,90)
                    stage='store'
                if stage and (not seen or seen[-1]!=stage):
                    seen.append(stage)
            expected=['hall','stairs','gallery'] if i<18 else ['walder','gallery','store']
            self.assertEqual(seen,expected[::-1] if i%2 else expected)
            if i==19:
                self.assertLess(walder(p)[1],-77)

    def test_camera_clears_south_ceiling_and_stays_off_the_storey_above(self):
        camera=route.station.RUNNER.split('double Passage=0.;',1)[1].split('Arm->SocketOffset.Y',1)[0]
        self.assertIn('Corridor(-76553,-15949,-941,-4084,155.)',camera)
        self.assertIn('!bCloseView && !bInRiver',camera)
        self.assertIn('1.-FMath::SmoothStep(4210.,4400.,PawnBase.Z)',camera)
        arm=float(re.search(r'Min\(([\d.]+),StairLength\)',camera)[1])
        self.assertIn('V(4108,154,4404)',passage)
        self.assertLess(2*route.cafe.half_height+3+arm*math.sin(math.radians(10)),4400-4196)
        for i in (16,17,18,19):
            for p in w.path(i):
                u,d,z=south(p)
                if 0<u<4108 and abs(d)<155:
                    self.assertTrue(4020<=z<=4210)


@unittest.skipUnless(bern.REGION.is_file(),'local Bern region not installed')
class Survey(unittest.TestCase):
    def test_surface_on_both_streets_and_in_the_court(self):
        floor=bern.Survey()
        floor.grid=bern.terrain()
        # Finish the stair, traverse Neuengasse, both galleries and the dogleg.
        for a,b in bern.segments(w.path(16)[3:]+w.path(18)[15:16]):
            for x,y,z in bern.samples([a,b],7):
                h,n=floor.floor(x,y)
                self.assertGreater(n,.92)
                self.assertLess(abs(h-z),9,(x,y,h,z))
        for u in range(464,547,2):
            x,y,_=w.from_axis((-75724,-16144),(1015,-239),(u,56,4176))
            self.assertLess(abs(floor.floor(x,y)[0]-4176),20)

    def test_wall_openings_cover_the_player(self):
        # Classify the original walls, then clip only their real door cutouts.
        self.assertIn('Edge==0?D+5510.:Edge==1?-4890.-D:Edge==2?Q.Z-3650.:3940.-Q.Z',route.station.PREVIEW)
        self.assertIn('S==1?30.:1010.,RightU=S==1?2810.:1540.',passage)
        self.assertIn('Q.Z-4150.:Edge==1?4570.-Q.Z',grocery)
        raw=[0,0,0]
        legs=set(bern.segments(w.path(16)))|set(bern.segments(w.path(18)))
        for cell in ((-100800,-37800),(-88200,-37800),(-88200,-25200),(-75600,-25200)):
            for section in (1,2):
                for tri in bern.survey_section(cell,section):
                    x,y,z=zip(*tri)
                    if min(z)>4400 or max(z)<3654:continue
                    for a,b in legs:
                        if (max(x)<min(a[0],b[0])-40 or min(x)>max(a[0],b[0])+40 or
                            max(y)<min(a[1],b[1])-40 or min(y)>max(a[1],b[1])+40):continue
                        if not shell.crossing(tri,a,b):continue
                        self.assertEqual(section,2)
                        if cell==(-100800,-37800):
                            self.assertTrue(any(all(lo<=hall(p)[0]<=hi for p in tri)
                                                for lo,hi in ((4914,4931),(5809,5829))))
                            planes=[lambda p:hall(p)[1]+5510,lambda p:-4890-hall(p)[1],
                                    lambda p:p[2]-3650,lambda p:3940-p[2]]
                            raw[0]+=1
                        elif all(abs(walder(p)[1])<=4 for p in tri):
                            planes=[lambda p:walder(p)[0]-1010,lambda p:1540-walder(p)[0],
                                    lambda p:p[2]-4090,lambda p:4410-p[2]]
                            raw[1]+=1
                        else:
                            self.assertTrue(all(-75947<=p[0]<=-74709 and abs(p[1]+16144+(p[0]+75724)*239/1015)<1 for p in tri))
                            planes=[lambda p:p[2]-4150,lambda p:4570-p[2]]
                            raw[2]+=1
                        for poly in shell.difference(tri,planes):
                            self.assertFalse(shell.crossing(poly,a,b))
        self.assertEqual(raw,[2,1,2])


if __name__=='__main__':
    unittest.main()
