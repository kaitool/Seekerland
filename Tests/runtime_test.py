"""Offline regression checks for launch defaults and the Bern automation log."""
import importlib.util
import math
import re
from pathlib import Path
import sys
import unittest
from unittest.mock import patch


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / 'Source' / 'Seekerland'
MODULE = (SOURCE/'Seekerland.cpp').read_text(encoding='utf-8')
FIELD = (SOURCE/'SLField.cpp').read_text(encoding='utf-8')
spec = importlib.util.spec_from_file_location('studio', ROOT/'Tools/studio.py')
studio = importlib.util.module_from_spec(spec)
spec.loader.exec_module(studio)

START = 'LogAutomationController: Display: Test Started. Name={Survey} Path={Seekerland.Bern.Survey}'
COUNTERS = ('LogTemp: Display: SL_SURVEY declared=576 indexed=576 required=46 ready=46 '
            'loaded=52 owners=52 registered=52 surfaces=52 blocking=52')
PASS = 'LogAutomationController: Display: Test Completed. Result={Success} Name={Survey} Path={Seekerland.Bern.Survey}'
DONE = 'LogAutomationCommandLine: Display: ...Automation Test Queue Empty 1 tests performed.'
LOG = '\n'.join([START, COUNTERS, PASS, DONE, 'LogExit: Display: **** TestExit: Automation Test Queue Empty ****'])


class SurveyResult(unittest.TestCase):
    def test_more_resident_than_required(self):
        studio.verify_survey_log(LOG)
        studio.verify_survey_log(LOG.replace('52', '46'))
        studio.verify_survey_log(LOG.replace('576', '16').replace('46', '16').replace('52', '16'))

    def test_success_cannot_hide_failure(self):
        failed = LOG.replace('{Success}', '{Fail}')
        for run in (failed, failed + '\n' + LOG, LOG + '\n' + failed, LOG + '\n' + LOG,
                    LOG.replace('{Success}', '{Skipped}'), LOG.replace('Survey}', 'Survey.Other}')):
            with self.assertRaises(RuntimeError):
                studio.verify_survey_log(run)

    def test_empty_queue_and_exit_code_alone_are_insufficient(self):
        for run in (DONE, LOG.replace(START, ''), LOG.replace(PASS, ''), LOG.replace(DONE, ''),
                    LOG.replace('1 tests', '0 tests'), LOG.replace('1 tests', '2 tests'),
                    '\n'.join([START, COUNTERS, DONE, PASS])):
            with self.assertRaises(RuntimeError):
                studio.verify_survey_log(run)

    def test_no_stale_or_incomplete_counter_set(self):
        for report in ('', COUNTERS + '\n' + COUNTERS, COUNTERS.split(' blocking=')[0]):
            with self.assertRaises(RuntimeError):
                studio.verify_survey_log(LOG.replace(COUNTERS, report))
        with self.assertRaises(RuntimeError):
            studio.verify_survey_log('\n'.join([COUNTERS, START, PASS, DONE]))

    def test_all_counts_must_agree(self):
        for pair in COUNTERS.split('SL_SURVEY ')[1].split():
            key, value = pair.split('=')
            with self.subTest(key=key), self.assertRaises(RuntimeError):
                studio.verify_survey_log(LOG.replace(pair, key+'='+str(int(value)-1)))
        for run in (LOG.replace('46', '0'), LOG.replace('52', '45'), LOG.replace('52', '577')):
            with self.assertRaises(RuntimeError):
                studio.verify_survey_log(run)

    def test_check_saved_log_never_starts_unreal(self):
        with patch.object(sys, 'argv', ['studio.py', 'check-survey-log', '--log', 'Survey.log']), \
             patch.object(Path, 'read_text', return_value=LOG.replace('{Success}', '{Fail}')), \
             patch.object(studio, 'doctor') as doctor, patch.object(studio, 'command') as command:
            with self.assertRaises(RuntimeError):
                studio.main()
            doctor.assert_not_called()
            command.assert_not_called()


