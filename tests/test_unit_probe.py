import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf import unit_probe as probe


class LocalUnit(unittest.TestCase):
    def test_sparse_reversed_keys_and_wrapped_offsets(self):
        # No private build required. The Node checker uses its own Set as
        # the oracle for both the dense branch and one-based lookup.
        pcs = [probe.LAST, *range(probe.START+1998, probe.START-1, -1)]
        module = probe.module(probe.jump_table(pcs), pcs)
        raw = json.dumps(dict(wasm=module.hex(), pcs=pcs, held=pcs[:4], bench=False))
        result = subprocess.run(['node', str(Path(probe.__file__).with_suffix('.mjs'))],
                                input=raw, text=True, capture_output=True, check=True)
        self.assertEqual(json.loads(result.stdout), dict(keys=2000, holes=19364, checks=64116, held=4))

    def test_reject_bad_keys_and_unknown_build(self):
        pcs = [*range(probe.START, probe.START+1999), probe.LAST]
        for entries in (pcs[:-1], [*pcs[:-1], probe.LAST+1], [pcs[1], *pcs[1:]]):
            with self.assertRaisesRegex(ValueError, 'unexpected unit keys'):
                probe.table(entries)
        with TemporaryDirectory() as folder:
            wasm = Path(folder)/'oblivion.wasm'
            wasm.write_bytes(b'bad input')
            with self.assertRaisesRegex(ValueError, 'named seven-path'):
                probe.extract(wasm)
