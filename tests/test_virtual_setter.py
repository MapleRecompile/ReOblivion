from pathlib import Path
import unittest

from tools.perf import virtual_setter


def fixture():
    zone='return arena_zone_006d6400(c,va,left,prev);\n'
    zone+='__attribute__((noinline)) bool arena_zone_006d6400(X86 *c) {\n'
    for pc,target in virtual_setter.FALLBACKS:
        zone+=f'''    case {pc:#x}u:
    L_{pc:08x}:
        hot_{pc:08x}(c);
        if (c->eip=={target:#x}u && !g_watch_len) {{}}
'''
        if pc==0x6d652b or pc==0x6d6552:
            end=0x6d654a if pc==0x6d652b else 0x6d656d
            zone+=f'        --left; goto L_{end:08x};\n    L_{end:08x}:\n'
    return zone+'}\nlookup_batch<false>(arena,c,remaining,prev);\n'


class VirtualSetter(unittest.TestCase):
    inc=Path(virtual_setter.__file__).with_name('setter_batch.inc').read_text()

    def test_guard_both_entries_without_replacing_indirect_misses(self):
        for control in (False,True):
            code=virtual_setter.transform(fixture(),self.inc,control)
            self.assertEqual(code.count('setter_select('),int(control))
            self.assertEqual(code.count('setter_count('),int(control))
            self.assertEqual(code.count('++setter_hits['),2*int(control))
            self.assertEqual(code.count('!setter_disabled &&'),2*int(control))
            self.assertNotIn('setter_disabled=',code.split('extern "C"')[0])
            for tail,head,end in [('false','006d64f0','006d654a'),('true','006d6552','006d656d')]:
                prefix=code.split('    L_'+head+':')[1].split('        hot_'+head)[0]
                self.assertIn('setter_batch<'+tail+'>',prefix)
                self.assertIn('remaining=left+1;',prefix)
                self.assertIn('--left;\n                goto L_'+end+';',prefix)
            for pc,_ in virtual_setter.FALLBACKS:
                self.assertEqual(code.count(f'hot_{pc:08x}(c);'),1)

    def test_reject_wrong_kernel_route_or_fallback(self):
        for marker in ['return arena_zone_', 'L_006d64f0:', 'L_006d6552:', 'L_006d654a:',
                       'goto L_006d656d;', 'lookup_batch<false>', 'hot_006d6516(c);',
                       '0x6e0080u','0x6dff70u']:
            with self.subTest(marker=marker),self.assertRaises(ValueError):
                virtual_setter.transform(fixture().replace(marker,''),self.inc,True)
        for marker in ['run_prefix','lookup_select','setter_batch<']:
            with self.assertRaises(ValueError):
                virtual_setter.transform(fixture()+marker,self.inc,False)

    def test_commit_stack_only_after_indirect_slot_load(self):
        for pc in (0x6d64f0,0x6d6552):
            body=virtual_setter.HEADER+f'{pc:08x}(X86 *c) '+"""{
    c->r[4]=addr;
    c->r[4] -= 4; wr32(c->r[4],0);
    c->r[4] -= 4; wr32(c->r[4],c->r[6]);
    uint32_t t_ = rd32((c->r[0] + 0xe0u));
    c->r[4] -= 4; wr32(c->r[4],ret);
}
"""
            result=virtual_setter.stage_stack(body,pc)
            first,last=result.split('uint32_t t_ = rd32((c->r[0] + 0xe0u));')
            self.assertEqual(first.count('c->r[4]'),1)
            self.assertIn('uint32_t setter_sp=c->r[4];',first)
            self.assertEqual(first.count('wr32(setter_sp,'),2)
            self.assertIn('c->r[4] = setter_sp-4; wr32(c->r[4],ret);',last)
            for old in ('0xe0u','c->r[4]=addr;','c->r[4] -= 4;'):
                with self.assertRaises(ValueError):
                    virtual_setter.stage_stack(body.replace(old,''),pc)
