import json
import unittest

from tools.perf.actor_blocks import census
from tools.perf.opening_routes import dialogue_groups
from tools.scene_routes import CONTINUATIONS, LOOP_HASHES, PLAN, groups, release_plan, slot, triangle_ops, validate


class SceneRoutesTest(unittest.TestCase):
    def test_actor_trace_counts_nested_work_only_once(self):
        trace = [0x666fe3, 0x666ea0, 0x667256, 0x666fd7, 0x666ea0, 0x666fdd,
                 0x667256, 0x666ea0, 0x691e70]
        calls, rows, rest = census(trace)
        self.assertEqual((calls, rows['predicate']), (2, 5))
        self.assertEqual((rows['reference'], rows['stream'], rows['other']), (1, 1, 2))
        self.assertEqual(rest[0x666ea0], 1)
        with self.assertRaises(ValueError):
            census([0x666ea0, 0x666ea0])

    def test_release_plan(self):
        plan = json.loads(PLAN.read_bytes())
        self.assertEqual(len(validate(plan)), 10681)
        self.assertEqual(sum(len(entries) for entries, _ in plan), 2699)

    def test_market_entries_preserve_opening_routes(self):
        base = json.loads(PLAN.read_bytes())
        plan = release_plan(actors=False)
        self.assertEqual(len(validate(plan)), 19027)
        self.assertEqual(sum(len(heads) for heads, _ in plan), 4686)
        for (heads, rows), (expanded, same) in zip(base, plan):
            self.assertEqual(heads, expanded[:len(heads)])
            self.assertEqual(rows, same)

    def test_actor_routes_preserve_existing_groups(self):
        plan = release_plan()
        self.assertEqual(len(validate(plan)), 32045)
        self.assertEqual(sum(len(heads) for heads, _ in plan), 9209)
        for (heads, rows), (expanded, same) in zip(release_plan(actors=False), plan):
            self.assertEqual(heads, expanded[:len(heads)])
            self.assertEqual(rows, same)
        self.assertTrue({0x744c16, 0x691e70, 0x4024a0, 0x626601, 0x713c37, 0x7c98f0}
                        <= {pc for heads, _ in plan for pc in heads})

    def test_continuations_use_translated_blocks_and_local_exits(self):
        plan = release_plan()
        owners = {pc: i for i, (_, rows) in enumerate(plan) for pc, *_ in rows}
        self.assertLessEqual(LOOP_HASHES.keys(), owners.keys())
        self.assertEqual(owners[0x666ea0], owners[0x666fe3])
        for pc, path in CONTINUATIONS.items():
            self.assertTrue(set(path) <= owners.keys())
            self.assertEqual(owners[pc], owners[path[-1]])

    def test_dialogue_edges_preserve_existing_slots_and_only_predict_local_pcs(self):
        a = 0x69a283
        old = next(p for p in range(0x401000, 0x450000) if slot(p) == slot(a))
        plan = [[[old], [[old]]]]
        mapping = {
            '0x0029A283': {'exit': 'branch', 'targets': ['0x0029A291', '0x0029A200']},
            '0x0029A291': {'exit': 'call', 'targets': ['0x00296C10', '0x0029A29A']},
            '0x0029A29A': {'exit': 'branch', 'targets': ['0x0029A283']},
            '0x00296C10': {'exit': 'branch', 'targets': ['0x00296C2C']},
            '0x00296C2C': {'exit': 'return', 'targets': []},
        }
        result = dialogue_groups(plan, mapping)
        self.assertEqual(result[:1], plan)
        heads, rows = result[1]
        self.assertNotIn(a, heads)
        self.assertIn([a, 0x69a291], rows)
        self.assertIn([0x69a291, 0x696c10], rows)
        self.assertIn([0x696c2c, 0x69a29a], rows)

    def test_rejects_aliases_and_foreign_edges(self):
        a = 0x401000
        b = next(p for p in range(a+1, a+500000) if slot(p) == slot(a))
        for plan in ([], [[[a], [[a, b]]]], [[[a, b], [[a], [b]]]],
                     [[[a], [[a]]], [[a+1], [[a+1], [a]]]],
                     [[[0xc00190], [[0xc00190]]]], [[[a], [[a], [a]]]]):
            with self.subTest(plan=plan), self.assertRaises(ValueError):
                validate(plan)

    def test_triangle_shuffle_uses_both_inputs_and_keeps_memory_operations(self):
        memory = ['    {   /* 0082df3c MULPS XMM4,xmmword ptr [ESP + 0x10] */',
                  '        load();', '    }']
        shuffle = ['    {   /* 0082dedf SHUFPS XMM5,XMM1,0xc9 */',
                   '        original();', '    }']
        self.assertEqual(list(triangle_ops(shuffle + memory)), [
            '    wasm_v128_store(c->xmm[5], wasm_i32x4_shuffle(wasm_v128_load(c->xmm[5]), '
            'wasm_v128_load(c->xmm[1]), 1, 2, 4, 7));', *memory])
        with self.assertRaises(ValueError):
            list(triangle_ops(shuffle[:-1]))

    def test_every_edge_checks_pc_fault_and_budget(self):
        a, b = 0x401000, 0x402000
        plan = [[[a], [[a, b], [b, a]]]]
        validate(plan)
        text = '\n'.join(groups(plan))
        self.assertEqual(text.count('if (left && !reob_fault)'), 2)
        for pc in (a, b):
            self.assertIn(f'if (c->eip == {pc:#x}u) {{ --left; goto L_{pc:x}; }}', text)
            self.assertIn(f'previous = {pc:#x}u;', text)
