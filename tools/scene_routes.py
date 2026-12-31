"""Group frequently adjacent guest blocks and batch verified inner loops."""
from functools import lru_cache
import hashlib
import json
import re
from pathlib import Path
import shutil

from tools.build_client import sha, snapshot

PLAN = Path(__file__).with_name('perf') / 'opening_routes.json'
MULTIPLIER = 2654435769
SHIFT = 15
BATCH = {
    0x6e3ff0: 'hash_bytes', 0x7cb200: 'ray_run',
    0x7caac8: 'toggle_masks<false>', 0x7cab26: 'toggle_masks<true>',
    0x666ec0: 'scan_actors', 0x666fc5: 'count_actors', 0x667256: 'find_actor',
    0x744c16: 'skin_strip', 0x7ce0a0: 'sweep_endpoints',
    0x691e70: 'copy_bytes', 0x4024a0: 'scan_words', 0x626601: 'find_object',
    0x564c40: 'scan_positions', 0x8065b4: 'gather_vertices',
    0x713c37: 'find_pointer', 0x7c98f0: 'shift_suffix',
}

# Frequent call/return paths that cross a group boundary. Inline the
# predicted continuation locally, while keeping its normal entry intact.
# Each tuple ends at an existing label in the caller's group.
CONTINUATIONS = {
    # Actor queries, controller traversal and physics callbacks.
    0x4c1220: (0x4c122a, 0x4c122d),
    0x614080: (0x614089, 0x61408e),
    0x62ff24: (0x512880, 0x512899, 0x5128ae, 0x5128c3, 0x50f530),
    0x513b20: (0x512880, 0x512899, 0x5128ae, 0x5128c3, 0x50f530),
    0x6e0f8c: (0x6e0f90, 0x6e0f80),
    0x7006ec: (0x7006f0, 0x7006e0),
    0x72fa97: (0x597010, 0x72faa6),
    0x74a409: (0x74a417, 0x74a420),
    0x802580: (0x828bd1, 0x803500),
    0x803500: (0x828bdd, 0x832100),
    0x85a3c0: (0x85a44d, 0x85a3b0),
    # Actor process and state queries, including virtual calls.
    0x666ee5: (0x5d4c10, 0x5d4c1a, 0x638c60, 0x638c6a, 0x638c6d,
               0x5d4c24, 0x5d4c28, 0x5d4c5d, 0x5d4c64, 0x5d4c57, 0x666ef3, 0x666f2d, 0x666f35,
               0x5d8470, 0x5d848d, 0x5d8492, 0x5d8497, 0x5d849c, 0x666f41),
    # Terrain sample index conversion and collision sweep back edge.
    0x7584a0: (0x9610c4, 0x9610e7, 0x96110b, 0x961137, 0x7584b5),
    0x7cb254: (0x7cb26b, 0x7cb200),
    0x7a59e0: (0x7a5b4e, 0x7a5b59),
}

