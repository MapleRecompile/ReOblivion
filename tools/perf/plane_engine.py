"""Insert the complete clip-plane loop into the active reference-scan driver."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf import reference_engine
from tools.perf.stack_trial import build_trial


DRIVER='ec452d9f2a9648b61bdc011cec6e3e49f3dbd56ae262ee758403ff7fe57f205d'
ZONE='__attribute__((noinline)) bool stack_zone_00708800('
LABEL='    L_007088f0:\n'
MERGE='        hot_0070895f(c);\n        prev=0x70895fu;\n'
CONTROL="""
static bool plane_enabled;
static unsigned plane_hits;
extern "C" void plane_select(unsigned on) { plane_enabled=on!=0; }
extern "C" unsigned plane_count() { return plane_hits; }
"""
SCAN="""        if (plane_enabled && plane_scan(c,left,prev)) {
            ++plane_hits;
            goto plane_done;
        }
"""


def transform(driver,inc):
    require(driver.count(ZONE)==driver.count(LABEL)==driver.count(MERGE)==1 and
            'plane_scan(' not in driver and 'plane_done:' not in driver and
            driver.count('return stack_zone_00708800(c,va,left,prev);')==1,'unexpected clipping zone')
    start=driver.index(ZONE)
    end=driver.index('\n}',start)
    body=driver[start:end]
    require(LABEL+'        hot_007088f0(c);' in body and
            MERGE+'        if (!left || reob_fault) return true;' in body and
            'goto L_00708964;' in body and 'goto L_0070896c;' in body,'unexpected clipping exits')
    # The head was charged by the dispatcher or the preceding block.
    # On success, reuse the exact two exits after the already-executed CMP.
    body=body.replace(LABEL,LABEL+SCAN).replace(MERGE,MERGE+'    plane_done:\n')
    return driver[:start]+CONTROL+inc+'\n'+body+driver[end:]


def late_controls(driver,prefix):
    # New functions in driver.cpp shift the indices of hundreds of
    # thousands of following callees, spoiling unchanged engine chunks.
    declarations,functions=CONTROL.split('extern "C" void',1)
    require(driver.count(CONTROL)==1 and 'plane_select' not in prefix and
            'scan_pairs(' in prefix,'unexpected plane controls')
    driver=driver.replace(CONTROL,declarations.replace('static ','extern '))
    prefix+=declarations.replace('static ','')+'extern "C" void'+functions
    return driver,prefix


def rewrite(source,paired,*,late=False):
    require(paired,'expected late reference prefix')
    reference_engine.rewrite(source,True)
    manifest=snapshot(source)
    require(manifest['files']['driver.cpp']==DRIVER,'changed reference scan driver')
    path=source/'driver.cpp'
    inc=Path(__file__).with_name('plane_scan.inc')
    driver=transform(path.read_text(),inc.read_text())
    if late:
        extra=source/'prefix.cpp'
        require(manifest['sources'][-1]==extra.name,'missing late prefix')
        driver,prefix=late_controls(driver,extra.read_text())
        extra.write_text(prefix)
        manifest['files'][extra.name]=sha(extra)
    path.write_text(driver)
    manifest['files'][path.name]=sha(path)
    manifest['exports'].extend(['plane_select','plane_count'])
    for tool in (inc,Path(__file__)):
        manifest['generator']['tools/perf/'+tool.name]=sha(tool)
    (source/'manifest.json').write_text(json.dumps(manifest,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--late',action='store_true',help='link measurement controls after game and libc')
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,True,partial(rewrite,late=args.late),late_prefix=True)))
