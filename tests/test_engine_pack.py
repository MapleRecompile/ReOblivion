from pathlib import Path
import random
from tempfile import TemporaryDirectory
import unittest

try:
    from tools.pack.engine import build, verify, SIZES
except ModuleNotFoundError as error:
    if error.name!='compression':
        raise
    raise unittest.SkipTest('requires Python 3.14 with Zstd')


class EnginePack(unittest.TestCase):
    def test_roundtrip(self):
        with TemporaryDirectory() as folder:
            root=Path(folder)
            wasm=root/'sample.wasm'
            wasm.write_bytes(b'\0asm\x01\0\0\0'+bytes(SIZES[0])+random.Random(7).randbytes(SIZES[0]+1))
            meta=build(wasm,root/'a',SIZES[0])
            self.assertEqual(meta['blocks'],3)
            self.assertEqual(meta,build(wasm,root/'b',SIZES[0]))
            path=next((root/'a/engine').glob('*.pack'))
            path.write_bytes(path.read_bytes()[:-1])
            with self.assertRaisesRegex(ValueError,'Length mismatch'):
                verify(wasm,root/'a',meta['catalog'],meta['catalogBytes'])
            wasm.write_bytes(b'not wasm')
            with self.assertRaisesRegex(ValueError,'Wasm v1'):
                build(wasm,root/'bad',SIZES[0])
