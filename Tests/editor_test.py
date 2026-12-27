"""Offline editor checks. Run without Unreal and without access to real player files."""
from pathlib import Path
from tempfile import TemporaryDirectory
from types import SimpleNamespace
import importlib.util
import sys
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]


def load(name, path):
    spec = importlib.util.spec_from_file_location(name, ROOT / path)
    item = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(item)
    return item


class EditorTest(unittest.TestCase):
    def setUp(self):
        self.temp = TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name).resolve()
        (self.root / "Seekerland.uproject").touch()
        self.builder = load("builder", "Content/Python/build_bern.py")
        self.builder.ROOT = self.root
        self.target = self.root / "Content/Geo/Bern"
        self.payload = {"preview.bin": b"cells", "manifest.json": b"{}", "field.png": b"png"}

    def test_explicit_inspection(self):
        checker = load("sl_editor_test", "Content/Python/init_unreal.py")
        self.assertFalse(checker.requested(self.root, ""))
        flag = self.root / "Saved/PlayBern"
        flag.mkdir(parents=True)
        self.assertTrue(checker.requested(self.root, ""))
        for option in ("-Unattended", "-game", "-server", "-run=Cook", "-ExecutePythonScript=x.py"):
            self.assertFalse(checker.requested(self.root, option))
        (flag / "inspection.txt").touch()
        self.assertFalse(checker.requested(self.root, ""))

    def test_publish_twice(self):
        self.builder.publish(self.payload)
        self.builder.publish(self.payload)
        self.assertEqual({p.name:p.read_bytes() for p in self.target.iterdir()}, self.payload)

    def test_conflict_preserved(self):
        self.target.mkdir(parents=True)
        source = self.target / "preview.bin"
        source.write_bytes(b"existing")
        with self.assertRaises(FileExistsError):
            self.builder.publish(self.payload)
        self.assertEqual(source.read_bytes(), b"existing")
        self.assertEqual(list(self.target.iterdir()), [source])

    def test_missing_input(self):
        with self.assertRaisesRegex(ValueError, "Copy"):
            self.builder.collect()

    def test_unsafe_session(self):
        levels = SimpleNamespace(is_in_play_in_editor=lambda: False)
        saves = SimpleNamespace(get_dirty_map_packages=lambda: [], get_dirty_content_packages=lambda: [])
        paths = SimpleNamespace(project_dir=lambda: str(self.root), convert_relative_path_to_full=str)
        editor = SimpleNamespace(get_editor_subsystem=lambda cls: levels, LevelEditorSubsystem=object,
                                 EditorLoadingAndSavingUtils=saves, Paths=paths,
                                 EditorAssetLibrary=SimpleNamespace(does_asset_exist=lambda path: False))
        art = SimpleNamespace(material=None, daylight=None, surfaces=None)
        with patch.dict(sys.modules, unreal=editor, sl_art=art), patch.object(sys, "path", sys.path.copy()):
            launch = load("bootstrap", "Content/Python/bootstrap_bern.py")
        launch.__file__ = str(self.root / "Content/Python/bootstrap_bern.py")
        target = launch.check_session()
        for obj, name in [(levels, "is_in_play_in_editor"), (saves, "get_dirty_content_packages"),
                          (saves, "get_dirty_map_packages")]:
            with patch.object(obj, name, return_value=True), self.assertRaisesRegex(RuntimeError, "save"):
                launch.check_session()
        target.parent.mkdir(parents=True)
        target.with_suffix(".receipt").touch()
        with self.assertRaisesRegex(RuntimeError, "receipt"):
            launch.check_session()

    def test_interval_statistics(self):
        module = load("sl_editor_test", "Content/Python/init_unreal.py")
        data = module.timing([.12, .10, .07, .05, .04, .035, .031] + [.02]*113)
        self.assertEqual((data["median_ms"], data["p95_ms"], data["p99_ms"], data["max_ms"]),
                         (20., 31., 100., 120.))
        self.assertRaises(ValueError, module.timing, [0.] * 120)
        self.assertRaises(ValueError, module.timing, [.01] * 119)

    def test_sdk_patch_range(self):
        key = load("studio", "Tools/studio.py").version_key
        self.assertEqual(key("27.3"), key("27.3.0"))
        self.assertTrue(key("26.9.0") < key("27.3") < key("27.9.0") < key("27.9.1"))


if __name__ == "__main__":
    unittest.main()
