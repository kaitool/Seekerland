"""Validate Bern traffic profiles, lane envelopes and restart policy, in cm."""
import bisect
import collections
import functools
import math
import re
import unittest

if __package__:
    from . import riverside_test as bern, station_shell_test as shell
else:
    import riverside_test as bern, station_shell_test as shell

code = (bern.SRC/'SLStreetRoutes.inl').read_text()
field = (bern.SRC/'SLField.cpp').read_text()
streets = re.findall(r'{Grid::(\w+)(?:\+(\d+))?,(\d+),(\w+)Levels,', code)
models = list(map(int, re.search(r'int Models\[\]=\{([^}]+)', code)[1].split(',')))
bridge = field.split('constexpr double Begins[Moving]', 1)[1].split('if(CarState)CarState->LaneTimer', 1)[0]


def knots(name):
    data = code.split(f'{name}Levels[]={{', 1)[1].split('};', 1)[0]
    return [list(map(int, row.split(','))) for row in re.findall(r'\{([\d,]+)\}', data)]


def lane(street, col):
    name, skip, count, profile = street
    start = int(skip or 0)
    axis = [complex(x, y) for x, y, z in bern.points('BernPreview.h', name)[start:start+int(count)]]
    assert name == profile and len(axis) == int(count)
    arc = [0]
    for a, b in bern.segments(axis):
        arc.append(arc[-1]+abs(b-a))

    def centre(d):
        k = bisect.bisect_left(arc, d)
        return axis[k-1]+(axis[k]-axis[k-1])*(d-arc[k-1])/(arc[k]-arc[k-1])

    def smooth(d):
        return sum(centre(d+j) for j in range(-330, 331, 55))/13

    data = knots(profile)
    stations = [row[0] for row in data]
    assert stations[-1] < arc[-1]-360
    offset = (165, -165, 325, -325)[col-1]
    n = math.ceil((stations[-1]-stations[0])/80)
    for k in range(n+1):
        s = stations[0]+k*(stations[-1]-stations[0])/n
        j = max(1, bisect.bisect_left(stations, s))
        a, b = data[j-1], data[j]
        direction = smooth(s+36)-smooth(s-36)
        point = smooth(s) + 1j*offset*direction/abs(direction)
        yield point.real, point.imag, a[col]+(b[col]-a[col])*(s-a[0])/(b[0]-a[0])


def clear(poly, a, b, half):
    x, y, z = a
    length = math.dist(a[:2], b[:2])
    c, s, grade = [(v-u)/length for u,v in zip(a,b)]
    local = []
    for i, j, h in poly:
        u = (i-x)*c+(j-y)*s
        local.append((u, (j-y)*c-(i-x)*s, h-z-u*grade))
    for index, lo, hi in ((0,0,length), (1,-half,half), (2,8,225)):
        local = shell.clip(local, lambda p:p[index]-lo)
        local = shell.clip(local, lambda p:hi-p[index])
        if not local:
            return True
    return False


@functools.lru_cache(maxsize=32)
def walls(cell):
    index = collections.defaultdict(list)
    for section in (1,2):
        for tri in bern.survey_section(cell, section):
            x, y, z = zip(*tri)
            for i in range(math.floor(min(x)/500), math.floor(max(x)/500)+1):
                for j in range(math.floor(min(y)/500), math.floor(max(y)/500)+1):
                    index[i,j].append(tri)
    return index


