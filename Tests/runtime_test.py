"""Offline regression checks for launch defaults and the Bern automation log."""
import importlib.util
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


if __name__ == '__main__':
    unittest.main()
