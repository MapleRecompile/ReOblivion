import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.perf.zone_spike import choose, expand, limits, paired, router


A,B,C,D,E=0x401010,0x401030,0x401210,0x401220,0x403110


class SpikeZones(unittest.TestCase):
    def test_only_training_counts_select(self):
        rows=[[A,9,2],[B,8,1],[C,7,20],[D,9,1],[E,8,17]]
        peak=dict(threshold=80000,period=128,entries=90000,elapsed=92000,ms=101,draws=4,
                  samples=82,counts=rows)
        known={A,B,C,D,E}
        for _ in range(2):
            added,stats=choose(peak,{A},known,8,{D&~511})
            self.assertEqual(added,(B,E))
            self.assertEqual(stats['held'],rows[1][2]+rows[4][2])
            self.assertEqual(stats['training'],16)
            self.assertEqual((stats['blocked'],stats['newZones'],stats['expandedZones']),(1,1,1))
            rows[1][2],rows[2][2]=rows[2][2],rows[1][2]
        with self.assertRaises(ValueError):
            choose(peak,{A},known-{C},8,set())
        with self.assertRaises(ValueError):
            choose(peak,{A},known,0,set())

    def test_regenerate_whole_bucket_keep_existing_kernel_and_special(self):
        hot=(A,C)
        names={C&~511:'pair_'}
        added=(B,E)
        hx=lambda x:f'0x{x:08X}'
        with TemporaryDirectory() as tmp:
            source=Path(tmp)
            units=['void reob_stop(X86*,unsigned,unsigned);']
            rows=[]
            for pc,dest in ((A,B),(B,A),(E,B)):
                row=dict(guestVA=hx(pc),entry=f'fn_{pc:08x}',unit='unit.cpp',
                         line=len(units)+1,targets=[hx(dest-0x400000)])
                rows.append(json.dumps(hx(pc-0x400000))+': '+json.dumps(row))
                units.extend([f'__attribute__((noinline)) void fn_{pc:08x}(X86* c) {{',
                              f'    c->eip={dest:#x}u;','}'])
            (source/'source-map.json').write_text('{\n'+',\n'.join(rows)+'\n}\n')
            (source/'unit.cpp').write_text('\n'.join(units)+'\n')
            original,active,prefix=expand(source,hot,added,names)
            self.assertIn('goto L_00401030;',prefix)
            self.assertEqual(prefix.count('goto L_00401010;'),1)
            self.assertEqual(prefix.count('bool spike_zone_'),2)
            self.assertEqual(active.count('return spike_zone_'),2)
            self.assertIn('return pair_zone_00401200(',active)
            self.assertNotIn('hot_00401210',prefix)
            for wrong in ((),(A,),(B,B),(D,),(0x714c39,)):
                with self.assertRaises(ValueError):
                    expand(source,hot,wrong,names)
        run='''uint32_t run(uint32_t budget) {
    return ((target >= 0x401000u && target < 0x402000u) && trial_region(&cpu,target,budget,previous)) || dispatch(&cpu,target);
}
'''
        driver=router(hot,{},'region')+original+'extern "C" {\n'+run+'}\n'
        code=paired(driver,hot,added,original,active)
        self.assertIn(original+active,code)
        self.assertIn(run+'uint32_t run_prefix(',code)
        self.assertEqual(code.count(limits((*hot,*added))),1)
        self.assertEqual(code.count('|| dispatch(&cpu,target)'),2)
        with self.assertRaises(ValueError):
            paired(driver.replace('0x402000u','0x402100u'),hot,added,original,active)
