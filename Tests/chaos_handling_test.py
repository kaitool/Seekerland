"""Input curves, prediction cadence and the on-engine test protocol."""
import math
from pathlib import Path
import re
import unittest

SRC = Path(__file__).resolve().parents[1] / "Source/Seekerland"
CAR = (SRC / "SLChaosCar.cpp").read_text()
RIDE = (SRC / "SLRide.inl").read_text()
FIELD = (SRC / "SLField.cpp").read_text()
TRIAL = (SRC / "SLChaosTrial.inl").read_text()


class Handling(unittest.TestCase):
    def test_stick_response(self):
        self.assertIn("EInputFunctionType::LinearFunction", CAR)
        lo, hi = map(float, re.search(r"Precision=FMath::Lerp\(([.\d]+),([.\d]+),", CAR).groups())
        self.assertIn("Stick*FMath::Lerp(Precision,1.,FMath::Abs(Stick))", CAR)
        self.assertTrue(0 < hi < lo < 1)
        for scale in [hi, (hi+lo)/2, lo]:
            samples = [x*(scale+(1-scale)*abs(x)) for x in (i/100 for i in range(-100,101))]
            self.assertEqual((samples[0], samples[100], samples[-1]), (-1, 0, 1))
            self.assertTrue(all(a < b for a, b in zip(samples, samples[1:])))
            self.assertGreater(samples[130], .3**2)
            for a, b in zip(samples, reversed(samples)):
                self.assertAlmostEqual(a, -b)

    def test_limiter_and_creep(self):
        self.assertIn("Halt || Hand?0.:FMath::Sqrt(Demand", CAR)
        for slow in (False, True):
            ramp = 34 if slow else 72
            for pedal in (0., .05, .1, .5, 1.):
                def force(over):
                    value = pedal*min(1., max(0., -over/ramp))
                    return math.sqrt(value*(.34 if slow else 1.))**2
                self.assertAlmostEqual(force(-ramp), pedal*(.34 if slow else 1.))
                self.assertAlmostEqual(force(-ramp/2), force(-ramp)*.5)
                self.assertEqual(force(0), 0.)
                self.assertEqual(force(10), 0.)

    def test_handbrake_and_rain(self):
        self.assertIn("FMath::Square(FMath::Clamp(Grip,", CAR)
        self.assertIn("Rear && Hand!=HandActive", CAR)
        self.assertIn("SetABSEnabled(I,!Hand)", CAR)
        self.assertIn("SetTractionControlEnabled(I,!Hand)", CAR)
        self.assertIn("HandActive=Hand", CAR)
        self.assertIn("Friction*(Rear && Hand?.64:1.)", CAR)
        self.assertIn("Check.RearSlide && Change", TRIAL)
        self.assertIn("Speed*.036>=48.", TRIAL)
        self.assertIn("Distance<Check.Dry*.98", TRIAL)
        self.assertIn("Check.PassIndex<2?EPhase::Measure:EPhase::Lever", TRIAL)

    def test_prefetch_is_local_and_bounded(self):
        warm = RIDE.split("void WarmDoor(",1)[1].split("TArray<",1)[0]
        self.assertIn("FDoorLoad Prefetch[2]", RIDE)
        self.assertIn("ClosestGap=1450.", RIDE)
        self.assertIn("S.WarmDoor(ClosestModel,Now)", RIDE)
        self.assertLess(warm.index("Now>Slot.Until"), warm.index("if(Ready"))
        self.assertIn("Now<NextDoorLoad", warm)
        self.assertEqual(warm.count("ASLChaosCar::Preload(Model)"), 1)

    def test_stationary_and_fast_sampling(self):
        sample = RIDE.split("void SampleWalkers(",1)[1].split("for(auto& Item",1)[0]
        window = float(re.search(r"NextWalkerSample=Now\+([.\d]+)", sample)[1])
        jump = float(re.search(r"Square\(([.\d]+)\)", sample)[1])
        self.assertIn("NextWalkerSample-Now<=", sample)
        def count(speed):
            refresh = -1
            position = 0
            hits = 0
            for frame in range(120):
                t = frame/120
                if t >= refresh or t*speed-position >= jump:
                    hits += 1
                    refresh, position = t+window, t*speed
            return hits
        self.assertLessEqual(count(0), 14)
        self.assertGreater(count(300/.036), count(0))
        self.assertGreater(count(0), 10)

    def test_short_contact_loss_keeps_jump_separate_from_parking(self):
        window = RIDE.split("}else if(S.JumpUntil>=0.", 1)[1].split("}else if(S.BodyRoll.Duration", 1)[0]
        self.assertIn("Use && WantsJump && S.Chaos.IsValid()", window)
        self.assertIn("S.JumpUntil=Time+.65", window)
        self.assertIn("Use || !Sim || Time>S.JumpUntil", window)
        self.assertIn("FMath::Abs(Sim->Velocity.Z)<125.", window)
        self.assertIn("Floor(W,Vehicle->GetActorLocation(),Road,Surface,27.)", window)
        self.assertIn("if(Upright && Level)", window)
        self.assertIn("JumpOff(S,W,P,PC,Sim->Velocity,false)", window)
        self.assertNotIn("S.StopToExit=!", window)
        self.assertEqual(RIDE.count("S.Coasting=false;\n    S.JumpUntil=-1.;"), 2)

    def test_fire_observation_includes_a_delayed_real_impact(self):
        trial = (SRC / "SLRoadTrial.inl").read_text()
        watch = trial.split("if(!Run.Fire && Run.Stage>=3 && Run.Stage<=6 && V.Ignited)", 1)[1]
        self.assertIn('TEXT("SL.EngineFire")).Num()==2', watch.split("if(Run.Stage==2)", 1)[0])
        self.assertIn("Run.Broke && Run.Fire && Run.Extinguished && Run.Air", trial)
        self.assertIn('TEXT("SL.EngineFire")).IsEmpty()', trial)
        self.assertEqual(trial.count("Run.Fire="), 1)
        for onset in [3,4,5,6,None]:
            live = False
            for stage in range(3,8):
                components = 2 if onset is not None and onset <= stage < 7 else 0
                if not live and 3 <= stage <= 6 and components:
                    live = components == 2
            self.assertEqual(live, onset is not None)

    def test_distant_poses_only(self):
        self.assertGreaterEqual(FIELD.count("FTimerManagerTimerParameters{true,true,"), 2)
        self.assertIn("Near && Active && Fit && !Displaced", FIELD)
        self.assertIn("Pose->SetComponentTickInterval(Reduced?.045f:0.f)", FIELD)
        self.assertIn("Pose->SetComponentTickInterval(Reduced?.0625f:0.f)", FIELD)
        self.assertNotIn("Owner->SetActorTickInterval", FIELD)


if __name__ == "__main__":
    unittest.main()
