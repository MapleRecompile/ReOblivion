// Replay outdoor first-difference frequencies, not guest register values.
// Use a separate warmed pipeline per VS size. No actual GPU calls.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {prepareProgram} from './program_fixture.mjs';

const roots=process.argv.slice(2);
assert.equal(roots.length,2);
const trace=await readFile(new URL('../../reports/tes4-1.0.228-cb6aa2fb/uniform-profile-1920x1080-e498f94dc7f1-local.json',import.meta.url));
const {reload:{soak}}=JSON.parse(trace);
for (const {uniforms} of soak.slice(1)) {
  const groups=new Map();
  for (const [key,row] of Object.entries(uniforms[0])) {
    const words=Number(key.split(',')[0]);
    if (!groups.has(words)) groups.set(words,[]);
    const list=groups.get(words);
    for (const [at,count] of Object.entries({...row.first,'-1':row.equal})) {
      assert.ok(Number(at)<words-12 || Number(at)===words-4);
      for (let n=0;n<Math.round(count/16);n++) list.push(Number(at));
    }
  }
  let seed=123;
  const runs=[];
  for (const [words,list] of groups) {
    for (let i=list.length-1;i>0;i--) {
      seed=(Math.imul(seed,1664525)+1013904223)>>>0;
      const j=seed%(i+1);
      [list[i],list[j]]=[list[j],list[i]];
    }
    const pair=[];
    for (const root of roots) {
      const f=await prepareProgram(root,[2],[0],10,{registers:true,inspect({packet}) {
        Object.assign(packet.vs.result.reflection,{floatRegionBytes:words*4-48,viewportOffset:words*4-16,uniformBytes:words*4});
      }});
      f.select(0);
      pair.push(f);
    }
    runs.push({list,pair,words});
  }
  const times=[[],[]];
  for (let round=-4;round<13;round++) {
    for (const side of round%2?[1,0]:[0,1]) {
      const start=process.threadCpuUsage();
      for (const {list,pair,words} of runs) {
        const f=pair[side],bank=f.packet.constants.vs.F;
        f.begin();
        for (let j=0;j<list.length;j++) {
          const at=list[j];
          if (at===words-4) f.packet.viewport[2]^=1;
          else if (at>=0) bank[4*at]^=1;
          f.draw();
          if (j%10===9) f.flush();
        }
        f.flush();
      }
      const {user,system}=process.threadCpuUsage(start);
      if (round>=0) times[side].push((user+system)/1000);
    }
    for (const {pair} of runs) assert.deepEqual(pair[0].result(),pair[1].result());
  }
  for (const {pair} of runs) for (const f of pair) f.close();
  console.log(JSON.stringify({draws:runs.reduce((n,r)=>n+r.list.length,0),medianMs:times.map(t=>t.sort((a,b)=>a-b)[6])}));
}
