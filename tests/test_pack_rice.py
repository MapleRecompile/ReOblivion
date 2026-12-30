import io
import json
from pathlib import Path
import random
import tempfile
import unittest
from unittest.mock import patch

from tools.image.inventory import collect
from tools.image.source import open_source

try:
    from tools.pack import assets, sound_rice
except ModuleNotFoundError as error:
    if error.name != 'compression':
        raise
    raise unittest.SkipTest('N0 requires Python 3.14 with compression.zstd')


SOUNDS = 'Data/Oblivion - Sounds.bsa'


def signal():
    rng = random.Random(731)
    data = bytearray(b'x')
    value = 0
    for i in range((assets.PAGE - 1) // 2):
        scale = (1, 16, 256, 1024)[(i // 1024) % 4]
        value = (value + rng.randint(-scale, scale)) & 65535
        data.extend(value.to_bytes(2, 'little'))
    return bytes(data) + b'!'


class RicePacks(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        self.game = self.root / 'game'
        (self.game / 'Data').mkdir(parents=True)
        self.page = signal()
        (self.game / SOUNDS).write_bytes(self.page + b'x')
        (self.game / 'Data/music.mp3').write_bytes(self.page[::-1])
        (self.game / 'Data/test.esm').write_bytes(self.page[1:])

    def build(self, name, **options):
        root = self.root / name
        with open_source(self.game, image=False) as source:
            report = assets.run(source, dict(files=collect(source)), root, **options)
        return assets.Reader(root, report['catalog']), report

    def test_rice_roundtrip_and_scope(self):
        with patch.object(sound_rice, 'encode', wraps=sound_rice.encode) as encode:
            reader, report = self.build('rice', rice=True)
        self.assertEqual([call.args[0] for call in encode.call_args_list], [self.page, b'x'])
        self.assertEqual((reader.schema, report['schema']), (3, 3))
        self.assertEqual(report['codecs']['rice'], 1)
        self.assertEqual(reader.read_at(SOUNDS, assets.PAGE - 5, 6), self.page[-5:] + b'x')
        row = assets.RECORD.unpack_from(reader.index)
        self.assertEqual(row[-2:], (assets.GROUPS.index('sounds'), 4))
        payload = (reader.root / 'assets/sounds' / (row[1].hex() + '.pack')).read_bytes()
        self.assertEqual(payload[row[3]:row[3]+row[4]], sound_rice.encode(self.page))
        self.assertLess(row[4], len(assets.encode_sound(self.page, compact=True)[1]))

    def test_legacy_and_ties_keep_compact_bytes(self):
        with patch.object(sound_rice, 'encode', side_effect=AssertionError):
            for name, options, schema in [('legacy', {}, 1), ('delta', dict(delta=True), 2),
                                          ('compact', dict(compact=True), 2)]:
                reader, report = self.build(name, **options)
                self.assertEqual(reader.schema, schema)
                self.assertNotIn('rice', report['codecs'])
                self.assertEqual(report.get('schema'), schema if schema > 1 else None)
        best = assets.encode_sound(self.page, compact=True)
        for extra in (0, 1):
            with patch.object(sound_rice, 'encode', return_value=bytes(len(best[1]) + extra)):
                self.assertEqual(assets.encode_sound(self.page, rice=True), best)

    def test_parallel_matches_single_process(self):
        (self.game / SOUNDS).write_bytes(b''.join(bytes([n])+self.page[1:] for n in range(7)))
        self.assertEqual(self.build('single',rice=True)[1],self.build('parallel',rice=True,jobs=2)[1])
        for jobs in (0,-1,17,True):
            with self.assertRaises(ValueError):
                self.build('invalid',rice=True,jobs=jobs)

    def test_descriptor_limits(self):
        reader, report = self.build('rice', rice=True)
        root = reader.root
        catalog = json.loads((root / 'catalog' / (report['catalog'] + '.json')).read_bytes())
        item = next(file for file in catalog['files'] if file['path'] == SOUNDS)
        index = (root / 'index' / (item['indexes'][0] + '.bin')).read_bytes()
        for schema, group, codec in [(1, 'sounds', 4), (2, 'sounds', 4), (3, 'sounds', 5),
                                     (3, 'shared', 4), (3, 'voices', 2)]:
            with self.subTest(schema=schema, group=group, codec=codec):
                modified = bytearray(index)
                modified[assets.RECORD.size-2:assets.RECORD.size] = bytes([assets.GROUPS.index(group), codec])
                item['indexes'][0] = assets.put(root, 'index', '.bin', modified)
                catalog['schema'] = schema
                digest = assets.put(root, 'catalog', '.json', json.dumps(catalog).encode())
                with self.assertRaisesRegex(ValueError, 'Invalid page descriptor'):
                    assets.Reader(root, digest).read_at(SOUNDS, 0, 1)

    def test_cli_conflicts(self):
        for other in ('--sound-delta', '--sound-compact'):
            args = ['assets', '--game-dir', str(self.game), '--check', '--sound-rice', other]
            with patch('sys.argv', args), patch('sys.stderr', new_callable=io.StringIO) as err:
                with self.assertRaises(SystemExit) as exit_code:
                    assets.main()
                self.assertEqual(exit_code.exception.code, 2)
                self.assertIn('not allowed with argument', err.getvalue())
