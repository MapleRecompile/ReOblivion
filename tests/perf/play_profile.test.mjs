import test from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {runInNewContext} from 'node:vm';

// Drive the actual Worker entry through profile creation. Stop at the game
// loop so the check never opens a browser, save database or game image.
const code=await readFile(new URL('../../web/play-worker.mjs',import.meta.url),'utf8');
const begin=code.indexOf('const status='),end=code.indexOf('async function loop(');
assert.ok(begin>=0 && begin<end);
const entry=code.slice(begin,end)+'\nrun';
const stored=new Uint8Array([65]),saves={};
async function launch(config) {
  const messages=[],closed=[],writes=[];
  let profile;
  const run=runInNewContext(entry,{
    fetch:async path=>{
      assert.equal(path,'/profile');
      return {json:()=>config};
    },
    postMessage:message=>messages.push(message),
    assets:()=>({loadEngine:async()=>({instance:{exports:{}}}),close:()=>closed.push('source')}),
    testPlugin:()=>({name:'local',layer:{}}),
    mountReadOnly:()=>({}),
    previewPlugins:async()=>({ordered:[]}),
    playMetrics:()=>({}),performance,
    openSaveStore:async()=>({saves,close:()=>closed.push('saves')}),
    openProfile:async()=>({existingIni:stored,saveIni:bytes=>writes.push(bytes),close:()=>closed.push('profile')}),
    loop:async (canvas,graphics,device,w,layout,imports,p)=>{profile=p;}
  });
  await run({}, {}, {});
  assert.deepEqual(closed,['profile','saves','source']);
  assert.equal(profile.existingIni,stored);
  assert.equal(profile.saves,saves);
  await profile.saveIni(stored);
  assert.deepEqual(writes,[stored]);
  return {profile,lights:messages.filter(m=>m.reducedLighting),paths:messages.filter(m=>m.backgroundPathing),badges:messages.filter(m=>m.reducedGraphics)};
}

test('Worker startup scopes the graphics selection to the personal profile and badge',async()=>{
  for (const [config,reduced,short] of [
    [{},false,false],
    [{shortDistance:true},false,false],
    [{reducedGraphics:'1',shortDistance:true},false,false],
    [{reducedGraphics:true},true,false],
    [{reducedGraphics:true,shortDistance:1},true,false],
    [{reducedGraphics:true,shortDistance:true},true,true]
  ]) {
    const {profile,badges}=await launch(config);
    assert.equal(profile.reducedGraphics,reduced);
    assert.equal(profile.shortDistance,short);
    assert.equal(badges.length,Number(reduced));
    if (reduced) assert.equal(badges[0].shortDistance,short);
  }
});

test('Worker only announces background pathing when explicitly enabled',async()=>{
  for(const backgroundPathing of [undefined,0,'true',false,true]) {
    const {profile,paths,badges}=await launch({backgroundPathing});
    assert.equal(profile.backgroundPathing,backgroundPathing===true);
    assert.equal(paths.length,Number(backgroundPathing===true));
    assert.equal(badges.length,0);
  }
});

test('lighting is independent of the distance preset and announces only an explicit opt-in',async()=>{
  for(const reducedLighting of [undefined,0,1,'true',false,true]) {
    const {profile,lights,badges}=await launch({reducedLighting});
    assert.equal(profile.reducedLighting,reducedLighting===true);
    assert.equal(lights.length,Number(reducedLighting===true));
    assert.equal(badges.length,0);
  }
});

test('the next player turn runs behind queued input even when boosted yields exist',async()=>{
  const tasks=[],seen=[];
  const scheduler={
    yield(){throw Error('boosted continuation can starve input');},
    postTask(fn,options){
      assert.equal(options.priority,'user-visible');
      return new Promise(resolve=>tasks.push(()=>resolve(fn())));
    }
  };
  const next=runInNewContext(code.slice(begin,end)+'\nyieldTask',{scheduler});
  for (const type of ['mousemove','mousedown','mouseup','keyup','blur']) {
    tasks.push(()=>seen.push(type));
    const pending=next().then(()=>seen.push('frame'));
    assert.equal(tasks.length,2);
    while(tasks.length) tasks.shift()();
    await pending;
    assert.deepEqual(seen.splice(0),[type,'frame']);
  }
});

test('the player still yields a task without postTask',async()=>{
  for(const scheduler of [undefined,{yield(){throw Error('boosted continuation');}}]) {
    let resume;
    const next=runInNewContext(code.slice(begin,end)+'\nyieldTask',{
      scheduler,setTimeout(fn,ms){assert.equal(ms,0);resume=fn;}
    });
    const pending=next();
    assert.equal(typeof resume,'function');
    resume();
    await pending;
  }
});
