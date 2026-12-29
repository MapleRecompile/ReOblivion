"""Check the retail WAV buffer refill hypothesis without scheduling additional reads.

Offline: verify the pinned binary and compare recorded ranges against BSA member
boundaries. Optional test routes: call instrument after sound_windows.instrument.
Only counts and validated lengths leave the worker, never stack words or PCM.
"""
from bisect import bisect_right
from collections import Counter
import json
import os

from tools.analyze.pe import BASE, REPORT, load, require
from tools.perf import sound_demand, sound_windows as windows

DEFAULT = REPORT / 'lock-reuse-sounds-io3-120s-1920x1080-76eefdad55d6-local.json'
CAP = 128*1024


def verify_code():
    image, _, _ = load()
    for va, expected in {
        0x6919e9: 'call 0x42b010', 0x42b02b: 'call dword ptr [ecx + 4]',
        0x42be3f: 'mov dword ptr [esi], 0x9f1bbc', 0x42be8c: 'call 0x42ee50',
        0x42ee69: 'mov dword ptr [ecx + 4], 0x42eb50',
        0x42eb60: 'call dword ptr [eax + 0x38]', 0x42ab7f: 'call 0x42aab0',
        0x42a520: 'mov dword ptr [0xab0978], 0x20000',
        0x42be91: 'mov eax, dword ptr [0xab0978]', 0x42be9e: 'cmp ebp, -1',
        0x42bea3: 'mov edi, eax', 0x42bea8: 'mov dword ptr [esi + 0xc], edi',
        0x42ab04: 'mov eax, dword ptr [ebx + 0xc]', 0x42ab0a: 'jbe 0x42ab27',
        0x42ab14: 'call 0x42a9f0', 0x42ab2a: 'push eax', 0x42ab2e: 'call 0x42a9f0',
        0x42aa55: 'mov eax, dword ptr [esi + 0x150]', 0x42aa64: 'jbe 0x42aa6c',
        0x42aa74: 'call 0x70a190', 0x70a1a0: 'call 0x96486d', 0x964892: 'call 0x964784',
        0x964809: 'div dword ptr [ebp - 4]', 0x96480e: 'sub eax, edx',
        0x964815: 'call 0x96f6b2', 0x96482e: 'call 0x969172',
        0x9691bc: 'call 0x96f6b2', 0x96f704: 'call 0x96f4d7',
        0x96f551: 'call dword ptr [0x9eb098]',
    }.items():
        _, _, op, operands = next(image.md.disasm_lite(image.data[va-BASE:va-BASE+15], va))
        require(op+' '+operands == expected, f'changed sound instruction {va:#x}')
    for va, target in [(0x691a68, 0x6919cb), (0x9f1bbc+0x38, 0x42ab70)]:
        require(int.from_bytes(image.data[va-BASE:va-BASE+4], 'little') == target, 'changed sound table')


def partition(size):
    """Full 128 KiB refills, then the direct CRT multiple and a partial block."""
    whole, tail = divmod(size, CAP)
    direct, remainder = divmod(tail, 512)
    return [CAP]*whole + ([512*direct] if direct else []) + ([512] if remainder else [])


def compare(samples, members):
    windows.summarize(samples)
    starts = [a for a, _, _ in members]
    rows = [r for w in samples[1:] for r in w['soundWindows']]
    i = 0
    result = Counter()
    while i < len(rows):
        frame, pos = rows[i][:2]
        idx = bisect_right(starts, pos)-1
        require(idx >= 0 and pos < members[idx][1], 'not in a sound member')
        start, end, _ = members[idx]
        j = i
        while i < len(rows) and rows[i][:2] == [frame, pos] and pos < end:
            pos += rows[i][3]
            i += 1
        group = rows[j:i]
        matches = group[0][1] == start and [r[3] for r in group] == partition(end-start)
        asynchronous = sum(bool(r[5]) for r in group)
        result.update(groups=1, matchingGroups=int(matches), asyncGroups=int(asynchronous>0),
                      matchingAsyncGroups=int(matches and asynchronous>0), asyncCalls=asynchronous,
                      matchingAsyncCalls=asynchronous if matches else 0,
                      asyncTails=sum(bool(r[5]) and r[3]==512 for r in group))
    return dict(result)


