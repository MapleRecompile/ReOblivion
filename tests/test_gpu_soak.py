import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.analyze.pe import ROOT
from tools.perf.gpu_soak import GPU,install,verify
from tools.perf.scalar_soak import SAVE,SOAK


class GPUSoak(unittest.TestCase):
    def test_real_controller_with_shared_cache_and_two_paths(self):
        for include in (False,True):
            with self.subTest(include_views=include):
                self.check_controller(include)

    def check_controller(self,include):
        paths=[GPU,SOAK,SAVE,'/tests/host/exterior_worker.mjs','/web/host/d3d_draw.mjs',
               *['/web/host/'+name+'.mjs' for name in ('runtime','startup','locals')]]
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
        routes['/profile']=('application/json',lambda:b'{"path":null}')
        with TemporaryDirectory() as tmp:
            host=Path(tmp)
            (host/'web/host').mkdir(parents=True)
            for name in ('runtime','startup','locals'):
                body=('memory:w.memory,run:w.run,advance\nsidecarActive:!!candidate,'
                      if name=='runtime' else (ROOT/f'web/host/{name}.mjs').read_text())
                (host/f'web/host/{name}.mjs').write_text(body)
            install(routes,host,include_views=include)
        for path in (GPU,SOAK,SAVE,'/web/host/d3d_draw.mjs'):
            subprocess.run(['node','--input-type=module','--check'],input=routes[path][1](),check=True)
        code=routes[GPU][1]()
        self.assertEqual(code.count(b'fastDraw && recent'),3)
        self.assertEqual(code.count(b'fastDraw && b'),int(include))
        self.assertEqual(code.count(b'target.set(bank.I.subarray'),int(include))
        if include:
            # Count new views, not just byte equality, after A/B transitions.
            start=code.index(b'function packingViews(')
            end=code.index(b'  return target;\n}',start)+len(b'  return target;\n}')
            subprocess.run(['node','--input-type=module'],check=True,input=code[start:end]+b"""
import assert from 'node:assert/strict';
let fastDraw=false,created=0;
class Bank extends Uint8Array {
  subarray(...args) { created++; return super.subarray(...args); }
}
const bank={F:new Uint8Array(0),I:new Bank(16),B:new Bank(16)};
const ref={kind:'pixel',floatRegionBytes:0,intRegionBytes:16,boolRegionBytes:16,
           uniformBytes:32,floatDefaults:[],intDefaults:[],boolDefaults:[]};
const views=packingViews(new Uint8Array(32));
for(const [i,expected] of [2,4,4,6,6].entries()){
  fastDraw=i!==0 && i!==3;
  bank.I.fill(5+i);
  bank.B.fill(33+i);
  assert.deepEqual(pack(views,ref,bank),Uint8Array.of(...bank.I,...bank.B));
  assert.equal(created,expected);
}
""")
        self.assertEqual(routes[SOAK][1]().count(b'chooseDraw(trial.enabled())'),2)

    def test_check_arms_incomplete_tails_and_scalar_progress(self):
        samples=[dict(drawCounts=[0,0],pollTurns=0,sideCalls=0,mathHits=0,constantHits=0,idle=0)]
        for n,pattern in enumerate(('ABBABAAB','BAABABBA'),1):
            samples.append(dict(drawCounts=[42,40] if n==1 else [82,82],
                                pollTurns=n*410,sideCalls=n*100,mathHits=n*50,constantHits=n*100,idle=0,
                                waitMs=0,yieldMs=0,paired=dict(pattern=pattern,rows=[[30000,10,2,0,0]]*41),
                                timing=dict(ms=1230,intervals=41)))
        self.assertEqual(verify(samples)['ABBABAAB']['groups'],1)
        samples[1]['drawCounts'].reverse()
        with self.assertRaisesRegex(ValueError,'draw mode'):
            verify(samples)
        samples[1]['drawCounts'].reverse()
        samples[1]['mathHits']=400
        with self.assertRaisesRegex(ValueError,'coverage'):
            verify(samples)
