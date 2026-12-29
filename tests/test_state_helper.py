import base64
from hashlib import sha256
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import state_batch as state


class StateHelper(unittest.TestCase):
    def test_reject_stale_source_and_unverified_baseline(self):
        for text in ('', 'IMPORT(scan_pairs) U scan_pairs(U,U,U,U);\n',
                     '        } else {\n            // TLS allocation state'):
            with self.assertRaisesRegex(ValueError,'unknown scan helper'):
                state.extend(text)
        with patch.object(state.reference_batch,'prepare',return_value=b'wrong'), \
                self.assertRaisesRegex(ValueError,'unexpected scan module'):
            state.prepare(None)

    @unittest.skipUnless(shutil.which('emcc') and shutil.which('node'),'requires clang and Node')
    def test_state_masks_preserve_committed_prefix_and_limit(self):
        with TemporaryDirectory() as tmp:
            host=Path(tmp)
            raw=state.prepare(host)
            self.assertEqual(raw,(host/'state.wasm').read_bytes())
            self.assertEqual(sha256(raw).hexdigest(),state.DIGEST)
            runtime=(host/'web/host/runtime.mjs').read_bytes()
            self.assertEqual(runtime.count(base64.b64encode(raw)),1)
            self.assertIn(b'scanBatch,scanCount,stateBatch,stateCount:',runtime)
            for name in ['runtime','startup']:
                subprocess.run(['node','--check',host/'web/host'/(name+'.mjs')],check=True)
            subprocess.run(['node','--input-type=module','-e',PROBE],input=raw,check=True)


PROBE = """
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
const module=new WebAssembly.Module(readFileSync(0));
const first=0xc00000,memory=new WebAssembly.Memory({initial:2});
const u=new Uint32Array(memory.buffer),noop=()=>0;
let sequence,events,charges,trap;
function run(budget) {
  assert.equal(budget,77);
  u[8]=first+16*sequence.shift();
  u[16]=2;
  u[17]=u[8]+4;
  return 2;
}
function stateOp(thread,index) {
  assert.equal(thread,9);
  events.push(index);
  if (index===31) {
    if (trap) throw Error('trap');
    return 0;
  }
  u[4]=65536+index;
  u[8]=0x401000+index;
  return 1;
}
u.fill(42);
const w=new WebAssembly.Instance(module,{env:{memory,run,stateOp,mathOp:noop,scan_pairs:noop,
  advance:noop,constant:noop,charge:(...args)=>charges.push(args)}}).exports;
assert.ok(u.every(x=>x===42));
w.setup(0,u.byteLength,0,68,64,0x400000,0x600000,1,2,3,4,5,6,7,8);
function check(ops,limit,expected,committed,throws=false) {
  sequence=ops;events=[];charges=[];trap=throws;
  const attempt=()=>w.burst(77,limit,9,0x9000);
  if (throws) assert.throws(attempt,/trap/);
  else {
    const result=attempt();
    assert.equal(result&65535,committed===limit?4099:2);
    assert.equal(result>>>16,Math.min(limit,committed+1));
  }
  assert.deepEqual(events,expected);
  assert.equal(w.count(),committed);
  const i=expected[committed-1];
  assert.deepEqual(charges,committed && !throws?
    [[committed,first+16*i+4,0x401000+i,65536+i]]:[]);
}
check([0],1,[],0);
w.states(first,0x80000001,0x80000001);
check([0,32,63,31],3,[0,32,63],3);
check([63,31,0],3,[63,31],1);
check([63,31,0],3,[63,31],1,true);
for (const invalid of [-1,0.5,1,30,33,62,64]) check([invalid],1,[],0);
w.states(0,0,0);
check([32],1,[],0);
"""
