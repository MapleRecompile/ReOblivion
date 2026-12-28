"""Trial a bounded JS import loop on a temporary copy of the host."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def change(root, name, edits):
    path = root / 'web/host' / (name + '.mjs')
    data = path.read_text()
    for before, after in edits:
        if data.count(before) != 1:
            raise ValueError('stale host trial: ' + before)
        data = data.replace(before, after)
    path.write_text(data)


def prepare(root, charge=False):
    # Only a successful, fixed, non-yielding scalar import can continue.
    # Every other event (including Present) returns through normal turn().
    shutil.copytree(ROOT / 'web', root / 'web')
    shutil.copytree(ROOT / 'third_party/RecompCore/web', root / 'third_party/RecompCore/web')
    change(root, 'scheduler', [
        ('return {before,after,completed,', '''function remaining() {
    return tasks.size===1?32:Math.max(4,32+2*current.priority)-turns;
  }
  return {before,after,remaining,completed,''')
    ])
    change(root, 'runtime', [
        ('  function turn(budget,marker) {', '''  function pollBatch(limit,budget,progress) {
    if (!Number.isInteger(limit) || limit<1 || limit>2048) throw RangeError('poll limit');
    progress.count=1;
    return turn(budget,success,progress,limit);
  }
  function turn(budget,marker,progress,limit) {'''),
        ('return {step,poll,run,', 'return {step,poll,pollBatch,run,')
    ])
    if charge:
        return compact(root)
    change(root, 'startup', [
        ('function handle(thread=defaultThread,site,brief)', 'function handle(thread=defaultThread,site,brief,scalarBrief=brief)'),
        ('commit(bound,pc,esp,next,cleanup,eax,site,thread,brief)', 'commit(bound,pc,esp,next,cleanup,eax,site,thread,scalarBrief)'),
    ])
    change(root, 'runtime', [
        ('  function pollBatch(', '  const scalarSuccess=Object.freeze({handled:true});\n  function pollBatch('),
        ('    const reason=w.run(budget);', '''    const bound=progress && scheduling?Math.min(limit,scheduling.remaining()):1;
    let reason,pc,site,esp,result;
    for (;;) {
      reason=w.run(budget);
      pc=cpu[8]; site=last?last[0]:w.last()>>>0; esp=registers[4];
      if (reason!==2 || (pc>=firstUnbound && pc<dynamicEnd)) break;
      const more=bound>1 && progress.count<bound;
      result=host.handle(task.id,scheduling?site:undefined,marker,more?scalarSuccess:marker);
      if (result!==scalarSuccess) break;
      progress.count++;
    }'''),
        ('    const pc=cpu[8], site=last?last[0]:w.last()>>>0, esp=registers[4];\n', ''),
        ('    if (reason===2 && (pc<firstUnbound || pc>=dynamicEnd)) {\n      const result=host.handle(task.id,scheduling?site:undefined,marker);','    if (reason===2 && (pc<firstUnbound || pc>=dynamicEnd)) {'),
        ('    const result=scheduling.after(event);','    result=scheduling.after(event);'),
    ])


def compact(root):
    """Try direct scalar stops and one scheduler update per completed run."""
    # Extract the live checks and CPU commit, so the fast route still runs
    # real providers and validates the same call frame and return values.
    startup = (root / 'web/host/startup.mjs').read_text()
    a = startup.index('    const index=(pc-first)>>>4;')
    b = startup.index('    const stub=pc&15?', a)
    c = startup.index('    if (!Number.isInteger(eax))')
    d = startup.index('    // Only successful scheduled calls', c)
    commit = 'return commit(bound,pc,esp,next,cleanup,eax,site,thread,brief);'
    if startup[a:b].count(commit) != 1:
        raise ValueError('stale scalar commit')
    code = startup[a:b].replace(commit, 'const binding=bound,symbol=bound.symbol;\n' +
                                startup[c:d] + 'return true;')
    change(root, 'startup', [
        ('  return { handle, importGaps, completed };', '''  function advance(thread,pc) {
    if (!stop || stop[0]!==2) return;
''' + code + '''  }
  return { handle, advance, importGaps, completed };''')
    ])
    change(root, 'scheduler', [
        ('return {before,after,remaining,completed,', '''function charge(count,site,pc,esp) {
    if (tasks.size>1) {
      current.pc=pc;
      current.esp=esp;
      current.site=site;
      turns+=count;
    }
  }
  return {before,after,remaining,charge,completed,''')
    ])
    change(root, 'runtime', [
        ('    const reason=w.run(budget);', '''    let reason=w.run(budget),pending;
    if (progress && scheduling && reason===2) {
      const bound=Math.min(limit,scheduling.remaining());
      let count=0,site,pc,esp;
      try {
        while (reason===2 && (cpu[8]<firstUnbound || cpu[8]>=dynamicEnd)) {
          const result=host.advance(task.id,cpu[8]);
          if (result!==true) { pending=result;break; }
          count++;
          site=last?last[0]:w.last()>>>0;
          pc=cpu[8];esp=registers[4];
          if (count===bound) return success;
          progress.count=count+1;
          reason=w.run(budget);
        }
      } finally {
        if (count) scheduling.charge(count,site,pc,esp);
      }
    }'''),
        ('const result=host.handle(task.id,', 'const result=pending??host.handle(task.id,'),
    ])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('build', nargs='?', default='build/post')
    parser.add_argument('--pairs', type=int, default=1)
    parser.add_argument('--charge', action='store_true', help='publish scheduler state once per batch')
    parser.add_argument('--adaptive', action='store_true', help='cool down after low-hit windows')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        prepare(Path(tmp), args.charge)
        subprocess.run(['node', '--test', 'tests/perf/scalar_batch.mjs'], check=True, cwd=ROOT,
                       env={**os.environ, 'REOBLIVION_SCALAR_BATCH': tmp, 'REOBLIVION_SCALAR_BUILD': args.build})
        for n in range(args.pairs * 2):
            cmd = ['node', 'tools/perf/scalar_batch.mjs', tmp, args.build]
            if n % 2:
                cmd.append('--reverse')
            if args.adaptive:
                cmd.append('--adaptive')
            subprocess.run(cmd, check=True, cwd=ROOT)


if __name__ == '__main__':
    main()
