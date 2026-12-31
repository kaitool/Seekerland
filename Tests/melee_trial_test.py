"""Check a Development game run with python3 Tests/melee_trial_test.py --log game.log.

Without --log these are unit tests of the checks, not a simulated game run.
"""
import math
from pathlib import Path
import re
import sys
import unittest


def delta(after, before):
    return (after - before + 180) % 360 - 180


def check_log(log):
    """Require the entire run, including peak mid-swing errors and exact victims."""
    records = []
    for line in log.splitlines():
        match = re.search(r'SL_MELEE_TRIAL (begin|aim|outcome|timeout|done) (.*)', line)
        if match:
            records.append((match[1], dict(re.findall(r'(\w+)=([^\s]+)', match[2]))))

    def require(ok, reason):
        if not ok:
            raise ValueError(reason)

    expected = ['begin'] + ['aim', 'outcome'] * 3 + ['done']
    require([kind for kind, _ in records] == expected, 'Missing, duplicate or timed out trial records')
    render = int(records[0][1]['render'])
    require(render in (0, 1), 'Unknown rendering mode')
    for i in range(3):
        start = records[1 + i * 2][1]
        end = records[2 + i * 2][1]
        require(start['case'] == end['case'] == str(i), f'Case {i} out of order')
        require(end['pass'] == end['hit'] == '1' and
                int(start['target']) > 0 and start['target'] == end['struck'], f'Case {i} wrong target')
        require(80 <= float(start['range']) <= 113, f'Case {i} wrong distance')
        turn = float(end['turn'])
        offset = float(start['offset'])
        if i < 2:
            require(abs(offset - (-20, 20)[i]) <= 3 and turn == 0, f'Case {i} off-axis setup')
        else:
            require(abs(offset) <= 26 and 4 <= turn <= 24 and float(end['travel']) >= 4,
                    'Missing manual turn or walking target')
        require(int(end['frames']) >= 4 and end['swapped'] == '0' and
                float(start['side']) * float(end['side']) > 0, f'Case {i} shoulder switch')
        for key, peak, limit in [('input', 'control_max', .05), ('view', 'lens_max', 1.)]:
            require(0 <= float(end[peak]) <= limit, f'Case {i} excessive {peak}')
            yaw0, pitch0 = map(float, start[key].split(','))
            yaw1, pitch1 = map(float, end[key].split(','))
            # Endpoints in the log are rounded to two decimal places.
            error = math.hypot(delta(yaw1, yaw0 + turn), delta(pitch1, pitch0))
            require(error <= limit + .025, f'Case {i} unexpected {key} rotation')
    status = records[-1][1]
    require(status['result'] == 'PASS' and status['passed'] == status['cases'] == '3' and
            int(status['images']) == 3 * render, 'Incomplete trial or missing screenshots')


def sample_log():
    rows = ['begin render=1 directory=Test']
    for i, angle in enumerate([-20, 20, -8]):
        rows.append(f'aim case={i} target={101+i} range=95 offset={angle} input=178,-8 view=178,-8 side=38')
        yaw = -174 if i == 2 else 178
        rows.append(f'outcome case={i} pass=1 hit=1 struck={101+i} frames=44 control_max=0 lens_max=.3 '
                    f'swapped=0 input={yaw},-8 view={yaw},-8 side=39 turn={8 if i == 2 else 0} travel={i*9}')
    rows.append('done result=PASS passed=3 cases=3 images=3')
    return '\n'.join('LogTemp: Display: SL_MELEE_TRIAL ' + row for row in rows)


class TrialChecks(unittest.TestCase):
    def test_rotation_wrap_and_headless(self):
        check_log(sample_log())
        check_log(sample_log().replace('render=1', 'render=0').replace('images=3', 'images=0'))

    def test_false_passes(self):
        for old, new in [('struck=101', 'struck=102'), ('swapped=0', 'swapped=1'),
                         ('control_max=0', 'control_max=.1'), ('lens_max=.3', 'lens_max=1.1'),
                         ('side=39', 'side=-5'), ('images=3', 'images=2'),
                         ('travel=18', 'travel=0'), ('turn=8', 'turn=0'),
                         ('view=-174', 'view=178'), ('offset=-20', 'offset=20'),
                         ('outcome case=2', 'timeout case=2')]:
            with self.subTest(change=new), self.assertRaises(ValueError):
                check_log(sample_log().replace(old, new, 1))

    def test_game_uses_real_input_and_target(self):
        src = Path(__file__).resolve().parents[1] / 'Source/Seekerland'
        trial = (src / 'SLMeleeTrial.inl').read_text()
        for token in ('#if UE_BUILD_DEVELOPMENT', 'NM_Standalone', 'EKeys::LeftMouseButton',
                      'AddControllerYawInput', 'GetPlayerViewPoint', 'FTownAction::LastPlayerBlow.Get()'):
            self.assertIn(token, trial)
        for token in ('SetControlRotation', 'SetIgnoreLookInput', 'SetActorLocation', 'Tags.Add'):
            self.assertNotIn(token, trial)


if __name__ == '__main__':
    if len(sys.argv) == 3 and sys.argv[1] == '--log':
        try:
            check_log(Path(sys.argv[2]).read_text(errors='replace'))
        except (OSError, KeyError, ValueError) as exc:
            sys.exit(f'Melee trial failed: {exc}')
        print('Melee trial passed all three cases')
    else:
        unittest.main()
