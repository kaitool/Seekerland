"""Source and numerical checks for local driving. Run python3 -B Tests/driving_test.py."""
import math
from pathlib import Path
import re
import unittest

SRC = Path(__file__).resolve().parents[1] / 'Source' / 'Seekerland'
RIDE = (SRC / 'SLRide.inl').read_text(encoding='utf-8')
STEP = RIDE.split('void Step(', 1)[1].split('bool Update(', 1)[0]
DYNAMICS = (SRC / 'SLDriveDynamics.inl').read_text(encoding='utf-8')
PROFILES = [tuple(map(float, line.split(','))) for line in re.findall(r'\bSet\(([\d.,]+)\);', DYNAMICS)]


def values(pattern, source=RIDE):
    match = re.search(pattern, source)
    if not match:
        raise AssertionError('Missing driving expression ' + pattern)
    return tuple(map(float, match.groups()))


def swept(gap, shift, span):
    """Intersect occupancy intervals for two axis-aligned test footprints."""
    begin, end = 0., 1.
    for g, v, radius in zip(gap, shift, span):
        if abs(v) < .001:
            if abs(g) > radius:
                return False
        else:
            lo, hi = sorted(((g-radius)/v, (g+radius)/v))
            begin, end = max(begin, lo), min(end, hi)
    return begin <= end


