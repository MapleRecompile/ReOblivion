import test from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {createPacer} from '../../web/r2/pacing.mjs';

const report=new URL('../../reports/tes4-1.0.228-cb6aa2fb/outdoor-object-list-rice-clock-io3-120s-1920x1080-f7d07887f563-local.json',import.meta.url);
const samples=JSON.parse(await readFile(report)).reload.soak.slice(1);
const groups=[];
for (const {demand:d} of samples) {
  let pos=0;
  for (const [frame,,,,,count] of d.soundReads) {
    const row=d.soundTiming.slice(pos,pos+count).sort((a,b)=>a[0]-b[0]);
    if (frame===2748) groups.push(row.map(r=>r[2]));
    pos+=count;
  }
}

function replay(audioQuantum,rounds,delay,setup=0) {
  let now=0, serial=0;
  const pacer=createPacer({profile:'balanced-audio',clock:()=>now,audioQuantum});
  now=500;
  const events=[];
  for(let i=0;i<rounds;i++) for(const pages of groups) {
    const pending=new Set(),active=[];
    for (const bytes of pages) {
      const key=String(++serial);
      pacer.enqueue(key,bytes,{priority:'blocking',pageGroup:'same'});
      pending.add(key);
    }
    while (pending.size) {
      let permit=pacer.poll();
      if (!permit.id) {
        assert.ok(permit.wakeAt>now);
        now=Math.ceil(permit.wakeAt);
        continue;
      }
      assert.ok(pending.delete(permit.id));
      now+=setup;
      assert.equal(pacer.dispatch(permit.id),now);
      active.push(permit.id);
      events.push([now,permit.bytes]);
    }
    now+=delay;
    for (const id of active) pacer.finish(id);
  }
  assert.equal(events.length,rounds*8);
  assert.equal(events.reduce((n,[,b])=>n+b,0),rounds*254154);
  for(const [end] of events) for(const [ms,limit] of [[100,262144],[1000,2097152]]) {
    const charged=events.reduce((n,[time,bytes])=>time<=end && time>end-ms?
      n+Math.ceil(bytes/audioQuantum)*audioQuantum:n,0);
    assert.ok(charged<=limit);
  }
  return now-500;
}

test('frame 2748 fits one 100 ms window at 1 KiB granularity without changing requests',()=>{
  assert.equal(groups.length,4);
  assert.equal(replay(4096,1,5),106);
  assert.equal(replay(1024,1,5),20);
});

test('fine-grained packed windows survive repeated ring wraps and delayed fetches',()=>{
  assert.throws(()=>createPacer({profile:'balanced-audio',audioQuantum:512}),/audioQuantum/);
  for (const delay of [0,1,10,80]) for(const setup of [0,3]) replay(1024,32,delay,setup);
});