# Batches depend on the exact translated instructions, including side exits.
LOOP_HASHES = {
    0x4755c4: '2d4089046f30300f75bac8990b17a5477d4d2baa243f2cc9f939d52d08ddbb53',
    0x4755cc: '09297210c5abeda010fce5ecf2192aa6dd44e349a4fb4db8aebc9b3562530165',
    0x6e3ff0: 'ec63f784cecbfcba36c2fe770a3744aebab824cf7b0ac3c2fe29762a67259791',
    0x7527b0: 'cea163d39d28ec203642e4ce87d547b418ffca56e10ed28388b39a0b6c48e95b',
    0x7527c1: 'a00adfce985b99def2f17fa46c95efb99bce53e830924ba4b466bd802d300a9f',
    0x7527d0: 'e510433b65648fb7c45507e22dae9fcbcac6a109d9f4a3355902ca5cb84783d2',
    0x752893: '75ae7e8a0677e2e07af13ed0a5ad0010c9c9e6fd5ff4e8cf5584f6d38ac69a66',
    0x7caac8: 'd1fa547999a4123321fb8dd0a85b7f974e820d3cddbe87415965fcdc750624dd',
    0x7caad0: '628c194a9d247b603243403b0164c9fe815f4923b954b9dd9785b7b78e2fe1e6',
    0x7cab26: 'ec5fb88bdd7a1935d33d3faa6cbbede638aa4377f61960ed842a578fa8928555',
    0x7cab2e: '5f9f468b3dc158c2d3f3d9096c3b9e6a78f130e31c99de4643c2b8b15fde4e69',
    0x7cb200: '869ca03995bcf4688cbc21bce8a3b951913eed81d938db4ff46d8abafc8a55c3',
    0x7cb254: 'fc56c844f7b426962d1e9c479bc3e1f28b836d9955f4db6628612a05f3af77d4',
    0x7cb26b: '2e412d0a0432012b87e1ce657f55879f370e0929fce7711626347a0072e49fac',
    0x5d43d0: '8076a45b5cdf76b29a00da7e6a0e7c5e27b21947fda23b334319459354100aa2',
    0x5d43da: 'd77ef8eeb2ef0f41b369d91f8c8a8334072e923123f9c9d46c6805a73ad4e4e9',
    0x5d43e2: '93ea4820e3c0d22fb3855ff7d1e7e50f6607900512a5d7caee0d84c868eb40ae',
    0x5d43e6: 'a5f929ecb01a050d293d314e2fed40a5f487d9c9ff59b957bd24334856d6d7ee',
    0x5d43fd: '97df58358ce60069740fa6c806ca613173eb4721dea21233078fe76d8a74fcd6',
    0x5d4407: '19c04885e4f87c4b9bad82b726894493f8bb03810aa3d2545e1f180785a45be5',
    0x5d440e: 'c8fd4a477c39c661f2cd418b9a1addaf7e4627d32a53475d281cfc5126961f81',
    0x5d4412: '4c2edf0022ba16f5d265a970dd0a2825d3412366b4625263b77c1cd8443acf29',
    0x666ea0: '02fa9ed3a54b80a753909b18dfa2d7126d349eed1c43a442a5fc733e0c54048a',
    0x666eb5: '82bbec46a3459dd54bf18c7d5ebd80fde7bd7d70baa4158fe129b0c44c1454c2',
    0x666ed1: '1abbb5269b990e2a520eac94656b51071562bc40367e7e3da8bb5695f703da9c',
    0x666edd: '54e1a794596f4f65a72c394e25eb028861551154adfba4c15586508af7a46ce9',
    0x666fb1: 'bac8ba030fe45bfcf9e8929b71419836df79c01d03e6627c9f6116c6729b8919',
    0x666fb9: '7180efc84fdf9ffb4d813cc0814746b9cba8f108a2107c1bec7c918aba056a4d',
    0x666fc3: '2669be6144690a36bce154d0d5519a40fd9816663fc79fa442033d38afcc58fa',
    0x666fd2: 'c00709f9b648ddf40052643f56adf794b39413f6843e7c7cc80127574af4291e',
    0x818730: 'ecfbcc8d89bc6cd1a55f09ab725c1eb7985f98a0ea0c5afe3f8ce2f1144a0ff5',
    0x5d4c10: '4204f45a31f651f3054f7aa0c9f2e8b1965f1099283613a17ffa655bc7206192',
    0x5d4c1a: '0cab0b836865a9f5e1b2d7c282b640194af9ce18090760acc993280a25f7b028',
    0x5d4c24: '1f1723740671c7a81bd29352bf8aab05e49c0217afafc0529b782611e80479fe',
    0x5d4c28: 'fe0dd7f8f9c1f9d8123a13b28e516e1157e4a083108cf4587d5edd980b18e72e',
    0x5d4c57: 'a3bd8b50a982ff5d67ec47dd8dc813cc40e3a654f7aad469d58c6b3abf319c74',
    0x5d4c5d: '05de93add37b0c77ef8c00f7bee09542c551d5b4afe69849ea490799d1ba77ba',
    0x5d4c64: 'e62340dc59325b2ffb2c33b09ee5b9a37781f08998ce3f2d78c26680f96730e1',
    0x5d8470: 'd05f4e27cc3d6b1d47dc5ddbc60b918101a9f3c40cad093b2b6378992ff21506',
    0x5d848d: '2df950da0817d045a239ed3ea2112aa5133f07c7d640ba73dbaf6430c98c7989',
    0x5d8492: '6f981980764c3b196f1b6509b5c3fe7c174b77493b83fb64d80c563849f578ad',
    0x5d8497: '151145593f4c4e13caa3b9deb9182ed08dc0c8033077432df75ba4561d3273c5',
    0x5d849c: '1fb10aa9eb3c53ee23cc162815c2a382d89e72334705f04ff5ab001e9f82e666',
    0x638c60: 'd65754ee24272cfb4897a01966bacef941f5d4ab1396eb6a8e9265b2c0a971c2',
    0x638c6a: '9f80f31ebf03221586be7db609d2909e8063b1c273e316b63284caa19236f7ec',
    0x638c6d: 'd1fe02b55ad259654e4e04481b553c2b903269bdde28080130b63b0b7e8b81d8',
    0x666ec0: 'aa6c873c2662338ff2cbde3ff0333f93e5831ac6862bb52acef2fcef9f9f964d',
    0x666eca: '989f62676237a047f59e5a4c980f8858a842631d933ad5b429170e380237a0cb',
    0x666ee5: '4430f17ac8e22fdf01fe14adbd58c28b0bb7c679d0ff00154f02756f254d0f0a',
    0x666ef3: 'adcac61e9af3a84cbc287d27dd43f8d645ab673e3652163e1d8f6be8ddcf89ef',
    0x666f2d: '071b081482310677740a538998e5acba145c46f63b9bdefb54293a780b5e0df6',
    0x666f35: '81f449d0750a7596a526191077718cdbbc6f15495afe6ea7a2a677cba9be4279',
    0x666f41: '9af05c9c0086ef5d476e9ff14f5eaf006aa7fe5fb160acea18f672b905780bb1',
    0x666f45: '27b6d4299e665078cca08cda61fceb5afeb8d944fb54c18fe38e46ec421f020f',
    0x666f52: 'f6ff693914853047fe6b88e14d61baa7531c4371ae1e4ecb30fea502738384f4',
    0x666f5c: '2e40b26e2aa3c8d9c8d6686ceb1480059cc1f389fbc87ad59c36bce2cda828d9',
    0x666fa6: '2530ac5e2f00dfddb7d98ff988dfd7330d6c49095ee07b4de0caab8107460bf8',
    0x666fa9: 'fc742bc51d0d54e38a4021f007af56c009c2d3dfc114b1896eb212ad9771c513',
    0x666fc5: 'dcd300357c25cb73a730187e157e2546f0e23966a57891fee7053e7819989f97',
    0x666fca: '0a1ef967ae9575fd75f43df0e929a508d8cad8acb8ee4a150ea3674c1d2179f8',
    0x666fcb: '232d8e7b42721b157e011c559f4e4a8d1484f92ef51f0e07fc2744c276a9f1f6',
    0x667256: '0895425bf3cbf6d529977aff9000c4813ffda60516523dbf0ee001a2c9ebcae2',
    0x66725c: 'a551d68ad7baf019caf2677a93e830b6552522c5b1cad2440f22466f7a0666d7',
    0x667264: 'a0de4e9afa873dab11624549c7fd7c48922b6ea55f6d87ba1038a0ffc94490b8',
    0x7ce0a0: '132a65c170b922ea913fe92de824d30413ee90786ca9cd5dc0a9dc279ee651a1',
    0x7a4c50: '0642b70b6a53c75b8a68be4c64d92e676bb04e5eada6b3041a455133493014e2',
    0x82deb0: '53cfe77f28f21495d7c925797faa874e0fae9c0fed8ada46dd06b3a17ed304d3',
    0x8065b4: '1feac8175c6da7d7c8b06f036de9b9f6f709379c32838602d1118e8b427d1d7d',
    0x564c40: '90e3aa17725513ac51925f03a3b1735a8ed601aaff63f0022b6c0032d4460c14',
    0x564c64: '1d156e8b66a318eeeb191c95dfcb0e713e080fc7f70d1487e549b0788a108d80',
    0x712680: '8c8a5a30788e50023ba05710b4129bb29bbc61ad9dcb5f40d338dc812e95a953',
    0x712691: '86889c518eebebf692fd6ef34463ec6836cb9974a3f1d7c37e6ab92d57f41ea8',
    0x712699: '696942402b3c91ff09268566ca82ab618974b08e6eccd3fca1f5c7eb946c623a',
    0x7126d9: '5d3cfc90377f0eb4c3a3cf5550aafdb0b4eaf3acf40a984a07558fca128c1403',
    0x7126e4: 'eaf02f72d68025e071cfc9c8b6713b7fd2ebf86177f63409668e7b6f7e5ca5c8',
    0x712724: '6e4a169ebd48528541082a8380ba2cf2c8d8186e0776a05fe3b922c0eeda69aa',
    0x71272f: 'b6d6e42470c7b086c0f80877ad3260da0feaa73e7381a8c88b17a51438df0685',
    0x712734: '916ac75bb68ceb5343b8302f726b6c8c0c007913a0d5131e06e9c2565132ea70',
    0x71274e: '7af7c95557f640eca66f3006ed11d6921faa5cc6dd062bf29cb8606ba9c68dc3',
    0x759831: 'd8b4bec35a4b2e60f973c94fe1f81fe70306b8e01f967e5b7ea59af3e6933653',
    0x7eb7a0: '3f68b9a90bbc2b6ac7491b383d8abf8d2cb1dcd4b71742e91314ad3588f00940',
    0x4024a0: '3b20f8dec7889be680bc91afc82e69610a8abb768237475f6829db138f18fba6',
    0x4024a7: '9767fe149be7cce4ca4307529c236c6d21a9246d0bae4cf103d59215afd0001b',
    0x626601: '883e93f1f881f671628e08985b0bcc09019e7d813c0c36ed9ea6f13e1099633a',
    0x626607: '689983c9ef1c98ec067543fb72db80c63e708e3e8d5bc5f71594aee39b9a9b6a',
    0x62660b: '872a371b3403efd88defcc874dfaaf18989dffd2c06912f858a370a75b73f5c2',
    0x626611: 'c39cc48035939413d044f31f1353061af39e2d2490b6a28e7d5f0f00a13b1b76',
    0x691e70: 'b5f116afd03e47773ce161b1470ecfaac56bd22d5f0e3505b172d4eab6fd531d',
    0x691e90: 'e7ef0e05498587d2c69994a276bbfae687c5055cf4935255913e2b73e8c8ad4d',
    0x713c37: '898f0205da4f1f2d6046e2bef48ddc5edc622c89ae7a34781f2799ad8f6db332',
    0x713c3f: 'e81fc335e4bb55542625575a5795b01ed1d56e7948c0483dbcf466c5872fd739',
    0x744c16: '05bc2aa883b82dcaf784ce44b956797bcd22f7a8ffd7b0e8d94005263688df6d',
    0x7c98f0: 'c5e5d4a5657341b4125334951258909ccb0b8960c71745920b5fbf18e3473bfc',
}


