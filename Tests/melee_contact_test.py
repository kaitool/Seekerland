"""Evaluate the game's strike math as C++ constant expressions. No Unreal build."""
import math
from pathlib import Path
import shutil
import subprocess
import unittest


SRC = Path(__file__).resolve().parents[1] / "Source/Seekerland"
TOWN = (SRC / "SLTownLife.inl").read_text()
AI = (SRC / "SLStreetEncounter.inl").read_text()
CXX = shutil.which("c++") or shutil.which("clang++") or shutil.which("g++")


def score(x, y, shoulder=0, z=0):
    return f"FStrikeArc{{{float(shoulder)}}}.Score({x},{y},{math.hypot(x,y)},{z})"


class MeleeContact(unittest.TestCase):
    def verify(self, expressions):
        if not CXX:
            self.skipTest("C++17 compiler required to evaluate the production expressions")
        checks = [f"static_assert({expr});" for expr in expressions]
        result = subprocess.run(
            [CXX, "-std=c++17", "-fsyntax-only", "-I", str(SRC), "-x", "c++", "-"],
            input='#include "SLStrikeArc.inl"\n' + "\n".join(checks),
            capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_near_grazes_steps_and_both_camera_shoulders(self):
        checks = []
        for sign in (-1, 1):
            for x, y, shift, z in ((89, 33, 0, 0), (25, 39, 0, 0), (70, 58, 0, 0),
                                   (110, 0, 0, 48), (60, 80, 80, 0), (110, 80, 80, 0),
                                   (141, 0, 80, 0), (92, 52, -65, 0)):
                checks.append(score(x, y*sign, shift*sign, z*sign) + ">=0.")
            for x, y, shift, z in ((-42, 18, 80, 0), (0, 38, 80, 0), (12, 75, 80, 0),
                                   (146, 0, 0, 0), (114, 0, 0, 70), (60, 80, -80, 0),
                                   (98, 88, 80, 0)):
                checks.append(score(x, y*sign, shift*sign, z*sign) + "<0.")
            # Two reachable bodies. Prefer the sight line over a closer passer-by.
            checks.append(score(105, 60*sign, 60*sign) + "<" + score(77, 0, 60*sign))
        self.verify(checks)

    def test_motion_during_contact_is_bounded_under_frame_jitter(self):
        checks = []
        for fps in (15, 20, 24, 30, 60, 90, 120, 144):
            for beat in (.171, .213):
                elapsed = math.ceil(beat*fps)/fps
                late = elapsed-beat
                travel = elapsed*150.
                side = 72.+late*150.
                t = f"FStrikeArc::Rewind({elapsed},{late},{travel})"
                # Walk past the edge of the arc in the last 40 ms of extension.
                checks.append(score(91, side) + "<0.")
                checks.append(f"FStrikeArc{{}}.Score(91.,{side}-{travel}*{t},120.,0.)>=0.")
        checks.extend(("FStrikeArc::Rewind(.18,0.,260.)==0.",
                       "FStrikeArc::Rewind(.35,.14,200.)*200.<=16.",
                       "FStrikeArc::Rewind(.21,0.,0.)==0."))
        self.verify(checks)

    def test_interception_requires_a_body_in_front_and_on_the_committed_path(self):
        checks = []
        for x, y, expected in ((72, 0, True), (66, 34, True), (66, 35, False),
                               (-30, 0, False), (138, 0, False)):
            for a, b in ((1, 0), (0, 1), (-1, 0), (0, -1), (.6, .8)):
                checks.append(f"FStrikeArc::Intercepts({a*x-b*y},{b*x+a*y},{120*a},{120*b})"
                              + ("==true" if expected else "==false"))
        self.verify(checks)

    def test_reaching_arm_follows_the_captured_torso(self):
        swing = TOWN.split('}else if(Move==EMove::Swing){',1)[1].split('static const TCHAR* const Fingers',1)[0]
        self.assertIn('FMath::Atan2(Away|Side,Away|Front)', swing)
        self.assertIn('-.67,.67', swing)
        self.assertIn('Extend+Outside*.09+Up*(High-.08)', swing)
        self.assertIn('Extend-Outside*.27+Up*(High+.13)', swing)
        self.assertLess(TOWN.index('AimBlow(Player,Crowd,Now);'),
                        TOWN.index('Start(Player->GetMesh(),EMove::Swing,InitialOffset,Now'))
        self.assertNotIn('GetControlRotation',swing)

    def test_contact_rechecks_geometry_without_retargeting_the_camera(self):
        select = TOWN.split("FStrikeContact SelectContact(", 1)[1].split("void AimBlow(", 1)[0]
        aim = TOWN.split("void AimBlow(", 1)[1].split("void Update(", 1)[0]
        resolve = TOWN.split("void ResolvePlayerBlow(", 1)[1].split("struct FTownLife", 1)[0]
        self.assertIn("SwingFacing=Player->StrikeFacing()", aim)
        self.assertIn("Intended=Aim.Mesh->GetOwner()", aim)
        self.assertIn("const bool Locked=Person==Intended.Get()", select)
        self.assertIn("FStrikeArc::Intercepts(", select)
        self.assertLess(select.index("ClearPunch("), select.index("if(Locked)return"))
        self.assertIn("SelectContact(Player,Crowd,Now,Late)", resolve)
        self.assertIn("PunchTorso(Mesh)", select)
        self.assertIn("PunchTorso(Body)", AI)
        self.assertNotIn("SetControlRotation", aim + select + resolve)
        self.assertNotIn("GetActorForwardVector", select)
        self.assertNotIn("Player->View", resolve)
        self.assertEqual(resolve.count('TEXT("SL_BLOW '), 1)


if __name__ == "__main__":
    unittest.main()
