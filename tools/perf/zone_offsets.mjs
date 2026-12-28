// Exercise faults and wraparound in a private paired zone build, never a live instance.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createHash} from 'node:crypto';

const [dir,source]=process.argv.slice(2);
const bytes=await readFile(join(dir,'oblivion.wasm'));
const hash=createHash('sha256').update(bytes).digest('hex');
assert.equal(hash,JSON.parse(await readFile(join(dir,'objects.json'))).wasm.sha256);
const {instance:{exports:w}}=await WebAssembly.instantiate(bytes,{});
w.initialize_sections();
w.bind_imports();
const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
const src=await readFile(join(source,'regions.cpp'),'utf8');
const ret=/void hot_([a-f0-9]{8})\(X86 \*RECOMP_CTX c\) \{\n    c->eip = rd32\(c->r\[4\]\); c->r\[4\] \+= 4u; recomp_return\(c\); return;/g;
const pcs=[...src.matchAll(ret)].map(m=>parseInt(m[1],16));
assert.ok(pcs.length);
const end=w.memory.buffer.byteLength-w.guest();
function execute(fn,pc,sp,setup=()=>{}) {
  w.enter(pc);
  regs[4]=sp;
  setup();
  let code;
  try { code=fn(1); }
  catch(e){
    assert.ok(e instanceof WebAssembly.RuntimeError);
    assert.match(e.message,/out of bounds|unreachable/i);
    code=e.message;
  }
  return [code,w.pc(),w.last(),w.stop_reason(),cpu.slice()];
}
let reads=0;
for (const pc of pcs) {
  for(const p of [0,0xffff,0x9000000,w.capacity()-4,w.capacity(),end-4,end-3,end,-w.guest()-1,-w.guest(),-4,-1]) {
    const ref=execute(w.run,pc,p);
    assert.deepEqual(execute(w.run_prefix,pc,p),ref);
    reads++;
  }
}

// llvm-objdump of recomp_store_hooks in this exact test binary places
// g_watch_base/len, g_dirty_count and g_dirty at arena end + 0/4/8/16.
let stores=0;
if (hash==='553b5acd19e65d7f59d1e8e0ef92db549158ae69fae707b90d34d26522988910' ||
    hash==='730255c1f21b4b1df52ff0ee82b23870779c426e59ecb4ad2f823cd7b90738bc') {
  if(hash==='730255c1f21b4b1df52ff0ee82b23870779c426e59ecb4ad2f823cd7b90738bc') assert.equal(w.guest()+w.capacity(),1080994624);
  const control=new Uint32Array(w.memory.buffer,w.guest()+w.capacity(),8);
  const sp=0x9000000;
  const target=new Uint32Array(w.memory.buffer,w.guest()+sp+4,1);
  function store(fn,watch,dirty) {
    control.fill(0);
    const out=execute(fn,0x401010,sp,()=>{
      regs[1]=0x12345678;
      target[0]=0;
      control.set([sp+5,watch,dirty,0,sp,16,0xffffffff,0]);
    });
    assert.equal(target[0],0x12345678);
    if (watch) assert.match(out[0],/unreachable/);
    else {
      assert.equal(out[0],0);
      if (dirty) assert.deepEqual(Array.from(control.slice(6)),[sp+4,sp+8]);
    }
    return [out,control.slice()];
  }
  for (const watch of [0,1]) for (const dirty of [0,1]) {
    assert.deepEqual(store(w.run_prefix,watch,dirty),store(w.run,watch,dirty));
    stores++;
  }
}
console.log({hash,reads,stores});
