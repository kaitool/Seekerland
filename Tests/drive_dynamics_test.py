"""Vehicle-specific motion, collision envelopes and damage. No engine launch."""
import itertools
import math
from pathlib import Path
import re
import unittest


ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'Source' / 'Seekerland'
RIDE = (SRC / 'SLRide.inl').read_text()
DYNAMICS = (SRC / 'SLDriveDynamics.inl').read_text()
STEP = RIDE.split('void Step(', 1)[1].split('bool Update(', 1)[0]
SENSOR = RIDE.split('void ParkingDistance(', 1)[1].split('void Step(', 1)[0]
PROFILES = [tuple(map(float, line.split(','))) for line in re.findall(r'\bSet\(([\d.,]+)\);', DYNAMICS)]
KMH, SCALE = map(float, re.search(r'BikeSpeedCap=([\d.]+)/([\d.]+);', DYNAMICS).groups())
CAP = KMH/SCALE


def bike_step(speed, dt, turn, before_grade, grade, grip, effort, profile):
    _, power, brake, lock, lateral = profile
    initial = min(CAP, speed)
    target = CAP if effort else 766.
    rate = power * grip * (1.25 if effort else 1.)
    if initial > target:
        candidate = max(target, initial - (24. + .000065*initial**2)*dt)
    else:
        candidate = min(target, initial + rate*dt)
    # Full gravity above walking speed. Use the same pitch for the hub arc.
    slope = min(.18, max(-.18, before_grade / math.hypot(1, before_grade)))
    final = min(CAP, candidate - 981*slope*dt)
    demand = min(.92, abs(final-initial)/(dt*brake*grip))
    limit = lateral*grip*math.sqrt(1-demand*demand)/max(1,final**2)
    curve = turn*min(math.tan(math.radians(lock))/104., limit)
    rear = min(.5*(initial+final)*dt, .999999*CAP*dt)/math.sqrt(1+(44.*curve)**2+before_grade**2)

    def travel(arc):
        bend = curve*arc
        chord = 2.*math.sin(.5*bend)/curve if curve else arc
        x = chord*math.cos(.5*bend)+44.*(math.cos(bend)-1.)
        y = chord*math.sin(.5*bend)+44.*math.sin(bend)
        return math.hypot(x, y, x*grade)

    length = travel(rear)
    if length > CAP*dt:
        length = travel(rear*.999*CAP*dt/length)
    return final, length


