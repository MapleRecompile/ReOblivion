// Compare two independent instances of the release engine. Use only bounded
// inputs here. The general REP instructions can consume an arbitrary ECX.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {guarded,measure} from '../tools/perf/arena_entries.mjs';
import {probe} from '../tools/perf/spike_entries.mjs';
import {load} from '../tools/perf/trial_wasm.mjs';
import {prisonQueries} from '../web/host/prison_queries.mjs';
import {scanVoice} from '../web/host/prison_voice.mjs';

const dir=process.argv[2]??'build/release';
// Optionally compare against the previous release before enabling new compiler flags.
const {w:a}=await load(process.argv[3]??dir),{w:b}=await load(dir);
assert.equal(typeof b.run_scene,'function');
const source='generated/release/engine/';
const plan=JSON.parse(readFileSync('tools/perf/opening_routes.json'));
for (const name of ['market','actor','physics']) {
  const extra=JSON.parse(readFileSync(`tools/perf/${name}_routes.json`));
  const groups=new Map(plan.map(([heads,rows])=>[rows[0][0],heads]));
  for (const [first,...entries] of extra.entries) groups.get(first).push(...entries);
  plan.push(...extra.groups);
}
const map=JSON.parse(readFileSync(source+'source-map.json'));
const bounded=new Set();
let file,lines;
const key=pc=>'0x'+(pc-0x400000).toString(16).toUpperCase().padStart(8,'0');
for (const pc of plan.flatMap(([,rows])=>rows.map(([p])=>p)).sort((a,b)=>a-b)) {
  const {unit,line}=map[key(pc)];
  if (unit!==file) {
    file=unit;
    lines=readFileSync(source+unit,'utf8').split('\n');
  }
  const end=lines.indexOf('}',line);
  assert.ok(end>line);
  if (!/\brep(?:e|ne|z|nz)?(?:_|\b)/i.test(lines.slice(line-1,end).join('\n'))) bounded.add(pc);
}

function instance(w,run,n) {
  const step=probe(w,run);
  const prefix=new Uint8Array(w.memory.buffer,w.guest()-64,64+4096);
  return guarded(prefix,(pc,k)=>step(pc,k,n));
}
const entries=plan.flatMap(([pcs])=>pcs).filter(pc=>bounded.has(pc)).sort((a,b)=>a-b);
const direct=entries.filter(pc=>{
  const row=map[key(pc)];
  return ['branch','jump','fallthrough'].includes(row.exit) && row.targets.length &&
    row.targets.every(rva=>bounded.has(Number(rva)+0x400000));
});
for (const [n,pcs] of [[1,entries],[2,direct]]) {
  assert.equal(pcs.length,n===1?9153:3762);
  const result=measure(pcs,instance(a,a.run,n),instance(b,b.run_scene,n));
  console.log({budget:n,entries:result.entries,inputs:result.entries*8,mismatches:result.errors.length});
  assert.deepEqual(result.errors,[]);
}

// Exercise the backward edge at 0x4e9234. Give both dispatchers the same
// string, then cut the loop at every budget and follow its side exit.
function scan(w,run,n) {
  const base=0x9000000,sp=base+512;
  w.enter(0x4e91f0);
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const registers=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  const bytes=new Uint8Array(cpu.buffer,w.guest()+base,1024);
  const words=new Uint32Array(cpu.buffer,bytes.byteOffset,256);
  bytes.fill(0);
  registers[4]=sp;
  words[129]=base;
  words[131]=base+4;
  words[0]=base+32;
  bytes.fill(32,32,96);
  const status=run(n);
  return {status,pc:w.pc(),last:w.last(),cpu,bytes};
}
for (let n=0;n<=194;n++) {
  const expected=scan(a,a.run,n);
  assert.deepEqual(scan(b,b.run_scene,n),expected);
  if (n===194) assert.equal(expected.last,0x4e9234);
}
for (const pc of [0,0x1666ec0,0x400160,0x20000,0xc00190,0xce0000,0xffffffff]) {
  a.enter(pc);
  b.enter(pc);
  assert.equal(b.run_scene(65536),a.run(65536));
  assert.equal(b.pc(),a.pc());
  assert.equal(b.last(),a.last());
}

