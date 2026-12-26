import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace

from tools.image.compare import compare, temporary_compare
from tools.image.source import File, open_source


class ComparisonTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.asset = self.root / "data" / "Asset.bin"
        self.asset.parent.mkdir()
        self.ini = self.root / "Oblivion_default.ini"
        self.ini.write_bytes(b"ini")
        contents = {
            "Data/ASSET.BIN": bytes(range(256)) * 4096,
            "OBLIVION_DEFAULT.INI": b"ini",
            "Oblivion.exe": b"exe",
        }
        self.asset.write_bytes(contents["Data/ASSET.BIN"])
        self.image = SimpleNamespace(
            geometry={"sectors_per_cluster": 8, "bytes_per_sector": 512},
            files={name: File(len(data), 0) for name, data in contents.items()},
            read_at=lambda name, pos, size: contents[name][pos:pos + size],
        )
        self.image.files["Data/ASSET.BIN"] = File(
            1048576, 0, ((0, 2**32 - 4096, 8192), (8192, 2**32 + 8192, 1040384))
        )

    def compare_local(self):
        with open_source(self.root, image=False) as directory:
            return compare(self.image, directory)

    def test_player_assets_and_deterministic_ranges(self):
        report = self.compare_local()
        self.assertEqual(report, self.compare_local())
        self.assertEqual(report["omitted"], ["oblivion.exe"])
        for kind in ("cluster", "extent", "cross4GiB", "above4GiB"):
            self.assertEqual(report["checks"][kind], 1)

    def test_missing_and_extra(self):
        self.ini.unlink()
        (self.asset.parent / "extra.txt").touch()
        with self.assertRaisesRegex(ValueError, "missing.*oblivion_default.ini.*extra.txt"):
            self.compare_local()
        self.ini.write_bytes(b"ini")
        self.asset.unlink()
        with self.assertRaisesRegex(ValueError, "missing.*asset.bin"):
            self.compare_local()

    def test_digest_outside_spot_checks(self):
        with self.asset.open("r+b") as file:
            file.seek(500000)
            file.write(b"!")
        with self.assertRaisesRegex(ValueError, "ASSET.BIN.*SHA-256"):
            self.compare_local()

    def test_eof(self):
        raw = self.image.read_at
        self.image.read_at = lambda name, pos, size: raw(name, pos, size) or b"!"
        with self.assertRaisesRegex(ValueError, "ASSET.BIN.*eof.*1048576"):
            self.compare_local()

    def test_temporary_cleanup(self):
        build = self.root / "build"
        self.assertEqual(temporary_compare(self.image, build)["files"], 3)
        self.assertEqual(list(build.iterdir()), [])
        self.image.read_at = lambda *args: b""
        with self.assertRaisesRegex(ValueError, "short read"):
            temporary_compare(self.image, build)
        self.assertEqual(list(build.iterdir()), [])
