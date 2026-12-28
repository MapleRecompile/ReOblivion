// Capture which TLS path is actually used during a bounded dual-ESP load.
// Node's loader instruments this process only. Original files and guest
// memory are not changed. Run from the repository root.
import {registerHooks} from 'node:module';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';

const probe=new URL('../mod_plugin_probe.mjs',import.meta.url);
const startup=new URL('../../web/host/startup.mjs',import.meta.url);
const locals=new URL('../../web/host/locals.mjs',import.meta.url);
const names=['GetLastError','TlsGetValue','SetLastError'];
const counts={GetLastError:0,TlsGetValue:0,SetLastError:0,hits:0,misses:0};
const samples=[];
let previous=0;
function sample(polls,w,rt,get) {
  if (polls<previous+1000000 || w.pc()!==0x968040) return;
  const bp=rt.registers[5];
  if (bp<65536 || bp>rt.guest.length-40 || get(bp+4)!==0x52402a) return;
  const first=get(bp);
  const nodes=new Set();
  for (let p=first;p;p=get(p+4)) {
    assert.ok(!nodes.has(p) && nodes.size<100000 && p>=65536 && p<=rt.guest.length-8);
    nodes.add(p);
  }
  assert.ok(nodes.has(rt.registers[6]));
  const {calls,threads}=rt.stats();
  const committed=Object.fromEntries(names.map(n=>[n,calls['kernel32.dll!'+n]]));
  for (const name of names) assert.equal(counts[name],committed[name]);
  samples.push({polls,nodes:nodes.size,remaining:get(bp+36),committed,
    tebHits:counts.hits,tebMisses:counts.misses,switches:threads.switches});
  previous=polls;
}
function replace(source,from,to) {
  assert.equal(source.split(from).length,2,'probe source changed: '+from);
  return source.replace(from,to);
}
function load(url,context,next) {
  const result=next(url,context);
  if (![probe.href,startup.href,locals.href].includes(url)) return result;
  let src=Buffer.from(result.source).toString();
  if (url===probe.href) {
    const start=src.indexOf('  while (polls<120000000');
    const end=src.indexOf('  assert.deepEqual(controls,',start);
    assert.ok(start>0 && end>start);
    const loop=replace(src.slice(start,end),'120000000','12000000');
    src=src.slice(0,start)+replace(loop,'const r=rt.poll(65536);',
      'const r=rt.poll(65536); if (polls>=1000000) sample(polls,w,rt,get);')+
      '  return {wasmSha256,polls};\n}\nconst locate=false; export const state=await run("forward",1);';
  } else if (url===startup.href) {
    const call='const eax=scalar(thread,arg);';
    src=replace(src,call,call+' if (binding.selector==="GetLastError" || binding.selector==="TlsGetValue" || binding.selector==="SetLastError") counts[binding.selector]++;');
  } else {
    src=replace(src,'if (thread===recent && recent) return address;',
      'if (thread===recent && recent) { counts.hits++; return address; } counts.misses++;');
  }
  return {...result,source:'const {sample,counts}=globalThis.zoneTLSProbe;\n'+src};
}

if (process.argv[1]===fileURLToPath(import.meta.url)) {
  globalThis.zoneTLSProbe={sample,counts};
  const hook=registerHooks({load});
  try {
    const {state}=await import(probe);
    assert.ok(samples.length>=2);
    console.log(JSON.stringify({...state,samples},null,2));
  } finally {
    hook.deregister();
    delete globalThis.zoneTLSProbe;
  }
}
