"""Local geometry and timing checks for the standalone street encounter."""
import math
from pathlib import Path
import re
import unittest


HERE = Path(__file__).resolve().parents[1] / "Source" / "Seekerland"
AI = (HERE / "SLStreetEncounter.inl").read_text()
TOWN = (HERE / "SLTownLife.inl").read_text()


def values(source, pattern):
    return tuple(map(float, re.search(pattern, source).groups()))


class Encounter(unittest.TestCase):
    def test_same_frame_hits_resolve_in_contact_order(self):
        update, resolve = TOWN.split("void ResolvePlayerBlow(", 1)
        first = update.index("FirstCounter=FMath::Min(FirstCounter,R.Contact)")
        early = update.index("ResolvePlayerBlow(W,Player,Crowd,Now)", first)
        encounter = update.index("Encounter(W,PC,Player,Crowd,Now", early)
        self.assertIn("FirstCounter<=Now && Impact<FirstCounter && !CannotStrike()", update[first:early])
        self.assertIn("if(Impact>=0. && Now>=Impact)ResolvePlayerBlow(", update[encounter:])
        self.assertLess(resolve.index("Impact=-1.;"), resolve.index("Late>.21"))
        self.assertIn("R->Contact=-1.", AI.split("void Respond(", 1)[1].split("static void Resume(", 1)[0])
        self.assertIn("Impact=ChainUntil=SwingEnd=ParryAt=-1.", AI.split("void TakeBlow(", 1)[1])
        player_limit, = values(resolve, r"Late>([\d.]+)")
        npc_limit, = values(AI, r"Late<=([\d.]+)")

        # Both contacts fall between successive samples. A miss or a hit
        # on a different resident cannot cancel the opposing strike.
        def result(now, player, npc, target="rival", npc_open=True):
            order = []
            if npc <= now and player < npc and player <= now:
                if now - player <= player_limit and target:
                    order.append("player")
                    if target == "rival":
                        npc = math.inf
                player = math.inf
            if 0 <= now - npc <= npc_limit and npc_open:
                order.append("npc")
                player = math.inf
            if 0 <= now - player <= player_limit and target:
                order.append("player")
            return order

        for hz in (15, 24, 30, 60, 120, 144):
            a, b = 1 - .75/hz, 1 - .25/hz
            self.assertEqual(result(1, a, b), ["player"])
            self.assertEqual(result(1, b, a), ["npc"])
            self.assertEqual(result(1, a, a), ["npc"])
            self.assertEqual(result(1, a, b, target=None), ["npc"])
            self.assertEqual(result(1, a, b, target="other"), ["player", "npc"])
            self.assertEqual(result(1, b, a, npc_open=False), ["player"])
            self.assertEqual(result(1, .70, b), ["npc"])
            self.assertEqual(result(1, a, .70), ["player"])

    def test_hand_corridor_has_no_blind_spot_behind_an_ineligible_target(self):
        check = AI.split("bool ClearPunch(", 1)[1].split("static bool LaneFree", 1)[0]
        self.assertIn("Other==Source || Other==Target", check)
        self.assertIn("L.Move==EMove::Down", check)
        self.assertIn("T<=0. || T>=1.", check)
        for channel in ("ECC_Pawn", "ECC_Visibility"):
            self.assertIn(channel + ",Fist,Q", check)
        self.assertIn("ClearPunch(Crowd,Player,Person", TOWN)
        self.assertEqual(AI.count("ClearPunch(Crowd,A,Player"), 2)
        radius, = values(check, r"SizeSquared2D\(\)>([\d.]+)\*")
        hand, = values(check, r"MakeSphere\(([\d.]+)f")
        # A 120 cm rail is below the eye ray, but intercepts a 123 cm punch.
        self.assertLess(120, min(151, 128))
        self.assertGreater(120, 123 - hand)
        for yaw in range(0, 360, 5):
            angle = math.radians(yaw)
            ray = 110 * complex(math.cos(angle), math.sin(angle))
            for x, y, blocked in ((62, 0, True), (40, 33, True), (54, 35, False),
                                  (-16, 0, False), (135, 0, False)):
                other = complex(x, y) * ray / abs(ray)
                t = (other.conjugate() * ray).real / abs(ray)**2
                self.assertEqual(0 < t < 1 and abs(other - t * ray) <= radius, blocked)

    def test_lost_sight_has_a_bounded_non_tracking_search(self):
        sample = AI.split("if(Now>=R.LookAt)", 1)[1].split("if(R.Contact>=0.", 1)[0]
        self.assertIn("if(Seen)R.LastMotion=Player->GetVelocity()", sample)
        lost = AI.split("else if(!R.Visible)", 1)[1].split("// Lead only", 1)[0]
        self.assertNotIn("Player->", lost)
        self.assertIn("R.LastMotion", lost)
        cap, = values(sample, r"GetClampedToMaxSize2D\(([\d.]+)\)")
        horizon, = values(lost, r"Clamp\(Now-R.Saw,0.,([\d.]+)\)")
        timeout, = values(sample, r"Now-R.Saw>([\d.]+)")
        self.assertTrue(.1 < horizon < timeout <= 2.5)
        for speed in (0, 140, 550, 900):
            guesses = [min(speed, cap) * min(age, horizon) for age in (0, .12, .3, 1., timeout)]
            self.assertLessEqual(max(guesses), 130)
            self.assertEqual(guesses[2], guesses[-1])

    def test_alternate_tangents_clear_a_head_on_wall(self):
        move = AI.split("const int32 Direct=Return", 1)[1].split("if(Advanced)continue", 1)[0]
        self.assertLess(move.index("if(!Safe)continue;"), move.index("R.Bypass=Along"))
        self.assertLess(move.index("GroundStep("), move.index("SetActorLocationAndRotation"))
        self.assertIn("Tangent:-Tangent)+Clearance", move)
        self.assertIn("R.Trail.Num()>1", AI)
        self.assertIn("if(!GroundStep(Crowd,A,Player,At,NextFoot))break", AI)
        duration, = values(move, r"R.BypassUntil=Now\+([\d.]+)")
        bias, = values(move, r"Clearance=Normal\*([\d.]+)")
        speed, = values(AI, r"Min\(TargetSpeed,([\d.]+)\)")
        # At capsule contact every former forward option goes into the wall.
        # With either side closed the alternate tangent must clear a 55 cm end.
        for hz in (15, 24, 30, 60, 90, 144):
            dt = min(.054, math.ceil(.016 * hz) / hz)
            for sign in (-1, 1):
                for angle in (0, 42, -54):
                    self.assertGreater(math.cos(math.radians(angle)) * speed * dt, 0)
                along = complex(-bias, sign)
                along /= abs(along)
                p, elapsed = 0j, 0.
                while elapsed < duration:
                    p += along * speed * dt
                    self.assertLess(p.real, 0.)
                    elapsed += dt
                self.assertGreater(sign * p.imag, 55.)
                self.assertLess(abs(p), 105.)

    def test_combo_fits_recovery_and_failed_windup_is_punishable(self):
        for code, actor, seconds in ((AI, "Body", "1.35"), (TOWN, "Player->GetMesh()", "1.45,true")):
            self.assertEqual(code.count("Player->FrameMelee("), 1)
            call = "Player->FrameMelee(" + seconds + ");"
            before = code.split(call, 1)[0].rstrip().splitlines()[-1]
            self.assertIn("Start(" + actor + ",EMove::Swing,", before)
        waits = values(TOWN, r"Next=Now\+\(Hand\?([\d.]+):([\d.]+)\)")
        beats = values(TOWN, r"Beat=Hand\?([\d.]+):([\d.]+);")
        swing, stun = values(TOWN, r"Swing\?([\d.]+):Move==EMove::Stagger\?([\d.]+)")
        self.assertEqual(stun, values(TOWN, r"Respond\(Body,Player,Group,Down,Now,Down\?5.3:([\d.]+)")[0])
        self.assertTrue(swing < min(waits) <= max(waits) < .68)
        self.assertIn("L.Subject.Get()==Person && L.Move==EMove::Swing", TOWN)
        windups = values(AI, r"WindUp=R.Lead\?([\d.]+):([\d.]+)")
        shared, repeat = values(AI, r"NextCounter=Now\+([\d.]+); R.AttackAt=Now\+([\d.]+)")
        self.assertTrue(min(windups) > .30 and max(windups) < swing < shared < repeat)
        for hz in range(15, 166):
            frame = lambda seconds: math.ceil(seconds * hz) / hz
            for i in (0, 1):
                separation = frame(waits[i]) + frame(beats[1-i]) - frame(beats[i])
                self.assertGreaterEqual(separation, stun)
                self.assertGreater(shared + frame(windups[i]) - frame(windups[1-i]), stun + .24)


if __name__ == "__main__":
    unittest.main()
