"""Measured street inserts. Run with python3 -B Tests/fab_altstadt_test.py.
SL_BERN_GEO may point to an installed Content/Geo/Bern directory.
"""
import math
import os
from pathlib import Path
import re
import unittest
from unittest.mock import patch

if __package__:
    from . import riverside_test as bern
else:
    import riverside_test as bern


GEO = Path(os.environ.get('SL_BERN_GEO', bern.REGION.parent)).resolve()
REGION = GEO / 'region.bin'
PACK = GEO.parents[1] / 'ParisianStreet' / 'Meshes'
CODE = (bern.SRC / 'SLAltstadtFenster.inl').read_text()
COURSES = CODE.split('const FStreetWall Sites[]={', 1)[1].split('};', 1)[0]
MIDPOINTS = CODE.split('const FVector FacadeMidpoints[]={', 1)[1].split('};', 1)[0]
NAMES = ('SpitalWest', 'MarktNord', 'MarktSued', 'KramWest')
SITES = [tuple(map(float, row)) for row in re.findall(
    r'\{V\((-?\d+),(-?\d+),0\),V\((-?\d+),(-?\d+),0\),'
    r'([.\d]+),([.\d]+),([.\d]+),([.\d]+),(\d+),([.\d]+),(\d+)\}', COURSES)]
TRIM = {tuple(map(float, row.split(','))) for row in re.findall(r'\{([-.,\d]+)\}', MIDPOINTS)}
# Measured mesh bounds, cm. Y is local to the unshifted wall datum, Z to
# the bottom of each module. The meshes have different pivot heights.
BOUNDS = {
    'A': (-23.79, 16.48, 307.895, 2130),
    'B': (-16.06, 17.80, 318.045, 888),
    'D': (-20.80, 10., 307.895, 674),
    'E': (-10., 17.80, 318.045, 802),
}
PANELS = (('D', 'E'), ('B', 'A'), ('E', 'D'), ('D', 'B'))


def local(site, point):
    x, y, u, v = site[:4]
    length = math.hypot(u-x, v-y)
    c, s = (u-x)/length, (v-y)/length
    dx, dy = point[0]-x, point[1]-y
    return c*dx+s*dy, c*dy-s*dx


