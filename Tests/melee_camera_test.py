"""Melee camera and trial. Centimetres, landscape horizontal field of view."""
from math import radians, exp, sin, cos, tan, hypot
from pathlib import Path
import re
import unittest


SRC = Path(__file__).resolve().parents[1] / 'Source/Seekerland'
RUNNER = (SRC / 'SLRunner.cpp').read_text()
TRIAL = (SRC / 'SLStreetTrial.inl').read_text()
ACTION = (SRC / 'SLTownLife.inl').read_text()
AI = (SRC / 'SLStreetEncounter.inl').read_text()


def projection(length, shoulder, frame, x, z):
    a = radians(-8)
    lift = 0
    side = shoulder*(1+max(48,min(72,.17*length))/38*frame)
    back = length*cos(a)+lift*sin(a)
    eye = 150-length*sin(a)+lift*cos(a)
    pitch = a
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
        windup = RUNNER.split('void ASLRunner::FrameMelee', 1)[1].split('\n}', 1)[0]
        for token in ('NM_Standalone', 'if(!bPlayerAttack)return;', 'FMath::Square(95.)',
                      'FMath::Abs(Turn)<=74.', 'StrikeYaw=GetActorRotation().Yaw+Turn;'):
            self.assertIn(token, windup)
        self.assertNotIn('Target', windup)
        self.assertIn('FrameMelee(1.45,true)', ACTION)
        self.assertIn('FrameMelee(1.35)', AI)
        self.assertIn('Now>WindupUntil || V>=95.', RUNNER)
        self.assertNotIn('SetControlRotation', RUNNER.split('void ASLRunner::CalcCamera', 1)[1].split('\n}', 1)[0])

    def test_melee_never_overrides_lens_rotation(self):
        lens = RUNNER.split('void ASLRunner::CalcCamera', 1)[1].split('\n}', 1)[0]
        self.assertNotIn('MeleeBlend', lens)
        self.assertNotIn('OutResult.Rotation.Pitch=', lens)
        self.assertNotIn('MirrorBlend', RUNNER)
        self.assertIn('PC->HiddenActors.Contains(Other)', TRIAL)

    def test_obstruction_zoom_and_ground_priority(self):
        for token in ('(1.-Enclosure)*Space*(1.-Rig.focus)', 'Frame=bCloseView?0.',
                      'FMath::SmoothStep(140.,245.', 'FMath::Clamp(.17*double(Arm->TargetArmLength),48.,72.)',
                      'Clearance/38.*Frame', 'Arm->SocketOffset.Z=0.',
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

    def test_fall_and_floor_need_both_clear_bones(self):
        check = TRIAL.split('auto Visible=', 1)[1].split('++T.CheckedViews', 1)[0]
        for token in ('if(Strike)return true;', 'Session(World).Walkers',
                      'Other==T.Target->GetOwner()', 'Other->IsHidden()',
                      'GetSocketLocation(TEXT("pelvis"))', 'GetSocketLocation(TEXT("neck_01"))',
                      'SegmentDistToSegmentSafe(Eye,End,Hip,Neck,OnRay,OnBody)',
                      'Visible(TEXT("pelvis"),&HipBlocker)', 'Visible(TEXT("spine_03"),&ChestBlocker)',
                      'Strike?(ChestClear || Visible(TEXT("head"))):(HipClear && ChestClear)',
                      '(!Strike || Side>=70.) && BodyClear'):
            self.assertIn(token, check)
        self.assertLess(check.index('LineTraceTestByChannel'), check.index('if(Strike)return true;'))
        self.assertIn('hip_clear=%d chest_clear=%d hip_blocker=%u chest_blocker=%u', TRIAL)

    def test_perron_foreground_torso_blocks_the_projected_pelvis(self):
        # The 1280x720 Perron 5/6 trial logged these exact pelvis pixels.
        # Reconstruct the foreground torso from the pictures at plausible
        # depths in cm. Sample its axis independently of UE's segment solver.
        radius = float(re.search(r'DistSquared\(OnRay,OnBody\)>FMath::Square\(([\d.]+)\)', TRIAL)[1])
        focal = 640/tan(radians(78)/2)

        def camera(pixel, depth):
            return depth, (pixel[0]-640)*depth/focal, (360-pixel[1])*depth/focal

        def dot(a, b):
            return sum(x*y for x, y in zip(a, b))

        def blocked(pixel, hip, neck, depth):
            ray = camera(pixel, 500.)
            a, b = camera(hip, depth), camera(neck, depth)
            length2 = dot(ray, ray)
            if max(dot(a, ray), dot(b, ray)) <= 0 or min(dot(a, ray), dot(b, ray)) >= length2:
                return False
            for i in range(101):
                point = tuple(u+(v-u)*i/100 for u, v in zip(a, b))
                t = min(1., max(0., dot(point, ray)/length2))
                if sum((p-t*q)**2 for p, q in zip(point, ray)) <= radius**2:
                    return True
            return False

        for pelvis, hip, neck in (((452, 443), (457, 537), (408, 391)),
                                  ((474, 466), (470, 541), (433, 391))):
            for depth in (240., 275., 315.):
                self.assertTrue(blocked(pelvis, hip, neck, depth))
                self.assertFalse(blocked((1280-pelvis[0], pelvis[1]), hip, neck, depth))
                self.assertFalse(blocked(pelvis, (hip[0], 310), (neck[0], 160), depth))
            # Even a nearly aligned figure beyond the subject cannot block it.
            self.assertFalse(blocked(pelvis, pelvis, (pelvis[0], pelvis[1]-70), 510.))
            self.assertFalse(blocked(pelvis, hip, neck, -10.))


if __name__ == '__main__':
    unittest.main()
