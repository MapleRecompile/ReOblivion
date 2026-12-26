import json
from pathlib import Path
import shutil
from struct import pack
from tempfile import TemporaryDirectory
from types import SimpleNamespace
import unittest

from tools.analyze.sdp import extract, run


def source(version=100):
    files = {}
    for package in (2, 1):
        payload = b"".join(pack("<256sIII", f"test{package}".encode(), 8, token, 0xffff)
                           for token in (0xfffe0200, 0xffff0300))
        files[f"Data/Shaders/shaderpackage{package:03}.sdp"] = pack("<III", version, 2, len(payload)) + payload
    return SimpleNamespace(
        files={p: SimpleNamespace(size=len(b)) for p, b in files.items()},
        read_at=lambda p, pos, size: files[p][pos:pos + size],
    )


class CorpusTests(unittest.TestCase):
    def test_references_and_deduplication(self):
        with TemporaryDirectory() as temp:
            packages, tokens = extract(source(), Path(temp))
            self.assertEqual([p["number"] for p in packages], [1, 2])
            self.assertEqual(list(tokens.values()), ["FFFE0200", "FFFF0300"])
            self.assertEqual(len(list(Path(temp).glob("*.bin"))), 2)
            record = packages[1]["records"][1]
            self.assertEqual((record["name"], record["index"]), ("test2", 1))
            self.assertEqual(record["sha256"], packages[0]["records"][1]["sha256"])

    def test_unknown_version(self):
        with TemporaryDirectory() as temp:
            with self.assertRaisesRegex(ValueError, "unsupported SDP version 101"):
                extract(source(101), Path(temp))

    @unittest.skipUnless(shutil.which("node") and shutil.which("naga"), "requires Node and Naga")
    def test_validator_failure_is_attributed(self):
        with TemporaryDirectory() as temp:
            output = Path(temp)
            pipeline = output / "test.cjs"
            pipeline.write_text("""
                exports.TRANSLATOR_REVISION = "synthetic";
                exports.compileShader = t => ({
                    ok: true, notes: [], reflection: { token: t[0] },
                    wgsl: t[0] === 0xfffe0200 ? "@compute @workgroup_size(1) fn main() {}" : "bad",
                });
            """)
            summary = run(source(), output, pipeline, "naga")
            self.assertEqual((summary["compiled"], summary["nagaPassed"]), (2, 1))
            corpus = json.loads((output / "shader-corpus.json").read_text())
            record = corpus["packages"][1]["records"][1]
            row = corpus["shaders"][record["sha256"]]
            self.assertEqual(row["reflection"]["token"], 0xffff0300)
            self.assertFalse(row["validated"])
            self.assertTrue(row["error"])
