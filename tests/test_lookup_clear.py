from pathlib import Path
import unittest
from unittest.mock import patch

from tools.build_client import region_source
from tools.perf import lookup_clear as trial


def fixture():
    # Use the production zone emitter, without a local install or a compilation.
    src = 'void reob_stop(X86*,unsigned,unsigned);\n'
    mapping = {}
    rows = {
        0x41cda2: ('compare(c);', [0x41cdaa, 0x41cdbf]),
        0x41cdaa: ('''c->r[1] = 0x5du;
    c->r[0] = c->r[0] ^ c->r[0];
    c->r[7] = (c->r[6] + 0x10u);
    rep_stosd(c);  /* 0041cdb7 STOSD.REP */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));''', [0x41cdbf]),
        0x41cdbf: ('reload_node(c);', []),
        0x41cdcc: ('rep_stosd(c);', []),
        0x41d000: ('other_zone(c);', []),
    }
    for pc, (body, targets) in rows.items():
        name = f'fn_{pc:08x}'
        mapping[f'0x{pc-0x400000:08X}'] = dict(
            unit='test.cpp', guestVA=f'0x{pc:08X}', entry=name, line=len(src.splitlines())+1,
            targets=[hex(t-0x400000) for t in targets])
        src += f'__attribute__((noinline)) void {name}(X86* c) {{\n    {body}\n}}\n'
    with patch.object(Path, 'read_text', return_value=src):
        regions = region_source(Path('.'), mapping, tuple(rows), indexed=True, front=True)
    driver = ('bool original() { '+trial.CALL+' }\n'+trial.ROUTER+'void) {\n    '+trial.CALL+
              '\n}\nuint32_t run(uint32_t budget) {\n}\nvoid reob_stop(X86*,unsigned,unsigned);\n')
    return driver, regions


class LookupClear(unittest.TestCase):
    def test_only_active_router_and_one_rep_change(self):
        driver, regions = fixture()
        out = trial.transform(driver, regions)
        self.assertTrue(out.startswith(driver.split(trial.ROUTER)[0]))
        self.assertEqual(out.count('return lookup_zone_0041cc00('), 1)
        self.assertNotIn('other_zone', out)
        self.assertEqual(out.count('__builtin_memset('), 1)
        self.assertEqual(out.count('rep_stosd(c);'), 2)
        self.assertNotIn('run_prefix', out)
        # Undo the specialization. All original instructions, previous stores,
        # direct links and budget/fault checks must match the emitted zone.
        original = regions[regions.index(trial.ZONE):].split(trial.ZONE+'0041d000(')[0]
        self.assertEqual(out[out.index('__attribute__((noinline)) bool lookup_zone_'):].replace(
            'lookup_', ''), original)
        first = out.index('lookup_hot_0041cdaa(')
        block = out[first:out.index('\n}\n', first)]
        first = regions.index('hot_0041cdaa(')
        self.assertEqual(block.replace(trial.FILL, trial.REP).replace('lookup_', ''),
                         regions[first:regions.index('\n}\n', first)])

    def test_direction_observers_span_and_result_registers(self):
        out = trial.transform(*fixture())
        for guard in ('!c->eflags_df', '!(g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault)',
                      'g_mem == arena', 'c->r[7] >= GUEST_NULL_LIMIT+4u', 'c->r[7] <= GUEST_SIZE-372u'):
            self.assertIn(guard, out)
        self.assertIn('''__builtin_memset(RECOMP_GUEST_BASE + c->r[7], 0, 372u);
        c->r[7] += 372u;
        c->r[1] = 0;
    } else {
        rep_stosd(c);''', out)

    def test_rejects_ambiguous_or_changed_translation(self):
        driver, regions = fixture()
        for old in ('0x5du', 'c->r[0] ^ c->r[0]', '0x10u', 'rep_stosd(c);', '0xcu',
                    '--left; goto L_0041cdaa;', 'prev=0x41cdaau;', '!left || reob_fault'):
            with self.subTest(old=old), self.assertRaises(ValueError):
                trial.transform(driver, regions.replace(old, 'changed', 1))
        for wrong in (driver+driver, driver+'run_prefix', driver.replace(trial.CALL, 'return false;'),
                      driver.replace(trial.CALL, trial.CALL*2)):
            with self.assertRaises(ValueError):
                trial.transform(wrong, regions)
        with self.assertRaises(ValueError):
            trial.rewrite(None, False)
