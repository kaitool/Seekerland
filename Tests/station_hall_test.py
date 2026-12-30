"""Bern hall details in local centimetres. Run without a game client."""
import math
from pathlib import Path
import re
import unittest

SRC = Path(__file__).resolve().parents[1] / "Source" / "Seekerland"
details = (SRC / "SLBahnhofhalle.inl").read_text()
street = (SRC / "SLBernStreet.h").read_text()
jobs = (SRC / "SLTownLife.inl").read_text()
route = (SRC / "SLBahnhofWeg.inl").read_text()


def numbers(src, pattern):
    return tuple(map(float, re.search(pattern, src).groups()))


class StationHall(unittest.TestCase):
    def test_seat_section_and_walking_line(self):
        source = details.split("Profile[]=", 1)[1].split("};", 1)[0]
        section = [tuple(map(float, row)) for row in
                   re.findall(r"\{([\d.]+),([\d.]+),([\d.]+),\w+\}", source)]
        self.assertGreater(len(section), 3)
        for i, (z, inner, outer) in enumerate(section):
            self.assertLess(inner, outer)
            if i:
                self.assertGreater(z, section[i-1][0])
        x, y, base = numbers(street, r"const V Centre\((3800),(-3100),(\d+)\);")
        mid, height = numbers(street, r"Block\(3800,-3100,(\d+),\d+,\d+,(\d+)\)")
        self.assertEqual(base + section[0][0], mid-height)
        self.assertEqual(base + section[-1][0], mid+height)
        radius = max(row[2] for row in section)
        line = route.split("HallRoute[]=", 1)[1].split("};", 1)[0]
        points = [tuple(map(float, pair)) for pair in re.findall(r"\{(\d+),(-\d+),3654\}", line)]
        self.assertGreater(len(points), 4)
        for (a, b), (c, d) in zip(points, points[1:]):
            u, v = c-a, d-b
            t = min(1, max(0, ((x-a)*u+(y-b)*v)/(u*u+v*v)))
            self.assertGreater(math.hypot(a+t*u-x, b+t*v-y), radius+45)

    def test_passage_clearance_and_sign(self):
        src = street.split("void NeuengassPassage()", 1)[1].split("void BollwerkSteg()", 1)[0]
        bottom, top = numbers(src, r"Box\(Slate,4904,Bottom,(-\d+),(-\d+),")
        centre, spring, half = numbers(details, r"Centre=(-[\d.]+),Spring=([\d.]+),Half=([\d.]+)")
        self.assertEqual(centre, (bottom+top)/2)
        layers = details.split("Layers[]=", 1)[1].split("};", 1)[0]
        radii = [tuple(map(float, pair)) for pair in re.findall(r"\{[\d.]+,([\d.]+),([\d.]+),", layers)]
        self.assertGreater(len(radii), 1)
        for outer, inner in zip(radii, radii[1:]):
            self.assertEqual(outer[0], inner[1])
        self.assertGreaterEqual(half+radii[-1][0], (top-bottom)/2)
        self.assertGreater(spring-7, 200)
        left, right, high = numbers(src, r"Box\(SbbBlue,X-9,X\+9,(-\d+),(-\d+),\d+,(\d+)\)")
        self.assertGreater(half, max(right-centre, centre-left))
        self.assertGreater(spring+radii[-1][0]-7, high)

    def test_bakery_customer_lane(self):
        bakery = street.split("void Concourse()", 1)[1].split("if(K==6){", 1)[1]
        case, half_case = numbers(bakery, r"Block\(0,(\d+),\d+,\d+,(\d+),")
        window, half_window = numbers(bakery, r"Block\(X,(\d+),\d+,\d+,(\d+),")
        start, end = numbers(jobs, r'SL.Bakery"\),Station\(4860-(\d+),[^)]+\),Station\(4860-(\d+),')
        # The two surfaces are parallel, so the extrema of the straight
        # customer's path also guarantee clearance at every intermediate step.
        self.assertGreater(min(start, end)-case-half_case, 45)
        self.assertGreater(window-half_window-max(start, end), 45)

    def test_visual_only(self):
        self.assertNotRegex(details, r"\b(Block|Letter|Glow|NewObject|LoadObject)\(")
        self.assertNotRegex(details, r"\b(?:Box|Face|Rod)\((?:Stone|Slate),")


if __name__ == "__main__":
    unittest.main()
