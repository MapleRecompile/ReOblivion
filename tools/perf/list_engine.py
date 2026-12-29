"""Private late-linked list scanner for the lock-cache player."""
import argparse
from functools import partial
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf import reference_engine,route_engine
from tools.perf.stack_trial import build_trial
from tools.perf.zone_dot import HEADER
from tools.perf.zone_tail import DEF,ROUTER,definitions

ZONE='zone_006d7600'
SOURCE='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774'
CONTROL='''
unsigned list_disabled;
static unsigned list_groups,list_fallback,list_nodes;
extern "C" void list_select(unsigned on) { list_disabled=!on; }
extern "C" unsigned list_count(unsigned i) {
    return i==0 ? list_groups : i==1 ? list_fallback : list_nodes;
}
'''
LABEL='    L_006d7620:\n'
PROBE='''        {
            const unsigned before=left;
            if (list_scan(c,left,prev)) {
                ++list_groups;
                list_nodes+=(before-left+2)/2;
                if (!left) return true;
                --left;
                if (c->eip==0x6d7620u) goto L_006d7620;
                if (c->eip==0x6d762bu) goto L_006d762b;
                goto L_006d7642;
            }
            ++list_fallback;
        }
'''


def transform(driver,regions,inc,control):
    marker=ROUTER+'calls_region('
    call='case 616u: return '+ZONE+'(c,va,left,prev);'
    array='static uint8_t arena[GUEST_SIZE];'
    require(driver.count(marker)==driver.count(array)==1 and 'list_zone_' not in driver
            and inc.count('static inline bool list_scan(')==1,'unexpected scan driver')
    start=driver.index(marker)
    end=driver.index('extern "C" {',start)
    router=driver[start:end]
    require(router.count(call)==1,'expected one active list route')
    decl='bool list_'+ZONE+'(X86*,uint32_t,uint32_t&,uint32_t&);\n'
    # Keep the compiled original reachable. In particular, a write watch
    # may trap in the RET epilogue and must see the original CPU writes.
    guard='(g_watch_len|g_dirty_count|recomp_frame_watch) || g_mem!=arena'
    if control:
        decl+='extern unsigned list_disabled;\n'
        guard='list_disabled || '+guard
    callee=ZONE+'(c,va,left,prev)'
    router=router.replace(call,f'case 616u: return {guard} ? {callee} : list_{callee};')
    driver=driver[:start]+decl+router+driver[end:]
    driver=driver.replace(array,'uint8_t arena[GUEST_SIZE];')

    body=definitions(regions,DEF+'zone_')[0x6d7600]
    for label in ('006d7620','006d762b','006d7642'):
        require(body.count('    L_'+label+':\n')==1 and
                '--left; goto L_'+label+';' in body,'missing list continuation')
    require(LABEL+'        hot_006d7620(c);' in body,'unexpected list entry')
    names=re.findall(r'\bhot_([0-9a-f]{8})\(c\);',body)
    funcs=definitions(regions,HEADER)
    require(names and len(names)==len(set(names)) and all(int(p,16) in funcs for p in names),
            'missing or duplicate list helper')
    helpers=''.join(funcs[int(pc,16)] for pc in names)
    probe=PROBE
    if not control:
        probe=''.join(line for line in probe.splitlines(True) if not any(
            s in line for s in ('const unsigned before','++list_', 'list_nodes+=')))
    body=body.replace(DEF+ZONE,DEF+'list_'+ZONE).replace(LABEL,LABEL+probe)
    head=regions.split(HEADER,1)[0]+'alignas(16) extern uint8_t arena[GUEST_SIZE];\n'
    return driver,head+helpers+(CONTROL if control else '')+inc+'\n'+body


def rewrite(source,paired,*,control=False):
    require(paired,'expected late scan engine')
    reference_engine.rewrite(source,True)
    m=snapshot(source)
    require(m['files']['driver.cpp']==route_engine.DRIVER and m['files']['regions.cpp']==SOURCE
            and m['sources'][-1]=='prefix.cpp','unexpected scan input')
    inc=Path(__file__).with_name('list_scan.inc')
    path=source/'driver.cpp'
    driver,extra=transform(path.read_text(),(source/'regions.cpp').read_text(),inc.read_text(),control)
    path.write_text(driver)
    m['files'][path.name]=sha(path)
    tail=source/'prefix.cpp'
    tail.write_text(tail.read_text()+extra)
    m['files'][tail.name]=sha(tail)
    if control:
        m['exports'].extend(['list_select','list_count'])
    for tool in (inc,Path(__file__)):
        m['generator']['tools/perf/'+tool.name]=sha(tool)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--control',action='store_true',help='add a frame selector and live counters')
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,True,partial(rewrite,control=args.control),late_prefix=True)))
