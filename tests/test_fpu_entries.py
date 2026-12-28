import subprocess
import unittest

from tools.perf.fpu_entries import ROOT,routes,summarize


def record():
    windows=[dict(start=start,end=start+15000,frames=70,skipped=0,entries=3000,samples=count)
             for start,count in [(5000,20),(35000,50)]]
    a=524288+0x37f
    return dict(period=512,threshold=80000,windows=windows,
                counts=[[0,10,7],[a,6,1],[a+65536,4,12],[2*524288+0x27f,0,30]])


class EntrySampling(unittest.TestCase):
    def test_training_selection_and_unseen_holdout(self):
        s=summarize(record(),{0x401000:3,0x405000:2})
        self.assertEqual(s['x87'],[10,43])
        self.assertEqual(s['globalMode'],dict(top=0,cw='0x37f',hits=[6,1]))
        self.assertEqual(s['topCounts'][:2],[[6,31],[4,12]])
        self.assertEqual(s['controlWords'],[['0x37f',10,13],['0x27f',0,30]])
        self.assertEqual(s['distinctPCs'],2)
        self.assertEqual(s['top32Hits'],[6,1])
        self.assertEqual(len(s['top32']),1)

    def test_reject_wrong_inventory_or_missing_samples(self):
        with self.assertRaisesRegex(ValueError,'unknown x87'):
            summarize(record(),{1:3})
        bad=record()
        bad['counts'].pop()
        with self.assertRaisesRegex(ValueError,'missing ordinary'):
            summarize(bad,{1:3,2:2})

    def test_injected_private_sampler(self):
        table={path:('text/javascript',(ROOT/path[1:]).read_bytes)
               for path in ['/tests/host/exterior_soak.mjs','/tests/host/save_scene.mjs']}
        routes(table,[42])
        self.assertIn(b'ordinaryBlocks(blockDriver,512,80000,fpuTrace([42]))',
                      table['/tests/host/exterior_soak.mjs'][1]())
        def script(name):
            return table[f'/tools/perf/{name}.mjs'][1]().decode()
        code=script('scene_blocks')+script('fpu_entries')+script('ordinary_blocks').split('\n',1)[1]
        code+=r"""
import assert from 'node:assert/strict';
const memory={buffer:new ArrayBuffer(1024)};
const cpu=new DataView(memory.buffer,64);
let last=0,remaining=0,ops=0;
const set=(top,cw)=>{cpu.setUint32(208,top,true);cpu.setUint16(212,cw,true);};
const driver={memory,regs:()=>64,cpu_bytes:()=>256,pc:()=>42,last:()=>last,
  run(n) {
    assert.ok(n>0);
    const used=Math.min(n,remaining);
    remaining-=used;
    ops+=used;
    if (used) {last=42;set(7,0x27f);}
    return n>used?2:0;
  }};
const rows=[],orig=driver.run;
const after=fpuTrace([42])(driver,id=>rows.push(id));
set(2,0x37f);
remaining=1;
assert.equal(driver.sampleEntry(1),0);
after();
assert.deepEqual(rows,[524288+2*65536+0x37f]);
for(const available of [0,2]) {
  remaining=available;
  assert.equal(driver.sampleEntry(3),2);
  assert.equal(remaining,0);
  assert.throws(after,/missing x87/);
}
delete driver.sampleEntry;
const sampler=ordinaryBlocks(driver,2,100,fpuTrace([42]));
assert.equal(driver.sampleEntry,undefined);
sampler.present(1,5000);
ops=0;
remaining=4096;
assert.equal(driver.run(4096),0);
assert.equal(ops,4096);
sampler.present(2,5100);
sampler.present(3,35000);
remaining=512;
assert.equal(driver.run(1024),2);
assert.equal(ops,4608);
sampler.present(4,35100);
sampler.present(5,51000);
const {windows,counts}=sampler.result();
assert.equal(counts.length,1);
assert.deepEqual(counts[0],[524288+7*65536+0x27f,...windows.map(w=>w.samples)]);
assert.ok(windows.every(w=>w.entries===1 && w.samples>0));
sampler.restore();
assert.equal(driver.run,orig);
"""
        subprocess.run(['node','--input-type=module'],input=code,text=True,check=True)