class StreetRoutes(unittest.TestCase):
    def test_bridge_reveal_checks_whole_footprint_before_showing(self):
        setup = bridge.split('auto Room=',1)[1].split('Show(Visible);',1)[0]
        for token in ('Local->GetActorLocation()-Centre', 'Ride::Touch(Other,Centre,Flat,Size)',
                      'ParkedAhead(W,Centre,Flat,Size.X,Size.Y,1.)',
                      'ParkedAhead(W,Centre,-Flat,Size.X,Size.Y,1.)',
                      'Ride::WalkerInLane(FleetNow,Centre,Centre,Flat,Flat,Size,0.)',
                      'if(Visible && Vehicle->IsHidden())', 'if(!Room(P))'):
            self.assertIn(token,setup)
        # A forward obstacle scan alone misses a parked car under the tail.
        for half in (95,218):
            for obstacle in (95,240):
                for x in range(-620,621):
                    def free(sign):
                        return x*sign < 0 or x*sign > half+obstacle+50
                    self.assertEqual(free(1) and free(-1), abs(x)>half+obstacle+50)

    def test_bridge_restart_stays_offscreen_with_spectator_at_entrance(self):
        retry = bridge.split('if(CheckEntry){',1)[1].split('Vehicle->SetActorLocation(Entry)',1)[0]
        for token in ('Retry=Now+.35', 'Camera->GetCameraLocation()', 'Camera->GetCameraRotation()',
                      'if(Outside(P))', 'if(!Outside(Entry))continue;', 'Neighbours.ContainsByPredicate',
                      '!Room(Entry)', 'Show(false)'):
            self.assertIn(token,retry)
        self.assertNotIn('Queue>',bridge)
        offsets = list(map(float,re.search(r'for\(double Offset:\{([\d.,]+)\}',retry)[1].split(',')))
        limit = float(re.search(r'Square\(([\d.]+)\)',retry)[1])
        spacing = float(re.search(r'DistSquared2D\(Q,Entry\)<FMath::Square\(([\d.]+)\)',retry)[1])
        self.assertEqual(offsets[0],0.)
        self.assertGreater(limit,7950.)
        for direction in (-1,1):
            start = -17400 if direction>0 else 13400
            for along in range(-900,901,25):
                player = start+direction*along
                for look in (-1,1):
                    for arm in (0,350,590):
                        eye = player-look*arm
                        options = [start+direction*d for d in offsets]
                        def outside(p):
                            return abs(p-player)>limit or (p-eye)*look < -300
                        valid = [p for p in options if outside(p) and abs(p-player)>550]
                        self.assertTrue(valid)
                        self.assertTrue(all(-17400<=p<=13400 for p in valid))
                        # A preceding vehicle still reserves its full lane gap.
                        next_choices = [p for p in valid if abs(p-valid[0])>=spacing]
                        self.assertNotIn(valid[0],next_choices)
                        self.assertTrue(all(outside(p) for p in next_choices))

    def test_inventory_and_timer_ownership(self):
        self.assertEqual(len(streets), 5)
        self.assertEqual(len(models), int(re.search(r'ExtraTraffic=(\d+)', code)[1]))
        self.assertEqual(len(models), 24)
        self.assertEqual(sum(m in (2,3) for m in models), 6)
        self.assertTrue(all(0 <= m <= 9 for m in models))
        self.assertIn('DistrictDrive(W,Vehicle,Number-DistrictStart,Wheels,Body,CarState->LaneTimer)', field)
        self.assertIn('CreateWeakLambda(Vehicle,', code)
        self.assertEqual(code.count('SetTimer('), 1)
        self.assertIn('TWeakObjectPtr<USLStrokeMesh>', code)
        self.assertIn('if(Visible && Vehicle->IsHidden())', code)
        self.assertIn('if(Occupies(Player->GetActorLocation()', code)
        self.assertIn('Ride::WalkerInLane(Fleet,P,Path->At(D+Step)', code)
        self.assertIn('ClearTimer(Car.LaneTimer)', (bern.SRC/'SLRide.inl').read_text())
        for i, model in enumerate(models):
            group = i//6 if i<18 else 3 if i<22 else 4
            self.assertTrue(all(len(row) == (5 if group < 3 else 3) for row in knots(streets[group][0])))
            if model in (2,3):
                self.assertLess(group,3)

    def test_smooth_lanes_and_spacing(self):
        for street in streets:
            name = street[0]
            lines = [list(lane(street, j)) for j in range(1,len(knots(name)[0]))]
            for line in lines:
                for a,b in bern.segments(line):
                    self.assertTrue(67 < math.dist(a[:2],b[:2]) < 92, (name,a,b))
                    self.assertLess(abs(a[2]-b[2]), 13, (name,a,b))
            for points in zip(*lines):
                self.assertGreater(math.dist(points[0][:2], points[1][:2]), 329)
                for car,bike in zip(points[:2], points[2:]):
                    self.assertGreater(math.dist(car[:2], bike[:2]), 159)

    def test_braking_and_terminal(self):
        self.assertIn('if(!Offscreen(P) || !Offscreen(Start))return;', code)
        self.assertNotRegex(code, r'Queue>|Fmod\(D,')
        for token in ('Fleet.Traffic', 'ParkedAhead(W,P', 'Player->GetVelocity()', 'Fleet.Walkers'):
            self.assertIn(token, code)
        for fps in (12, 20, 30, 60, 120):
            for speed, brake in ((807.,370.), (445.,232.)):
                dt = min(.08,1/fps)
                gap = 1180.
                for _ in range(10*fps):
                    speed = min(speed, max(speed-brake*dt, math.sqrt(2*brake*gap)))
                    gap -= min(speed*dt,gap)
                    self.assertGreaterEqual(gap, 0)
                    if gap < 1.:
                        break
                self.assertLess(gap, 1.)

    @unittest.skipUnless(bern.REGION.is_file(), 'local Bern region not installed')
    def test_survey_height_and_building_clearance(self):
        ground = bern.Survey('runTest')
        ground.grid = bern.terrain()
        for street in streets:
            for col in range(1, len(knots(street[0])[0])):
                line = list(lane(street,col))
                half = 124 if col <= 2 else 49
                for a, b in bern.segments(line):
                    for p in (a, tuple((x+y)*.5 for x,y in zip(a,b))):
                        actual, nz = ground.floor(*p[:2])
                        self.assertLess(abs(actual-p[2]), 5., (street[0], col, p, actual))
                        self.assertGreater(nz, .95)
                    cells = {(int((p[0]+i)//12600)*12600, int((p[1]+j)//12600)*12600)
                             for p in (a,b) for i in (-half,half) for j in (-half,half)}
                    bins = {(int((p[0]+i)//500), int((p[1]+j)//500))
                            for p in (a,b) for i in (-half,half) for j in (-half,half)}
                    for cell in cells:
                        nearby = walls(cell)
                        for key in bins:
                            for tri in nearby.get(key,()):
                                self.assertTrue(clear(tri,a,b,half), (street[0], col, a, b))
        walls.cache_clear()


if __name__ == '__main__':
    unittest.main()
