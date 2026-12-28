import {test} from 'node:test';
import assert from 'node:assert/strict';
import {continuousGear} from '../../tools/continuous_input.mjs';
import {passageCheckpoint} from '../../tools/passage_input.mjs';

test('one guest crosses the checkpoint with no repeated Present, event or extra F5',()=>{
  const seen=[],guest={};
  function route(_,options) {
    const id=options.walk?'pit':'prison';
    return {passage:{start:0},end:id==='pit'?3:2,
      soundProfile:{emit:e=>seen.push([id,e])},summary:()=>({id}),
      present(rt,n) {assert.equal(rt,guest);seen.push([id,n]);},
      observe(rt,e) {assert.equal(rt,guest);seen.push([id,e]);}};
  }
  const chain=continuousGear({dialogue:{},walk:{gear:{}}},route);
  assert.equal(chain.end,6);
  for (let i=0;i<=chain.end;i++) {
    chain.present(guest,i,{});
    if (i===2) chain.observe(guest,'key');
    if (i===3) chain.soundProfile.emit('sound');
  }
  assert.deepEqual(seen,[['prison',0],['prison',1],['prison',2],['prison','key'],
    ['pit',0],['pit','sound'],['pit',1],['pit',2],['pit',3]]);
  assert.equal(chain.record.pitAt,3);
  assert.deepEqual(chain.summary(),{id:'pit',prison:{id:'prison'}});
});

test('only a continuous handoff expects the live escort to have advanced to stage 20',()=>{
  for (const fromPrison of [false,true]) {
    const cp=passageCheckpoint(true,true,true,true,null,false,false,{fromPrison});
    const end=cp.begin(0);
    assert.equal(end,fromPrison?6400:2250);
    const row={cg:fromPrison?20:19,mq:10,open:false,player:[786,-7,-111],menus:[1004]};
    cp.present({},0,row);
    cp.summary(end);
    assert.equal(cp.record.resumed,!fromPrison);
    cp.record.frames[0].cg=fromPrison?19:20;
    assert.throws(()=>cp.summary(end),/checkpoint/);
  }
});

test('equipment hands off to a live breach without restoring the gear save',()=>{
  const seen=[];
  function route(_,options) {
    const id=options.breach?'wall':options.walk?'pit':'prison';
    return {passage:{start:0},end:1,soundProfile:{emit:()=>{}},summary:()=>({id}),
      present(rt,n){seen.push([id,n]);}};
  }
  const make=hud=>continuousGear({dialogue:{},walk:{gear:{record:{hud}}},breach:{}},route);
  const chain=make(1);
  assert.equal(chain.end,5);
  for (let i=0;i<=chain.end;i++) chain.present({},i,{});
  assert.deepEqual(seen,[['prison',0],['prison',1],['pit',0],['pit',1],['wall',0],['wall',1]]);
  assert.equal(chain.record.wallAt,4);
  assert.deepEqual(chain.summary(),{id:'pit',prison:{id:'prison'},wall:{id:'wall'}});
  const incomplete=make(undefined);
  assert.throws(()=>{for(let i=0;i<5;i++) incomplete.present({},i,{});},/equipped HUD/);
});

test('live breach requires the active quest after the wall opens',()=>{
  const cp=passageCheckpoint(true,false,false,false,null,true,true,{fromPit:true,dungeon:{}});
  const end=cp.begin(0);
  assert.equal(end,4800);
  cp.present({},0,{cg:30,mq:28,open:false,player:[2,3,4],menus:[1004]});
  cp.summary(end);
  assert.equal(cp.record.resumed,false);
  cp.record.frames[0].mq=10;
  assert.throws(()=>cp.summary(end),/checkpoint/);
  assert.throws(()=>passageCheckpoint(true,false,false,false,null,true,true),/restored/);
});

test('a fast host can take more than 900 Presents to walk the live tunnel',async()=>{
  const {passageWalk}=await import('../../tools/passage_walk.mjs');
  const party={cg:20,open:false,positions:[[0,600],[0,600],[0,600],[0,600]]};
  for (const continuous of [false,true]) {
    const walk=passageWalk({continuous,follow:true});
    for (const n of [80,86,980]) walk.present({receiveInput(){}},n,
      {x:710,y:80,z:-111,yaw:0,menus:[1004]},party);
    assert.equal(walk.route.up,continuous?undefined:980);
  }
});

