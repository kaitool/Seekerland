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
BEND_SPEED, DEAD_ZONE = map(float, re.search(
    r'Lerp\(BikeSpeedCap,([\d.]+),FMath::SmoothStep\(([\d.]+),1\.,', DYNAMICS).groups())
BEND_BRAKE = float(re.search(r'Initial>BendLimit\?([\d.]+)\*Car.Decel\*Grip', STEP)[1])


def bend_limit(steer):
    amount = max(0., min(1., (abs(steer)-DEAD_ZONE)/(1.-DEAD_ZONE)))
    return CAP + (BEND_SPEED-CAP)*amount**2*(3.-2.*amount)


def bike_step(speed, dt, turn, before_grade, grade, grip, effort, profile):
    _, power, brake, lock, lateral = profile
    initial = min(CAP, speed)
    target = bend_limit(turn)
    slope = min(.30, max(-.30, before_grade / math.hypot(1, before_grade)))
    def ramp(x):
        t = max(0., min(1., x))
        return t*t*(3.-2.*t)
    reserve = 1.-.82*ramp((initial/CAP-.28)/.72)*ramp(981.*slope/112.)
    rate = power * grip * (1.25 if effort else 1.) * reserve
    if initial > target:
        candidate = max(target, initial - BEND_BRAKE*brake*grip*dt)
    else:
        candidate = min(target, initial + rate*dt)
    # Full gravity above walking speed. Use the same pitch for the hub arc.
    final = min(CAP, candidate - 981*slope*dt*ramp((candidate-1.)/67.))
    demand = min(.92, abs((final-initial)/dt+981.*slope)/(brake*grip))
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
    def test_ordinary_pedalling_and_held_turn(self):
        self.assertIn('Gear=Throttle<0.?Reverse:Limit;', STEP)
        self.assertIn('Car.Bike && Turn!=0.?BikeBendSpeed(S.Steer):Limit', STEP)
        self.assertIn('FMath::Min(Throttle*MaxSpeed,BendLimit)', STEP)
        self.assertEqual(bend_limit(.2), CAP)
        self.assertTrue(15. <= BEND_SPEED*SCALE <= 19.)
        for profile, grip, fps in itertools.product(PROFILES[:2], (.76, 1.), (15, 30, 60, 90, 144)):
            hz = fps*math.ceil(60/fps)
            def pedal(speed, turn=0., effort=False):
                return bike_step(speed, 1./hz, turn, 0., 0., grip, effort, profile)[0]
            times = []
            for effort in (False, True):
                speed = 0.
                for frame in range(4*hz):
                    speed = pedal(speed, effort=effort)
                    if speed == CAP:
                        break
                self.assertEqual(speed*SCALE, 33.)
                times.append((frame+1)/hz)
            self.assertLess(times[1], times[0])
            self.assertLess(times[0], 3./grip)
            # Fully held steering slows smoothly even with W still down.
            speed = CAP
            for _ in range(3*hz):
                following = pedal(speed, 1.)
                self.assertTrue(0. <= speed-following <= profile[2]*grip*.5/hz)
                speed = following
            self.assertAlmostEqual(speed, BEND_SPEED)
            self.assertLess(speed**2/(profile[4]*grip), 700.)  # radius in cm
            self.assertGreater(pedal(speed), speed)

    def test_pivot_and_single_press_exit_share_collision_checks(self):
        self.assertIn('Pivot=Car.Bike && Initial==0. && S.Speed==0.', STEP)
        self.assertIn('To=Pivot?Before:', STEP)
        self.assertIn('RollArc=Pivot?0.', STEP)
        self.assertIn('OverlapBlockingTestByChannel(End,Mid,ECC_Pawn,Box,Q)', RIDE)
        for guard in ('Clear(W,Car,Before,To,Face,Q,&Solid,Pivot)', 'WalkerInLane(S,Before,To',
                      'Touch(T,To,NewHeading', 'SurfacePose(W,Car,To,Face'):
            self.assertLess(STEP.index(guard), STEP.index('A->SetActorLocationAndRotation(To,Face)'))
        update = RIDE.split('bool Update(', 1)[1].split('const TCHAR* RideSector', 1)[0]
        self.assertIn('S.BikeStop=Car.Bike && (Reverse || Triggers<0.) && (S.Speed>0. || S.BikeStop)', update)
        self.assertIn('S.StopToExit=!S.StopToExit;', update)
        self.assertIn('|| S.BikeStop || S.StopToExit;', update)
        self.assertLess(update.index('P->SetActorLocationAndRotation(Base,Yaw'),
                        update.index('if(S.StopToExit && S.Speed==0. && S.BodyRoll.Duration<=0.)'))
        self.assertIn('S.StopToExit=false;\n        Exit(S,W,P,PC);', update)
        trial = (SRC/'SLDriveTrial.inl').read_text()
        self.assertIn('Sprint=Bike && !Moving;', trial)
        self.assertIn('if(Sprint)Key(EKeys::LeftShift,true);', trial)
        self.assertIn('FullPace=!Bike || !Moving || Test.Peak>=32.85', trial)
        self.assertIn('Off && Drove && Limit && FullPace && Released', trial)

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

    def test_climbing_coasting_and_brake_grade_direction(self):
        self.assertIn('const double Gravity=RoadGravity(A)', STEP)
        self.assertIn('ServiceBrake+FMath::Sign(Speed)*Gravity', DYNAMICS)
        self.assertIn('Power*Grip*Reserve', STEP)
        for profile in PROFILES[:2]:
            speeds = []
            for grade in (-.12, 0., .12):
                speed = 0.
                for _ in range(10*60):
                    speed = bike_step(speed, 1/60., 0., grade, grade, 1., False, profile)[0]
                speeds.append(speed)
            self.assertEqual(speeds[:2], [CAP, CAP])
            self.assertTrue(10. < speeds[2]*.036 < 30.)
        for _, _, brake, _, _ in PROFILES:
            for sign in (-1., 1.):
                downhill = max(.38*brake, brake+sign*981.*(-.15*sign))
                uphill = max(.38*brake, brake+sign*981.*(.15*sign))
                self.assertTrue(0. < downhill < brake < uphill)

    def test_lean_reverses_without_snapping_or_tipping(self):
        freq = float(re.search(r'constexpr double Frequency=([\d.]+);', DYNAMICS)[1])
        self.assertIn('BalanceBike(OldBank,Bank*FMath::SmoothStep(65.,185.,S.Speed)', STEP)
        self.assertIn('Velocity=(Velocity-Frequency*Change*Dt)*Relax', DYNAMICS)
        for fps in (15, 24, 30, 60, 90, 144):
            n = fps*math.ceil(60/fps)
            dt = 1./n
            angle = speed = 0.
            for target in (22., -22., 0.):
                for _ in range(n//2):
                    error = angle-target
                    change = speed+freq*error
                    speed = (speed-freq*change*dt)*math.exp(-freq*dt)
                    following = target+(error+change*dt)*math.exp(-freq*dt)
                    self.assertLessEqual(abs(following),23.)
                    self.assertLess(abs(following-angle),5.)
                    angle = following
                self.assertAlmostEqual(angle,target,delta=.07)

    def test_side_jump_and_crash_only_launch_after_clearance(self):
        jump = RIDE.split('bool JumpOff(', 1)[1].split('\n}', 1)[0]
        for guard in ('Floor(W,Door', 'DoorCrossing(S,Centre,Start', 'DoorCrossing(S,Start,Ground',
                      'SweepTestByChannel(Previous,Next', 'if(!ClearPath)continue;'):
            self.assertLess(jump.index(guard), jump.index('Leave(S,P,PC,Start+Lift);'))
        self.assertLess(jump.index('Leave(S,P,PC,Start+Lift);'), jump.index('P->BailOut(Velocity);'))
        self.assertIn('if(Jump && FMath::Abs(S.Speed)>=100.)', RIDE)
        self.assertIn('Car.Bike && NormalSpeed>=475. && !Solid.bStartPenetrating', STEP)
        # A glancing scrape at 30 km/h should not throw the cyclist. A
        # frontal strike at 20 km/h should, if the landing is clear.
        self.assertLess(30/.036*.2,475)
        self.assertGreater(20/.036*.95,475)
        for rise in (-32.,0.,16.):
            for impulse in (219.,240.,303.):
                gravity = 981.*1.14
                t = (impulse+math.sqrt(impulse**2-2*gravity*rise))/gravity
                self.assertAlmostEqual(impulse*t-.5*gravity*t*t,rise)
                self.assertTrue(0. < t < .85)

    def test_fast_roll_uses_body_centre_and_checked_landing(self):
        roll = RIDE.split('void TryBodyRoll(', 1)[1].split('\n}', 1)[0]
        self.assertIn('Speed*.036>=110.', roll)
        self.assertIn('Full?2.*UE_DOUBLE_PI', roll)
        for check in ('SurfacePose(W,Car', 'Clear(W,Car', 'WalkerInLane(S,', 'Touch(T,',
                      'SweepTestByChannel(Prev.TransformPosition(Offset)'):
            self.assertLess(roll.index(check),roll.index('S.BodyRoll=Arc;'))
        self.assertIn('A->SetActorTransform(Roll.To)', RIDE)
        # Test the actual swept box on a planar road, especially the first
        # and last interval. The static footprint alone can miss this defect.
        n=int(re.search(r'Segments=Full\?([0-9]+)',roll)[1])
        points=range(n+1)
        for y,z in ((112,56.5),(98,83.5),(95.5,71.5),(115,95)):
            for left,right in zip(points,points[1:]):
                a,b=left/n,right/n
                pad=2*math.hypot(y,z)*math.sin(math.pi*(b-a)/2)
                mid=math.pi*(a+b)
                extent=(y+pad)*abs(math.sin(mid))+(z+pad-8)*abs(math.cos(mid))
                centre=z+0.5*981*1.30**2*min(a*(1-a),b*(1-b))
                self.assertGreater(centre-extent,1.5)
        pose=(SRC/'SLRunner.cpp').read_text()
        self.assertIn('Pose->DriverHipHeight=Car.Seat.Z;',RIDE)
        self.assertIn('Pose->DriverHipHeight=Seat.Z;', (SRC/'SLField.cpp').read_text())
        self.assertIn('55.+14.*LowSeat,32.-DriverHipHeight',pose)
        # The ankle used to be 7 cm below the tyres of the lowest coupe.
        # Allow 13 cm for the shoe and 15 cm road clearance at every angle.
        for hip in (22.,23.,31.,46.,55.):
            reach=55.+14.*(55.-hip)/33.
            self.assertLess(math.hypot(reach,32.-hip),81.)
            self.assertGreater(hip+(32.-hip)-13.,15.)
        # The frame origin follows the moving clearance, including when
        # upside down. The lower cabin corner stays above the road.
        for y,z in ((93.,70.),(107.,92.),(115.,95.)):
            for sign in (-1.,1.):
                for frame in range(241):
                    t = frame/240.
                    angle = sign*2.*math.pi*t
                    clearance = y*abs(math.sin(angle))+z*abs(math.cos(angle))
                    centre = max(z+.5*981.*1.32**2*t*(1.-t),clearance)
                    for side,top in itertools.product((-y,y),(-z,z)):
                        self.assertGreaterEqual(centre+side*math.sin(angle)+top*math.cos(angle),-1e-8)
                    if frame in (0,240):
                        self.assertAlmostEqual(centre-z*math.cos(angle),0.)
        self.assertIn('Dt*(FMath::Abs(S.Speed)+Car.Accel*Dt)/48.', RIDE)
        for fps in (9,15,30,60,144):
            speed,dt = 300./.036,1./fps
            steps=max(1, math.ceil(dt*60), math.ceil(dt*(speed+900.*dt)/48.))
            self.assertLessEqual(dt*speed/steps,48.)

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
