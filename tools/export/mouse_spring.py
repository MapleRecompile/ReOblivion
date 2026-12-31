"""Lift the TES4 1.0.228 hkMouseSpringAction slots missing from the pinned player."""
import json
import re

from tools.analyze import pe
from tools.analyze.cfg import INTERIOR, throw_helper
from tools.analyze.evidence import word
from tools.export import bulk
from tools.export.fp import X87Adapter
from tools.export.refine import Extension


def spring_blocks(source, rows):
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
    for address, row in rows.items():
        start = address - pe.BASE
        end = int(re.search(r'"endRva":"(0x[0-9a-fA-F]+)"', row)[1], 16)
        graph.known.add(start)
        graph.leaders[start] = 1
        graph.sizes[start:end] = bytes([INTERIOR]) * (end - start)
    for slot in (2, 3, 5, 6):
        graph.add(table[slot] - pe.BASE, 'mouse-spring', 0x36e1ab)
    graph.walk()
    blocks = list(graph.blocks())
    pe.require(len(blocks) == 42 and not graph.gaps and not graph.rejected, 'incomplete mouse spring action')
    targets = graph.known | {r for r, *_ in blocks}
    engine = bulk.controlled(kit, image, json.loads((source / 'stops.json').read_bytes()))
    adapter = X87Adapter(path)
    for r, run, kind, edges in blocks:
        pe.require(kind != 'gap' and all(t in targets for t in edges), 'unknown mouse spring successor')
        code = '\n'.join(adapter.adapt(translate_block(kit, engine, run)))
        code = re.sub(r'RECOMP_BACKEDGE\(c\); goto L_([0-9a-f]{8});', r'recomp_jump(c, 0x\1u);', code)
        pe.require(not engine.unmodelled and not any(t in code for t in (
            'recomp_unmodelled', '__builtin_trap', 'recomp_unknown', 'TAIL_FN', 'setjmp(', 'RECOMP_BACKEDGE')),
            f'unsupported mouse spring block at {r:#x}')
        yield pe.BASE + r, '__attribute__((noinline)) ' + code
