// Bounded real CALL/RET paths with empty lists and a missing optional object.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';
const {w,hash}=await load(process.argv[2]);
assert.equal(hash,'2dcf10909a392722dd8c5914e7a7f15124c6add0dea717547dd5917d28b7f955');
w.initialize_sections();w.bind_imports();
const p=0x9000000,sp=p+4096;
const r=new Uint32Array(w.memory.buffer,w.regs(),16);
const area=Buffer.from(w.memory.buffer,w.guest()+p,8192);
const cpu=Buffer.from(w.memory.buffer,w.regs(),w.cpu_bytes());
const paths=[
  [0x6d70ba,4,0x6d70c6],
  [0x6d7ae0,5,0x6d7afc],
  [0x70137d,3,0x6fd098],
  [0x4d8322,3,0x4ce791],
  [0x6d8234,2,0x6d80f0],
  [0x6d823c,2,0x6d8150],
  [0x4c383e,2,0x4cd960],
  [0x859b44,2,0x84cb80]
];
function measure(rows,enabled,n) {
  w.enter(rows[0][0]);
  w.route_select(enabled);
  area.fill(0);
  area.writeUInt32LE(p,0);
  area.writeUInt32LE(0x4ce760,0x164);
  area[0x100]=1;
  const start=process.threadCpuUsage();
  for(let i=0;i<n;i++) {
    const row=rows[i%rows.length];
    r[1]=p;r[3]=p;r[4]=sp;r[6]=p;r[7]=p;r[8]=row[0];
    if(w.run(row[1])!==0 || w.last()!==row[2])
      throw Error(row[0].toString(16)+' ended at '+w.last().toString(16));
  }
  const elapsed=process.threadCpuUsage(start);
  return (elapsed.user+elapsed.system)*1000/n;
}
for(const rows of [paths,...paths.map(row=>[row])]) {
  measure(rows,0,rows.length*4);
  const before=[Buffer.from(area),Buffer.from(cpu)];
  measure(rows,1,rows.length*4);
  assert.deepEqual([area,cpu],before);

  const samples=[];
  for(let i=0;i<20;i++) {
    const times=[];
    for(const j of i%2?[1,0]:[0,1])times[j]=measure(rows,j,32768);
    if(i>=5)samples.push(times);
  }
  const median=a=>a.sort((a,b)=>a-b)[7].toFixed(3);
  console.log(rows.length===1?rows[0][0].toString(16):'mixed',
    median(samples.map(t=>t[0])),median(samples.map(t=>t[1])),
    median(samples.map(t=>t[0]-t[1])),samples.filter(t=>t[0]>t[1]).length);
}
