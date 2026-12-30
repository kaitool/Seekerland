"""Static budgets for the Schützenmatte. These are not frame-time measurements."""
from collections import Counter
import math
from pathlib import Path
import re
import unittest


SRC = Path(__file__).resolve().parents[1] / 'Source' / 'Seekerland'
MODEL = (SRC / 'SLReitschule.inl').read_text()
STREET = (SRC / 'SLBernStreet.h').read_text()


def points(source, name):
    rows = source.split(name + '[]={', 1)[1].split('};', 1)[0]
    return [tuple(map(float, point.split(','))) for point in re.findall(r'\{([-\d.,]+)\}', rows)]


# The 449–491 m interval from the recorded station walk, sampled every metre.
START, END = points((SRC / 'SLWalkGuide.inl').read_text(), 'ReitPath')[17:19]
STEPS = math.ceil(math.dist(START, END) / 100)
WALK = [(START[0] + (END[0]-START[0]) * i/STEPS, START[1] + (END[1]-START[1]) * i/STEPS)
        for i in range(STEPS + 1)]


class ReitBudget(unittest.TestCase):
    def test_near_wind_and_full_approach_visibility(self):
        code = MODEL.split('static void ReitCanopy(', 1)[1].split('void ReitGrove()', 1)[0]
        mac = code.split('#if PLATFORM_MAC', 1)[1].split('#else', 1)[0]
        wind = int(re.search(r'SetWorldPositionOffsetDisableDistance\((\d+)\)', mac)[1])
        fade, end = map(int, re.search(r'SetCullDistances\((\d+),(\d+)\)', mac).groups())
        self.assertIn('bOverrideMinLOD=true', mac)
        self.assertIn('MinLOD=3;', mac)
        self.assertNotIn('ForcedLod', code)
        self.assertNotIn('SetCastShadow(false)', code)
        self.assertLess(code.index('AddInstances(Transforms,false,false,false)'), code.index('RegisterComponent()'))
        trees = points(MODEL, 'ReitTrees')
        self.assertEqual([len(trees[j::3]) for j in range(3)], [8, 8, 7])
        # Planar eligibility before visibility tests. Every crown remains
        # inside the fade start, including 5 m of camera displacement.
        distances = [[math.dist(p, t[:2]) for t in trees] for p in WALK]
        self.assertLess(max(map(max, distances)) + 500, fade)
        self.assertLess(fade, end)
        self.assertLess(end, 32500)
        active = [sum(d <= wind for d in row) for row in distances]
        self.assertGreaterEqual(min(active), 5)
        self.assertLessEqual(max(active), 7)
        self.assertLess(sum(active), len(trees) * len(WALK) * .30)

    def test_enclosed_equipment_has_its_own_range(self):
        centre = tuple(map(float, re.search(r'HallOrigin\(\)\{return V\((-\d+),(-\d+),', MODEL).groups()))
        interior = MODEL.split('void CommitReitInterior(', 1)[1].split('void ReitFrontDetails()', 1)[0]
        limit = float(re.search(r'Interior.Commit\(StoneMat,Master,([\d.]+)f\)', interior)[1])
        self.assertEqual(STREET.count('.CommitReitInterior(StoneMat,Master);'), 1)
        self.assertEqual(MODEL.count('ReitSoundcheck();'), 1)
        self.assertIn('Interior.ReitSoundcheck();', interior)
        self.assertGreater(min(math.dist(p, centre) for p in WALK) - 500, limit)
        # Include the entire hall, a 40 m approach from the portal and camera.
        self.assertGreater(limit, math.hypot(1463, 2538) + 4000 + 500)
        shell = MODEL.split('void ReitHall()', 1)[1].split('void ReitRanges()', 1)[0]
        self.assertIn('Box(Recess,-386,386,-2411,-2406,301,579)', shell)
        self.assertIn('Letter(TEXT("GROSSE HALLE")', shell)

    def test_flat_yard_complete_and_stitched_to_every_survey_interval(self):
        west, east, north = map(int, re.search(
            r'ReitWest=(-?\d+), ReitEast=(-?\d+), ReitNorth=(-?\d+)', MODEL).groups())
        toe, step, row = map(int, re.search(r'ToeY=(-?\d+),JoinY=ToeY-(\d+),Row=(\d+)', MODEL).groups())
        join = toe - step
        self.assertIn('Face(Stone,Flat(X+600,JoinY),Flat(X+600,ToeY),D,A', MODEL)
        self.assertIn('Face(Stone,A,D,Flat(X+200,ToeY),Flat(X,ToeY)', MODEL)
        self.assertIn('Frame(Centre,Centre+V::ForwardVector)', MODEL)
        edges = Counter()
        twice_area = 0
        for x in range(west, east, 600):
            panels = [((x,y), (x+600,y), (x+600,y+row), (x,y+row)) for y in range(north, join, row)]
            panels.extend([((x+600,join), (x+600,toe), (x+400,toe), (x,join)),
                           ((x,join), (x+400,toe), (x+200,toe), (x,toe))])
            for a, b, c, d in panels:
                for u, v, w in [(a,b,c), (a,c,d)]:
                    area = (v[0]-u[0])*(w[1]-u[1]) - (v[1]-u[1])*(w[0]-u[0])
                    self.assertGreater(area, 0)
                    sides = [math.dist(u,v), math.dist(v,w), math.dist(w,u)]
                    self.assertLess(max(sides)**2/area, 6)
                    twice_area += area
                    for pair in [(u,v), (v,w), (w,u)]:
                        edges[tuple(sorted(pair))] += 1
        self.assertEqual(twice_area, 2*(east-west)*(toe-north))
        for (a, b), count in edges.items():
            border = a[0] == b[0] in (west, east) or a[1] == b[1] in (north, toe)
            self.assertEqual(count, 1 if border else 2, (a,b))
        for x in range(west, east, 200):
            self.assertEqual(edges[((x,toe), (x+200,toe))], 1)

    def test_exposed_steel_and_grates(self):
        bridge = MODEL.split('void SchuetzenViadukt()', 1)[1].split('void ReitPrint(', 1)[0]
        left, right = map(float, re.search(r'double L=([-\d.]+),R=([\d.]+)', bridge).groups())
        self.assertIn('Web=Y+S*9,Outer=Y+S*13', bridge)
        self.assertIn('Rise(0,0,602-485)', bridge)
        self.assertIn('for(double X:{A,A+9})', bridge)
        self.assertNotIn('Box(PowderSteel', bridge)
        ribs = 2 * math.ceil((right-left-45)/228)
        self.assertEqual(ribs, 282)
        self.assertIn('K<9;++K)GrateBar(', MODEL)
        self.assertRegex(MODEL, r'K<12;\+\+K\)\s+GrateBar\(')
        bars = 4*9 + 2*11*12
        # Three visible faces per rib, one top surface per grate bar.
        self.assertEqual(ribs*(12-6) + bars*(12-2), 4692)

    def test_pier_edge_marks_taper_above_ground(self):
        road = points(MODEL, 'Neubrueck')
        heights = list(map(float, re.search(r'LaneZ\[\]=\{([^}]+)', MODEL)[1].split(',')))
        ground = float(re.search(r'ReitGround=([\d.]+)', MODEL)[1])
        lip = []
        for i, width, h in [(6,236,heights[6]), (7,251,heights[7]-60), (8,256,ground+1)]:
            a, b = road[i-1], road[i+1]
            t = (515 + width) / math.dist(a,b)
            lip.append((road[i][0]+(b[1]-a[1])*t, road[i][1]-(b[0]-a[0])*t, h-ground))
        self.assertEqual(lip[1][2], 65)
        self.assertLess(math.dist(lip[1][:2], (-83308,-63994)), 170)  # observed bicycle stop
        paint = MODEL.split('auto MarkRamp=', 1)[1].split('auto Road=', 1)[0]
        self.assertNotRegex(paint, r'Block\(|Face\((Stone|Slate)')
        self.assertIn('MarkRamp(TopOut,MidOut,6)', paint)
        self.assertIn('MarkRamp(MidOut,Corner,7)', paint)
        for a, b in zip(lip, lip[1:]):
            length = math.dist(a[:2], b[:2])
            ends = [a[2]+(b[2]-a[2])*(d+72)/length for d in range(42, int(length)-72, 145)]
            painted = [h for h in ends if h >= 16]
            self.assertGreaterEqual(len(painted), 10)
            self.assertGreaterEqual(min(painted) - 12, 4)


if __name__ == '__main__':
    unittest.main()
