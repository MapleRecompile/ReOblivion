"""Emit a self-contained executable slice ending at the first host boundary."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import tempfile
from types import SimpleNamespace

from tools.analyze import pe
from tools.analyze.pe import BASE, ROOT, PROFILE, require
from tools.export.fp import PRELUDE, X87Adapter
from tools.export.initializers import emit as initializers

EXPORTS = ('guest capacity cpu_bytes regs module_count module_table initialize_sections '
           'bind_imports init_tls enter run last pc stop_reason flags st0 probe_version').split()
BOUNDARY = 0x5641dc
MAX_BLOCKS, MAX_BYTES = 2000, 1536*1024


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def save(path, data):
    path.write_text(json.dumps(data,sort_keys=True,indent=2)+'\n')


def file_map(root):
    return {p.relative_to(root).as_posix():sha(p) for p in sorted(root.rglob('*')) if p.is_file()}


def rows(path):
    # cfg.json is deliberately written with one record per line. Parse the
    # outer array's closing bracket independently from the last record.
    decoder=json.JSONDecoder()
    with path.open() as f:
        require(next(f)=='{"blocks":[\n', 'bad CFG header')
        for line in f:
            row,end=decoder.raw_decode(line)
            require(line[end:]==',\n' or line[end:]=='],\n','bad CFG row')
            yield row
            if line[end:]=='],\n':
                return
    raise ValueError('truncated CFG')


def choose(image):
    from tools.diff.run import BLOCKS, code
    path=ROOT/'analysis'/PROFILE/'cfg.json'
    baseline=json.loads((pe.REPORT/'scale.json').read_bytes())
    require(sha(path)==baseline['cfgSha256'],'unverified CFG, run A2 first')
    selected={}
    seeds={pe.ENTRY}
    for block in BLOCKS.values():
        code(image,block)
        seeds.add(block.rva)
    # Account for an independently verified leaf that has no known static caller.
    extra=BLOCKS['copy']
    r=extra.rva
    run=[]
    for n in extra.sizes:
        run.append([r,n])
        r+=n
    for start,ins,kind,targets,source in rows(path):
        if start<r and sum(ins[-1])>extra.rva:
            require(ins==run,'differential sample overlaps another CFG block')
        if start in seeds or 0x5620e0<=start<0x562120 or 0x5641bc<=start<0x5641e2 or start in (0x566478,0x1d30db):
            selected[start]=(ins,kind,targets)
    selected.setdefault(extra.rva,(run,'return',[]))
    require(seeds<=selected.keys(),'missing sample entry')
    return selected


def check_closed(selected):
    last=0
    for start,(run,kind,targets) in sorted(selected.items()):
        require(start>=last and start==run[0][0],'overlapping or misplaced block')
        last=sum(run[-1])
        if kind=='iat-call':
            require(run[-1][0]==BOUNDARY and targets==[0x5641e2],'unexpected host continuation')
        else:
            require(kind in ('branch','call','fallthrough','return','jump'),f'unhandled exit {kind}')
            require(all(r in selected for r in targets),f'unclosed transfer from {start:#x}')


HEADER = '''#include "layout.h"
#include "x86.h"
#include "intrinsics.h"
// The guest CALL already pushed the continuation. Transfer control to the
// outer dispatcher before the translator's synthetic fallthrough can run.
#define REOB_TRANSFER(ctx, va) do { uint32_t next_ = (va); (ctx)->eip = next_; return; } while (0)
#define recomp_call REOB_TRANSFER
#define recomp_shim_call REOB_TRANSFER
#define recomp_jump REOB_TRANSFER
#define recomp_return(ctx) do { return; } while (0)
''' + PRELUDE


def translate_units(out, image, kit, path, selected):
    from recompcore.translate import translate_block
    engine=kit.Translator(image,set(),SimpleNamespace(eager_flags=True,x87_direct=True))
    adapter=X87Adapter(path)
    mapping,units={},{}
    current=None
    for start,(run,kind,targets) in sorted(selected.items()):
        lines=adapter.adapt(translate_block(kit,engine,run))
        body='\n'.join(lines)+'\n'
        va=BASE+start
        # A self-loop in a one-block unit also consumes a dispatch budget.
        body=body.replace(f'RECOMP_BACKEDGE(c); goto L_{va:08x};', f'recomp_jump(c, {va:#x}u);')
        require('RECOMP_BACKEDGE' not in body and body.startswith(f'void fn_{va:08x}(') and not engine.unmodelled and
                not any(t in body for t in ('__builtin_trap','recomp_unmodelled','recomp_unknown')),
                f'unsupported translation {start:#x}')
        require(len(body.encode())+len(HEADER.encode())<=MAX_BYTES,'oversized block')
        if current is None or count>=MAX_BLOCKS or size+len(body.encode())>MAX_BYTES or page!=start>>16:
            page=start>>16
            current=f'src/blocks_{start:08x}.cpp'
            units[current]=[HEADER]
            size,count,line=len(HEADER.encode()),0,HEADER.count('\n')+1
        units[current].append(body)
        mapping[pe.hx(start)]=dict(unit=current,line=line,guestVA=pe.hx(va),entry=f'fn_{va:08x}',
                                  endRva=pe.hx(sum(run[-1])),exit=kind,targets=list(map(pe.hx,targets)))
        line+=body.count('\n')
        count+=1
        size+=len(body.encode())
    (out/'src').mkdir()
    for name,chunks in units.items():
        (out/name).write_text(''.join(chunks))
    save(out/'source-map.json',mapping)
    return adapter.counts


def dispatch(selected):
    pages={}
    lines=[]
    for r in sorted(selected):
        va=BASE+r
        pages.setdefault(va>>12,[]).append(va)
        lines.append(f'void fn_{va:08x}(X86*);')
    lines.extend(['static bool dispatch(X86* c, uint32_t va) {','    switch (va >> 12) {'])
    for page,vas in pages.items():
        lines.append(f'    case {page:#x}: switch (va) {{')
        for va in vas:
            lines.append(f'        case {va:#x}: fn_{va:08x}(c); return true;')
        lines.append('        default: return false; }')
    lines.extend(['    default: return false;','    }','}'])
    return '\n'.join(lines)+'\n'


def emit(out):
    image,kit,path=pe.load()
    selected=choose(image)
    check_closed(selected)
    initializers(out)
    from recompcore.runtime import x86_header
    include=out/'include'
    include.mkdir()
    (include/'x86.h').write_bytes(x86_header(path/'runtime/x86.h'))
    shutil.copyfile(path/'runtime/intrinsics.h',include/'intrinsics.h')
    for name in ('LICENSE','NOTICE'):
        shutil.copyfile(path/name,out/('kit-'+name))
    layout=json.loads((pe.CONFIG/'layout.json').read_bytes())
    imports=json.loads((pe.CONFIG/'imports.json').read_bytes())
    require([int(i['stubVA'],16) for i in imports]==[pe.SHIMS+16*i for i in range(len(imports))],
            'non-contiguous import stubs')
    stub=next(i for i in imports if i['name']=='GetVersionExA')
    require(int(stub['iatRva'],16)+BASE==0x9eb1b0,'unexpected first import')
    heap=layout['regions']['heap']['startVA']
    (include/'layout.h').write_text(f'''#pragma once
#define GUEST_SIZE {layout['guestBytes']}u
#define GUEST_HEAP_BASE {heap}u
static constexpr unsigned image_base={BASE}u, image_size={image.size}u, image_entry={BASE+pe.ENTRY}u;
static constexpr unsigned stub_base={pe.SHIMS}u, stub_end=stub_base+{len(imports)*16}u;
static constexpr unsigned return_sentinel=0x20000u;
''')
    shutil.copyfile(ROOT/'runtime/probe.cpp',out/'driver.cpp')
    (out/'dispatch.inc').write_text(dispatch(selected))
    adapted=translate_units(out,image,kit,path,selected)
    files=file_map(out)
    manifest=dict(schema=1,profile=PROFILE,scope='entry-through-first-host-call',blocks=len(selected),
                  files=files,sources=sorted(p for p in files if p.endswith('.cpp')),exports=EXPORTS,
                  firstHost=stub,hostContinuationRva=pe.hx(0x5641e2),fp=adapted,
                  executable=image.core_module.digest,core=(ROOT/'tools/recompcore.rev').read_text().strip(),
                  generator={name:sha(ROOT/name) for name in (
                      'tools/export/probe.py','tools/export/initializers.py','tools/export/fp.py',
                      'runtime/probe.cpp')})
    save(out/'manifest.json',manifest)
    return manifest


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,default=ROOT/'generated/client-next')
    args=cli.parse_args()
    dest=args.output.absolute()
    require(not dest.is_symlink(),'refuse symlink output')
    dest.parent.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory(dir=dest.parent) as work:
        a,b=Path(work)/'first',Path(work)/'second'
        a.mkdir()
        b.mkdir()
        result=emit(a)
        emit(b)
        require(file_map(a)==file_map(b),'non-deterministic export')
        if dest.exists():
            require(dest.is_dir() and not any(p.is_symlink() for p in dest.rglob('*')) and
                    file_map(dest)==file_map(a),'different output exists, choose a fresh directory')
        else:
            a.rename(dest)
    print('repeatable snapshot',result['blocks'],'blocks',sha(dest/'manifest.json'))


if __name__=='__main__':
    main()
