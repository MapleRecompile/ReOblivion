"""Export every known CFG block to a separate local candidate. No host fallback."""
import argparse
from collections import Counter
import hashlib
import json
import re
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze import pe
from tools.analyze.pe import BASE, ROOT, PROFILE, require
from tools.export import probe
from tools.export.extended import translator
from tools.export.fp import X87Adapter


def controlled(kit, image, stops):
    """Keep guest traps and missing host services explicit at the original PC."""
    engine=translator(kit,image)
    original=engine._emit
    def emit(fn,i,ins,m,nxt,live):
        reason={'INT3':5,'RDTSC':6,'CPUID':7}.get(m)
        if reason is None:
            body=original(fn,i,ins,m,nxt,live)
            if any('recomp_seh_frame_' in line for line in body):
                reason=8
            else:
                if m in ('DIV','IDIV'):
                    body.append('if (reob_fault) return;')
                return body
        stops[pe.hx(ins.addr-BASE)]=reason
        return [f'reob_stop(c,{reason}u,{ins.addr:#x}u); return;']
    # A jump table is guest data. Read the actual target and require that
    # the next dispatch find it in the reviewed CFG, even for a local jump.
    def indirect(fn,i,ins,op):
        return [f'uint32_t t_ = {kit.read_op(op,32)};', 'recomp_jump(c,t_); return;']
    engine.emit_indirect_jump=indirect
    engine._emit=emit
    return engine


HEADER=probe.HEADER+'''
extern unsigned reob_fault;
void reob_stop(X86*,unsigned,unsigned);
'''
FAULT_SUPPORT='''
unsigned reob_fault;
void reob_stop(X86* c,unsigned code,unsigned addr) {
    reob_fault = code;
    c->eip = addr;
}
void recomp_div_error(X86* c, uint32_t addr) { reob_stop(c, 9, addr); }
void recomp_unknown_call(X86* c, uint32_t addr) { reob_stop(c, 10, addr); }
'''


def driver():
    source=(ROOT/'runtime/probe.cpp').read_text()
    source=source.replace('static X86 cpu;',FAULT_SUPPORT+'\nstatic X86 cpu;')
    source=source.replace('    cpu = {};','    reob_fault = 0;\n    cpu = {};')
    source=source.replace('    while (budget--) {','    if (reob_fault) return reob_fault;\n    while (budget--) {')
    source=source.replace('return reason = UnmappedPC;',
                     'return reason = UnmappedPC;\n        if (reob_fault) return reason = Stop(reob_fault);')
    require('return reason = Stop(reob_fault)' in source,'unrecognized driver')
    return source


def finish_unit(out,name,parts,entries):
    # Each translation unit owns one short dispatch switch. The top-level
    # dispatcher only handles shard bounds, never a 277k-case switch.
    key=entries[0]
    wrapper=[f'bool unit_{key:08x}(X86* c, uint32_t va) {{','    switch (va) {']
    wrapper.extend(f'    case {va:#x}: fn_{va:08x}(c); return true;' for va in entries)
    wrapper+=['    default: return false;', '    }','}']
    content=''.join(parts)+'\n'.join(wrapper)+'\n'
    require(len(content.encode())<=probe.MAX_BYTES,'oversized shard')
    (out/name).write_text(content)
    return key


def dispatch(keys):
    require(keys and keys==sorted(set(keys)),'invalid shard keys')
    lines=[f'bool unit_{key:08x}(X86*, uint32_t);' for key in keys]
    lines+=['static bool dispatch(X86* c, uint32_t va) {',
            '    struct Unit { uint32_t start; bool (*run)(X86*,uint32_t); };',
            '    static const Unit units[] = {']
    lines.extend(f'        {{{key:#x}u,unit_{key:08x}}},' for key in keys)
    lines+=['    };', '    unsigned lo=0, hi=sizeof(units)/sizeof(units[0]);',
            '    while (lo<hi) {', '        unsigned mid=lo+(hi-lo)/2;',
            '        if (units[mid].start<=va) lo=mid+1; else hi=mid;', '    }',
            '    return lo && units[lo-1].run(c,va);','}']
    return '\n'.join(lines)+'\n'


def ordered_rows(path, sample):
    # The verified independent copy fixture has no incoming edge in the initial scan.
    previous=0
    extra=0xf00b0
    run,kind,targets=sample[extra]
    for start,ins,exit_kind,edges,_ in probe.rows(path):
        if extra is not None and start>extra:
            require(previous<=extra and sum(run[-1])<=start,'overlapping sample')
            yield extra,run,kind,targets
            extra=None
        elif start==extra:
            require(ins==run,'different sample')
            extra=None
        require(start>=previous,'overlapping CFG entries')
        previous=sum(ins[-1])
        yield start,ins,exit_kind,edges


