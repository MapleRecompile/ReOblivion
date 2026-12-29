import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import test from 'node:test';

const host=process.env.REOBLIVION_SCALAR_BATCH;
test('lookup sampling preserves cached lock operations and bounds each frame independently',
  {skip:!host && 'set REOBLIVION_SCALAR_BATCH to the private lookup helper directory'},async()=>{
  const module=await WebAssembly.compile(await readFile(resolve(host,'lock.wasm')));
  const guest=65536,bytes=0xae0000;
  const memory=new WebAssembly.Memory({initial:(guest+bytes)/65536});
  const regs=new Uint32Array(memory.buffer,256,9),mem=new DataView(memory.buffer,guest);
  const put=(p,v)=>mem.setUint32(p,v,true);
  const enter=0xc00010,leave=0xc00020,addr=0xad5b00,other=addr+64,target=0x41cd8e;
  const object=0x20000,second=object+256,tls=0x21000,node=0x22000;
  const first=0xb4ffff,last=0x400000;
  const unexpected=()=>assert.fail('unexpected helper callback');
  let misses=0,charged=0,enters=0n,leaves=0n;
  const env={memory,run:()=>2,constant:unexpected,mathOp:unexpected,stateOp:unexpected,
    scan_pairs:unexpected,advance(){misses++;return 0;},charge(n){charged++;assert.equal(n,1);}};
  const w=new WebAssembly.Instance(module,{env}).exports;
  w.setup(guest,bytes,regs.byteOffset,32,36,0x400000,0x750000,0,0,0,enter,leave,0,0,0);
  new Uint32Array(memory.buffer,36,1)[0]=2;
  const counts=(instance=w)=>Array.from({length:14},(_,i)=>instance.lookupCount(i));
  const callers=(instance=w)=>Array.from({length:32},(_,i)=>instance.lookupCaller(i));
  const packed=(pc,n)=>(BigInt(n)<<32n)|BigInt(pc);
  function check(expected,sites=[]) {
    assert.deepEqual(counts(),expected.map(BigInt));
    assert.deepEqual(callers(),Array.from({length:32},(_,i)=>sites[i]?packed(...sites[i]):0n));
  }
  const zero=Array(14).fill(0);
  function reset() {
    const lock=[w.lockGet(0,0),w.lockGet(0,1)];
    w.lookupReset();
    check(zero);
    assert.deepEqual([w.lockGet(0,0),w.lockGet(0,1)],lock);
  }
  function chain(keys,tail=0) {
    for(const p of [object,second]) put(p+4,keys.length?node:tail);
    keys.forEach((key,i)=>{
      put(node+12*i+4,0xabcd1200|key);
      put(node+12*i+8,i===keys.length-1?tail:node+12*(i+1));
    });
  }
  function turn({pc=enter,p=addr,ret=target,thread=1,stack=0x10100,hit=true,
                 caller=first,key=95,arg=key,ebp=0,ebx=object,esi=tls,current=ebx}={}) {
    put(stack,ret);put(stack+4,p);
    if(stack<=bytes-32) {put(stack+24,caller);put(stack+28,0xdeadbe00|arg);}
    put(tls+12,current);
    regs.set([123,22,33,ebx,stack,ebp,esi,key,pc]);
    const slot=p===addr?0:3,depth=w.lockGet(slot,1),before=misses,prior=charged;
    const data=new Uint8Array(memory.buffer,guest+object,0x2400),saved=data.slice();
    assert.equal(w.burst(65536,1,thread,0x10000),65536+(hit?4099:2));
    assert.equal(misses-before,+!hit);
    assert.equal(charged-prior,+hit);
    assert.equal(w.count(),+hit);
    assert.deepEqual(data,saved);
    assert.deepEqual([...regs],[hit?+(pc===enter):123,22,33,ebx,hit?stack+8:stack,ebp,esi,key,hit?ret:pc]);
    if(hit) {
      if(pc===enter) enters++;
      else leaves++;
      const n=depth+(pc===enter?1:-1),owner=n?thread:0;
      assert.deepEqual([w.lockGet(slot,0),w.lockGet(slot,1)],[owner,n]);
      assert.deepEqual([...new Uint32Array(memory.buffer,guest+p,6)],[0,(n-1)>>>0,n,owner,0,37]);
    } else assert.equal(w.lockGet(slot,1),depth);
    assert.equal(w.lockCount(0),enters);
    assert.equal(w.lockCount(1),leaves);
  }

  w.lockMode(1);
  chain([3,95]);
  turn({hit:false}); // Cold.
  w.lockSet(0,addr,0,0,37);
  w.lockSet(3,other,0,0,37);
  turn({p:other});
  turn({ret:target+1});
  turn({thread:2,hit:false});
  turn({pc:leave});
  w.lockMode(0);
  turn({hit:false});
  w.lockMode(1);
  check(zero);

  // The lock mirror overwrites both call words. Use the pre-commit frame.
  turn({stack:addr+4});
  check([1,0,0,1,0,1,0,0,2,0,0,1,0,0],[[first,1]]);
  const invalid=[{ebp:1},{key:96},{key:0x15f},{arg:94},{stack:bytes-8},
    {caller:0x3fffff},{caller:0xb50000},{ebx:65535},{ebx:bytes-7},{esi:0},{esi:bytes-15}];
  for(const args of invalid) turn(args);
  const n=invalid.length;
  check([n+1,n,0,1,0,1,0,0,2,0,0,1,0,0],[[first,1]]);
  // Invalid samples leave the preceding valid (object,key) intact.
  // The current TLS object need not be the one traversed.
  put(second+4,0);
  turn({caller:last,current:second});
  put(second+4,node);
  turn({key:3});
  turn({key:3,ebx:second});
  check([n+4,n,1,3,1,4,0,0,6,0,2,2,1,2],[[first,3],[last,1]]);
  reset();
  turn({key:3,ebx:second});
  check([1,0,0,1,0,1,0,0,1,0,0,0,0,1],[[first,1]]);

  reset();
  chain([]);turn();
  chain([0,1]);turn();
  check([2,0,0,2,1,0,2,0,2,0,1,2,0,0],[[first,2]]);
  chain([...Array(63).fill(0),95]);turn();
  check([3,0,0,3,2,1,2,0,66,0,2,3,0,0],[[first,3]]);
  chain([...Array(64).fill(0),95]);turn(); // No 65th node.
  chain([1],node);turn(); // No infinite walk.
  check([5,0,0,5,4,1,2,2,194,0,4,5,0,0],[[first,5]]);
  chain([],bytes-8);turn();
  chain([1],0xffffffff);turn();
  check([7,0,0,7,6,1,2,4,195,0,6,7,0,0],[[first,7]]);

  reset();
  chain([0]);
  const table=Array.from({length:32},(_,i)=>[last+16*i,1]);
  for(const [caller] of table) turn({caller,key:0});
  turn({caller:first,key:0});
  turn({caller:table[20][0],key:0});
  table[20][1]++;
  check([34,0,0,34,33,34,0,0,34,1,33,0,0,34],table);
  const otherInstance=new WebAssembly.Instance(module,{env}).exports;
  assert.deepEqual(counts(otherInstance),zero.map(BigInt));
  assert.deepEqual(callers(otherInstance),Array(32).fill(0n));
  reset();
});
