import unittest
from pathlib import Path
from subprocess import run

from tools.perf.soak_threads import instrument, validate
from tools.accept_exterior import check


class ThreadSoak(unittest.TestCase):
    def test_trial_only(self):
        with self.assertRaisesRegex(ValueError, 'requires outdoor soak'):
            check(None, None, None, profile_threads=True)
        routes = {'/' + path: ('text/javascript', Path(path).read_bytes)
                  for path in ('web/host/scheduler.mjs', 'tests/host/exterior_soak.mjs')}
        instrument(routes)
        for _, read in routes.values():
            run(['node', '--input-type=module', '--check'], input=read(), check=True)
        with self.assertRaisesRegex(ValueError, 'unexpected thread timing'):
            instrument(routes)

    def test_split_totals(self):
        split = {'ms': {'1': 37, '3': 5, 'yield': 2, 'io': 3, 'probe': 4},
                 'switches': 8, 'yield': 2, 'io': 1}
        rows = [dict(frame=0, threadNames={'1': 'Main'}, switches=2),
                dict(frame=3, timing=dict(ms=51), switches=10, split=split)]
        validate(rows)
        for k, value in [('switches', 7), ('yield', 1), ('ms', {'1': 49})]:
            with self.subTest(key=k), self.assertRaises(ValueError):
                validate([rows[0], dict(rows[1], split={**split, k: value})])
