import json
import unittest

from tools.scene_routes import PLAN, groups, slot, validate


class SceneRoutesTest(unittest.TestCase):
    def test_release_plan(self):
        plan = json.loads(PLAN.read_bytes())
        self.assertEqual(len(validate(plan)), 10582)
        self.assertEqual(sum(len(entries) for entries, _ in plan), 2610)

    def test_rejects_aliases_and_foreign_edges(self):
        a = 0x401000
        b = next(p for p in range(a+1, a+100000) if slot(p) == slot(a))
        for plan in ([], [[[a], [[a, b]]]], [[[a, b], [[a], [b]]]],
                     [[[a], [[a]]], [[a+1], [[a+1], [a]]]],
                     [[[0xc00190], [[0xc00190]]]], [[[a], [[a], [a]]]]):
            with self.subTest(plan=plan), self.assertRaises(ValueError):
                validate(plan)

    def test_every_edge_checks_pc_fault_and_budget(self):
        a, b = 0x401000, 0x402000
        plan = [[[a], [[a, b], [b, a]]]]
        validate(plan)
        text = '\n'.join(groups(plan))
        self.assertEqual(text.count('if (left && !reob_fault)'), 2)
        for pc in (a, b):
            self.assertIn(f'if (c->eip == {pc:#x}u) {{ --left; goto L_{pc:x}; }}', text)
            self.assertIn(f'previous = {pc:#x}u;', text)
