"""Compare FLD/FUCOMPP variants with two original guest blocks in three small modules.

Run .venv/bin/python -m tools.perf.fpu_compare with em++ and Node available.
trial replaces the last FLD plus FUCOMPP. both retains the operands in locals
for both loads and commits only the final empty physical slots. Neither writes
guest memory. The wrapper takes the complete original path before the first
load on uncertain addresses. Re-emitting an inline cold suffix had different
CPU state at a Wasm bounds trap, so fallback and baseline call the same full
translated sequence. Compare all CPU bytes, last PC and traps at budgets 0..2.
Timing measures a fixed one- or two-block path, not full-game dispatch.
"""
import json
from hashlib import sha256
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT,require
from tools.build_client import sha
from tools.perf.walk_cpu import graph
from tools.perf.x87_shapes import ADDR

PAIR=re.compile(r'    fpush\(c, \(double\)rdf32\(('+ADDR+r')\)\);  /\* [\da-f]{8} FLD float ptr [^*\n]+ \*/\n'
                r'    \{   /\* [\da-f]{8} FU?COMPP \*/\n'
                r'        (fu?com)\(c, ST\(c, 0\), ST\(c, 1\)\);\n'
                r'        fdrop\(c\);\n        fdrop\(c\);\n    \}\n')
PCS=(0x700b8d,0x700ba2)


def replace(m):
    # Keep the load before any change. Even an empty physical slot retains its
    # rounded double. The older slot retains its integer payload, not exactness.
    return f'''    {{
        const double v=(double)rdf32({m[1]});
        const unsigned old=c->fpu_top&7u, slot=(old+7u)&7u;
        {m[2]}(c,v,c->st[old]);
        c->st[slot]=v;
        c->st_bits[slot]=0;
        c->st_exact[old]=c->st_exact[slot]=0;
        c->fpu_tag |= (3u<<(2*old)) | (3u<<(2*slot));
        c->fpu_top=(old+1u)&7u;
    }}
'''


PINS=('cf2fda13583c30538597ca98c9399b61a78be766f3207a8b4ea6bd4073da3736',
      '32f24d7b445080ed13a9f05d287cad3f811e546bb9599d80cb02c6ef6f3f5a8e')


def double_load(body,i):
    require(sha256(body.encode()).hexdigest()==PINS[i],'different double-load sequence')
    start=body.index('    fpush(')
    m=PAIR.search(body)
    middle=body[body.index('\n',start)+1:m.start()]
    # Both reads are range checked by the wrapper. The intervening
    # ADD ECX in the second pinned block cannot change the ESI base.
    return body[:start]+f'''    {{
        const double a=(double)rdf32(0xa60f94u);
{middle}        const double b=(double)rdf32({m[1]});
        const unsigned top=c->fpu_top&7u, x=(top+7u)&7u, y=(top+6u)&7u;
        fucom(c,b,a);
        c->st[x]=a; c->st[y]=b;
        c->st_bits[x]=c->st_bits[y]=0;
        c->st_exact[x]=c->st_exact[y]=0;
        c->fpu_tag |= (3u<<(2*x)) | (3u<<(2*y));
        c->fpu_top=top;
    }}
'''+body[m.end():]


def sample(version):
    source=ROOT/'generated/post'
    m=json.loads((source/'manifest.json').read_bytes())
    def read(name):
        require(m['files'][name]==sha(source/name),'wrong translation')
        return (source/name).read_text()
    head=read('regions.cpp').split('#include <bit>')[0]
    rows=graph(source,set(PCS))
    text=[head,'''extern "C" {
static X86 cpu;
static unsigned previous;
unsigned last(){return previous;}
static uint8_t arena[12<<20];
uint8_t *g_mem=arena;
void shift(unsigned offset){g_mem=arena+offset;}
unsigned regs(){return (unsigned)&cpu;}
unsigned guest(){return (unsigned)arena;}
unsigned bytes(){return sizeof(cpu);}
}
''']
    for i,pc in enumerate(PCS):
        row=rows[pc]
        lines=read(row['unit']).splitlines()
        start=row['line']-1
        original='\n'.join(lines[start:lines.index('}',start+1)+1])+'\n'
        require(row['entry']+'(' in original,'wrong helper')
        optimized,n=PAIR.subn(replace,original)
        require(n==1,'changed x87 pair')
        require(sha256(original.encode()).hexdigest()==PINS[i],'unexpected guest code')
        def helper(name,body):
            return body.replace(row['entry'],f'{name}_{i}').replace(
                '__attribute__((noinline))','__attribute__((always_inline)) static')
        text.append(helper('base',original))
        if version!='base':
            text.append(helper('fast',optimized if version=='trial' else double_load(original,i)))
    for name in (['base'] if version=='base' else ['base','fast']):
        text.append(f'''extern "C" __attribute__((noinline)) void {name}(X86 *c,unsigned budget) {{
    if (!budget) return;
    previous=0x700b8du;
    {name}_0(c);
    if (budget>1 && c->eip==0x700ba2u) {{
        previous=0x700ba2u;
        {name}_1(c);
    }}
}}
''')
    check='' if version=='base' else '''if (g_mem==arena && valid(ecx) && valid(cpu.r[6])) fast(&cpu,budget);
        else '''
    text.append(f'''static inline bool valid(unsigned addr) {{
    return addr>=GUEST_NULL_LIMIT && addr<=sizeof(arena)-0x118u;
}}
extern "C" void probe(unsigned n,unsigned budget) {{
    // Restore the first load address across timing iterations.
    const auto ecx=cpu.r[1];
    previous=0;
    for (unsigned i=0;i<n;i++) {{
        cpu.r[1]=ecx;
        {check}base(&cpu,budget);
    }}
}}
''')
    return ''.join(text)


def run():
    # Independent modules: the slow fallback must not add a call site to the
    # baseline, which could itself change the optimizer's inlining choices.
    with TemporaryDirectory() as tmp:
        paths=[]
        for version in ('base','trial','both'):
            path=Path(tmp)/(version+'.wasm')
            exported='_regs,_guest,_bytes,_last,_probe,_shift,_base'+(',_fast' if version!='base' else '')
            subprocess.run(['em++','-std=c++20','-O2','-mbulk-memory','-fno-exceptions',
                            '-I'+str(ROOT/'generated/post/include'),'--no-entry','-sSTANDALONE_WASM',
                            '-sEXPORTED_FUNCTIONS='+exported,'-x','c++','-','-o',path],
                           input=sample(version),text=True,check=True)
            paths.append(path)
        subprocess.run(['node',Path(__file__).with_suffix('.mjs'),*paths],check=True)


if __name__=='__main__':
    run()
