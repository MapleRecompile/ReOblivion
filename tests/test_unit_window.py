import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf import unit_probe, unit_window as window


class UnitWindow(unittest.TestCase):
    def test_middle_window_with_holes_and_fallback(self):
        lo = unit_probe.START
        pcs = [unit_probe.LAST, *range(lo+3998, lo+2, -2), lo]
        # Preserve nonempty local declarations. Both sides of the small
        # table need fallback, and some branch depths require two bytes.
        direct = b'\x01\x01\x7f'+unit_probe.jump_table(pcs)[1:]
        start, end = lo+101, lo+400
        candidate = window.prepend(direct, pcs, start, end)
        self.assertTrue(candidate.startswith(direct[:3]))
        self.assertTrue(candidate.endswith(direct[3:]))
        module = window.module(direct, candidate, pcs)
        request = dict(wasm=module.hex(), pcs=pcs, held=[lo, start+1, end, pcs[0]],
                       start=start, end=end, source='trace', bench=False)
        result = subprocess.run(['node', str(Path(window.__file__).with_suffix('.mjs'))],
                                input=json.dumps(request), text=True, capture_output=True, check=True)
        summary = json.loads(result.stdout)
        self.assertEqual(summary['checks'], 42744)
        self.assertEqual(summary['holes'], 19364)
        self.assertEqual(summary['windowKeys'], 150)
        self.assertEqual(summary['windowHits'], 2)

    def test_trace_preserves_order_and_duplicates(self):
        with TemporaryDirectory() as folder:
            path = Path(folder)/'pcs.json'
            path.write_text('[75,72,73,73,74,70,75,72]')
            self.assertEqual(window.workload([72, 75, 70], path), [75, 72, 70, 75, 72])
            for invalid in ('{}', '[true]', '[0.5]', '[-1]', '[4294967296]'):
                path.write_text(invalid)
                with self.assertRaisesRegex(ValueError, 'unsigned PCs'):
                    window.workload([0, 1], path)
            with self.assertRaisesRegex(ValueError, 'named seven-path'):
                window.extract(path, 0x66000a)

    def test_reject_bad_windows(self):
        for start, end in [(1, 4), (3, 6), (5, 4), (3, 4)]:
            with self.assertRaisesRegex(ValueError, 'window'):
                window.prepend(b'\x00\x0b', [2, 5], start, end)
