"""Check the game-hour gate above the first dense background path frame."""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import path_callers
from tools.perf.scalar_batch import change

DIGEST = 'e2b61d089739f8ef4df63dc248313d1449aff9ec20ae80fd35d08ddd8d513c61'
EXTEND = path_callers.extend
PREPARE = path_callers.prepare
CODE = """
IMPORT(clockVisit) void clockVisit(U,U,U,float,float,float);
static inline float clockValue(U a,U offset) {
    union { U bits; float value; } v={argument(a,offset)};
    return v.value;
}
EXPOSE(hourNow) float hourNow(void) { return clockValue(argument(0xad5064,12),36); }
static inline void clockFrame(U a) {
    // 4529a0 saved two registers. Caller 5f5e20 reserved 64 bytes
    // and saved four registers. Include both call return words.
    U parent=addrAt(a,96),object=argument(a,8);
    if (parent==0x65e446 || parent==0x65e758 || parent==0x65ea02) {
        U old=parent==0x65e758 ? 128 : 124;
        U top=parent==0x65e758 ? 140 : 132;
        clockVisit(object,parent,addrAt(a,top),clockValue(a,old),clockValue(a,old+4),clockValue(a,100));
    } else clockVisit(object,parent,0,0,0,0);
}
"""


def extend(source):
    code = EXTEND(source)
    for old, new in [
        ('static inline U classify(', CODE+'static inline U classify('),
        ('        U event=0,route=0,object=0;', '''        U event=0,route=0,object=0;
        U snapshot=enabled && thread==1 && (p==tid || p==enter) ? load(regs+16) : 0;
        U upper=0;
        if (snapshot && p==enter && addrAt(snapshot,0)==0x497b2a && addrAt(snapshot,8)==0x66c4c2 &&
            addrAt(snapshot,28)==0x63474d) upper=addrAt(snapshot,416);'''),
        ('        if (mark) {\n            observing=', '''        if (snapshot && p==tid && pc==0x4529b2 && addrAt(snapshot,12)==0x5f614e)
            clockFrame(snapshot);
        if (upper) clockVisit(0,0x63474d,upper,0,0,0);
        if (mark) {
            observing=''')]:
        require(code.count(old) == 1, 'unexpected clock hook')
        code = code.replace(old, new)
    return code


RUNTIME = """
  const hourBuffer=new Float64Array(8192*6);
  let hourCount=0,previousHour=0;
  function clockVisit(id,pc,source,old,current,extra) {
    const i=hourCount++*6;
    if (i>=hourBuffer.length) return;
    hourBuffer[i]=id;
    hourBuffer[i+1]=pc;
    hourBuffer[i+2]=source;
    hourBuffer[i+3]=old;
    hourBuffer[i+4]=current;
    hourBuffer[i+5]=extra;
  }
  function takeHours(ordinal) {
    if (hourCount>8192) throw Error('hour overflow');
    const values=[];
    for (let i=0;i<hourCount*6;i+=6) {
      const [id,pc,source,old,current,extra]=hourBuffer.subarray(i,i+6);
      values.push([ordinal(id),pc,source,old,current,extra]);
    }
    return {previousHour,values};
  }
"""


def prepare(host):
    with patch.object(path_callers, 'DIGEST', DIGEST), patch.object(path_callers, 'extend', extend):
        raw = PREPARE(host)
    change(host, 'runtime', [
        ('  const pathClock=', RUNTIME+'  const pathClock='),
        ('advance,pathMark,activity,', 'advance,pathMark,activity,clockVisit,'),
        ('    if (!watching || !pathEvents.length) return;', '    if (!watching) return;'),
        ('      candidate.watch(1);\n      used=0;', '''      if (pathEvents.length) candidate.watch(1);
      previousHour=candidate.hourNow();
      hourCount=0;
      used=0;'''),
        ('return {frame,points:events.map', 'return {frame,hours:takeHours(ordinal),points:events.map')])
    return raw


def run(image, chrome, key, build, *, combined):
    with patch.object(path_callers, 'DIGEST', DIGEST), patch.object(path_callers, 'prepare', prepare):
        return path_callers.run(image, chrome, key, build, combined=combined)


# Return PC -> (manager return, threshold in GameHour units).
GATES = {0x65e446: (0x66367a, 1.0), 0x65e758: (0x6636a2, 0.30000001192092896),
         0x65ea02: (0x6636c1, 0.15000000596046448)}


def summarize(trace, submitted):
    """Re-evaluate observed finite comparisons, respecting guest branch order."""
    from math import isfinite
    previous = trace['previousHour']
    values = trace['values']
    require(type(previous) in (float, int) and 0 <= previous <= 24 and len(values) <= 8192,
            'invalid hour sample')
    parents, checks, roots, causes, times = (Counter() for _ in range(5))
    eligible = set()
    def reason(old, now, extra, limit):
        if now-old >= limit:
            return 'elapsed'
        if old > now:
            return 'rollback'
        if extra:
            return 'forced'
        return 'below'
    for actor, parent, root, old, current, extra in values:
        require(all(type(v) is int and v >= 0 for v in (actor, parent, root)) and
                all(type(v) in (int, float) and isfinite(v) for v in (old, current, extra)),
                'invalid clock record')
        if parent == 0x63474d:
            require(not actor and root and not (old or current or extra), 'invalid queue caller')
            checks[hex(root)] += 1
            continue
        require(actor > 0, 'missing actor')
        parents[hex(parent)] += 1
        if parent not in GATES:
            require(not (root or old or current or extra), 'unexpected gate')
            continue
        caller, limit = GATES[parent]
        roots[hex(root)] += 1
        if parent != 0x65e446 or root != caller:
            continue
        require(old != -1 and 0 <= current <= 24, 'invalid LowProcess clock')
        gate = reason(old, current, extra, limit)
        causes[gate] += 1
        causes['extraNonzero'] += extra != 0
        if gate == 'elapsed' and reason(old, previous, extra, limit) == 'below':
            causes['newlyDue'] += 1
        times[(old, current)] += 1
        eligible.add(actor)
    return dict(previous=previous, actors=sum(parents.values()), parents=dict(parents),
                checkParents=dict(checks), roots=dict(roots), low=dict(causes),
                distinctLow=len(eligible), lowSubmitted=len(set(submitted) & eligible),
                pairs=len(times), common=[[old, now, n] for (old, now), n in times.most_common(8)])


def evidence(data):
    require(data['sidecarSha256'] == DIGEST, 'unexpected hour probe')
    with patch.object(path_callers, 'DIGEST', DIGEST):
        result = path_callers.evidence(data)
    samples = data['reload']['soak']
    trace = next(s['callTrace'] for s in samples if s['callTrace'] is not None)
    marks = next(m for s in samples for n, _, m in s['phases'] if n == result['frame'])
    submitted = [actor for actor, mark in zip(trace['marks'], marks, strict=True) if mark[1] == 1]
    detail = summarize(trace['hours'], submitted)
    require(detail['actors'] >= result['identities']['callerESI']['calls'], 'missing clock visits')
    return dict(frame=result['frame'], identities=result['identities'], **detail)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--combined', action='store_true')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, combined=args.combined)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(json.dumps(evidence(data), indent=2))
