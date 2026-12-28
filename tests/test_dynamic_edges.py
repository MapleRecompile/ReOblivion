import subprocess
import unittest

from tools.accept_exterior import ROOT,batch_soak_routes,poll_soak_routes
from tools.perf.dynamic_edges import choose,coverage,decode,routes


class DynamicEdges(unittest.TestCase):
    def test_train_only_and_unknown_in_denominator(self):
        edges=[[5,2,40,1],[5,0,10,999],[7,3,40,41],[7,0,11,0],
               [6,4,40,0],[8,3,31,999],[9,0,60,45]]
        self.assertEqual(choose(edges),[[5,2,40,1],[6,4,40,0]])
        self.assertEqual(coverage(edges)['hits'],[80,1])

    def test_decode_rejects_bad_source_and_missing_counts(self):
        record=dict(period=512,threshold=80000,
                    windows=[dict(start=t,end=t+15000,frames=80,skipped=1,entries=100,samples=10)
                             for t in (5000,35000)],
                    counts=[[0,1,3],[3,6,7],[8,3,0]])
        self.assertEqual(decode(record,[1,2],[3,5]),[[1,0,6,7],[2,5,3,0]])
        record['counts'][-1][0]=9
        with self.assertRaisesRegex(ValueError,'dynamic source'):
            decode(record,[1,2],[3,5])
        record['counts'].pop()
        with self.assertRaises(ValueError):
            decode(record,[1,2],[3,5])

    def test_driver_records_only_at_sample_and_preserves_budget(self):
        paths=['tests/host/save_scene','tests/host/exterior_soak','web/host/startup']
        table={'/'+p+'.mjs':('text/javascript',(ROOT/(p+'.mjs')).read_bytes) for p in paths}
        routes(table,[1,4],[1,3,4])
        poll_soak_routes(table)
        batch_soak_routes(table)
        subprocess.run(['node','--input-type=module','--check'],
                       input=table['/tests/host/exterior_soak.mjs'][1](),check=True)
        subprocess.run(['node','--input-type=module'],input="""
import assert from 'node:assert/strict';
import {dynamicTrace} from './tools/perf/dynamic_edges.mjs';
import {ordinaryBlocks} from './tools/perf/ordinary_blocks.mjs';
let executed=0,reads=0;
const d={run(n){executed+=n;return 0;},last:()=>4,pc(){reads++;return 3;}};
const sampler=ordinaryBlocks(d,2,80000,dynamicTrace([1,4],[1,3,4]));
sampler.present(1,5000);
assert.equal(d.run(1000),0);
sampler.present(2,5030);
sampler.present(3,50001);
assert.equal(executed,1000);
assert.ok(reads>0);
assert.deepEqual(sampler.result().counts,[[10,reads,0]]);
const values=[];
const follow=dynamicTrace([1,4],[1,3,4])({pc:()=>0xdeadbeef},n=>values.push(n));
follow(4);follow(9);
assert.deepEqual(values,[8,0]);
""",text=True,check=True)
