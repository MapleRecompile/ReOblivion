"""Export a private dual-entry copy for a dispatch experiment. No production changes."""
import argparse
from collections import defaultdict
import json
from pathlib import Path
import shutil
import tempfile

from tools.build_client import region_router, sha, snapshot


def trial(source,profile,output):
    manifest=snapshot(source)
    summary=json.loads(profile.read_bytes())
    if manifest['files']['source-map.json']!=summary['sourceMap'] or manifest.get('regionIndex')!='u8-driver':
        raise ValueError('expected the profiled source with driver lookup')
    pcs=tuple(int(pc,16) for pc in manifest['sceneRegions'])
    cases=defaultdict(list)
    seen=set()
    for group in summary['exits'].values():
        for src,dst,*_ in group['candidates']:
            src,dst=int(src,16),int(dst,16)
            if src in seen or src not in pcs or dst not in pcs:
                raise ValueError('expected one prediction per selected source')
            seen.add(src)
            cases[src&~511].append((src,dst))
    old=(source/'driver.cpp').read_text()
    original=region_router(pcs,indexed=True,front=True)
    entry='uint32_t run(uint32_t budget) {'
    if any(old.count(marker)!=1 for marker in [entry,original,'extern "C" {']):
        raise ValueError('unexpected driver shape')
    router=original[original.index('static __attribute__'):].replace('bool region(','bool region_edges(')
    # Each ordinary zone still verifies the exact address. Continue at most
    # once and refund the budget if the destination zone declines the PC.
    for zone,links in cases.items():
        key=f'return zone_{zone:08x}(c,va,left,prev);'
        if router.count(key)!=1:
            raise ValueError('unexpected zone dispatch')
        check=[f'if (!zone_{zone:08x}(c,va,left,prev)) return false;',
               'if (!left || reob_fault) return true;', 'switch (prev) {']
        for src,dst in links:
            check.extend([f'case {src:#x}u: if (c->eip == {dst:#x}u) {{',
                          '    --left;',
                          f'    if (!zone_{dst&~511:08x}(c,c->eip,left,prev)) ++left;',
                          '} break;'])
        check.extend(['}','return true;'])
        router=router.replace(key,'\n        '.join(check))
    end=old.rindex('}')
    run=old[old.index(entry):end].replace('uint32_t run(','uint32_t run_edges(')
    if run.count('region(&cpu')!=1 or not run.rstrip().endswith('return reason = Budget;\n}'):
        raise ValueError('expected final run function')
    code=old[:end]+run.replace('region(&cpu','region_edges(&cpu')+'}\n'
    with tempfile.TemporaryDirectory(dir=output.parent) as temp:
        dest=Path(temp)/'trial'
        shutil.copytree(source,dest)
        driver=dest/'driver.cpp'
        driver.write_text(code.replace('extern "C" {',router+'extern "C" {'))
        manifest['exports'].append('run_edges')
        manifest['files']['driver.cpp']=sha(driver)
        manifest['generator']['tools/perf/edge_trial.py']=sha(Path(__file__))
        manifest['edgeProfileSha256']=sha(profile)
        (dest/'manifest.json').write_text(json.dumps(manifest,indent=2,sort_keys=True)+'\n')
        snapshot(dest)
        if output.exists():
            raise FileExistsError(output)
        dest.rename(output)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source',type=Path)
    parser.add_argument('profile',type=Path)
    parser.add_argument('output',type=Path)
    args=parser.parse_args()
    trial(args.source,args.profile,args.output)
