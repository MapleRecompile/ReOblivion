// Run the same instance twice. Keep independent result digests for every
// bounded probe and compare the entire guest arena at the end of each pass.
import assert from 'node:assert/strict';
import {execFileSync} from 'node:child_process';
import {createHash} from 'node:crypto';
import {readFileSync} from 'node:fs';
import {join} from 'node:path';
import {pathToFileURL} from 'node:url';
import {probe} from './spike_entries.mjs';
import {load} from './trial_wasm.mjs';

function select(info) {
  // Reuse the source hash checks and REP screen. Every possible branch
  // target must be bounded, including the arm not taken by the first seed.
  const script=`
import json,re,sys
from tools.analyze.pe import REPORT,ROOT,require
from tools.perf.play_dispatch import selection
from tools.build_client import sha
from tools.perf.spike_entries import inventory,direct_edges
from tools.perf.walk_cpu import graph
info=json.load(sys.stdin)
src=ROOT/'generated/post'
digest=sha(src/'source-map.json')
m=json.loads((src/'manifest.json').read_bytes())
require(digest==info.get('sourceMap',digest)==m['files']['source-map.json'],'wrong source map')
items=inventory(src,(),info['pcs'])
rows=graph(src,set(items['added']))
items['edges']=direct_edges(rows,items['added'],[])
# The first set contains 18 bounded constant counts and three directed
# inputs. The distance set contains 38 constant-count entries and six
# directed inputs. Never use unchecked ECX on a new REP translation.
import hashlib
h=hashlib.sha256()
for pc,r in graph(src,set(items['excluded'])).items():
    lines=(src/r['unit']).read_text().splitlines()
    start=r['line']
    body=lines[start:lines.index('}',start)]
    h.update((str(pc)+'\\n'+'\\n'.join(body)+'\\n').encode())
if h.hexdigest() in ('64c075e4fa52be7cfed736c5c503630725df341545f0d6fff489d06d77de0cd5',
                      '91490545d6e3a6c25b12d72fbf595c8f0832865486fce905d25e0b2b8c29e2d5'):
    items['repeat']=items['excluded']
    items['excluded']=[]
# Use the measured primary selection, not just the post manifest's seed set.
walks=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
hot=set(selection(tuple(int(k,16) for k in m['sceneRegions']),digest,walks))
tier=set(info['pcs'])
require(len(hot)==9042 and not hot&tier,'wrong primary tier')
require(sha(src/'dispatch.inc')==m['files']['dispatch.inc'],'wrong shard router')
keys={int(k,16) for k in re.findall('^bool unit_([0-9a-f]{8})', (src/'dispatch.inc').read_text(),re.M)}
with (src/'source-map.json').open() as stream:
    mapped={int(line[1:11],16)+0x400000 for line in stream if line.startswith('"0x')}
require(len(keys)==m['shards'] and len(mapped)==m['blocks'] and (keys|hot|tier)<=mapped,
        'incomplete dispatch map')
# Try a cold entry in each candidate zone and in each remaining zone
# of its page. Include a cold page without a secondary switch as well.
pages={pc>>12 for pc in tier}
zones={pc>>9 for pc in tier}
same,other,plain={},{},{}
before,start=set(),set()
prev=None
for pc in sorted(mapped):
    if pc in keys and pc%4096 and prev is not None:
        before.add(prev)
        start.add(pc)
    prev=pc
    if pc in tier or pc in hot: continue
    if pc>>12 not in pages: plain.setdefault(pc>>12,pc)
    elif pc>>9 in zones: same.setdefault(pc>>9,pc)
    else: other.setdefault(pc>>9,pc)
extra=dict(primary=hot,sameZone=set(same.values()),samePage=set(other.values()),
           otherPage=set(plain.values()),shardBefore=before-hot-tier,shardStart=start-hot-tier)
screen=inventory(src,(),set.union(*extra.values()))
safe=set(screen['added'])
items['fallbackExcluded']=len(screen['excluded'])
items['fallback']={kind:sorted(pcs&safe) for kind,pcs in extra.items()}
def holes(pcs):
    return sorted({p+d for p in pcs for d in (-1,1)}-mapped-{0x401001})
items['fallback'].update(neighbor=holes(tier),shardHole=holes(start))
require(all(items['fallback'][k] for k in ('primary','sameZone','shardBefore','shardStart','neighbor','shardHole')),
        'missing fallback probes')
print(json.dumps(items))
`;
  return JSON.parse(execFileSync('.venv/bin/python',['-B','-c',script],{input:JSON.stringify(info)}));
}

