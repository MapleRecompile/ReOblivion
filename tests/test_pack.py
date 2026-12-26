import hashlib
import json
from pathlib import Path
import random
import tempfile
import unittest
from unittest.mock import patch

from tools.image.inventory import collect
from tools.image.source import open_source

try:
    from tools.pack import assets
except ModuleNotFoundError as error:
    if error.name != 'compression':
        raise
    raise unittest.SkipTest('N0 requires Python 3.14 with compression.zstd')


class PackTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.output = self.root / 'one'
        self.data = self.root / 'Data'
        self.data.mkdir()
        self.raw = random.Random(42).randbytes(assets.PAGE * 3) + b'end'
        (self.data / 'test.esm').write_bytes(self.raw)
        (self.data / 'copy.bik').write_bytes(self.raw[:assets.PAGE])
        (self.data / 'menu.sdp').write_bytes(b'x' * 30000)
        (self.data / 'empty.txt').touch()
        (self.root / 'Oblivion.exe').write_bytes(b'MZ')
        with open_source(self.root, image=False) as source:
            self.lock = dict(files=collect(source))
        (self.data / 'unlocked.txt').write_bytes(b'extra')

    def build(self, target=None):
        with open_source(self.root, image=False) as source:
            return assets.run(source, self.lock, target or self.output)

    def test_reproducible_ranges(self):
        with patch.object(assets, 'PAGES', 2), patch.object(assets, 'OBJECT', assets.PAGE):
            report = self.build()
            self.assertEqual(report, self.build(self.root / 'two'))
            reader = assets.Reader(self.output, report['catalog'])
            self.assertEqual(set(reader.files), {
                'data/test.esm', 'data/copy.bik', 'data/menu.sdp', 'data/empty.txt'})
            self.assertEqual(report['files'], 4)
            self.assertEqual(report['pages'] - report['uniquePages'], 1)
            self.assertEqual(report['codecs']['zstd'], 1)
            self.assertTrue((self.output / 'assets/shared').exists())
            self.assertEqual(reader.read_at('DATA/TEST.ESM', 123, len(self.raw) - 123), self.raw[123:])
            self.assertEqual(reader.read_at('Data/empty.txt', 0, 0), b'')
            for start, count in [(-1, 1), (0, -1), (1, len(self.raw))]:
                with self.assertRaisesRegex(ValueError, 'bounds'):
                    reader.read_at('Data/test.esm', start, count)

    def test_group_isolation(self):
        first = self.build()
        (self.data / 'menu.sdp').write_bytes(b'y' * 30000)
        self.lock['files']['data/menu.sdp']['sha256'] = hashlib.sha256(b'y' * 30000).hexdigest()
        other = self.root / 'two'
        second = self.build(other)
        self.assertNotEqual(first['catalog'], second['catalog'])
        for folder in ['shared', 'esm']:
            pattern = 'assets/' + folder + '/*.pack'
            self.assertEqual([p.name for p in self.output.glob(pattern)],
                             [p.name for p in other.glob(pattern)])

    def test_lock(self):
        self.lock['files']['oblivion.exe']['role'] = 'playerAssets'
        with self.assertRaisesRegex(ValueError, 'Invalid player asset'):
            self.build()
        self.lock['files'].pop('oblivion.exe')
        (self.data / 'menu.sdp').write_bytes(b'y' * 30000)
        with self.assertRaisesRegex(ValueError, 'digest mismatch'):
            self.build()
        self.assertFalse(self.output.exists())

    def test_corruption(self):
        report = self.build()
        reader = assets.Reader(self.output, report['catalog'])
        page = next(self.output.glob('assets/menu/*.pack'))
        page.write_bytes(bytes(page.stat().st_size))
        with self.assertRaisesRegex(ValueError, 'Zstd'):
            reader.read_at('Data/menu.sdp', 0, 1)
        index = reader.files['data/test.esm']['indexes'][0]
        path = self.output / 'index' / (index + '.bin')
        path.write_bytes(bytes(path.stat().st_size))
        with self.assertRaisesRegex(ValueError, 'Digest mismatch'):
            reader.read_at('Data/test.esm', 0, 1)

    def test_duplicate(self):
        report = self.build()
        path = self.output / 'catalog' / (report['catalog'] + '.json')
        catalog = json.loads(path.read_bytes())
        catalog['files'].append(catalog['files'][0])
        digest = assets.put(self.output, 'catalog', '.json', json.dumps(catalog).encode())
        with self.assertRaisesRegex(ValueError, 'Duplicate'):
            assets.Reader(self.output, digest)