// Walk a synthetic three-level table through the decoder's common
// call/return edge. Cut the budget on either side of the byte refill.
function readBits(w,run,n) {
  const base=0x9000000;
  w.enter(0x69a283);
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const r=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  const bytes=new Uint8Array(cpu.buffer,w.guest()+base,1024);
  const words=new Uint32Array(cpu.buffer,bytes.byteOffset,256);
  bytes.fill(0);
  r[0]=base;
  r[4]=base+512;
  r[6]=0;
  r[7]=base+64;
  words[0]=0x01010101;
  words[1]=0x11000101;
  words[(64+32)/4]=base;
  words[132]=8;
  words[136]=base+96;
  words[137]=base+100;
  words[140]=base+128;
  words[35]=base+256;
  words[36]=1;
  words[37]=base+320;
  words[64]=1;
  words[65]=64;
  for (let i=1;i<=8;i++) words[80+i]=1<<(i-1);
  const status=run(n);
  return {status,pc:w.pc(),last:w.last(),cpu,bytes};
}
for (let n=0;n<=32;n++) {
  const expected=readBits(a,a.run,n);
  assert.deepEqual(readBits(b,b.run_scene,n),expected);
  if (n===32) assert.equal(expected.bytes[132],3);
}

// Stop at every early budget boundary, including exits between the two
// byte comparisons. Compare the complete CPU at the guest's loop exit.
function voiceSize(w,run,cut,fast) {
  const reader=0x9000000,source=reader+32,sp=reader+512;
  w.enter(0x69a777);
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const r=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  const guest=new Uint8Array(cpu.buffer,w.guest(),reader+1024);
  const bytes=guest.subarray(reader);
  const words=new Uint32Array(cpu.buffer,bytes.byteOffset,256);
  bytes.fill(0);
  r.set([0,source,251,0,sp,0,63,reader]);
  words.set([0,0,source,64]);
  words.set([0,reader,0x69b4c3,1],128);
  for (const i of [0,4,7,10,19,25,62]) bytes.set([255,251],32+i);
  bytes[38]=255;
  if (cut) assert.equal(run(cut),0);
  if (fast) scanVoice(r,guest);
  for (let i=0;i<160 && w.pc()!==0x69a78e;i++) assert.equal(run(1),0);
  assert.equal(w.pc(),0x69a78e);
  assert.equal(words[0],7);
  return {cpu,bytes,last:w.last()};
}
for (let cut=0;cut<=96;cut++)
  assert.deepEqual(voiceSize(b,b.run_scene,cut,true),voiceSize(a,a.run,cut,false));