const indexed=[0x537000,0x71b6a6,0x82f995,0x7d344e];
export function plan({added,edges,repeat=[],fallback={}}) {
  const cases=[];
  let bounded=new Set(added);
  const next=new Map(edges.map(([pc,...targets])=>[pc,targets]));
  for (let depth=1;depth<=4;depth++) {
    for (const pc of bounded) for (let k=0;k<8;k++) cases.push([pc,k,depth]);
    bounded=new Set([...next].filter(([,targets])=>targets.length &&
      targets.every(t=>bounded.has(t))).map(([pc])=>pc));
  }
  // Do not let a multi-block probe enter an unseeded REP operation.
  for (const pc of repeat) for (let k=0;k<8;k++) cases.push([pc,k,1]);
  if (repeat.includes(0x8958d8)) cases.push([0x8958d8,9,1]);
  for (const pc of indexed) if (added.includes(pc)) cases.push([pc,9,1]);
  // Non-tier probes never continue to an unchecked successor.
  for (const [kind,pcs] of Object.entries(fallback))
    for (const pc of pcs) cases.push([pc,0,1,kind]);
  // Zero budget, holes inside the image, and exits before dispatch.
  for (const pc of [added[0],0x401001,0x20000,0xc00000,0xffffffff])
    cases.push([pc,0,pc===added[0]?0:1,pc===0x401001?'hole':'bypass']);
  return cases;
}

// Keep only nonzero pages. A block may write outside the synthetic
// object, e.g. to a static global, before the next block reads it.
export function pages(guest) {
  const size=65536,zero=Buffer.alloc(size),rows=new Map();
  assert.equal(guest.length%size,0);
  for (let i=0;i<guest.length;i+=size) {
    const page=guest.subarray(i,i+size);
    if (!page.equals(zero)) rows.set(i,Buffer.from(page));
  }
  return rows;
}

export function restore(guest,before,after) {
  for (const p of after.keys()) if (!before.has(p)) guest.fill(0,p,p+65536);
  for (const [p,bytes] of before) guest.set(bytes,p);
}

function boundedProbe(w) {
  const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
  const guest=new DataView(w.memory.buffer,w.guest(),w.capacity());
  let seed;
  const step=probe(w,budget=>{
    // Bound both REP counts even on the subtraction and byte-tail paths.
    switch (w.pc()) {
      case 0x42af87: regs[0]=seed; break;
      case 0x8959f8: regs[0]=seed?192-seed:0; break;
      case 0x7590b0: guest.setUint32(regs[4]+12,seed,true); break;
      case 0x88c820: {
        // Redirect the nested object and supply a small 16-byte record count.
        const base=0x9000000;
        guest.setUint32(regs[4]+8,base,true);
        guest.setUint32(base+0x280,base,true);
        guest.setUint16(base+12,seed,true);
        break;
      }
      case 0x8bb322:
      case 0x8b9cc5: guest.setUint32(0xaced38,seed,true); break;
    }
    if (seed===9) {
      // Also reach the non-trapping path for scaled indices.
      if (w.pc()===0x82f995) regs[0]=regs[1]=0;
      else if (w.pc()===0x7d344e) regs[2]=regs[3]=0;
      else regs[7]=0;
    }
    return w.run(budget);
  });
  return (pc,k,budget)=>{ seed=k; return step(pc,k,budget); };
}

