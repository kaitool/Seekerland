"""Traffic decisions in centimetres and seconds, plus scheduling bounds."""
from pathlib import Path
import math
import random
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'Source/Seekerland'
SAFETY = (SRC/'SLStreetSafety.inl').read_text()
LIFE = (SRC/'SLTownLife.inl').read_text()
AI = (SRC/'SLStreetEncounter.inl').read_text()
RIDE = (SRC/'SLRide.inl').read_text()
ROLL = (SRC/'SLChaosRide.inl').read_text()


def number(text, pattern):
    return float(re.search(pattern, text)[1])


def predict(x, y, vx=0., vy=0., speed=1000., rise=0., z=0., drift=0., length=210., width=95.):
    """Walker coordinates and velocity in the horizontal direction of travel."""
    c, s = abs(math.cos(drift)), abs(math.sin(drift))
    nose = c*length+s*width+number(SAFETY, r'Half.Y\+([0-9.]+),S\*Half.X')
    radius = s*length+c*width+number(SAFETY, r'C\*Half.Y\+([0-9.]+)')
    closing = speed-vx
    front = x-nose
    if front < 0. or closing < number(SAFETY, r'Closing<([0-9.]+)'):
        return None
    time = front / closing
    if time > number(SAFETY, r'Front>Closing\*([0-9.]+)') or abs(y+vy*time) > radius:
        return None
    if abs(z-rise*time) > number(SAFETY, r'Rise\*Danger.Time\)>([0-9.]+)'):
        return None
    return time, max(0., radius+31.-abs(y)) if abs(y) < radius else 0.


