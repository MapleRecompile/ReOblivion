"""Build a sealed C++ snapshot with only Python's standard library and emsdk."""
import argparse
from bisect import bisect_right
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def unique(pairs):
    obj = dict(pairs)
    if len(obj) != len(pairs):
        raise ValueError('Duplicate manifest key')
    return obj


def snapshot(source):
    if source.is_symlink() or not source.is_dir():
        raise ValueError('Expected a snapshot directory, no symlinks')
    actual = set()
    for parent, dirs, names in os.walk(source, onerror=raise_error):
        for name in dirs + names:
            path = Path(parent) / name
            if path.is_symlink():
                raise ValueError(f'Symlink: {path}')
            if not path.is_dir():
                if not path.is_file():
                    raise ValueError(f'Not a regular file: {path}')
                actual.add(path.relative_to(source).as_posix())
    if 'manifest.json' not in actual:
        raise ValueError('Missing manifest.json')
    actual.remove('manifest.json')
    manifest = json.loads((source / 'manifest.json').read_bytes(), object_pairs_hook=unique)
    if (not isinstance(manifest, dict) or manifest.get('schema') != 1 or
            not isinstance(manifest.get('profile'), str) or not manifest['profile'] or
            not isinstance(manifest.get('files'), dict)):
        raise ValueError('Invalid manifest')
    files = manifest['files']
    # Compare against canonical walked names before opening *any* declared path.
    if actual != files.keys() or any('\\' in name for name in actual):
        raise ValueError(f'Snapshot file mismatch: {sorted(actual ^ files.keys())[:5]}')
    for name, digest in files.items():
        if sha(source / name) != digest:
            raise ValueError(f'Digest mismatch: {name}')
    for key in ('sources', 'exports'):
        items = manifest.get(key)
        if (not isinstance(items, list) or not items or
                not all(isinstance(s, str) and s for s in items) or len(items) != len(set(items))):
            raise ValueError(f'Invalid {key}')
    if set(manifest['sources']) != {name for name in actual if name.endswith('.cpp')}:
        raise ValueError('Snapshot sources mismatch')
    if not all(re.fullmatch(r'[a-zA-Z_]\w*', name) for name in manifest['exports']):
        raise ValueError('Invalid export name')
    return manifest


def raise_error(error):
    raise error


def reject_imports(path):
    # wasm-ld may accept explicit import_module attributes even without
    # --allow-undefined. Reject an import section before publishing the module.
    with path.open('rb') as stream:
        if stream.read(8) != b'\0asm\x01\0\0\0':
            raise ValueError('Invalid Wasm header')
        while section := stream.read(1):
            if section == b'\x02':
                raise ValueError('External Wasm imports forbidden')
            size = 0
            for shift in range(0, 35, 7):
                byte = stream.read(1)
                if not byte:
                    raise ValueError('Truncated Wasm section')
                size |= (byte[0] & 127) << shift
                if byte[0] < 128:
                    break
            else:
                raise ValueError('Invalid Wasm section size')
            stream.seek(size, os.SEEK_CUR)


def page_dispatch(keys,last,loops=(),*,inline=False):
    """Route each 4 KiB page to the same shard as the binary dispatcher.

    The shard still matches the complete VA. A hole in the CFG must never
    round down to an instruction, even if the whole page has a single owner.
    """
    if not (keys and keys==sorted(set(keys)) and 0<=keys[0]<=keys[-1]<=last<2**32 and
            last-keys[0]<2**24):
        raise ValueError('invalid page dispatch range')
    lines=[f'bool unit_{k:08x}(X86*, uint32_t);' for k in keys]
    extra=''
    if loops:
        if len(set(loops))!=len(loops) or any(not keys[0]<=pc<=last for pc in loops):
            raise ValueError('invalid loop entry')
        extra=', uint32_t& left, uint32_t& previous'
        lines.extend(f'uint32_t cycle_{pc:08x}(X86*, uint32_t, uint32_t*);' for pc in loops)
    # The page switch is large enough that clang normally emits a second
    # Wasm function call per guest block. Leave the shard functions alone.
    hint=' __attribute__((always_inline))' if inline else ''
    lines+=['static bool'+hint+' dispatch(X86* c, uint32_t va'+extra+') {',
            f'    if (va < {keys[0]:#x}u || va > {last:#x}u) return false;',
            '    switch (va >> 12) {']
    for page in range(keys[0]>>12,(last>>12)+1):
        lines.append(f'    case {page:#x}u:')
        # Only loop pages pay for exact header checks. Don't merge a
        # preceding ordinary page into a page with a loop.
        for pc in loops:
            if pc>>12==page:
                lines.append(f'        if (va == {pc:#x}u) {{ left = cycle_{pc:08x}(c,left,&previous); return true; }}')
        first=max(0,bisect_right(keys,page<<12)-1)
        final=bisect_right(keys,(page<<12)+4095)-1
        # Consecutive pages with the same sole target share a case body.
        if (first==final and page<(last>>12) and not any(pc>>12==page+1 for pc in loops)
                and (final+1==len(keys) or keys[final+1]>=((page+2)<<12))):
            continue
        for i in range(first,final):
            lines.append(f'        if (va < {keys[i+1]:#x}u) return unit_{keys[i]:08x}(c,va);')
        lines.append(f'        return unit_{keys[final]:08x}(c,va);')
    lines+=['    default: return false;', '    }','}']
    return '\n'.join(lines)+'\n'


