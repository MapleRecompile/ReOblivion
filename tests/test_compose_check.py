import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import compose_check


class ComposeComparison(unittest.TestCase):
    def test_replay_requires_both_engines_and_every_guard_category(self):
        result = json.loads((REPORT/'compose-transform-wasm-74bf76f979db-local.json').read_bytes())
        reference, focused = result['general'], result['focused']
        compose_check.validate(reference, focused)
        for field in focused:
            with self.assertRaises(ValueError):
                compose_check.validate(reference, dict(focused, **{field:focused[field]-1}))
        for field in ['routeChecks', 'routeCount', 'candidate', 'baseline']:
            with self.assertRaises(ValueError):
                compose_check.validate(dict(reference, **{field:0}), focused)

    def test_fixed_variant_requires_lean_cold_and_no_counter_results(self):
        result = json.loads((REPORT/'compose-cold-wasm-6fcf1f2d509b-local.json').read_bytes())
        compose_check.validate_fixed(result)
        for change in [dict(candidate=compose_check.CANDIDATE), dict(baseline=result['candidate']),
                       dict(bytesAdded=0), dict(focused=dict(result['focused'], hits=528))]:
            with self.assertRaisesRegex(ValueError, 'unexpected fixed transform'):
                compose_check.validate_fixed(dict(result, **change))
