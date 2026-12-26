import os
from pathlib import Path
import struct
import unittest

from tools.analyze.mesh_types import audit, type_names
from tools.image.source import open_source


class MeshTypeTests(unittest.TestCase):
    def test_versions_and_truncated_names(self):
        for version, endian in [(b'10.2.0.0', b''), (b'20.0.0.5', b'\x01')]:
            header = b'Gamebryo File Format, Version ' + version + b'\n'
            header += bytes(map(int, version.split(b'.')))[::-1] + endian
            header += struct.pack('<III', 10, 12, 9) + b'\x01\0'*3
            data = header + struct.pack('<HI', 1, 6) + b'NiNode'
            self.assertEqual(type_names(data), {'NiNode'})
            with self.assertRaises(ValueError):
                type_names(data[:-1])
        self.assertIsNone(type_names(b'NetImmerse File Format, Version 4.0.0.2\n'))

    def test_legacy_type_directory(self):
        header = b'NetImmerse File Format, Version 10.0.1.2\n'
        header += bytes([2,1,0,10]) + struct.pack('<II', 4, 3) + b'\x01\0'*3
        data = header + struct.pack('<HI', 1, 6) + b'NiNode'
        self.assertEqual(type_names(data), {'NiNode'})
        for bad in [data[:-1], data.replace(b'10.0.1.2', b'10.0.1.3'),
                    data.replace(b'10.0.1.2', b'11.0.0.0')]:
            with self.assertRaises(ValueError):
                type_names(bad)

    @unittest.skipUnless(os.getenv('REOBLIVION_IMAGE'), 'optional local image')
    def test_mesh_archive(self):
        with open_source(Path(os.environ['REOBLIVION_IMAGE']), image=True) as source:
            result = audit(source)
        self.assertEqual(result['declared'], 120)
        self.assertEqual(result['registered'] + len(result['missing']), 120)
        self.assertEqual(result['registered'], 120)
        self.assertEqual(result['missing'], {})
        for ext, total, covered in [('nif', 8032, 8026), ('kf', 1843, 1843)]:
            counts = result['files'][ext]
            self.assertEqual(sum(counts.values()), total)
            self.assertEqual(counts['declaredTypesCovered'], covered)
        self.assertEqual(result['files']['nif']['inlineNamesSkipped'], 5)
        self.assertEqual(result['files']['nif']['legacyTables'], 1)
        self.assertEqual(result['legacyVersions'], {'4.0.0.2':4, '3.3.0.13':1, '10.0.1.2':1})
        legacy, = result['legacyTables']
        self.assertEqual(legacy['declared'], 16)
        self.assertEqual(legacy['unmatched'], ['BSKeyframeController','NiKeyframeData'])