// Cut each batch at every block boundary, including a mid-loop side exit.
// Compare physical x87 slots as well as live registers and guest memory.
function exercise(w,run,pc,n,k) {
  const base=0x9000000,src=base+512;
  w.enter(pc);
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const r=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  const bytes=new Uint8Array(cpu.buffer,w.guest()+base,8192);
  const u=new Uint32Array(cpu.buffer,bytes.byteOffset,2048);
  const f=new Float32Array(cpu.buffer,bytes.byteOffset,2048);
  bytes.fill(0);
  r[4]=base;
  switch (pc) {
    case 0x82deb0:
    case 0x7a4c50:
      r[1]=src;
      r[4]=base+3072;
      u.set([base+1536,base+1024,base+1152,base+1280,base+1408],769);
      for (let i=128;i<400;i++) f[i]=(i-200)/17;
      // Mixed NaN payloads, signed zeros, extreme coordinates and an
      // input overwritten by the prologue must match ordinary dispatch.
      if (k===3) f[288]=f[320]=2**100;
      if (k===4) u[pc===0x82deb0?770:771]=base+3040;
      if (k===5) for (let i=256;i<400;i++) f[i]=(i%7-3)*2**18;
      if (k===1 || k===2) for (let i=256;i<400;i+=4)
        u.set(k===1?[0x7fc01234,0xff800000,0x7f800000,0x80000000]:
          [0x7f805678,0xffc04321,0,0x80000001],i);
      break;
    case 0x8065b4:
      r[0]=k===1?src:base+2048;
      r[1]=base+1024;
      r[2]=src;
      r[6]=12;
      for (let i=0;i<12;i++) {
        u[128+i]=i*16;
        u.set([16,0x80000000,0x7fc01234,i],260+i*4);
      }
      break;
    case 0x4c1220:
      r[1]=src;
      bytes[512+36]=k;
      u[148]=42;
      break;
    case 0x614080:
      u[1]=k?13:20;
      break;
    case 0x564c40:
      r[2]=0;
      r[6]=src+8;
      f[3]=1;
      if (k) f[128+11*7]=k===1?1:NaN;
      break;
    case 0x4755c4:
      r[3]=0xabcdef01;
      r[4]=base+3072+8*(k&1);
      r[6]=src;
      u[128]=base+1024;
      u[130]=k===2?0:8;
      u[140]=k===3?0:base+1280;
      u[256+21]=k===4?0x775f20:0x7527b0;
      break;
    case 0x6e3ff0:
      r[0]=0x7fffffff;
      r[2]=0xabcdef80;
      r[6]=src;
      for (let i=1;i<32;i++) bytes[512+i]=(i*73)&255;
      break;
    case 0x7caac8:
    case 0x7cab26: {
      const back=pc===0x7cab26;
      r[0]=back?src+124:src;
      r[1]=0x19;
      r[3]=back?src:src+128;
      r[6]=k===2?src:base+1024;
      r[7]=42;
      for (let i=0;i<32;i++) u[128+i]=((i*3)<<16)|(back?43:42);
      if (k===1) u[back?144:143]=back?42:43;
      break;
    }
    case 0x712680:
      r[1]=7;
      r[5]=0;
      r[7]=src;
      u[131]=3;
      u[133]=base+1024;
      f[8]=1.25;
      for (let i=0;i<3;i++) {
        u[258+4*i]=base+1536+i*64;
        bytes[1036+16*i]=i;
        bytes[1550+64*i]=7;
        bytes[1551+64*i]=i;
      }
      if (k===2) u[262]=0; // second channel absent after a successful match
      if (k===3) u[266]=0;
      if (k===1) {
        bytes[1550]=0;
        u[389]=base+2048;
      }
      break;
    case 0x648430:
      r[1]=src;
      r[4]=base+3072;
      u[769]=k;
      break;
    case 0x7ce0a0:
      r[0]=src;
      r[6]=k===1?base+80:k===2?src+4:base+1024;
      for (let i=0;i<48;i++) u[128+i]=((i*7%128)<<16)|i;
      u[20]=47;
      break;
    case 0x666fc5:
    case 0x667256:
      r[0]=src;
      r[1]=0xfffffffe;
      u[7]=42;
      for (let i=0;i<16;i++) u.set([src+12*i+8,i===15?0:src+12*i+12,i+40],128+3*i);
      if (k) u[131]=0;
      if (k===2) u[7]=0;
      break;
    case 0x66720c: {
      // Call the group predicate from its real caller. Different first
      // and final actors expose stale register and stack snapshots.
      const count=k===2?1:k===3?27:2;
      r.set([0,0x1234,0x5678,0xabcdef01,base+4096,base+16,base+24,base+16]);
      u[4]=base+32;
      u[8]=src;
      for (let i=0;i<count;i++) {
        u.set([base+256+4*i,i+1===count?0:src+8*i+8],128+2*i);
        u[64+i]=i?base+1024:base+768;
      }
      if (k===4) u[131]=src; // cycle
      if (k===5) u[130]=0;   // empty tail
      for (const i of [192,256]) {
        u[i]=base+1536;
        u[i+2]=i===192?0:0x12005004;
        u[i+22]=base+1280;
      }
      u[320]=base+1536;
      u[322]=base+2560;
      u[648]=k===1?13:k===6?9:12;
      u[384+0x180/4]=0x638c60;
      u[384+0x198/4]=0x5d8470;
      u[384+0x334/4]=0x5d43d0;
      u[384+0x380/4]=0x818730;
      if (k===7) u[320+48]=base+2560;
      if (k===9 || k===11) u[131]=src+16; // end sentinel
      if (k===10 || k===11) {
        u[256+22]=base+3200;
        u[800]=base+1536;
        u[800+48]=base+2560;
      }
      if (k===8) { u[322]=base+4048; u[1020]=12; } // stack alias
      break;
    }
    case 0x666ec0: {
      // One actor with a process object and two virtual calls. Exercise
      // a full traversal and the early non-default state return.
      const actor=base+768,process=base+1024,table=base+1536;
      r[3]=0;
      r[4]=base+3072;
      r[7]=src;
      u[128]=base+640;
      u[160]=actor;
      u[192]=table;
      u[192+22]=process;
      u[192+44]=k===1?2:0x12340008;
      u[194]=0x12005004;
      if (k>=2) {
        for (let i=0;i<7;i++) u.set([base+640,i===6?0:src+8*i+8],128+i*2);
        if (k===3) u[134]=0;
        if (k===4) u[256+48]=base+1280;
        if (k===5) u[258]=base+3056;
        if (k===6) u[129]=src;
      }
      u[256]=table;
      if (k!==5) u[258]=base+1280;
      u[384+0x180/4]=0x638c60;
      u[384+0x198/4]=0x5d8470;
      break;
    }
    case 0x7584a0:
      r[1]=src;
      r[4]=base+3072;
      u[132]=k?0:8;
      u[152]=base+1024;
      u[770]=2;
      f[258]=0.25;
      break;
    case 0x7cb1a0:
      r[3]=0;
      r[6]=base+1024;
      u[26]=u[27]=u[28]=src;
      u[45]=u[46]=u[47]=4;
      bytes[47]=16;
      for (let i=0;i<16;i++) u[128+i]=((i+1)<<16)|3;
      if (k===1) bytes[1027]=0x60; // threshold reached on the third mask
      if (k===2) r[6]=src; // endpoint storage doubles as the mask table
      if (k===3) u[131]+=1;
      break;
    case 0x7ac310:
      r[2]=0;
      r[3]=src;
      r[5]=base+1024;
      u[263]=base+1280;
      u[274]=3;
      u[279]=base+1536;
      f[139]=10;
      f[9]=1;
      f[320]=1;
      break;
    case 0x759831:
    case 0x7eb7a0: {
      const xmm=new Float32Array(cpu.buffer,cpu.byteOffset+224,32);
      for (let i=0;i<xmm.length;i++) xmm[i]=(i-17)/13;
      for (let i=128;i<140;i++) f[i]=(i-130)/7;
      if (k===1) {
        xmm[0]=Infinity;
        xmm[1]=-Infinity;
        u.set([0x80000000,0,0x7fc01234,0x7f800000],128);
      }
      if (k===2) {
        xmm[4]=Infinity;
        xmm[16]=Infinity;
        f[128]=0;
      }
      r[0]=src;
      // Alias the next input and exercise overflow and auxiliary
      // borrow boundaries of the final ADD and DEC.
      r[1]=r[6]=k===3?16:512;
      r[2]=r[7]=k===4?0x80000000:k===5?0x10:3;
      break;
    }
    case 0x7a59e0:
    case 0x716f30:
    case 0x749d40:
      r[1]=src;
      r[4]=base+3072;
      u.set([base+1536,base+1024,base+1152,base+1280,base+1408],769);
      for (let i=128;i<400;i++) f[i]=(i-200)/17;
      if (k) u.set([0x7fc01234,0xff800000,0x7f800000,0x80000000],256);
      break;
    case 0x691e70:
      r[3]=k===1?src+1:base+1024;
      r[5]=0;
      u[29]=src;
      u[30]=src+(k===2?27:64);
      u[9]=49;
      for (let i=0;i<64;i++) bytes[512+i]=i+1;
      break;
    case 0x4024a0:
      r[0]=src;
      r[3]=0;
      r[6]=base;
      u[67]=48;
      if (k) u[142]=0xffff;
      break;
    case 0x744c16:
      r[0]=(k===1?src:base+1024)+20;
      r[1]=src+32;
      r[2]=4;
      r[6]=src+20-r[0];
      cpu[208]=k&7;
      if (k>=8) cpu[213]=k===8?0:3;
      cpu[213]=(cpu[213]&~12)|((k&3)<<2); // x87 rounding control
      f[9]=k===2?-0:0.375;
      for (let i=128;i<320;i++) f[i]=(i-190)/13;
      if (k===3) u[131]=0x7fc01234;
      if (k===4) u[130]=0x7f800001;
      if (k===5) r[6]+=32;
      if (k===6) u[9]=0x7f800000;
      if (k===7) r[0]=base+20;
      if (k===12) u[143]=0x7fc03124;
      if (k===16) {
        r[0]=src+68;
        r[6]=src+20-r[0];
      }
      if (k===20) f[9]=1.125;
      if (k===24) {
        cpu[213]=0;
        f[9]=0.7;
        u[145]=0x7fc08765;
      }
      if (k===28) f[9]=-0;
      break;
    case 0x713c37:
      r[0]=0x10000;
      r[1]=48;
      r[2]=src;
      r[6]=42;
      if (k) u[156]=42;
      break;
    case 0x626601:
      r[0]=0;
      r[1]=src;
      r[6]=42;
      for (let i=0;i<24;i++) u.set([src+i*12+8,i===23?0:src+i*12+12,k&&i===14?42:1],128+i*3);
      break;
    case 0x7c98f0:
      r[0]=src+48*4;
      r[1]=33;
      for (let i=1;i<=48;i++) u[128+i]=i+32;
      if (k) u[148]=32;
      break;
  }
  const status=run(n);
  return {status,pc:w.pc(),last:w.last(),cpu,bytes};
}
for (const [pc,limits] of [
  [0x82deb0,Array(6).fill(1)], [0x7a4c50,Array(6).fill(1)],
  [0x8065b4,[12,12]], [0x4c1220,[3,2]], [0x614080,[3,2]],
  [0x4755c4,[6,6,5,4,2]], [0x6e3ff0,[32]],
  [0x7caac8,[16,7,11]], [0x7cab26,[16,7,11]],
  [0x564c40,[400,23,23]], [0x712680,[27,7,20,20]], [0x648430,Array.from({length:57},(_,slot)=>slot===6?7:4)],
  [0x7ce0a0,[47,5,5]], [0x666fc5,[48,47]], [0x667256,[8,4,4]],
  [0x66720c,[78,79,48,828,200,48,78,78,78,81,77,80]],
  [0x666ec0,[27,19,189,83,120,27,108]], [0x7584a0,[6,6]], [0x7cb1a0,[49,12,7,13]], [0x7ac310,[15]],
  [0x759831,[3,3,3,3,3,3]], [0x7eb7a0,[3,3,3,3,3,3]],
  [0x7a59e0,[1,1]], [0x716f30,[1,1]], [0x749d40,[1,1]],
  [0x691e70,[98,98,55]], [0x4024a0,[96,57]], [0x744c16,Array(29).fill(4)],
  [0x713c37,[96,57]], [0x626601,[96,59]], [0x7c98f0,[48,28]]
]) {
  for (const [k,end] of limits.entries()) for (let n=0;n<=end;n++) {
    const expected=exercise(a,a.run,pc,n,k);
    if (n===end) {
      if (pc===0x66720c && [0,1,3,9,10,11].includes(k)) assert.equal(expected.last,0x666fe3);
      const exits=new Map([[0x666ec0,k?0x5d8488:0x666fa9],[0x7cb1a0,0x7cb254],
        [0x7584a0,0x7584b5],[0x7ac310,0x7ac463],[0x759831,0x759831],[0x7eb7a0,0x7eb7a0]]);
      if (exits.has(pc) && !(pc===0x666ec0 && k>=2) && !(pc===0x7cb1a0 && k)) assert.equal(expected.last,exits.get(pc),pc.toString(16));
    }
    assert.deepEqual(exercise(b,b.run_scene,pc,n,k),expected,`${pc.toString(16)} seed ${k} budget ${n}`);
  }
}