class Launch(unittest.TestCase):
    def test_melee_uses_the_clear_shoulder_in_a_crowd(self):
        code=(SOURCE/'SLRunner.cpp').read_text()
        logic=code.split('void ASLRunner::CheckMeleeView',1)[1].split('\n}',1)[0]
        self.assertIn('Player->CheckMeleeView(Crowd.Pedestrians,Now)', (SOURCE/'SLTownLife.inl').read_text())
        self.assertIn('Now>=MeleeUntil || bMirrorMelee || bManualMelee',logic)
        self.assertIn('Now+.10',logic)
        self.assertIn('X>32. || X< -Boom',logic)
        self.assertIn('FMath::Abs(Delta.Z)>145.',logic)
        self.assertIn('X)/(85.+Boom)',logic)
        self.assertIn('X)/(155.+Boom)',logic)
        self.assertIn('Y>=-Far-36. && Y<=-Near+36.',logic)
        self.assertLess(logic.index('SweepTestByChannel'),logic.index('bMirrorMelee=true'))
        self.assertNotRegex(logic,r'SetActor|SetControlRotation|Rig\.right\s*=')

        def mirror(people, shoulder, length, wall=False):
            blocked=False
            for x,y,z in people:
                if x>32 or x< -length or abs(z)>145:
                    continue
                width=38*(1+.0074*length)
                near,far=(width*(d-x)/(d+length) for d in (85,155))
                if -far-36<=shoulder*y<=-near+36:
                    return False
                blocked |= near-36<=shoulder*y<=far+36
            return blocked and not wall
        for side in (-1,1):
            for length in (255,358,420):
                occluder=(-73,60*side,0)
                self.assertTrue(mirror([occluder],side,length))
                self.assertFalse(mirror([occluder],side,length,wall=True))
                self.assertFalse(mirror([occluder],-side,length))
                for order in (1,-1):
                    self.assertFalse(mirror([occluder,(-73,-60*side,0)][::order],side,length))
                self.assertFalse(mirror([(86,0,0),(-73,side*60,290),(-600,0,0)],side,length))
                for hz in (15,30,60,90,144):
                    # Before the first strike reaches its contact frame.
                    t=math.floor(.18*hz)/hz
                    m=1-math.exp(-21*t)
                    dist=38*(1-2*m)*(1+.0074*length*(1-math.exp(-11*t)))
                    self.assertLess(dist,-70)
        self.assertIn('Rig.shoulder*(1.-2.*MirrorBlend)',code)
        self.assertIn('bManualMelee=true',code)
        self.assertEqual(code.count('MirrorBlend=0.;bMirrorMelee=bManualMelee=false;'),2)

    def test_enhanced_input_for_game_and_ui(self):
        # The Enhanced Input subsystem changes mode tags at the first viewport
        # transition. A legacy player input leaves its player reference null.
        settings=(ROOT/'Config/DefaultInput.ini').read_text(encoding='utf-8-sig')
        for key, klass in (('DefaultPlayerInputClass','EnhancedPlayerInput'),
                           ('DefaultInputComponentClass','EnhancedInputComponent')):
            self.assertEqual(re.findall('^'+key+'=(.*)$',settings,re.M),
                             ['/Script/EnhancedInput.'+klass])
        for axis, key in (('SLForward','W'),('SLRight','D'),('SLForward','Gamepad_LeftY')):
            self.assertRegex(settings, r'AxisName="'+axis+r'"[^\n]*Key='+key+r'\)')
        self.assertRegex(settings, r'ActionName="SLPhone"[^\n]*Key=Tab\)')

    def test_window_override_precedes_preload_and_respects_explicit_modes(self):
        early = MODULE.split('#if PLATFORM_MAC && !WITH_EDITOR && !UE_SERVER', 1)[1].split('#endif', 1)[0]
        self.assertIn('EDelayedRegisterRunPhase::IniSystemReady', early)
        for option in ('Windowed', 'FullScreen', 'RenderOffscreen', 'Server', 'NullRHI'):
            self.assertIn('TEXT("'+option+'")', early)
        self.assertLess(early.index('FParse::Param(Args, Option)) return'),
                        early.index('FCommandLine::Append(TEXT(" -windowed"))'))
        self.assertNotIn('SaveSettings', early)

    def test_first_frame_is_exploration_only_for_local_games(self):
        begin = FIELD.split('bSurveyLoaded = SLWeather::BuildSurvey', 1)[1].split('GetLifetimeReplicatedProps', 1)[0]
        self.assertLess(begin.index('if (bSurveyLoaded)'), begin.index('if(GetNetMode()==NM_Standalone)Phase=ESLRound::Explore;'))
        self.assertIn('DOREPLIFETIME(ASLFieldState, Phase)', FIELD)

    def test_preview_exclusion_is_scoped_to_editor_cook(self):
        editor = MODULE.split('#if WITH_EDITOR && PLATFORM_MAC', 1)[1]
        body = editor.split('static void FilterCrowdPreview(', 1)[1].split('static void PackageBern()', 1)[0]
        for guard in ('Context.IsCooking()', 'TEXT("/MetaHumanCrowdContent/CrowdCollection")',
                      'TEXT("DefaultInstance")', 'CPF_EditorOnly', 'GetObjectPropertyValue_InContainer(Collection) != Object'):
            self.assertLess(body.index(guard), body.index('Object->SetFlags(RF_Transient)'))
        self.assertIn('if (IsRunningCookCommandlet())', editor)
        self.assertIn('OnObjectPreSave.Remove(CookHandle)', editor)

    def test_entry_attempts_distinguish_unreachable_and_approaching(self):
        ride = (SOURCE/'SLTramRide.inl').read_text(encoding='utf-8')
        vicinity = ride.split('if(!Choice){', 1)[1].split('if(Queued!=Use)', 1)[0]
        self.assertIn('M > ÖV', vicinity)
        self.assertIn('SL_BOARD outside', vicinity)
        self.assertIn('SL_BOARD approach line=%d stop=%d metres=%d', vicinity)
        self.assertEqual(vicinity.count('if(Use){'), 2)


