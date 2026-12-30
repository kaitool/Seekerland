"""Check the lower station against the Bern survey, in the hall's local cm.

The optional survey checks clip entire triangles against a walking corridor.
They cannot test CharacterMovement, dynamic obstructions or camera response.
"""
import math
import re
import unittest

if __package__:
    from . import riverside_test as bern, welle_access_test as rail
else:
    import riverside_test as bern, welle_access_test as rail


hall = bern.points('SLBahnhofWeg.inl', 'HallRoute')
turn = bern.points('SLBahnhofWeg.inl', 'WestReturn')
height = rail.HALF*2 + 5
step, = rail.numbers(rail.RUNNER, r'MaxStepHeight = (\d+)')
well = [(1820., rail.HIGH, rail.ELEVATION), (1740., rail.station_path()[-2][1], rail.ELEVATION+3.5)]
floor = hall[-1][2]
tunnel = rail.STREET.split('void PassengerTunnel()', 1)[1].split('void Departures()', 1)[0]


def shell_bounds():
    block = rail.PREVIEW.split('auto PortalSpace=',1)[1]
    body = block.split('const FVector H=PortalSpace(Q);', 1)[1].split('continue;', 1)[0]
    left,right,north,south,low,high = rail.numbers(body,
        r'Edge==0\?H.X-([\d.]+):Edge==1\?([\d.]+)-H.X:\s*'
        r'Edge==2\?H.Y\+([\d.]+):Edge==3\?(-[\d.]+)-H.Y:\s*'
        r'Edge==4\?H.Z-([\d.]+):([\d.]+)-H.Z;\s*\},6\)')
    bounds = left,right,-north,south,low,high
    # The broad phase must submit every intersecting triangle to the cutter.
    guard = block.split('WellFragments(',1)[0].split('if(L<',1)[1]
    thresholds = [float(n) for n in re.findall(r'(?:^|[<>])(-?\d+\.?\d*)',guard)]
    if thresholds != [right,left,south,-north,high,low]:
        raise AssertionError(('inconsistent tunnel wall prefilter', thresholds, bounds))
    return bounds


def clip(poly, signed):
    """Keep the part inside a half-space, including vertical wall faces."""
    result = []
    for p,q in zip(poly,poly[1:]+poly[:1]):
        a,b = signed(p),signed(q)
        if a >= 0:
            result.append(p)
        if a*b < 0:
            result.append(tuple(x+(y-x)*a/(a-b) for x,y in zip(p,q)))
    return result


def difference(poly, planes):
    for plane in planes:
        outside = clip(poly, lambda p: -plane(p))
        if len(outside)>=3:
            yield outside
        poly = clip(poly,plane)
        if len(poly)<3:
            break


def crossing(poly, a, b):
    """Sweep the player's width along the leg, sloping up the full stair."""
    length = math.dist(a[:2], b[:2])
    c,s,grade = ((y-x)/length for x,y in zip(a,b))
    local = []
    for p in poly:
        x,y,z = (y-x for x,y in zip(a,p))
        u = c*x+s*y
        local.append((u,c*y-s*x,z-u*grade))
    for plane in (lambda p:p[0],lambda p:length-p[0],
                  lambda p:rail.RADIUS+p[1],lambda p:rail.RADIUS-p[1],
                  lambda p:p[2]-step,lambda p:height-p[2]):
        local = clip(local,plane)
        if not local:
            return False
    return True


def survey(section):
    # Both the skew stair to tracks 3/4 and the first two cross walls are
    # wholly inside this cell. Apply the existing subgrade cut at its entrance.
    for tri in bern.survey_section((-100800,-37800),section):
        poly = []
        for x,y,z in tri:
            u = .971014*(x+92110)-.239022*(y+21346)
            d = .239022*(x+92110)+.971014*(y+21346)
            if section==0 and -94800<x<-81000 and -30200<y<-11900 and 1080<=u<=5260 and -6360<=d<=-735:
                z=3505.
            poly.append((u,d,z))
        x,y,z = zip(*poly)
        if max(x)<1700 or min(x)>3580 or max(y)<-12100 or min(y)>-6010:
            continue
        if section==0:
            if (min(z)<=3505.1 and max(z)>3700 and 2450<sum(x)/3<3750 and -6680<sum(y)/3<-6080):
                continue
            def skew(p):
                return p[1]-rail.LOW-(2550-p[0])*(rail.HIGH-rail.LOW)/730
            yield from difference(poly, (lambda p:p[0]-1820,lambda p:2550-p[0],
                                         lambda p:150+skew(p),lambda p:150-skew(p)))
            continue
        # Existing doorway from the atrium, independent of the new tunnel cut.
        if section==2 and min(z)<4350 and all(1390<=u<=4936 and -6041<=d<=-6023 and 3718<=h<=5165
                                             for u,d,h in poly):
            continue
        yield poly


def platform_benches():
    angles=rail.values(rail.PREVIEW,'PlatformYaw')[:3]
    seats=bern.points('BernPreview.h','Seats')[59:62]
    assert len(angles)==len(seats)==3
    for anchor,yaw in zip(seats,angles):
        c,s=math.cos(math.radians(yaw)),math.sin(math.radians(yaw))
        yield anchor,(s,-c),(c,s)