// Compare the active-scene SIMD hook with the JS query. Rejections must
// not commit a partial winner, even if only the final lane is nonfinite.
function support(w,fast,count,k) {
  const base=0x9000000,shape=base+64,dir=base+128,out=base+160,vertices=base+256;
  w.enter(0x400180);
  const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
  const mem=new Uint32Array(cpu.buffer,w.guest(),(base+8192)/4);
  const f=new Float32Array(cpu.buffer,w.guest(),mem.length);
  const get=p=>mem[p/4],valid=(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength;
  const data=mem.subarray(base/4);
  data.fill(0);
  cpu[1]=shape;
  cpu[4]=base;
  mem.set([0x831efd,dir,out],base/4);
  mem[shape/4]=k%2?0xa4850c:0xa4f134;
  mem.set([vertices,count],shape/4+12);
  f.set([1,1,1],dir/4);
  for (let i=0;i<count*12;i++) f[vertices/4+i]=k===0?1:((17*i+11*k)%89-44)/7;
  if (k===1) f[vertices/4+count*12-1]=NaN;
  if (k===2) f[vertices/4]=Infinity;
  if (k===3) f.set([1,16777216,1,3,1,1,1,0,1,-16777216,1,0],vertices/4);
  const ok=fast?!!w.scene_support():prisonQueries({mem,get,valid}).support(cpu);
  return {ok,cpu,data};
}
for (const n of [1,2,7,128,129]) for (let k=0;k<8;k++)
  assert.deepEqual(support(b,true,n,k),support(a,false,n,k));

// Compare the Wasm partition and controller arithmetic against the host
// paths, including the intermediate stores and camera-relative translation.
{
  const {compose}=await import('../web/host/prison_bounds.mjs');
  const f=new Float32Array(b.memory.buffer,b.guest(),0x10000000/4);
  const u=new Uint32Array(f.buffer,f.byteOffset,f.length);
  const map=new Uint16Array(f.buffer,f.byteOffset+0x9000000,18);
  const records=0x9001000,bones=0x9002000;
  const matrix=new Float32Array(13),expected=new Float32Array(216);
  let seed=19;
  const random=()=>((seed=Math.imul(1664525,seed)+1013904223>>>0)/2**31-1);
  for (let n=0;n<128;n++) {
    for (let j=0;j<3;j++) f[0xae8004/4+j]=random()*10000;
    for (let i=0;i<18;i++) {
      const index=map[i]=(i*7+n)%36;
      const bone=u[bones/4+index]=0x9004000+512*index;
      const a=bone/4+83,k=records/4+19*index;
      for (let j=0;j<13;j++) {
        f[a+j]=random()*4;
        f[k+j]=random()*4;
      }
      compose(f,a,f,k,matrix,0);
      for (let j=0;j<3;j++) {
        for (let l=0;l<3;l++) expected[12*i+4*j+l]=matrix[3*j+l]*matrix[12];
        expected[12*i+4*j+3]=matrix[9+j]-f[0xae8004/4+j];
      }
    }
    const ptr=b.scene_palette(bones,records,0x9000000,36,18);
    assert.ok(ptr);
    assert.deepEqual(new Float32Array(f.buffer,ptr,216),expected);
  }
  map[17]=36;
  assert.equal(b.scene_palette(bones,records,0x9000000,36,18),0);
}

// Replay the same controller against both the host and Wasm. Compare
// timestamps, caller temporaries, normalized rotation and register state.
{
  const {prisonAnimation}=await import('../web/host/prison_animation.mjs');
  const mem=new Uint32Array(b.memory.buffer,b.guest(),0xc00000/4);
  const f=new Float32Array(mem.buffer,mem.byteOffset,mem.length);
  const get=p=>mem[p/4],put=(p,v)=>mem[p/4]=v;
  const valid=(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength;
  const cpu=new Uint32Array(b.memory.buffer,b.regs(),9);
  const sp=0x11000,obj=0x12000,owner=0x13000,source=0x14000,blend=0x15000,targets=0x16000;
  const missing=0xff7fffff;
  put(0x9eb4e0,0x3f800000);put(0x9ebfbc,0x3ff00000);
  put(0xa3dae0,missing);put(0xa3a9dc,0x7f7fffff);
  put(0x9eb078,0xc00190);put(0x9eb07c,0xc001a0);
  put(0xa3d8fc,0x724350);put(0xa42444,0x776430);
  put(sp,0x475880);put(sp+4,obj+4);put(sp+24,obj);put(sp+64,0x977a58);
  put(sp+68,0xffffffff);put(sp+72,0x475aa1);f[sp/4+19]=4;
  put(owner,0xa3c828);put(owner+8,72);put(owner+60,blend);put(owner+64,targets);put(owner+68,1);
  put(targets,obj);put(obj,0xa3af90);put(obj+4,2);put(obj+256,2);
  put(blend,0xa3d8b0);put(blend+12,0x10205);put(blend+24,source);f[blend/4+8]=3;
  put(source,0xa423f8);f.set([10,11,12,0,0,2,0],source/4+3);put(source+40,missing);

  const state=mem.subarray(sp/4,(targets+4)/4),base=state.slice();
  function apply(n,fast) {
    state.set(base);
    cpu.set([0,obj+4,0,0,sp,0,obj,owner,0xc00190]);
    for (let j=0;j<4;j++) f[source/4+6+j]=Math.sin(n+j);
    if (n===0) f.fill(0,source/4+6,source/4+10);
    if (n===1) f[source/4+2]=3;
    if (n===2) put(source+44,1);
    if (n===3) f[blend/4+8]=NaN;
    if (n===4) put(source+12,missing);
    if (n===5) put(owner+8,8);
    const ok=fast?!!b.scene_animation():prisonAnimation({get,valid,mem}).apply(cpu);
    assert.equal(ok,n>=4);
    return {cpu:cpu.slice(),data:state.slice()};
  }
  for (let n=0;n<132;n++) assert.deepEqual(apply(n,true),apply(n,false));
}
