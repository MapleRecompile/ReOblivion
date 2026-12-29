from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_ini_soak import routes
from tools.analyze.pe import ROOT
from tools.perf import lock_reuse, lock_soak, opt_soak, outdoor_io


class LockReuse(unittest.TestCase):
    def test_fifo(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp).resolve()
            lock_reuse.prepare(host)
            files = routes()
            files['/profile'] = 'application/json', lambda: b'{"path":""}'
            for key in (lock_soak.RUNTIME, lock_soak.CRITICAL, '/web/host/startup.mjs',
                        '/web/host/locals.mjs', '/web/host/media_graph.mjs'):
                files[key] = 'text/javascript', (ROOT/key[1:]).read_bytes
            lock_soak.install(files, host, timing=True, seconds=120)
            opt_soak.instrument(files)
            outdoor_io.instrument_timer(files)
            lock_reuse.instrument(files)
            for key in (lock_soak.RUNTIME, lock_reuse.path_lock_sources.mix.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=files[key][1](), check=True)
            code = files[lock_soak.CRITICAL][1]().decode()+"""
import assert from 'node:assert/strict';
const guest=new Uint8Array(0xae0000),mem=new DataView(guest.buffer),cpu=[0,0,0,0,65536];
const p=0xad7f00;
for(const distance of [1,4,5,12,13,60,61,-1,-2]) {
  const slots=[],provider={lockSet(i,p,owner,depth){slots[i]=[owner,depth];},
    lockGet(i,f){return slots[i][f];},jsSite(){}};
  const c=criticalSections(guest,cpu);
  c.lockProvider(provider);
  function visit(a) {
    mem.setUint32(cpu[4],0x6f1a3f,true);
    mem.setUint32(cpu[4]+4,a,true);
    c.call('EnterCriticalSection',[a],1);
    c.call('LeaveCriticalSection',[a],1);
  }
  c.call('InitializeCriticalSection',[p],1);
  visit(p);
  assert.equal(c.takeReuse()[4],1);
  for(let i=0;i<Math.max(1,distance)+3;i++) {
    const addr=0x20000+i*32;
    c.call('InitializeCriticalSection',[addr],1);
    visit(addr);
  }
  if(distance===-1) { c.lockProvider(null);c.lockProvider(provider); }
  if(distance===-2) { c.call('DeleteCriticalSection',[p],1);c.call('InitializeCriticalSection',[p],1); }
  c.takeReuse();
  visit(p);
  const bin=distance<0?4:distance<=4?0:distance<=12?1:distance<=60?2:3;
  assert.deepEqual(c.takeReuse(),Array.from({length:15},(_,i)=>+(i%5===bin)));
}
"""
            subprocess.run(['node', '--input-type=module'], input=code.encode(), check=True)

    def test_replay(self):
        row = [1, 2, 3, 4, 5]+[1, 0, 0, 0, 0]+[0]*5
        js = [15, 0, 0, 15, 0]
        samples = [dict(frame=0, sourceRows=[], jsTotals=[0]*5, reuseRows=[]),
                   dict(frame=1, sourceRows=[[js, 0, 0, 15, []]], jsTotals=js, reuseRows=[row],
                        frameRows=[[102000000, 0, 0, 0]], locks=[0], mixRows=[[0]*9], demand=dict(rows=[]))]
        report = lock_reuse.summarize(samples)
        self.assertEqual(report['all']['total'], dict(cold=15, last4=1, last12=3, last60=6, older=4, unseen=5))
        self.assertEqual(report['near102s']['site6f1a3f']['cold'], 1)
        row[4] += 1
        with self.assertRaisesRegex(ValueError, 'cold Enter'):
            lock_reuse.summarize(samples)