# The optional prefix routines are valid only for these exact translated
# loop bodies. Reject changes both during export and independent validation.
WALK_BODIES={
    0x459310:'aa657c82ad732339df5192cdf09c1824d86b390660efe9f99abb91f2a48b21af',
    0x459314:'553e15c60ee62a5762a0c08d048fa3703f3f108ec323e8af4c31fc860223009f',
    0x714c37:'cbb7d083eaa817097cc398a532077b543c4c9e6f00081a21265940aed84da14f',
    0x714c3b:'95406a7ed02bdd3ba2578d3579ad3e89ab6ab7650d158aaa2ecb2871d2f72f9c',
    0x691e70:'f577f64e2a60ba9d8cf2246b5bdca203b0d7823d6246a5e3fc77cea70ee43fdc',
    0x691e90:'3a495e1c020f8d61162be528e72c7f8cc4951052cafb6eb6b6b11fdfad5ac86d',
}
WALK_HEADS={0x459310:'walk_find<false>',0x714c37:'walk_find<true>',0x691e70:'walk_copy'}


STRING_BODIES={
    0x9683b0:'e54ad3971d20ac3353e0694791794f5b8e3ea7cbbd59698ac74d4e4fd9fd730c',
    0x9683b6:'2aa2ec8531c701f4a799ec445544e9979dbe507bc2e213f01a026d7fdddab6a0',
    0x9683ba:'e675eed9eb0262bc799687bb07754a1899309a4819479cc7f80176c7b7ce049d',
    0x9683bf:'9f3b2b125182766f783cf7d7d2f44d9111fecc5719c5a90dc513b3f2dc0c7185',
    0x9683c3:'41c87348a7d3c0d54c4f22b52fc083866993a27b92ed553216e954f4a71071df',
    0x9683cb:'01bcd9f68412a986d469b170bf0959dd9f630920fffbd6d57c83dca6c70feb59',
    0x9683cf:'1e70f793b65dc22eda1fd8ef13b02e7ff14925dcdd4c1158c5dcd196292e2789',
    0x9683d4:'2bb62d1074811b99ffe642d534cf0cbbf30602e5316172742f969a13751fa0c2',
    0x9694f0:'3f2ba9a0d50f595dfde15bf7db02d50b6f464cabd68b6411e5d9b5b7bfbd71a7',
    0x9694f4:'48a51a5f61f563f2d6775d9c5fabc48d589313a5d26db72d097ce040be087324',
}
STRING_HEADS={0x9683b0:'false',0x9694f4:'true'}


def region_owners(pcs,pairs):
    """Each absorbed 512-byte zone points directly to its lowest member."""
    if not pairs:
        return {}
    zones={pc & ~511 for pc in pcs}
    owner={}
    for key,root in pairs:
        if key not in zones or root not in zones or root>=key or key in owner:
            raise ValueError('invalid zone owner')
        owner[key]=root
    if set(owner).intersection(owner.values()):
        raise ValueError('indirect zone owner')
    return owner


