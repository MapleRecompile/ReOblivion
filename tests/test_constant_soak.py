from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import unittest

from tools.analyze.pe import ROOT
from tools.perf.constant_soak import coverage, install, run
from tools.perf.scalar_soak import SAVE,SOAK


def windows():
    initial=dict(pollCalls=0,sideCalls=0,pollTurns=0,idle=0,hits=0,writes=[0,0])
    samples=[initial]
    for pattern in ('ABBABAAB','BAABABBA'):
        prev=samples[-1]
        records=[[5-(arm=='B'),2,1,3 if arm=='B' else 0] for arm in (pattern*6)[:43]]
        samples.append(dict(pollCalls=prev['pollCalls']+sum(r[0] for r in records),
            hits=prev['hits']+sum(r[3] for r in records),
            writes=[prev['writes'][0]+86,prev['writes'][1]+43],
            pollTurns=prev['pollTurns']+430,sideCalls=prev['sideCalls']+43*5,idle=0,
            paired=dict(pattern=pattern,rows=[[32000,10,1,0,0]]*43),constants=records))
    return samples


class ConstantSoak(unittest.TestCase):
    def test_rate_override_is_only_for_cpu_sampling(self):
        for options in [dict(cpu=True,timing=True),dict(interval=733),
                        dict(cpu=True,interval=0),dict(cpu=True,interval=50000)]:
            with self.assertRaises(ValueError):
                run(None,None,None,None,**options)

    def test_exclude_edges_after_validating_every_present(self):
        result=coverage(windows())
        for arms in result.values():
            self.assertEqual(arms['A'],dict(frames=4,polls=20,vs=8,ps=4,hits=0))
            self.assertEqual(arms['B'],dict(frames=4,polls=16,vs=8,ps=4,hits=12))
        for column in range(4):
            for i in (0,32,42):
                samples=windows()
                samples[2]['constants'][i][column]+=1
                with self.assertRaises(ValueError):
                    coverage(samples)

    def test_math_requires_baseline_constant_hits_and_accounts_for_both_categories(self):
        samples=windows()
        for index,sample in enumerate(samples):
            sample['constantHits']=index*40
            if index:
                sample['mathCalls']=sample.pop('constants')
        result=coverage(samples,math=True)
        self.assertEqual(result['BAABABBA']['B'],dict(frames=4,polls=16,matrix=8,vector=4,hits=12))
        samples[1]['constantHits']=0
        with self.assertRaisesRegex(ValueError,'baseline constant'):
            coverage(samples,math=True)

    def test_reject_hits_on_a_even_if_total_unchanged(self):
        data=windows()
        data[1]['constants'][0][3],data[1]['constants'][1][3]=3,0
        with self.assertRaisesRegex(ValueError,'wrong mode'):
            coverage(data)

    def test_switch_after_present_and_after_checkpoint_reset(self):
        paths=[SOAK,SAVE,'/tests/host/exterior_worker.mjs',
               *['/web/host/'+n+'.mjs' for n in ('runtime','startup','locals')]]
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
        routes['/profile']=('application/json',lambda:b'{"path":null}')
        with TemporaryDirectory() as tmp:
            host=Path(tmp)
            (host/'web/host').mkdir(parents=True)
            for name in ('runtime','startup','locals'):
                body=('memory:w.memory,run:w.run,advance\nsidecarActive:!!candidate,'
                      if name=='runtime' else (ROOT/f'web/host/{name}.mjs').read_text())
                (host/f'web/host/{name}.mjs').write_text(body)
            profile=routes.copy()
            install(profile,host,math=True,cpu=True)
            profiled=profile[SOAK][1]()
            self.assertIn(b"console.profile('walk-steady')",profiled)
            self.assertIn(b'mathHits:rt.mathCount()',profiled)
            self.assertNotIn(b'rt.mathBatch(trial.enabled())',profiled)
            math=routes.copy()
            install(math,host,math=True)
            subject=math[SOAK][1]().decode()
            self.assertIn('constantHits:rt.constantCount()',subject)
            self.assertEqual(subject.count('rt.mathBatch(trial.enabled())'),2)
            self.assertNotIn('rt.constantBatch(',subject)
            self.assertEqual(math['/web/host/startup.mjs'][1]().count(b'counters.get("d3dx9_27.dll!D3DX'),8)
            subprocess.run(['node','--input-type=module','--check'],input=subject,text=True,check=True)
            timed=routes.copy()
            install(timed,host,timing=True)
            standalone=timed[SOAK][1]()
            self.assertNotIn(b'rt.constantBatch(',standalone)
            self.assertIn(b'constantHits:rt.constantCount()',standalone)
            self.assertIn(b'continuousBatch:!!candidate',timed['/web/host/runtime.mjs'][1]())
            self.assertIn(b'constantReadOnly:true',timed[SAVE][1]())
            install(routes,host)
        self.assertIn(b'constantReadOnly:true',routes[SAVE][1]())
        script=routes[SOAK][1]().decode()
        self.assertEqual(script.count('rt.constantBatch(trial.enabled())'),2)
        self.assertIn('const polls=batchPoll(rt);',script)
        self.assertLess(script.index('const paired=trial?.take()'),script.index('if (swapped) rt.constantBatch'))
        self.assertIn(b'continuousBatch:!!candidate',routes['/web/host/runtime.mjs'][1]())
        subprocess.run(['node','--input-type=module','--check'],input=script,text=True,check=True)
