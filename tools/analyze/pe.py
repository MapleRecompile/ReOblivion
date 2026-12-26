"""Validate the pinned PE against two independent mappings before lifting any code."""
import argparse
from collections import Counter
import hashlib
import json
import struct

import pefile

from tools.core_loader import ROOT, PROFILE, translator, verify_files

CONFIG = ROOT/'profiles'/PROFILE
REPORT = ROOT/'reports'/PROFILE
EXE = ROOT/'build/input'/PROFILE/'Oblivion.exe'
BASE, ENTRY, SIZE = 0x400000, 0x5641bc, 0x759000
SHIMS = 0xc00000


def hx(n):
    return f'0x{n:08X}'


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def load():
    record = json.loads((CONFIG/'inputs.lock.json').read_bytes())['files']['oblivion.exe']
    require(record['role'] == 'translationInputs', 'unapproved module')
    verify_files(EXE.parent, {EXE.name: record['sha256']})
    kit, path = translator()
    from recompcore.pe import load_image
    image = load_image(kit, EXE)
    require(image.core_module.digest == record['sha256'], 'executable changed during mapping')
    return image, kit, path


def check_spans(ranges, limit):
    from recompcore.sections import SectionIndex
    for start, length, name in ranges:
        require(0 <= start < start+length <= limit, f'{name} outside allocation')
    return SectionIndex(ranges)


def layout(base, size, stack, arena=512):
    require(base == BASE, 'no relocations for a changed base')
    require(arena in (512, 768, 1024), 'unsupported arena')
    end = arena << 20
    # One allocator owns the heap. Reserve fixed slots for 32 guest threads.
    ranges = [(0, 0x10000, 'nullGuard'), (base, size, EXE.name),
              (SHIMS, 0x100000, 'imports'), (0xd00000, 0x100000, 'callbacks'),
              (0xe00000, 0x200000, 'tebTls'), (0x1000000, 0x4000000, 'virtualAlloc'),
              (0x5000000, 0x4000000, 'stacks'), (0x9000000, end-0x9000000, 'heap')]
    check_spans(ranges, end)
    require(0 < stack <= 0x200000 - 0x1000, 'stack guard collision')
    return dict(guestBytes=end, hostControl='outside-guest', heapOwner='host',
                threadSlots=32, stackStride=0x200000, stackGuard=0x1000,
                stackReserve=stack, tebTlsStride=0x10000,
                regions={name: dict(startVA=hx(a), endVA=hx(a+n)) for a,n,name in ranges})


def tls_info(data, base, tls, index, expect_empty=False):
    a, b = tls.StartAddressOfRawData, tls.EndAddressOfRawData
    slot, head = tls.AddressOfIndex, tls.AddressOfCallBacks
    def check(va, n, perm):
        require(base <= va < va+n <= base+len(data), 'truncated TLS')
        sec = index.owner(va)
        require(sec == index.owner(va+n-1) and perm in sec[1], 'bad TLS range or permissions')
    check(a, b-a, 'r')
    require(b-a + tls.SizeOfZeroFill <= 0x8000, 'TLS template exceeds thread slot')
    check(slot, 4, 'w')
    callbacks = []
    if head:
        cursor = head
        while True:
            check(cursor, 4, 'r')
            ptr, = struct.unpack_from('<I', data, cursor-base)
            if not ptr:
                break
            check(ptr, 1, 'x')
            callbacks.append(hx(ptr-base))
            cursor += 4
    if expect_empty:
        require(head and not callbacks, 'expected empty TLS callback array')
    return dict(startRva=hx(a-base), endRva=hx(b-base), indexRva=hx(slot-base),
                callbackArrayRva=hx(head-base) if head else None, callbacks=callbacks,
                zeroFill=tls.SizeOfZeroFill, sha256=hashlib.sha256(data[a-base:b-base]).hexdigest())


def import_table(rows, named, base, iat):
    from recompcore.registry import startup_contracts, bf_contracts
    start, bf = startup_contracts(), bf_contracts()
    require(len({r for r,_,_ in rows}) == len(rows), 'duplicate IAT slot')
    require([(dll.lower(),s) for _,dll,s in rows if type(s) is int] == [('dsound.dll',11)],
            'expected DSOUND ordinal 11')
    require({base+r:s for r,_,s in rows if isinstance(s,str)} == named, 'named imports disagree')
    result = []
    for pos,(r,dll,s) in enumerate(sorted(rows)):
        require(r%4 == 0 and iat.VirtualAddress <= r <= iat.VirtualAddress+iat.Size-4,
                'slot outside IAT')
        dll = dll.lower()
        key = (dll,s)
        c = bf.get(key) or start.get(key)
        strategy = {'binkw32.dll':'media', 'd3dx9_27.dll':'d3dx'}.get(dll,'win32')
        result.append(dict(iatRva=hx(r), stubVA=hx(SHIMS+16*pos), dll=dll,
                           name=s if isinstance(s,str) else None, ordinal=s if type(s) is int else None,
                           callingConvention=c.convention if c else None, stackWords=c.words if c else None,
                           strategy=strategy, startupCandidate=key in start, bfCandidate=key in bf,
                           status='unverified'))
    return result