def region_source(dest,mapping,pcs,*,indexed=False,front=False,walk_prefix=False,owners=(),string_prefix=False):
    """Rebuild hot code from the checked-in shard bodies, including side exits."""
    def require(condition,reason):
        if not condition:
            raise ValueError(reason)
    def hx(x):
        return f'0x{x:08X}'
    require(pcs and tuple(sorted(set(pcs)))==pcs,'unordered or duplicate region PC')
    if walk_prefix:
        require(WALK_BODIES.keys()<=set(pcs),'missing walk loop')
        require(sha(dest/'walk_prefix.inc')=='8e68a36a8ad0c6eb420eb4aff556aac70ac14053c30886c70822975c12bf81be',
                'unexpected walk prefix')
    if string_prefix:
        require(walk_prefix and STRING_BODIES.keys()<=set(pcs),'missing string loop')
        require(sha(dest/'equal_prefix.inc')=='0d09f61c0e2883b8b9718a2f3f91af05a0ec6816d84edd420cae2d1d7da8ff75',
                'unexpected string prefix')
    require(not owners or (indexed and front),'merged zones require driver dispatch')
    owner=region_owners(pcs,owners)
    groups=defaultdict(list)
    for pc in pcs:
        groups[owner.get(pc & ~511,pc & ~511)].append(pc)
    units={}
    prefix=None
    functions=[]
    body=[]
    for bucket,entries in groups.items():
        name=f'zone_{bucket:08x}'
        linkage='' if front else 'static '
        body.extend([f'{linkage}__attribute__((noinline)) bool {name}(X86* c, uint32_t va, uint32_t& left, uint32_t& prev) {{',
                     '    switch (va) {'])
        for pc in entries:
            row=mapping.get(hx(pc-0x400000))
            require(row and row['guestVA']==hx(pc) and row['entry']==f'fn_{pc:08x}',
                    'unverified region entry')
            unit=row['unit']
            if unit not in units:
                lines=(dest/unit).read_text().splitlines()
                units[unit]=lines
                header=lines[:lines.index('void reob_stop(X86*,unsigned,unsigned);')+1]
                if prefix is None:
                    prefix=header
                require(prefix==header,'different region helpers')
            lines=units[unit]
            i=row['line']-1
            marker=f'__attribute__((noinline)) void fn_{pc:08x}('
            require(0<=i<len(lines) and lines[i].startswith(marker),'wrong region body')
            # Reuse the exact translated instructions. Only change the
            # definition's name and linkage, keeping the cold shard intact.
            if string_prefix and pc in STRING_BODIES:
                original='\n'.join(lines[i:lines.index('}',i+1)+1]).encode()
                require(hashlib.sha256(original).hexdigest()==STRING_BODIES[pc],'unexpected string loop body')
            if walk_prefix and pc in WALK_BODIES:
                original='\n'.join(lines[i:lines.index('}',i+1)+1]).encode()
                require(hashlib.sha256(original).hexdigest()==WALK_BODIES[pc],'unexpected walk loop body')
            functions.append(lines[i].replace(marker,f'__attribute__((always_inline)) static void hot_{pc:08x}('))
            functions.extend(lines[i+1:lines.index('}',i+1)+1])
            targets=sorted(set(int(t,16)+0x400000 for t in row['targets']).intersection(entries))
            body.extend([f'    case {pc:#x}u:',f'    L_{pc:08x}:'])
            if string_prefix and pc in STRING_HEADS:
                body.append(f'        equal_prefix<{STRING_HEADS[pc]}>(c,left);')
            if walk_prefix and pc in WALK_HEADS:
                body.append(f'        {WALK_HEADS[pc]}(c,left);')
            body.extend([f'        hot_{pc:08x}(c);',f'        prev={pc:#x}u;'])
            # run() already charged this entry. Charge again only on an
            # exact, translated successor with budget and no pending fault.
            if targets:
                body.append('        if (!left || reob_fault) return true;')
                for t in targets:
                    body.append(f'        if (c->eip == {t:#x}u) {{ --left; goto L_{t:08x}; }}')
            body.append('        return true;')
        body.extend(['    default: return false;','    }','}'])
    if walk_prefix:
        prefix.append('#include "walk_prefix.inc"')
    if string_prefix:
        if string_prefix=='count':
            prefix.append('#define REOB_STRING_COUNTS')
        prefix.append((dest/'equal_prefix.inc').read_text())
    zones='\n'.join(prefix+functions+body)+'\n'
    return zones if front else zones+region_router(pcs,indexed=indexed)


