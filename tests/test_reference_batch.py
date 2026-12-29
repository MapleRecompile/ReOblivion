import base64
from hashlib import sha256
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import reference_batch as ref


class ReferenceBatch(unittest.TestCase):
    def test_reject_changed_template_or_unverified_baseline(self):
        for code in ('', 'IMPORT(mathOp) void mathOp(U,U);\n',
                     '            pc=target;sp=a+cleanup;\n'):
            with self.assertRaisesRegex(ValueError,'unknown math helper'):
                ref.extend(code)
        with patch.object(ref.math_batch,'prepare',return_value=b'wrong'), \
                self.assertRaisesRegex(ValueError,'unexpected math module'):
            ref.prepare(None)

    @unittest.skipUnless(shutil.which('emcc') and shutil.which('node'),'requires clang and Node')
    def test_helper_isolated_modes_prefixes_and_budget(self):
        with TemporaryDirectory() as folder:
            host=Path(folder)
            raw=ref.prepare(host)
            self.assertEqual(raw,(host/'scan.wasm').read_bytes())
            self.assertEqual(sha256(raw).hexdigest(),ref.DIGEST)
            runtime=(host/'web/host/runtime.mjs').read_bytes()
            self.assertEqual(runtime.count(base64.b64encode(raw)),1)
            self.assertIn(b'scanBatch,scanCount,',runtime)
            self.assertIn(b'memory:w.memory,run:w.run,advance',runtime)
            subprocess.run(['node','--check','--input-type=module'],input=runtime,check=True)
            subprocess.run(['node','--input-type=module','-e',PROBE],input=raw,check=True)


PROBE = """
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
const m=new WebAssembly.Module(readFileSync(0));
const inc=0xc00100,dec=0xc00110,target=0x934463,site=0x934459;
const stack=65536,dst=70000,regs=4096,last=8192,stop=8200;
function create() {
  const memory=new WebAssembly.Memory({initial:2}),u=new Uint32Array(memory.buffer);
  let runs,op,ret,amount,trap,charges,attempts,prefix;
  function run(budget) {
    assert.equal(budget,77);
    if (runs++>prefix) return 3;
    u[regs/4+8]=runs<=prefix?dec:op;
    u[regs/4+4]=stack;
    u[stack/4]=ret;
    u[stack/4+1]=dst;
    u[dst/4]=12;
    u[stop/4]=2;
    u[last/4]=site;
    return 2;
  }
  function scan_pairs(budget,available,add,sub){
    assert.deepEqual([budget,add,sub],[77,inc,dec]);
    assert.deepEqual([u[regs/4],u[regs/4+4],u[regs/4+8],u[dst/4]],[13,stack+8,target,13]);
    attempts.push(available);
    if(trap) throw Error('guest exception');
    return amount??available;
  }
  const noop=()=>0;
  u.fill(55);
  const w=new WebAssembly.Instance(m,{env:{memory,run,scan_pairs,charge:(...a)=>charges.push(a),
    constant:noop,advance:noop,mathOp:noop}}).exports;
  assert.ok(u.every(v=>v===55));
  w.setup(0,u.byteLength,regs,last,stop,0x400000,0x600000,inc,dec,1,2,3,4,5,6);
  function burst(limit,expected,{allowed=false,result,pc=target,operation=inc,throws=false,skip=0}={}){
    op=operation;ret=pc;amount=result;trap=throws;
    charges=[];attempts=[];runs=0;prefix=skip;
    const before=w.scanCount(),a=w.stats(0),b=w.stats(1);
    const execute=()=>w.burst(77,limit,1,0x9000);
    const committed=prefix+1+2*expected;
    if(throws){
      assert.throws(execute,/guest exception/);
      assert.equal(charges.length,0);
    }else{
      const status=execute();
      assert.equal(status&65535,committed===limit?4099:3);
      assert.equal(status>>>16,committed+(committed!==limit));
      assert.deepEqual(charges,[[committed,site,ret,stack+8]]);
    }
    assert.deepEqual(attempts,allowed?[Math.floor((limit-prefix-1)/2)]:[]);
    assert.deepEqual([w.count(),w.previous(),w.eip(),w.esp()],[committed,site,ret,stack+8]);
    assert.equal(w.scanCount()-before,BigInt(expected));
    assert.equal(w.stats(0)-a,BigInt(expected+(op===inc)));
    assert.equal(w.stats(1)-b,BigInt(prefix+expected+(op===dec)));
  }
  return {w,burst};
}
const a=create(),b=create();
a.burst(31,0);
a.w.scanBatch(1);
b.burst(31,0);
a.burst(1,0);
a.burst(2,0);
a.burst(3,1,{allowed:true});
a.burst(5,0,{skip:3});
a.burst(31,13,{skip:4,allowed:true});
a.burst(32,15,{allowed:true});
a.burst(31,15,{allowed:true});
a.burst(17,3,{allowed:true,result:3});
a.burst(31,0,{allowed:true,result:0});
a.burst(31,0,{operation:dec});
a.burst(31,0,{pc:target+1});
a.burst(31,0,{allowed:true,throws:true});
a.w.scanBatch(0);
a.burst(31,0);
assert.equal(a.w.scanCount(),47n);
assert.equal(b.w.scanCount(),0n);
"""
