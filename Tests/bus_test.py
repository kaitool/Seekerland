"""Run python3 -B Tests/bus_test.py to verify the two-stop shuttle geometry."""
import math
from pathlib import Path
import re
import unittest

SRC = Path(__file__).resolve().parents[1] / "Source" / "Seekerland"
BUS = (SRC / "SLBus.inl").read_text(encoding="utf-8")
GRID = (SRC / "BernPreview.h").read_text(encoding="utf-8")


def points(source, key):
    section = source.split(key, 1)[1].split("};", 1)[0]
    return [tuple(map(float, row)) for row in
            re.findall(r"\{(-?\d+),(-?\d+),(-?[\d.]+)\}", section)]


PATH = points(BUS, "const V Route[]={")
AXIS = points(GRID, "MonbijouTram[]={")
LENGTH = sum(math.dist(a[:2], b[:2]) for a, b in zip(PATH[1:-2], PATH[2:-1]))


class Bus(unittest.TestCase):
    def test_lane_and_grade(self):
        self.assertTrue(42480 < LENGTH < 42520)
        # Both bogies and the boarding tangent stay on the survey at each end.
        for a, b in ((PATH[0], PATH[1]), (PATH[-1], PATH[-2])):
            self.assertGreater(math.dist(a[:2], b[:2]), 600)
        for a, b in zip(PATH, PATH[1:]):
            self.assertGreater(a[1], b[1])
            self.assertLess(abs(b[2]-a[2])/math.dist(a[:2], b[:2]), .075)
            for i in range(16):
                x, y = [l+(r-l)*i/16 for l, r in zip(a, b)][:2]
                p, q = next((p, q) for p, q in zip(AXIS, AXIS[1:]) if p[1] <= y <= q[1])
                k = (q[0]-p[0])/(q[1]-p[1])
                east = (x-p[0]-k*(y-p[1]))/math.hypot(1, k)
                self.assertAlmostEqual(east, 195., delta=1.)
                self.assertLess(east+124, 334)  # painted platform kerb
        self.assertIn("D-334.", BUS)
        self.assertIn("D+334.", BUS)

    def test_door_aprons(self):
        # Existing MonbijouStop frames, also used by the ticket buyer paths.
        stops = [(PATH[1], -116227, 109000, .178, 2996., .046, 1000),
                 (PATH[-2], -121620.9, 67850, .122, 2056., -.005, 0)]
        for (x, y, z), x0, y0, k, base, rise, offset in stops:
            unit = math.hypot(k, 1)
            along = ((x-x0)*k+y-y0)/unit-offset
            east = (x-x0-(y-y0)*k)/unit
            self.assertAlmostEqual(along+63.5, 91.5, delta=1.)
            self.assertAlmostEqual(east, 195., delta=1.)
            self.assertAlmostEqual(z, base+(y-y0)*rise, delta=.2)
            # 35 cm capsule on first exit, between 334 cm kerb and 544 cm bench.
            landing = east+240.
            self.assertTrue(334.+35. < landing < 544.-35.)
            self.assertGreater(min(abs(along+63.5-u) for u in (-52., 244.)), 130.)
        for token in ("Gate.TramLeaf(K,-1.)", "Service->Leaf[K]=Leaf",
                      "TramLines(W).Run[2]=Service", "Service->Bus=true",
                      "Service->Step(D,Wait,Direction,false,Dt)", "Line.Boards[K]",
                      "Oxblood,X-23,X+23,81,21,83,89", "-184.,-94.,184.",
                      "Signs.Towards(*Service,Direction>0.?1:0)"):
            self.assertIn(token, BUS)

    def test_shuttle_and_braking(self):
        cap, braking = map(float, re.search(
            r"Goal=FMath::Min\(([\d.]+),FMath::Sqrt\(2\.\*([\d.]+)\*Free", BUS).groups())
        decel, accel = map(float, re.search(r"Goal<Speed\?([\d.]+):([\d.]+)\)", BUS).groups())
        self.assertIn("Service->Open>.001", BUS)
        self.assertIn("SL.TramPassenger", BUS)
        self.assertIn("SLLanes::ParkedAhead", BUS)
        for dt in (.12, 1/30, 1/90):
            for sign in (1, -1):
                stop = LENGTH if sign > 0 else 0.
                for obstruction in (None, 14860.):
                    d, speed, elapsed = LENGTH-stop, 0., 0.
                    target = stop if obstruction is None else obstruction
                    while abs(d-target) >= .5 and elapsed < 75:
                        free = abs(target-d)
                        goal = min(cap, math.sqrt(2*braking*free))
                        speed += max(-decel*dt, min(accel*dt, goal-speed))
                        d += sign*min(free, speed*dt)
                        self.assertGreaterEqual((target-d)*sign, -.001)
                        elapsed += dt
                    self.assertAlmostEqual(d, target, delta=.5)
                    if obstruction is None:
                        self.assertTrue(53 < elapsed < 62)


if __name__ == "__main__":
    unittest.main()
