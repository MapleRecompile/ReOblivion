import json
import os
import subprocess
import unittest

from tools.analyze.pe import EXE, ROOT
from tools.perf import sound_callers as trial
from tools.perf import sound_windows as windows


ENGINE = ROOT / 'build/fps-locks/cold'
STACKS = """
import {fixture} from './tools/perf/scalar_batch.mjs';
import assert from 'node:assert/strict';
const setup=await fixture('.',process.argv[2]);
const {rt,w,regs,put,pc}=await setup(false);
const get=p=>rt.view.getUint32(p,true);
const init=(p,...words)=>words.forEach((v,i)=>put(p+4*i,v));
const info=0x110000,member=0x120000,archive=0x130000,stream=0x140000,sp=0x19001000;
function test(size,bad=false,pos=0,n=12) {
  regs.set([0,0,0,0,sp,0,0,0,0x691950]);
  init(sp,0,info,0,0x180000,n);
  init(info+0x30,member);
  init(member,0x9f1bbc,0x42eb50);
  init(member+0xc,Math.min(size,131072),0,0,0x160000,stream);
  put(member+0x148,pos);
  put(archive+0x30,pos);
  init(member+0x150,size,archive,0);
  init(stream,0x190000,0,0x190000,9,0,0,512);
  put(0xb54964,1);
  put(0xb54980,0x1a0000);
  init(0x1a0000,123,1);
  for (let i=0;i<500;i++) {
    const ip=regs[8];
    if (ip===pc('ReadFile')) {
      if (bad) put(regs[4]+352,0);
      return soundParent(get,{start:regs[4]},rt.guest.length);
    }
    // No contention. Stand in for the archive, FILE and descriptor locks.
    if ([0x401010,0x966f63,0x971d3d].includes(ip)) {
      regs[8]=get(regs[4]);
      regs[4]+=ip===0x401010?8:4;
      continue;
    }
    const reason=w.run(1);
    assert.ok(!reason || regs[8]===pc('ReadFile'),[ip.toString(16),reason,regs[8].toString(16)].join(' '));
  }
  throw Error('missing ReadFile');
}
console.log(JSON.stringify([test(490540),test(176170,false,131072,16384),test(120586),test(44),test(490540,true)]));
"""


class SoundCallers(unittest.TestCase):
    def test_route_and_replay(self):
        routes = {windows.FILES: ('js', (ROOT/windows.FILES[1:]).read_bytes),
                  windows.SOAK: ('js', lambda: b'function sample(){return {lockHits:rt.lockCount(),}}')}
        windows.instrument(routes)
        trial.instrument(routes)
        for _, read in routes.values():
            subprocess.run(['node','--input-type=module','--check'],input=read(),check=True)
        with self.assertRaises(ValueError):
            trial.instrument(routes)
        row = [1, 500, 131072, 131072, 1, [[500, 131072]]]
        samples = [dict(frame=0,soundWindows=[],soundParents=[]),
                   dict(frame=1,soundWindows=[row],soundParents=[[4,0,12,131072,131072]])]
        self.assertEqual(trial.summarize(samples)['soak']['matchedAsync'],1)
        samples[1]['soundParents'] = []
        with self.assertRaisesRegex(ValueError,'missing caller'):
            trial.summarize(samples)

    @unittest.skipUnless(EXE.exists() and (ENGINE/'oblivion.wasm').is_file(), 'requires local engine')
    def test_retail_stack(self):
        trial.verify_code()
        rows = json.loads(subprocess.check_output(['node','--input-type=module','-',ENGINE],
                          cwd=ROOT,input=(trial.PROBE+STACKS).encode()))
        self.assertEqual(rows, [[4,0,12,131072,131072],[4,0,16384,131072,45098],
                                [4,0,12,120586,120586],[4,1,12,44,44],[3]])

    @unittest.skipUnless(os.getenv('REOBLIVION_IMAGE'), 'requires local sound archive')
    def test_recorded(self):
        _, members = trial.sound_demand.index(os.environ['REOBLIVION_IMAGE'])
        samples = json.loads(trial.DEFAULT.read_bytes())['reload']['soak']
        self.assertEqual(trial.compare(samples,members), dict(groups=311,matchingGroups=293,
            asyncGroups=30,matchingAsyncGroups=30,asyncCalls=68,matchingAsyncCalls=68,asyncTails=0))
