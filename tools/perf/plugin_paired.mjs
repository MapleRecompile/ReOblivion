// Run the unchanged forward ESP probe, selecting one dispatcher for each
// group of ten bubble-sort passes. No guest register or memory writes.
import {registerHooks} from 'node:module';
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';
import assert from 'node:assert/strict';

const [build,order]=process.argv.slice(2);
const single=order==='single';
assert.ok(build && (single || ['ABBA','BAAB'].includes(order)));
const probe=new URL('../mod_plugin_probe.mjs',import.meta.url);
const inputs=new URL('../mod_probe_inputs.mjs',import.meta.url);
const rawURL=pathToFileURL(resolve(build,'oblivion.wasm'));
const sha=JSON.parse(await readFile(resolve(build,'objects.json'))).wasm.sha256;
const samples=[],passes=10,calls=passes*2871*6,count=244;
let run,core,next=0,start,initial,first;
function pair(w) {
  core=w;
  run=w.run;
  assert.equal(typeof w.run_prefix,'function');
  return {...w,run(n){return run(n)}};
}
function turn(polls,rt,get) {
  const bp=rt.registers[5];
  if (!next) {
    if (core.pc()!==0x968040 || bp<65536 || bp>rt.guest.length-40 || get(bp+4)!==0x52402a)
      return;
    first=polls;
    initial=get(bp+36);
    assert.ok(initial>=passes*count);
  } else {
    samples.push(Math.round((performance.now()-start)*1000));
    assert.equal(polls,next);
    assert.equal(core.pc(),0x968040);
    assert.equal(get(bp+4),0x52402a);
    assert.equal(get(bp+36),initial-passes*samples.length);
  }
  if (samples.length===count) {
    run=core.run;
    next=Infinity;
    return;
  }
  next=polls+calls;
  run=order[samples.length%4]==='A'?core.run_prefix:core.run;
  start=performance.now();
}
function replace(src,from,to) {
  assert.equal(src.split(from).length,2,'probe source changed: '+from);
  return src.replace(from,to);
}
const hook=registerHooks({load(url,context,nextLoad) {
  const result=nextLoad(url,context);
  if (![probe.href,inputs.href].includes(url)) return result;
  let src=Buffer.from(result.source).toString();
  if (url===inputs.href) {
    src=replace(src,"new URL('build/post/oblivion.wasm',root)","new URL("+JSON.stringify(rawURL.href)+")");
    src=replace(src,"(await json('build/post/objects')).wasm.sha256",JSON.stringify(sha));
  } else {
    if (!single) {
      src=replace(src,'createRuntime(w,{layout,imports','createRuntime(trial.pair(w),{layout,imports');
      const marker='const r=rt.poll(65536);';
      src=replace(src,marker,marker+' if (polls>=4000000 && polls>=trial.next) trial.turn(polls,rt,get);');
    }
    src=replace(src,'const modes=process.argv.slice(2);',"const modes=['forward'];");
    src=replace(src,'console.log(JSON.stringify({game,wasmSha256,probe:', 'trial.done({game,wasmSha256,probe:');
    src=replace(src,'results},null,2));','results});');
    src='const trial=globalThis.pluginPair;\n'+src;
  }
  return {...result,source:src};
}});
let result;
globalThis.pluginPair={pair,turn,get next(){return next;},done(batch){result=batch;}};
try {
  await import(probe);
} finally {
  hook.deregister();
  delete globalThis.pluginPair;
}
assert.equal(result.wasmSha256,sha);
assert.equal(result.results[0].loadedGlobals,68);
assert.equal(samples.length,single?0:count);
console.log(JSON.stringify(single?result:{order,passes,calls,first,initial,elapsedUs:samples,...result}));
