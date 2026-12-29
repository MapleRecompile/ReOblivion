"""Trial paired stores for logical and compare-zero flags in the combined driver."""
import argparse
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import combined
from tools.perf.stack_trial import build_trial

LOGIC = """        c->eflags_cf = 0;
        c->eflags_of = 0;
"""
COMMON = """        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> {sign}) & 1u;
        c->eflags_pf = parity8(r_);
"""
# The cmp prefix anchors the zero RHS and the exact subtraction, including
# operand width. Preserve the operand read and all preceding instructions.
SUB = """, b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & {mask}u;
"""
CMP = """        c->eflags_cf = (uint32_t)((rf_ >> {width}) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> {sign}) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
"""
BRANCH = (r'(?:    \}\n    if \((!?)c->eflags_zf\)'
          r'( \{ c->eip = 0x[0-9a-f]+u; recomp_jump\(c, 0x[0-9a-f]+u\); return; \}[^\n]*\n))?')
# Use the object representation to avoid unaligned or aliased uint64_t
# dereferences. The ABI is pinned to wasm32 little endian, with 32-bit flags.
STORE = """        const uint64_t cz_ = r_ == 0 ? (1ull << 32) : 0;
        const uint64_t so_ = (r_ >> {sign}) & 1u;
        auto flags_ = reinterpret_cast<unsigned char*>(c) + __builtin_offsetof(X86, eflags_cf);
        __builtin_memcpy(flags_, &cz_, 8);
        __builtin_memcpy(flags_ + 8, &so_, 8);
        const uint32_t parity_ = 1u ^ (__builtin_popcount(r_ & 255u) & 1u);
"""


def lower(code):
    counts = dict(logic=0, compareZero=0, directBranches=0)
    for width in (8, 16, 32):
        fields = dict(width=width, sign=width-1, mask=hex((1 << width)-1))
        for compare in (False, True):
            prefix = SUB.format(**fields) if compare else ''
            old = prefix + (CMP.format(**fields) if compare else LOGIC) + COMMON.format(**fields)
            new = prefix + STORE.format(**fields)
            # CMP x,0 clears AF. Logic leaves the old AF word untouched.
            if compare:
                new += """        const uint64_t pa_ = parity_;
        __builtin_memcpy(flags_ + 16, &pa_, 8);
"""
            else:
                new += '        c->eflags_pf = parity_;\n'

            def emit(match):
                if match[1] is None:
                    return new
                # Keep the condition scalar even after combining CF and ZF.
                counts['directBranches'] += 1
                condition = '!=' if match[1] else '=='
                return new + f'        if (r_ {condition} 0)' + match[2] + '    }\n'

            code, n = re.subn(re.escape(old) + BRANCH, emit, code)
            counts['compareZero' if compare else 'logic'] += n
    return code, counts


def rewrite(source, paired):
    combined.rewrite(source, paired, inline=True)
    m = snapshot(source)
    path = source/'driver.cpp'
    require(m['files'][path.name] == sha(path) == '2eb1765b92452e7f454b4c08da7d5489f099027c3d3a4f3107322aec78d23b45',
            'unexpected inline driver')
    code, counts = lower(path.read_text())
    require(all(counts.values()), 'expected logical and compare-zero flag updates')
    print(json.dumps(counts), flush=True)
    path.write_text(code)
    m['files'][path.name] = sha(path)
    m['generator']['tools/perf/paired_flags.py'] = sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    args = cli.parse_args()
    print(json.dumps(build_trial(args.output, True, rewrite, late_prefix=True)))