def region_router(pcs,*,indexed,front=False,wide=False,owners=()):
    if wide and not (indexed and front):
        raise ValueError('wide region index requires driver dispatch')
    # Inlining the range lookup lets cold misses fall through to the page
    # dispatcher without calling across translation units.
    if owners and not wide:
        raise ValueError('merged zones require wide index')
    owner=region_owners(pcs,owners)
    groups=sorted({pc & ~511 for pc in pcs}-owner.keys())
    body=[]
    if front:
        body.extend(f'bool zone_{bucket:08x}(X86*,uint32_t,uint32_t&,uint32_t&);'
                    for bucket in groups)
    linkage='static __attribute__((always_inline)) ' if front else ''
    body.append(linkage+'bool region(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {')
    if indexed:
        # The expanded sample spans most of the executable. A sparse switch
        # can become a tree of comparisons on every block, including misses.
        # One slot per 512-byte range. Zero is reserved for the cold path.
        ids={bucket>>9:i for i,bucket in enumerate(groups,1)}
        for key,root in owner.items():
            ids[key>>9]=ids[root>>9]
        lo,hi=min(ids),max(ids)
        if len(ids)>(65535 if wide else 255) or hi-lo>=65536:
            raise ValueError('region index too large')
        table=','.join(str(ids.get(i,0)) for i in range(lo,hi+1))
        slot='unsigned short' if wide else 'unsigned char'
        size='sizeof(ids)/sizeof(ids[0])' if wide else 'sizeof(ids)'
        body.extend([f'    static constexpr {slot} ids[]={{{table}}};',
                     f'    unsigned i=(va>>9)-{lo}u;',
                     f'    if(i>={size}) return false;',
                     '    switch(ids[i]) {'])
    else:
        body.append('    switch (va>>9) {')
    for bucket in groups:
        key=ids[bucket>>9] if indexed else hex(bucket>>9)
        body.append(f'    case {key}u: return zone_{bucket:08x}(c,va,left,prev);')
    body.extend(['    default: return false;','    }','}'])
    return '\n'.join(body)+'\n'


def check_entries(source, stage, objects, manifest):
    if 'source-map.json' not in manifest['files']:
        return
    mapping = json.loads((source / 'source-map.json').read_bytes(), object_pairs_hook=unique)
    expected = {row['entry']: row['unit'] for row in mapping.values()}
    if len(expected) != len(mapping) or len(mapping) != manifest['blocks']:
        raise ValueError('Duplicate or missing entry')
    nm = subprocess.check_output(['em++', '-print-prog-name=llvm-nm'], text=True).strip()
    found = {}
    for obj in objects:
        lines = subprocess.check_output([nm, '--defined-only', '--demangle', obj['path']],
                                        cwd=stage, text=True)
        for entry in re.findall(r'\bT (fn_[0-9a-f]{8})\(', lines):
            if entry in found:
                raise ValueError('Duplicate code definition ' + entry)
            found[entry] = obj['source']
    if expected != found:
        raise ValueError('Object entries differ from source map')
    definitions = (source / 'dispatch.inc').read_text()
    slots = re.findall(r'case (0x[0-9a-f]+): (fn_[0-9a-f]{8})\(c\);', definitions)
    if manifest.get('scope') == 'discovered-cfg':
        if set(expected.values()) - set(manifest['sources']):
            raise ValueError('Unknown dispatch unit')
        by_unit = {}
        for row in mapping.values():
            by_unit.setdefault(row['unit'], []).append(row)
        keys, bounds = [], []
        for unit in sorted(by_unit):
            code = (source / unit).read_text()
            lines = code.splitlines()
            for row in by_unit[unit]:
                if not 1 <= row['line'] <= len(lines) or 'void '+row['entry']+'(' not in lines[row['line']-1]:
                    raise ValueError('Incorrect source line')
            cases = re.findall(r'case (0x[0-9a-f]+): (fn_[0-9a-f]{8})\(c\);', code)
            if not cases or any(expected.get(entry) != unit for _,entry in cases):
                raise ValueError('Incorrect per-unit dispatch')
            first = min(int(va,16) for va,_ in cases)
            if f'bool unit_{first:08x}(' not in code:
                raise ValueError('Incorrect unit key')
            keys.append(first)
            bounds.append((first, max(int(va,16) for va,_ in cases)))
            slots.extend(cases)
        starts = re.findall(r'\{(0x[0-9a-f]+)u,unit_([0-9a-f]{8})\}', definitions)
        bounds.sort()
        if len(keys) != manifest['shards'] or any(a[1] >= b[0] for a,b in zip(bounds,bounds[1:])):
            raise ValueError('Overlapping or missing dispatch units')
        if 'walkPrefix' in manifest and (manifest['walkPrefix'] is not True or 'sceneRegions' not in manifest):
            raise ValueError('Invalid walk prefix mode')
        if 'stringPrefix' in manifest and (manifest['stringPrefix'] not in ('batch','count') or
                not manifest.get('walkPrefix') or ('prefix_counts' in manifest['exports'])!=(manifest['stringPrefix']=='count')):
            raise ValueError('Invalid string prefix mode')
        owners=manifest.get('regionOwners',())
        if 'regionOwners' in manifest and (not owners or manifest.get('regionIndex')!='u16-driver'):
            raise ValueError('invalid zone ownership mode')
        if 'sceneRegions' in manifest or 'regionIndex' in manifest or 'regions.cpp' in manifest['sources']:
            pcs=tuple(int(pc,16) for pc in manifest.get('sceneRegions',()))
            wide=manifest.get('regionIndex')=='u16-driver'
            front=wide or manifest.get('regionIndex')=='u8-driver'
            indexed=front or manifest.get('regionIndex')=='u8'
            if (('regionIndex' in manifest and not indexed) or 'regions.cpp' not in manifest['sources'] or 'sceneLoops' in manifest
                    or manifest.get('dispatch') not in ('pages-4k','pages-4k-inline')
                    or (front and region_router(pcs,indexed=True,front=True,wide=wide,owners=owners) not in (source/'driver.cpp').read_text())
                    or region_source(source,mapping,pcs,indexed=indexed,front=front,
                                     walk_prefix=manifest.get('walkPrefix',False),owners=owners,
                                     string_prefix=manifest.get('stringPrefix',False))!=(source/'regions.cpp').read_text()):
                raise ValueError('Invalid region dispatch')
        if manifest.get('dispatch') in ('pages-4k','pages-4k-inline'):
            loops=[int(cycle[0],16) for cycle in manifest.get('sceneLoops',[])]
            inline=manifest['dispatch']=='pages-4k-inline'
            if definitions != page_dispatch(sorted(keys), bounds[-1][1],loops,inline=inline):
                raise ValueError('Invalid page dispatch')
        elif 'dispatch' in manifest or [(int(r,16), int(n,16)) for r,n in starts] != [(k,k) for k in sorted(keys)]:
            raise ValueError('Invalid unit dispatch')
    if len(slots) != len(expected) or {int(k, 16): v for k,v in slots} != {
            int(row['guestVA'], 16): row['entry'] for row in mapping.values()}:
        raise ValueError('Dispatch table differs from source map')


