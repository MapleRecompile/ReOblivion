"""Private, paired Wasm lowering of adjacent watch and dirty zero tests."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.perf.cold_map import BASE, const, extend, sized, u
from tools.perf.driver_sizes import names, number, sections

CANDIDATE = '2d187f4bd9eb5bad11a406789da0f8bab6dd672c587bf515f47cc4279b9c5198'
WATCH = 1080994628
DIRTY = WATCH + 4


def load32(addr):
    return const(0) + b'\x28\x02' + u(addr)


# Only a zero comparison consumes the OR. There is no intervening
# instruction, and neither load can trap in this fixed-size memory.
PAIR = load32(DIRTY) + load32(WATCH) + b'\x72\x45'
WIDE = const(0) + b'\x29\x02' + u(WATCH) + b'\x50'


def skip(raw, p):
    while raw[p] >= 128:
        p += 1
    return p+1


def locals_end(body):
    groups,p = number(body, 0, len(body))
    for _ in range(groups):
        p = skip(body, p) + 1
    return p


def inspect(body):
    # Decode only the instruction set used by the pinned hot code.
    # Recognizing the byte string inside another operand is not sufficient.
    matches, calls = [], {}
    p = locals_end(body)
    end = len(body)
    while p < end:
        at = p
        op = body[p]
        p += 1
        if op == 0x41 and body.startswith(PAIR, at):
            matches.append(at)
            p = at + len(PAIR)
        elif op == 0x10:
            index,p = number(body, p, end)
            calls[at] = (index,p)
        elif op in (2,3,4,12,13,0x20,0x21,0x22,0x23,0x24,0x41,0x42):
            p = skip(body, p)
        elif op == 0x0e:
            count,p = number(body, p, end)
            for _ in range(count+1):
                p = skip(body, p)
        elif 0x28 <= op <= 0x3e:
            p = skip(body, skip(body, p))
        elif op in (0x43,0x44):
            p += 4 if op == 0x43 else 8
        elif op == 0xfc:
            sub,p = number(body, p, end)
            if sub == 10:
                p = skip(body, skip(body, p))
            elif sub == 11:
                p = skip(body, p)
            else:
                require(sub < 8, 'unsupported prefixed instruction')
        elif op not in (0,1,5,11,15,0x1a,0x1b) and not 0x45 <= op <= 0xc4:
            raise ValueError(f'unsupported hot instruction {op:#x} at {at}')
    require(p == end and body[-1] == 11, 'incomplete function')
    return matches, calls


def call_operand(index):
    # Match the linker's five-byte relocation and keep every call the
    # same size, independent of the index assigned to the copy.
    return bytes(0x80 | ((index >> n) & 127) for n in (0,7,14,21)) + bytes([index >> 28])


def splice(body, sites, calls, copies):
    chunks = [(p,p+len(PAIR),WIDE) for p in sites]
    for p,(index,end) in calls.items():
        if index in copies:
            require(end-p == 6, 'unexpected call relocation')
            chunks.append((p,end,b'\x10'+call_operand(copies[index])))
    pos = 0
    out = bytearray()
    for start,end,raw in sorted(chunks):
        require(pos <= start < end <= len(body), 'overlapping changes')
        out.extend(body[pos:start])
        out.extend(raw)
        pos = end
    out.extend(body[pos:])
    return bytes(out)


def layout(data, *, list_miss=False, object_chain=False):
    expected = BASE
    if object_chain:
        require(list_miss, 'object chain requires list miss')
        from tools.perf.object_list import FULL
        expected = FULL
    elif list_miss:
        from tools.perf.list_miss import FULL
        expected = FULL
    require(sha256(data).hexdigest() == expected, 'expected full seven-path engine')
    payloads = {}
    labels = {}
    for k,a,b in sections(data,8,len(data)):
        if k:
            payloads[k] = data[a:b]
        elif data[a:a+5] == b'\x04name':
            for part,start,end in sections(data,a+5,b):
                if part == 1:
                    labels,_ = names(data,start,end)
    require(list(payloads) == [1,3,5,6,7,10,11] and labels.get(32) == 'run' and
            payloads[6][0] == 1, 'unexpected engine')
    code = payloads[10]
    count,p = number(code,0,len(code))
    bodies = {}
    for i in range(count):
        start = p
        size,p = number(code,p,len(code))
        if i in labels:
            bodies[i] = (start,p+size,code[p:p+size])
        p += size
    require(p == len(code) and labels.keys() == bodies.keys(), 'bad linked bodies')
    return payloads, labels, bodies


def discover(labels, bodies):
    pending = [32]
    seen = {}
    while pending:
        i = pending.pop()
        if i in seen:
            continue
        info = inspect(bodies[i][2])
        seen[i] = info
        pending.extend(j for j,_ in info[1].values() if j in labels)
    changed = {i for i,(sites,_) in seen.items() if sites}
    while True:
        more = {i for i,(_,calls) in seen.items() if any(j in changed for j,_ in calls.values())}
        if more <= changed:
            break
        changed.update(more)
    require(32 in changed and all(j != 32 for _,calls in seen.values() for j,_ in calls.values()),
            'recursive or unchanged run')
    return {i:seen[i] for i in sorted(changed)}


def paired(data):
    raw, labels, bodies = layout(data)
    selected = discover(labels,bodies)
    code = raw[10]
    n,_ = number(code,0,len(code))
    types = raw[3]
    count,p = number(types,0,len(types))
    require(n == count == len(types)-p and types[p+32] == 6, 'wrong type vector')
    copies = {i: n+j for j,i in enumerate(selected)}
    original, select, total = n+len(copies), n+len(copies)+1, n+len(copies)+2
    # Either arm calls a private copy of run, including for zero budget.
    # Global 0 remains the stack pointer; data and guest addresses never move.
    wrapper = (b'\x00\x23\x02\x23\x01\x6a\x24\x02' +
               b'\x23\x01\x04\x7f\x20\x00\x10'+u(copies[32])+
               b'\x05\x20\x00\x10'+u(original)+b'\x0b\x0b')
    start,end,run = bodies[32]
    code = code[:start]+sized(wrapper)+code[end:]
    cloned = [splice(bodies[i][2], *selected[i], copies) for i in selected]
    saved = sum(len(bodies[i][2])-len(body) for i,body in zip(selected,cloned))
    tests = sum(len(s) for s,_ in selected.values())
    require(saved == tests * (len(PAIR)-len(WIDE)) and tests == 12185 and len(selected) == 1124,
            'unexpected store test coverage')
    extra = cloned + [run, b'\x00\x20\x00\x45\x45\x24\x01\x0b', b'\x00\x23\x02\x0b']
    updates = {
        3: extend(types, [types[p+i:p+i+1] for i in selected]+[b'\x06',b'\x09',b'\x04']),
        6: extend(raw[6], [b'\x7f\x01\x41\x00\x0b'] * 2),
        7: extend(raw[7], [sized(key)+b'\x00'+u(idx) for key,idx in
                           ((b'route_select',select), (b'route_count',total))]),
        10: extend(code,[sized(body) for body in extra]),
    }
    result = bytearray(data[:8])
    prev = 8
    for k,a,b in sections(data,8,len(data)):
        result += bytes([k])+sized(updates[k]) if k in updates else data[prev:b]
        prev = b
    return result, dict(functions=len(selected), tests=tests, bodySavings=saved)


def build(base, dest):
    require(not dest.exists() and not dest.is_symlink(), 'fresh output required')
    m = json.loads((base/'objects.json').read_bytes())
    require(m['wasm']['sha256'] == BASE and 'postLink' not in m, 'unexpected object manifest')
    out, info = paired((base/'oblivion.wasm').read_bytes())
    digest = sha256(out).hexdigest()
    require(digest == CANDIDATE, 'unexpected paired lowering')
    info.update(baseline=BASE, candidate=digest)
    m['postLink'] = dict(tool='store_pair', **info)
    m['wasm']['sha256'] = digest
    dest.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=dest.parent) as tmp:
        stage = Path(tmp)/'paired'
        stage.mkdir()
        (stage/'oblivion.wasm').write_bytes(out)
        (stage/'objects.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
        stage.rename(dest)
    return info


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--base',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    args = cli.parse_args()
    print(json.dumps(build(args.base,args.output)))
