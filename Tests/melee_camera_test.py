"""Melee camera and trial. Centimetres, landscape horizontal field of view."""
from math import radians, exp, sin, cos, tan, atan2, hypot
from pathlib import Path
import unittest


SRC = Path(__file__).resolve().parents[1] / 'Source/Seekerland'
RUNNER = (SRC / 'SLRunner.cpp').read_text()
TRIAL = (SRC / 'SLStreetTrial.inl').read_text()
ACTION = (SRC / 'SLTownLife.inl').read_text()
AI = (SRC / 'SLStreetEncounter.inl').read_text()


def projection(length, shoulder, frame, x, z):
    a = radians(-8)
    lift = 48*frame
    side = shoulder*(1+.0074*length*frame)
    back = length*cos(a)+lift*sin(a)
    eye = 150-length*sin(a)+lift*cos(a)
    pitch = a-atan2(1.36*lift, length)
    forward = (x+back)*cos(pitch)+(z-eye)*sin(pitch)
    vertical = (z-eye)*cos(pitch)-(x+back)*sin(pitch)
    half = forward*tan(radians(78)/2)
    # Closest horizontal separation between the chest ray and player axis.
    clearance = abs(side*x)/hypot(x+back, side)
    return -side/half, vertical*16/(9*half), clearance


class MeleeCamera(unittest.TestCase):
    def test_both_shoulders_three_boom_lengths(self):
        for boom in (255, 358, 420):
            for side in (38, -38):
                for frame in (1-exp(-11*.18), 1., exp(-4.5*.60)):
                    for x, z in ((86, 97), (86, 168), (145, 19)):
                        u, v, gap = projection(boom, side, frame, x, z)
                        self.assertLess(max(abs(u), abs(v)), .95)
                        self.assertLess(side*u, 0)
                        if frame > .8:
                            self.assertGreater(gap, 16.)
                            self.assertGreater(gap, 2*projection(boom, side, 0, x, z)[2])

    def test_frame_rate_independent_approach_and_release(self):
        for fps in (15, 24, 30, 60, 90, 120, 165):
            blend = 0.
            for _ in range(fps):
                blend += (1-blend)*(1-exp(-11/fps))
            self.assertAlmostEqual(blend, 1-exp(-11))
            for _ in range(2*fps):
                blend *= exp(-4.5/fps)
                if blend < .001:
                    blend = 0.
            self.assertEqual(blend, 0.)
        self.assertIn('if(Fighting || MeleeBlend>0.)', RUNNER)
        self.assertIn('Desired==0. && MeleeBlend<.001', RUNNER)

    def test_windup_never_tracks_a_moving_target(self):
        windup = RUNNER.split('void ASLRunner::FrameMelee', 1)[1].split('void ASLRunner::UpdateCameraRig', 1)[0]
        for token in ('NM_Standalone', 'if(!bPlayerAttack)return;', 'FMath::Square(95.)',
                      'FMath::Abs(Turn)<=74.', 'StrikeYaw=GetActorRotation().Yaw+Turn;'):
            self.assertIn(token, windup)
        self.assertNotIn('Target', windup)
        self.assertIn('FrameMelee(1.45,true)', ACTION)
        self.assertIn('FrameMelee(1.35)', AI)
        self.assertIn('Now>WindupUntil || V>=95.', RUNNER)
        self.assertNotIn('SetControlRotation', RUNNER.split('void ASLRunner::CalcCamera', 1)[1].split('\n}', 1)[0])

    def test_obstruction_zoom_and_ground_priority(self):
        for token in ('(1.-Enclosure)*Space*(1.-Rig.focus)', 'Frame=bCloseView?0.',
                      'FMath::SmoothStep(140.,245.', 'FMath::SmoothStep(-80.,-56.,Pitch)',
                      '.0074*Arm->TargetArmLength*Frame', 'Arm->SocketOffset.Z=Frame*48.',
                      'OnGround && !bPhone && !bMap && !bSeated && !bIsCrouched && !Rolling'):
            self.assertIn(token, RUNNER)

    def test_trial_requires_visible_opponent_and_releases_own_input_lock(self):
        for token in ('SL_STREET_VIEW', 'T.CheckedViews==3', 'Saved==5 && Framed',
                      'PC->GetViewTarget()==P', 'Side>=70.', 'ProjectWorldLocationToScreen',
                      'Visible(TEXT("head"))', 'LineTraceTestByChannel(Eye,End',
                      'Near.SizeSquared2D()<FMath::Square(16.)', 'T.LookLock=PC'):
            self.assertIn(token, TRIAL)
        self.assertEqual(TRIAL.count('SetIgnoreLookInput(true)'), 1)
        self.assertEqual(TRIAL.count('SetIgnoreLookInput(false)'), 1)
        self.assertNotIn('ResetIgnoreLookInput', TRIAL)
        self.assertIn('T.ReleaseLook()', TRIAL.split('case ETrial::Save:')[1])


if __name__ == '__main__':
    unittest.main()