export function compare(w,selection,step=boundedProbe(w)) {
  const cases=plan(selection);
  const guest=Buffer.from(w.memory.buffer,w.guest(),w.capacity());
  const prefix=Buffer.from(w.memory.buffer,w.guest()-64,64+4096);
  const saved=Buffer.from(prefix),initial=pages(guest);
  const counts=()=>[0,1,2].map(i=>w.tier_count(i)>>>0);
  const stats={single:0,multi:0,traps:0,hits:0,blocks:0,misses:0,fallback:{},fallbackTraps:0};
  const seen=new Set(),expected=[];
  let image;
  for (const on of [0,1]) {
    w.tier_select(on);
    for (const [index,[pc,k,budget,kind]] of cases.entries()) {
      const prior=counts();
      const {cpu,scratch,reason,last,pc:next,stop}=step(pc,k,budget);
      const delta=counts().map((n,i)=>(n-prior[i])>>>0);
      const tag='0x'+pc.toString(16)+' seed '+k+' budget '+budget;
      const state={reason,last,next,stop,cpu:Uint8Array.from(cpu),
        memory:createHash('sha256').update(prefix).update(scratch).digest('hex')};
      prefix.set(saved);
      if (!on) {
        assert.deepEqual(delta,[0,0,0],tag+' disabled counters');
        expected.push(state);
        continue;
      }
      assert.deepEqual(state,expected[index],tag);
      const [hits,blocks,misses]=delta;
      assert.ok(hits<=blocks && blocks+misses<=budget,tag+' invalid counters');
      if (kind) {
        const bypass=kind==='bypass' || kind==='primary';
        assert.deepEqual(delta,[0,0,bypass?0:1],tag+' '+kind+' counters');
        stats.fallback[kind]=(stats.fallback[kind]??0)+1;
        // The miss is charged before entering a cold shard, even on a trap.
        if (kind!=='bypass') {
          assert.equal(last,pc,tag+' last PC');
          if (kind==='neighbor' || kind==='shardHole' || kind==='hole')
            assert.deepEqual([reason,stop,next],[3,3,pc],tag+' expected unmapped PC');
          else if (typeof reason==='string') stats.fallbackTraps++;
          else assert.notEqual(reason,3,tag+' lost mapped block');
        }
      } else {
        if (budget===1) stats.single++;
        else stats.multi++;
        if (typeof reason==='string') stats.traps++;
        else {
          assert.ok(hits && !misses,tag+' tier did not handle a bounded entry');
          if (reason===0) assert.equal(blocks,budget,tag+' partial execution');
          seen.add(pc);
        }
      }
      stats.hits+=hits;stats.blocks+=blocks;stats.misses+=misses;
    }
    const current=pages(guest);
    if (!on) {
      image=current;
      restore(guest,initial,image);
    } else {
      assert.deepEqual([...current.keys()],[...image.keys()],'different nonzero guest pages');
      for (const [p,bytes] of image)
        assert.ok(bytes.equals(current.get(p)),'guest mismatch on page 0x'+p.toString(16));
    }
  }
  w.tier_select(0);
  assert.ok(stats.hits>0 && (!selection.edges.length || stats.blocks>stats.hits),'no fused tier coverage');
  if (selection.repeat) assert.deepEqual([...selection.added,...selection.repeat].filter(pc=>!seen.has(pc))
    .map(pc=>'0x'+pc.toString(16)),[],'uncovered non-trapping entries');
  return {...stats,entries:selection.added.length+(selection.repeat?.length??0),repeat:selection.repeat?.length??0,covered:seen.size,excluded:selection.excluded,
    fallbackExcluded:selection.fallbackExcluded??0,checks:cases.length,guestBytes:guest.length};
}

if (process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const dir=process.argv[2];
  const info=JSON.parse(readFileSync(join(dir,'tier.json'),'utf8'));
  assert.ok(info.pcs.length && info.pcs.every(pc=>Number.isInteger(pc) && pc>=0x401000 && pc<0x1000000));
  assert.equal(new Set(info.pcs).size,info.pcs.length);
  const selection=select(info);
  const {hash,w}=await load(dir);
  assert.equal(hash,info.wasm);
  const result=compare(w,selection);
  if (selection.repeat) assert.equal(result.covered,result.entries,'missing non-trapping probe');
  console.log(JSON.stringify({wasm:hash,...result}));
}