def export(out):
    # Reuse the exact initializer, layout and license generation of the pilot.
    pilot=probe.emit(out)
    for unit in (out/'src').glob('*.cpp'):
        unit.unlink()
    image,kit,path=pe.load()
    from recompcore.translate import translate_block
    cfg=ROOT/'analysis'/PROFILE/'cfg.json'
    selected=probe.choose(image)
    starts={r for r,_,_,_ in ordered_rows(cfg,selected)}
    require(set(selected)<=starts,'missing sample entries')
    stops={}
    engine=controlled(kit,image,stops)
    adapter=X87Adapter(path)
    units=[]
    entries=[]
    counts=Counter()
    digest=hashlib.sha256()
    iat={BASE+int(i['iatRva'],16):i['name'] for i in json.loads((pe.CONFIG/'imports.json').read_bytes())}
    with (out/'source-map.json').open('w') as mapping:
        mapping.write('{\n')
        for start,run,kind,edges in ordered_rows(cfg,selected):
            require(all(t in starts for t in edges),f'unclosed edge at {start:#x}')
            va=BASE+start
            body='\n'.join(adapter.adapt(translate_block(kit,engine,run)))+'\n'
            body=re.sub(r'RECOMP_BACKEDGE\(c\); goto L_([0-9a-f]{8});',
                        lambda m: 'recomp_jump(c, 0x'+m[1]+'u);',body)
            if 'recomp_unknown_call' in body:
                p=run[-1][0]
                addr=int.from_bytes(image.data[p+2:p+6],'little')
                require(kind=='iat-call' and not edges and iat.get(addr)=='ExitProcess','unexpected unknown call')
                counts['noreturnGuards']+=1
            if kind=='trap':
                require(stops.get(pe.hx(run[-1][0]))==5,'lost guest breakpoint')
            require(body.startswith(f'void fn_{va:08x}(') and not engine.unmodelled and
                    not any(t in body for t in ('__builtin_trap','recomp_unmodelled','recomp_unknown_jump',
                                                'RECOMP_BACKEDGE','setjmp(','TAIL_FN(')), f'unsupported block {va:#x}')
            body='__attribute__((noinline)) '+body
            n=len(body.encode())
            if entries and (len(entries)>=probe.MAX_BLOCKS or size+n+80>probe.MAX_BYTES or page!=start>>16):
                units.append(finish_unit(out,name,parts,entries))
                entries=[]
            if not entries:
                name=f'src/blocks_{start:08x}.cpp'
                parts=[HEADER]
                size,line,page=len(HEADER.encode())+256,HEADER.count('\n')+1,start>>16
            if counts['blocks']:
                mapping.write(',\n')
            row=dict(unit=name,line=line,guestVA=pe.hx(va),entry=f'fn_{va:08x}',
                     endRva=pe.hx(sum(run[-1])),exit=kind,targets=list(map(pe.hx,edges)))
            mapping.write(json.dumps(pe.hx(start))+':'+json.dumps(row,separators=(',',':')))
            digest.update(body.encode())
            parts.append(body)
            entries.append(va)
            line+=body.count('\n')
            size+=n+80
            counts['blocks']+=1
        mapping.write('\n}\n')
    units.append(finish_unit(out,name,parts,entries))
    require(counts['blocks']==len(starts) and counts['noreturnGuards']==5,'wrong code coverage')
    (out/'driver.cpp').write_text(driver())
    (out/'dispatch.inc').write_text(dispatch(units))
    probe.save(out/'stops.json',stops)
    pilot.update(scope='discovered-cfg',blocks=len(starts),shards=len(units),fp=adapter.counts,
                 cfgSha256=probe.sha(cfg),bodiesSha256=digest.hexdigest(),
                 stopsByReason=Counter(stops.values()),noreturnGuards=counts['noreturnGuards'])
    for filename in ('tools/export/bulk.py','tools/export/extended.py'):
        pilot['generator'][filename]=probe.sha(ROOT/filename)
    (out/'manifest.json').unlink()
    pilot['files']=probe.file_map(out)
    pilot['sources']=sorted(p for p in pilot['files'] if p.endswith('.cpp'))
    probe.save(out/'manifest.json',pilot)
    return pilot


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,default=ROOT/'generated/bulk-next')
    args=cli.parse_args()
    dest=args.output.absolute()
    require(not dest.is_symlink(),'symlink output')
    dest.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=dest.parent) as tmp:
        candidate=Path(tmp)/'new'
        candidate.mkdir()
        meta=export(candidate)
        if dest.exists():
            require(not any(p.is_symlink() for p in dest.rglob('*')) and
                    probe.file_map(candidate)==probe.file_map(dest),'different snapshot exists')
        else:
            candidate.rename(dest)
    print(meta['blocks'],meta['shards'],meta['stopsByReason'],probe.sha(dest/'manifest.json'))


if __name__=='__main__':
    main()
