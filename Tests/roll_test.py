"""Check landing and slide rolls without launching Unreal."""
import math
import os
from pathlib import Path
import re
import unittest


ROOT = Path(__file__).resolve().parents[1]
CONTENT = Path(os.environ.get('SEEKERLAND_CONTENT', ROOT/'Content'))
SRC = ROOT/'Source'/'Seekerland'
RUN = (SRC/'SLRunner.cpp').read_text()
HEADER = (SRC/'SLRunner.h').read_text()
MOTION = RUN.split('BernMotion = {',1)[1].split('};',1)[0]
TAKES = re.findall(r'FSoftObjectPath\(TEXT\("([^".]+)\.', MOTION)[62:64]
START = RUN.split('bool ASLRunner::StartRoll(',1)[1].split('void ASLRunner::EndRoll()',1)[0]
PATH = RUN.split('bool ASLRunner::RollPath(',1)[1].split('bool ASLRunner::StartRoll(',1)[0]


def values(pattern, source=RUN):
    return tuple(map(float, re.search(pattern, source).groups()))


class Roll(unittest.TestCase):
    def test_sources_and_windows(self):
        cook = (ROOT/'Config'/'DefaultEditor.ini').read_text().splitlines()
        self.assertEqual(len(TAKES), 2)
        for side,path in zip(('L','R'), TAKES):
            self.assertTrue(path.endswith('/M_Neutral_Jump_F_Land_Roll_'+side+'foot'))
            self.assertEqual(cook.count('+Map='+path),1)
        self.assertIn('Clip->GetSkeleton()==Source->GetSkeleton()', START)
        self.assertIn('if(!Compatible(Slot))return false;', START)
        self.assertIn('First=FMath::Min(First,Mark.GetTriggerTime())',RUN)
        contact = values(r'First<Length\?First:Slot==62\?([\d.]+)f:([\d.]+)f')
        run = values(r'RunOut=Index==62\?([\d.]+)f:([\d.]+)f')
        durations = values(r'Duration=FromSlide\?([\d.]+):([\d.]+)', START)
        for land,tuck,exit_time in zip(contact,(1.31319,1.33939),run):
            for duration in durations:
                rate = (exit_time-land+.018)/duration
                self.assertTrue(.65<rate<1.5)
                self.assertTrue(.18<(tuck-land+.018)/rate<.34)
                self.assertAlmostEqual(land-.018+duration*rate,exit_time)

    @unittest.skipUnless((CONTENT/'Characters'/'UEFN_Mannequin').is_dir(), 'local animation sources required')
    def test_local_animation_skeleton(self):
        for path in TAKES:
            data = (CONTENT/(path[6:]+'.uasset')).read_bytes()
            self.assertIn(b'/Game/Characters/UEFN_Mannequin/Meshes/SK_UEFN_Mannequin.SK_UEFN_Mannequin',data)
            self.assertIn(b'FoleyEvent: Land',data)
            self.assertIn(b'BP_AnimNotify_FoleyEvent_Roll',data)
            self.assertIn(b'FoleyEvent: Run',data)

    def test_impact_and_slide_are_distinct(self):
        self.assertIn('virtual void Landed(const FHitResult& Hit) override;',HEADER)
        self.assertIn('Super::Landed(Hit)', RUN)
        self.assertIn('if(StartRoll(true))ShowRoll();', RUN)
        toggle = RUN.split('void ASLRunner::ToggleCrouch()',1)[1].split('void ASLRunner::Phone()',1)[0]
        self.assertLess(toggle.index('if(IsSliding())'),toggle.index('ServerRoll();'))
        self.assertLess(toggle.index('ServerRoll();'),toggle.index('ServerSlide();'))
        impact, = values(r'if\(HadImpact>=([\d.]+)\)StartRoll\(false\)')
        self.assertEqual(impact,values(r'HadImpact<([\d.]+)',START)[0])
        jump, = values(r'Move->JumpZVelocity=([\d.]+)f')
        # Even the ideal two-jump apex on level ground is below the threshold.
        self.assertGreater(impact, math.sqrt(2)*jump)
        self.assertLess(impact, math.sqrt(2*980*250))
        for token in ('BufferedJump>0.f', 'Speed<180.', 'bPhone', 'bInRiver', 'bSeated',
                      'bIsCrouched', 'SLMounted', '!Motor->CurrentFloor.IsWalkableFloor()'):
            self.assertIn(token, START)
        self.assertIn('if(V<-.25f)EndRoll();', RUN)
        self.assertIn('Super::OnJumped_Implementation();\n    EndRoll();',RUN)

    def test_path_and_frame_rates(self):
        for token in ('LineTraceSingleByChannel', 'Ground.ImpactNormal.Z<.94', 'Aare::Surface',
                      'SweepTestByChannel', 'ECC_Pawn', 'MakeCapsule'):
            self.assertIn(token,PATH)
        self.assertLess(START.index('!RollPath(Travel+95.)'),START.index('RollSlot=Slot'))
        self.assertIn('!RollPath(68.)',RUN)
        self.assertIn('AddMovementInput(RollAlong,float(Pace/828.))',RUN)
        self.assertNotIn('SetActorLocation',START+PATH)
        for speed in (180, 220, 345, 525, 828):
            for duration in values(r'Duration=FromSlide\?([\d.]+):([\d.]+)', START):
                entry, end = min(speed,455), min(speed,220)
                distance = (entry+end)*.5*duration
                for fps in (15,24,60,90,144):
                    travel = sum((entry+(end-entry)*i/(fps*duration))/fps
                                 for i in range(math.ceil(duration*fps)))
                    self.assertLess(travel+speed/fps,distance+95)
                    self.assertLess(entry/fps,68)
                sample = (distance+95)/math.ceil((distance+95)/42.)
                self.assertLess(sample*.17,13)  # ordinary ramp
                self.assertGreater(sample*.50,13)  # sharp change of grade

    def test_in_place_pose_and_level_camera(self):
        self.assertIn('const FVector Shift=-Bones[0].GetLocation()',RUN)
        self.assertIn('for(auto& Bone:Bones)Bone.AddToTranslation(Shift)',RUN)
        self.assertIn('Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion)',RUN)
        rig = RUN.split('void ASLRunner::UpdateCameraRig(',1)[1].split('void ASLRunner::BeginCabinRide()',1)[0]
        self.assertIn('Rig.damped && Rolling?',rig)
        self.assertIn('(!Rolling || Touchdown)',rig)
        self.assertNotIn('SetControlRotation(',rig)
        self.assertNotIn('SetRelativeRotation(',rig)
        self.assertNotIn('bDoCollisionTest=false',rig)


if __name__ == '__main__':
    unittest.main()
