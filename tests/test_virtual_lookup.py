import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.analyze.pe import ROOT
from tools.perf import lookup_soak,virtual_lookup,virtual_lookup_soak
from tools.perf.scalar_soak import SAVE,SOAK

SOURCE="""return arena_zone_006d8000(c,va,left,prev);
__attribute__((noinline)) bool arena_zone_006d8000(X86* c) {
    L_006d8100:
        hot_006d8117(c);
        if (c->eip==0x6dff70u && !g_watch_len) {}
        --left; goto L_006d813b;
    L_006d813b:
    L_006d8160:
        hot_006d817d(c);
        if (c->eip==0x6e03f0u && !g_watch_len) {}
        --left; goto L_006d81a0;
    L_006d81a0:
}
"""


class VirtualLookup(unittest.TestCase):
    def test_normal_and_control_preserve_indirect_fallbacks(self):
        inc=Path(virtual_lookup.__file__).with_name('lookup_batch.inc').read_text()
        for control in (False,True):
            code=virtual_lookup.transform(SOURCE,inc,control)
            self.assertEqual(code.count('lookup_select'),int(control))
            self.assertEqual(code.count('lookup_disabled'),4*int(control))
            self.assertEqual(code.count('++lookup_hits'),2*int(control))
            self.assertNotIn('lookup_disabled=',code.split('extern "C"')[0])
            for mode,pc in [('false','006d8117'),('true','006d817d')]:
                self.assertLess(code.index('lookup_batch<'+mode+'>'),code.index('hot_'+pc))
        for marker in ['L_006d8100:', 'hot_006d8117(c);','0x6e03f0u','goto L_006d81a0;']:
            with self.assertRaises(ValueError):
                virtual_lookup.transform(SOURCE.replace(marker,''),inc,False)

    def test_switch_preserves_one_direct_run_and_cross_window_counts(self):
        for setters in (False,True):
            with self.subTest(setters=setters):
                self.check_switch(setters)

    def check_switch(self,setters):
        paths=[SOAK,SAVE,'/tests/host/exterior_worker.mjs',
               *['/web/host/'+name+'.mjs' for name in ('runtime','startup','locals')]]
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
        routes['/profile']=('application/json',lambda:b'{"path":null}')
        with TemporaryDirectory() as folder:
            host=Path(folder)
            (host/'web/host').mkdir(parents=True)
            for name in ('runtime','startup','locals'):
                text=('memory:w.memory,run:w.run,advance\nsidecarActive:!!candidate,'
                      if name=='runtime' else (ROOT/f'web/host/{name}.mjs').read_text())
                (host/f'web/host/{name}.mjs').write_text(text)
            virtual_lookup_soak.install(routes,host,setters=setters)
            runtime=routes['/web/host/runtime.mjs'][1]()
            self.assertEqual(b'continuousBatch:!!candidate' in runtime,setters)
        code=routes[SOAK][1]().decode()
        self.assertIn('const polls=batchPoll(rt);',code)
        js=code[code.index('export function pairedFrames'):].split('\n}',1)[0]+"""
}
let enabled=0,n=0;
const w={run(){if(enabled)n++;},lookup_select(x){enabled=x},lookup_count:i=>n*(1+i)};
const driver={},trial=pairedFrames(driver,w),rows=[{}];
for(const size of [43,51]){
  if(driver.run!==w.run) throw Error('redirected');
  for(let i=0;i<size;i++){
    driver.run();
    trial.record(20,1,0,0,1);
  }
  rows.push({paired:trial.take()});
}
console.log(JSON.stringify(rows));
"""
        if setters:
            js=js.replace('lookup_select(x){','setter_select(x){').replace('lookup_count:i=>','setter_count:i=>')
        out=json.loads(subprocess.check_output(['node','--input-type=module'],text=True,input=js))
        result=lookup_soak.summarize(out,setters=setters)
        self.assertEqual(result['ABBABAAB']['front' if setters else 'eight']['hits'],4)
        self.assertEqual(result['BAABABBA']['tail' if setters else 'five']['hits'],16)
