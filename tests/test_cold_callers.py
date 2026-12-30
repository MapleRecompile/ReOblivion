from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.perf.cold_callers import rank


class ColdCallers(unittest.TestCase):
    def test_direct_only_and_held_windows(self):
        def profile(n):
            return dict(samples=2*(n+6), gaps=0, rows=[
                ['fn', '00401000', 1, 1], ['fn', '00401004', 2, 2],
                ['fn', '00401008', n, n], ['fn', '0040100c', 1, 1],
                ['unit', '00401000', 1, 1], ['idle', 'idle', 1, 1]])
        profiles = [profile(n) for n in (1, 2, 50, 100)]
        with TemporaryDirectory() as folder:
            source = Path(folder)
            with self.assertRaisesRegex(ValueError, 'missing 4'):
                rank(profiles, source)
            path = source/'blocks_test.cpp'
            path.write_text('bool unit_00401000(X86 *c, uint32_t va) {}\n'+''.join(
                f'void fn_{pc:08x}(X86 *c) {{\n    /* {pc:08x} CALL {target} */\n}}\n'
                for pc, target in zip(range(0x401000, 0x401010, 4),
                                      ['0x405000', '0x405000', '0x406000', 'dword ptr [EAX]'])))
            result = rank(profiles, source)
            self.assertEqual(result['active'], [12, 14, 110, 210])
            self.assertEqual(result['units'], [dict(unit='00401000', train=26,
                                                  selectorSamples=[2]*4, blockSamples=[10,12,108,208])])
            self.assertEqual(result['ranked'], [
                dict(target='00405000', callerSamples=[6]*4, sampledBlocks=['00401000','00401004']),
                dict(target='00406000', callerSamples=[2,4,100,200], sampledBlocks=['00401008'])])
            (source/'blocks_duplicate.cpp').write_bytes(path.read_bytes())
            with self.assertRaisesRegex(ValueError, 'unexpected unit'):
                rank(profiles, source)
