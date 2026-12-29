"""Merge three guarded RET blocks in the late reference-scan player."""
import argparse
from functools import partial
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf import reference_engine,route_engine
from tools.perf.list_engine import CONTROL,SOURCE
from tools.perf.stack_trial import build_trial
from tools.perf.zone_calls import ZONE
from tools.perf.zone_dot import HEADER
from tools.perf.zone_tail import ROUTER,definitions


NAME='arena_zone_006d6e00'
LABEL='    L_006d6fa1:\n'
GUARD='(g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault) || g_mem!=arena'


def transform(driver,regions,inc,control):
    # The virtual CALL in this zone can resume at the RET label without
    # returning to run. Keep the existing callee and that continuation.
    marker=ROUTER+'calls_region('
    array='static uint8_t arena[GUEST_SIZE];'
    call='return '+NAME+'(c,va,left,prev);'
    require(driver.count(marker)==driver.count(array)==driver.count(call)==1
            and 'chain_zone_' not in driver and inc.count('static inline bool return_chain(')==1,
            'unexpected return chain driver')
    body=definitions(driver,ZONE).get(0x6d6e00,'')
    callee=re.findall(r'\b((?:stack_|pair_|prefix_)?zone_006dfe00)\(c,0x6dff70u,left,prev\);',body)
    names=re.findall(r'\bhot_([0-9a-f]{8})\(c\);',body)
    funcs=definitions(driver,HEADER)
    require(len(callee)==1 and names==['006d6f80','006d6f8a','006d6fa1'] and
            all(int(p,16) in funcs for p in names) and '--left; goto L_006d6fa1;' in body and
            LABEL+'        hot_006d6fa1(c);' in body,'unexpected virtual CALL or RET')
    # Route observed execution through the unmodified compiled function.
    # Recheck the guard after the virtual call in case a guest store wrapped.
    signature='(X86*,uint32_t,uint32_t&,uint32_t&);\n'
    decl='bool chain_zone_006d6e00'+signature
    guard=GUARD
    if control:
        decl+='extern unsigned list_disabled;\n'
        guard='list_disabled || '+guard
    driver=driver.replace(array,'uint8_t arena[GUEST_SIZE];').replace(marker,decl+marker)
    driver=driver.replace(call,f'return {guard} ? {NAME}(c,va,left,prev) : chain_zone_006d6e00(c,va,left,prev);')
    head=regions.split(HEADER,1)[0]+'alignas(16) extern uint8_t arena[GUEST_SIZE];\n'
    head+='bool '+callee[0]+signature
    helpers=''.join(funcs[int(p,16)] for p in names)
    hit='++list_groups; list_nodes+=3; ' if control else ''
    miss='            ++list_fallback;\n' if control else ''
    probe=f'''        if (!({GUARD})) {{
            if (return_chain(c,left,prev)) {{ {hit}return true; }}
{miss}        }}
'''
    body=body.replace(NAME,'chain_zone_006d6e00').replace(LABEL,LABEL+probe)
    return driver,head+helpers+(CONTROL if control else '')+inc+'\n'+body


def rewrite(source,paired,*,control=False):
    require(paired,'expected late scan engine')
    reference_engine.rewrite(source,True)
    m=snapshot(source)
    require(m['files']['driver.cpp']==route_engine.DRIVER and m['files']['regions.cpp']==SOURCE
            and m['sources'][-1]=='prefix.cpp','unexpected scan input')
    inc=Path(__file__).with_suffix('.inc')
    path=source/'driver.cpp'
    driver,extra=transform(path.read_text(),(source/'regions.cpp').read_text(),inc.read_text(),control)
    path.write_text(driver)
    tail=source/'prefix.cpp'
    tail.write_text(tail.read_text()+extra)
    for obj in (path,tail):
        m['files'][obj.name]=sha(obj)
    if control:
        m['exports'].extend(['list_select','list_count'])
    for tool in (inc,Path(__file__),inc.with_name('list_engine.py')):
        m['generator']['tools/perf/'+tool.name]=sha(tool)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--control',action='store_true',help='enable list_select and merged RET counters')
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,True,partial(rewrite,control=args.control),late_prefix=True)))
