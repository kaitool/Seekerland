"""Source and numerical checks for local driving. Run python3 -B Tests/driving_test.py."""
import math
from pathlib import Path
import re
import unittest

SRC = Path(__file__).resolve().parents[1] / 'Source' / 'Seekerland'
RIDE = (SRC / 'SLRide.inl').read_text(encoding='utf-8')
STEP = RIDE.split('void Step(', 1)[1].split('bool Update(', 1)[0]


def values(pattern, source=RIDE):
    match = re.search(pattern, source)
    if not match:
        raise AssertionError('Missing driving expression ' + pattern)
    return tuple(map(float, match.groups()))


def swept(gap, shift, span):
    """Intersect occupancy intervals for two axis-aligned test footprints."""
    begin, end = 0., 1.
    for g, v, radius in zip(gap, shift, span):
        if abs(v) < .001:
            if abs(g) > radius:
                return False
        else:
            lo, hi = sorted(((g-radius)/v, (g+radius)/v))
            begin, end = max(begin, lo), min(end, hi)
    return begin <= end


class Driving(unittest.TestCase):
    def test_weather_and_reverse(self):
        # At weather phase 165 both surfaces have reached their peak moisture.
        weather = (SRC / 'SeekerAtmosphere.h').read_text(encoding='utf-8')
        soil, roof = values(r'([\d.]+)f \* Ramp\(99, 156\).*?\n\s*([\d.]+)f \* Ramp\(96, 134\)', weather)
        loss, a, b = values(r'return 1\.-([\d.]+)\*\(([\d.]+)\*Rain.Soil\+([\d.]+)\*Rain.Roof\)')
        wet = 1-loss*(a*soil+b*roof)
        self.assertTrue(.70 < wet < .90)
        self.assertIn('SLWeather::AtPhase', RIDE)
        self.assertIn('Slowing?Car.Decel*Grip', STEP)
        self.assertIn('Opposite=Throttle*Initial<0.', STEP)
        self.assertIn('Target=Slowing?0.', STEP)
        self.assertIn('Arc=(Initial+S.Speed)*.5*Dt', STEP)
        self.assertIn('S.ShiftDelay=FMath::Max(0.,S.ShiftDelay-Dt)', STEP)
        self.assertIn('if(Opposite && S.Speed==0.)S.ShiftDelay=', STEP)
        vmax = values(r':\(Car.Bike\?([\d.]+):([\d.]+)\);', STEP)
        delay = values(r'S.ShiftDelay=Car.Bike\?([\d.]+):([\d.]+);', STEP)
        bike, = values(r'Accel=[\d.]+, Decel=([\d.]+);')
        brakes = (bike,) + values(r'Car.Decel=Sport\?([\d.]+):Truck\?([\d.]+):([\d.]+);')
        hz, = values(r'CeilToInt\(Dt\*([\d.]+)\)')
        for model, decel in enumerate(brakes):
            index = int(model != 0)
            for grip in (1., wet):
                for fps in (15, 30, 45, 60, 120, 144):
                    dt = 1 / (fps * math.ceil(hz/fps))
                    speed, distance = vmax[index], 0.
                    for _ in range(10*fps*math.ceil(hz/fps)):
                        before = speed
                        speed = max(0., speed-dt*decel*grip)
                        distance += (before+speed)*.5*dt
                        if speed == 0:
                            break
                    self.assertEqual(speed, 0)
                    self.assertAlmostEqual(distance, vmax[index]**2/(2*decel*grip), delta=.05)
                    # Count complete stationary steps before reverse engages.
                    self.assertGreaterEqual(delay[index], 4*dt)
                    steps = math.ceil(delay[index]/dt)
                    self.assertAlmostEqual(steps*dt, (.08, .18)[index], delta=dt+1e-6)

    def test_rear_axle_and_lean(self):
        self.assertIn('S.Steer*FMath::Min(Lock,GripLimit)', STEP)
        self.assertIn('Arc*FMath::Sin(HalfArc)/HalfArc', STEP)
        self.assertIn('(NewHeading-OldHeading)*Rear', STEP)
        self.assertIn('Curve*Speed2/981.', STEP)
        limits = values(r'GripLimit=\(Car.Bike\?([\d.]+):([\d.]+)\)\*Grip', STEP)
        locks = values(r'DegreesToRadians\(Car.Bike\?([\d.]+):([\d.]+)\)', STEP)
        axle, = values(r'Axles=([\d.]+), Accel=')
        rear, = values(r'Rear=Car.Bike\?([\d.]+):Car.Axles\*\.5;', STEP)
        field = (SRC / 'SLField.cpp').read_text(encoding='utf-8')
        back, front = values(r'Hub\((-\d+),0,34\),Fork\((\d+),0,34\)', field)
        self.assertEqual((back, front), (-rear, axle-rear))
        for index, (wheelbase, pivot) in enumerate(((axle, rear), (273., 136.5))):
            for speed in (-340., 50., 680., 1230.):
                for hand in (-1, 1):
                    curve = hand*min(math.tan(math.radians(locks[index]))/wheelbase, limits[index]/speed**2)
                    self.assertLessEqual(abs(curve)*speed**2, limits[index]+1e-6)
                    if not index:
                        self.assertLess(abs(math.degrees(math.atan(curve*speed**2/981))), 20.)
                    arc = speed/60
                    half = .5*arc*curve
                    chord = arc*math.sin(half)/half
                    x = chord*math.cos(half) + pivot*(math.cos(2*half)-1)
                    y = chord*math.sin(half) + pivot*math.sin(2*half)
                    # The rear contact must remain on the same circle, even in reverse.
                    radius = math.hypot(x-pivot*math.cos(2*half)+pivot, y-pivot*math.sin(2*half)-1/curve)
                    self.assertAlmostEqual(radius, abs(1/curve), places=7)

    def test_traffic_and_doors(self):
        self.assertIn('Relative.X)+FMath::Abs(Relative.Y)', RIDE)
        self.assertIn('Side,FVector::UpVector}', RIDE)
        self.assertIn('if(EnterTime>LeaveTime)return false;', RIDE)
        self.assertIn('-Closing*Horizon', RIDE)
        # Two vehicles close from beyond 13 m. The same paths on a bridge miss.
        self.assertTrue(swept((1610, 0, 0), (1390, 0, 0), (300, 130, 160)))
        self.assertFalse(swept((1610, 0, 240), (1390, 0, 0), (300, 130, 160)))
        self.assertFalse(swept((1610, 0, 0), (-1390, 0, 0), (300, 130, 160)))
        cross, hold = values(r'Velocity\*([\d.]+)-\(To-From\).*?\n.*?Velocity\*([\d.]+)\)')
        self.assertGreater(hold, cross)
        # A moving bike crosses the dismount path, or misses it by arriving too early.
        for gap, expected in ((100, True), (5, False)):
            self.assertEqual(swept((gap, 170, 0), (600*cross, 170, 0), (70, 70, 174)), expected)
        self.assertTrue(swept((520, 0, 0), (600*hold, 0, 0), (138, 72, 178)))
        for name, final in [('Exit', 'Leave(S,'), ('Enter', 'S.Active=S.Nearby')]:
            block = RIDE.split('void '+name+'(', 1)[1].split('\n}', 1)[0]
            self.assertIn(final, block)
            code = block.split(final, 1)[0]
            self.assertIn('SweepSingleByChannel', code)
            self.assertIn('DoorCrossing(S,', code)

    def test_controls_and_ground(self):
        for key in ('Gamepad_LeftThumbstick', 'Gamepad_RightThumbstick', 'Gamepad_LeftX',
                    'Gamepad_RightTriggerAxis', 'Gamepad_LeftTriggerAxis', 'Enter', 'SpaceBar'):
            self.assertIn('EKeys::'+key, RIDE)
        self.assertIn('S.LookingBack?180.:S.LookAhead', RIDE)
        for probe in ('At-Offset,Q,Left', 'At+Offset,Q,Right', 'Mid+Direction*Span,Q,Front',
                      'Mid-Direction*Span,Q,Back'):
            self.assertIn('Floor(W,'+probe, RIDE)
        self.assertIn('FMath::Atan2(Left.Z-Right.Z,', RIDE)
        self.assertIn('!SLRegion::Aare::Surface', RIDE)


if __name__ == '__main__':
    unittest.main()
