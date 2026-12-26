import json
from struct import pack
from types import SimpleNamespace
import unittest

from tools.image.resources import bsa_entry, inspect_resources


def source(files):
    def read_at(path, offset, length):
        assert 0 <= offset <= len(files[path]) - length and length <= 65536
        return files[path][offset:offset + length]

    entries = {k: SimpleNamespace(size=len(v)) for k, v in files.items()}
    return SimpleNamespace(files=entries, read_at=read_at)


def inspect(files):
    return inspect_resources(source(files))


def archive():
    # Two records, one empty with compression inverted. Payload starts at byte 91.
    return (pack("<4s8I", b"BSA\0", 103, 36, 7, 1, 2, 2, 4, 0)
            + pack("<QII", 0, 2, 52 + 4) + b"\x02d\0"
            + pack("<QII", 0, 8, 91) + pack("<QII", 0, 0x40000000, 99)
            + b"a\0b\0" + bytes(8))


def master():
    return (pack("<4sI12x4sHfII", b"TES4", 18, b"HEDR", 12, 0.8, 0, 0)
            + pack("<4sI4s8x", b"GRUP", 20, b"NPC_")
            + pack("<4sI4s8x", b"GRUP", 22, b"CELL") + bytes(2))


def package():
    return pack("<III256xI", 100, 1, 268, 8) + b"fakecode"


class ResourceTests(unittest.TestCase):
    def test_lookup(self):
        src = source({"a": archive()})
        self.assertEqual(bsa_entry(src, "a", "D/A"), dict(offset=91, size=8, compressed=True))
        self.assertEqual(bsa_entry(src, "a", r"d\b"), dict(offset=99, size=0, compressed=False))
        with self.assertRaisesRegex(ValueError, "found 0"):
            bsa_entry(src, "a", "d/c")
        with self.assertRaisesRegex(ValueError, "found 2"):
            bsa_entry(source({"a": archive().replace(b"b\0", b"A\0")}), "a", "d/a")

    def test_summary(self):
        files = {"DATA/A.BSA": archive(), "Data/b.bsa": archive().replace(b"d\0", b"D\0"),
                 "Data/c.esm": master(), "Data/a.sdp": package(), "Data/shaders/b.SDP": package(),
                 "other/x.bsa": b""}
        result = inspect(files)
        self.assertEqual(result, json.loads(json.dumps(result, allow_nan=False)))
        bsa = result["bsa"]
        self.assertEqual((bsa["entries"], bsa["uniquePaths"], bsa["indexBytes"]), (4, 2, 182))
        first = bsa["archives"]["DATA/A.BSA"]
        self.assertEqual((first["compressed"], first["empty"]), (1, 1))
        self.assertEqual(result["esm"]["Data/c.esm"]["groups"],
                         [dict(label="NPC_", bytes=20), dict(label="CELL", bytes=22)])
        self.assertEqual((result["sdp"]["entries"], result["sdp"]["uniqueShaders"]), (2, 1))

    def test_corrupt_fields(self):
        for suffix, data, edits in [
            ("bsa", archive(), {0: 0, 4: 104, 24: 3, 48: 52, 52: 255, 67: 90, 89: 0, 90: 1}),
            ("esm", master(), {0: 0, 4: 250, 20: 0, 38: 0, 42: 0, 50: 1, 62: 23}),
            ("sdp", package(), {0: 0, 4: 0, 8: 1, 268: 7}),
        ]:
            path = "Data/case." + suffix
            for offset, value in edits.items():
                with self.subTest(path=path, offset=offset):
                    bad = data[:offset] + bytes([value]) + data[offset + 1:]
                    with self.assertRaisesRegex(ValueError, path + " at offset"):
                        inspect({path: bad})

    def test_truncated_files(self):
        for suffix, data in [("bsa", archive()), ("esm", master()), ("sdp", package())]:
            for bad in (data[:3], data[:-1]):
                with self.subTest(suffix=suffix, length=len(bad)):
                    with self.assertRaisesRegex(ValueError, "at offset"):
                        inspect({"Data/case." + suffix: bad})
