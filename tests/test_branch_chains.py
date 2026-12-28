from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.perf.branch_chains import chains, inspect, sha


def branch(*targets):
    return dict(exit='branch',targets=[hex(t-0x400000) for t in targets])


class BranchChains(unittest.TestCase):
    def test_selection_is_forward_local_and_disjoint(self):
        a,b,c,d,e,f=range(0x401010,0x401070,16)
        rows={a:branch(c,b),b:branch(a,d),c:branch(b,d),d:branch(e,f),
              e:dict(exit='indirect-call'),f:branch(0x401200)}
        counts={a:1000,b:800,c:800,d:700,e:2000,f:499}
        self.assertEqual(chains(rows,counts),[[a,b,d]])
        self.assertEqual(chains(dict(reversed(list(rows.items()))),counts),[[a,b,d]])
        counts[c]=801
        self.assertEqual(chains(rows,counts),[[a,c,d]])

    def test_exclusions_cross_zone_and_threshold(self):
        for start in (0x86cc10,0x4011e0,0x401010):
            rows={p:branch(p+16) for p in range(start,start+48,16)}
            counts={p:500 for p in rows}
            if start==0x401010:
                self.assertEqual(chains(rows,counts),[list(rows)])
                counts[start+16]=499
            self.assertEqual(chains(rows,counts),[])

    def test_intermediate_write_and_exit_check(self):
        with TemporaryDirectory() as tmp:
            source=Path(tmp)
            unit=source/'unit.cpp'
            unit.write_text('''__attribute__((noinline)) void fn_00933a59(X86 *c) {
    c->r[1] = rd32(c->r[0]);
    c->eflags_zf = 0;
    wr32(c->r[4],c->r[1]);
    if (!c->eflags_zf) { recomp_jump(c, 0x933a70u); return; }
    recomp_jump(c, 0x933a65u); return;
}
''')
            files={unit.name:sha(unit)}
            rows={0x933a59:dict(branch(0x933a70,0x933a65),line=1,unit=unit.name)}
            info=inspect(source,files,rows,set(rows))[0x933a59]
            self.assertEqual(info,dict(reads=['rd32'],writes=['wr32'],registers=['1'],flags=['zf']))
            rows[0x933a59]['targets'].reverse()
            with self.assertRaisesRegex(ValueError,'exits'):
                inspect(source,files,rows,set(rows))