def build(source, output, jobs, cache=None, *, tail_source=None, simd_source=None, late_prefix=False, driver_opt=None):
    if jobs < 1 or jobs > 32:
        raise ValueError('JOBS must be 1..32')
    manifest = snapshot(source)
    if late_prefix and manifest['sources'][-1]!='prefix.cpp':
        raise ValueError('Expected a final prefix.cpp object')
    if driver_opt is not None and (driver_opt not in ('-O3','-Os') or 'driver.cpp' not in manifest['sources']):
        raise ValueError('Invalid driver optimization')
    # Experimental features only apply to uncached dispatch sources.
    for feature,name in [('tail',tail_source),('SIMD',simd_source)]:
        if name is not None and (name not in ('prefix.cpp','driver.cpp') or name not in manifest['sources']):
            raise ValueError(f'Expected an existing {feature} dispatch source')
    if output.resolve().is_relative_to(source.resolve()):
        raise ValueError('Output inside source snapshot')
    version = subprocess.check_output(['em++', '--version'], text=True).splitlines()[0]
    if not re.search(r'\b7\.0\.5\b', version):
        raise ValueError('Expected emsdk 7.0.5')
    ld = subprocess.check_output(['em++', '-print-prog-name=wasm-ld'], text=True).strip()
    libc = subprocess.check_output(['em++', '-print-file-name=libc.a'], text=True).strip()
    if not Path(libc).is_absolute() or not Path(libc).is_file():
        raise ValueError('Cannot locate emsdk libc')
    flags = ['-std=c++20', '-O2', '-mbulk-memory', '-fno-exceptions', '-I.', '-Iinclude']
    if cache is not None:
        if cache.is_symlink() or cache.resolve().is_relative_to(source.resolve()):
            raise ValueError('Invalid development cache')
        cache.mkdir(parents=True, exist_ok=True)
        # Only reuse the generated self-contained shards. Every included
        # header and the Emscripten revision participate in the cache key.
        headers = {p: h for p, h in manifest['files'].items() if p.startswith('include/')}
        # Quoted includes search src/ and the project root before -Iinclude.
        # A shadow header anywhere in these paths makes the snapshot ineligible.
        if any(Path(p).parent.as_posix().lower() in ('.', 'src') and
               (p.lower().endswith(('.h', '.hpp')) or Path(p).name.lower() == 'bit')
               for p in manifest['files']):
            cache = None
        key = json.dumps([version, flags, headers], sort_keys=True)
    output.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.resolve(), prefix='.client-') as tmp:
        stage = Path(tmp)
        wasm = stage / 'oblivion.wasm'
        report = stage / 'objects.json'

        def compile_one(name):
            obj = stage / (name + '.o')
            obj.parent.mkdir(parents=True, exist_ok=True)
            hit = False
            cacheable = (cache is not None and re.fullmatch(r'src/blocks_[a-f0-9]{8}\.cpp', name)
                         and manifest.get('scope') == 'discovered-cfg')
            if cacheable:
                includes = re.findall(r'^\s*#\s*include.*$', (source / name).read_text(), re.M)
                cacheable = [line.strip() for line in includes] == [
                    '#include "layout.h"', '#include "x86.h"', '#include "intrinsics.h"', '#include <bit>']
            if cacheable:
                stem = hashlib.sha256((key+name+manifest['files'][name]).encode()).hexdigest()
                saved, receipt = cache / (stem + '.o'), cache / (stem + '.sha256')
                if saved.is_file() and receipt.is_file() and not (saved.is_symlink() or receipt.is_symlink()):
                    if sha(saved).encode() == receipt.read_bytes():
                        shutil.copyfile(saved, obj)
                        hit = True
            if not hit:
                extra = ['-mtail-call'] if name == tail_source else []
                if name == simd_source:
                    extra.append('-msimd128')
                # Only the uncached dispatcher may use a trial optimization
                # level. Preserve the command and cache key for every shard.
                compile_flags = flags
                if name == 'driver.cpp' and driver_opt is not None:
                    compile_flags = [driver_opt if flag == '-O2' else flag for flag in flags]
                subprocess.run(['em++', *compile_flags, *extra, '-c', './' + name, '-o', obj], cwd=source, check=True)
                if cacheable:
                    with tempfile.TemporaryDirectory(dir=cache) as d:
                        t = Path(d)
                        shutil.copyfile(obj, t / 'obj')
                        (t / 'sha').write_text(sha(obj))
                        (t / 'obj').replace(saved)
                        (t / 'sha').replace(receipt)
            return dict(source=name, path=obj.relative_to(stage).as_posix(), sha256=sha(obj))

        with ThreadPoolExecutor(max_workers=jobs) as pool:
            objects = list(pool.map(compile_one, manifest['sources']))
        check_entries(source, stage, objects, manifest)
        inputs=['./'+obj['path'] for obj in objects]
        # Keep the existing libc function indices stable for cached game
        # shards when experimenting with additional hot code.
        inputs.insert(len(inputs)-int(late_prefix),libc)
        subprocess.run([ld, '--no-entry', '--export-memory', '-o', wasm.name,
                        *('--export=' + name for name in manifest['exports']),
                        *inputs], cwd=stage, check=True)
        reject_imports(wasm)
        record = dict(schema=1, profile=manifest['profile'], objects=objects,
                      wasm=dict(path=wasm.name, sha256=sha(wasm)))
        if driver_opt is not None:
            record['driverOpt'] = driver_opt
        if late_prefix:
            record['latePrefix']=True
        if tail_source is not None:
            record['tailSource'] = tail_source
        if simd_source is not None:
            record['simdSource'] = simd_source
        report.write_text(json.dumps(record, indent=2, sort_keys=True) + '\n', encoding='utf8')
        report.replace(output / report.name)
        wasm.replace(output / wasm.name)
        return record


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--source', type=Path, default=ROOT / 'generated/client')
    parser.add_argument('--output', type=Path, default=ROOT / 'build/web')
    parser.add_argument('--cache', type=Path, help='opt-in local development object cache')
    args = parser.parse_args()
    try:
        record = build(args.source, args.output, int(os.environ.get('JOBS', '2')), args.cache)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f'Build failed: {error}\n')
    print(record['wasm']['sha256'], args.output / 'oblivion.wasm')


if __name__ == '__main__':
    main()
