"""Observe actual FIFO eviction age on successful, nonresident JS Enter calls.

lastN counts are inclusive, not a prediction for a larger FIFO. Only evictions
caused by replacing an occupied slot advance the clock. No addresses are logged.
"""
from tools.analyze.pe import require
from tools.perf import path_lock_sources
from tools.perf.scalar_batch import change

DIGEST = path_lock_sources.DIGEST
GROUPS = ('total', 'site6f1a3f', 'fixedAd7f00')
WIDTH = 5*len(GROUPS)


def prepare(host):
    raw = path_lock_sources.prepare(host)
    change(host, 'critical', [
        ('function criticalSections(guest)', 'function criticalSections(guest,cpu)'),
        ('  let locks,next=0;', '''  let locks,next=0;
  let serial=0,resetAt=0;
  const reuse=Array(15).fill(0);
  function takeReuse() {
    const row=reuse.slice();
    reuse.fill(0);
    return row;
  }
  function recordReuse(r) {
    // Before publishing this acquisition or overwriting an aliased stack.
    const age=serial-r.evicted+1;
    const k=r.evicted<=resetAt?4:age<=4?0:age<=12?1:age<=60?2:3;
    reuse[k]++;
    const sp=cpu[4];
    if (sp>=65536 && sp<=guest.length-8 && mem.getUint32(sp+4,true)===r.p &&
        mem.getUint32(sp,true)===0x6f1a3f) reuse[k+5]++;
    if (r.p===0xad7f00) reuse[k+10]++;
  }'''),
        ('r={p,slot:-1,', 'r={p,evicted:0,slot:-1,'),
        ('      if (resident[next]) evict(resident[next]);', '''      if (resident[next]) {
        resident[next].evicted=++serial;
        evict(resident[next]);
      }
      r.evicted=0;'''),
        ('    locks=module;', '    resetAt=serial;\n    locks=module;'),
        ('        if (r.slot<0) coldEnter++;', '        if (r.slot<0) {coldEnter++;recordReuse(r);}'),
        ('lockProvider,jsLocks', 'lockProvider,jsLocks,takeReuse')])
    change(host, 'runtime', [('criticalSections(guest)', 'criticalSections(guest,cpu)'),
                             ('jsLocks:critical.jsLocks,', 'jsLocks:critical.jsLocks,takeReuse:critical.takeReuse,')])
    return raw


def instrument(routes):
    path_lock_sources.instrument(routes)
    key = path_lock_sources.mix.SOAK
    mime, read = routes[key]
    code = read().decode()
    for marker, replacement in [
        ('  const sourceRows=[];', '  const sourceRows=[],reuseRows=[];\n  rt.takeReuse();'),
        ('        priorJS=currentJS;', '        priorJS=currentJS;\n        reuseRows.push(rt.takeReuse());'),
        ('jsTotals:priorJS,', 'jsTotals:priorJS,reuseRows:reuseRows.splice(0),')]:
        require(code.count(marker) == 1, 'unexpected reuse hook')
        code = code.replace(marker, replacement)
    routes[key] = mime, lambda: code.encode()


def report(row):
    groups = {}
    for i, name in enumerate(GROUPS):
        a, b, c, older, unseen = row[5*i:5*i+5]
        groups[name] = dict(cold=a+b+c+older+unseen, last4=a, last12=a+b, last60=a+b+c,
                            older=older, unseen=unseen)
    return groups


def summarize(samples):
    sources = path_lock_sources.summarize(samples)
    peak = sources['peaks']['near102s']['frame']
    require(not samples[0]['reuseRows'], 'unexpected reuse preroll')
    sums = {name: [0]*WIDTH for name in ('all', 'ordinary')}
    result = {}
    for prev, cur in zip(samples, samples[1:]):
        require(len(cur['reuseRows']) == len(cur['sourceRows']), 'missing reuse rows')
        received = {r[0] for r in cur['demand']['rows'] if sum(r[4:])}
        for i, row in enumerate(cur['reuseRows']):
            frame = prev['frame']+i+1
            require(len(row) == WIDTH and all(type(n) is int and 0 <= n < 2**53 for n in row)
                    and all(row[j] <= row[j % 5] for j in range(5, WIDTH))
                    and sum(row[:5]) == cur['sourceRows'][i][0][3], 'invalid cold Enter partition')
            us, _, wait, park = cur['frameRows'][i]
            for name in sums:
                if name == 'all' or (frame not in received and us-wait-park <= 50000):
                    sums[name] = [a+b for a, b in zip(sums[name], row)]
            if frame == peak:
                result['near102s'] = dict(frame=frame, **report(row))
    for name, row in sums.items():
        result[name] = report(row)
        require(result[name]['total']['cold'] == sources['groups'][name]['jsColdEnter'], 'reuse totals disagree')
    return result
