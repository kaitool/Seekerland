"""Run python3 -B Tests/bus_test.py to verify the two-stop shuttle geometry."""
import math
from pathlib import Path
import re
import unittest

SRC = Path(__file__).resolve().parents[1] / "Source" / "Seekerland"
BUS = (SRC / "SLBus.inl").read_text(encoding="utf-8")
GRID = (SRC / "BernPreview.h").read_text(encoding="utf-8")


def points(source, key):
    section = source.split(key, 1)[1].split("};", 1)[0]
    return [tuple(map(float, row)) for row in
            re.findall(r"\{(-?\d+),(-?\d+),(-?[\d.]+)\}", section)]


PATH = points(BUS, "const V Route[]={")
AXIS = points(GRID, "MonbijouTram[]={")
LENGTH = sum(math.dist(a[:2], b[:2]) for a, b in zip(PATH[1:-2], PATH[2:-1]))


class Bus(unittest.TestCase):
    def test_lane_and_grade(self):
        self.assertTrue(42480 < LENGTH < 42520)
        # Both bogies and the boarding tangent stay on the survey at each end.
        for a, b in ((PATH[0], PATH[1]), (PATH[-1], PATH[-2])):
            self.assertGreater(math.dist(a[:2], b[:2]), 600)
        for a, b in zip(PATH, PATH[1:]):
            self.assertGreater(a[1], b[1])
            self.assertLess(abs(b[2]-a[2])/math.dist(a[:2], b[:2]), .075)
            for i in range(16):
                x, y = [l+(r-l)*i/16 for l, r in zip(a, b)][:2]
                p, q = next((p, q) for p, q in zip(AXIS, AXIS[1:]) if p[1] <= y <= q[1])
                k = (q[0]-p[0])/(q[1]-p[1])
                east = (x-p[0]-k*(y-p[1]))/math.hypot(1, k)
                self.assertAlmostEqual(east, 195., delta=1.)
                self.assertLess(east+124, 334)  # painted platform kerb
        self.assertIn("D-334.", BUS)
        self.assertIn("D+334.", BUS)

    def test_door_aprons(self):
        # Existing MonbijouStop frames, also used by the ticket buyer paths.
        stops = [(PATH[1], -116227, 109000, .178, 2996., .046, 1000),
                 (PATH[-2], -121620.9, 67850, .122, 2056., -.005, 0)]
        for (x, y, z), x0, y0, k, base, rise, offset in stops:
            unit = math.hypot(k, 1)
            along = ((x-x0)*k+y-y0)/unit-offset
            east = (x-x0-(y-y0)*k)/unit
            self.assertAlmostEqual(along+63.5, 91.5, delta=1.)
            self.assertAlmostEqual(east, 195., delta=1.)
            self.assertAlmostEqual(z, base+(y-y0)*rise, delta=.2)
            # 35 cm capsule on first exit, between 334 cm kerb and 544 cm bench.
            landing = east+240.
            self.assertTrue(334.+35. < landing < 544.-35.)
            self.assertGreater(min(abs(along+63.5-u) for u in (-52., 244.)), 130.)
        for token in ("Gate.TramLeaf(K,-1.)", "Service->Leaf[K]=Leaf",
                      "TramLines(W).Run[2]=Service", "Service->Bus=true",
                      "Service->Step(D,Wait,Direction,false,Dt)", "Line.Boards[K]",
                      "Oxblood,X-23,X+23,81,21,83,89", "-184.,-94.,184.",
                      "Signs.Towards(*Service,Direction>0.?1:0)"):
            self.assertIn(token, BUS)

    def test_board_from_the_actual_front_of_the_door(self):
        ride = (SRC/'SLTramRide.inl').read_text(encoding='utf-8')
        traffic = (SRC/'SLRide.inl').read_text(encoding='utf-8')
        x, y, _ = PATH[1]
        nx, ny, _ = PATH[0]
        axis = math.hypot(nx-x, ny-y)
        u, v = (nx-x)/axis, (ny-y)/axis
        # Regression at Wander. The old >202 cm gate rejected a character
        # standing flush with the stopped vehicle (124 cm hull + 35 cm radius).
        dx, dy = -115690.04-x, 109997.15-y
        across, along = dx*v-dy*u, dx*u+dy*v-63.5
        self.assertAlmostEqual(across, 159., delta=.1)
        self.assertLess(abs(along), 16.)
        body, pad = map(float, re.search(
            r'HullEdge=([\d.]+)\+P->GetCapsuleComponent\(\)->GetScaledCapsuleRadius\(\)-([\d.]+)',ride).groups())
        near = body+35.-pad
        far, radius = map(float, re.search(
            r'Across>=HullEdge && Across<=([\d.]+) && Distance<=([\d.]+)', ride).groups())
        def eligible(side, offset):
            return near <= side <= far and math.hypot(side-265., offset) <= radius
        self.assertTrue(eligible(across, along))
        for side in (240.,292.,364.,435.):
            self.assertTrue(eligible(side,0.))
        for side, offset in ((-265.,0.), (124.,0.), (265.,538.), (610.,0.)):
            self.assertFalse(eligible(side,offset))
        self.assertIn('DoorCrossing(Fleet,Foot,Ground,Radius,Half,Car)',ride)
        self.assertIn('if(OpenVehicle && T.Unit.Get()==OpenVehicle)continue;',traffic)
        self.assertIn('if(PedestrianCrossing(S,From,To,Radius,Half))return true;',traffic)
        self.assertIn('if(Rank>=Best)continue;',ride)
        self.assertIn('if(!Car || !Run->AtDoor())return false;',ride)
        self.assertIn('P->BeginCabinRide()',ride)
        self.assertIn('PlaySeat(60,false)',ride)
        self.assertIn('PlaySeat(61,false)',ride)
        self.assertNotIn('LoadObject<UAnimSequence>',ride)

    def test_retry_before_doors_close(self):
        ride = (SRC/'SLTramRide.inl').read_text(encoding='utf-8')
        interval, = map(float, re.search(r'J.NextProbe=W->GetTimeSeconds\(\)\+([\d.]+);',ride).groups())
        self.assertIn('if(Queued!=Use)',ride)
        self.assertIn('if(Open && J.Queue==Ticket)',ride)
        self.assertLess(ride.index('J.Queue=Ticket;'),ride.index('Enter(J,W,P,PC,Choice'))
        for fps in (15, 30, 60, 90, 144):
            for cancel in (True,False):
                queued, retry, probes, entered = False, 0., 0, False
                for k in range(6*fps):
                    t = k/fps
                    use = (k==0 or (cancel and k==fps))
                    queued = queued != use
                    if queued and .57<t<5.15 and t>=retry:
                        probes += 1
                        if t>=1.6:
                            entered=True
                            break
                        retry=t+interval
                self.assertEqual(entered, not cancel)
                self.assertLessEqual(probes, 7)

    def test_stop_request_and_bounded_door_hold(self):
        service=(SRC/'SLTramService.inl').read_text()
        ride=(SRC/'SLTramRide.inl').read_text()
        for line in (BUS,(SRC/'SLBernStreet.h').read_text()):
            self.assertIn('Service->TickDwell(Wait,Dt)',line)
            self.assertIn('Wait>0. || Service->Open>.001',line)
        self.assertIn('J.Request && J.ExitStop!=Target',ride)
        self.assertIn('Run.AtDoor() && J.ExitStop==Run.Here',ride)
        self.assertIn('ExitBlocked && Requested && AtDoor()',service)
        self.assertIn('if(Here==INDEX_NONE){ExtraDwell=0.;ExitBlocked=false;}',service)
        cut,limit=map(float,re.search(r'Left<=([\d.]+) && ExtraDwell<([\d.]+)',service).groups())
        self.assertEqual(limit,3.)
        for fps in (10,15,24,30,60,90,144):
            dt=1./fps
            for dwell in (6.,9.,12.):
                for clears in (0.,dwell+1.,float('inf')):
                    remaining,extra,door,retry=dwell,0.,0.,0.
                    exited=False
                    for frame in range(int((dwell+5)*fps)):
                        now=frame*dt
                        door=max(0.,min(1.,door+(1. if remaining>.8 else -1.)*dt*1.7))
                        if remaining<=0. and door<=.001:
                            break
                        ready=remaining>.85 and door>.96
                        if ready and not exited and now>=retry:
                            exited=now>=clears
                            retry=now+.22
                        delay=min(dt,limit-extra) if ready and not exited and remaining<=cut else 0.
                        extra+=delay
                        remaining=max(0.,remaining-(dt-delay))
                    self.assertLessEqual(door,.001)
                    self.assertLessEqual(abs(now-dwell-extra),dt+.0001)
                    self.assertEqual(exited,math.isfinite(clears))
                    if clears==0.:self.assertEqual(extra,0.)
                    elif exited:self.assertTrue(0.<extra<limit)
                    else:self.assertAlmostEqual(extra,limit)

    def test_oblique_exits_and_unobstructed_furniture(self):
        ride=(SRC/'SLTramRide.inl').read_text()
        lateral,depth=re.search(r'for\(double Shift:\{([^}]+)\}\)for\(double Offset:\{([^}]+)\}',ride).groups()
        steps=[(91.5+float(ds),195.+float(d)) for ds in lateral.split(',') for d in depth.split(',')]
        self.assertEqual(len(steps),12)
        self.assertIn('DoorCrossing(Fleet,Door,Ground,Radius,Half)',ride)
        # The first two landings at each angle are before the bench.
        for u,d in steps:
            if d>500:continue
            for x,y,w,h in ((-488,564,19,19),(-860,590,31,23),(130,570,123,26),
                             (-130,570,123,26),(0,610,428,6),(-890,590,36,18)):
                self.assertGreater(math.hypot(max(0,abs(u-x)-w),max(0,abs(d-y)-h)),35)

    def test_shuttle_and_braking(self):
        cap, braking = map(float, re.search(
            r"Goal=FMath::Min\(([\d.]+),FMath::Sqrt\(2\.\*([\d.]+)\*Free", BUS).groups())
        decel, accel = map(float, re.search(r"Goal<Speed\?([\d.]+):([\d.]+)\)", BUS).groups())
        self.assertIn("Service->Open>.001", BUS)
        self.assertIn("SL.TramPassenger", BUS)
        self.assertIn("SLLanes::ParkedAhead", BUS)
        for dt in (.12, 1/30, 1/90):
            for sign in (1, -1):
                stop = LENGTH if sign > 0 else 0.
                for obstruction in (None, 14860.):
                    d, speed, elapsed = LENGTH-stop, 0., 0.
                    target = stop if obstruction is None else obstruction
                    while abs(d-target) >= .5 and elapsed < 75:
                        free = abs(target-d)
                        goal = min(cap, math.sqrt(2*braking*free))
                        speed += max(-decel*dt, min(accel*dt, goal-speed))
                        d += sign*min(free, speed*dt)
                        self.assertGreaterEqual((target-d)*sign, -.001)
                        elapsed += dt
                    self.assertAlmostEqual(d, target, delta=.5)
                    if obstruction is None:
                        self.assertTrue(53 < elapsed < 62)


if __name__ == "__main__":
    unittest.main()
