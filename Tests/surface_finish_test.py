"""Street finish, glass and receiver regressions without editor dependencies."""
import ast
import math
import re
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import MagicMock

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'Source/Seekerland'
ART = ROOT / 'Content/Python/sl_art.py'


def functions(**env):
    module = ast.parse(ART.read_text(encoding='utf-8'))
    active = {'shader', 'prop', 'material', 'refresh_surfaces'}
    nodes = [node for node in module.body if isinstance(node, ast.FunctionDef) and node.name in active]
    exec(compile(ast.Module(body=nodes, type_ignores=[]), str(ART), 'exec'), env)
    return SimpleNamespace(**env)


class Finish(unittest.TestCase):
    def test_bridge_receivers_keep_paint_and_crossings_clear(self):
        bridge = (SRC/'SLBrueckenband.inl').read_text()
        self.assertEqual((SRC/'SLBernStreet.h').read_text().count('BridgeWear(Deck);'), 1)
        self.assertIn('MakeFromXZ(-Normal,Run)', bridge)
        marks = re.findall(r'Mark\(TEXT\("(\w+)"\),([-.\d,]+)f\);', bridge)
        self.assertEqual(sum(name.startswith('TyreTread') for name, _ in marks), 2)
        for name, args in marks:
            x, y, length, width, strength = map(float, args.split(','))
            self.assertIn('TEXT("'+name+'")', (SRC/'BernPreview.h').read_text())
            self.assertGreater(x-width/2, 2210)
            self.assertLess(x+width/2, 3290)
            self.assertGreater(y-length/2, -6010)
            self.assertLess(y+length/2, 3090)
            self.assertLess(strength, .6)
            if name.startswith('TyreTread'):
                self.assertGreater(length, 3*width)
                self.assertTrue(all(abs(x-line) > width/2+11 for line in (2390,2750,3110)))
        self.assertIn('if(Y>2790. && Y<3500.)continue;', bridge)
        self.assertNotIn('Block(', bridge)

    def test_office_blinds_and_recessed_glass(self):
        office = (SRC/'SLBrueckenband.inl').read_text().split('void Brueckenband()')[1]
        self.assertIn('Skin(State%5?Glass:DeepGlass', office)
        self.assertIn('Box(Graphite,Mid-2.3,Mid+2.3', office)
        self.assertNotIn('ShopPane', office)
        self.assertNotIn('RailBlue', office)
        for state in range(23):
            self.assertGreater(210-(3+(state*7)%18)*7-3, 51)

    def test_stable_refresh_scopes_and_revisions(self):
        art = functions()
        apply = MagicMock()
        art.refresh_surfaces.__globals__['material'] = apply
        art.refresh_surfaces('roads')
        calls = apply.call_args_list.copy()
        self.assertEqual([row.kwargs['family'] for row in calls], ['carriage', 'forecourt'])
        apply.reset_mock()
        art.refresh_surfaces('roads')
        self.assertEqual(calls, apply.call_args_list)
        apply.reset_mock()
        art.refresh_surfaces('windows')
        self.assertEqual({row.kwargs['family'] for row in apply.call_args_list},
                         {'interior', 'shop', 'pane', 'pane2'})
        self.assertEqual(len({row.kwargs['revision'] for row in calls+apply.call_args_list}), 6)
        apply.reset_mock()
        art.refresh_surfaces('parks')
        self.assertEqual({row.kwargs['family'] for row in apply.call_args_list}, {'commons', 'basin'})

    def test_pending_local_graphs_and_compact_section_slots(self):
        preview = (SRC/'BernPreview.h').read_text()
        deck = (SRC/'SLBernStreet.h').read_text()
        self.assertIn('!FPlatformProperties::RequiresCookedData() || Usable(M)', preview)
        self.assertIn('SurveyFinish(PavedSurface)', preview)
        self.assertIn('SurveyFinish(PaneFinish.Get())', preview)
        self.assertIn('SLRegion::SurveyFinish(Coat)', deck)
        self.assertIn('if(Id==ShopPane){Mesh->ClearMeshSection(Slot);', deck)
        self.assertNotIn('Mesh->ClearMeshSection(Id)', deck)

    def test_existing_revision_does_not_rebuild(self):
        assets, editor = MagicMock(), MagicMock()
        assets.load_asset.return_value = SimpleNamespace()
        assets.get_metadata_tag.return_value = 'tag'
        art = functions(A=assets, M=editor, u=SimpleNamespace(Material=SimpleNamespace), ROOT='/Game')
        art.material('M_BernFahrbahn', family='carriage', revision='tag')
        editor.delete_all_material_expressions.assert_not_called()
        assets.save_loaded_asset.assert_not_called()

    def test_metre_profile_and_bridge_slope(self):
        deck = (SRC/'SLBernStreet.h').read_text()
        preview = (SRC/'BernPreview.h').read_text()
        for word in ('Grid->CarriageFinish.Get()', 'FVector2D(Q.X*.01,Q.Y*.01)',
                     'Profile.Emplace(FarEdge?Half:-Half,Half)', 'SLRegion::FGrid::RainRetention(N)'):
            self.assertIn(word, deck)
        self.assertIn('Ink==0 || Ink==5 || Ink==12', preview)
        self.assertIn('Id==6 || Id==12', preview)
        self.assertIn('Parent.InverseTransformPosition(Spot)', preview)
        for first, last in ((1080.,10690.), (10690.,1080.)):
            half = min(first,last)*.005
            profile = [half if ((k in (1,2)) if first < last else k >= 2) else -half for k in range(4)]
            self.assertEqual(sum(profile), 0)
            self.assertEqual(max(profile)-min(profile), 10.8)
            self.assertEqual(profile[0], profile[3 if first < last else 1])
        self.assertAlmostEqual((629/11700) / math.hypot(1,629/11700), .05368, places=4)

    def test_filters_and_view_dependent_depth(self):
        shader = functions().shader
        street = shader(False,'carriage')
        for token in ('slCrack = slNear', 'slMottle', 'slMatte', 'slRidges', 'saturate(GradeMask)'):
            self.assertIn(token, street)
        for kind in ('shop', 'pane', 'pane2'):
            code = shader(False,kind)
            for token in ('ddx(GlassPosition)', 'dot(slAlong', 'slVeil', 'slBack', 'slRim', 'slFade'):
                self.assertIn(token,code)
        room = shader(False,'interior')
        self.assertIn('ledgeDepth*view', room)
        self.assertIn('step(ledgeDepth,hit)', room)


if __name__ == '__main__':
    unittest.main()
