"""Check a speculative branch prefix before the original final comparison."""
import argparse
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT,require
from tools.build_client import sha
from tools.perf.branch_chains import chains
from tools.perf.zone_split import SAMPLE,DIGEST
from tools.perf.zone_dot import HEADER,ZONE
from tools.perf.zone_tail import definitions

# Paths end on a complete flag producer. The two COM calls after 933abc
# and all other exits keep their original arguments, code and budget.
PATHS=((0x933a4e,0x933a59,0x933a70,0x933ab4,0x933abc),
       (0x93446f,0x934506,0x93450c),(0x85d360,0x85d3a6,0x85d3ad))
ADDRESS=r'(?:\(c->r\[\d\] \+ 0x[0-9a-f]+u\)|0x[0-9a-f]+u)'
LOAD=re.compile(r'rd(8|16|32)\(('+ADDRESS+r')\)')
STORE=re.compile(r'wr32\(('+ADDRESS+r'), \(uint32_t\)\((c->r\[\d\])\)\);')
JUMP=re.compile(r'    if \((.*)\) \{ c->eip = 0x[0-9a-f]+u; recomp_jump\(c, (0x[0-9a-f]+)u\); return; \}.*\n'
                r'    c->eip = 0x[0-9a-f]+u; recomp_jump\(c, (0x[0-9a-f]+)u\); return;\n}\n')


def analyze(body):
    # Only operate on the pinned translation. Reject new instruction forms.
    ops=re.findall(r'/\* [0-9a-f]{8} ([A-Z]+)',body)
    require(ops and ops[-1] in {'JE','JNE','JB','JBE'} and
            set(ops[:-1])<={'MOV','TEST','CMP','AND','INC'},'unsupported prefix opcode')
    jump=JUMP.search(body)
    require(jump and jump.end()==len(body),'expected two conditional exits')
    work=body[body.index('{\n')+2:jump.start()]
    require(not re.search('recomp_|return|goto|if \\(',work),'not straight-line work')
    # CMP [reg+offset],imm may bind the address before the single load.
    if 'ad_' in work:
        addr=re.findall(r'uint32_t ad_ = ('+ADDRESS+r');',work)
        require(len(addr)==1 and work.count('ad_')==2,'unrecognized temporary address')
        work=work.replace('uint32_t ad_ = '+addr[0]+';','').replace('ad_',addr[0])
    reads=LOAD.findall(work)
    stores=STORE.findall(work)
    require(len(reads)+len(stores)==len(re.findall(r'\b(?:rd|wr)\w*\(',work)),
            'unbounded access')
    flags=re.findall(r'c->eflags_([a-z]+) = ',work)
    used=re.findall(r'c->eflags_([a-z]+)',jump[1])
    require(len(flags)==work.count('c->eflags_') and used and set(used)<=set(flags),
            'uninitialized arithmetic flags')
    return work,jump.groups(),reads,stores


