from copy import deepcopy
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_ini_soak import routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import lock_soak, opt_soak, path_inventory, path_phases


class PathInventory(unittest.TestCase):
    def test_helper(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp)
            path_inventory.prepare(host)
            modules = routes()
            modules['/profile'] = 'application/json', lambda: b'{"path":""}'
            for name in (lock_soak.RUNTIME, lock_soak.CRITICAL, '/web/host/startup.mjs', '/web/host/locals.mjs'):
                modules[name] = 'text/javascript', (ROOT/name[1:]).read_bytes
            lock_soak.install(modules, host, timing=True, seconds=120)
            opt_soak.instrument(modules)
            path_inventory.instrument(modules)
            for name in (lock_soak.RUNTIME, path_phases.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=modules[name][1](), check=True)
            subprocess.run(['node', 'tests/perf/path_inventory.mjs', str(host/'lock.wasm')], cwd=ROOT, check=True)

    def test_legacy_alignment(self):
        # Supply dummy vectors only to check alignment, never infer counts from old data.
        for suffix, us, hits in [('', 8100, 41942), ('land-', 8500, 42098)]:
            name = f'path-phases-{suffix}1-distance-120s-1920x1080-76eefdad55d6-local.json'
            data = json.loads((REPORT/name).read_bytes())
            samples = data['reload']['soak']
            for row in samples:
                row.update(inventory=[0]*3, inventoryRows=[[0]*3]*len(row.get('locks', [])),
                           inventoryMarks=[[frame, [[0]*3]*len(marks)] for frame, _, marks in row['phases']])
            result = path_inventory.summarize(samples)
            gap = result['firstSearch']['busiest']
            self.assertEqual((gap['index'], gap['us'], gap['locks']), (253, us, hits))
            self.assertEqual(result['firstSearch']['parts']['between'], [0, 0, 0])
            self.assertEqual(data['pathPhases'], path_phases.summarize(samples))

    def test_offsets_and_integrity(self):
        marks = [[1, 1, 1, 1, 0], [2, 2, 1, 2, 0], [7, 1, 1, 10, 2], [8, 2, 1, 11, 2],
                 [9, 3, 2, 12, 2], [11, 4, 2, 15, 3]]
        counts = [[0, 0, 0], [1, 0, 0], [2, 2, 3], [2, 2, 3], [2, 2, 3], [2, 3, 4]]
        samples = [dict(frame=0, inventory=[2, 1, 0], phases=[], inventoryRows=[], inventoryMarks=[]),
                   dict(frame=2, inventory=[6, 5, 5], inventoryRows=[[1, 1, 1], [3, 3, 4]],
                        inventoryMarks=[[2, counts]], phases=[[2, 3, marks]], locks=[10, 17],
                        frameRows=[[10, 1, 0, 0], [12, 1, 0, 0]], pathRows=[[2, 0, 1]])]
        result = path_inventory.summarize(samples)
        self.assertEqual(result['totals'], [4, 4, 5])
        self.assertEqual(result['firstSearch']['gapCounts'], [1, 2, 3])
        self.assertEqual(result['firstSearch']['parts'],
                         dict(before=[0, 0, 0], submit=[1, 0, 0], search=[0, 1, 1],
                              between=[1, 2, 3], tail=[1, 0, 0]))
        for key, change in [('inventory', [6, 4, 5]), ('inventoryRows', [[1, 1, 1]]),
                            ('inventoryMarks', [[1, counts]]), ('inventoryMarks', [[2, counts[:-1]]])]:
            with self.assertRaises(ValueError):
                path_inventory.summarize([samples[0], dict(samples[1], **{key: change})])
        for bad in [[0, 1, 2], [2, 3, 3], [2, 2, True]]:
            copy = deepcopy(samples)
            copy[1]['inventoryMarks'][0][1][2] = bad
            with self.assertRaises(ValueError):
                path_inventory.summarize(copy)

    def test_coverage_preserves_zero_length_and_empty_gaps(self):
        rows = [dict(us=100, counts=[2, 0, 1], locks=7),
                dict(us=0, counts=[0, 1, 0], locks=2),
                dict(us=700, counts=[0, 0, 0], locks=9)]
        result = path_inventory.coverage(rows)
        self.assertEqual(result['withSites'], dict(gaps=2, us=100, entries=[2, 1, 1], locks=9))
        self.assertEqual(result['withoutSites'], dict(gaps=1, us=700, entries=[0, 0, 0], locks=9))

    def test_replay_localizes_most_inventory_acquisitions_to_two_short_gaps(self):
        path = REPORT/'path-inventory-1-distance-120s-1920x1080-76eefdad55d6-local.json'
        trial = json.loads(path.read_bytes())
        result = path_inventory.evidence(trial)
        self.assertEqual(result['firstGaps']['withSites'],
                         dict(gaps=2, us=13700, entries=[13505, 13083, 3640], locks=63045))
        self.assertEqual(result['firstGaps']['withoutSites'],
                         dict(gaps=164, us=89400, entries=[0, 0, 0], locks=31235))
        self.assertEqual((result['otherFrames'], result['otherActive'], result['otherTotals']),
                         (4679, 6, [42, 0, 0]))
        trial['pathInventory']['firstSearch']['busiest']['us'] += 1
        with self.assertRaisesRegex(ValueError, 'changed inventory trace'):
            path_inventory.evidence(trial)
