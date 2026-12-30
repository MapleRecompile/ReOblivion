// Compare two independent instances of the release engine. Use only bounded
// inputs here. The general REP instructions can consume an arbitrary ECX.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {guarded,measure} from '../tools/perf/arena_entries.mjs';
import {probe} from '../tools/perf/spike_entries.mjs';
import {load} from '../tools/perf/trial_wasm.mjs';

const dir=process.argv[2]??'build/release';
const {w:a}=await load(dir),{w:b}=await load(dir);
assert.equal(typeof b.run_scene,'function');
const source='generated/release/engine/';
const plan=JSON.parse(readFileSync('tools/perf/opening_routes.json'));
const map=JSON.parse(readFileSync(source+'source-map.json'));
const bounded=new Set();
let file,lines;
const key=pc=>'0x'+(pc-0x400000).toString(16).toUpperCase().padStart(8,'0');
for (const pc of plan.flatMap(([,rows])=>rows.map(([p])=>p)).sort((a,b)=>a-b)) {
  const {unit,line}=map[key(pc)];
  if (unit!==file) {
    file=unit;
    lines=readFileSync(source+unit,'utf8').split('\n');
  }
  const end=lines.indexOf('}',line);
  assert.ok(end>line);
  if (!/\brep(?:e|ne|z|nz)?(?:_|\b)/i.test(lines.slice(line-1,end).join('\n'))) bounded.add(pc);
}

function instance(w,run,n) {
  const step=probe(w,run);
  const prefix=new Uint8Array(w.memory.buffer,w.guest()-64,64+4096);
  return guarded(prefix,(pc,k)=>step(pc,k,n));
}
const entries=plan.flatMap(([pcs])=>pcs).filter(pc=>bounded.has(pc)).sort((a,b)=>a-b);
const direct=entries.filter(pc=>{
  const row=map[key(pc)];
  return ['branch','jump','fallthrough'].includes(row.exit) && row.targets.length &&
    row.targets.every(rva=>bounded.has(Number(rva)+0x400000));
});
for (const [n,pcs] of [[1,entries],[2,direct]]) {
  assert.equal(pcs.length,n===1?2590:842);
  const result=measure(pcs,instance(a,a.run,n),instance(b,b.run_scene,n));
  console.log({budget:n,entries:result.entries,inputs:result.entries*8,mismatches:result.errors.length});
  assert.deepEqual(result.errors,[]);
}

// Exercise the backward edge at 0x4e9234. Give both dispatchers the same
// string, then cut the loop at every budget and follow its side exit.
function scan(w,run,n) {
  const base=0x9000000,sp=base+512;
  w.enter(0x4e91f0);
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const registers=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  const bytes=new Uint8Array(cpu.buffer,w.guest()+base,1024);
  const words=new Uint32Array(cpu.buffer,bytes.byteOffset,256);
  bytes.fill(0);
  registers[4]=sp;
  words[129]=base;
  words[131]=base+4;
  words[0]=base+32;
  bytes.fill(32,32,96);
  const status=run(n);
  return {status,pc:w.pc(),last:w.last(),cpu,bytes};
}
for (let n=0;n<=194;n++) {
  const expected=scan(a,a.run,n);
  assert.deepEqual(scan(b,b.run_scene,n),expected);
  if (n===194) assert.equal(expected.last,0x4e9234);
}
for (const pc of [0x400160,0x20000,0xc00190,0xce0000,0xffffffff]) {
  a.enter(pc);
  b.enter(pc);
  assert.equal(b.run_scene(65536),a.run(65536));
  assert.equal(b.pc(),a.pc());
  assert.equal(b.last(),a.last());
}
