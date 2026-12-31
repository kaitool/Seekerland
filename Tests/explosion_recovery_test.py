"""Integration contracts between the gameplay tick, the car fuse and the hospital."""
from pathlib import Path
import unittest

SRC = Path(__file__).resolve().parents[1]/'Source/Seekerland'
GAME = (SRC/'SLField.cpp').read_text()
TICK = GAME.split('void Update(ASLFieldState* Field, UWorld* World)',1)[1]
WAKE = (SRC/'SLRecovery.inl').read_text()
HUD = GAME.split('void ASLHud::DrawHUD()',1)[1]
TRIAL = (SRC/'SLBlastTrial.inl').read_text()


class ExplosionRecovery(unittest.TestCase):
    def test_fuse_runs_before_all_early_returns(self):
        blast = TICK.index('SLLanes::Ride::UpdateBlasts(Player,PC,World)')
        self.assertIn('World->GetNetMode()==NM_Standalone && Field->Phase==ESLRound::Explore', TICK[:blast])
        self.assertEqual(TICK.count('Ride::UpdateBlasts('),1)
        for marker in ('if(!Player || Player->bJoinAddress)', 'SLLanes::RecoverAtHospital(',
                       'Tram::Update(', 'SLLanes::Ride::Update(', 'Atlas.Handle('):
            self.assertLess(blast, TICK.index(marker))
        death = TICK.index('SLLanes::BeginRecovery(Player,PC,World->GetTimeSeconds(),true)')
        self.assertIn('Tram::Leave(', TICK[blast:death])

    def test_distinct_fatal_state_unlocks_after_landing(self):
        for token in ('IncidentState.Fatal=Fatal', 'Tags.AddUnique(TEXT("SLBlastDeath"))',
                      'Player->DisableInput(PC)', 'Player->bSeated=false',
                      'BeginRecovery(Player,PC,Now,false)', 'Player->bMap=Player->bPhone=Player->bJoinAddress=false'):
            self.assertIn(token,WAKE)
        self.assertIn('Player->ActorHasTag(TEXT("SLBlastDeath"))', (SRC/'SLTownLife.inl').read_text())
        tokens = ['OverlapBlockingTestByChannel(', 'TeleportTo(Landing,Facing)',
                  'Tags.Remove(TEXT("SLBlastDeath"))', 'Tags.Remove(TEXT("SLKnockedOut"))',
                  'SetMovementMode(MOVE_Walking)', 'P->EnableInput(PC)', 'StartCameraFade(1.f,0.f']
        locations = [WAKE.index(k) for k in tokens]
        self.assertEqual(locations, sorted(locations))

    def test_hud_uses_actual_time_and_distance(self):
        self.assertIn('FloorToInt(FMath::Clamp(Car.Damage,0.,1.)*100.)',HUD)
        self.assertIn('BlastWarning(P,Alarm)',HUD)
        for token in ('BlastDelay','BlastRadius','Alarm.Inside','Alarm.Danger','Alarm.Metres','Alarm.Seconds'):
            self.assertIn(token,HUD)
        self.assertEqual(HUD.count('ShowAlarm();'),2)
        self.assertLess(HUD.rindex('ShowAlarm();'),HUD.index('P->bHideFieldHud'))

    def test_trial_requires_observation_in_the_actual_world(self):
        for token in ('SLStayTrial','SLNearTrial','RoadImpact(Car,P,720.', 'Key(EKeys::Enter,true)',
                      'Key(EKeys::W,true)', 'R.Left==!Stay', 'R.Safe && !R.Died',
                      'R.Died && R.Hospital', 'AtHospitalExit(P->GetActorLocation())', 'P->InputEnabled()'):
            self.assertIn(token,TRIAL)
        for fake in ('Car.Exploded=', 'BeginRecovery(', 'Car.BlastAt=', 'UpdateBlasts(', 'ArmBlast('):
            self.assertNotIn(fake,TRIAL)


if __name__=='__main__':
    unittest.main()
