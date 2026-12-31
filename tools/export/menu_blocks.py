"""Build the additional shader tier, Options menu and mouse spring blocks for existing 418733-block player trials."""
import base64
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.core_loader import ROOT
from tools.build_client import sha, snapshot

OLD='9b46b6fee61617ea4f83c03427c53787bd51b89b5b4cbe714f3192e372092778'
NEW='4a3c125a8cff120b966810efb588174b9d87cf511db2a9fe0da2da49e87662a4'
MODULE='6398e53699a950dcbd6d98e973ddfd7cbfd3cf12aa2998a9346ffd600e6b3318'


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
    functions=[]
    for addr in extra:
        row,=json.loads('{'+rows[addr].rstrip().rstrip(',')+'}').values()
        unit=row['unit']
        if unit not in units:
            units[unit]=(new/unit).read_text().splitlines()
        lines=units[unit]
        i=row['line']-1
        require(lines[i].startswith(f'__attribute__((noinline)) void fn_{addr:08x}('),'wrong menu block')
        functions.extend(lines[i:lines.index('}',i+1)+1])
    from tools.export.mouse_spring import spring_blocks
    for address,code in spring_blocks(new,rows):
        extra.append(address)
        functions.append(code)
    preamble=lines[:lines.index('void reob_stop(X86*,unsigned,unsigned);')+1]
    # Only the interactive build runs this module. Watchpoints are disabled.
    # Keep its sole mutable global outside the imported engine memory.
    header=(new/'include/x86.h').read_text().replace('extern uint8_t *g_mem;',
        'static uint8_t * __attribute__((address_space(1))) g_mem;')
    for name in ('g_watch_len','g_dirty_count'):
        header=header.replace(f'extern uint32_t {name};',f'static constexpr uint32_t {name}=0;')
    (work/'x86.h').write_text(header)
    dispatch=['extern "C" int menu(X86* c, uint8_t *base) { g_mem=base; switch (c->eip) {']
    dispatch.extend(f'case {a}: fn_{a:08x}(c); return 1;' for a in extra)
    (work/'menu.cpp').write_text('\n'.join(preamble+functions+dispatch+['default: return 0;}}']))


def build_menu(source,include,work):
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
