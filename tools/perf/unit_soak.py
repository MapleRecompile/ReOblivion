"""Collect per-unit counts and ordered PC samples on a paced exterior replay."""
import argparse
from bisect import bisect_right
from hashlib import sha256
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.build_client import sha
from tools.perf import lock_soak, outdoor_engine, outdoor_io, unit_counts

ENGINE = 'unit-counts'
FIXED_LIMIT = 40000
BASES = 'ececebf0744f5ccb9c97ee35b9a8152ab0db517c949e6f5e16f944029b1d31c8'
SETUP = """
  const unitData=rt.unitData,unitTotal=381,mask=0x3fffff;
  const snapshot=()=>unitData.slice(0,unitTotal+1);
  let prevUnits=snapshot(),peakUnits,ordinaryUnits;
  const unitCalls=[];
  function grabUnits(n) {
    const counts=Array.from(unitData.subarray(0,unitTotal+1),(v,i)=>(v-prevUnits[i])>>>0);
    if (counts[unitTotal]>mask+1) throw Error('PC ring exhausted');
    const trace=new Uint32Array(counts[unitTotal]);
    const at=prevUnits[unitTotal]&mask,first=Math.min(trace.length,mask+1-at);
    trace.set(unitData.subarray(1024+at,1024+at+first));
    if (first<trace.length) trace.set(unitData.subarray(1024,1024+trace.length-first),first);
    return {frame,counts,locks:n,trace};
  }"""
RECORD = """
        const frameLocks=locks.at(-1);
        unitCalls.push((unitData[unitTotal]-prevUnits[unitTotal])>>>0);
        if (locks.length===256) ordinaryUnits=grabUnits(frameLocks);
        if (!peakUnits || frameLocks>peakUnits.locks) peakUnits=grabUnits(frameLocks);
        prevUnits.set(unitData.subarray(0,unitTotal+1));"""
FINISH = """
    // Do not sort, filter or serialize the PC ring during the timed run.
    for (const sample of samples.slice(1)) {
      const record=sample.unitSample;
      const selected=[];
      for (const pc of record.trace)
        if (pc>=0x65eded && pc<0x664910 && selected.length<32768) selected.push(pc);
      record.trace=selected;
    }
    const freq=new Map(),selected=[];
    for (const pc of peakUnits.trace) {
      freq.set(pc,(freq.get(pc)??0)+1);
      if (pc>=0x630000 && pc<0x63537b && selected.length<65536) selected.push(pc);
    }
    peakUnits.trace=selected;
    peakUnits.top=Array.from(freq).sort((a,b)=>b[1]-a[1]||a[0]-b[0]).slice(0,128);
    samples.at(-1).unitPeak=peakUnits;
"""


def finish(ordered):
    if not ordered:
        return FINISH
    # At most 4 * 40000 * 9 B of decimal PCs in addition to the existing
    # peak and counter report. Refuse to analyze a truncated fixed frame.
    return FINISH.replace('pc>=0x65eded && pc<0x664910 && selected.length<32768',
                          f'selected.length<{FIXED_LIMIT}')


def instrument(routes, ordered=False):
    for name, edits in (
        (lock_soak.RUNTIME, [('sidecarActive:!!candidate,', 'unitData:new Uint32Array(w.unit_counts.buffer),')]),
        (lock_soak.SOAK, [
            ('  const locks=[];', SETUP),
            ('        lastLocks=totalLocks;', RECORD),
            ('lockHits:rt.lockCount(),', 'unitTotals:Array.from(prevUnits),unitSample:ordinaryUnits,unitCalls:unitCalls.splice(0),'),
            ('    return samples;', finish(ordered))])):
        mime, read = routes[name]
        code = read().decode()
        for marker, extra in edits:
            require(code.count(marker) == 1, 'unexpected unit hook '+marker)
            code = code.replace(marker, extra+marker if marker == '    return samples;' else marker+extra)
        routes[name] = mime, lambda code=code: code.encode()


def run(image, chrome, key, build, ordered=False):
    freeze = outdoor_engine.freeze

    def capture(routes, pinned=None):
        instrument(routes, ordered)
        return freeze(routes, pinned)

    digest = unit_counts.LIST_DIGEST if ordered else unit_counts.DIGEST
    require(sha(build/'oblivion.wasm') == digest, 'unexpected unit engine')
    with patch.dict(outdoor_engine.ENGINES, {ENGINE: digest}), patch.object(outdoor_engine, 'freeze', capture):
        data = outdoor_io.run(image, chrome, key, build, engine=ENGINE, timer=True)
    data['unitBases'] = json.loads((build/'objects.json').read_bytes())['postLink']['units']
    return data


def vector(values):
    require(isinstance(values, list) and len(values) == unit_counts.COUNT+1 and
            all(type(n) is int and 0 <= n < 2**32 for n in values), 'invalid unit vector')
    return values


