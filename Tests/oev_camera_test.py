"""Transit camera geometry and handoff. Run python3 -B Tests/oev_camera_test.py."""
import math
from pathlib import Path
import re
import unittest

SRC = Path(__file__).resolve().parents[1] / 'Source' / 'Seekerland'
RIDE, TRIP, RUNNER, ARM, CAB, SERVICE, BUS, STREET = [
    (SRC / name).read_text(encoding='utf-8') for name in
    ('SLRide.inl', 'SLTramRide.inl', 'SLRunner.cpp', 'SLRunner.h', 'SLTramCab.inl',
     'SLTramService.inl', 'SLBus.inl', 'SLBernStreet.h')]
LOOK = TRIP.split('static FRotator PlatformLook(')[1].split('void Leave(')[0]
AISLE = (SRC / 'SLAisle.inl').read_text()


def numbers(pattern, source):
    match = re.search(pattern, source)
    if not match:
        raise AssertionError('Missing expression ' + pattern)
    return tuple(map(float, match.groups()))


PAD, WIDTH, HEIGHT = numbers(r'Screen->SetBoxExtent\(FVector\(X\+([\d.]+),([\d.]+),([\d.]+)\)', RIDE)
RADIUS, = numbers(r'Arm->ProbeSize = (\d+)', RUNNER)
EXTRA, = numbers(r'ProbeSize\+([\d.]+)f', LOOK)
PITCH, = numbers(r'FRotator Look\(([-\d.]+),', LOOK)
CAP, WEIGHT = numbers(r'Min\(Free,([\d.]+)\)-([\d.]+)\*FMath::Abs\(Angle\)', LOOK)
ANGLES = tuple(map(float, LOOK.split('for(double Angle:{')[1].split('}')[0].split(',')))


def choose(offset, side, arm, shoulder, wall=0):
    """Local platform. Y points away from the car. Optional end wall at +/- 90 cm."""
    length = math.hypot(arm, shoulder)
    best = (-1.,)
    for angle in ANGLES:
        yaw = math.radians(side*90 + angle)
        a = -arm * math.cos(math.radians(PITCH))
        dx = a*math.cos(yaw) - shoulder*math.sin(yaw)
        dy = side*(a*math.sin(yaw) + shoulder*math.cos(yaw))
        gap = offset-WIDTH-RADIUS-EXTRA
        fraction = min(1., gap/max(-dy, .001), (90-RADIUS-EXTRA)/max(wall*dx, .001))
        free = fraction*length
        score = min(free, CAP) - WEIGHT*abs(angle)
        if score > best[0]:
            best = (score, free, angle, dy*fraction, dx*fraction)
        if fraction >= 1 or free >= CAP:
            break
    return best[1:]


