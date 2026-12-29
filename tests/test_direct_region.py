import unittest
from unittest.mock import patch

from tools.perf import direct_region as dr


class DirectRegionTest(unittest.TestCase):
    def test_profile_filters(self):
        p,t=0x810000,0x820000
        rows={'return':[(p,t,32,0),(p,t+1,8,1000),(p+1,t,32,50),(p+1,t+1,9,0)],
              'indirect-call':[(p+2,t,64,0),(p+2,t+1,1,0)]}
        direct=[(p+3,t,31,5),(p+4,t,32,2),(p+5,p,100,4),(p+6,0x41cc00,100,5)]
        with patch.object(dr.entry_hash,'workloads',return_value=({},rows,{(p+2,t+1)},direct)):
            self.assertEqual(dr.candidates(),{p:(t,32,0,'return'),p+4:(t,32,2,'static')})

    def test_closed_continuation(self):
        p,t=0x810000,0x820000
        cases={p:'',t:'goto L_00820001; goto L_00820002;',t+1:'goto L_00820000;',t+2:''}
        edges={p:(t,70,0,'static'),t+2:(p,40,0,'return')}
        self.assertEqual(dr.plan([p],cases,edges,2),([],{}))
        self.assertEqual(dr.plan([p],cases,edges,3),([t,t+1,t+2],{p:t,t+2:p}))
        with self.assertRaises(ValueError):
            dr.closure(t,{t:'goto L_00810000;',p:''})

    def test_training_priority(self):
        p,t=0x810000,0x820000
        edges={p:(t,32,1000,'static'),p+1:(t+1,33,0,'static')}
        self.assertEqual(dr.plan([p,p+1],{t:'',t+1:''},edges,1),([t+1],{p+1:t+1}))

    def test_exit_order(self):
        marker='        hot_00810000(c);\n        prev=0x810000u;\n'
        for guard in ('',dr.GUARD):
            original=marker+guard+dr.END
            result=dr.attach(original,0x810000,0x820000)
            self.assertTrue(result.startswith(marker+dr.GUARD))
            self.assertEqual(result.count(dr.GUARD),1)
            operations=['if (c->eip==0x820000u)', '--left;', '(prev)=0x820000u;', 'goto L_00820000;',dr.END]
            offsets=[result.index(op) for op in operations]
            self.assertEqual(offsets,sorted(offsets))
            with self.assertRaises(ValueError):
                dr.attach(original,0x810000,0x810001)
            with self.assertRaises(ValueError):
                dr.attach(original+' ',0x810000,0x820000)

    def test_pinned_full_and_stream_reports(self):
        import json
        from tools.analyze.pe import REPORT
        from tools.perf import paired_clock
        data = json.loads((REPORT/'direct-region-full-2dcf10909a39-local.json').read_bytes())
        stream = json.loads((REPORT/'direct-region-stream-2dcf10909a39-local.json').read_bytes())
        self.assertEqual(data['reference'], dr.compose_cold.COMBINED_TRANSFORM)
        self.assertEqual(data['trial'], paired_clock.ENGINES['direct-region'])
        self.assertEqual(data['guestBytes'], 1 << 30)
        self.assertEqual(data['routes'], 88)
        self.assertEqual(sum(r['checks'] for r in data['results']), 100360)
        self.assertTrue(all(not r['mismatches'] for r in data['results']))
        self.assertEqual(data['directed'], dict(seeds=556, checks=6460, reached=2194, miss=1006,
                                                traps=16, disabled=3230, distinct=547))
        self.assertEqual(stream['previous']['sha'], data['reference'])
        self.assertEqual(stream['anchored']['sha'], data['trial'])
        self.assertEqual(stream['anchored']['reusable'], 0)
        self.assertEqual(stream['load']['upgrade']['changed']['requested'], 17886277)
        self.assertEqual(stream['load']['warm']['requested'], 18919)
