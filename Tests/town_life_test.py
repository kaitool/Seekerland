"""Source contracts and numerical checks for the street actors. No Unreal or Fab data required."""
from pathlib import Path
import math
import random
import re
import unittest


ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "Source" / "Seekerland"
TOWN = (SRC / "SLTownLife.inl").read_text(encoding="utf-8")
RUN = (SRC / "SLRunner.cpp").read_text(encoding="utf-8")
CONFIG = (ROOT / "Config" / "DefaultEditor.ini").read_text(encoding="utf-8").splitlines()


def numbers(pattern):
    return tuple(map(float, re.search(pattern, TOWN).groups()))


class TownLife(unittest.TestCase):
    def test_personal_clock_survives_actor_reuse(self):
        for token in ("Routine.Paused=S.Clock.Paused", "S.Clock.Paused=Routine.Paused",
                      "S.Clock.Paused=Diary[S.Route].Paused", "Clock=Now-S.Clock.Paused+R.Offset",
                      "FMath::Fmod(Clock,Routine.Period)", "Routine.AlertUntil>Entry",
                      "Routine.Welcome", "S.StopAmbient()", "Style[Partner]!=Style[I]"):
            self.assertIn(token, TOWN)
        for name in ("MatteGrocer", "WabernReader", "DepotGuest", "MuseumGuide"):
            self.assertEqual(TOWN.count('"SL.' + name + '"'), 1)
        self.assertIn("Diary.AddDefaulted_GetRef().SetUp(Routes.Last(),Name)", TOWN)
        self.assertNotIn("FMath::Fmod(.237*Id", TOWN)

    def test_closed_timetable(self):
        # Reconstruct the acceleration integral for long and very short walks.
        count = int(numbers(r"int32 Visits=(\d+)")[0])
        self.assertEqual(count, 6)
        cap, = numbers(r"Visit.Duration=Length/Visit.Speed\+FMath::Min\(([\d.]+),")
        self.assertEqual(cap, numbers(r"Ramp=FMath::Min\(([\d.]+),Leg")[0])
        trim, limit = numbers(r"Trim=FMath::Min\(([\d.]+),([\d.]+)/")
        base, spread = numbers(r"Visit.Speed=R.Speed\*\(([\d.]+)\+([\d.]+)\*Timing")
        self.assertIn("Routine.Day[(Part+1)%FRoutine::Visits]", TOWN)
        self.assertIn("FMath::Clamp(D/(Leg-Ramp),0.,1.)", TOWN)
        rng = random.Random(742)
        for run in (1.01, 77, 240, 367, 499, 1270, 1640, 2845):
            for _ in range(140):
                speed = rng.uniform(97, 130)
                stops = [0., 1.]
                for i in range(2, count):
                    inset = min(trim, limit / run) * rng.random()
                    stops.append(1 - inset if i % 2 else inset)
                for start, end in zip(stops, stops[1:] + stops[:1]):
                    v = speed * (base + spread * rng.random())
                    duration = run * abs(end - start) / v
                    leg = duration + min(cap, duration)
                    ramp = min(cap, leg / 2)
                    previous = 0.
                    for k in range(17):
                        t = leg * k / 16
                        left = leg - t
                        if t < ramp:
                            d = .5 * t * t / ramp
                        elif left < ramp:
                            d = leg - ramp - .5 * left * left / ramp
                        else:
                            d = t - .5 * ramp
                        fraction = d / (leg - ramp)
                        self.assertGreaterEqual(fraction, previous)
                        self.assertLessEqual(fraction, 1.)
                        previous = fraction
                    self.assertAlmostEqual((leg - ramp) * v, run * abs(end - start))
                    self.assertAlmostEqual(start + previous * (end - start), end)

    def test_only_exposed_jobs_seek_cover(self):
        sky = (SRC / "SLWeather.h").read_text(encoding="utf-8")
        self.assertIn("+ 232.0, 420.0", sky)
        outdoor = TOWN.split("if(Routine.Outdoors){", 1)[1].split("if(Routine.AlertUntil", 1)[0]
        self.assertIn("Seconds+232.,420.", outdoor)
        self.assertIn("SLWeather::AtPhase", outdoor)
        self.assertEqual(TOWN.count("Kind=Motion::Cover"), 1)
        self.assertIn("Kind=Motion::Cover", outdoor)
        self.assertNotIn("Outdoors=true", TOWN.split('"SL.MatteGrocer"')[1].split("Job(")[0])

    def test_contact_window(self):
        beats = numbers(r"Beat=Hand\?([\d.]+):([\d.]+);")
        waits = numbers(r"Next=Now\+\(Hand\?([\d.]+):([\d.]+)\)")
        swing, stagger = numbers(r"Swing\?([\d.]+):Move==EMove::Stagger\?([\d.]+)")
        for fps in (20, 24, 30, 45, 60, 75, 90, 120, 144):
            for i in (0, 1):
                hit = math.ceil(beats[i] * fps)
                follow = math.ceil(waits[i] * fps) + math.ceil(beats[1-i] * fps)
                self.assertLess(hit / fps, swing)
                self.assertGreaterEqual((follow - hit) / fps, stagger)
        action = TOWN.split("Impact=Now+Beat", 1)[1].split("struct FTownLife", 1)[0]
        self.assertLess(action.index("Late>.21"), action.index("LineTraceTestByChannel"))
        self.assertLess(action.index("if(!Body) return"), action.index("PlayContactSound"))
        self.assertEqual(action.count("PlayContactSound("), 1)
        self.assertIn("Start(WitnessBody,EMove::Flinch", action)
        self.assertIn("FMath::Clamp(T-Beat", TOWN)
        self.assertIn("Sampled?&Sample:nullptr", TOWN)

    def test_contact_cook_contract(self):
        clips = RUN.split("void ASLRunner::RequestContactClips()", 1)[1].split("bool ASLRunner::ContactPose", 1)[0]
        paths = re.findall(r'FSoftObjectPath\(TEXT\("([^"]+)"', clips)
        expected = ["H2H_PunchCombo01", "H2H_PunchCombo02", "Paired_PushShove_Vic",
                    "foley_punch_01", "foley_punch_02", "foley_punch_03"]
        self.assertEqual([p.rsplit(".", 1)[1] for p in paths], expected)
        for path in paths:
            package, asset = path.split(".")
            self.assertEqual(package.rsplit("/", 1)[1], asset)
            self.assertEqual(CONFIG.count("+Map=" + package), 1, package)
        for token in ("GetNetMode()!=NM_Standalone", "RequestAsyncLoad", "CreateWeakLambda"):
            self.assertIn(token, clips)
        for token in ("TryLoad(", "LoadObject<", "WaitUntilComplete(", "LoadSynchronous("):
            self.assertNotIn(token, clips)
        for token in ("Sequence->GetBoneTransform(", "Take.Peak=Index", "Strip.Peak+Seconds*Strip.Hz",
                      "if(!Strip.Ready)return false", "ContactAssets[Take]=nullptr"):
            self.assertIn(token, RUN)


if __name__ == "__main__":
    unittest.main()
