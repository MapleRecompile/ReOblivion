"""Share the cold miss lookup between measured ordinary entries and the late spike."""
import argparse
from collections import defaultdict
from functools import partial
import json
from pathlib import Path
import re

from tools.analyze.pe import ROOT,require
from tools.build_client import sha,snapshot,WALK_BODIES
from tools.perf import cold_spike,zone_split,zone_spike,ordinary_blocks
from tools.perf.stack_trial import build_trial
from tools.perf.walk_cpu import graph

ENTRY='bool cold_spike(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {'
CONTROL="""
static unsigned tier_counts[3];
static bool tier_enabled;
extern "C" unsigned tier_count(unsigned i) { return i<3 ? tier_counts[i] : 0; }
"""


def generate(pcs,rows,spike):
    require(pcs and tuple(sorted(set(pcs)))==pcs and set(pcs).isdisjoint(spike),
            'need sorted, disjoint secondary entries')
    groups=defaultdict(list)
    for pc in pcs:
        groups[pc>>9].append(pc)
    old={pc>>9 for pc in spike}
    buckets=sorted(groups.keys() | old)
    lo,hi=buckets[0],buckets[-1]
    require(hi-lo<16384 and lo>=0x401000>>9,'bad secondary range')
    # The late object must not add an initialized table before guest memory.
    out=[CONTROL,f'static unsigned short tier_ids[{hi-lo+1}];',
         'extern "C" void tier_select(unsigned on) {',
         '    if (on && !tier_ids[0]) {',
         '        volatile unsigned short* out=tier_ids;']
    out.extend(f'        out[{b-lo}]={i};' for i,b in enumerate(buckets,1))
    out.extend(['    }','    tier_enabled=on!=0;','}'])
    out.extend(f'void fn_{pc:08x}(X86*);' for pc in pcs)
    for b,entries in groups.items():
        out.extend([f'static __attribute__((noinline)) bool ordinary_{b:x}(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {{',
                    '    switch (va) {'])
        for pc in entries:
            row=rows[pc]
            require(row['entry']==f'fn_{pc:08x}' and int(row['guestVA'],16)==pc,'wrong secondary body')
            targets=sorted({int(t,16)+0x400000 for t in row['targets']}.intersection(entries))
            # Call the original external shard functions so LLVM cannot
            # reschedule fault-visible register writes across guest loads.
            out.extend([f'    case {pc:#x}u:',f'    L_{pc:08x}:',f'        fn_{pc:08x}(c);'])
            if targets:
                out.append('        if (!left || reob_fault) return true;')
                for t in targets:
                    out.append(f'        if (c->eip=={t:#x}u) {{ --left; static_cast<volatile uint32_t&>(prev)={t:#x}u; goto L_{t:08x}; }}')
            out.append('        return true;')
        out.extend(['    default: return false;','    }','}'])
    out.extend([ENTRY,
        '    if (!tier_enabled) return original_spike(c,va,left,prev);',
        '    if (g_watch_len|g_dirty_count|recomp_frame_watch) return false;',
        f'    const unsigned i=(va>>9)-{lo}u,before=left;',
        f'    switch (i<{hi-lo+1}u?tier_ids[i]:0u) {{'])
    for i,b in enumerate(buckets,1):
        out.append(f'    case {i}u:')
        if b in groups:
            out.append(f'        if (ordinary_{b:x}(c,va,left,prev)) goto hit;')
        if b in old:
            out.append(f'        ++tier_counts[2]; return spike_zone_{b<<9:08x}(c,va,left,prev);')
        else:
            out.append('        break;')
    out.extend(['    }','    ++tier_counts[2]; return false;',
                'hit: ++tier_counts[0]; tier_counts[1]+=1u+before-left; return true;','}'])
    return '\n'.join(out)+'\n'


def rewrite(source,paired,*,record):
    cold_spike.rewrite(source,paired)
    m=snapshot(source)
    path=source/'prefix.cpp'
    code=path.read_text()
    spike={int(x,16) for x in re.findall(r'^    L_([0-9a-f]{8}):$',code[code.index('bool spike_zone_'):],re.M)}
    hot={int(x,16) for x in m['sceneRegions']}
    require(len(spike)==559 and len(hot)==9042 and code.count(ENTRY)==1
            and sha(zone_split.SAMPLE)==zone_split.DIGEST,'unexpected cold input')
    sample=json.loads(zone_split.SAMPLE.read_bytes())
    require(sample['sourceMap']==m['files']['source-map.json'],'different source map')
    ordinary=sample['ordinary']
    rows=graph(source,{pc for pc,_,_ in ordinary['counts']})
    stats=ordinary_blocks.analyze(ordinary,hot,spike,rows.keys())
    protected=zone_spike.special().keys()|{pc&~511 for pc in WALK_BODIES}
    pcs=tuple(pc for pc,a,_ in ordinary['counts'] if a>=2 and pc not in hot and
              pc not in spike and pc&~511 not in protected)
    require(len(pcs)==5553,'changed ordinary PC inventory')
    extra=generate(pcs,rows,spike)
    path.write_text(code.replace(ENTRY,ENTRY.replace('bool cold_spike','static bool original_spike'))+extra)
    m['files'][path.name]=sha(path)
    m['exports'].extend(['tier_select','tier_count'])
    m['generator'][str(zone_split.SAMPLE.relative_to(ROOT))]=zone_split.DIGEST
    for tool in (Path(__file__),Path(ordinary_blocks.__file__),Path(zone_split.__file__)):
        m['generator']['tools/perf/'+tool.name]=sha(tool)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    chosen=set(pcs)
    record.update(pcs=pcs,sourceMap=sample['sourceMap'],sample=zone_split.DIGEST,
                  cold=stats['cold'],links=extra.count('goto L_'),buckets=extra.count('return spike_zone_'),
                  held=sum(b for pc,_,b in ordinary['counts'] if pc in chosen))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    dest=cli.parse_args().output
    record={}
    wasm=build_trial(dest,True,partial(rewrite,record=record),late_prefix=True)
    record['wasm']=wasm['sha256']
    with (dest/'tier.json').open('x') as f:
        json.dump(record,f,separators=(',',':'))
    print({k:v for k,v in record.items() if k!='pcs'})