class TransitCamera(unittest.TestCase):
    def test_first_frame(self):
        leave = TRIP.split('void Leave(')[1].split('bool Platform(')[0]
        order = ['SetRelativeTransform(J.MeshHome)', 'SetActorLocation(Target',
                 'bDoCollisionTest=J.ArmProbe', 'SetControlRotation(J.Facing)',
                 'SnapAfterRide()', 'SL_EXIT_CAMERA line=', 'SetViewTarget(']
        self.assertEqual([leave.index(x) for x in order], sorted(leave.index(x) for x in order))
        self.assertIn('void SnapAfterRide();', ARM)
        snap = RUNNER.split('void USLFollowArm::SnapAfterRide()')[1].split('\n}', 1)[0]
        self.assertLess(snap.index('Recovery=seeker::BoomRecovery{}'),
                        snap.index('UpdateDesiredArmLocation(bDoCollisionTest,false,false,0.f)'))
        self.assertIn('J.ArmProbe=P->Arm->bDoCollisionTest;', TRIP)
        self.assertLess(TRIP.index('Ride::Contact(Fleet'), TRIP.index('J.Facing=PlatformLook('))
        exit_code = TRIP.split('if(Platform(W,P,Run,Landing))')[1].split('Leave(J,PC,Landing)')[0]
        self.assertIn('J.Facing=PlatformLook(P,Landing,J.Facing)', exit_code)
        self.assertNotIn('Sitting', exit_code)

    def test_moving_hulls(self):
        camera = RIDE.split('if(X>=269.)')[1].split('T.CameraHull=Screen')[0]
        self.assertIn('SetCollisionResponseToAllChannels(ECR_Ignore)', camera)
        self.assertIn('SetCollisionResponseToChannel(ECC_Camera,ECR_Block)', camera)
        self.assertNotIn('ECC_Pawn', camera)
        active = RIDE.split('if(auto* Screen=T.CameraHull.Get())')[1].split('if(auto* Guard=')[0]
        self.assertNotIn('MovingUntil', active)
        self.assertIn('T.Tracked &&', active)
        off, on = numbers(r'Enabled\?([\d.]+):([\d.]+)', active)
        self.assertGreater(off, on)
        # Include the longest car camera, bus nose, probe and one timer step.
        delta = float(re.search(r'CruiseDelta=([\d.]+)/.036', SERVICE)[1])/.036
        self.assertGreater(on, 751 + 590 + PAD + RADIUS + (829+delta)*.12)
        self.assertGreaterEqual(PAD, max((829+delta)*.12, 313-269+(745+delta)*.10))
        self.assertGreaterEqual(2*HEIGHT, 330)
        self.assertGreaterEqual(WIDTH, 124)
        self.assertIn('ObserveTraffic(Car,590.,124.,158.)', BUS)
        self.assertIn('ObserveTraffic(Car,269.,124.,155.)', STREET)
        self.assertIn('Centre+(3-K)*538.', STREET)
        # On departure the boom must stay protected through each articulation.
        for sign in (-1, 1):
            for step in range(0, 1883, 15):
                nearest = min(abs(sign*step + (3-k)*538) for k in range(7))
                self.assertLess(nearest, 269 + PAD)

    def test_both_platform_sides_and_shoulders(self):
        self.assertIn('Arm->SocketOffset-FVector(Arm->TargetArmLength,0,0)', LOOK)
        self.assertIn('P->bCloseView', LOOK)
        for side in (-1, 1):
            for shoulder in (-38, 38):
                for offset in (240, 292, 364, 435):
                    for arm in (110, 255, 358, 420):
                        free, yaw, dy, _ = choose(offset, side, arm, shoulder)
                        self.assertGreaterEqual(free, min(245, arm))
                        self.assertGreater(offset+dy, WIDTH + RADIUS)
                        self.assertLess(abs(yaw), 90)
                        if offset == 435:
                            self.assertEqual(yaw, 0)
                for wall in (-1, 1):
                    free, _, dy, dx = choose(240, side, 358, shoulder, wall)
                    self.assertGreater(free, 210)
                    self.assertLess(wall*dx, 0)
                    self.assertGreater(240+dy, WIDTH + RADIUS)

    def test_visibility_and_exit(self):
        enter = TRIP.split('bool Enter(',1)[1].split('bool Update(',1)[0]
        self.assertLess(enter.index('J.WasHidden=P->IsHidden()'),enter.index('P->BeginCabinRide()'))
        self.assertIn('SetCabinHidden(true)',RUNNER.split('void ASLRunner::BeginCabinRide()',1)[1].split('\n}',1)[0])
        hide = RUNNER.split('void ASLRunner::SetCabinHidden(',1)[1].split('\n}',1)[0]
        self.assertIn('SetActorHiddenInGame(Hide)',hide)
        self.assertIn('Human->SetActorHiddenInGame(Hide)',hide)
        active = TRIP.split('bool Update(',1)[1]
        self.assertEqual(re.findall(r'P->SetCabinHidden\((.*?)\);',active),['true'])
        self.assertIn('PlaySeat(60,false)',active)
        self.assertIn('PlaySeat(61,false)',active)
        leave = TRIP.split('void Leave(',1)[1].split('bool Platform(',1)[0]
        self.assertLess(leave.index('P->SetCabinHidden(J.WasHidden)'),leave.index('PC->SetViewTarget('))
        trial=(SRC/'SLCabinTrial.inl').read_text()
        self.assertIn('TEXT("SLBusOnly")',trial)
        self.assertIn('BusOnly && !Line->Bus',trial)
        self.assertIn('if(!Enabled || !World',trial)

    def test_seated_view_through_both_window_panes(self):
        self.assertIn('for(double U:{-184.,-75.,184.})', CAB)
        self.assertIn('Face(ShopPane,V(U+5,112*S,115),V(U+122,112*S,115)', CAB)
        self.assertIn('B.Face(ShopPane,V(L+5,114*S,119)',BUS)
        self.assertIn('-215.,215.', SERVICE)
        offset,z=numbers(r'SeatedEye\(J.SeatX\+EyeOffset,([\d.]+)\*SeatSide\(J\),([\d.]+)\)',TRIP)
        bus_back,bus_mid,bus_end,rail_back,rail_front=numbers(
            r'EyeOffset=Run.Bus\?\(J.SeatX==-184.\?([\d.]+):J.SeatX<0.\?([\d.]+):([\d.]+)\):J.SeatX<-120.\?([\d.]+):([\d.]+)',TRIP)
        yaw,pitch = numbers(r'J.Window\*=-1.;J.Yaw=J.Window\*([\d.]+);J.Pitch=([-\d.]+)',TRIP)
        fov, = numbers(r'SetFieldOfView\(([\d.]+)f\)',TRIP)
        half = math.tan(math.radians(.5*fov))
        for x,glass,lo,hi,bottom,top,support in (
                (184+bus_end,114,128,260,119,214,47),
                (-184+bus_back,114,-262,-132,119,214,47),
                (-94+bus_mid,114,-123,0,119,214,47),
                (-184+rail_back,112,-249,-132,115,215,59),
                (-75+rail_front,112,-122,-5,115,215,59),
                (184+rail_front,112,132,249,115,215,59)):
            self.assertTrue(74 <= z-89 <= 84)
            self.assertGreater(offset-support,12)
            self.assertGreater(glass-offset,30)
            for side in (-1,1):
                for accel in (-215.,0.,215.):
                    # Trace centre and corner rays of the perspective frustum,
                    # including spring deflection under full service braking.
                    a = math.radians(yaw*side)
                    b = math.radians(pitch-accel*.003*.48)
                    for lateral in (-half,0,half):
                        for vertical in (-half*9/16,0,half*9/16):
                            flat = math.cos(b)-vertical*math.sin(b)
                            dx = flat*math.cos(a)-lateral*math.sin(a)
                            dy = flat*math.sin(a)+lateral*math.cos(a)
                            dz = math.sin(b)+vertical*math.cos(b)
                            dist = (glass-offset)*side/dy
                            self.assertGreater(dist,0)
                            self.assertTrue(lo < x-accel*.009*.48+dx*dist < hi)
                            self.assertTrue(bottom < z+dz*dist < top)

    def test_car_local_motion_and_rapid_view_changes(self):
        self.assertIn('P->AttachToActor(Car,FAttachmentTransformRules::KeepWorldTransform)',TRIP)
        self.assertLess(TRIP.index('P->DetachFromActor('),TRIP.index('P->SetActorLocation(Target'))
        self.assertIn('J.Sitting && !J.Rising?1.:0.',TRIP)
        self.assertIn('J.View->GetRootComponent()->SetRelativeLocationAndRotation(',TRIP)
        self.assertIn('ShiftYaw=FRotator::NormalizeAxis(LensYaw-Yaw)',TRIP)
        rate, = numbers(r'ShiftTime\+Dt\*([\d.]+)',TRIP)
        lift, = numbers(r'J.Sitting && !J.Rising\?1.:0.,Dt,([\d.]+)',TRIP)
        self.assertLessEqual(rate,1.25)
        norm = lambda deg: (deg+180)%360-180
        smooth = lambda a: a*a*(3-2*a)
        for bus in (False,True):
            for hz in (15,30,60,144):
                yaw, side, seated = 86., 1., 0.
                # Interrupt the first turn with another window change,
                # sit down mid-turn, change windows seated, then stand up.
                for target,window,sit,duration in ((-86,-1,0,.21),(86,1,0,.19),
                        (86,1,1,1.),(-86,-1,1,1.),(86,1,1,.7),(86,1,0,1.)):
                    dyaw,dside = norm(yaw-target),side-window
                    for tick in range(1,math.ceil(hz*duration)+1):
                        rest = 1-smooth(min(1.,tick*rate/hz))
                        old = yaw
                        yaw,side = norm(target+dyaw*rest),window+dside*rest
                        self.assertLessEqual(abs(norm(yaw-old)),1.5*180*rate/hz+.001)
                        seated += max(-lift/hz,min(lift/hz,sit-seated))
                        a = smooth(min(1,seated/.72))
                        b = smooth(max(0,(seated-.55)/.45))
                        x = (-32 if bus else -47)*(1-a)+(-82 if bus else -69)*a
                        y = (16 if bus else 23)*(1-b)+74*side*b
                        for sign in (-1,1):
                            pole = (-35,47*sign) if bus else (-14,59*sign)
                            self.assertGreater(math.dist((x,y),pole),30)
                        self.assertGreater(math.hypot(x+151,y),45)
                self.assertAlmostEqual(yaw,86.)
                self.assertAlmostEqual(seated,0.)


