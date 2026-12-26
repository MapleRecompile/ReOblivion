"""Export private, compile-time guest data from a verified A1 mapping."""
import hashlib
import json
from pathlib import Path
import struct

from tools.analyze import pe

VECTOR = 0x2000
TEMPLATE = 0x8000
ESCAPES = tuple(f'\\x{n:02x}' for n in range(256))


def sha(data):
    return hashlib.sha256(data).hexdigest()


def constants(stream, va, data):
    # Keep each adjacent string sequence below 32 KiB, never copy its terminator.
    for i in range(0, len(data), 16384):
        part = data[i:i + 16384]
        stream.write(f'    __builtin_memcpy(guest + {va+i:#x},\n')
        for j in range(0, len(part), 64):
            stream.write('        "' + ''.join(map(ESCAPES.__getitem__, part[j:j+64])) + '"\n')
        stream.write(f'        , {len(part)});\n')


def stage(data, spans):
    return dict(sha256=sha(data), sections={
        name: sha(data[start:start+size]) for name, start, size, _ in spans
    })


def emit(output: Path):
    image, _, _ = pe.load()
    # Refuse stale A1 artifacts, including names, ordinal imports and callback arrays.
    metadata = {}
    for path, expected in pe.inspect().items():
        actual = json.loads(path.read_bytes())
        pe.require(actual == expected, 'stale A1 metadata: ' + path.name)
        metadata[path.stem] = actual
    module, = metadata['modules']
    layout, tls = metadata['layout'], metadata['tls']
    base, size = image.base, module['size']
    header = pe.pefile.PE(str(pe.EXE), fast_load=True).OPTIONAL_HEADER.SizeOfHeaders
    spans = [('headers', 0, header, header)] + [
        (s['name'], int(s['rva'], 16), max(s['virtualSize'], s['rawSize']), s['rawSize'])
        for s in metadata['sections']]
    reconstructed = bytearray(size)
    for _, start, _, raw in spans:
        reconstructed[start:start+raw] = image.data[start:start+raw]
    pe.require(reconstructed == image.data and sha(reconstructed) == metadata['pe']['mappedSha256'],
               'constant spans do not reconstruct mapped image')
    stages = dict(initialize=stage(reconstructed, spans))

    imports = []
    for entry in metadata['imports']:
        pos = int(entry['iatRva'], 16)
        target = int(entry['stubVA'], 16)
        struct.pack_into('<I', reconstructed, pos, target)
        imports.append([base+pos, target])
    stages['bind'] = stage(reconstructed, spans)

    index, start, end = (int(tls[key], 16) for key in ('indexRva', 'startRva', 'endRva'))
    template = reconstructed[start:end]
    pe.require(sha(template) == tls['sha256'] and not tls['callbacks'], 'unsupported TLS')
    struct.pack_into('<I', reconstructed, index, 0)  # sole translated module
    stages['tls'] = stage(reconstructed, spans)
    teb_start = int(layout['regions']['tebTls']['startVA'], 16)
    stacks = int(layout['regions']['stacks']['startVA'], 16)
    stride = layout['tebTlsStride']
    threads = []
    for slot in range(layout['threadSlots']):
        teb = teb_start + slot * stride
        top = stacks + (slot + 1) * layout['stackStride']
        block = bytearray(stride)
        struct.pack_into('<III', block, 0, 0xffffffff, top, top - layout['stackReserve'])
        struct.pack_into('<I', block, 0x18, teb)
        struct.pack_into('<I', block, 0x2c, teb + VECTOR)
        struct.pack_into('<I', block, VECTOR, teb + TEMPLATE)
        block[TEMPLATE:TEMPLATE+len(template)] = template
        threads.append(dict(teb=teb, stackBase=top, sha256=sha(block)))

    manifest = dict(schema=1, module=module, layout=layout, stages=stages, imports=imports,
                    sections=[dict(name=n, rva=r, size=v, rawSize=b) for n, r, v, b in spans],
                    tls=dict(indexVA=base+index, vectorOffset=VECTOR, templateOffset=TEMPLATE,
                             templateVA=base+start, bytes=len(template), zeroFill=tls['zeroFill'],
                             sha256=tls['sha256'], threads=threads))
    out = output / 'initializers'
    out.mkdir(parents=True)
    for filename, rows in [('modules.inc', spans[:1]), ('sections.inc', spans[1:])]:
        with (out / filename).open('w', encoding='ascii') as stream:
            for name, rva, _, raw in rows:
                stream.write(f'    // {name}\n')
                constants(stream, base+rva, image.data[rva:rva+raw])
    (out / 'initializers.h').write_text('''#pragma once
extern "C" {
void reob_initialize(unsigned char* guest);
void reob_bind(unsigned char* guest);
unsigned reob_tls(unsigned char* guest, unsigned slot);
}
''')
    writes = ''.join(f'    store(guest, {va:#x}, {target:#x});\n' for va, target in imports)
    (out / 'initializers.cpp').write_text(f'''#include "initializers.h"

static void store(unsigned char* guest, unsigned va, unsigned value) {{
    static_assert(sizeof(value) == 4);
    __builtin_memcpy(guest + va, &value, 4);
}}

void reob_initialize(unsigned char* guest) {{
    __builtin_memset(guest + {base:#x}, 0, {size:#x});
#include "modules.inc"
#include "sections.inc"
}}

void reob_bind(unsigned char* guest) {{
{writes}}}

unsigned reob_tls(unsigned char* guest, unsigned slot) {{
    if (slot >= {len(threads)}) return 0;
    const unsigned teb = {teb_start:#x} + slot * {stride:#x};
    const unsigned stack = {stacks:#x} + (slot + 1) * {layout['stackStride']:#x};
    __builtin_memset(guest + teb, 0, {stride:#x});
    store(guest, {base+index:#x}, 0);
    store(guest, teb, 0xffffffffu);
    store(guest, teb + 4, stack);
    store(guest, teb + 8, stack - {layout['stackReserve']:#x});
    store(guest, teb + 0x18, teb);
    store(guest, teb + 0x2c, teb + {VECTOR:#x});
    store(guest, teb + {VECTOR:#x}, teb + {TEMPLATE:#x});
    __builtin_memcpy(guest + teb + {TEMPLATE:#x}, guest + {base+start:#x}, {len(template)});
    return teb;
}}
''')
    (out / 'initializers.json').write_text(json.dumps(manifest, indent=2, sort_keys=True) + '\n')
    return manifest
