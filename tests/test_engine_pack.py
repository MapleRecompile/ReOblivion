from pathlib import Path
import random
from unittest.mock import patch
from tempfile import TemporaryDirectory
import unittest

try:
    from tools.pack.assets import encode
    from tools.pack.engine import block_size, build, verify, SIZES
except ModuleNotFoundError as error:
    if error.name!='compression':
        raise
    raise unittest.SkipTest('requires Python 3.14 with Zstd')


class EnginePack(unittest.TestCase):
    def test_index_budget(self):
        self.assertEqual(block_size(80169350),256<<10)
        self.assertEqual(block_size(121323062),1<<20)
        with self.assertRaisesRegex(ValueError,'bootstrap limit'):
            block_size(512<<20)
        with TemporaryDirectory() as folder:
            root=Path(folder)
            wasm=root/'large.wasm'
            with wasm.open('wb') as stream:
                stream.write(b'\0asm\x01\0\0\0')
                stream.truncate(121323062)
            meta=build(wasm,root/'auto')
            self.assertEqual(meta['blockBytes'],1<<20)
            self.assertEqual(meta['blocks'],116)
            self.assertLessEqual(meta['catalogBytes'],65536)

    def test_roundtrip(self):
        with TemporaryDirectory() as folder:
            root=Path(folder)
            wasm=root/'sample.wasm'
            wasm.write_bytes(b'\0asm\x01\0\0\0'+bytes(SIZES[0])+random.Random(7).randbytes(SIZES[0]+1))
            with patch('tools.pack.engine.encode',wraps=encode) as compress:
                meta=build(wasm,root/'a',SIZES[0])
                self.assertEqual([c.kwargs for c in compress.call_args_list],[dict(level=8)]*3)
            self.assertEqual(meta['blocks'],3)
            self.assertEqual(meta,build(wasm,root/'b',SIZES[0]))
            path=next((root/'a/engine').glob('*.pack'))
            path.write_bytes(path.read_bytes()[:-1])
            with self.assertRaisesRegex(ValueError,'Length mismatch'):
                verify(wasm,root/'a',meta['catalog'],meta['catalogBytes'])
            wasm.write_bytes(b'not wasm')
            with self.assertRaisesRegex(ValueError,'Wasm v1'):
                build(wasm,root/'bad',SIZES[0])