class Station(unittest.TestCase):
    def test_platform_benches_and_standing_room(self):
        path=(bern.SRC/'SLBahnhofWeg.inl').read_text()
        self.assertIn('PlatformWaiting();',rail.STREET)
        self.assertIn('Bench(SLRegion::Seats[Seat],1.,V(FaceDir.Y,-FaceDir.X,0))',path)
        self.assertIn('Block(172,121,299,9,135,36)',path)
        self.assertGreater(299-36,2*rail.HALF+rail.PROBE+50)
        self.assertIn('Block(0,0,24,93,24,22)',rail.STREET)
        self.assertIn('Face.Vector()*67.',rail.RUNNER)
        self.assertGreater(67-24,rail.RADIUS)
        for j,(pos,axis,face) in enumerate(platform_benches()):
            self.assertEqual(pos[2],rail.ELEVATION+3.5)
            a,b=rail.ROWS[2*j+2:2*j+4]
            run=math.hypot(964,268)
            def distance(u,d):
                x=pos[0]+115764+axis[0]*u+face[0]*d
                y=pos[1]+21138+axis[1]*u+face[1]*d
                U,D=(964*x-268*y)/run,(268*x+964*y)/run
                self.assertTrue(a[0]<U<b[0])
                m=(b[5]-a[5])/(b[0]-a[0])
                return abs(D-a[5]-m*(U-a[0]))/math.hypot(1,m)
            for u in (-94,0,94,172):
                self.assertAlmostEqual(distance(u,0),155,delta=.01)
                self.assertLess(distance(u,-35),202)  # inside edge paint
            for d in (67,110,155):
                self.assertAlmostEqual(distance(0,d),155-d,delta=.01)
            self.assertGreater(distance(0,67),2*rail.RADIUS)

    @unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
    def test_survey_clears_platform_furniture(self):
        for (x,y,z),axis,face in platform_benches():
            cell=(math.floor(x/12600)*12600,math.floor(y/12600)*12600)
            for section in range(3):
                for tri in bern.survey_section(cell,section):
                    poly=[((a-x)*axis[0]+(b-y)*axis[1],(a-x)*face[0]+(b-y)*face[1],h-z)
                          for a,b,h in tri]
                    # Full footprint including room to stand and pass under the sign.
                    for i,lo,hi in ((0,-100,190),(1,-36,266),(2,0,352)):
                        poly=clip(poly,lambda p:p[i]-lo)
                        poly=clip(poly,lambda p:hi-p[i])
                        if not poly:
                            break
                    self.assertFalse(poly,(cell,section,tri))

    def test_tunnel_and_both_stair_landings(self):
        left,right,north,south,low,high = shell_bounds()
        self.assertIn('int EdgeCount=4',rail.PREVIEW)
        self.assertIn('Edge<EdgeCount',rail.PREVIEW)
        self.assertLess(low,floor)
        self.assertGreater(high,floor+height)
        self.assertTrue(2656<=left<=2670<3530<=right<=3544)
        self.assertTrue(-20748<=north<-9400 and -6700<south<=-6045)
        self.assertEqual(hall[-1][:2], (2550,rail.LOW))
        self.assertEqual(well[0][:2], (rail.U[3],rail.CENTRES[3]))
        self.assertEqual(rail.CENTRES[4],rail.LOW)
        self.assertIn('Box(Slate,2548,2670,Y-150,Y+150,-21,7)',tunnel)
        self.assertIn('2550.-730.*T,Y+(Exit.Upper-Y)*T+D,Z',tunnel)
        count, = rail.numbers(tunnel,r'Steps=I\?(\d+):')
        self.assertLess((rail.ELEVATION-floor)/count,step)
        # Rails are offset along the Y axis, not the normal of this skew flight.
        half = 150*730/math.hypot(730,rail.HIGH-rail.LOW)
        self.assertGreater(half-11-4.5,rail.RADIUS)
        self.assertLess(rail.ELEVATION+3.5-well[0][2],step)

    def test_west_turn_clears_lower_rail_and_keeps_inside_platform(self):
        self.assertEqual(turn[-2],(rail.BOTTOM,rail.MID[4],rail.LEVEL))
        self.assertEqual(turn[-1],(rail.TOP,rail.MID[4],rail.DECK))
        offset,pad = rail.numbers(rail.STAIRS,r'Block\(X-Run,D\+(\d+)\*S,H\+23\.,Run,(\d+)\.,77\.\)')
        stripe, = rail.numbers(rail.STAIRS,r'Strip\(Chalk,(\d+)\*S')
        for u,d,z in rail.samples(turn[:-2],1):
            end_gap = max(0,rail.BOTTOM-u,u-rail.TOP)
            self.assertGreater(math.hypot(end_gap,max(0,abs(d-rail.MID[4]-offset)-pad)),rail.RADIUS)
            middle = rail.MID[4]+(rail.WEST[4]-rail.MID[4])*(-u/5000)
            self.assertLess(abs(d-middle)+rail.RADIUS,stripe)

    @unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
    def test_survey_clears_underpass_and_entire_skew_stair(self):
        left,right,north,south,low,high = shell_bounds()
        planes = (lambda p:p[0]-left,lambda p:right-p[0],lambda p:p[1]-north,
                  lambda p:south-p[1],lambda p:p[2]-low,lambda p:high-p[2])
        legs = list(bern.segments(hall[-3:]+well))
        raw_hits = cut_faces = 0
        for section in (0,1,2):
            for poly in survey(section):
                if section==2:
                    raw_hits+=any(crossing(poly,a,b) for a,b in legs)
                    inside=poly
                    for plane in planes:
                        inside=clip(inside,plane)
                    cut_faces+=len(inside)>=3
                for piece in difference(poly,planes) if section==2 else [poly]:
                    for a,b in legs:
                        self.assertFalse(crossing(piece,a,b),(section,a,b,piece))
        # Two overlapping wall triangles at D=-6724 plus the diagonal at -8943.
        self.assertEqual(raw_hits,3)
        self.assertEqual(cut_faces,11)


if __name__=='__main__':
    unittest.main(verbosity=2)
