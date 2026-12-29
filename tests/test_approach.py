import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import routes,prepare
from tools.analyze.pe import ROOT
from tools.perf import approach,ini_soak,lock_soak,opt_soak

SCRIPT="""
let now=150,waits=0;
const performance={now:()=>now};
function setTimeout(done,ms) {
  // Deliberate timer jitter, plus a single long frame in the caller.
  waits++;
  now+=ms+.25;
  done();
}
const pace=approachPacer();
await pace.wait(95,undefined);
await pace.wait(100,101);
for (let i=0;i<=36;i++) {
  now+=i===10?85:25;
  await pace.wait(101+i,101);
}
const finish=now;
await pace.wait(138,101);
await pace.wait(153,101);
if (finish!==now || waits<28) throw Error('unexpected pacing outside approach');
const gap=approachPacer();
await gap.wait(101,101);
await gap.wait(103,101).then(()=>{throw Error('lost frame accepted');},()=>{});
console.log(JSON.stringify(pace.record));
"""


class Approach(unittest.TestCase):
    def test_deadlines_do_not_accumulate_delays(self):
        record=json.loads(subprocess.check_output(['node','--input-type=module'],
                          input=approach.PACER+SCRIPT,text=True))
        game=dict(firstScene=101,movement=dict(down=109,up=133,end=153,polls=24),approach=record)
        summary=approach.verify(game)
        self.assertEqual(summary['settleFrames'],16)
        self.assertLess(abs(summary['keyWindowMs']-1200),1)
        self.assertGreater(summary['maxLateMs'],34)
        for broken in [dict(record,periodMs=51),dict(record,elapsedUs=record['elapsedUs'][:-1]),
                       dict(record,elapsedUs=[0]*37),dict(record,elapsedUs=[False]+record['elapsedUs'][1:])]:
            with self.assertRaises(ValueError):
                approach.verify(dict(game,approach=broken))

    def test_only_approach_worker_and_save_scene_are_patched(self):
        files=routes()
        profile=ini_soak.PROFILE
        files[profile]=('text/javascript',(ROOT/profile[1:]).read_bytes)
        with TemporaryDirectory() as folder:
            host=Path(folder)
            prepare(host)
            lock_soak.install(files,host,timing=True,seconds=120)
            ini_soak.install(files,'distance',async_music=True)
            opt_soak.instrument(files)
            old={path:read() for path,(_,read) in files.items()}
            approach.install(files)
            changed={p for p,(_,read) in files.items() if old[p]!=read()}
            self.assertEqual(changed,{approach.SAVE,ini_soak.WORKER})
            for path in changed:
                subprocess.run(['node','--input-type=module','--check'],input=files[path][1](),check=True)
            save=files[approach.SAVE][1]().decode()
            self.assertLess(save.index('await exterior.paceApproach'),save.index('samples=await soak('))
            self.assertEqual(save.count('await exterior.paceApproach'),1)
