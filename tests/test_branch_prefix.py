import unittest

from tools.perf.branch_prefix import analyze,emit,select


def block(pc,body='',condition='JE'):
    return f"""void hot_{pc:08x}(X86 *c) {{
{body}
    {{   /* {pc:08x} CMP ECX,0 */
        c->eflags_cf = 0;
        c->eflags_pf = 0;
        c->eflags_af = 0;
        c->eflags_zf = c->r[1] == 0;
        c->eflags_sf = 0;
        c->eflags_of = 0;
    }}
    if (c->eflags_zf) {{ c->eip = {pc:#x}u; recomp_jump(c, {pc+8:#x}u); return; }}  /* {pc:08x} {condition} {pc+8:#x} */
    c->eip = {pc:#x}u; recomp_jump(c, {pc-8:#x}u); return;
}}
"""


class BranchPrefix(unittest.TestCase):
    def setUp(self):
        self.pcs=(0x412000,0x412008,0x412010,0x412018)
        self.read='    c->r[1] = rd32((c->r[0] + 0x18u));  /* 00412000 MOV ECX,dword ptr [EAX + 0x18] */'
        self.write='    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[1]));  /* 00412008 MOV dword ptr [ESP + 0x40],ECX */'
        self.funcs={pc:block(pc,x) for pc,x in zip(self.pcs,[self.read,self.write,self.read,''])}

    def test_stage_one_store_until_last_guard_then_use_original_cmp(self):
        src=emit(self.funcs,self.pcs)
        self.assertIn('left>=3',src)
        self.assertIn('g_watch_len|g_dirty_count|recomp_frame_watch',src)
        self.assertIn('(c->r[4] + 0x40u)+4u<=c->r[0]+24u',src)
        self.assertIn('(c->r[4] + 0x40u)>=c->r[0]+28u',src)
        self.assertEqual(src.count('wr32('),1)
        self.assertLess(src.rindex('break;'),src.index('wr32('))
        self.assertLess(src.index('wr32('),src.index('c->r[1]=scratch.r[1]'))
        self.assertIn('goto L_00412018',src)

    def test_reject_observable_or_unsupported_work(self):
        p,q,t,last=self.pcs
        for body in [block(p,self.read.replace('rd32','rd64')),block(p,self.read,condition='CALL'),
                     block(p,self.read.replace('0x18u','0xffffffffu')),
                     block(p,self.read.replace('c->r[0]','c->r[1]'))]:
            with self.assertRaises(ValueError):
                emit({**self.funcs,p:body},self.pcs)
        with self.assertRaises(ValueError):
            analyze(block(p).replace('c->eflags_zf =','c->eflags_cf ='))
        for pc,body in [(t,block(t,self.write)),(t,block(t,self.read.replace('c->r[0]','c->r[1]'))),
                        (q,block(q,self.write.replace('c->r[4]','c->r[0]'))),
                        (last,block(last).replace(' CMP ',' TEST '))]:
            with self.assertRaises(ValueError):
                emit({**self.funcs,pc:body},self.pcs)

    def test_training_only_trims_rare_suffix(self):
        freq=dict(zip(self.pcs,[2000,1800,1400,600]))
        self.assertEqual(list(select(self.funcs,freq)),[self.pcs[:3]])
        freq[self.pcs[-1]]=1000
        self.assertEqual(list(select(self.funcs,freq)),[self.pcs])
