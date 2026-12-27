// Hold the four translated RETs, their frequencies, and the stack footprint
// fixed. Only the order of the destinations varies. No guest assets needed.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {join} from 'node:path';

const [build='build/post',source='generated/post']=process.argv.slice(2);
const text=path=>readFile(path,'utf8');
const {selection}=JSON.parse(await text('reports/tes4-1.0.228-cb6aa2fb/scene-expanded.json'));
const {sceneRegions,blocks,files}=JSON.parse(await text(join(source,'manifest.json')));
const sha=data=>createHash('sha256').update(data).digest('hex');
async function verified(name) {
  const data=await text(join(source,name));
  assert.equal(sha(data),files[name]);
  return data;
}
const counts=new Map(selection.counts.map(([pc,n])=>[Number(pc),n]));
const selected=new Set(sceneRegions.map(Number));
const exits={},possible={1024:0,2048:0,4096:0,8192:0};
let covered=0,seen=0;
// Only count source PCs for which enlarging a zone could add a listed
// successor. An untaken branch still counts, so this is a ceiling, not an
// observed edge count. Dynamic targets cannot be inferred from this sample.
for (const line of (await verified('source-map.json')).split('\n')) {
  if (!line.startsWith('"0x')) continue;
  const pc=Number(line.slice(1,11))+0x400000;
  if (!counts.has(pc)) continue;
  const entry=Object.values(JSON.parse('{'+line.replace(/,$/,'')+'}'))[0];
  assert.equal(Number(entry.guestVA),pc);
  const n=counts.get(pc);
  seen++;
  exits[entry.exit]=(exits[entry.exit]??0)+n;
  if (!selected.has(pc)) continue;
  covered+=n;
  const external=entry.targets.map(r=>Number(r)+0x400000)
    .filter(to=>selected.has(to) && (to>>>9)!==(pc>>>9));
  for (const size of Object.keys(possible))
    if (external.some(to=>Math.floor(pc/size)===Math.floor(to/size))) possible[size]+=n;
}
assert.equal(seen,counts.size);
const regions=await verified('regions.cpp');
const pcs=[0x401027,0x401eb1,0x401ed3,0x4714a2];
for (const pc of pcs) {
  const va=pc.toString(16).padStart(8,'0');
  assert.ok(selected.has(pc) && regions.includes('hot_'+va+'(X86 *RECOMP_CTX c) {\n'+
    '    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* '+va+' RET */\n}'));
}
const wasm=await readFile(join(build,'oblivion.wasm'));
assert.equal(sha(wasm),JSON.parse(await text(join(build,'objects.json'))).wasm.sha256);
const {instance:{exports:w}}=await WebAssembly.instantiate(wasm,{});
const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
const n=1<<18,sp=0x9000000;
const stack=new Uint32Array(w.memory.buffer,w.guest()+sp,n);
const grouped=Uint32Array.from({length:n},(_,i)=>pcs[Math.floor(i*4/n)]);
const cyclic=Uint32Array.from(grouped,(_,i)=>pcs[i%4]);
const shuffled=grouped.slice();
let seed=12345;
for (let i=n-1;i>0;i--) {
  seed^=seed<<13;
  seed^=seed>>>17;
  seed^=seed<<5;
  const j=(seed>>>0)%(i+1);
  [shuffled[i],shuffled[j]]=[shuffled[j],shuffled[i]];
}
const cases={grouped,cyclic,shuffled};
const keys=Object.keys(cases),ms={grouped:[],cyclic:[],shuffled:[]};
for (let r=0;r<18;r++) for (let k=0;k<keys.length;k++) {
  const name=keys[(r+k)%keys.length],order=cases[name];
  w.enter(order[n-1]);
  stack.set(order);
  regs[4]=sp;
  const begin=performance.now();
  const status=w.run(n);
  const cost=performance.now()-begin;
  assert.deepEqual([status,w.last(),w.pc(),regs[4]],[0,order[n-2],order[n-1],sp+n*4]);
  if (r>=3) ms[name].push(+cost.toFixed(6));
}
const medianNs=Object.fromEntries(keys.map(key=>[key,+(
  ms[key].toSorted((a,b)=>a-b)[7]*1e6/n).toFixed(3)]));
const {period,samples,simulatedIntervals}=selection;
console.log(JSON.stringify({blocks,wasm:sha(wasm),
  period,samples,simulatedIntervals,seen,exits,covered,possible,n,medianNs,ms}));
