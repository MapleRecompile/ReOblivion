"""Group frequently adjacent guest blocks without rewriting their instructions."""
from functools import lru_cache
import json
from pathlib import Path
import shutil

from tools.build_client import sha, snapshot

PLAN = Path(__file__).with_name('perf') / 'opening_routes.json'
MULTIPLIER = 2654435769
SHIFT = 15


def release_plan():
    plan = json.loads(PLAN.read_bytes())
    market = json.loads(PLAN.with_name('market_routes.json').read_bytes())
    # Some market paths enter the middle of existing groups. Identify
    # each by its lowest block PC so plan reordering cannot misroute it.
    groups = {rows[0][0]: heads for heads, rows in plan}
    for first, *entries in market['entries']:
        groups[first].extend(entries)
    return plan + market['groups']


def slot(pc):
    return ((pc * MULTIPLIER) & 0xffffffff) >> SHIFT


def validate(plan):
    # Each group lists its external entry points, then one row per block.
    # A row is the PC followed by up to three predicted next PCs. Predictions
    # are hints only, including at indirect calls and returns.
    seen, slots = set(), set()
    for entries, rows in plan:
        members = {row[0] for row in rows}
        if (not entries or len(entries) > 256 or len(members) != len(rows)
                or seen & members or not members.issuperset(entries)):
            raise ValueError('invalid scene group')
        for pc, *targets in rows:
            if (type(pc) is not int or not 0x401000 <= pc < 0x975000
                    or len(targets) > 3 or any(type(t) is not int or t not in members for t in targets)):
                raise ValueError('invalid scene edge')
        for pc in entries:
            if type(pc) is not int or slot(pc) in slots:
                raise ValueError('duplicate scene slot')
            slots.add(slot(pc))
        seen.update(members)
    if not seen:
        raise ValueError('empty scene plan')
    return sorted(seen)


def instructions(source, mapping, pcs):
    # Read in address order to avoid retaining the entire translated game.
    @lru_cache(maxsize=2)
    def lines(unit):
        return (source / unit).read_text().splitlines()

    for pc in pcs:
        row = mapping[f'0x{pc-0x400000:08X}']
        unit = lines(row['unit'])
        i = row['line'] - 1
        marker = f'__attribute__((noinline)) void fn_{pc:08x}('
        if (row['guestVA'] != f'0x{pc:08X}' or row['entry'] != f'fn_{pc:08x}'
                or not 0 <= i < len(unit) or not unit[i].startswith(marker)):
            raise ValueError('wrong scene block')
        yield unit[i].replace(marker, f'__attribute__((always_inline)) static void step_{pc:08x}(')
        yield from unit[i+1:unit.index('}', i+1)+1]


def groups(plan):
    # Low 24 bits hold the complete guest PC. The upper byte selects an
    # entry within the group. Empty slots have PC zero, outside the image.
    table = ['{}'] * (1 << (32 - SHIFT))
    for i, (entries, rows) in enumerate(plan):
        # The CPU context is separate from the guest arena, as in each
        # translated shard. Preserve that aliasing guarantee across edges.
        yield (f'static __attribute__((noinline)) unsigned group{i}('
               'X86 *__restrict c, unsigned tag, unsigned left) {')
        yield '    switch (tag) {'
        for tag, pc in enumerate(entries):
            table[slot(pc)] = f'{{{pc | tag << 24:#x}u, group{i}}}'
            yield f'    case {tag}: goto L_{pc:x};'
        yield '    default: __builtin_unreachable();'
        yield '    }'
        for pc, *targets in rows:
            yield f'L_{pc:x}: step_{pc:08x}(c);'
            yield f'    previous = {pc:#x}u;'
            if targets:
                yield '    if (left && !reob_fault) {'
                for t in targets:
                    yield f'        if (c->eip == {t:#x}u) {{ --left; goto L_{t:x}; }}'
                yield '    }'
            yield '    return left;'
        yield '}'
    yield 'struct Entry { unsigned key; unsigned (*go)(X86*, unsigned, unsigned); };'
    yield 'static constexpr Entry table[] = {'
    for i in range(0, len(table), 16):
        yield ','.join(table[i:i+16]) + ','
    yield '};'


def extend(source, driver, plan):
    pcs = validate(plan)
    mapping = json.loads((source / 'source-map.json').read_bytes())
    code = ['namespace scene_routes {']
    code.extend(instructions(source, mapping, pcs))
    code.extend(groups(plan))
    code.append('}')
    # Retain the original entry for diagnostics and other scenes. The loop
    # already checked imports and charged the first block. Every local edge
    # above consumes exactly one additional unit before transferring.
    signature = 'uint32_t run(uint32_t budget) {'
    start = driver.index(signature)
    kernel = driver[start:driver.index('\n}', start)+2]
    anchor = '        previous = target;'
    if driver.count(signature) != 1 or kernel.count(anchor) != 1:
        raise ValueError('unexpected release dispatcher')
    lookup = f'''
        const auto &entry = scene_routes::table[(target * {MULTIPLIER}u) >> {SHIFT}];
        if ((entry.key & 0xffffffu) == target) {{
            budget = entry.go(&cpu, entry.key >> 24, budget);
            if (reob_fault) return reason = Stop(reob_fault);
            continue;
        }}'''
    code.append(kernel.replace(signature, 'extern "C" uint32_t run_scene(uint32_t budget) {')
                .replace(anchor, anchor + lookup))
    return driver + '\n' + '\n'.join(code) + '\n'


def prepare(source, destination):
    """Materialize the derived snapshot only for the release build."""
    manifest = snapshot(source)
    shutil.copytree(source, destination, copy_function=shutil.copyfile)
    driver = destination / 'driver.cpp'
    driver.write_text(extend(destination, driver.read_text(), release_plan()))
    manifest['files']['driver.cpp'] = sha(driver)
    manifest['exports'].append('run_scene')
    (destination / 'manifest.json').write_text(json.dumps(manifest, sort_keys=True, indent=2) + '\n')