# Fixed offsets from ESP at ReadFile entry, derived from the pinned prologues.
# Both CRT SEH frames consume 44 bytes each before pushing call arguments.
# The single-character fill path adds 12 bytes versus the direct read.
PROBE = """const soundParents=[];
export function takeSoundParents(){return soundParents.splice(0);}
function soundParent(get,frame,capacity) {
  const p=frame?.start;
  if (!Number.isInteger(p) || p<65536 || p+376>capacity) return [0];
  const at=k=>get(p+k);
  if (at(0)!==0x96f557 || at(52)!==0x96f709) return [0];
  const fill=at(112)===0x9691c1 && at(132)===0x964833;
  if (!fill && at(112)!==0x96481a) return [0];
  const word=k=>at(k+(fill?12:0));
  if (word(152)!==0x964897 || word(216)!==0x70a1a5 || word(236)!==0x42aa79 ||
      word(224)!==1 || word(228)!==word(244)) return [1];
  if (word(260)!==0x42ab33 && word(260)!==0x42ab19) return [2];
  if (word(296)!==0x42ab84 || word(312)!==0x42eb63 || word(324)!==0x42b02e ||
      word(352)!==0x6919ee || word(304)!==word(320) || word(304)!==word(336) ||
      word(304)!==word(360) || word(304)>16384 || word(268)>131072 ||
      word(244)>word(268)) return [3];
  return [word(260)===0x42ab33?4:5,+fill,word(304),word(268),word(244)];
}
"""


def instrument(routes):
    """Add a parallel row for every completed sound_windows read. No extra I/O."""
    for path, prefix, marker, insert in [
        (windows.FILES, PROBE, '          soundCalls.push([',
         '          soundParents.push(soundParent(get,frame,guest.length));\n'),
        (windows.SOAK, "import {takeSoundParents} from '/web/vfs/read_files.mjs';\n",
         'soundWindows:takeSoundWindows(', 'soundParents:takeSoundParents(),')]:
        mime, read = routes[path]
        code = read().decode()
        require(code.count(marker)==1 and 'takeSoundParents' not in code, 'unexpected sound probe')
        data = (prefix+code.replace(marker, insert+marker)).encode()
        routes[path] = mime, lambda payload=data: payload


def summarize(samples):
    windows.summarize(samples)
    result = {}
    for w in samples:
        rows = w['soundWindows']
        require(len(rows)==len(w['soundParents']), 'missing caller observations')
        counts = result.setdefault('soak' if w['frame'] else 'startup', Counter())
        for row, parent in zip(rows, w['soundParents']):
            require(parent and all(type(v) is int and v>=0 for v in parent), 'invalid caller data')
            kind = parent[0]
            require(kind<=5 and len(parent)==(1 if kind<4 else 5), 'invalid caller kind')
            counts['calls'] += 1
            counts['stage'+str(kind)] += 1
            if kind>=4:
                _, fill, request, buffer, actual = parent
                require(fill<=1 and request<=16384 and actual<=buffer<=CAP, 'invalid sound lengths')
                counts['maxIOProc'] = max(request, counts['maxIOProc'])
                counts['maxMemberRead'] = max(actual, counts['maxMemberRead'])
                counts['clipped'] += int(actual<buffer)
                counts['fill'] += fill
                counts['matchedAsync'] += int(bool(row[5]))
    return {key:dict(value) for key,value in result.items()}


if __name__ == '__main__':
    verify_code()
    data = json.loads(DEFAULT.read_bytes())
    _, archive = sound_demand.index(os.environ['REOBLIVION_IMAGE'])
    print(json.dumps(compare(data['reload']['soak'], archive)))