class Facades(unittest.TestCase):
    def test_placement_and_clearance(self):
        self.assertEqual(len(SITES), 4)
        self.assertEqual(len(TRIM), 6)
        for i, site in enumerate(SITES):
            x, y, u, v, grade, first, step, coping, bays, scale, planter = site
            length = math.hypot(u-x, v-y)
            pitch = (length-10)/bays
            self.assertIn(int(planter), range(int(bays)))
            self.assertGreater(pitch-300.01*scale, 35.)
            self.assertGreater(first-59., grade+201.+49.+12.)
            self.assertGreater(coping-50., first+step*2+236.)
            for j, kind in enumerate(PANELS[i]):
                low_y, high_y, height, _ = BOUNDS[kind]
                self.assertGreater(31.+low_y*scale, 6.)
                self.assertLess(31.+high_y*scale, 50.)
                self.assertGreater(step-26., height*scale)
                self.assertGreater(first+step*j-grade, 300.)
            # Separate from the legacy central-window pass (abs(X)<=25200).
            self.assertLess(.5*(x+u), -25200.)
        self.assertGreater(SITES[0][5]-59., 4410.)
        self.assertIn('AltstadtShop(Place,256.,495.', CODE)
        self.assertIn('AltstadtShop(Place,795.,R-8.', CODE)
        self.assertIn('501,789,-1,14,4411.', CODE)

    def test_render_only_and_state_restored(self):
        self.assertNotRegex(CODE, r'\b(?:LoadObject|Block|SetActorLocation|TickComponent)\(')
        self.assertNotRegex(CODE, r'\b(?:Face|Box|Rod)\((?:Stone|Slate),')
        for token in ('SLFab::Exists(Asset)', 'RequestAsyncLoad(', 'TWeakObjectPtr<AActor>',
                      'GetUsageByFlag(MATUSAGE_InstancedStaticMeshes)', 'SetCollisionEnabled(ECollisionEnabled::NoCollision)',
                      'SetCanEverAffectNavigation(false)', 'SetGenerateOverlapEvents(false)', 'SetCastShadow(false)',
                      'Pane(PaleStone,-60,60', 'Origin=OldOrigin;Along=OldAlong;Out=OldOut;Span=OldSpan;'):
            self.assertIn(token, CODE)
        links = ' '.join((bern.SRC / name).read_text() for name in
                         ('SLWerdt.inl', 'SLMarktgasse.inl', 'SLKramDetails.inl'))
        for name in NAMES:
            self.assertEqual(links.count('AltstadtFrontage(EGasse::'+name+');'), 1)
        self.assertIn('if(Anchor==-22596.)', links)
        self.assertEqual(links.count('#include "SLAltstadtFenster.inl"'), 2)

    def test_shopfront_sweep_and_headroom(self):
        # UE_DOUBLE_PI is pi, UE_DOUBLE_TWO_PI is a full revolution.
        self.assertIn('UE_DOUBLE_PI*I/12.', CODE)
        self.assertIn('UE_DOUBLE_TWO_PI*N/12.', CODE)
        self.assertIn('I*UE_DOUBLE_PI/4.', CODE)
        toe = float(re.search(r'Toe\(A,69,Z\+([.\d]+)\)', CODE)[1])
        lower = [toe - 8 - 6*math.sin(i*math.pi/4) for i in range(5)]
        self.assertEqual(min(lower), 249.)
        self.assertAlmostEqual(lower[0], lower[-1])
        self.assertGreater(SITES[0][5]-59., SITES[0][4]+274.)

    def test_lod_and_cost(self):
        limit = float(re.search(r'MoveTemp\(Panels\),300\.,([\d.]+)f', CODE)[1])
        costs = [int(site[8])*sum(BOUNDS[k][3] for k in pair)+548
                 for site, pair in zip(SITES, PANELS)]
        self.assertEqual(sum(int(s[8])*2 for s in SITES), 22)
        self.assertLessEqual(sum(costs), 23500)
        # The two sides of Marktgasse can be visible together. No two
        # different streets share a full-detail viewing radius.
        self.assertLessEqual(max(costs[0], costs[1]+costs[2], costs[3]), 13200)
        for i, a in enumerate(SITES):
            for j, b in enumerate(SITES[:i]):
                if (i, j) == (2, 1):
                    continue
                self.assertGreater(min(a[0], a[2])-max(b[0], b[2]), 2*limit+200.)
        self.assertIn('MoveTemp(Pot),60.52,4200.f', CODE)

    @unittest.skipUnless(PACK.is_dir(), 'optional ParisianStreet meshes absent')
    def test_measured_asset_registry(self):
        assets = {'SM_WindowKit_Window_3m_'+k: v[3] for k, v in BOUNDS.items()}
        assets['SM_PlanterKit_Box_A'] = 548
        for name, triangles in assets.items():
            self.assertIn('/Game/ParisianStreet/Meshes/'+name+'.'+name, CODE)
            data = (PACK / (name+'.uasset')).read_bytes()
            for field, value in [(b'Triangles', triangles), (b'LODs', 4)]:
                numbers = re.findall(field+rb'\x00....([0-9]+)\x00', data, re.DOTALL)
                self.assertEqual(int(numbers[-1]), value, name)


@unittest.skipUnless(REGION.is_file(), 'local Bern region not installed')
class Survey(unittest.TestCase):
    def test_measured_frontages_and_trim(self):
        observed = set()
        with patch.object(bern, 'REGION', REGION):
            for site in SITES:
                x, y, u, v = site[:4]
                cell = (int((x+u)*.5//12600)*12600, -25200)
                triangles = bern.survey_section(cell, 2)
                length = math.hypot(u-x, v-y)
                for end in [(x, y), (u, v)]:
                    heights = [z for tri in triangles for a, b, z in tri if (a, b)==end]
                    self.assertTrue(heights, end)
                    self.assertGreater(max(heights), site[7]+5.)
                # Replay selection on the measured wall itself, without
                # admitting courtyard or return edges at similar coordinates.
                for tri in triangles:
                    top = max(range(3), key=lambda k: tri[k][2])
                    a, b = tri[(top+1)%3], tri[(top+2)%3]
                    if abs(a[2]-b[2])>12. or tri[top][2]<max(a[2], b[2])+65. or math.dist(a[:2], b[:2])<188.:
                        continue
                    if not all(abs(local(site, p)[1])<1. for p in tri):
                        continue
                    middle = tuple((q+r)*.5 for q, r in zip(a, b))
                    if 0. < local(site, middle)[0] < length:
                        self.assertGreater((b[0]-a[0])*(u-x)+(b[1]-a[1])*(v-y), 0.)
                        observed.add(middle)
        self.assertEqual(observed, TRIM)
        for q, interval in [((-77802, -15655), (514., 516.)), ((-77551, -15714), (773., 776.))]:
            pos = local(SITES[0], q)[0]
            self.assertTrue(interval[0] < pos < interval[1])


if __name__ == '__main__':
    unittest.main()