class FrameCosts(unittest.TestCase):
    def test_decode_before_open_and_only_touch_hud_on_game_thread(self):
        prep,draw=FIELD.split('void ASLHud::PrepareMap()',1)[1].split('void ASLHud::DrawHUD()',1)
        start,task=prep.split('UE::Tasks::Launch',1)
        worker,finish=task.split('AsyncTask(ENamedThreads::GameThread',1)
        self.assertIn('LoadModule(TEXT("ImageWrapper"))',start)
        self.assertIn('TWeakObjectPtr<ASLHud>',start)
        self.assertIn('FImageUtils::LoadImage(*Path,Image)',worker)
        self.assertNotIn('Weak.Get()',worker)
        self.assertNotIn('this',worker)
        self.assertLess(finish.index('bIsTearingDown'),finish.index('CreateTexture2DFromImage(Image)'))
        self.assertIn('Hud->bLoadingMap=false',finish)
        self.assertIn('if(!bTriedMap && (Field->bSurveyLoaded || P->bMap))PrepareMap()',draw)
        for call in ('ImportBufferAsTexture2D','LoadFileToArray','FPaths::FileExists','WaitUntilComplete'):
            self.assertNotIn(call,draw)

    def test_platform_retry_only_reuses_the_loaded_area(self):
        visit=FIELD.split('bool Visit(UWorld*',1)[1].split('struct FAtlas',1)[0]
        go=FIELD.split('bool Go(UWorld*',1)[1].split('void Filter(',1)[0]
        service=(SOURCE/'SLTramService.inl').read_text()
        radius=float(re.search(r'ReadyPlatform->GetValue\(\),D\)>FMath::Square\(([\d.]+)\)',visit)[1])
        self.assertIn('TOptional<FVector> ReadyPlatform;',go)
        self.assertIn('if(ReadyPlatform && SLRegion::GridFor(W))*ReadyPlatform=D;',visit)
        self.assertLess(visit.index('*ReadyPlatform=D;'),visit.index('DoorCrossing('))
        self.assertLess(visit.index('DoorCrossing('),visit.index('OverlapBlockingTestByChannel('))
        offsets,shifts=[list(map(float,service.split(k+'[]={',1)[1].split('}',1)[0].split(',')))
                        for k in ('BusOffsets','BusShifts')]
        places=[(x,y) for x in offsets for y in shifts]
        self.assertEqual(len(places),6)
        self.assertLess(max(math.dist(a,b) for a in places for b in places),radius)
        self.assertLess(radius,9100-6300)

    def test_static_map_pins_refresh_after_sort_and_page(self):
        for token in ('void Filter(int Kind','void Move(int Step)'):
            self.assertIn('PinsDirty=true',FIELD.split(token,1)[1].split('}',1)[0])
        self.assertIn('if(PinsDirty || Transit())',FIELD)
        self.assertLess(FIELD.index('PinsDirty=false'),FIELD.index('PC->GetMousePosition(MX,MY)'))
        self.assertIn('Project(Service->Platforms[0].Base)',FIELD)
        self.assertIn('Rail->Dist[K]<=Rail->Hirsch?Rail->Points[K]:Service->Platforms.Last().Base',FIELD)
        self.assertNotIn('Rail->At(',FIELD)

    def test_floor_query_per_world_and_frame(self):
        town=(SOURCE/'SLTownLife.inl').read_text()
        shared=FIELD.split('struct FResidentMotion',1)[1].split('void QueueGestures',1)[0]
        self.assertIn('if(QueryFrame!=GFrameCounter)',shared)
        self.assertLess(shared.index('ClearIgnoredSourceObjects()'),shared.index('TActorIterator<ASLRunner>'))
        self.assertIn('FCollisionQueryParams Params=Clips->FloorQuery(W)',town)
        self.assertIn('Params.AddIgnoredActor(A)',town)
        self.assertNotIn('TActorIterator<ASLRunner>',town)
        self.assertIn('Motion.FloorQuery(W)',FIELD)
        self.assertIn('if(Sleeping)return;',FIELD)
        self.assertIn('Suspend();RetryFloor=Age+.12;',FIELD)
        self.assertIn('Body.IsValid() && !Sleeping',town)
        self.assertIn('if(A->IsHidden() || S.Sleeping)',town)

    def test_distant_floor_reuse_is_short_and_never_used_on_stairs_near_player(self):
        floor=FIELD.split('struct FStreetFloor',1)[1].split('struct FFootCourtesy',1)[0]
        self.assertIn('Tile->IsRegistered() && Tile->IsQueryCollisionEnabled()',floor)
        self.assertIn('Hit.ImpactNormal.Z>.999 && Cast<USLBernMesh>',floor)
        self.assertIn('!Sleeping && LastTime>=0. && FrameDt<.15',FIELD)
        self.assertIn('A->GetActorLocation())>FMath::Square(3000.)',FIELD)
        gap=math.sqrt(float(re.search(r'DistSquared2D\(Feet,Point\)<([\d.]+)',floor)[1]))
        life=float(re.search(r'Until=Now\+([\d.]+)',floor)[1])
        self.assertLessEqual(gap,8)
        self.assertLess(life,.07)
        # Compare repeat probes along a level street, including a teleport.
        for fps in (30,60,120):
            last=when=-1000
            probes=[]
            for tick in range(fps):
                t=tick/fps
                pos=123*t+(2000 if tick>=fps//2 else 0)
                if abs(pos-last)>=gap or t>=when+life:
                    probes.append(tick)
                    last,when=pos,t
                self.assertLess(abs(pos-last),gap)
            self.assertIn(fps//2,probes)
            self.assertLess(len(probes),fps*.65)


if __name__ == '__main__':
    unittest.main()