def release_plan(*, actors=True):
    plan = json.loads(PLAN.read_bytes())

    # Some paths enter the middle of existing groups. Identify
    # each by its lowest block PC so plan reordering cannot misroute it.
    groups = {rows[0][0]: heads for heads, rows in plan}
    names = ['market_routes.json']
    if actors:
        names.extend(['actor_routes.json', 'physics_routes.json'])
    for name in names:
        routes = json.loads(PLAN.with_name(name).read_bytes())
        for first, *entries in routes['entries']:
            groups[first].extend(entries)
        plan.extend(routes['groups'])
        groups.update({rows[0][0]: heads for heads, rows in routes['groups']})
    return plan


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


def triangle_ops(lines):
    # Only used on two hash-checked blocks with bounded inputs. Leave all
    # memory operands, stack operations and x87 instructions in guest order.
    ops = {'ADDPS': 'add', 'SUBPS': 'sub', 'MULPS': 'mul'}
    it = iter(lines)
    for line in it:
        match = re.fullmatch(r'    \{   /\* [0-9a-f]+ (ADDPS|SUBPS|MULPS|SHUFPS) '
                             r'XMM([0-7]),XMM([0-7])(?:,(0x[0-9a-f]+))? \*/', line)
        if not match:
            yield line
            continue
        op, dst, src, mask = match.groups()
        for end in it:
            if end == '    }':
                break
        else:
            raise ValueError('unterminated triangle operation')
        a, b = (f'wasm_v128_load(c->xmm[{reg}])' for reg in (dst, src))
        if op == 'SHUFPS':
            lanes = [(int(mask, 16) >> (2*i) & 3) + (4 if i >= 2 else 0) for i in range(4)]
            expr = f'wasm_i32x4_shuffle({a}, {b}, {", ".join(map(str, lanes))})'
        else:
            expr = f'wasm_f32x4_{ops[op]}({a}, {b})'
        yield f'    wasm_v128_store(c->xmm[{dst}], {expr});'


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
        if pc in LOOP_HASHES:
            body = '\n'.join(unit[i+1:unit.index('}', i+1)])
            if hashlib.sha256(body.encode()).hexdigest() != LOOP_HASHES[pc]:
                raise ValueError(f'changed scene loop at {pc:#x}')
        yield unit[i].replace(marker, f'__attribute__((always_inline)) static void step_{pc:08x}(')
        body_lines = unit[i+1:unit.index('}', i+1)+1]
        if pc in (0x82deb0, 0x7a4c50):
            kind = 'true' if pc == 0x7a4c50 else 'false'
            # Ordinary run(1) checks stack_region before dispatch. Using
            # the standalone shard can change which NaN payload survives.
            yield f'    if (!triangle_inputs<{kind}>(c)) {{'
            yield f'        unsigned left = 0, prev = {pc:#x}u;'
            yield f'        if (!stack_region(c, {pc:#x}u, left, prev)) ::fn_{pc:08x}(c);'
            yield '        return;'
            yield '    }'
            yield from triangle_ops(body_lines)
        else:
            yield from body_lines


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
            yield f'L_{pc:x}:'
            if pc == 0x712680:
                yield '    if (channel_run(c,left)) goto L_71274e;'
            if pc == 0x4755c4:
                yield '    if (idle_controller(c,left)) goto L_4755cc;'
            if pc == 0x666ea0:
                yield '    if (actor_group(c,left)) goto L_666fe3;'
            if pc in BATCH:
                yield f'    {BATCH[pc]}(c, left);'
            prefix = 'if (!weighted_rows(c)) ' if pc == 0x744c16 else ''
            # Reuse the driver's checked matrix dot products in both dispatchers.
            step = 'hot' if pc in (0x716f30, 0x749d40) else 'step'
            if pc in (0x759831, 0x7eb7a0):
                translate = 'true' if pc == 0x7eb7a0 else 'false'
                yield f'    if (!transform_vector<{translate}>(c)) ::fn_{pc:08x}(c);'
            else:
                yield f'    {prefix}{step}_{pc:08x}(c);'
            yield f'    previous = {pc:#x}u;'
            if pc == 0x647933:
                # Common actor attribute lookups share the null exit. Use
                # the actual jump-table target, including after mod changes.
                yield '    if (left && !reob_fault) switch (c->eip) {'
                for target in (0x647941, 0x647988, 0x64799a, 0x6479ac, 0x6479d0, 0x6479e2,
                               0x6479f0, 0x6479fe, 0x647a0c, 0x647a1a, 0x647a28, 0x647a44):
                    yield f'    case {target:#x}u:'
                    yield f'        --left; step_{target:08x}(c); previous = {target:#x}u;'
                    yield '        if (left && !reob_fault && c->eip == 0x647a60u) { --left; goto L_647a60; }'
                    yield '        return left;'
                yield '    }'
            if pc in CONTINUATIONS:
                *steps, resume = CONTINUATIONS[pc]
                if resume not in {row[0] for row in rows}:
                    raise ValueError('missing local continuation')
                yield f'    if (left && !reob_fault && c->eip == {steps[0]:#x}u) {{'
                for block, expected in zip(steps, steps[1:] + [resume]):
                    yield '        --left;'
                    yield f'        step_{block:08x}(c);'
                    yield f'        previous = {block:#x}u;'
                    yield f'        if (!left || reob_fault || c->eip != {expected:#x}u) return left;'
                yield f'        --left; goto L_{resume:x};'
                yield '    }'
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
    code = ['#include <wasm_simd128.h>', 'void fn_00759831(X86*);', 'void fn_007eb7a0(X86*);',
            'void fn_0082deb0(X86*);', 'void fn_007a4c50(X86*);',
            'namespace scene_routes {', PLAN.with_name('scene_loops.inc').read_text()]
    code.extend(instructions(source, mapping, pcs))
    code.extend(groups(plan))
    code.append('}')
    # Only translated PCs can hit the table. Check the full target before
    # the generic import and range tests. Zero denotes an empty entry.
    # Keep the original loop intact on misses, including the sentinel.
    signature = 'uint32_t run(uint32_t budget) {'
    start = driver.index(signature)
    kernel = driver[start:driver.index('\n}', start)+2]
    anchor = '        const uint32_t target = cpu.eip;'
    if driver.count(signature) != 1 or kernel.count(anchor) != 1:
        raise ValueError('unexpected release dispatcher')
    lookup = f'''
        const auto &entry = scene_routes::table[(target * {MULTIPLIER}u) >> {SHIFT}];
        if (target && (entry.key & 0xffffffu) == target) {{
            previous = target;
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
    manifest['exports'].extend(['run_scene', 'scene_support', 'scene_palette', 'scene_animation'])
    (destination / 'manifest.json').write_text(json.dumps(manifest, sort_keys=True, indent=2) + '\n')
