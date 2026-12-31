"""Lift the TES4 1.0.228 verified callbacks missing from the pinned player."""
import hashlib
import json
import re

from tools.analyze import pe
from tools.analyze.cfg import INTERIOR, throw_helper
from tools.analyze.evidence import word
from tools.export import bulk
from tools.export.fp import X87Adapter
from tools.export.console import console_commands, command_parsers
from tools.analyze.aot_gaps import TABLE_ENDS, audit, guarded_switch
from tools.export.refine import Extension, split_new_queries


def supplemental_blocks(source, rows, mapping):
    # The caller checks the complete source map digest before passing rows.
    image, kit, path = pe.load()
    from recompcore.translate import translate_block
    table = [word(image.data, 0x641b88 + i * 4) for i in range(7)]
    pe.require(table == [0x76e270, 0x465800, 0x76e320, 0x7dc610, 0x465800, 0x76e250, 0x76e2a0]
               and word(image.data, 0x36e1ad) == 0xa41b88, 'changed mouse spring action')
    imports = json.loads((pe.CONFIG / 'imports.json').read_bytes())
    graph = Extension(image, {int(i['iatRva'], 16): i['name'] for i in imports})
    graph.throw = throw_helper(image)
    graph.known = set()
    mapped = {}
    for address, row in rows.items():
        start = address - pe.BASE
        record, = json.loads('{'+row.rstrip().rstrip(',')+'}').values()
        end = int(record["endRva"],16)
        mapped[start] = (end, record['exit'], tuple(int(t,16) for t in record['targets']))
        graph.known.add(start)
        graph.leaders[start] = 1
        graph.sizes[start:end] = bytes([INTERIOR]) * (end - start)
    # Keep the groups in a stable order. Existing entries remain
    # destinations for direct calls, never new copies of the old blocks.
    def extend(targets, name, site, expected):
        for target in targets:
            graph.add(target, name, site)
        while graph.queue:
            graph.walk()
            graph.discover_switches(graph.switch_sites, guarded=guarded_switch)
        added = [block for block in graph.blocks() if block[0] not in graph.known]
        pe.require(len(added) == expected and not graph.gaps and not graph.rejected,
                   f'incomplete {name} translation: {len(added)} blocks, gaps {graph.gaps[:4]}, rejected {graph.rejected[:4]}')
        mapped.update({r:(sum(run[-1]),kind,edges) for r,run,kind,edges in added})
        graph.known.update(r for r, *_ in added)
        return added

    blocks = extend([table[i]-pe.BASE for i in (2, 3, 5, 6)], 'mouse-spring', 0x36e1ab, 42)
    blocks += extend(console_commands(image), 'console', 0x10cbc2, 3102)
    blocks += extend(command_parsers(image), 'command-parser', 0x6b6efc, 371)
    callbacks = [r for r in registered_callbacks(image,rows) if r not in graph.known]
    pe.require(len(callbacks) == 78, 'changed registered callback set')
    blocks += extend(callbacks, 'registered', 0x2e8000, 706)
    # Recompute each cohort from the sealed map and the previous round's
    # instructions. Never feed a trace or an arbitrary address list to CFG.
    pe.require(all(image.data.startswith(tag,addr) for addr,tag in TABLE_ENDS.items()),
               'changed table boundaries')
    for expected, digest in [
        (8567, '882adbbb704a71b897a7f1c81438c386bcf9d760b68fb1a3aff9d3ea62afec49'),
        (807, 'ab5900c2ba28bf33df4be7707e8dc02718e23a1dc81bb47ccb9f27cc0026c0ff'),
    ]:
        targets = virtual_entries(image, mapped)
        packed = b''.join(r.to_bytes(4,'little') for r in targets)
        pe.require(hashlib.sha256(packed).hexdigest() == digest, 'changed virtual entries')
        blocks += extend(targets, 'virtual', 0, expected)
    pe.require(not virtual_entries(image, mapped), 'additional virtual entries require review')
    # Startup registers magic effect factories with 0x677370. The
    # dispatcher at 0x67825b calls the selected factory indirectly.
    effects = []
    for pc in range(0x5c3000, 0x5c6900, 16):
        data = image.data[pc:pc+15]
        if (data[0] == 0x68 and data[5] == 0x68 and data[10] == 0xe8 and
                pc+15+int.from_bytes(data[11:15], 'little', signed=True) == 0x277370):
            effects.append(word(data, 1)-pe.BASE)
    pe.require(len(effects) == 23 and all(r not in graph.known for r in effects),
               'changed effect registration')
    for expected, digest in [
        (135, '1d8695b673457ef05602350a1a7598c490199a50792b1ad2f670586a53e5fcce'),
        (1999, '6e4caf5097a76e81172fc47005648e4c67924af3290bcd79d736252afc61ade4'),
        (32, 'bfd5576c19570438da2a421a65ce057252e8fe5666bc81e7e0c8db1c08192e86'),
    ]:
        packed = b''.join(r.to_bytes(4,'little') for r in effects)
        pe.require(hashlib.sha256(packed).hexdigest() == digest, 'changed magic effect entries')
        blocks += extend(effects, 'magic-effect', 0x27825b, expected)
        effects = virtual_entries(image, mapped)
    pe.require(not effects, 'additional magic effect callbacks require review')
    # The actor search passes this predicate to the cell visitor. Lift
    # the entire callback including both acceptance and rejection paths.
    pe.require(image.data[0x216378:0x21637d] == b'\x68\x60\x61\x61\x00' and
               image.data[0x216397:0x21639c] == b'\xe8\x14\xb8\xe2\xff',
               'changed actor search callback')
    blocks += extend([0x216160], 'actor-query', 0x216378, 62)
    # These are non-indexed tail calls through a vptr. Retain the guest
    # load and dispatch its actual result. Do not infer a fixed destination.
    tails = {pc+pe.BASE:operand for pc,operand in graph.indirect.items()
             if graph.edges[pc][0] == 'indirect-jump'}
    pe.require(len(graph.switches) == 24 and tails == {
        0x613fb5:'dword ptr [eax + 0x3c4]', 0x68c3bb:'dword ptr [edx + 0x9c]',
        0x68c6e5:'dword ptr [eax + 0x9c]',
        0x6e4fa0:'dword ptr [edx + 0x90]', 0x7b3fc2:'dword ptr [eax + 0x54]',
        0x7b45ae:'dword ptr [eax + 0x54]', 0x7c73e5:'dword ptr [eax]',
        0x7c74be:'dword ptr [edx + 8]', 0x7e7a36:'dword ptr [eax + 0x24]',
        0x7e7c44:'dword ptr [eax + 0x10]', 0x7e7cbe:'dword ptr [eax + 0x18]',
        0x7ff635:'dword ptr [eax + 0x10]', 0x809c38:'dword ptr [eax + 8]',
        0x809c48:'dword ptr [eax + 0xc]', 0x809fc5:'dword ptr [eax + 0xc]',
    } and graph.traps == {0x38cf0b:'int3'}, 'unexpected supplemental transfer')
    engine = bulk.controlled(kit, image, json.loads((source / 'stops.json').read_bytes()))
    blocks = list(split_new_queries(image, blocks))
    queries = [sum(run[-1]) for _,run,kind,_ in blocks if kind=='cpu-query']
    pe.require(len(queries)==53 and all(image.data[r-2:r]==b'\x0f\x31' for r in queries),
               'unexpected supplemental CPU queries')
    graph.known.update(r for r, *_ in blocks)
    adapter = X87Adapter(path)
    for r, run, kind, edges in blocks:
        pe.require(kind != 'gap' and all(t in graph.known for t in edges), 'unknown supplemental successor')
        mapping[r] = (sum(run[-1]), kind, edges)
        code = '\n'.join(adapter.adapt(translate_block(kit, engine, run)))
        code = re.sub(r'RECOMP_BACKEDGE\(c\); goto L_([0-9a-f]{8});', r'recomp_jump(c, 0x\1u);', code)
        pe.require(('reob_stop(' not in code or kind in ('trap','cpu-query'))
                   and not engine.unmodelled and not any(t in code for t in (
            'recomp_unmodelled', '__builtin_trap', 'recomp_unknown', 'TAIL_FN', 'setjmp(', 'RECOMP_BACKEDGE')),
            f'unsupported supplemental block at {r:#x}')
        yield pe.BASE + r, '__attribute__((noinline)) ' + code