def top(bases, counts, limit=12):
    return [[f'{pc:08x}', n] for pc, n in sorted(zip(bases, counts), key=lambda x: (-x[1], x[0]))
            if n][:limit]


def check_sample(bases, prev, sample, record, peak, ordered=False):
    frame = record['frame']
    offset = frame-prev['frame']-1
    counts = vector(record['counts'])
    require(0 <= offset < len(sample['locks']) and sample['locks'][offset] == record['locks'] and
            sample['unitCalls'][offset] == counts[-1] == sum(counts[:-1]) and
            all(n <= (b-a) % 2**32 for n,a,b in zip(counts,prev['unitTotals'],sample['unitTotals'])),
            'unmatched frame counters')
    start, stop, cap = (0x630000, 0x63537b, 65536) if peak else (0x65eded, 0x664910, 32768)
    if ordered and not peak:
        start, stop, cap = bases[0], 0x9dd94c, FIXED_LIMIT
        require(counts[-1] <= cap, 'incomplete ordered sample')
    filtered = [n if start <= pc < stop else 0 for pc,n in zip(bases, counts)]
    trace = record['trace']
    require(len(trace) == min(cap, sum(filtered)), 'missing PC samples')
    seen = [0]*len(bases)
    for pc in trace:
        require(type(pc) is int and start <= pc < stop, 'invalid trace PC')
        seen[bisect_right(bases, pc)-1] += 1
    require(all(n <= c for n,c in zip(seen,filtered)), 'excess PC samples')
    if peak:
        freq = record['top']
        require(0 < len(freq) <= 128 and len({pc for pc,n in freq}) == len(freq)
                and freq == sorted(freq, key=lambda r: (-r[1], r[0])), 'invalid peak ranking')
        bucket = [0]*len(bases)
        for pc,n in freq:
            require(type(pc) is int and bases[0] <= pc <= 0x9dd94b and type(n) is int and n > 0,
                    'invalid peak frequency')
            bucket[bisect_right(bases, pc)-1] += n
        require(all(n <= c for n,c in zip(bucket,counts)), 'excess peak frequency')
    return dict(frame=frame, locks=record['locks'], calls=counts[-1], top=top(bases, counts),
                sampled=len(trace), selected=sum(filtered))


def summarize(bases, samples, ordered=False):
    require(sha256(json.dumps(bases).encode()).hexdigest() == BASES, 'unexpected unit order')
    require(len(samples) == 5 and samples[0]['frame'] == 0 and not samples[0]['unitCalls'],
            'invalid unit checkpoints')
    windows = []
    totals = [0]*(unit_counts.COUNT+1)
    for prev, cur in zip(samples, samples[1:]):
        calls = cur['unitCalls']
        require(len(calls) == len(cur['frameRows']) == len(cur['locks']) == cur['frame']-prev['frame']
                and len(calls) >= 256 and all(type(n) is int and 0 <= n <= unit_counts.RING for n in calls),
                'misaligned unit series')
        counts = [(b-a) % 2**32 for a,b in zip(vector(prev['unitTotals']),vector(cur['unitTotals']))]
        require(sum(calls) == counts[-1] == sum(counts[:-1]), 'inconsistent unit totals')
        totals = [a+b for a,b in zip(totals, counts)]
        fixed = check_sample(bases, prev, cur, cur['unitSample'], False, ordered)
        require(fixed['frame'] == prev['frame']+256, 'unexpected fixed frame')
        windows.append(dict(frames=len(calls), calls=sum(calls), top=top(bases,counts), sample=fixed))
    last = samples[-1]
    peak = check_sample(bases, samples[-2], last, last['unitPeak'], True)
    locks = [n for sample in samples[1:] for n in sample['locks']]
    require(peak['locks'] == max(locks) and peak['frame'] == locks.index(max(locks))+1, 'wrong peak')
    ordinary = [n for sample in samples[1:] for n, (us,_,wait,_) in
                zip(sample['unitCalls'][1:], sample['frameRows'][1:]) if not wait and us <= 50000]
    require(ordinary, 'no ordinary frames')
    return dict(windows=windows, peak=peak, calls=totals[-1], top=top(bases, totals),
                ordinary=len(ordinary), meanOrdinary=sum(ordinary)/len(ordinary))


def evidence(data):
    ordered = data['reload']['wasmSha256'] == unit_counts.LIST_DIGEST
    digest = unit_counts.LIST_DIGEST if ordered else unit_counts.DIGEST
    with patch.dict(outdoor_engine.ENGINES, {ENGINE: digest}):
        outdoor_io.evidence(data, ENGINE)
    return summarize(data['unitBases'], data['reload']['soak'], ordered)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--ordered-list', action='store_true', help='capture all fixed-frame cold dispatches on list-miss')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.ordered_list)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(evidence(data))
