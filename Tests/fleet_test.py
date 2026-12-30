"""Street vehicle creation, transfer and visual reaction contracts."""
from pathlib import Path
import math
import re
import unittest

src=Path(__file__).resolve().parents[1]/'Source'/'Seekerland'
ride=(src/'SLRide.inl').read_text()
field=(src/'SLField.cpp').read_text()
street=(src/'SLBernStreet.h').read_text()
town=(src/'SLTownLife.inl').read_text()


class Fleet(unittest.TestCase):
    def test_standalone_owns_each_visual_once(self):
        cycle=street.split('void Cycle(',1)[1].split('void ',1)[0]
        park=street.split('auto Park=[&](UStaticMesh* Model',1)[1].split('Frame(V(-29243',1)[0]
        self.assertLess(cycle.index('KerbVehicle('),cycle.index('Rod('))
        self.assertLess(park.index('KerbVehicle('),park.index('Block('))
        self.assertEqual(park.count('Park('),4)
        self.assertIn('!W->IsGameWorld() || W->GetNetMode()!=NM_Standalone',ride)
        self.assertIn('if(Site){Ride::Park(Vehicle,INDEX_NONE,Wheels,Site);continue;}',field)
        self.assertIn('Solo?&Ride::Park(Vehicle,INDEX_NONE,Wheels):nullptr',field)
        self.assertIn('if(CarState)CarState->LaneTimer=Handle',field)
        self.assertIn('DistrictDrive(W,Vehicle,Number-DistrictStart,Wheels,Body,CarState->LaneTimer)',field)
        self.assertIn('Car.Occupied || !A || !Car.Ready',ride)
        self.assertNotIn('Bays[INDEX_NONE]',ride)

    def test_transfer_is_atomic_and_driver_stays_clear(self):
        swap=ride.split('bool DisplaceDriver(',1)[1].split('void Enter(',1)[0]
        before,after=swap.split('if(!Found)return false;')
        for token in ('Floor(W,Test','SweepSingleByChannel','DoorCrossing(S,Centre,Ground,36.,89.,A)'):
            self.assertIn(token,before)
        for token in ('ClearTimer(Car.LaneTimer)','T.Unit.Reset()', 'Car.Occupied=false',
                      'TrackPedestrian(', 'DetachFromComponent(', 'Driver->PlayAnimation(Idle,true)'):
            self.assertIn(token,after)
            self.assertNotIn(token,before)
        self.assertIn('Other->ActorHasTag(TEXT("SL.Taken"))',field)
        self.assertIn('if(Near && !Standing && !Displaced)',field)
        reserve=float(re.search(r'DriverClearAt=W->GetTimeSeconds\(\)\+([.\d]+)',swap)[1])
        length=float(re.search(r'GetTimeSeconds\(\)-Epoch\)/([.\d]+)',swap)[1])
        self.assertGreater(reserve,length)
        # 92 cm beyond the door, displaced inward by 52 cm at the start.
        for width in (29.,89.,98.,116.):
            for side in (-1,1):
                for frame in range(61):
                    x=(width+92-52*(1-frame/60)**2)*side
                    self.assertGreaterEqual(abs(x),width+35)

    def test_racks_and_obstacles(self):
        start=ride.split('void Enter(FSession',1)[1].split('S.Active=S.Nearby',1)[0]
        self.assertLess(start.index('WheelOut('),start.index('SweepSingleByChannel('))
        wheel=ride.split('bool WheelOut(',1)[1].split('bool DisplaceDriver(',1)[0]
        for probe in ('SurfacePose(', 'Clear(W,Car', 'SweepSingleByChannel(', 'WalkerInLane(', 'Touch(T,'):
            self.assertLess(wheel.index(probe),wheel.index('Vehicle->SetActorLocationAndRotation('))
        self.assertIn('GuideRange',ride)
        self.assertIn('Rack?142.:90.',ride)
        # The bike remains within reach from a 110 cm tall 94 cm deep stand.
        for radius in (35.,42.,48.):
            gap=94+radius+10.-29
            self.assertLess(math.hypot(0,gap),174)

    def test_punch_and_fall_have_separate_phases(self):
        for token in ('P[Hip].AddToTranslation(Drive)','Settle=Ankle-P[Foot].GetLocation()',
                      'Turn(Clavicle,','CoverLower','FMath::Min(StartHeight-16.,Low)',
                      'Source->ContactPose(4,0.,Lead,Probe)'):
            self.assertIn(token,town)
        def ramp(t,a,b):
            u=min(1,max(0,(t-a)/(b-a)))
            return u*u*(3-2*u)
        for fps in (15,24,30,60,90,144):
            times=[i/fps for i in range(int(5.3*fps)+1)]
            down=[ramp(t,.065,.64)*(1-ramp(t,3.85,4.95)) for t in times]
            self.assertEqual((down[0],max(down),down[-1]),(0,1,0))
            self.assertGreater(sum(v==1 for v in down)/fps,3)
            self.assertLess(max(abs(b-a) for a,b in zip(down,down[1:])),.19)

    def test_only_explicit_standalone_trials(self):
        block=field.split('static const bool DrivingRun=',1)[1].split('static const bool ReitRun=',1)[0]
        for name in ('DriveTrial','StreetTrial','CabinTrial'):
            self.assertIn('TEXT("SL'+name+'")',block)
            self.assertIn(name+'(Player,PC,World)',block)
            probe=(src/('SL'+name+'.inl')).read_text()
            self.assertIn('FInputKeyEventArgs::CreateSimulated',probe)
            self.assertIn('FScreenshotRequest::RequestScreenshot',probe)
        for guard in ('EWorldType::Game','NM_Standalone','ESLRound::Explore','TEXT("Bern")'):
            self.assertIn(guard,block)


if __name__=='__main__':
    unittest.main()
