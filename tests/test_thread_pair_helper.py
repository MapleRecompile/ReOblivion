import base64
from hashlib import sha256
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import thread_pair


class ThreadPairHelper(unittest.TestCase):
    def test_reject_unknown_template_and_baseline(self):
        with self.assertRaisesRegex(ValueError,'unknown inline helper'):
            thread_pair.extend('IMPORT(scan_pairs) U scan_pairs(U,U,U,U);\n')
        with patch.object(thread_pair.inline_math,'prepare',return_value=b'unverified'), \
                self.assertRaisesRegex(ValueError,'unexpected inline math module'):
            thread_pair.prepare(None)

    @unittest.skipUnless(shutil.which('emcc') and shutil.which('node'),'requires clang and Node')
    def test_committed_enter_prefix_and_query_accounting(self):
        with TemporaryDirectory() as tmp:
            host=Path(tmp)
            raw=thread_pair.prepare(host)
            self.assertEqual(sha256(raw).hexdigest(),thread_pair.DIGEST)
            self.assertEqual(raw,(host/'thread_pair.wasm').read_bytes())
            runtime=(host/'web/host/runtime.mjs').read_bytes()
            self.assertEqual(runtime.count(base64.b64encode(raw)),1)
            for name in ('scanBatch','inlineMathBatch','stateBatch','threadPairBatch'):
                self.assertIn(('function '+name+'(').encode(),runtime)
            subprocess.run(['node','--check','--input-type=module'],input=runtime,check=True)
            subprocess.run(['node','--input-type=module','-e',PROBE],input=raw,check=True)


PROBE = """
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
const module=new WebAssembly.Module(readFileSync(0)),memory=new WebAssembly.Memory({initial:2});
const u=new Uint32Array(memory.buffer);
const enter=0xc00100,leave=enter+16,tls=leave+16,tid=tls+16,sp=0x10000,teb=0x11000;
const sites=[0x6f1a3f,0x6dfb1c,0x43093c,0x444d4b];
let ops,charges,calls,wait,trap,result,resume;
function run(budget) {
  assert.equal(budget,71);
  if (!ops.length) return 3;
  u[8]=ops.shift();
  u[16]=2;u[17]=u[8]+1;
  return 2;
}
function advance(thread,pc) {
  assert.equal(thread,5);
  assert.equal(pc,u[8]);
  if (wait) return 0;
  u[8]=resume;
  u[4]=sp;
  return 1;
}
function thread_query(...args) {
  calls++;
  assert.deepEqual(args,[71,tid,5]);
  assert.deepEqual([u[8],u[4],u[17]],[resume,sp,enter+1]);
  if (trap) throw Error('query trap');
  if (!result) return 0;
  u[8]=result;u[4]=sp+4;u[17]=result-5;
  return result;
}
const noop=()=>0;
u.fill(42);
const w=new WebAssembly.Instance(module,{env:{memory,run,advance,thread_query,
  charge:(...args)=>charges.push(args),scan_pairs:noop,mathOp:noop,stateOp:noop,constant:noop}}).exports;
assert.ok(u.every(v=>v===42));
w.setup(0,u.byteLength,0,68,64,0x400000,0x600000,1,2,tid,enter,leave,3,4,tls);
function check({at=sites[0],op=enter,limit=2,attached=teb,prefix=false,
                blocked=false,hit=false,miss=false,throws=false}={}) {
  ops=prefix?[leave,op]:[op];charges=[];calls=0;
  resume=at;wait=blocked;trap=throws;result=hit?resume+17:0;
  const before=w.threadPairCount(),queries=w.stats(2);
  const expected=Number(prefix)+Number(!blocked)+Number(hit);
  const snapshot=hit?[expected,result-5,result,sp+4]:[expected,op+1,at,sp];
  const burst=()=>w.burst(71,limit,5,attached);
  if (throws) assert.throws(burst,/query trap/);
  else {
    const encoded=burst();
    assert.equal(encoded&65535,blocked?2:expected===limit?4099:3);
    assert.equal(encoded>>>16,Math.min(limit,expected+1));
  }
  assert.equal(calls,Number(hit || miss || throws));
  assert.equal(w.count(),expected);
  if (expected) assert.deepEqual([w.count(),w.previous(),w.eip(),w.esp()],snapshot);
  assert.deepEqual(charges,expected && !throws?[snapshot]:[]);
  assert.equal(w.threadPairCount()-before,BigInt(hit));
  assert.equal(w.stats(2)-queries,BigInt(hit));
}
check();
w.threadPairBatch(1);
for (const at of sites) {
  check({at,hit:true});
  check({at,miss:true});
  check({at:at+1});
}
check({attached:0});
check({blocked:true});
check({limit:1});
check({op:leave});
check({op:tls});
check({prefix:true,limit:2});
check({prefix:true,hit:true,limit:3});
check({prefix:true,throws:true,limit:3});
w.threadPairBatch(0);
check();
"""
