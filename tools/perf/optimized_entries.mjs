// node tools/perf/optimized_entries.mjs [--route] build/fps-refscan-late/candidate candidate
// Complement driver_entries with ordinary successors of hot blocks. No
// arbitrary CALL, RET, REP or indirect branch can feed another guest block.
import assert from 'node:assert/strict';
import {execFileSync} from 'node:child_process';
import {pathToFileURL} from 'node:url';
import {guestDiff} from './driver_entries.mjs';
import {load} from './trial_wasm.mjs';

const engine='ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d';
const copy=0x72f872,ret=0x401027,tsc=0x6f675c,prior=0x6e2710,base=0x9000000;
const hex=x=>'0x'+(x>>>0).toString(16);

function inventory() {
  const script=`
import json
from tools.analyze.pe import ROOT,require
from tools.build_client import sha
from tools.perf.arena_entries import select
from tools.perf.spike_entries import COPY,inventory
from tools.perf.walk_cpu import graph
src=ROOT/'generated/post'
require(sha(src/'source-map.json')=='9b46b6fee61617ea4f83c03427c53787bd51b89b5b4cbe714f3192e372092778','wrong source map')
items=select()
hot=set(items['added'])-{COPY}
def direct(row):
    if {'jump':1,'branch':2,'fallthrough':1}.get(row['exit'])==len(row['targets']):
        return [int(s,16)+0x400000 for s in row['targets']]
    return []
extra={t for row in graph(src,hot).values() for t in direct(row)}-hot-set(items['excluded'])-{COPY}
cold=set(inventory(src,(),extra)['added'])
require(len(hot)==8992 and len(cold)==3131,'unexpected bounded inventory')
special={0x401027,0x6f675c,0x6f676d,0x444d40}
require(set(inventory(src,(),special)['added'])==special,'unbounded directed probe')
rows=graph(src,hot|cold)
print(json.dumps(dict(hot=sorted(hot),cold=sorted(cold),
    links=[[pc,*direct(r)] for pc,r in rows.items() if direct(r)])))
`;
  return JSON.parse(execFileSync('.venv/bin/python',['-B','-c',script]));
}

export function plan({hot,cold,links}) {
  const primary=new Set(hot),safe=new Set([...hot,...cold]);
  assert.equal(safe.size,hot.length+cold.length);
  assert.ok(!safe.has(copy),'REP requires a dedicated seed');
  const cases=[];
  for(const pc of cold) for(const seed of [0,1]) cases.push({pc,seed,budget:1});
  for(const [pc,...to] of links) {
    // Include both arms in the screen, even if only one crosses a zone.
    if(!safe.has(pc) || !to.length || !to.every(t=>safe.has(t))) continue;
    if(!to.some(t=>primary.has(pc)!==primary.has(t) || pc>>>9!==t>>>9)) continue;
    cases.push({pc,seed:0,budget:0});
    for(const seed of [0,1]) cases.push({pc,seed,budget:2,to});
  }
  return cases;
}

export function seedState(cpu,scratch,pc,seed) {
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,16);
  const view=new DataView(cpu.buffer,cpu.byteOffset,cpu.length);
  // Pointers always refer back into scratch. The two seeds complement
  // arithmetic flags and use distinct stack, x87 and SIMD contents.
  const ptr=base+((Math.imul(pc,29)&252)^seed*128);
  scratch.fill(ptr);
  for(let i=0;i<8;i++) regs[i]=ptr+i*64;
  regs[4]=base+4096+seed*64;
  for(let i=9;i<16;i++) regs[i]=((pc>>>(i-9))^seed)&1;
  for(let i=0;i<8;i++) view.setFloat64(72+8*i,(seed?-1:1)*(i+.25),true);
  view.setUint32(208,seed*5,true);
  view.setUint16(212,0x37f|(seed<<10),true);
  view.setUint16(216,0,true);
  for(let i=224;i<416;i+=4) view.setUint32(i,0x3e800000^(i<<12)^pc^(seed<<31),true);
  for(let i=0;i<32;i++) scratch[2048+seed*16+i]=ptr+4*i;
  return regs;
}

function layout(w) {
  assert.equal(w.run_prefix,undefined);
  assert.equal(w.cpu_bytes(),424);
  assert.equal(w.capacity(),0x40000000);
  return {guest:w.guest(),bytes:w.memory.buffer.byteLength,regs:w.regs(),
    last:w.last_address(),stop:w.stop_address(),dynamic:w.dynamic_base(),modules:w.module_table()};
}

