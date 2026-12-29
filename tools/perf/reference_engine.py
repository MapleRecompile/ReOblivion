"""Append the verified two-poll reference scan to a private lookup engine."""
import argparse
import json
import subprocess
from tempfile import TemporaryDirectory
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf.stack_trial import build_trial
from tools.perf.virtual_lookup import rewrite as lookup


def kernel(text):
    start=text.index('static inline bool valid(')
    end=text.index('// Model scalar_sidecar.c',start)
    pair=text[start:end]
    bookkeeping='    site=prev=0x934459;pc=resume;esp=sp;\n    adds++;subs++;hits++;\n'
    require(pair.count(bookkeeping)==pair.count('static bool pair(')==1,'unexpected fixture accounting')
    # The real loop starts and ends with the same previous PC, stop reason,
    # EIP and ESP. Keep sidecar accounting outside this guest-only helper.
    return '''
namespace reference_scan {
using U = unsigned;
static constexpr U inc=0xc00190, dec=0xc001a0, resume=0x934463;
''' + pair.replace(bookkeeping,'') + '''
extern "C" U scan_pairs(U budget,U limit,U increment,U decrement) {
    if (!limit || limit>1024 || increment!=inc || decrement!=dec ||
        cpu.eip!=resume || previous!=0x934459 || reason!=NeedsHost) return 0;
    U done=0;
    while (done<limit && pair(budget)) ++done;
    return done;
}
}
'''


def late_kernel(text):
    # Keep new symbols after the cached game shards and libc. Use the
    # original single-run driver's ABI rather than cloning any CPU state.
    declarations='''#include "layout.h"
#include "x86.h"
#include <stddef.h>
static_assert(offsetof(X86,r)==0);
extern unsigned reob_fault;
extern "C" uint32_t *regs();
extern "C" uint32_t last();
extern "C" uint32_t stop_reason();
'''
    code=kernel(text)
    for marker in ('static bool pair(U budget)', 'previous!=0x934459 || reason!=NeedsHost',
                   '    if (!limit', '&& pair(budget)'):
        require(code.count(marker)==1,'unexpected reference helper shape')
    return declarations+code.replace('sizeof(arena)','GUEST_SIZE').replace(
        'static bool pair(U budget)','static bool pair(X86& cpu,U budget)').replace(
        'previous!=0x934459 || reason!=NeedsHost','last()!=0x934459 || stop_reason()!=2').replace(
        '    if (!limit','    X86& cpu=*reinterpret_cast<X86*>(regs());\n    if (!limit').replace(
        '&& pair(budget)','&& pair(cpu,budget)')


def rewrite(source,paired):
    lookup(source,False)
    m=snapshot(source)
    require(m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774'
            and 'scan_pairs' not in m['exports'],'wrong lookup regions')
    inc=Path(__file__).with_name('reference_scan.inc')
    path=source/'driver.cpp'
    driver=path.read_text()
    require(driver.count('uint32_t run(uint32_t budget) {')==1 and 'scan_pairs' not in driver,
            'unexpected driver')
    if paired:
        require('prefix.cpp' not in m['sources'],'unexpected prefix')
        path=source/'prefix.cpp'
        path.write_text(late_kernel(inc.read_text()))
        m['sources'].append(path.name)
    else:
        path.write_text(driver+kernel(inc.read_text()))
    m['files'][path.name]=sha(path)
    m['exports'].append('scan_pairs')
    for tool in (inc,Path(__file__)):
        m['generator']['tools/perf/'+tool.name]=sha(tool)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


def check(build):
    from tools.perf import reference_batch
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        reference_batch.prepare(host)
        output=subprocess.check_output(['node',Path(__file__).with_name('reference_batch.mjs'),host,build])
    result=json.loads(output)
    require(result['helper']==reference_batch.DIGEST and result['hash']==sha(build/'oblivion.wasm')
            and min(result[k] for k in ('hits','misses','traps','rejected'))>0,'invalid scan differential')
    return result


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    mode=parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--output',type=Path)
    mode.add_argument('--check',type=Path,help='compare an existing scan build with the scalar path')
    parser.add_argument('--late',action='store_true',help='link the helper after all original objects')
    args=parser.parse_args()
    require(not (args.check and args.late),'--late requires --output')
    print(json.dumps(check(args.check) if args.check else build_trial(args.output,args.late,rewrite,late_prefix=args.late)))