def virtual_entries(image, mapped):
    report = audit(image, mapped, {}, {'unbound':[]})
    entries = set()
    for table in report['vtables']:
        pe.require(table['stores'] or table['destructorBoundary'], 'unverified vtable')
        for item in table['missing']:
            target = int(item['target'],16)-pe.BASE
            pe.require(item['status'] == 'missing' and target%16 == 0,
                       f'invalid virtual entry {target:#x}')
            entries.add(target)
    return sorted(entries)


def registered_callbacks(image, rows):
    """Check all registration blocks in the locked Ni animation-key region."""
    from tools.analyze.aot_gaps import decode, key_callbacks
    from tools.analyze.aot_virtuals import havok_deleting, verified_slots

    def ins(pc):
        return decode(image, pc, pc+15)[0][1:]

    # Table-backed callbacks used by the console's debug visitors.
    slots = [('0x608e18','0x10b197',[0]), ('0x608e28','0x10b178',[0]),
             ('0x6094ec','0x10adf5',[0])]
    visitors,digest = verified_slots(image,slots,ins)
    pe.require(digest == 'be49bba5961ad6ac2c0228f2878f72528d71ab8029fd853618f5f91a257a0725',
               'changed console visitors')
    pe.require(ins(0xfb7a7) == ('mov','dword ptr [0xb4f170], 0x4fb790') and
               ins(0xfb7b6) == ('mov','dword ptr [0xb4f170], esi') and
               ins(0xfb795) == ('call','0x56cf70'), 'changed console output callback')
    targets = {0xfb790, *visitors}
    for table,category in [(0x64eb88,12),(0x64e994,6),(0x6545a4,6)]:
        cleanup = havok_deleting(image,table)
        pe.require(cleanup and cleanup['category'] == category and cleanup['kind'] == 'cleanup',
                   'changed Havok release callback')
        targets.add(word(image.data,table)-pe.BASE)
    region = {}
    for addr, line in rows.items():
        if 0x6e8000 <= addr < 0x6f1000:
            record, = json.loads('{'+line.rstrip().rstrip(',')+'}').values()
            region[addr-pe.BASE] = (int(record['endRva'],16),record['exit'],())
    keys = set()
    for start,(end,_,_) in region.items():
        if b'\xc6\x05' not in image.data[start:end]:
            continue
        group = key_callbacks(image,region,decode(image,start,end),lambda _:None)
        if group:
            keys.add((group['group'],group['key']))
            targets.update(int(e['target'],16)-pe.BASE for e in group['entries'])
    pe.require(len(keys) == 21 and all(not r%16 for r in targets), 'changed animation key registration')
    return sorted(targets)
