"""Build the additional shader tier, Options, mouse spring, console and virtual blocks for existing 418733-block player trials."""
import base64
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.core_loader import ROOT
from tools.build_client import sha, snapshot

OLD='9b46b6fee61617ea4f83c03427c53787bd51b89b5b4cbe714f3192e372092778'
NEW='4a3c125a8cff120b966810efb588174b9d87cf511db2a9fe0da2da49e87662a4'
BLOCKS='fbcb186aeb5d9d90f5a63612d521b282642925e09e11c5f92492f6d46b2998ae'
MODULE='3a8d369e0dcc2a72c16c545fe6202247ee549ce88d89eaf49159a83b465b1936'


def entries(source,digest):
    from tools.analyze.pe import require
    require(snapshot(source)['files']['source-map.json']==digest,'wrong menu source map')
    with (source/'source-map.json').open() as stream:
        return {int(line[1:11],16)+0x400000:line for line in stream if line.startswith('"')}


def export_menu(old,new,work):
    from tools.analyze.pe import require
    # Keep pinned benchmark engines byte-identical. Extract only new entries
    # from the same generated units as a full build, never their old callers.
    original=entries(old,OLD).keys()
    rows=entries(new,NEW)
    extra=sorted(rows.keys()-original)
    require(len(extra)==332 and original<=rows.keys(),'unexpected menu coverage')
    units={}
    mapping={}
    functions=[]
    for addr in extra:
        row,=json.loads('{'+rows[addr].rstrip().rstrip(',')+'}').values()
        mapping[addr-0x400000]=(int(row['endRva'],16),row['exit'],[int(x,16) for x in row['targets']])
        unit=row['unit']
        if unit not in units:
            units[unit]=(new/unit).read_text().splitlines()
        lines=units[unit]
        i=row['line']-1
        require(lines[i].startswith(f'__attribute__((noinline)) void fn_{addr:08x}('),'wrong menu block')
        functions.extend(lines[i:lines.index('}',i+1)+1])
    from tools.export.supplement import supplemental_blocks
    for address,code in supplemental_blocks(new,rows,mapping):
        extra.append(address)
        functions.append(code)
    preamble=lines[:lines.index('void reob_stop(X86*,unsigned,unsigned);')+1]
    # Resolve the optional REP optimization with the exact scalar path.
    # Let the host report an x86 divide error at the original instruction.
    preamble[preamble.index('extern unsigned reob_fault;')] = """// Keep faults in a Wasm global and use x86.h's ordinary REP loops.
static unsigned __attribute__((address_space(1))) reob_fault;
int recomp_rep_bulk(X86*, uint32_t, int) { return 0; }
void recomp_div_error(X86* c, uint32_t pc) { c->eip=pc; reob_fault=9; }
void reob_stop(X86* c,unsigned code,unsigned pc) { c->eip=code==6 ? pc+2 : pc; reob_fault=code; }"""
    # Only the interactive build runs this module. Watchpoints are disabled.
    # Keep its mutable globals outside the imported engine memory.
    header=(new/'include/x86.h').read_text().replace('extern uint8_t *g_mem;',
        'static uint8_t * __attribute__((address_space(1))) g_mem;')
    for name in ('g_watch_len','g_dirty_count'):
        header=header.replace(f'extern uint32_t {name};',f'static constexpr uint32_t {name}=0;')
    (work/'x86.h').write_text(header)
    # Bound each Wasm function. A single sparse switch over all 14k PCs
    # can crash the optimizing compiler when it tiers up in V8.
    pages={}
    for addr in sorted(extra):
        pages.setdefault(addr>>12,[]).append(addr)
    dispatch=[]
    for page,addresses in pages.items():
        dispatch.append(f'static __attribute__((noinline)) int page_{page}(X86* c) {{ switch (c->eip) {{')
        dispatch.extend(f'case {a}: fn_{a:08x}(c); break;' for a in addresses)
        dispatch.append('default: return 0;} return reob_fault ? -int(reob_fault) : 1;}')
    dispatch.append('extern "C" int menu(X86* c, uint8_t *base) { g_mem=base; reob_fault=0; switch (c->eip>>12) {')
    dispatch.extend(f'case {page}: return page_{page}(c);' for page in pages)
    (work/'menu.cpp').write_text('\n'.join(preamble+functions+dispatch+['default: return 0;}}']))

    # Offline audits combine these RVAs with the sealed main-engine map.
    with (work/'blocks.jsonl').open('w') as stream:
        for start,(end,kind,edges) in sorted(mapping.items()):
            stream.write(json.dumps([start,end,kind,edges],separators=(',',':'))+'\n')


def build_menu(source,include,work):
    if sha(source/'blocks.jsonl')!=BLOCKS:
        raise ValueError('unverified supplemental map')
    ld=subprocess.check_output(['em++','-print-prog-name=wasm-ld'],text=True).strip()
    libc=subprocess.check_output(['em++','-print-file-name=libc.a'],text=True).strip()
    subprocess.run(['em++','-std=c++20','-O2','-mbulk-memory','-fno-exceptions','-I'+str(include),
                    '-c',str(source/'menu.cpp'),'-o','menu.o'],cwd=work,check=True)
    subprocess.run([ld,'--no-entry','--import-memory','-z','stack-size=0','--global-base=0',
                    '--strip-all','--export=menu','menu.o',libc,'-o','menu.wasm'],cwd=work,check=True)
    # The reviewed module imports only memory, has no data/start sections or
    # C stack, and exports a one-block dispatch using the supplied CPU pointer.
    if sha(work/'menu.wasm')!=MODULE:
        raise ValueError('unverified menu helper')
    return (work/'menu.wasm').read_bytes()


def compile_menu(old,new,work):
    export_menu(old,new,work)
    return build_menu(work,new/'include',work)


if __name__=='__main__':
    with TemporaryDirectory(dir=ROOT/'build') as folder:
        raw=compile_menu(ROOT/'generated/post',ROOT/'generated/video',Path(folder))
        dest=ROOT/'web/host/menu_blocks_local.mjs'
        module=Path(folder)/dest.name
        module.write_text("export default '"+base64.b64encode(raw).decode()+"';\n")
        module.replace(dest)
        print(dest,len(raw))
