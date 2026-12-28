"""Keep the final CMP of the measured 4d826b chain, elide three intermediate states."""
import argparse
from hashlib import sha256
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf.stack_trial import build_trial
from tools.perf.zone_dot import HEADER


PCS=('004d826b','004d8275','004d8282','004d8292')
DIGEST='0e31be6b4c560f5c766e3c6f454103f47317384f9f8cf69a3f60e15409713795'
# The first block is already charged. Even the last read must be safe:
# a fault there could observe flags from the third block.
FAST="""        if (left>=3 && !reob_fault) {
            const uint32_t a=c->r[0];
            if (a>=GUEST_NULL_LIMIT && a<=GUEST_SIZE-0x20cu && rd16(a+0x20au)) {
                const uint32_t p=rd32(a+0x204u);
                if (p>=GUEST_NULL_LIMIT && p<=GUEST_SIZE-4u) {
                    const uint32_t q=rd32(p);
                    if (q>=GUEST_NULL_LIMIT && q<=GUEST_SIZE-16u) {
                        c->r[5]=0;
                        c->r[0]=q;
                        left-=3;
                        goto L_004d8292;
                    }
                }
            }
        }
"""


def optimize(source):
    parts=[]
    for pc in PCS:
        head=HEADER+pc+'(X86 *RECOMP_CTX c) {\n'
        label='    L_'+pc+':\n        hot_'+pc+'(c);'
        require(source.count(head)==source.count(label)==1,'missing active branch block '+pc)
        start=source.index(head)
        parts.append(source[start:source.index('\n}\n',start)+3])
    require(sha256(''.join(parts).encode()).hexdigest()==DIGEST,'changed conditional blocks')
    return source.replace('    L_004d826b:\n','    L_004d826b:\n'+FAST)


def rewrite(source,paired):
    require(not paired,'single entry only')
    m=snapshot(source)
    driver=source/'driver.cpp'
    driver.write_text(optimize(driver.read_text()))
    m['files']['driver.cpp']=sha(driver)
    m['generator']['tools/perf/zone_branch.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,False,rewrite)))