test('door hands off exactly once after the tutorial and keeps natural sound ends local',()=>{
  const seen=[],ends=[];
  const route=(_,o)=>{
    const id=o.magic?'magic':o.breach?'wall':o.walk?'pit':'start';
    return {passage:{start:0},end:o.breach?30:1,present(_,n){seen.push([id,n]);},
      summary:()=>({id}),soundProfile:{emit(){},...(o.magic?{onNaturalEnd:id=>ends.push(id)}:{})}};
  };
  const tutorial={closed:5,payloadMatches:true,button:1};
  const options={dialogue:{},walk:{gear:{record:{hud:1}}},magic:{},breach:{dungeon:{record:{tutorial}}}};
  function play() {
    const chain=continuousGear(options,route);
    assert.equal(chain.end,36);
    for(let n=0;n<=chain.end;n++) {
      chain.present({},n,{});
      chain.soundProfile.onNaturalEnd(n);
    }
    return chain;
  }
  const chain=play();
  assert.equal(chain.record.magicAt,35);
  assert.deepEqual(seen.slice(-3),[['wall',30],['magic',0],['magic',1]]);
  assert.deepEqual(ends,[35,36]);
  assert.equal(chain.summary().magic.id,'magic');
  tutorial.button=0;
  assert.throws(play,/incomplete live tutorial/);
  tutorial.button=1;
  tutorial.closed=6;
  assert.throws(play,/incomplete live tutorial/);
});

test('a live dungeon uses local sample zero without a save or Continue',async()=>{
  const {enterDungeon}=await import('../../tools/dungeon_input.mjs');
  assert.throws(()=>enterDungeon(true,true),/unexpected save/);
  assert.deepEqual(enterDungeon(false,true).record.tutorial.clicks,[]);
  assert.equal(enterDungeon(true).record.tutorial,undefined);
  const make=opts=>passageCheckpoint(true,false,false,false,null,false,false,{fromDoor:true,...opts});
  assert.throws(()=>make({restoreDungeon:true}),/continuous dungeon/);
  const cp=make({restoreDungeon:true,magic:{}});
  const end=cp.begin(0);
  for(let n=0;n<=end;n++) cp.present({receiveInput:assert.fail},n,{cg:30,mq:52,menus:[1004]});
  cp.summary(650);
  assert.equal(cp.record.resumed,false);
  assert.equal(cp.record.polls,0);
});

test('the same guest hands off hall, cavern and patrol on consecutive presents with independent sound clocks',()=>{
  const seen=[],completed=[],sounds=[],guest={};
  const route=(_,o)=>{
    const name=o.fromSubterrane?'ambush':o.chestState?'camp':o.detour?'fire':o.sneak?'sneak':o.cavern?'cavern':o.magic?'magic':o.breach?'wall':o.walk?'pit':'prison';
    if (o.detour && !o.fromSubterrane) assert.ok(o.fromCavern && o.fromTripwire && (o.trapState || o.chestState));
    if (o.cavern || o.sneak || o.detour) assert.equal(o.liveCell,true);
    if (o.cavern) assert.equal(o.fromHall,true);
    if (o.sneak) assert.equal(o.fromCavern,true);
    let end=name==='wall'?30:name==='pit'?99:1;
    return {passage:{start:0},get end(){return end;},
      soundProfile:{emit(){},onNaturalEnd:id=>sounds.push([name,id])},
      summary(){completed.push(name);return {name};},
      present(rt,n){assert.equal(rt,guest);seen.push([name,n]);if(name==='pit' && n===1) end=1;}};
  };
  const options={dialogue:{},walk:{gear:{record:{hud:1}}},
    breach:{dungeon:{record:{tutorial:{closed:5,payloadMatches:true,button:1}}}},
    magic:{zombie:{record:{hall:Array(17)}}},
    cavern:{record:{up:1,trail:[{id:0x380bd,back:0x2485c}]}},sneak:{}};
  const chain=continuousGear(options,route);
  assert.equal(chain.end,138);
  for(let n=0;n<=chain.end;n++) {
    chain.present(guest,n,{});
    if (n>=36) chain.soundProfile.onNaturalEnd(n);
  }
  assert.equal(chain.end,40);
  assert.equal(chain.record.cavernAt,37);
  assert.equal(chain.record.sneakAt,39);
  assert.deepEqual(seen.slice(-6),[['magic',0],['magic',1],['cavern',0],['cavern',1],['sneak',0],['sneak',1]]);
  assert.deepEqual(sounds,[['magic',36],['cavern',37],['cavern',38],['sneak',39],['sneak',40]]);
  assert.equal(chain.summary().sneak.name,'sneak');
  assert.deepEqual(completed,['prison','pit','wall','magic','cavern','sneak']);
  assert.throws(()=>continuousGear({...options,cavern:null},route),/missing live cavern/);
  assert.throws(()=>continuousGear({...options,magic:{}},route),/lower hall/);
  assert.throws(()=>continuousGear({...options,detour:{}},route),/missing live tripwire/);
  const last={playerState:0,scripts:[1,1,[3,5],[3,5],[3,5]]};
  const live={...options,trapState:()=>{},detour:{},sneak:{tripwire:{record:{changes:[last],reached:[{node:11}]}}}};
  const fire=continuousGear(live,route);
  for (let n=0;n<=fire.end;n++) fire.present(guest,n,{});
  fire.soundProfile.onNaturalEnd(43);
  assert.equal(fire.record.fireAt,41);
  assert.equal(fire.summary().fire.name,'fire');
  assert.deepEqual(sounds.at(-1),['fire',43]);
  assert.deepEqual(seen.slice(-3),[['sneak',1],['fire',0],['fire',1]]);
  assert.throws(()=>continuousGear({...live,camp:{}},route),/missing live chest/);
  const chest={runners:[2,2],count:3,source:0,rolling:2,destroyed:true};
  const samples=[2105,2150,2250].map(n=>({n,chest}));
  const descent={...live,chestState:()=>{},detour:{record:{chest:{samples,closed:1780}}},camp:{}};
  const camp=continuousGear(descent,route);
  for (let n=0;n<=camp.end;n++) camp.present(guest,n,{});
  camp.soundProfile.onNaturalEnd(44);
  assert.equal(camp.record.campAt,43);
  assert.equal(camp.summary().camp.name,'camp');
  assert.deepEqual(sounds.at(-1),['camp',44]);
  assert.deepEqual(seen.slice(-3),[['fire',1],['camp',0],['camp',1]]);
  assert.throws(()=>continuousGear({...descent,ambush:{}},route),/missing live Subterrane/);
  const arrivals=[8600,8650,8700].map(n=>({n,id:0x22288,back:0x2485c,cg:30,mq:82,
    menus:[1004],items:[{id:0x9310,count:1}]}));
  const ready={...descent,camp:{duration:8700,record:{samples:arrivals}},ambush:{}};
  const ambush=continuousGear(ready,route);
  for (let n=0;n<=ambush.end;n++) ambush.present(guest,n,{});
  ambush.soundProfile.onNaturalEnd(47);
  assert.equal(ambush.record.ambushAt,45);
  assert.equal(ambush.summary().ambush.name,'ambush');
  assert.deepEqual(sounds.at(-1),['ambush',47]);
  assert.deepEqual(seen.slice(-3),[['camp',1],['ambush',0],['ambush',1]]);
  for (const change of [{id:0},{back:0},{n:8701},{items:[]},{menus:[1004,1007]}]) {
    const bad=[...arrivals.slice(0,2),{...arrivals[2],...change}];
    const failed=continuousGear({...ready,camp:{duration:8700,record:{samples:bad}}},route);
    assert.throws(()=>{for(let n=0;n<=45;n++) failed.present(guest,n,{});},/incomplete live Subterrane/);
  }
  for (const change of [{count:2},{source:3},{rolling:1},{destroyed:false},{runners:[2,0]},{runners:[]}]) {
    samples[2].chest={...chest,...change};
    const failed=continuousGear(descent,route);
    assert.throws(()=>{for(let n=0;n<=43;n++) failed.present(guest,n,{});},/incomplete live chest/);
  }
  last.scripts[2]=[2,5];
  const early=continuousGear(live,route);
  assert.throws(()=>{for(let n=0;n<=41;n++) early.present(guest,n,{});},/incomplete live tripwire/);
  options.cavern.record.trail[0].back=0;
  const incomplete=continuousGear(options,route);
  assert.throws(()=>{for(let n=0;n<=40;n++) incomplete.present(guest,n,{});},/incomplete cavern entry/);
});