def emit(funcs,path,*,profile=False):
    require(len(path)>=3 and list(path)==sorted(set(path)) and path[0]>>9==path[-1]>>9,
            'expected forward path in one region')
    changed=set()
    spans={}
    read_bases=set()
    steps=[]
    writes=[]
    for i,pc in enumerate(path):
        work,(cond,yes,no),reads,stores=analyze(funcs[pc])
        # The address guards refer to incoming registers, so even a base
        # changed earlier within this very block is disallowed.
        assigned=set(re.findall(r'c->r\[(\d)\] = ',work))
        for j,(bits,addr) in enumerate(reads+[('32',a) for a,_ in stores]):
            base,offset=addr[1:-1].split(' + ') if addr.startswith('(') else ('0u',addr)
            offset=int(offset[:-1],16)
            require(offset+int(bits)//8<=12<<20,'excessive displacement')
            if j<len(reads):
                read_bases.add(base)
            require(base=='0u' or re.fullmatch(r'c->r\[\d\]',base) and
                    base[5] not in changed|assigned,'unstable address')
            lo,hi=spans.get(base,(offset,0))
            spans[base]=min(lo,offset),max(hi,offset+int(bits)//8)
        if i==len(path)-1:
            # Never suppress the actual flag calculation at an observable exit.
            require(' CMP ' in work and all('c->eflags_'+flag+' = ' in work
                    for flag in ('cf','pf','af','zf','sf','of')),'incomplete final flags')
            break
        changed.update(assigned)
        following=path[i+1]
        require(following in (int(yes,16),int(no,16)),'non-adjacent prefix')
        if stores:
            require(not writes and len(stores)==1,'multiple staged stores')
            writes+=stores
            work=STORE.sub(r'pending=\2;',work)
        stop=f'!({cond})' if following==int(yes,16) else cond
        steps.append((work+f'    if ({stop}) break;\n').replace('c->','scratch.'))
    guards=[f'left>={len(steps)}','!reob_fault','!(g_watch_len|g_dirty_count|recomp_frame_watch)',
            'g_mem==arena']
    for base,(lo,hi) in spans.items():
        guards.extend([f'{base}+{lo}u>=GUEST_NULL_LIMIT',f'{base}<=sizeof(arena)-{hi}u'])
    if writes:
        # A single delayed write is allowed only when disjoint from every
        # load, including later loads feeding the branch predicate.
        dest,_=writes[0]
        require(dest.startswith('(') and dest[1:-1].split(' + ')[0] not in read_bases,
                'shared store and load base')
        for base in sorted(read_bases):
            lo,hi=spans[base]
            guards.append(f'({dest}+4u<={base}+{lo}u || {dest}>={base}+{hi}u)')
    lines=['    if ('+' && '.join(guards)+') do {','        X86 scratch;']
    if writes:
        lines.append('        uint32_t pending;')
    registers=sorted(set(re.findall(r'scratch\.r\[(\d)\]',''.join(steps))))
    lines.extend(f'        scratch.r[{r}]=c->r[{r}];' for r in registers)
    lines+=steps
    if writes:
        lines.append(f'        wr32({writes[0][0]},pending);')
    lines.extend(f'        c->r[{r}]=scratch.r[{r}];' for r in sorted(changed))
    if profile:
        lines.append('        ++hits;')
    lines+=['        left-='+str(len(steps))+';',f'        goto L_{path[-1]:08x};','    } while(false);\n']
    return '\n'.join(lines)


def select(funcs,train):
    rows={}
    for pc,body in funcs.items():
        try:
            _,(_,yes,no),_,_=analyze(body)
        except ValueError:
            continue
        rows[pc]=dict(exit='branch',targets=[hex(int(t,16)-0x400000) for t in (yes,no)])
    for path in chains(rows,train):
        # A comparatively rare final condition can split a high-frequency
        # success case. Stop before the first such falloff in the training data.
        for j in range(2,len(path)):
            if 2*train[path[j]]<train[path[j-1]]:
                path=path[:j]
                break
        if len(path)<3:
            continue
        try:
            emit(funcs,path)
        except ValueError:
            continue
        yield tuple(path)


def source(root):
    cpp=root/'regions.cpp'
    require(sha(cpp)=='aab7b74c1d8ed0888bfece65d3982da1bb73039ccdd2410907ba0d81d597cbf1' and
            sha(root/'include/x86.h')=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'unexpected conditional translation')
    raw=cpp.read_text()
    funcs=definitions(raw,HEADER)
    zones=definitions(raw,ZONE)
    text=[raw.split('#include <bit>')[0],Path(__file__).with_suffix('.inc').read_text()]
    cases=[]
    require(sha(SAMPLE)==DIGEST,'changed training data')
    train={p:n for p,n,_ in json.loads(SAMPLE.read_bytes())['ordinary']['counts']}
    paths=tuple(select(funcs,train))
    require(paths==PATHS,'recheck fixture coverage')
    for path in paths:
        selected=set(path)
        if path[0]==0x933a4e:
            selected.update([0x933ac4,0x933af3,0x933af8])
        base=path[0]&~511
        zone=zones[base]
        pieces=[]
        for m in re.finditer(r'    case (0x[0-9a-f]+)u:.*?        return true;\n',zone,re.S):
            pc=int(m[1],16)
            if pc not in selected:
                continue
            text.append(funcs[pc])
            # Suspend at the first unextracted target. This includes every
            # dynamic COM target after the real CALL has pushed its frame.
            pieces.append(''.join(line for line in m[0].splitlines(True) if
                'goto L_' not in line or int(line.split('goto L_')[1][:8],16) in selected))
        require(len(pieces)==len(selected),'missing branch')
        original=zone.split('    case ')[0]+''.join(pieces)+'    default: return false;\n    }\n}\n'
        label=f'    L_{path[0]:08x}:\n'
        require(original.count(label)==1,'missing label')
        old=f'zone_{base:08x}'
        new='trial_'+old
        text.extend([original,original.replace(old,new).replace(label,label+emit(funcs,path,profile=True))])
        cases.append(f'case {base}: return (trial?{new}:{old})(&cpu,cpu.eip,left,prev);')
    return ''.join(text)+'''
static bool run(unsigned& left,bool trial) {
    switch(cpu.eip&~511u){
'''+'\n'.join(cases)+'''
    default: return false;
    }
}
extern "C" unsigned probe(unsigned rounds,unsigned budget,unsigned trial){
    const auto initial=cpu;
    hits=prev=0;
    unsigned remaining=0;
    for(unsigned i=0;i<rounds;i++){
        cpu=initial;
        remaining=budget;
        if(remaining && !reob_fault){
            --remaining;
            prev=cpu.eip;
            run(remaining,trial);
        }
    }
    return remaining;
}
'''


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--bench',action='store_true')
    args=cli.parse_args()
    root=ROOT/'generated/post'
    with TemporaryDirectory() as tmp:
        output=Path(tmp)/'prefix.wasm'
        subprocess.run(['em++','-std=c++20','-O2','-fno-exceptions','-mbulk-memory','--no-entry',
                        '-I'+str(root/'include'),'-sSTANDALONE_WASM','-Wl,--export=__stack_pointer',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_count,_reset,_dirty,_watch',
                        '-x','c++','-','-o',output],input=source(root),text=True,check=True)
        subprocess.run(['node',Path(__file__).with_suffix('.mjs'),output]+(['--bench'] if args.bench else []),
                       check=True)
