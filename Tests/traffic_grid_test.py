"""Compare parked-vehicle selection and continuous crossing prediction with reference scans."""
from collections import defaultdict
from math import dist, floor
from pathlib import Path
from random import Random
import unittest


SRC = Path(__file__).resolve().parents[1] / 'Source/Seekerland'
RIDE = (SRC / 'SLRide.inl').read_text()
DISTRICT = (SRC / 'SLStreetRoutes.inl').read_text()
FIELD = (SRC / 'SLField.cpp').read_text()


def cell(p):
    return tuple(floor(q / 5400) for q in p)


def crossing(x, y, z, dx, dy, width=80, nose=93):
    """Displacement over 380 ms in the vehicle's local frame."""
    if x*x+y*y > 2100**2 or z+159 <= 0 or z-82 >= 156:
        return None
    lo, hi = 0., 1.
    if abs(dy) < .001:
        if abs(y) > width:
            return None
    else:
        a, b = sorted(((-width-y)/dy, (width-y)/dy))
        lo, hi = max(lo, a), min(hi, b)
        if hi < lo:
            return None
    back, front = sorted((x+lo*dx, x+hi*dx))
    return max(0., back-nose-125.) if front > 0 else None


class TrafficGrid(unittest.TestCase):
    def test_invalidation_and_tie_order(self):
        self.assertIn('FMath::FloorToInt(At.X/5400.)', RIDE)
        self.assertIn('FMath::Square(700.)', RIDE)
        self.assertIn('DoorCandidates.Sort()', RIDE)
        self.assertIn('for(int I:S.Candidates(Here))', RIDE)
        self.assertIn('Fleet.ParkedNear(P,', RIDE)
        for change in ('Pool=Session(A->GetWorld());', 'S.Active=S.Nearby;',
                       'S.Active=INDEX_NONE; S.Speed', 'S.Pilot.Reset();\n    S.Active=INDEX_NONE;'):
            self.assertIn('ParkingDirty=true;', RIDE.split(change, 1)[1][:160])

    def test_neighbours_against_exhaustive_search(self):
        rng = Random(432)
        positions = [(rng.randrange(-24000, 24000), rng.randrange(-24000, 24000)) for _ in range(142)]
        positions[34:38] = [(5400, 0), (5400, 0), (-5400, 0), (-10800, -5400)]
        moving = set(range(34))
        for active in (None, 34, None, 7, None):
            if active is not None:
                moving.discard(active)
                positions[active] = (11800, 4123)
            parked = defaultdict(list)
            for i, point in enumerate(positions):
                if i != active and i not in moving:
                    parked[cell(point)].append(i)
            for q in (-10801, -10800, -5401, -5400, -1, 0, 1, 5399, 5400, 10800):
                for origin in ((q, 0), (q, -5400), (0, q), (q, -q)):
                    x, y = cell(origin)
                    near = [i for u in range(x-1, x+2) for v in range(y-1, y+2)
                            for i in parked[u, v]]
                    self.assertEqual(sorted(i for i in near if dist(positions[i], origin) <= 4400),
                                     [i for i, p in enumerate(positions) if i != active
                                      and i not in moving and dist(p, origin) <= 4400])
                    # Treat every parked vehicle as unready, the largest possible candidate set.
                    cached = sorted([i for i in near if dist(positions[i], origin) <= 5400] +
                                    (list(moving) if active is None else []))
                    for a, b in ((700, 0), (-700, 0), (0, -700), (420, 560)):
                        at = origin[0]+a, origin[1]+b
                        positions[2] = at
                        self.assertEqual([i for i in cached if dist(positions[i], at) <= 4700],
                                         [i for i, p in enumerate(positions) if i != active
                                          and (active is None or i not in moving) and dist(p, at) <= 4700])

    def test_sprinter_crosses_between_samples(self):
        for y, dy in ((-120, 240), (120, -240)):
            self.assertEqual(crossing(650, y, 0, -120, dy), 332)
            self.assertIsNone(crossing(650, y, 0, 0, -dy))
        self.assertIsNone(crossing(-110, 0, 0, 0, 0))
        self.assertIsNone(crossing(650, 0, -450, 0, 0))
        self.assertIsNone(crossing(650, 0, 430, 0, 0))
        self.assertEqual(crossing(110, 80, 0, 0, 0), 0)

    def test_clearance_never_exceeds_sampled_gap(self):
        rng = Random(250)
        for _ in range(750):
            x, y = rng.uniform(-260, 1600), rng.uniform(-330, 330)
            dx, dy = rng.uniform(-185, 185), rng.uniform(-245, 245)
            for width, nose in ((80, 93), (149, 219)):
                gap = crossing(x, y, 0, dx, dy, width, nose)
                samples = [x+dx*i/80 for i in range(81) if abs(y+dy*i/80) <= width and x+dx*i/80 > 0]
                if samples:
                    self.assertIsNotNone(gap)
                    self.assertLessEqual(gap, max(0., min(samples)-nose-125)+1e-8)

    def test_both_networks_use_shared_prediction(self):
        for source in (FIELD, DISTRICT):
            self.assertIn('YieldToWalkers(Fleet', source)
            self.assertIn('Ride::WalkerInLane(', source)
        for token in ('Ride::WalkerLevel(0.,2.*Half.Z,Q.Z)', '(Ped.Velocity|Across)*.38',
                      'FMath::Min(X+A*DX,X+B*DX)', 'if(A>B)continue;'):
            self.assertIn(token, DISTRICT)

    def test_car_can_brake_but_not_teleport_to_a_stop(self):
        for source in (FIELD,DISTRICT):
            self.assertIn('FMath::Min(Free,FootGap)',source)
            self.assertIn('Speed=FMath::FInterpConstantTo(Speed,Wanted',source)
        self.assertIn('if(Bike || Buffer>0.)Free=FMath::Min(Free,FootGap)',FIELD)
        self.assertIn('!Bike && !Mounted',DISTRICT)
        for speed,brake in ((738.,345.),(807.,370.)):
            for fps in (15,30,60,90,144):
                for start,hit in ((140.,True),(1540.,False)):
                    gap,v = start,speed
                    for _ in range(6*fps):
                        wanted = (2*brake*max(0.,gap-95.))**.5
                        v = min(v,max(v-brake/fps,wanted))
                        gap -= v/fps
                        if v==0. or gap<0.:
                            break
                    self.assertEqual(gap<0.,hit)
                    if hit:
                        self.assertGreater(v,65.)
                    else:
                        self.assertGreater(gap,0.)

    def test_contact_uses_separate_traffic_and_pilot_intervals(self):
        for token in ('T.SampleWait+Dt', '(Delta/Span)', 'T.SampleWait=0.;',
                      'T.Velocity-Motion/Dt', 'Motion-Delta', 'FMath::Square(65.*Span)'):
            self.assertIn(token, RIDE)
        for fps in (30, 60, 90, 120, 165):
            for route_hz in (20, 60, 90):
                dt = 1/fps
                for speed in (330, 738, 807):
                    elapsed = wait = 0.
                    for frame in range(1, 2*fps+1):
                        # A delayed timer moves by the time since its previous callback.
                        elapsed += dt
                        span = min(.12, wait+dt)
                        if int(frame*route_hz/fps) == int((frame-1)*route_hz/fps):
                            wait = span
                            continue
                        delta = speed*elapsed
                        for pilot in (-917, 0, 330, 738):
                            motion = pilot*dt
                            self.assertAlmostEqual(delta/span-motion/dt, speed-pilot)
                        wait = elapsed = 0.


if __name__ == '__main__':
    unittest.main()
