// Each prediction must be reachable from guest data. Do not override EIP
// after entry or manually dispatch the successor.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {load} from './trial_wasm.mjs';
import {createHash} from 'node:crypto';

const rows=JSON.parse(readFileSync(0,'utf8'));
const ref=await load(process.argv[2]),trial=await load(process.argv[3]);
assert.equal(ref.hash,'ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d');
assert.equal(trial.hash,'1c13e280d513502676da41717332490cc709ac0db08626fa10ea0cafcee5bafd');
assert.equal(rows.length,87);
assert.equal(createHash('sha256').update(JSON.stringify(rows)).digest('hex'),
  '479bc1dd0ac7d79af837a817e294fc3e8ec4bbcd57148967d0161b4e301a99ca');
const hex=n=>'0x'+n.toString(16);
function instance({w}) {
  w.initialize_sections();
  w.bind_imports();
  const cpu=Buffer.from(w.memory.buffer,w.regs(),w.cpu_bytes());
  const r=new Uint32Array(cpu.buffer,cpu.byteOffset,16);
  const guest=Buffer.from(w.memory.buffer,w.guest(),w.capacity());
  const obj=0x9000000;
  const scratch=guest.subarray(obj-4096,obj+8192);
  const words=new Uint32Array(scratch.buffer,scratch.byteOffset,scratch.length/4);
  return {guest,run([pc,target,kind,offset],budget,k) {
    w.enter(pc);
    const ptr=obj+4*k;
    const sp=obj+4096+4*k;
    words.fill(ptr);
    r.fill(ptr,0,8);
    r[4]=sp;
    // Both return sites preserve EDI. Only the successor dereferences it.
    if(k===4) r[7]=0x60000000;
    if(pc===0x6cc61f) r[7]=ptr+2048; // Packed output must not alias the vtable pointer.
    if(pc===0x8b36d8) r[5]=sp;
    if(pc===0x6d7061) guest.writeUInt32LE(ptr,0xae70f4);
    if(pc===0x8b9460) guest.writeUInt32LE(ptr,0xb51a78+4*(ptr&65535));
    if(kind==='stack') guest.writeUInt32LE(target,sp+offset);
    else if(kind==='object') guest.writeUInt32LE(target,ptr+offset);
    else {
      assert.equal(pc,0x8b2beb);
      // The first lookup selects entry zero in the table.
      r[0]=ptr-0x8b3750;
      guest[ptr]=0;
      guest.writeUInt32LE(target,0x8b36e8);
    }
    let reason;
    try {reason=w.run(budget);}
    catch(e) {
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      reason=e.message;
    }
    return {cpu,scratch,reason,pc:w.pc()>>>0,last:w.last()>>>0,stop:w.stop_reason()};
  }};
}
const a=instance(ref),b=instance(trial);
const stats={rows:rows.length,enabled:0,disabled:0,successors:0,fallback:0,traps:0};
for(const [pc,dst,kind,offset] of rows) {
  for(const enabled of [0,1]) {
    trial.w.route_select(enabled);
    const offsets=[0x6e4ea6,0x7088d8].includes(pc)?[0,1,2,3,4]:[0,1,2,3];
    for(const k of offsets) for(const target of [dst,0x20000]) for(const n of [1,2]) {
      const id=[hex(pc),hex(target),k,n,enabled].join('/');
      const edge=[pc,target,kind,offset];
      const x=a.run(edge,n,k),y=b.run(edge,n,k);
      for(const field of ['reason','pc','last','stop']) assert.equal(y[field],x[field],id+' '+field);
      assert.ok(x.cpu.equals(y.cpu),id+' cpu');
      assert.ok(x.scratch.equals(y.scratch),id+' scratch');
      stats[enabled?'enabled':'disabled']++;
      if(n===1) {
        assert.equal(x.reason,0,id+' first');
        assert.equal(x.last,pc,id+' previous');
        assert.equal(x.pc,target,id+' seed got '+hex(x.pc));
      } else if(target===dst) {
        assert.equal(x.last,dst,id+' successor');
        stats.successors++;
        if(k===4) {
          assert.match(x.reason,/out of bounds/,id+' expected second-block trap');
          stats.traps++;
        }
        else assert.equal(x.reason,0,id+' second');
      } else {
        assert.equal(x.reason,1,id+' invalid');
        assert.equal(x.last,pc,id+' fallback');
        stats.fallback++;
      }
    }
  }
}
assert.equal(trial.w.route_count(),stats.enabled);
assert.ok(a.guest.equals(b.guest),'different final guest memory');
console.log(JSON.stringify({...stats,guestBytes:a.guest.length}));