def inspect():
    image, _, _ = load()
    from recompcore.pe import imports, exports, highlow
    pe = pefile.PE(str(EXE))
    h = pe.OPTIONAL_HEADER
    base = h.ImageBase
    require(pe.DOS_HEADER.e_magic == 0x5a4d and pe.NT_HEADERS.Signature == 0x4550 and
            pe.FILE_HEADER.Machine == 0x14c and h.Magic == 0x10b, 'expected i386 PE32')
    require((base,h.AddressOfEntryPoint,h.SizeOfImage) == (BASE,ENTRY,SIZE) and
            (image.base,image.size) == (BASE,SIZE), 'unexpected image layout')
    require(not exports(pe) and not getattr(pe,'DIRECTORY_ENTRY_DELAY_IMPORT',None)
            and not any(image.reloc_dir) and not list(highlow(image)), 'unexpected dynamic metadata')
    sections, virtual, physical = [], [(0,h.SizeOfHeaders,'headers')], [(0,h.SizeOfHeaders,'headers')]
    for s in pe.sections:
        name = s.Name.rstrip(b'\0').decode()
        r, n, raw, offset = s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData, s.PointerToRawData
        require(r%h.SectionAlignment == 0 and offset%h.FileAlignment == 0, 'misaligned section')
        virtual.append((r,max(n,raw),name))
        if raw:
            physical.append((offset,raw,name))
        perm = ''.join(p for p,flag in [('r',0x40000000),('w',0x80000000),('x',0x20000000)]
                       if s.Characteristics & flag)
        sections.append(dict(name=name,rva=hx(r),virtualSize=n,rawSize=raw,fileOffset=offset,permissions=perm))
    check_spans(virtual,SIZE)
    check_spans(physical,EXE.stat().st_size)
    index = check_spans([(base+int(s['rva'],16),s['virtualSize'],(s['name'],s['permissions']))
                         for s in sections],base+SIZE)
    require(index.owner(base+ENTRY)[0]=='.text', 'entry outside text')
    for s in sections:
        r = int(s['rva'],16)
        for loc in (r, r+s['virtualSize']-1):
            require(image.core_module.rva(image.core_module.va(loc)) == loc, 'address mismatch')
        if s['rawSize']:
            require(pe.get_offset_from_rva(r+s['rawSize']-1)==s['fileOffset']+s['rawSize']-1,
                    'bad raw mapping')
    require(pe.get_memory_mapped_image().ljust(SIZE,b'\0') == image.data, 'mapping disagreement')
    dirs = {}
    for d in h.DATA_DIRECTORY:
        if d.Size:
            r = d.VirtualAddress
            require(index.owner(base+r) == index.owner(base+r+d.Size-1), 'unmapped PE directory')
            dirs[d.name.removeprefix('IMAGE_DIRECTORY_ENTRY_')] = dict(rva=hx(r),bytes=d.Size)
    require(set(dirs)=={'IMPORT','RESOURCE','DEBUG','TLS','LOAD_CONFIG','IAT'}, 'different PE directories')
    tls = tls_info(image.data,base,pe.DIRECTORY_ENTRY_TLS.struct,index,True)
    require(tuple(int(tls[k],16)+base for k in ('startRva','endRva','indexRva','callbackArrayRva'))
            == (0xb56000,0xb561b8,0xb54440,0xaae8f8), 'unexpected TLS layout')
    table = import_table(imports(pe,base),image.iat_names,base,h.DATA_DIRECTORY[12])
    require(len(pe.DIRECTORY_ENTRY_IMPORT)==14 and len(table)==227, 'unexpected import count')
    strings = pe.FileInfo[0][0].StringTable[0].entries
    fixed = pe.VS_FIXEDFILEINFO[0]
    version = '.'.join(str(v) for d in [fixed.FileVersionMS,fixed.FileVersionLS] for v in (d>>16,d&65535))
    module = dict(name=EXE.name, sha256=image.core_module.digest, preferredBase=hx(base),
                  mappedBase=hx(base), size=SIZE, entryRva=hx(ENTRY), strategy='translate',
                  fixedFileVersion=version, fileVersion=strings[b'FileVersion'].decode(),
                  productVersion=strings[b'ProductVersion'].decode())
    cfg = pe.DIRECTORY_ENTRY_LOAD_CONFIG.struct
    handlers = cfg.SEHandlerTable-base
    n = cfg.SEHandlerCount
    require(0 <= handlers < handlers+n*4 <= SIZE, 'invalid SafeSEH table')
    seh = struct.unpack_from(f'<{n}I',image.data,handlers)
    require(all('x' in index.owner(base+r)[1] for r in seh), 'non-executable SafeSEH')
    report = dict(profile=PROFILE, module=module, directories=dirs, stackCommit=h.SizeOfStackCommit,
                  safeSEH=dict(tableRva=hx(handlers),count=n), securityCookieRva=hx(cfg.SecurityCookie-base),
                  imports=len(table), byDll=Counter(i['dll'] for i in table), named=len(image.iat_names),
                  startupCandidates=sum(i['startupCandidate'] for i in table),
                  bfCandidates=sum(i['bfCandidate'] for i in table), highlow=0, exports=0, delayImports=0,
                  mappedSha256=hashlib.sha256(image.data).hexdigest())
    return {CONFIG/'modules.json':[module], CONFIG/'layout.json':layout(base,SIZE,h.SizeOfStackReserve),
            CONFIG/'imports.json':table, CONFIG/'sections.json':sections, CONFIG/'tls.json':tls,
            REPORT/'pe.json':report}


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--write', action='store_true', help='regenerate profile metadata')
    args = cli.parse_args()
    for path, data in inspect().items():
        content = json.dumps(data, indent=2, sort_keys=True)+'\n'
        if args.write:
            path.write_text(content)
        else:
            require(path.read_text()==content, 'stale metadata '+path.name)
    print(PROFILE, 'mapped image identical, 14 DLLs, 227 slots including DSOUND #11, empty TLS callbacks')


if __name__=='__main__':
    main()
