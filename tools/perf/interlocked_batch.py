"""Extend an isolated Interlocked trial with bounded unobserved import batches."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import build, sha, snapshot
from tools.perf.interlocked_trial import trial


def replace(path,old,new):
    text=path.read_text()
    require(text.count(old)==1,'unexpected '+path.name+' hook: '+old)
    path.write_text(text.replace(old,new))


def prepare(source,output):
    trial(source,output)
    dest=output/'source'
    m=snapshot(dest)
    helper=Path(__file__).with_name('interlocked_batch.inc')
    with (dest/'driver.cpp').open('ab') as stream:
        stream.write(b'\n'+helper.read_bytes())
    m['exports'].extend(['run_refs','ref_result'])
    m['files']['driver.cpp']=sha(dest/'driver.cpp')
    for p in (helper,Path(__file__)):
        m['generator']['tools/perf/'+p.name]=sha(p)
    (dest/'manifest.json').write_text(json.dumps(m,indent=2,sort_keys=True)+'\n')

    host=output/'host/web/host'
    scheduler=host/'scheduler.mjs'
    require(scheduler.read_text().count('turns<Math.max(4,32+2*current.priority)')==1,'unexpected quantum')
    replace(scheduler,'  return {before,after,completed,','''  // Called only after before() has chosen a runnable task.
  function quota(n) {
    const available=tasks.size===1?32:Math.max(4,32+2*current.priority)-turns;
    return Math.min(32,n,available);
  }
  function charge(n,row) {
    if (tasks.size===1 && !current.suspended) return;
    current.pc=row[2];
    current.site=row[3];
    current.esp=row[4];
    turns+=n;
  }
  return {quota,charge,before,after,completed,''')
    runtime=host/'runtime.mjs'
    replace(runtime,'  const unobserved=pair?accelerated:poll;', '''  const unobserved=poll;
  const row=pair && w.run_refs && new Uint32Array(w.memory.buffer,w.ref_result(),5);
  function grouped(limit,budget) {
    if (!Number.isInteger(budget) || budget<1 || budget>1e6) throw RangeError('block budget');
    while (limit>0) {
      const idle=scheduling.before();
      if (idle) return idle;
      const task=scheduling.current();
      const cap=scheduling.quota(limit);
      let reason;
      if (cap>0 && locals.attached(task.id)) {
        try {
          reason=w.run_refs(budget,pair.inc.pc,pair.dec.pc,cap);
        } finally {
          const n=row[0]+row[1];
          if (n) {
            pair.inc.counter.count+=row[0];
            pair.dec.counter.count+=row[1];
            scheduling.charge(n,row);
            limit-=n;
          }
        }
        if (reason===0x1003) continue;
      } else reason=w.run(budget);
      // The first unsupported stop still belongs to this quantum. Do not
      // enter the driver again or call before() before consuming it.
      const result=finish(reason,task,success);
      limit--;
      if (!result.handled && !result.blocked) return result;
    }
    return {reason:'call-budget',pc:w.pc()>>>0};
  }''')
    replace(runtime,'    const next=observe==null?unobserved:step;', '''    if (row && observe==null) return grouped(limit,blockBudget);
    const next=observe==null?unobserved:step;''')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument('--cache',type=Path)
    args=parser.parse_args()
    prepare(args.source,args.output)
    print(build(args.output/'source',args.output/'build',1,args.cache)['wasm']['sha256'])