class CitySafety(unittest.TestCase):
    def test_approach_uses_relative_motion_and_bridge_level(self):
        self.assertIn('Car.Speed-(Walk|Car.Along)', SAFETY)
        self.assertIn('Side+(Walk|Car.Across)*Time', SAFETY)
        self.assertEqual(predict(945.,-235.,vy=165.), (.7,0.))  # stop on pavement
        self.assertEqual(predict(945.,-88.), (.7,83.))
        self.assertIsNone(predict(945.,-88.,vy=-150.))  # clearing
        self.assertIsNone(predict(945.,0.,vx=410.))
        self.assertIsNone(predict(945.,0.,z=320.))
        self.assertIsNone(predict(-945.,0.))
        self.assertIsNone(predict(240.,0.))  # already contacted
        self.assertIsNotNone(predict(945.,0.,z=98.,rise=140.))
        self.assertIsNotNone(predict(945.,170.,drift=.35))
        self.assertIsNone(predict(945.,170.))
        self.assertIsNone(predict(945.,106.,length=95.,width=29.))

    def test_motion_profile_never_teleports_and_a_late_sighting_can_fail(self):
        def run(fps, time, retreat):
            x, speed, dt = 0., 0., min(.055, math.ceil(.016*fps)/fps)
            for _ in range(int(max(0., time-.18)/dt)):
                left = retreat-x
                if left <= 1:
                    break
                speed = min(396.+.5*45., speed+dt*2400., math.sqrt(4800.*left))
                move = min(left, speed*dt)
                count = max(1, math.ceil(move/14.))
                self.assertLessEqual(move/count, 14.)
                x += move
                self.assertLessEqual(x, retreat+1e-6)
            return x
        self.assertIn('R.Speed+Dt*2400.', SAFETY)
        self.assertIn('Advance/14.', SAFETY)
        self.assertLess(SAFETY.index('!GroundStep(Crowd,A,Visitor'), SAFETY.index('SetActorLocationAndRotation'))
        for fps in (15,24,30,60,90,120,144):
            self.assertGreaterEqual(run(fps,.82,171.),140.)
            self.assertLess(run(fps,.31,171.),140.)

    def test_crossing_order_and_bounded_scene_queries(self):
        self.assertIn('Walker.Stamp<0.', SAFETY)
        self.assertIn('Roads.Runouts', SAFETY)
        self.assertIn('Roll.Solver->Velocity', SAFETY)
        self.assertIn('Roads.Chaos->Velocity', SAFETY)
        self.assertIn('T.Tracked', SAFETY)
        self.assertIn('L.Time<R.Time', SAFETY)
        self.assertLess(SAFETY.index('++Probes>4'),SAFETY.index('LineTraceTestByChannel'))
        self.assertLess(SAFETY.index('LineTraceTestByChannel'),SAFETY.index('SaveRoute(Mesh)'))
        self.assertIn('Started>=2 || Responses.Num()>=4', SAFETY)
        self.assertIn('Responses.Num()>=8', AI)
        self.assertIn('A->ActorHasTag(FTownClock::Tag())', SAFETY)
        self.assertIn('if(Explore && Player)WatchRoad(', AI)
        self.assertNotIn('SetActorLocationAndRotation', SAFETY.split('static bool StepAside(')[0])

    def test_return_preserves_schedule_and_actual_hit_has_priority(self):
        self.assertIn('R->Original=Node->GetCurrentAsset()', AI)
        self.assertIn('R->Trail.Reserve(96)', AI)
        self.assertIn('R.Trail.Add(Here)', SAFETY)
        self.assertIn('R->Mode=EResponse::ClearLane', SAFETY)
        self.assertIn('if(Since>=0.){ Paused+=Now-Since;', LIFE)
        strike = AI.split('bool VehicleHit(',1)[1].split('FResponse* SaveRoute(',1)[0]
        self.assertIn('R->Mode=EResponse::Return', strike)
        self.assertIn('Fall?5.3:3.25', strike)
        self.assertLess(ROLL.index('Passed.Add(Walker)'), ROLL.index('NotifyWalkerHit(Driver,Walker'))
        self.assertIn('ContactProbe && Roads.PassedWalkers.Contains', AI)
        self.assertIn('ContactProbe && Roll.Passed.Contains', AI)

    def test_prefilter_keeps_swept_dynamic_intersections(self):
        """Every generated trajectory intersects at a chosen instant in [0,.18]."""
        self.assertIn('Reach=Car.Half.X+Car.Half.Y+Hull.X', AI)
        self.assertIn('Car.Velocity*.18-(B-A)', AI)
        rng = random.Random(94531)
        for _ in range(5000):
            phase = rng.random()
            axis = rng.random()*math.tau
            scale = complex(math.cos(axis),math.sin(axis))
            a = complex(rng.uniform(-30,30),rng.uniform(-30,30))
            b = complex(rng.uniform(-165,165),rng.uniform(-165,165))
            v = complex(rng.uniform(-8400,8400),rng.uniform(-8400,8400))
            x,y = rng.uniform(90,1000),rng.uniform(22,150)
            contact = a + (b-a)*phase
            centre = contact - .18*phase*v + scale*complex(rng.uniform(-x,x),rng.uniform(-y,y))
            reach = x+y+37.
            for lo,hi,c,d in ((a.real,b.real,centre.real,v.real),(a.imag,b.imag,centre.imag,v.imag)):
                self.assertLessEqual(min(lo,hi)-reach-max(0.,d*.18),c)
                self.assertGreaterEqual(max(lo,hi)+reach-min(0.,d*.18),c)

    def test_route_extents_keep_all_admissible_stops(self):
        margin = tuple(map(float,re.search(r'const FVector Margin\(([^)]*)\)',LIFE)[1].split(',')))
        self.assertIn('if(!Resident && Current[J]==INDEX_NONE && Count==1)', LIFE)
        self.assertIn('R.A.ComponentMin(R.B)-Margin', LIFE)
        self.assertIn('R.A.ComponentMax(R.B)+Margin', LIFE)
        self.assertIn('Delta.Z*=2.5', LIFE)
        self.assertIn('Resident?7100.:6300.', LIFE)
        for vector in ((6300.,0,0),(0,-6300.,0),(0,0,2520.),(3500.,4100.,-1090.)):
            self.assertLessEqual(math.hypot(vector[0],vector[1],2.5*vector[2]),6300.)
            for component,limit in zip(vector,margin):
                self.assertLess(abs(component),limit)

    def test_offscreen_budget_does_not_delay_reactions(self):
        self.assertIn('Unseen=!Reacting', LIFE)
        self.assertIn('Distance2>FMath::Square(1150.)', LIFE)
        self.assertIn('!A->WasRecentlyRendered(.36f)', LIFE)
        self.assertIn('Reacting || Distance2<FMath::Square(1850.)?0:', LIFE)
        self.assertIn('Routine.TransitStop==INDEX_NONE && R.Cue!=ECue::Service', LIFE)
        self.assertIn('Fleet.Vehicles.IsValidIndex(Routine.KeeperIndex)', LIFE)
        self.assertIn('Routine.KeeperRetry=Now+.4;', LIFE)
        self.assertNotIn('for(auto& Vehicle:Fleet.Vehicles)', LIFE)
        interval = number(LIFE, r'Band==3\?([.\d]+)f')
        for fps in (30,60,120):
            ticks = math.ceil(10.*fps/math.ceil(interval*fps))
            self.assertLessEqual(ticks,80)
            self.assertLess(ticks,10.*fps*.3)


if __name__ == '__main__':
    unittest.main()
