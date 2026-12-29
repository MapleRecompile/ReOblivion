from copy import deepcopy
import hashlib
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.analyze.pe import ROOT
from tools.perf import tier_soak as tier
from tools.perf.scalar_soak import SAVE,SOAK


def samples():
    result=[dict(pollTurns=0,sideCalls=0,constantHits=0,mathHits=0,idle=0)]
    # Roll over each unsigned counter during the first window.
    a=[2**32-3]*3
    for n,pattern in enumerate(('ABBABAAB','BAABABBA'),1):
        counts=[a]
        for i in range(41):
            if pattern[i%8]=='B':
                a=[(x+d)%2**32 for x,d in zip(a,(2,7,1))]
            counts.append(a.copy())
        result.append(dict(pollTurns=n*411,sideCalls=n*100,constantHits=n*120,mathHits=n*50,idle=n,
                           waitMs=0,yieldMs=0,timing=dict(ms=1230,intervals=41),
                           paired=dict(pattern=pattern,rows=[[30000,10,2,0,0]]*41,tier=counts)))
    return result


class TierSoak(unittest.TestCase):
    def test_paired_controller_flips_after_checkpoint_and_uses_direct_run(self):
        paths=[SOAK,SAVE,'/tests/host/exterior_worker.mjs',
               *['/web/host/'+name+'.mjs' for name in ('runtime','startup','locals')]]
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
        routes['/profile']=('application/json',lambda:b'{"path":null}')
        with TemporaryDirectory() as tmp:
            host=Path(tmp)
            (host/'web/host').mkdir(parents=True)
            for name in ('runtime','startup','locals'):
                code=('memory:w.memory,run:w.run,advance\nsidecarActive:!!candidate,'
                      if name=='runtime' else (ROOT/f'web/host/{name}.mjs').read_text())
                (host/f'web/host/{name}.mjs').write_text(code)
            tier.install(routes,host)
        self.assertIn(b'constantReadOnly:true',routes[SAVE][1]())
        code=routes[SOAK][1]().decode()
        self.assertIn('rt.mathBatch(true);',code)
        self.assertIn('const polls=batchPoll(rt);',code)
        self.assertLess(code.index('const paired=trial?.take()'),code.index('if (swapped) trial.select();'))
        subprocess.run(['node','--input-type=module','--check'],input=code,check=True,text=True)
        program=code[code.index('export function pairedFrames'):].split('\n}',1)[0]+"""
}
import assert from 'node:assert/strict';
let enabled=-1;
const totals=[-3,-3,-3],driver={};
const w={run(){if (enabled) {totals[0]+=2;totals[1]+=7;totals[2]++;}},
  tier_select(on){enabled=on;},tier_count(i){return totals[i]|0;}};
const trial=pairedFrames(driver,w),out=[];
assert.equal(driver.run,w.run);
for(const pattern of ['ABBABAAB','BAABABBA']){
  for(let i=0;i<41;i++){
    assert.equal(enabled,+(pattern[i%8]==='B'));
    driver.run();
    trial.record(30,2,0,0,10);
    if(i===40) out.push(trial.take());
    trial.select();
  }
}
console.log(JSON.stringify(out));
"""
        actual=json.loads(subprocess.check_output(['node','--input-type=module'],input=program,text=True))
        self.assertEqual(actual,[row['paired'] for row in samples()[1:]])

    def test_verify_all_frames_but_measure_balanced_groups(self):
        rows=samples()
        stats=tier.verify(rows)
        for pattern,row in stats['tier'].items():
            self.assertEqual(stats['orders'][pattern]['groups'],1)
            self.assertEqual((row['frames'],row['hits'],row['blocks'],row['misses']),(4,8,28,4))
            self.assertEqual(row['blocksPerHit'],3.5)
        for window,i,new in [(1,1,[0,0,0]),(1,2,[2**32-3]*3),(1,2,[2**32-1,2**32-2,2**32-2]),
                             (2,0,[0,0,0]),(2,-1,rows[-1]['paired']['tier'][-2]),(1,4,[-1,0,0])]:
            wrong=deepcopy(rows)
            wrong[window]['paired']['tier'][i]=new
            with self.assertRaisesRegex(ValueError,'tier'):
                tier.verify(wrong)
        for name in ('sideCalls','constantHits','mathHits','pollTurns'):
            wrong=deepcopy(rows)
            wrong[1][name]=0
            with self.assertRaisesRegex(ValueError,'coverage'):
                tier.verify(wrong)

    def test_only_object_check_expects_prefix_and_hash_checked_before_helper(self):
        with TemporaryDirectory() as tmp:
            build=Path(tmp)
            (build/'oblivion.wasm').write_bytes(b'test')
            sha=hashlib.sha256(b'test').hexdigest()
            def capture(image,chrome,key,path,resolution,seconds,batch):
                self.assertEqual((resolution,seconds,batch),('1920x1080',60,True))
                tier.quick_soak.checked_wasm(path,False)
                return dict(reload=dict(wasmSha256=sha,soak=samples()),summary={})
            with patch.object(tier.math_batch,'prepare',return_value=b'test') as prepare, \
                    patch.object(tier.math_batch,'DIGEST',sha), \
                    patch.object(tier.quick_soak,'checked_wasm') as checked, \
                    patch.object(tier.quick_soak,'check',capture):
                with self.assertRaisesRegex(ValueError,'wrong tier'):
                    tier.run(None,None,None,build,'0'*64)
                prepare.assert_not_called()
                result=tier.run(None,None,None,build,sha)
                checked.assert_called_once_with(build,True)
                self.assertTrue(result['mathBatch'])
                self.assertTrue(result['continuousBatch'])
