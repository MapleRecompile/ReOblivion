import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import prepare,routes
from tools.analyze.pe import ROOT
from tools.perf import ini_soak,opt_soak,queue_probe


def fixture():
    rows=[dict(frame=0,elapsedMs=0)]
    for i in range(1,5):
        rows.append(dict(frame=i*300,elapsedMs=i*30000,
                         frameRows=[[100000,f,0,20] for f in range((i-1)*300+1,i*300+1)]))
    samples=[[f,f*100000,2000] for f in range(952,1100,7)]
    rows[-1]['queueProbe']=dict(first=950,last=1099,rows=samples)
    return rows


class QueueProbe(unittest.TestCase):
    def test_align_absolute_frame_with_window_rows_and_keep_unavailable_observations(self):
        rows=fixture()
        samples=rows[-1]['queueProbe']['rows']
        samples[0][2]=None
        samples[1][2]=-1
        samples[2][2]=340000
        result=queue_probe.summarize(rows)
        self.assertEqual(result['rows'][0],[952,95200000,None,100000,952,0,20,100000])
        self.assertEqual((result['valid'],result['busy'],result['failed']),(len(samples)-2,1,1))
        self.assertEqual(result['callbackDelayMs']['maximum'],340)
        self.assertEqual(result['callbackDelayMs']['median'],2)
        self.assertEqual(result['presentMs']['median'],100)
        json.dumps(result,allow_nan=False)
        for sample in samples:
            sample[2]=-1
        self.assertIsNone(queue_probe.summarize(rows)['callbackDelayMs'])

    def test_reject_missing_reordered_and_misaligned_samples(self):
        for mutate in (lambda p:p.update(first=952),lambda p:p.update(last=1101),
                       lambda p:p['rows'].pop(),lambda p:p['rows'].reverse(),
                       lambda p:p['rows'][0].__setitem__(1,95300000),
                       lambda p:p['rows'][0].__setitem__(2,-2)):
            rows=fixture()
            mutate(rows[-1]['queueProbe'])
            with self.assertRaises(ValueError):
                queue_probe.summarize(rows)

    def test_compose_with_private_player_and_never_await_in_present(self):
        with TemporaryDirectory() as tmp:
            host=Path(tmp)
            prepare(host)
            files=routes()
            files[ini_soak.PROFILE]=('text/javascript',(ROOT/ini_soak.PROFILE[1:]).read_bytes)
            opt_soak.lock_soak.install(files,host,timing=True,seconds=120)
            opt_soak.instrument(files)
            before=files.copy()
            queue_probe.instrument(files)
            self.assertEqual([k for k in files if files[k]!=before[k]],[opt_soak.SOAK])
            with self.assertRaisesRegex(ValueError,'duplicate'):
                queue_probe.instrument(files)
            ini_soak.install(files,'control',async_music=True)
            code=files[opt_soak.SOAK][1]().decode()
            self.assertLess(code.index('sampleQueue(frame,at);'),code.index('measure.capture('))
            self.assertLess(code.index('frameRows.push('),code.index('await Promise.all(queuePending)'))
            subprocess.run(['node','--input-type=module','--check'],input=code,text=True,check=True)

    def test_deferred_callbacks_keep_issue_order_and_bound_in_flight_samples(self):
        code=b'''async function probe(device,performance) {
  const samples=[];
  const start=1000;
  samples.push({});
  const frameRows=[];
  let frame=0;
  for (let at=start+100;at<start+120000;at+=100) {
    frame++;
    frameRows.push(frame);
  }
    return samples;
}'''
        files={opt_soak.SOAK:('text/javascript',lambda:code)}
        queue_probe.instrument(files)
        script=files[opt_soak.SOAK][1]().decode()+'''
const pending=[];
const queue={onSubmittedWorkDone:()=>new Promise((ok,fail)=>pending.push({ok,fail}))};
const result=probe({queue},{now:()=>121000});
pending[1].fail();
for (const task of pending.reverse()) task.ok();
console.log(JSON.stringify((await result)[0].queueProbe));'''
        stats=json.loads(subprocess.check_output(['node','--input-type=module'],input=script,text=True,timeout=5))
        self.assertEqual((stats['first'],stats['last']),(950,1099))
        self.assertEqual(stats['rows'][0],[952,95200000,24800000])
        self.assertEqual(stats['rows'][1][2],-1)
        self.assertEqual([f for f,_,_ in stats['rows']],list(range(952,1100,7)))
        self.assertEqual(sum(delay is not None for _,_,delay in stats['rows']),queue_probe.CAPACITY)