function instance(w) {
  w.initialize_sections();
  w.bind_imports();
  const mem=w.memory.buffer,guest=Buffer.from(mem,w.guest(),w.capacity());
  const cpu=Buffer.from(mem,w.regs(),w.cpu_bytes());
  const scratch=new Uint32Array(mem,w.guest()+base-4096,3072);
  const previous=new Uint32Array(mem,w.last_address(),1),stop=new Uint32Array(mem,w.stop_address(),1);
  const prefix=Buffer.from(mem,w.guest()-64,4160),saved=Buffer.from(prefix);
  const windows={cpu,scratch:Buffer.from(mem,scratch.byteOffset,scratch.byteLength),
    prefix,iat:guest.subarray(0x9eb000,0x9eb400),tail:guest.subarray(-128)};
  function step({pc,seed,budget,returnTo,trap,resume}) {
    prefix.set(saved);
    w.enter(pc);
    const r=seedState(cpu,scratch,pc,seed);
    previous[0]=prior;stop[0]=2;
    if(returnTo!==undefined) guest.writeUInt32LE(returnTo,r[4]+=seed);
    if(trap) r[4]=0x50000000; // The real RET reads beyond Wasm linear memory.
    if(resume) {
      r[2]=0;r[7]=base;
      guest.writeUInt32LE(base+512,base);
      guest.writeUInt32LE(base+1024,base+512+0x1a4);
    }
    const top=w.__stack_pointer?.value;
    const result=[];
    function record(reason) {
      result.push([reason,w.pc()>>>0,w.last()>>>0,w.stop_reason(),w.flags()>>>0]);
    }
    try {
      record(w.run(budget));
      if(resume && result[0][0]===6) {
        // Fault is sticky until the correct CPU query is acknowledged.
        record(w.run(0));
        record(w.resume_cpu(0x6f676b,7));
        record(w.resume_cpu(0x6f676b,6));
        if(w.pc()===0x6f676d) record(w.run(1));
      }
    } catch(e) {
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      record(e.message);
      if(top!==undefined) w.__stack_pointer.value=top;
    }
    return result;
  }
  return {windows,guest,step};
}

export function differences(a,b) {
  const changes={};
  for(const [name,left] of Object.entries(a)) {
    const right=b[name];
    assert.equal(left.length,right.length);
    if(left.equals(right)) continue;
    const offset=left.findIndex((v,i)=>v!==right[i]);
    changes[name]=[offset,left[offset],right[offset]];
  }
  return changes;
}

function directed() {
  const cases=[];
  for(const seed of [0,1]) {
    for(const [returnTo,status] of [[0x20000,1],[0xc00000,2],[0xce0010,2],[0x401001,3],[0xffffffff,4]])
      for(const budget of [0,1,2]) cases.push({pc:ret,returnTo,status,seed,budget});
    for(const budget of [0,1,2]) {
      cases.push({pc:ret,seed,budget,trap:true});
      cases.push({pc:0x444d40,seed,budget,call:true});
    }
    cases.push({pc:tsc,seed,budget:1,resume:true});
  }
  return cases;
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const args=process.argv.slice(2);
  const route=args[0]==='--route';
  if(route) args.shift();
  assert.equal(args.length,2,'expected [--route] baseline_dir candidate_dir');
  const selection=inventory(),cases=plan(selection),hot=new Set(selection.hot);
  const baseBuild=await load(args[0]),trial=await load(args[1]);
  assert.equal(baseBuild.hash,engine);
  assert.notEqual(baseBuild.w.memory.buffer,trial.w.memory.buffer);
  assert.deepEqual(layout(baseBuild.w),layout(trial.w));
  const a=instance(baseBuild.w),b=instance(trial.w);
  if(route) {
    assert.equal(trial.w.route_count(),0);
    trial.w.route_select(1);
  }
  const out={baseline:engine,candidate:trial.hash,cold:selection.cold.length,checks:0,
    budgets:[0,0,0],traps:0,hotToCold:0,coldToHot:0,crossZone:0,resumed:0,mismatches:[]};
  for(const c of [...directed(),...cases]) {
    const {pc,budget,to}=c;
    const ref=a.step(c),actual=b.step(c),[reason,next,last,stop]=ref[0];
    const memory=differences(a.windows,b.windows);
    if(JSON.stringify(ref)!==JSON.stringify(actual) || Object.keys(memory).length)
      out.mismatches.push({...c,pc:hex(pc),ref,actual,memory});
    out.checks++;
    out.budgets[budget]++;
    if(typeof reason==='string') out.traps++;
    if(!budget) assert.deepEqual([reason,next,last,stop],[0,pc,prior,0]);
    else if(c.trap) assert.match(reason,/out of bounds/i);
    else if(c.returnTo!==undefined) assert.deepEqual([reason,next],[budget===1?0:c.status,c.returnTo]);
    else if(c.call) {
      assert.equal(reason,budget===1?0:2);
      assert.equal(next,a.guest.readUInt32LE(0x9eb06c));
      assert.equal(a.guest.readUInt32LE(base+4096+c.seed*64-8),0x444d4b);
    } else if(c.resume) {
      assert.deepEqual(ref.map(r=>r[0]),[6,6,0,1,0]);
      assert.equal(ref.at(-1)[1],0x6f6785);
      out.resumed++;
    } else if(to && reason===0) {
      assert.ok(to.includes(last),hex(pc)+' reached '+hex(last));
      if(pc>>>9!==last>>>9) out.crossZone++;
      if(hot.has(pc)!==hot.has(last)) out[hot.has(pc)?'hotToCold':'coldToHot']++;
    }
  }
  assert.ok(out.hotToCold && out.coldToHot && out.crossZone);
  if(route) {
    out.routeCount=trial.w.route_count()>>>0;
    // Each successful resume also probes the sticky fault and runs its successor.
    assert.equal(out.routeCount,out.checks+2*out.resumed);
  }
  out.finalGuestFirstDiffPerPage=guestDiff(a.guest,b.guest);
  if(out.mismatches.length || out.finalGuestFirstDiffPerPage.length) process.exitCode=1;
  console.log(JSON.stringify(out));
}
