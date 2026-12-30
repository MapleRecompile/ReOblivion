"""Emit a lean seven-path build with only the measured store guards folded."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.perf import store_pair as pair
from tools.perf.driver_sizes import sections

LEAN = 'ae8bf5ca791f347f332d06c665018f8b0c40697c4c6d7a489eec2db1194cd1ec'


def lower(data, *, list_miss=False, object_chain=False):
    payloads, labels, bodies = pair.layout(data, list_miss=list_miss, object_chain=object_chain)
    chosen = pair.discover(labels, bodies)
    code = payloads[10]
    dest = bytearray()
    prev = count = 0
    for i,(sites,_) in chosen.items():
        if not sites:
            continue
        start,end,body = bodies[i]
        require(prev <= start, 'overlapping hot functions')
        dest += code[prev:start]
        dest += pair.sized(pair.splice(body, sites, {}, {}))
        count += len(sites)
        prev = end
    dest += code[prev:]
    require(count == 12185, 'unexpected store site count')
    # Keep every original function index, local, call operand and export.
    result = bytearray(data[:8])
    prev = 8
    for tag,a,b in sections(data,8,len(data)):
        result += b'\x0a'+pair.sized(dest) if tag == 10 else data[prev:b]
        prev = b
    return result


def release(build, output, *, list_miss=False, object_chain=False):
    from tools.perf.lean_engine import copy_release
    from tools.perf.play_compact import scan_objects
    require(not output.exists() and not output.is_symlink(), 'fresh lean output required')
    base, expected, mode = pair.BASE, LEAN, 'store-pair-lean'
    if object_chain:
        require(list_miss, '--object-chain requires --list-miss')
        from tools.perf.object_list import FULL, LEAN as OBJECT_LEAN
        base, expected, mode = FULL, OBJECT_LEAN, 'object-list-lean'
    elif list_miss:
        from tools.perf.list_miss import FULL, LEAN as LIST_LEAN
        base, expected, mode = FULL, LIST_LEAN, 'list-miss-lean'
    record = json.loads((build/'objects.json').read_bytes())
    require(record.get('wasm') == dict(path='oblivion.wasm', sha256=base)
            and 'postLink' not in record and record.get('latePrefix') is True,
            'expected full seven-path build')
    options = dict(list_miss=list_miss, object_chain=object_chain)
    scan_objects(record, combined_transform=True, **options)
    data = lower((build/'oblivion.wasm').read_bytes(), **options)
    output.parent.mkdir(exist_ok=True, parents=True)
    with TemporaryDirectory(dir=output.parent) as tmp:
        stage = Path(tmp)/'candidate'
        stage.mkdir()
        wasm = stage/'oblivion.wasm'
        with wasm.open('xb') as out:
            copy_release(data, out)
        digest = sha256(wasm.read_bytes()).hexdigest()
        require(digest == expected, 'unexpected lean store digest')
        record.update(postLink=dict(mode=mode,base=base,sites=12185))
        record['wasm']['sha256'] = digest
        (stage/'objects.json').write_text(json.dumps(record,sort_keys=True,indent=2)+'\n')
        stage.rename(output)
    return record['wasm']


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--list-miss', action='store_true')
    cli.add_argument('--object-chain', action='store_true')
    args = cli.parse_args()
    print(json.dumps(release(args.build,args.output,list_miss=args.list_miss,object_chain=args.object_chain)))
