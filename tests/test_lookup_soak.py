import json
import subprocess
import unittest

from tools.analyze.pe import ROOT
from tools.perf.lookup_soak import SOAK,instrument,summarize
from tools import accept_exterior


class LookupSoak(unittest.TestCase):
    def captures(self):
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in
                (SOAK,'/web/host/startup.mjs')}
        accept_exterior.poll_soak_routes(routes)
        accept_exterior.batch_soak_routes(routes)
        instrument(routes)
        code=routes[SOAK][1]().decode().split('export function pairedFrames',1)[1]
        script='function pairedFrames'+code.split('\n}',1)[0]+'''
}
const driver={}, hits=[0,0], rows=[{}];
const trial=pairedFrames(driver,{run(){},run_prefix(){hits[0]+=3; hits[1]++;},lookup_count:i=>hits[i]});
for(const n of [43,51]){
    for(let i=0;i<n;i++){
        driver.run(1);
        trial.record(10,1,0,0);
    }
    rows.push({paired:trial.take()});
}
console.log(JSON.stringify(rows));
'''
        return json.loads(subprocess.check_output(['node','--input-type=module'],input=script,text=True))

    def test_both_orders_skip_warmup_and_tail(self):
        out=summarize(self.captures())
        self.assertEqual(out['ABBABAAB']['eight']['hits'],12)
        self.assertEqual(out['BAABABBA']['five']['hits'],8)
        self.assertEqual(out['BAABABBA']['frames'],8)

    def test_reject_b_hits_or_missing_frames(self):
        data=self.captures()
        data[1]['paired']['lookup'][2][0]+=1
        with self.assertRaisesRegex(ValueError,'control'):
            summarize(data)
        data=self.captures()
        data[2]['paired']['lookup'].pop()
        with self.assertRaisesRegex(ValueError,'counters'):
            summarize(data)
