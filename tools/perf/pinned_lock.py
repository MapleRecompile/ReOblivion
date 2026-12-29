"""Compare four FIFO lock slots with the same FIFO plus one dedicated slot."""
import argparse
import base64
from hashlib import sha256
import json
import os
from pathlib import Path
import sys

from tools.analyze.pe import require
from tools.perf import approach, ini_soak, lock_cache, lock_sites, lock_soak, plane_soak, quick_soak
from tools.perf.lean_engine import LEAN_COLD
from tools.perf.scalar_batch import change
from tools.perf.scalar_soak import SOAK

DIGEST = '51d9c0519d346b12483bbe0a3aa1dff13371a43bcce8f8caee4329c71b421653'


def extend(source):
    for name in ('LOCK_SLOT', 'WRITE_SLOT', 'SET_SLOT', 'TRY_SLOT'):
        anchor = name+'(3)'+(';' if name == 'LOCK_SLOT' else '')
        require(source.count(anchor) == 1, 'unexpected slot '+name)
        source = source.replace(anchor, anchor+'\n'+anchor.replace('3', '4'))
    for marker, value in [
        ('    if (!p) owner=depth=spin=0;', '''    if (i==4 && p && p!=0xad7f00u) return;
    if (!p) owner=depth=spin=0;'''),
        ('    if (field>1) return 0;', '''    if (field>1) return 0;
    if (i==4) {
        U owner=lock_owner4,depth=lock_depth4;
        return field?depth:owner;
    }'''),
        ('static inline U lock_fast(', '''static volatile Counter GLOBAL fixed_enters;
EXPOSE(fixedEnters) Counter fixedEnters(void) { return fixed_enters; }
static inline U lock_fast('''),
        ('hit:\n    addr+=guest;', '''hit:
    if (!exiting && addr==0xad7f00u) fixed_enters++;
    addr+=guest;''')]:
        require(source.count(marker) == 1, 'unexpected lock helper')
        source = source.replace(marker, value)
    return source


def prepare(host):
    base = lock_cache.prepare(host)
    raw = lock_sites.compile_helper(host, extend)
    require(sha256(raw).hexdigest() == DIGEST, 'unexpected pinned helper '+sha256(raw).hexdigest())
    change(host, 'critical', [
        ('  const resident=Array(4).fill(null);', '''  const resident=Array(5).fill(null);
  const fixed=0xad7f00;
  let pinned=false,fixedJS=0;
  function pinLock(on) {
    if (typeof on!=='boolean') throw TypeError('pin mode');
    if (on===pinned) return;
    // Bring even a recursively owned record back to JS. Leave unrelated
    // slots and FIFO cursor intact. The next operation uses the new policy.
    const r=records.get(fixed);
    if (r && r.slot>=0) evict(r);
    pinned=on;
  }'''),
        ('    if (r.slot<0) {\n      if (resident[next])', '''    if (r.slot<0 && pinned && r.p===fixed) {
      resident[4]=r;
      r.slot=4;
    } else if (r.slot<0) {
      if (resident[next])'''),
        ('    if (locks) publish(r);', '''    if (locks && !leave && !probe && p===fixed) fixedJS++;
    if (locks) publish(r);'''),
        ('available,lockProvider', 'available,lockProvider,pinLock,fixedJS:()=>fixedJS,pinned:()=>pinned')])
    change(host, 'runtime', [
        (base64.b64encode(base).decode(), base64.b64encode(raw).decode()),
        ('lockBatch,lockCount,', '''lockBatch,lockCount,pinLock:critical.pinLock,
    pinStats:()=>[Number(candidate.fixedEnters()),critical.fixedJS(),+critical.pinned()],''')])
    return raw


def install(routes, host):
    lock_soak.install(routes, host)
    ini_soak.install(routes, 'distance', async_music=True)
    approach.install(routes)
    mime, read = routes[SOAK]
    code = read().decode()
    switch = 'rt.lockBatch(trial.enabled());'
    for old, new in [
        ('if (swapped) '+switch, 'if (swapped) rt.pinLock(trial.enabled());'),
        (switch, 'rt.lockBatch(true);\n  rt.pinLock(trial.enabled());'),
        ('  const locks=[];', '''  const locks=[],pinRows=[];
  let priorPin=rt.pinStats();'''),
        ('        lastLocks=totalLocks;', '''        lastLocks=totalLocks;
        const pin=rt.pinStats();
        pinRows.push([pin[0]-priorPin[0],pin[1]-priorPin[1],pin[2]]);
        priorPin=pin;'''),
        # sample() runs for preroll as well as both timed windows.
        ('lockHits:rt.lockCount(),', 'lockHits:rt.lockCount(),pinRows:pinRows.splice(0),pinTotals:priorPin.slice(0,2),')]:
        require(code.count(old) == 1, 'unexpected pin trial hook '+old)
        code = code.replace(old, new)
    routes[SOAK] = mime, lambda: code.encode()


def verify(samples):
    lock_soak.verify(samples, timing=True)
    orders = quick_soak.order_summaries(samples, False)
    coverage = {}
    require(samples[0].get('pinRows') == [], 'unexpected pin preroll')
    for sample in samples:
        totals = sample.get('pinTotals')
        require(isinstance(totals, list) and len(totals) == 2 and
                all(type(n) is int and 0 <= n < 2**53 for n in totals), 'invalid pin totals')
    for before, after in zip(samples, samples[1:]):
        key, rows, end = plane_soak.check_paired(before, after, *plane_soak.fixed_batches(before, after))
        pins = after['pinRows']
        require(len(pins) == len(rows) and end > 32, 'missing pin samples')
        arms = {arm: dict(frames=0, cached=0, js=0, lockHits=0) for arm in 'AB'}
        totals = list(before['pinTotals'])
        for i, (cached, js, on) in enumerate(pins):
            arm = key[i % 8]
            hit = after['locks'][i]
            used = 2*after['scanned'][i]+after['states'][i]+after['inlined'][i]
            require(all(type(v) is int and v >= 0 for v in (cached, js, on)) and on == int(arm == 'B')
                    and cached <= hit and used+hit+js <= rows[i][1], 'pin mode or budget')
            totals[0] += cached
            totals[1] += js
            if 32 <= i < end:
                entry = arms[arm]
                entry['frames'] += 1
                entry['cached'] += cached
                entry['js'] += js
                entry['lockHits'] += hit
        require(totals == after['pinTotals'], 'pin totals disagree')
        for arm, entry in arms.items():
            require(entry['frames'] == orders[key][arm]['n'] and entry['cached'], 'inactive fixed lock')
            entry['jsShare'] = entry['js']/(entry['js']+entry['cached'])
        coverage[key] = arms
    return dict(orders=orders, pinCoverage=coverage)


def run(image, chrome, key, build):
    data = plane_soak.inline_run(image, chrome, key, build, LEAN_COLD, 'lock', install,
                                 module=sys.modules[__name__])
    ini_soak.record(data, 'distance', async_music=True)
    lock_soak.check_preset(data['ini'], 'distance')
    data['summary'].update(verify(data['reload']['soak']), approach=approach.verify(data['reload']))
    data.update(mergeModes='on', lockModes='on', preset='distance', pinModes=dict(A='off', B='on'))
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(data['summary']['pinCoverage'])
