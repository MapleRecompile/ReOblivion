import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.analyze.pe import REPORT, ROOT
from tools.perf import path_collect as collect, path_phases


class PathCollect(unittest.TestCase):
    def test_returns(self):
        with TemporaryDirectory() as tmp, patch.object(path_phases, 'extend', collect.extend), \
                patch.object(path_phases, 'DIGEST', collect.DIGEST):
            host = Path(tmp)
            path_phases.prepare(host)
            code = (ROOT/'tests/perf/path_phases.mjs').read_text()+"""
w.lockSet(2,submit,0,0,0);
step(enter,0x497b2a,submit,0x66ca59);
step(leave,0x401027,submit,0x66cb06);
step(enter,0x497b2a,submit,0x66ca59);
step(leave,0x401027,submit,0x66cb47);
step(enter,0x497b2a,submit,0x66ca58);
step(leave,0x401027,submit,0x66cb48);
step(enter,0x497b2a,search,0x66ca59);
step(leave,0x401027,search,0x66cb47);
assert.deepEqual(marks.slice(4),[[5,2,5n,1n],[6,2,6n,1n],[5,2,7n,1n],[7,2,8n,1n]]);
"""
            subprocess.run(['node', '--input-type=module', '-', str(host/'lock.wasm')],
                           input=code, text=True, check=True)

    def test_partition_and_priority(self):
        events = [[10, 1, 1, 1, 0], [14, 2, 1, 2, 0], [21, 5, 1, 3, 0],
                  [23, 3, 2, 4, 0], [29, 4, 2, 6, 1], [31, 7, 1, 7, 1],
                  [60, 1, 1, 9, 1], [66, 2, 1, 10, 1]]
        def analyze(marks):
            return collect.partition([dict(frame=0, phases=[]),
                dict(frame=1, phases=[[1, 2, marks]], frameRows=[[72, 3, 0, 0]], locks=[12])], 1)
        v = analyze(events)
        self.assertEqual(v['counts'], dict(entered=1, yes=0, no=1, toCollect=1, toSubmit=1))
        self.assertEqual(v['parts'], dict(submit=[10, 2, 0], search=[6, 2, 1], collect=[4, 2, 0],
                                         toCollect=[7, 1, 0], toSubmit=[29, 2, 0], other=[16, 3, 1]))
        for bad in (events[:3], events[:2]+events[3:], events[:1]+events[2:],
                    events[:5]+[[31, 7, 2, 7, 1]], events[:3]+[[30, 6, 1, 2, 0]]):
            with self.assertRaises(ValueError):
                analyze(bad)

    def test_cross_window_pair(self):
        samples = [dict(frame=0, phases=[]),
                   dict(frame=1, phases=[[1, 1, [[4, 5, 1, 2, 0]]]], frameRows=[[12]], locks=[8]),
                   dict(frame=2, phases=[[2, 0, [[5, 6, 1, 3, 0]]]], frameRows=[[20]], locks=[4])]
        self.assertEqual(collect.partition(samples, 1)['parts']['collect'], [8, 6, 1])
        self.assertEqual(collect.partition(samples, 2)['parts']['collect'], [5, 3, 0])

    def test_recorded_collection(self):
        data = json.loads((REPORT/'path-collect-1-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        row = collect.evidence(data)
        self.assertEqual(row['frame'], 4784)
        self.assertEqual(row['counts'], dict(entered=171, yes=92, no=79, toCollect=169, toSubmit=169))
        parts = row['parts']
        self.assertEqual(parts['collect'], [6500, 9278, 62])
        self.assertEqual(parts['toSubmit'], [96700, 64237, 3744])
        first = data['pathPhases']['firstSearch']
        for key in ('submit', 'search'):
            self.assertEqual(parts[key], first['parts'][key])
        self.assertEqual([sum(v) for v in zip(*parts.values())], [first['us'], first['locks'], 4330])
        marks = next(m for s in data['reload']['soak'][1:] for n, _, m in s['phases'] if n == row['frame'])
        next(m for m in marks if m[1] == 5)[2] += 1
        with self.assertRaisesRegex(ValueError, 'unmatched release'):
            collect.evidence(data)
