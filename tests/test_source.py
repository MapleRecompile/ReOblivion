import hashlib
import os
from pathlib import Path
import random
import struct
import tempfile
import unittest

from tools.image.source import open_source


def entry(alias, cluster, size=0, attr=32):
    record = bytearray(32)
    record[:11] = alias
    record[11] = attr
    struct.pack_into("<IHI", record, 22, 0x3475A5C6, cluster, size)
    return record


def fixture():
    # Sector 0 MBR, 1 BPB, 2 FAT, clusters 2..7 in sectors 3..8.
    data = bytearray(9 * 512)
    data[510:512] = data[1022:1024] = b"\x55\xaa"
    data[450] = 11
    struct.pack_into("<II", data, 454, 1, 8)
    struct.pack_into("<HBHB", data, 523, 512, 1, 1, 1)
    struct.pack_into("<IIII", data, 544, 8, 1, 0, 2)
    end = 0x0FFFFFFF
    struct.pack_into("<8I", data, 1024, 0x0FFFFFF8, end, end, end, 6, 0, 7, end)
    data[1536:1568] = entry(b"DATA       ", 3, attr=16)
    data[1568:1600] = entry(b"OTHER   EXE", 4)
    alias = b"LONGNA~1BIN"
    checksum = 0
    for byte in alias:
        checksum = (((checksum & 1) << 7) + (checksum >> 1) + byte) % 256
    name = "Long Name.bin".encode("utf-16le")
    data[2048:2080] = (b"A" + name[:10] + bytes([15, 0, checksum]) +
                       name[10:22] + b"\0\0" + name[22:])
    data[2080:2112] = entry(alias, 4, 1100)
    data[2560:3072] = b"A" * 512
    data[3584:] = b"B" * 512 + b"C" * 512
    return data


class SourceTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.path = self.root / "test.img"

    def test_backends(self):
        data = fixture()
        # Move volume so the second run straddles 4 GiB in a sparse image.
        base = (1 << 32) - 3584
        struct.pack_into("<I", data, 454, base // 512)
        with self.path.open("wb") as image:
            image.write(data[:512])
            image.seek(base)
            image.write(data[512:])
        name = "DATA/Long Name.bin"
        expected = b"A" * 512 + b"B" * 512 + b"C" * 76
        (self.root / "DATA").mkdir()
        (self.root / name).write_bytes(expected)
        (self.root / "DATA/._ignored").touch()
        (self.root / "System Volume Information").mkdir()
        (self.root / "System Volume Information/Oblivion.exe").touch()
        with open_source(self.path, image=True) as img, open_source(self.root, image=False) as host:
            self.assertEqual(img.files[name].extents, ((0, base + 2048, 512), (512, base + 3072, 588)))
            self.assertEqual(img.files[name].fat_time, 0x3475A5C6)
            self.assertIsNone(host.files[name].fat_time)
            for source in (img, host):
                self.assertEqual(list(source.files), [name])
                rng = random.Random(42)
                ranges = [(0, 1200), (511, 2), (1023, 2), (1099, 5), (1200, 4)]
                ranges.extend((rng.randrange(1200), rng.randrange(800)) for _ in range(40))
                for pos, length in ranges:
                    self.assertEqual(source.read_at(name, pos, length), expected[pos:pos + length])
                with self.assertRaisesRegex(ValueError, "Long Name.bin.*-1"):
                    source.read_at(name, -1, 2)
                with self.assertRaises(KeyError):
                    source.read_at("../outside", 0, 2)

    def test_corruption(self):
        for offset, value, reason in [
            (510, 0, "MBR"), (458, 9, "partition"), (525, 3, "BPB"),
            (548, 0, "FAT table"), (2061, 0, "checksum"), (2048, 66, "sequence"),
            (2049, ord("/"), "unsafe"), (1040, 0, "Long Name.bin.*512"),
            (1040, 4, "Long Name.bin.*512"), (1040, 0xFFFFFF7, "Long Name.bin.*512"),
            (1040, 8, "Long Name.bin.*512"), (1040, 0xFFFFFFF, "Long Name.bin.*512"),
            (1052, 5, "Long Name.bin.*1536"), (1032, 2, "repeated"),
        ]:
            with self.subTest(offset=offset, value=value):
                data = fixture()
                if 1024 <= offset < 1056:
                    struct.pack_into("<I", data, offset, value)
                else:
                    data[offset] = value
                self.path.write_bytes(data)
                with self.assertRaisesRegex(ValueError, reason):
                    with open_source(self.path, image=True):
                        self.fail("accepted corrupt image")

    def test_case_collision(self):
        data = fixture()
        data[2112:2144] = entry(b"CASE    BIN", 0)
        data[2144:2176] = entry(b"case    bin", 0)
        self.path.write_bytes(data)
        with self.assertRaisesRegex(ValueError, "DATA/.*CASE.BIN.*case.bin"):
            with open_source(self.path, image=True):
                self.fail("accepted colliding names")

    def test_directory_link_and_truncation(self):
        path = self.root / "Oblivion.exe"
        path.write_bytes(b"abc")
        with open_source(self.root, image=False) as source:
            path.write_bytes(b"a")
            with self.assertRaisesRegex(ValueError, r"Oblivion.exe.*\[1, 3\)"):
                source.read_at(path.name, 1, 2)
            path.unlink()
            path.symlink_to(self.path)
            with self.assertRaises(OSError):
                source.read_at(path.name, 0, 1)
        with self.assertRaisesRegex(ValueError, "Oblivion.exe.*link"):
            with open_source(self.root, image=False):
                self.fail("accepted symlink")

    @unittest.skipUnless(os.getenv("REOBLIVION_IMAGE"), "optional local image")
    def test_local_image(self):
        with open_source(Path(os.environ["REOBLIVION_IMAGE"]), image=True) as src:
            self.assertEqual(src.geometry, dict(partition_type=11, lba=63, partition_offset=32256,
                                                bytes_per_sector=512, sectors_per_cluster=8,
                                                root_cluster=2, data_offset=11275776))
            sizes = [file.size for name, file in src.files.items() if name.startswith("Data/")]
            self.assertEqual((len(sizes), sum(sizes)), (64, 4657103153))
            exe = src.read_at("Oblivion.exe", 0, 7158784)
            self.assertEqual(hashlib.sha256(exe).hexdigest(),
                             "cb6aa2fba15f51e35836d4c31dc77661c85e118d05c7cfa58a62947e6bb11a16")
