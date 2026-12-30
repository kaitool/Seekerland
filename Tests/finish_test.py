"""Material generation contracts. Runs without Unreal, Fab or a local level."""
import ast
from pathlib import Path
from types import SimpleNamespace as Box
import unittest
from unittest.mock import MagicMock

ROOT = Path(__file__).resolve().parents[1]
PY = ROOT / "Content" / "Python"
ART = ast.parse((PY / "sl_art.py").read_text(encoding="utf-8"))
SETUP = (PY / "sl_prepare_ground.py").read_text(encoding="utf-8")
FUNCS = [n for n in ART.body if isinstance(n, ast.FunctionDef) and n.name in ("shader", "prop", "material")]


def functions(**env):
    exec(compile(ast.Module(body=FUNCS, type_ignores=[]), "sl_art.py", "exec"), env)
    return Box(**env)


class Finishes(unittest.TestCase):
    def test_generation_paths(self):
        studio = ast.parse((ROOT / "Tools/studio.py").read_text(encoding="utf-8"))
        prepare = next(node for node in studio.body if isinstance(node, ast.FunctionDef) and node.name == "prepare_ground")
        targets = next(node.value for node in prepare.body if isinstance(node, ast.Assign))
        paths = eval(compile(ast.Expression(targets), "targets", "eval"), {"ROOT": ROOT})
        self.assertEqual(len(paths), len(set(paths)))
        lookup = MagicMock()
        lookup.does_asset_exist.return_value = True
        lookup.load_asset.return_value = Box()
        gen = functions(ROOT="/Game/Seekerland/Materials", A=lookup, u=Box(Material=Box))
        for kind, name in (("gasse","Gassen_V5"), ("footway","Trottoir_V4"), ("interior","Fenstertiefe_V4"),
                           ("tram","Tramlack_V4"), ("aare","Aare_V5"), ("stripe","Markierung_V4"),
                           ("facade","Haustein_V3"), ("basin","Becken_V3"), ("hallfloor","Hallenboden_V4")):
            expected = "M_Bern"+name
            gen.material(expected.rsplit("_",1)[0], family=kind)
            lookup.load_asset.assert_called_with("/Game/Seekerland/Materials/"+expected)
            self.assertIn(ROOT / "Content/Seekerland/Materials" / (expected+".uasset"), paths)
        for label in ("Gassen_V5","Trottoir_V4","Fenstertiefe_V4","Tramlack_V4"):
            self.assertIn("M_Bern"+label, SETUP)

    def test_clear_coat_and_default_lit(self):
        for mode in ("available", "split_suffix", "missing", "rejected"):
            with self.subTest(mode=mode):
                ue, api, assets, pins = MagicMock(), MagicMock(), MagicMock(), Box(
                    MP_NORMAL=1, MP_ROUGHNESS=2, MP_AMBIENT_OCCLUSION=3, MP_BASE_COLOR=4)
                assets.does_asset_exist.return_value = False
                ue.MaterialShadingModel = Box(MSM_CLEAR_COAT="coat", MSM_DEFAULT_LIT="lit")
                if mode != "missing":
                    for i in range(2):
                        setattr(pins, ("MP_CUSTOM_DATA_" if mode == "split_suffix" else "MP_CUSTOM_DATA")+str(i), 5+i)
                api.connect_material_property.side_effect = lambda _, key, prop: mode != "rejected" or prop != 6
                gen = functions(ROOT="/Game", A=assets, u=ue, M=api, T=MagicMock(), P=pins)
                obj = gen.material("M_BernTramlack", family="tram")
                bound = [c.args[-1] for c in api.connect_material_property.call_args_list]
                self.assertEqual(bound, [4,1,2,3] if mode == "missing" else [4,1,2,3,5,6])
                if mode != "missing":
                    obj.set_editor_property.assert_called_with("shading_model", "lit" if mode == "rejected" else "coat")
                assets.save_loaded_asset.assert_called_once_with(obj,False)
                assets.load_asset.assert_not_called()

    def test_metric_relief_and_wear(self):
        shader = functions().shader
        checks = {"tram": ("trPeel", "trDetail"), "tramcoat": ("Lacquer =", "LacquerRough ="),
                  "interior": ("deposit", "paneGrad", "max(abs(determinantUV)", "Radiance="),
                  "gasse": ("bcVegetation", "bcCrown", "bcWear", "saturate(GradeMask)"),
                  "footway": ("swExposed","swWick", "swCrack", "saturate(GradeMask)")}
        for kind, tokens in checks.items():
            code = shader(False, kind)
            for token in (*tokens,"StoneNormal","StoneRough","StoneAO","RainAmount"):
                self.assertIn(token, code)
            for left,right in ("{}", "()"):
                self.assertEqual(code.count(left), code.count(right))
        self.assertNotIn("Lacquer", shader(False, "tram"))
        # Convert the same height gradient back from rotated or mirrored screen axes.
        for a,b,c,d in ((.004,0.,0.,.006),(0.,.006,-.004,0.),(-.002,.003,.001,.006)):
            det = a*d-b*c
            x,y = 13*a-2*b, 13*c-2*d
            self.assertAlmostEqual((x*d-y*b)/det, 13.)
            self.assertAlmostEqual((a*y-c*x)/det, -2.)


if __name__ == "__main__":
    unittest.main()