test('live cells use distinct initial quest stages and cannot send F5 or report Continue',()=>{
  const make=o=>passageCheckpoint(true,false,false,false,null,false,false,
    {restoreDungeon:true,liveCell:true,...o});
  assert.throws(()=>make({fromHall:true}),/live cell/);
  assert.throws(()=>make({fromCavern:true}),/live cell/);
  for(const [options,mq] of [[{fromHall:true,cavern:{duration:4500,record:{}}},52],
      [{fromHall:true,cavern:{duration:4500,record:{}}},72],[{fromCavern:true,sneak:{duration:1100}},76],
      [{fromSubterrane:true,detour:{duration:3900,record:{}}},82],
      [{fromCavern:true,fromTripwire:true,detour:{duration:2250,record:{}}},82]]) {
    const cp=make(options),end=cp.begin(0);
    for(const n of [0,4,6,end]) cp.present({receiveInput:assert.fail},n,{cg:30,mq,menus:[1004]});
    cp.summary(end);
    assert.equal(cp.record.resumed,false);
    cp.record.frames[0].mq=10;
    assert.throws(()=>cp.summary(end),/checkpoint/);
  }
});

test('live chest sampling leaves the quicksave key to the original checkpoint route',async()=>{
  const {fireWalk}=await import('../../tools/fire_input.mjs');
  const path=[11,225,226,59,227,62,65,68,69,70,71,72,73,74,79].map(id=>[id,0,0,0]);
  const live=fireWalk(path,true,false,true);
  assert.equal(live.duration,2250);
  assert.deepEqual(live.record.chest.samples,[]);
  assert.equal(fireWalk(path,true,true).record.chest.samples,undefined);
  assert.equal(fireWalk(path,true).duration,2100);
  assert.throws(()=>fireWalk(path,false,false,true),/log descent/);
});
