import unittest

from tools.perf.zone_slots import plan, transform


class ZoneSlots(unittest.TestCase):
    def test_exact_pc_and_local_edge(self):
        pcs = [0x401000 + i for i in (0, 7, 11, 82, 165, 199, 310, 511)]
        factor, shift, slots = plan(pcs)
        inverse = {slot: pc for pc, slot in slots.items()}
        for va in range(0x400e00, 0x401400):
            candidate = inverse.get((va*factor & 0xffffffff) >> shift)
            self.assertEqual(candidate == va, va in pcs)
        body = ('__attribute__((noinline)) bool stack_zone_00401000(unsigned va) {\n'
                '    switch (va) {\n')
        for pc in pcs:
            body += f'    case {pc:#x}u:\n    L_{pc:08x}:\n        goto L_00401000;\n'
        body += '    default: return false;\n    }\n}'
        self.assertEqual(transform(body), (body, {}))
        source = body+'\nreturn stack_zone_00401000(c,va,left,prev);'
        result, chosen = transform(source)
        self.assertEqual(chosen, {0x401000: pcs})
        for pc in pcs:
            self.assertIn(f'    case {slots[pc]}u:\n        if (va != {pc:#x}u) return false;\n'
                          f'    L_{pc:08x}:\n        goto L_00401000;', result)
        hooked = source.replace('    L_00401000:', '        check();\n    L_00401000:')
        self.assertEqual(transform(hooked), (hooked, {}))

    def test_skip_dense_small_and_reject_duplicates(self):
        self.assertIsNone(plan(list(range(12))))
        self.assertIsNone(plan([1, 123, 456]))
        with self.assertRaisesRegex(ValueError, 'duplicate PC'):
            plan([1, 1])