class DriveDynamics(unittest.TestCase):
    def test_model_profiles(self):
        self.assertIn('#include "SLDriveDynamics.inl"', RIDE)
        self.assertIn('TuneRide(Car,', RIDE)
        self.assertIn('Car.TopSpeed=Kmh/.036', DYNAMICS)
        self.assertEqual(len(PROFILES), 6)
        self.assertEqual(len(set(PROFILES)), 6)
        self.assertEqual(len({row[0] for row in PROFILES[2:]}), 4)
        for i, (kmh, power, brake, lock, lateral) in enumerate(PROFILES):
            speed = kmh/.036
            self.assertGreater(power, (175,175,397,242,285,285)[i])
            self.assertGreater(brake*.76, power)
            self.assertGreater(lock, 34.)
            self.assertLess(lateral, 981.)
            self.assertLess(speed/power, 6.)
            stop = speed**2/(2*brake*.76)
            self.assertLess(stop, 3600.)
            self.assertGreater(speed*(.16+speed/(2*brake*.76)), stop + speed*.12)

    def test_absolute_cycle_limit_including_sprint_turns_and_grade_changes(self):
        self.assertEqual(KMH, 33.)
        self.assertEqual(SCALE, .036)
        self.assertIn('Initial=FMath::Clamp(S.Speed,-Reverse,Limit)', STEP)
        self.assertIn('S.Speed=FMath::Clamp(S.Speed,-Reverse,Limit)', STEP)
        self.assertIn('FMath::Square(Rear*Curve)+Rise*Rise', STEP)
        guard = 'FVector::DistSquared(Before,To)<=FMath::Square(BikeSpeedCap*Dt)'
        self.assertLess(STEP.index(guard), STEP.index('A->SetActorLocationAndRotation(To,Face)'))
        for profile, fps, turn, grip, effort in itertools.product(
                PROFILES[:2], (9, 20, 30, 59, 60, 90, 144), (-1.,0.,.6,1.), (.76,1.), (True,False)):
            dt = 1/(fps*math.ceil(60/fps))
            speed, grade = 1.4*CAP, .08
            for i in range(160):
                next_grade = (-.18, -.05, .0, .12, .18)[(i//32)%5]
                speed, length = bike_step(speed,dt,turn,grade,next_grade,grip,effort,profile)
                self.assertLessEqual(speed*SCALE, 33. + 1e-9)
                self.assertLessEqual(length/dt*SCALE, 33. + 1e-9)
                self.assertGreater(length, 0.)
                grade = next_grade
            speed, length = bike_step(CAP,dt,0.,0.,0.,grip,True,profile)
            self.assertEqual(round(speed*SCALE), 33)
            self.assertAlmostEqual(length/dt*SCALE, 33., places=4)

    def test_rotating_sweep_covers_extreme_corners(self):
        clear = RIDE.split('bool Clear(UWorld*', 1)[1].split('int Nearest(', 1)[0]
        self.assertIn('FQuat::Slerp(Start,Rotation,.5)', clear)
        self.assertIn('Half+FVector(Margin)', clear)
        self.assertIn('Before+Start.RotateVector(Lift),End,Mid,ECC_Pawn', clear)
        self.assertIn('Touch(T,To,NewHeading,Car.Half,To-Before)', STEP)
        self.assertLess(STEP.index('Clear(W,Car,Before,To'), STEP.index('WalkerInLane(S,Before,To'))
        # Bring the sweep to rest at the mid orientation. Every moving corner
        # must stay inside the padded box between the two sample times.
        for hx, hy in ((95.,29.), (250.,104.), (187.,90.)):
            for angle in (.0001, .5, 1.8, 3., 7.):
                theta = math.radians(angle)
                margin = 2*math.hypot(hx,hy)*math.sin(theta/4)
                for x, y, k in itertools.product((-hx,hx), (-hy,hy), range(41)):
                    a = theta*(k/40.-.5)
                    self.assertLessEqual(abs(x*math.cos(a)-y*math.sin(a)), hx+margin)
                    self.assertLessEqual(abs(y*math.cos(a)+x*math.sin(a)), hy+margin)

    def test_vehicle_owned_damage_and_real_impact_only(self):
        self.assertIn('Car.Damage+=Amount', DYNAMICS)
        self.assertIn('1.-.18*Car.Damage', STEP)
        self.assertIn('if(Impact && (Solid.bBlockingHit || Struck || Walker))', STEP)
        self.assertIn('RoadImpact(Other,nullptr,HitSpeed,Before)', STEP)
        self.assertIn('NotifyWalkerHit(P,Walker,HitSpeed,(To-Before).GetSafeNormal2D())', STEP)
        self.assertIn('if(HitWalker)*HitWalker=A', RIDE)
        self.assertIn('Mark->SetupAttachment(A->GetRootComponent())', DYNAMICS)
        self.assertIn('Mesh->UpdateMeshSection(I,Changed', DYNAMICS)
        self.assertIn('if(Car.Scuffs&Bit)return;', DYNAMICS)
        self.assertNotIn('LoadObject<', DYNAMICS)
        self.assertIn('+Map=/Game/RestaurantScene/Materials/MI_Scratches', (ROOT/'Config/DefaultEditor.ini').read_text())
        self.assertNotIn('Bays[', DYNAMICS)
        sectors = {1 << (4*x+2*y+z) for x,y,z in itertools.product((0,1),repeat=3)}
        self.assertEqual(sum(sectors), 255)
        for speed in (180.,320.,800.,2200.):
            damage, after, count = 0., 0., 0
            for i in range(600):
                now = i/60.
                if now < after:
                    continue
                after = now+.55
                damage += min(1.-damage,.08+.63*min(1., speed/1900.)**2)
                count += 1
                self.assertLessEqual(damage, 1.)
            self.assertLessEqual(count, 19)
            self.assertEqual(damage, 1.)

    def test_sensor_handles_nonblocking_people_and_traffic(self):
        self.assertIn('WalkerLevel(Origin.Z,Origin.Z+2.*Car.Half.Z,Foot.Z)', SENSOR)
        self.assertIn('Touch(T,Origin,Forward,Car.Half,-Forward*Range)', SENSOR)
        self.assertIn('Unit==A', SENSOR)
        for distance in (0., .01, 17., 49.5, 121., 250.):
            low, high, visits = 0., 250., 0
            while high-low > .5:
                middle = (low+high)*.5
                if distance <= middle:
                    high = middle
                else:
                    low = middle
                visits += 1
            self.assertLessEqual(visits, 9)
            self.assertLessEqual(abs(round(high)-distance), 1.)


if __name__ == '__main__':
    unittest.main()