class Driving(unittest.TestCase):
    def test_blocked_at_walking_speed(self):
        timeout, = values(r'if\(!Impact && Trying<([\d.]+)\)')
        rearm, = values(r'\(ClearTime\+=Dt\)>=([\d.]+)')
        threshold, = values(r'Impact=FMath::Abs\(S.Speed\)>([\d.]+)', STEP)
        self.assertIn('S.Obstacle.Blocked(Dt,Impact,!Slowing && Throttle!=0.)', STEP)
        self.assertIn('if(Shown)return false;', RIDE)
        self.assertEqual(STEP.count('S.Obstacle.Clear(Dt)'), 2)
        self.assertIn('S.Obstacle=FObstacleNotice{}', RIDE)
        self.assertIn('Throttle<0.?TEXT("Weg hinten blockiert', STEP)
        # Time is measured in physics substeps. A held input produces one
        # warning, brief gaps do not re-arm it. A new attempt does.
        for fps in (12, 30, 60, 144):
            dt = 1. / (fps*math.ceil(60/fps))
            trying = clear = 0.
            shown = False
            notices = []
            for seconds, speed, driving, blocked in (
                    (1., 0, False, True), (3., 80, True, True),
                    (.12, 0, False, False), (1., 80, True, True),
                    (.5, 0, False, False), (2., -110, True, True),
                    (.5, 0, False, False), (.2, 350, False, True)):
                for i in range(round(seconds/dt)):
                    if not blocked:
                        clear += dt
                        if clear >= rearm:
                            trying, shown = 0., False
                        continue
                    clear = 0.
                    if shown:
                        continue
                    trying = trying+dt if driving else 0.
                    if abs(speed)>threshold or trying>=timeout:
                        notices.append((speed, (i+1)*dt))
                        shown = True
            self.assertEqual([v for v, _ in notices], [80, -110, 350])
            self.assertTrue(all(.25 <= t < .35 for _, t in notices[:2]))
            self.assertEqual(notices[2][1], dt)

    def test_weather_and_reverse(self):
        # At weather phase 165 both surfaces have reached their peak moisture.
        weather = (SRC / 'SeekerAtmosphere.h').read_text(encoding='utf-8')
        soil, roof = values(r'([\d.]+)f \* Ramp\(99, 156\).*?\n\s*([\d.]+)f \* Ramp\(96, 134\)', weather)
        loss, a, b = values(r'return 1\.-([\d.]+)\*\(([\d.]+)\*Rain.Soil\+([\d.]+)\*Rain.Roof\)')
        wet = 1-loss*(a*soil+b*roof)
        self.assertTrue(.70 < wet < .90)
        self.assertIn('SLWeather::AtPhase', RIDE)
        self.assertIn('Slowing?BrakingForce(Car.Decel*Grip,Initial,Gravity)', STEP)
        self.assertIn('Opposite=Throttle*Initial<0.', STEP)
        self.assertIn('Target=Slowing?0.', STEP)
        self.assertIn('Arc=(Initial+S.Speed)*.5*Dt', STEP)
        self.assertIn('S.ShiftDelay=FMath::Max(0.,S.ShiftDelay-Dt)', STEP)
        self.assertIn('if(Opposite && S.Speed==0.)S.ShiftDelay=', STEP)
        delay = values(r'S.ShiftDelay=Car.Bike\?([\d.]+):([\d.]+);', STEP)
        self.assertEqual(len(PROFILES), 6)
        hz, = values(r'CeilToInt\(Dt\*([\d.]+)\)')
        for kmh, _, decel, _, _ in PROFILES:
            vmax = kmh/.036
            index = int(kmh > 33)
            for grip in (1., wet):
                for fps in (15, 30, 45, 60, 120, 144):
                    dt = 1 / (fps * math.ceil(hz/fps))
                    speed, distance = vmax, 0.
                    for _ in range(10*fps*math.ceil(hz/fps)):
                        before = speed
                        speed = max(0., speed-dt*decel*grip)
                        distance += (before+speed)*.5*dt
                        if speed == 0:
                            break
                    self.assertEqual(speed, 0)
                    self.assertAlmostEqual(distance, vmax**2/(2*decel*grip), delta=.05)
                    # Count complete stationary steps before reverse engages.
                    self.assertGreaterEqual(delay[index], 4*dt)
                    steps = math.ceil(delay[index]/dt)
                    self.assertAlmostEqual(steps*dt, (.08, .18)[index], delta=dt+1e-6)

    def test_rear_axle_and_lean(self):
        self.assertIn('S.Steer*FMath::Min(Lock,GripLimit)', STEP)
        self.assertIn('Arc*FMath::Sin(HalfArc)/HalfArc', STEP)
        self.assertIn('(NewHeading-OldHeading)*Rear', STEP)
        self.assertIn('Curve*Speed2/981.', STEP)
        self.assertIn('GripLimit=Car.LateralGrip*Grip', STEP)
        self.assertIn('DegreesToRadians(Car.SteerLock)', STEP)
        axle, = values(r'Axles=([\d.]+), Accel=')
        rear, = values(r'Rear=Car.Bike\?([\d.]+):Car.Axles\*\.5;', STEP)
        field = (SRC / 'SLField.cpp').read_text(encoding='utf-8')
        back, front = values(r'Hub\((-\d+),0,34\),Fork\((\d+),0,34\)', field)
        self.assertEqual((back, front), (-rear, axle-rear))
        for kmh, _, _, lock, limit in PROFILES:
            bike = kmh == 33
            wheelbase, pivot = (axle, rear) if bike else (273., 136.5)
            for speed in (-390., 50., 680., kmh/.036):
                for hand in (-1, 1):
                    curve = hand*min(math.tan(math.radians(lock))/wheelbase, limit/speed**2)
                    self.assertLessEqual(abs(curve)*speed**2, limit+1e-6)
                    if bike:
                        self.assertLess(abs(math.degrees(math.atan(curve*speed**2/981))), 23.)
                    arc = speed/60
                    half = .5*arc*curve
                    chord = arc*math.sin(half)/half
                    x = chord*math.cos(half) + pivot*(math.cos(2*half)-1)
                    y = chord*math.sin(half) + pivot*math.sin(2*half)
                    # The rear contact must remain on the same circle, even in reverse.
                    radius = math.hypot(x-pivot*math.cos(2*half)+pivot, y-pivot*math.sin(2*half)-1/curve)
                    self.assertAlmostEqual(radius, abs(1/curve), places=7)

    def test_shared_grip_slopes_and_grazing(self):
        self.assertIn('FMath::Sqrt(1.-Demand*Demand)', STEP)
        self.assertIn('if(!Roll && !Slowing && FMath::Abs(S.Speed)>1.)', STEP)
        self.assertIn('Roll?Initial-Gravity*Dt:Initial', STEP)
        self.assertIn('if(Slowing || S.Manoeuvre)S.Coasting=false;', STEP)
        self.assertIn('if(Closing<36.)continue;', RIDE)
        self.assertIn('T.Half.X>500.?TEXT("Vom Bus erfasst")', RIDE)
        for grip in (1.,.80):
            for load in (0.,.2,.65,.92):
                lateral = grip*math.sqrt(1-load*load)
                self.assertAlmostEqual(math.hypot(grip*load,lateral),grip)
        drag = values(r'Drag=Car.Bike\?([\d.]+)\+([\d.]+)\*Initial\*Initial:([\d.]+)\+([\d.]+)',STEP)
        for base,air in (drag[:2],drag[2:]):
            for grade in (-.06,0.,.06):
                speeds=[]
                for fps in (15,30,60,90,120):
                    count = fps*math.ceil(60/fps)
                    velocity = 645.
                    for _ in range(count):
                        velocity -= (base+velocity*velocity*air+981.*grade)/count
                    speeds.append(velocity)
                self.assertLess(max(speeds)-min(speeds),.1)
                self.assertEqual(speeds[0]>645.,grade<0.)
            # A freely rolling vehicle can coast back uphill through zero.
            velocity = 70.
            for _ in range(100):
                drag_step=(base+air*velocity**2)/60.
                velocity-=981.*.10/60.
                velocity=math.copysign(max(0.,abs(velocity)-drag_step),velocity)
            self.assertLess(velocity,0.)
        for closing in (-110.,0.,35.,100.,405.,840.,1550.):
            t = min(1.,max(0.,(closing-36.)/804.))
            force = t*t*(3.-2.*t)
            self.assertTrue(0. <= force <= 1.)
            self.assertEqual(force==0., closing<=36.)

    def test_traffic_and_doors(self):
        self.assertIn('Relative.X)+FMath::Abs(Relative.Y)', RIDE)
        self.assertIn('Side,FVector::UpVector}', RIDE)
        self.assertIn('if(EnterTime>LeaveTime)return false;', RIDE)
        self.assertIn('-Closing*Horizon', RIDE)
        # Two vehicles close from beyond 13 m. The same paths on a bridge miss.
        self.assertTrue(swept((1610, 0, 0), (1390, 0, 0), (300, 130, 160)))
        self.assertFalse(swept((1610, 0, 240), (1390, 0, 0), (300, 130, 160)))
        self.assertFalse(swept((1610, 0, 0), (-1390, 0, 0), (300, 130, 160)))
        cross, hold = values(r'Velocity\*([\d.]+)-\(To-From\).*?\n.*?Velocity\*([\d.]+)\)')
        self.assertGreater(hold, cross)
        # A moving bike crosses the dismount path, or misses it by arriving too early.
        for gap, expected in ((100, True), (5, False)):
            self.assertEqual(swept((gap, 170, 0), (600*cross, 170, 0), (70, 70, 174)), expected)
        self.assertTrue(swept((520, 0, 0), (600*hold, 0, 0), (138, 72, 178)))
        for name, final in [('Exit', 'Leave(S,'), ('Enter', 'S.Active=S.Nearby')]:
            block = RIDE.split('void '+name+'(', 1)[1].split('\n}', 1)[0]
            self.assertIn(final, block)
            code = block.split(final, 1)[0]
            self.assertIn('SweepSingleByChannel', code)
            self.assertIn('DoorCrossing(S,', code)

    def test_visible_pedestrians_in_vehicle_path(self):
        crowd = (SRC / 'SLTownLife.inl').read_text(encoding='utf-8')
        self.assertIn('SLLanes::Ride::TrackPedestrian(A)', crowd)
        self.assertIn('Item.Body.Get()==A', RIDE)
        self.assertIn('SampleWalkers(S,Here,Now)', RIDE)
        lane = RIDE.split('bool WalkerInLane(', 1)[1].split('\n}', 1)[0]
        self.assertIn('!A || A->IsHidden()', lane)
        self.assertIn('WalkerLevel(', lane)
        self.assertIn('Local(Root+Item.Velocity*Seconds-To,EndDir)', lane)
        assist=RIDE.split('bool TrafficBrake(',1)[1].split('\n}',1)[0]
        self.assertNotIn('WalkerInLane(',assist)
        self.assertIn('Touch(T,Origin,Along',assist)
        self.assertIn('S.PassedWalkers.Add(Walker)',STEP)
        self.assertIn('S.PassedWalkers.Contains(Item.Body)',lane)
        self.assertIn('S.PassedWalkers.RemoveAllSwap(',RIDE)
        self.assertIn('NotifyWalkerHit(P,Walker,ContactSpeed',STEP)
        keep,=values(r'S.Speed\*=([\d.]+);',STEP)
        self.assertTrue(.85<keep<1.)
        self.assertIn('WalkerInLane(S,Point,Point,', RIDE)
        self.assertLess(STEP.index('WalkerInLane(S,Before,To,OldHeading,NewHeading'),
                        STEP.index('A->SetActorLocationAndRotation(To,Face)'))
        radius, = values(r'WalkerRadius=([\d.]+);')
        up, down = values(r'RootZ\+([\d.]+)>FloorZ && RootZ-([\d.]+)<TopZ')
        self.assertTrue(90+up > 0 and 90-down < 145)
        self.assertFalse(360+up > 0 and 360-down < 145)
        ext = (210+radius, 96+radius)
        # A person crossing a one-second stopping corridor, or arriving too late.
        self.assertTrue(swept((550, 203), (1000, 159), ext))
        self.assertFalse(swept((550, 300), (1000, 159), ext))
        # The nose catches a person on an arc without any forward translation.
        theta = math.radians(1.5)
        x, y = 203., ext[1]+3.
        end = (x*math.cos(theta)+y*math.sin(theta), y*math.cos(theta)-x*math.sin(theta))
        self.assertTrue(swept((x, y), (x-end[0], y-end[1]), ext))
        self.assertIn('Next+1.e-6>=Old', lane)
        self.assertIn('(L|(R-L))>=-1.e-6', lane)
        # A walker already touching a bumper permits retreat but not driving through.
        def backing(l, r):
            def depth(p):
                return max(abs(x)-h for x, h in zip(p, ext))
            return (depth(r)+1e-6 >= depth(l) and
                    sum(x*(y-x) for x, y in zip(l, r)) >= -1e-6 and math.hypot(*r) > math.hypot(*l))
        for side in (1, -1):
            before = (side*(ext[0]-6), 43)
            self.assertTrue(backing(before, (before[0]+side, 43)))
            self.assertFalse(backing(before, (before[0]-side, 43)))

    def test_pedestrian_door_sweep(self):
        tram = (SRC / 'SLTramRide.inl').read_text(encoding='utf-8')
        self.assertIn('DoorCrossing(Fleet,Door,Ground,Radius,Half)', tram)
        self.assertIn('PedestrianCrossing(S,From,To,Radius,Half)', RIDE)
        radius, = values(r'WalkerRadius=([\d.]+);')
        extra, = values(r'Radius\+WalkerRadius\+([\d.]+)\)')
        travel, hold = values(r'Crosses\(Root-From,Item.Velocity\*([\d.]+).*?\n.*?Crosses\(Root-To,Item.Velocity\*([\d.]+)')
        gap = 35.+radius+extra

        def blocked(x, y, speed):
            def near(px, py, dx, dy, leaving):
                approach = -px*dx-py*dy
                if leaving and approach <= 0 and math.hypot(px+dx, py+dy) >= gap:
                    return False
                t = min(1, max(0, approach/max(.0001, dx*dx+dy*dy)))
                return math.hypot(px+t*dx, py+t*dy) < gap
            return near(x, y, speed*travel, -196, True) or near(x, y-196, speed*hold, 0, False)
        self.assertTrue(blocked(0, 102, 0))          # doorway
        self.assertTrue(blocked(150, 196, -160))    # arrives after crossing
        self.assertFalse(blocked(150, 196, 160))    # walking away
        self.assertFalse(blocked(0, -35, 0))        # player can escape a preexisting overlap

    def test_controls_and_ground(self):
        for key in ('Gamepad_LeftThumbstick', 'Gamepad_RightThumbstick', 'Gamepad_LeftX',
                    'Gamepad_RightTriggerAxis', 'Gamepad_LeftTriggerAxis', 'Enter', 'SpaceBar'):
            self.assertIn('EKeys::'+key, RIDE)
        self.assertIn('S.LookingBack?180.:S.LookAhead', RIDE)
        for probe in ('At-Offset,Q,Left', 'At+Offset,Q,Right', 'Mid+Direction*Span,Q,Front',
                      'Mid-Direction*Span,Q,Back'):
            self.assertIn('Floor(W,'+probe, RIDE)
        self.assertIn('FMath::Atan2(Left.Z-Right.Z,', RIDE)
        self.assertIn('!SLRegion::Aare::Surface', RIDE)

    def test_low_gear_on_slopes_and_rough_frames(self):
        low = values(r'Min\(Gear,Car.Bike\?([\d.]+):([\d.]+)\)', STEP)
        reverse = values(r'Reverse=Car.Bike\?([\d.]+):([\d.]+);', STEP)
        self.assertIn('Limit=Car.Bike?BikeSpeedCap:Car.TopSpeed;', STEP)
        applied, = values(r'Limiting\?([\d.]+)\*Car.Decel\*Grip:', STEP)
        self.assertIn('Ceiling=FMath::Max(MaxSpeed,FMath::Abs(Initial)-Rate*Dt)', STEP)
        self.assertIn('FMath::Clamp(S.Speed,-Ceiling,Ceiling)', STEP)
        for kmh, _, brakes, _, _ in PROFILES:
            kind, full = int(kmh > 33), kmh/.036
            self.assertTrue(3 < low[kind]*.036 <= 5.5)
            for direction, vmax in ((1,full),(-1,reverse[kind])):
                limit=min(vmax,low[kind])
                for hz in (15,24,30,60,75,144):
                    dt=1/(hz*math.ceil(60/hz))
                    for grade in (-.18,-.04,0.,.09,.18):
                        for grip in (.76,1.):
                            rate=brakes*grip*applied
                            speed=vmax
                            for _ in range(math.ceil(5/dt)):
                                if speed<=limit:
                                    break
                                ceiling=max(limit,speed-rate*dt)
                                new=min(ceiling,ceiling-direction*grade*981*dt)
                                self.assertLess(new,speed)
                                self.assertLessEqual(speed-new,(rate+981*abs(grade))*dt+1e-8)
                                speed=new
                            self.assertLessEqual(speed,limit)
                            self.assertGreater(speed,limit-3.1)

    def test_bike_hints_reach_both_arrivals_without_remote_boarding(self):
        field=(SRC/'SLField.cpp').read_text()
        bays=[tuple(map(float,p)) for p in re.findall(
            r'\{\{(-?\d+),(-?\d+),\d+\},(-?[\d.]+),nullptr',RIDE)]
        self.assertEqual(len(bays),2)
        reach,guide=values(r'Best=([\d.]+), GuideRange=([\d.]+)')
        for (x,y,yaw),name in zip(bays,('Reitschule','Bahnhofplatz')):
            u,v=values(r'\{\{(-?\d+),(-?\d+),[\d.]+\},[-\d.]+,TEXT\("'+name+r'"\)',field)
            a=math.radians(yaw)
            along=(u-x)*math.cos(a)+(v-y)*math.sin(a)
            side=(v-y)*math.cos(a)-(u-x)*math.sin(a)
            distance=math.hypot(max(0,abs(along)-95*.82),abs(side)-29)
            self.assertTrue(reach<distance<guide)
        self.assertIn('const FVector Hand=Here+FVector(0,0,Rack?55.:0.)',RIDE)
        self.assertIn('if(W->LineTraceSingleByChannel(Hit,Hand,Grip,ECC_Pawn,Q))continue;',RIDE)
        self.assertIn('S.Metres<=2?TEXT("Seitlich nähern"):RideSector(S.GuideBearing)',RIDE)
        self.assertIn('if(!Use || S.Nearby==INDEX_NONE)return false;',RIDE)

    def test_entry_uses_loaded_pose_and_checks_player_state(self):
        block=RIDE.split('void Enter(',1)[1].split('\n}',1)[0]
        motion=(SRC/'SLRunner.cpp').read_text().split('BernMotion = {',1)[1].split('};',1)[0]
        clips=re.findall(r'FSoftObjectPath\(TEXT\("([^"]+)"\)',motion)
        slot,=values(r'P->CabinSeatClip\((\d+)\)',block)
        self.assertIn('M_interaction_bench_idle_loop',clips[int(slot)])
        self.assertNotIn('LoadObject<',block)
        self.assertLess(block.index('if(!Node || !Clip)'),block.index('S.Active=S.Nearby'))
        gate=RIDE.split('const bool CanBoard=',1)[1].split(';',1)[0]
        for check in ('!P->Pocket.bOut','!P->IsHidden()','!P->bMap','!P->bPhone',
                      '!P->ActorHasTag(TEXT("SLKnockedOut"))','IsMovingOnGround()'):
            self.assertIn(check,gate)

    def test_freewheel_and_rider_crank_stay_in_phase(self):
        loop=RIDE.split('bool Update(',1)[1].split('FString Prompt(',1)[0]
        self.assertIn('Pose->Phase=Car.CrankPhase;',loop)
        self.assertIn('K==2?Car.CrankPhase:',STEP)
        self.assertIn('if(Throttle>0. && Arc>0. && !Slowing && !Freewheel)',STEP)
        self.assertLess(STEP.index('if(!Open)'),STEP.index('Car.CrankPhase='))
        self.assertIn('Car.FrontTravel+=RollArc*FMath::Sqrt(1.+FMath::Square(Car.Axles*Curve))',STEP)
        ratio,=values(r'Car.CrankPhase\+RollArc/([\d.]+)',STEP)
        axle,=values(r'Axles=([\d.]+), Accel=')
        # Turning through a full circle, each wheel must cover the
        # circumference of its own path. Rolling back reverses wheel spin.
        for angle in (7,14,33,-20):
            curve=math.tan(math.radians(angle))/axle
            rear=2*math.pi/abs(curve)
            front=rear*math.sqrt(1+(axle*curve)**2)
            self.assertGreater(front,rear)
            self.assertAlmostEqual(front,2*math.pi*math.hypot(1/curve,axle))
        phase=0.
        for arc,pedal,brake,overrun in [(218,1,False,False),(229,0,False,True),
                                         (36,1,True,False),(-76,-1,False,False)]:
            if pedal>0 and arc>0 and not brake and not overrun:
                phase=(phase+arc/ratio)%(2*math.pi)
            self.assertAlmostEqual(phase,218/ratio)

    def test_cycle_effort_and_brake_priority(self):
        for key in ('Z','LeftShift','RightShift','Gamepad_RightShoulder','Gamepad_LeftShoulder'):
            self.assertIn('IsInputKeyDown(EKeys::'+key+')',RIDE)
        self.assertIn('|| (Forward && Reverse)', RIDE)
        self.assertIn('S.Effort=(Push || PadPush) && !S.Manoeuvre && !Brake && Throttle>0.',RIDE)
        self.assertIn('const bool Freewheel=Car.Bike && Initial>0. && Initial>Target',STEP)
        base,coef=values(r'Drag=Car.Bike\?([\d.]+)\+([\d.]+)\*Initial\*Initial',STEP)
        push,=values(r'Power=Car.Accel\*\(S.Effort\?([\d.]+):1.\)',STEP)
        kmh, conversion=values(r'BikeSpeedCap=([\d.]+)/([\d.]+);',DYNAMICS)
        self.assertAlmostEqual((kmh/conversion)*.036,33.)
        self.assertGreater(push,1.)
        # Compare one second of unpowered travel at the same starting speed.
        velocities=[]
        for grade in (-.08,0.,.08):
            samples=[]
            for hz in (15,30,60,90,120,144):
                n=hz*math.ceil(60/hz)
                v=595.
                for _ in range(n):
                    v-=(base+coef*v*v+981*grade)/n
                samples.append(v)
            self.assertLess(max(samples)-min(samples),.1)
            velocities.append(samples[0])
        self.assertGreater(velocities[0],595.)
        self.assertTrue(595.>velocities[1]>velocities[2]>0.)

    def test_parking_probe_starts_at_bumper_and_flips_with_direction(self):
        probe=RIDE.split('void ParkingDistance(',1)[1].split('void Step(',1)[0]
        self.assertIn('if(!S.Manoeuvre || FMath::Abs(S.Speed)>220.)',probe)
        self.assertLess(probe.index('S.RearProbe==Rear && Now<S.ProbeAfter'),
                        probe.index('SweepSingleByChannel'))
        self.assertIn('Throttle!=0.?Throttle<0.:S.LookingBack',probe)
        self.assertIn('Q.AddIgnoredActor(A)',probe)
        self.assertEqual(RIDE.count('ParkingDistance(S,Car,A,P,Now,Throttle)'),1)
        self.assertNotIn('BumperCm',STEP)
        inset,=values(r'Dir\*\(Car.Half.X-([\d.]+)\)',probe)
        depth,=values(r'const FVector Size\(([\d.]+),',probe)
        extent,=values(r'Start\+Dir\*([\d.]+)',probe)
        for half in (95.,195.,243.):
            for direction in (1.,-1.):
                edge=direction*(half-inset+depth)
                self.assertEqual(edge,direction*half)
                for gap in (0.,35.,114.,249.,251.):
                    obstacle=direction*(half+gap)
                    self.assertEqual(swept((obstacle-edge,), (direction*extent,), (0.,)),gap<=250.)


if __name__ == '__main__':
    unittest.main()
