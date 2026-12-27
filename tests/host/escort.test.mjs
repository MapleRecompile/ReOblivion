import test from 'node:test';
import assert from 'node:assert/strict';
import {checkEscort,checkRetreat} from '../../tools/gate_input.mjs';

test('escort progression needs the intermediate stages and movement of all four actors',()=>{
  const stages=[6,9,10,12,13].map(cg=>({cg,mq:10}));
  const party=[{cg:6,positions:Array.from({length:4},()=>[-500,1100,480])},
    {cg:13,positions:[[180,-64,-35],[238,-102,-38],[-500,517,206],[214,-12,-37]]}];
  checkEscort(stages,party);
  assert.throws(()=>checkEscort(stages.filter(s=>s.cg!==9),party));
  for (let i=0;i<4;i++) {
    const copy=structuredClone(party);
    copy[1].positions[i]=copy[0].positions[i];
    assert.throws(()=>checkEscort(stages,copy));
    copy[1].positions[i]=null;
    assert.throws(()=>checkEscort(stages,copy));
  }
});

test('retreat requires S, the cell trigger, an open door and three actors crossing it',()=>{
  const stages=[13,14,15,16,17].map((cg,i)=>({cg,mq:10,n:1000+50*i}));
  const party=[
    {n:1000,cg:13,open:false,player:[367],positions:[[180],[238],[-500],[214]]},
    {n:1200,cg:17,open:true,player:[795],positions:[[762],[678],[178],[693]]}
  ];
  const back={turn:1000,down:1009,up:1050,polls:41,from:[367],at:[795]};
  checkRetreat(stages,party,back);
  for (const bad of [{polls:0},{up:1090},{at:[580]}])
    assert.throws(()=>checkRetreat(stages,party,{...back,...bad}),/retreat/);
  assert.throws(()=>checkRetreat(stages.filter(s=>s.cg!==14),party,back),/stages/);
  for (const i of [0,1,3]) {
    const copy=structuredClone(party);
    copy[1].positions[i]=[200];
    assert.throws(()=>checkRetreat(stages,copy,back),/crossing/);
  }
  for (const state of [false,true])
    assert.throws(()=>checkRetreat(stages,party.map(s=>({...s,open:state})),back),/open gate/);
});

test('recorded retreat passes while the straight path stops at stage 13',async()=>{
  const {readFile}=await import('node:fs/promises');
  const load=async name=>JSON.parse(await readFile(new URL(
    '../../reports/tes4-1.0.228-cb6aa2fb/gate-'+name+'-local.json',import.meta.url)));
  const {player:{gate},music}=await load('back');
  checkEscort(gate.stages,gate.party);
  checkRetreat(gate.stages,gate.party,gate.back);
  assert.ok(music.packets>0 && gate.playCount>0);
  const stopped=await load('table-contact');
  assert.throws(()=>checkRetreat(stopped.stages,[],stopped.back),/stages/);
});

test('offset diagnostics count interleaved samples only inside the supplied view',async()=>{
  const {gateRoute}=await import('../../tools/gate_input.mjs');
  const route=gateRoute();
  const samples=Int16Array.of(32000,0,-120,19,0,5100,-4000,31000);
  const origin={method:'SetCurrentPosition',returnVA:0x6962ae};
  route.soundProfile.emit({type:'play',id:1,channels:2,bits:16,offset:2,positionOrigin:origin,
    pcm:new Uint8Array(samples.buffer,2,12)});
  const row=route.audio[0];
  assert.deepEqual([row.frames,row.active,row.peak,row.skippedActive,row.skippedPeak],[3,4,5100,2,120]);
  assert.deepEqual(row.positionOrigin,origin);
  assert.equal(row.pcm,undefined);
});
