"""Street reactions and resident route checks. No client or game build required."""
from pathlib import Path
import math
import re
import unittest

if __package__:
    from . import riverside_test as bern
else:
    import riverside_test as bern

SRC = Path(__file__).resolve().parents[1] / "Source" / "Seekerland"
AI = (SRC / "SLStreetEncounter.inl").read_text()
TOWN = (SRC / "SLTownLife.inl").read_text()
CITY = (SRC / "SLField.cpp").read_text()
WALKS = (SRC / "SLWalkGuide.inl").read_text()
OUTDOOR = {"MarktErrand": "MarktTurns", "MarktWindow": "MarktTurns",
           "BollwerkCommuter": "ReitPath", "NeuengasseReader": "NeuengasseTurns",
           "SpitalLunch": "PassageSouth"}


def values(source, pattern):
    return tuple(map(float, re.search(pattern, source).groups()))


def pairs(points):
    return zip(points, points[1:])


def outdoor_route(name):
    data = TOWN.split('Job(TEXT("SL.'+name+'")', 1)[1].split(';', 1)[0]
    return [tuple(map(float, p.split(','))) for p in re.findall(r"\{([-,.\d]+)\}", data)]


class FirstResponse(unittest.TestCase):
    def test_contact_and_near_miss_are_independent_of_running(self):
        blow = TOWN.split("void ResolvePlayerBlow(", 1)[1].split("struct FTownLife", 1)[0]
        alert = AI.split("void AlertWitnesses(", 1)[1].split("static void Resume(", 1)[0]
        self.assertIn("AlertWitnesses(W,Player,Crowd,Now,From,Facing,nullptr,nullptr)", blow)
        self.assertIn("AlertWitnesses(W,Player,Crowd,Now,Centre,Facing,Person,Friend)", blow)
        self.assertLess(alert.index("!ClearSight(W,Entry.Person,Player,Eyes)"), alert.index("Respond(M,Player,false"))
        self.assertNotIn("GetVelocity", blow + alert)
        self.assertNotIn("Sprint", blow + alert)
        self.assertIn("Seen>=2", alert)
        self.assertIn("Responses.Num()>=4", alert)
        self.assertIn("Responses.Num()>=8", AI)
        hit, miss = values(alert, r"Radius=Victim\?([.\d]+):([.\d]+)")
        aim, = values(alert, r"Delta\|Facing\)<([.\d]+)\*Range")
        hearing, = values(alert, r"Range>([.\d]+)\) &&")
        dot, = values(alert, r"GetActorForwardVector\(\)\)>([-.\d]+)\*Range")
        for struck, distance, facing, witness, expected in (
            (True, 194, -1, 1, True), (True, 305, 1, 1, False),
            (True, 405, 1, -1, True), (True, 740, 1, -1, False),
            (False, 180, 1, -1, True), (False, 180, 0, -1, False),
            (False, 180, 1, 1, False), (False, 360, 1, -1, False)
        ):
            react = distance <= (hit if struck else miss) and (struck or facing >= aim)
            react &= (struck and distance <= hearing) or witness <= dot
            self.assertEqual(react, expected)

    def test_overlapping_capsules_can_separate_but_not_cross(self):
        step = AI.split("static bool GroundStep(", 1)[1].split("static void StopRunning(", 1)[0]
        self.assertLess(step.index("LaneFree("), step.index("Params.AddIgnoredActor(Player)"))
        self.assertLess(step.index("Params.AddIgnoredActor(Player)"), step.index("SweepTestByChannel"))
        self.assertIn("Radius+Player->GetCapsuleComponent()->GetScaledCapsuleRadius()", AI)
        self.assertIn("!Segment.IsNearlyZero() && Approach<=0.", AI)
        for start in range(0, 101):
            for angle in range(0, 360, 15):
                move = 14 * complex(math.cos(math.radians(angle)), math.sin(math.radians(angle)))
                approach = -start*move.real
                closest = start + move*min(1, max(0, approach/abs(move)**2))
                allowed = approach <= 0 or abs(closest) >= 74
                if start < 74 and allowed:
                    self.assertGreater(abs(start+move), start)
                if abs(start+move) < min(74, start):
                    self.assertFalse(allowed)

    def test_stationary_attacker_does_not_pin_counter_at_zero_range(self):
        near, = values(AI, r"Separate=Pursue [^;]+Range<([.\d]+)")
        target, = values(AI, r"Forward\)\*\(([.\d]+)-Range\)")
        reach, = values(AI, r"Range<=([.\d]+) && !Spreading && !Separate")
        recovery, = values(TOWN, r"if\(Joined\)Respond\(.+Now,([.\d]+)\)")
        pivot, = values(AI, r"Now>R.ReactionAt\+([.\d]+)")
        accel, = values(AI, r"R.Speed\+Dt\*([.\d]+)")
        self.assertIn("Forward.IsNearlyZero()?A->GetActorForwardVector():Forward", AI)
        self.assertTrue(pivot < recovery < .4)
        self.assertTrue(near < target < reach)
        # Let the defender face a stationary attacker after a maximum turn.
        # Evaluate actual timings at throttled and full frame rates.
        for fps in (15, 24, 30, 60, 90, 144):
            dt = min(.054, math.ceil(.016*fps)/fps)
            for start in (0, 1, 7, 35, 65, 71):
                gap, speed = start, 0
                age = max(recovery, pivot+180/485)
                while gap < near and age < 2:
                    speed = min(205, speed+dt*accel)
                    gap += min(speed*dt, target-gap)
                    age += dt
                self.assertTrue(near <= gap < reach)
                self.assertLess(age, 1.25)

    def test_escape_prefers_supported_lane_before_a_wall(self):
        route = AI.split("static FVector EscapeRoute(", 1)[1].split("void ClearGuardPose", 1)[0]
        reach, = values(route, r"Feet\+Bearing\*([.\d]+)")
        angles = list(map(float, re.findall(r"(?<!-)Side\*([.\d]+)", route)))
        keep, = values(route, r"Away\|R.Escape\)>([.\d]+)")
        self.assertIn("GroundStep(Crowd,A,Player,Feet,Ahead)", route)
        self.assertIn("if(Continuing && Now<R.PlanAt)return R.Escape", route)
        self.assertIn("if(Continuing && Open(R.Escape))return R.Escape", route)
        for side in (-1, 1):
            for space in (24, 79, 123):
                choices = [0] + [a*s for a in angles for s in (side, -side)]
                paths = [complex(math.cos(math.radians(a)), math.sin(math.radians(a))) for a in choices]
                # Block the preferred side and cap forward headroom.
                path = next(v for v in paths if v.real*reach<space and v.imag*side <= 0)
                self.assertGreater(path.real, keep)
                self.assertLess(path.imag*side, 0)
                self.assertLess(path.real*reach, space)

    def test_flight_can_brake_and_resume_a_conversation(self):
        self.assertIn("FMath::SmoothStep(R.Until-.92,R.Until,Now)", AI)
        self.assertIn("if(Return && ActiveNow && Now<R.RestUntil)", AI)
        self.assertIn("ActorHasTag(FTownClock::Tag())", TOWN.split("auto* Friend=S.Buddy", 1)[1])
        social = CITY.split("auto SocialPose=", 1)[1].split("const double FrameDt", 1)[0]
        self.assertIn("Together && Beat", social)
        self.assertIn("Age+WalkClock.Paused", social)
        for a, b in ((.36, 2.67), (1.5, 13.2), (19.3, 3.84)):
            now = 46.1
            self.assertAlmostEqual(((now-a)+a)%21, ((now-b)+b)%21)

    def test_station_roles_leave_main_walk_and_door_clear(self):
        source = TOWN.split('Job(TEXT("SL.WestTicket")', 1)[1].split("// Additional shifts", 1)[0]
        points = [tuple(map(float, row)) for row in re.findall(r"Station\((\d+),(-\d+),(\d+)\)", source)]
        self.assertEqual(len(points), 20)
        self.assertIn("BaseCapacity=12", TOWN)
        self.assertIn("Capacity=BaseCapacity+4", TOWN)
        for i in range(0, len(points), 2):
            a, b = points[i:i+2]
            self.assertEqual(a[2], b[2])
            for n in range(41):
                x, y, z = (v+(w-v)*n/40 for v,w in zip(a,b))
                if z == 4097:
                    self.assertGreater(abs(x-3215), 90)
                    self.assertLess(y, -180)
                else:
                    self.assertGreater(math.hypot(x-3800, y+3100), 136+45)
                    if 4850 < x:
                        self.assertGreater(abs(y+5200), 88)
                        self.assertLess(abs(y+5200), 240)
                    if -3850 < y < -2490:
                        self.assertGreater(abs(y+3500), 87)
                        self.assertGreater(abs(x-3215), 86)

    def test_outdoor_shifts_follow_level_surveyed_walks(self):
        for name, path in OUTDOOR.items():
            ends = outdoor_route(name)
            self.assertEqual(len(ends), 2)
            walk = WALKS.split(path+"[]=", 1)[1].split("};", 1)[0]
            corners = [tuple(map(float, p.split(','))) for p in re.findall(r"\{([-,.\d]+)\}", walk)]
            def gap(p, a, b):
                v = [y-x for x,y in zip(a,b)]
                t = min(1, max(0, sum((y-x)*w for x,y,w in zip(a,p,v))/sum(w*w for w in v)))
                return math.dist(p, [x+w*t for x,w in zip(a,v)])
            self.assertLess(min(max(gap(p,a,b) for p in ends) for a,b in pairs(corners)), 3., name)

    @unittest.skipUnless(bern.REGION.exists(), 'local Bern region not installed')
    def test_every_outdoor_footfall_has_survey_support(self):
        survey = bern.Survey()
        survey.grid = bern.terrain()
        for name in OUTDOOR:
            for x, y, z in bern.samples(outdoor_route(name), 12.):
                floor, normal = survey.floor(x, y)
                self.assertLess(abs(floor-z), 16., (name, x, y))
                self.assertGreater(normal, .82, (name, x, y))


if __name__ == "__main__":
    unittest.main()
