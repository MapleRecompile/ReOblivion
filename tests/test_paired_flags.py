from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf import paired_flags as flags


def sample(width, compare, branch):
    parts = dict(width=width, sign=width-1, mask=hex((1 << width)-1))
    body = '    {\n'
    if compare:
        body += '        uint32_t a_ = value' + (flags.SUB + flags.CMP).format(**parts)
    else:
        body += '        uint32_t r_ = value;\n' + flags.LOGIC
    body += flags.COMMON.format(**parts) + '    }\n'
    if branch is not None:
        body += f'    if ({branch}c->eflags_zf) {{ c->eip = 0x10u; recomp_jump(c, 0x20u); return; }}\n'
    return body


class PairedFlags(unittest.TestCase):
    def test_unrecognized_flags_preserved(self):
        body = sample(32, True, '')
        for different in ('b_ = 0x1u', 'b_ = value'):
            altered = body.replace('b_ = 0x0u', different)
            self.assertEqual(flags.lower(altered)[0], altered)
        altered = body.replace('rf_ >> 32', 'rf_ >> 16')
        self.assertEqual(flags.lower(altered)[0], altered)
        other = body.replace('if (c->eflags_zf)', 'if (c->eflags_cf)')
        self.assertIn('if (c->eflags_cf)', flags.lower(other)[0])

    def test_all_widths_and_branches(self):
        program = """
#include <cstdint>
struct X86 { uint32_t eip, eflags_cf, eflags_zf, eflags_sf, eflags_of, eflags_pf, eflags_af, eflags_df; };
static void recomp_jump(X86 *c, uint32_t pc) { c->eip=pc; }
static unsigned parity8(unsigned n) {
    unsigned p=1;
    for (int i=0;i<8;++i) p^=(n>>i)&1;
    return p;
}
"""
        calls = []
        for width in (8, 16, 32):
            for compare in (False, True):
                for branch in (None, '', '!'):
                    original = sample(width, compare, branch)
                    trial, counts = flags.lower(original)
                    self.assertEqual(counts, dict(logic=int(not compare), compareZero=int(compare),
                                                  directBranches=int(branch is not None)))
                    self.assertEqual(flags.lower(trial)[0], trial)
                    name = f'check{len(calls)}'
                    for prefix, code in [('old', original), ('new', trial)]:
                        program += f'void {prefix}{name}(X86 *c, uint32_t value) {{\n' + code + '}\n'
                    calls.append(f"""
    for (unsigned v=0;v<65536;++v) {{
        const uint32_t value=(v | high) & {hex((1 << width)-1)}u;
        X86 a={{33,99,98,97,96,95,v,94}}, b=a;
        old{name}(&a,value);
        new{name}(&b,value);
        if (__builtin_memcmp(&a,&b,sizeof(a))) return 1;
    }}
""")
        program += """
int main() {
    const unsigned upper[]={0,0x7fff0000,0x80000000,0xffff0000};
    for (unsigned high:upper) {
""" + ''.join(calls) + '    }\n}\n'
        with TemporaryDirectory() as tmp:
            exe = Path(tmp)/'flags'
            subprocess.run(['c++', '-std=c++20', '-O2', '-xc++', '-', '-o', exe],
                           input=program, text=True, check=True)
            subprocess.run([exe], check=True)