class Aisles(unittest.TestCase):
    def test_end_to_end_and_articulation(self):
        pitch,half,bus,cab=numbers(
            r'CoachPitch=([\d.]+),HalfCoach=([\d.]+),BusEnd=([\d.]+),CabEnd=([\d.]+)',AISLE)
        self.assertEqual(pitch,2*half)
        self.assertLess(bus+35,439)
        self.assertLess(cab+35,246)
        self.assertIn('Service->Coaches[K]=Car',STREET)
        self.assertIn('Shell.OpenSaloon=true',STREET)
        self.assertIn('J.View->AttachToActor(Unit',AISLE)
        self.assertIn('P->AttachToActor(Unit',AISLE)
        self.assertIn('FQuat::Slerp',AISLE)
        self.assertIn('J.Run->Coach(J.Coach+Direction)',AISLE)
        for dt in (.12,1/30,1/144):
            for sign in (-1,1):
                limit=3*pitch+cab
                x=-sign*limit
                visited=[]
                while True:
                    coach=3+math.floor((x+half)/pitch)
                    self.assertLessEqual(abs(x-(coach-3)*pitch),half+.001)
                    if not visited or visited[-1]!=coach:
                        visited.append(coach)
                    if sign*x>=limit:break
                    x=sign*min(limit,sign*x+302*dt)
                self.assertEqual(visited,list(range(7))[::sign])
        # Reconstruct both sides of one articulation with independently
        # rotated frames and a lateral offset from the nominal track centre.
        start,=numbers(r'const double T=FMath::SmoothStep\(([\d.]+),',AISLE)
        for bend in (-.35,-.15,.05,.22,.4):
            axis=complex(math.cos(bend),math.sin(bend))
            origin=half*(1+axis)+7j
            def eye(x):
                t=(abs(x)-start)/(pitch-2*start)
                t=t*t*(3-2*t)
                if x>0:
                    a,b,angle=x,origin+axis*(x-pitch),bend*t
                else:
                    a,b,angle=origin+axis*x,x+pitch,bend*(1-t)
                return a+t*(b-a)+23j*complex(math.cos(angle),math.sin(angle))
            self.assertLess(abs(eye(half-.001)-eye(.001-half)),.003)

    def test_seat_choice_and_reserved_passenger(self):
        self.assertIn('J.SeatX==-184. && J.Coach==3?J.Run->Side()',AISLE)
        self.assertIn('J.Sitting && !J.Rising',TRIP)
        self.assertIn('!J.Sitting && J.SeatAlpha<.01',AISLE)
        for bus in (False,True):
            mid=-94 if bus else -75
            for x in range(-401 if bus else -269,402 if bus else 270):
                selected=-184 if x<(mid-184)/2 else 184 if x>(mid+184)/2 else mid
                self.assertEqual(abs(selected-x),min(abs(row-x) for row in (-184,mid,184)))

    def test_deliberate_jump_restores_movement_first(self):
        for token in ('EKeys::Enter','EKeys::LeftShift','EKeys::RightShift',
                      'Gamepad_LeftThumbstick','Gamepad_RightShoulder'):
            self.assertIn(token,TRIP.split('const bool Jump=',1)[1].split('if(Jump',1)[0])
        jump=AISLE.split('static bool JumpCabin',1)[1]
        before=jump.split('Leave(J,PC,Start+Lift)',1)[0]
        self.assertIn('Sign!=J.Run->Side()',before)
        self.assertIn('J.Run->LastSpeed*Carry',before)
        self.assertGreaterEqual(before.count('DoorCrossing('),2)
        self.assertGreaterEqual(before.count('Ride::Floor('),3)
        self.assertGreaterEqual(before.count('SweepTestByChannel('),2)
        self.assertIn('K<=5',before)
        self.assertLess(jump.index('Leave(J,PC'),jump.index('P->BailOut(Velocity)'))
        self.assertNotIn('DetachFromActor(',before)
        for speed in (-995,995):
            for carry in (.87,.58,.32):
                self.assertLess(math.hypot(carry*speed,188),1150)
                for height in (-50,0,18):
                    t=(238+math.sqrt(238**2-2*980*height))/980
                    self.assertAlmostEqual(238*t-490*t*t,height)
                    self.assertGreater(181+188*t,220)

    def test_late_crossing_can_make_contact(self):
        for body,decel in ((BUS,180),(STREET.split('inline void CityTram(',1)[1],160)):
            self.assertLess(body.index('Limit=Free'),body.index('SL.TramPassenger'))
            self.assertIn('FMath::Min(Limit,Speed*Dt)',body)
            self.assertIn('ApproachSpeed(',body)
            # A pedestrian enters the lane a metre ahead. At 20 km/h even
            # immediate braking cannot stop before the front crosses them.
            for dt in (.1,1/60,1/144):
                distance,speed=0.,20/.036
                while speed>0.:
                    speed=max(0.,speed-dt*decel)
                    distance+=speed*dt
                self.assertGreater(distance,100.)
        self.assertIn('Touch(T,Foot,FVector::ForwardVector,Bounds,Motion-Delta)',RIDE)

    def test_station_train_and_access(self):
        field=(SRC/'SLField.cpp').read_text()
        path=SERVICE.split('inline FNorthLine StationShuttle()',1)[1].split('struct FTramRun',1)[0]
        self.assertIn('FBuilder::RailY(3,X)+457.',path)
        self.assertIn('Rows[J][4]+Width[J]',path)
        self.assertIn('Train && Clock->GetNetMode()!=NM_Standalone',STREET)
        self.assertIn('Run[Train?3:South?1:0]=Service',STREET)
        self.assertIn('Row<2 && SharedLine==5?3:',field)
        self.assertIn('LineHit=5',field)
        self.assertIn('Run.Train?44.:0.',TRIP)
        self.assertIn('V(0,0,Train?44.:0.)',SERVICE)
        for z in (4090,4076.5):
            self.assertLess(abs(z-(4036+44)),40)
        trial=(SRC/'SLCabinTrial.inl').read_text()
        self.assertIn('SLTrainOnly',trial)
        self.assertIn('Test.Visited!=(Line->Bus?8:127)',trial)
        self.assertIn('EStage::Land',trial)


if __name__ == '__main__':
    unittest.main()
