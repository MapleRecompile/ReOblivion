from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.analyze.pe import ROOT
from tools.perf import reference_soak as trial
from tools.perf.scalar_soak import SOAK,SAVE
from tests.test_tier_soak import samples


class ReferenceSoak(unittest.TestCase):
    def test_only_enabled_windows_including_tail(self):
        windows=samples()
        total=0
        for row in windows:
            if 'paired' in row:
                parts=row['paired']
                row['scanned']=[int(parts['pattern'][i%8]=='B') for i in range(len(parts['rows']))]
                total+=sum(row['scanned'])
            row['pairs']=total
        result=trial.verify(windows)
        for order in result['scan'].values():
            self.assertEqual(order,dict(enabledFrames=4,hitFrames=4,pairs=4,pairsPerFrame=1))
        windows[1]['scanned'][:2]=[1,0]
        with self.assertRaisesRegex(ValueError,'disabled'):
            trial.verify(windows)
        windows[1]['scanned'][:2]=[0,6]
        with self.assertRaisesRegex(ValueError,'counts'):
            trial.verify(windows)

    def paired_code(self,states,inline=False,trace=False):
        paths=[SAVE,SOAK,'/tests/host/exterior_worker.mjs','/web/host/media_graph.mjs',
               *['/web/host/'+name+'.mjs' for name in ('runtime','startup','locals')]]
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
        routes['/profile']=('application/json',lambda:b'{"path":null}')
        with TemporaryDirectory() as folder:
            host=Path(folder)
            (host/'web/host').mkdir(parents=True)
            (host/'web/host/runtime.mjs').write_text('memory:w.memory,run:w.run,advance\nsidecarActive:!!candidate,')
            for name in ('startup','locals'):
                path=Path('web/host')/(name+'.mjs')
                (host/path).write_bytes((ROOT/path).read_bytes())
            trial.install(routes,host,states=states,inline=inline)
            if trace:
                from tools.perf.worker_soak import instrument
                instrument(routes,'worker-v8-test-',True)
        code=routes[SOAK][1]().decode()
        subprocess.run(['node','--input-type=module','--check'],input=code,text=True,check=True)
        return code

    def test_scan_changes_after_checkpoint_and_keeps_math(self):
        code=self.paired_code(False)
        self.assertEqual(code.count('rt.scanBatch(trial.enabled())'),2)
        self.assertEqual(code.count('rt.mathBatch(true)'),1)
        self.assertLess(code.index('const paired=trial?.take()'),code.index('if (swapped) rt.scanBatch'))

    def test_state_switch_preserves_scan_and_math_and_follows_record(self):
        code=self.paired_code(True)
        self.assertEqual(code.count('rt.stateBatch(trial.enabled())'),2)
        self.assertEqual(code.count('rt.scanBatch(true)'),1)
        self.assertEqual(code.count('rt.mathBatch(true)'),1)
        self.assertNotIn('rt.scanBatch(trial.enabled())',code)
        self.assertLess(code.index('states.push('),code.index('const paired=trial?.take()'))
        self.assertLess(code.index('states.splice(0)'),code.index('if (swapped) rt.stateBatch'))

    def standalone_code(self,states,inline=False):
        from unittest.mock import patch
        paths=[SAVE,SOAK,'/tests/host/exterior_worker.mjs',
               *['/web/host/'+name+'.mjs' for name in ('runtime','startup','locals')]]
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
        routes['/profile']=('application/json',lambda:b'{"path":null}')
        with TemporaryDirectory() as folder:
            host=Path(folder)
            (host/'web/host').mkdir(parents=True)
            (host/'web/host/runtime.mjs').write_text(
                'memory:w.memory,run:w.run,advance\nsidecarActive:!!candidate,\n    mathBatch(true);')
            for name in ('startup','locals'):
                path=Path('web/host')/(name+'.mjs')
                (host/path).write_bytes((ROOT/path).read_bytes())
            with patch.object(trial.quick_soak,'seed',side_effect=AssertionError('recursive seed')):
                trial.standalone(routes,host,states=states,inline=inline)
        runtime=routes['/web/host/runtime.mjs'][1]()
        self.assertIn(b'run:w.sidecarRun,advance',runtime)
        self.assertIn(b'scanBatch(true);',runtime)
        code=routes[SOAK][1]()
        self.assertIn(b'pairs:rt.scanCount()',code)
        self.assertNotIn(b'trial.enabled()',code)
        subprocess.run(['node','--input-type=module','--check'],input=code,check=True)

        return runtime,code

    def test_standalone_uses_one_direct_import_and_reports_scan_pairs(self):
        runtime,code=self.standalone_code(False)
        self.assertNotIn(b'stateBatch(true)',runtime)
        self.assertNotIn(b'rt.stateCount()',code)
        runtime,code=self.standalone_code(True)
        self.assertIn(b'scanBatch(true);\n    stateBatch(true);',runtime)
        self.assertIn(b'stateHits:rt.stateCount()',code)

    def test_timing_cli_does_not_require_pair_statistics(self):
        import json
        from unittest.mock import patch
        with TemporaryDirectory() as folder:
            path=Path(folder)/'out.json'
            argv=['probe','--from-wasm','gate','--build','dir','--chrome','chrome',
                  '--sha256','hash','--output',str(path),'--timing']
            result=dict(summary=dict(intervals=100))
            with patch('sys.argv',argv),patch.dict('os.environ',REOBLIVION_IMAGE='image'), \
                    patch.object(trial,'run',return_value=result),patch('builtins.print') as emit:
                trial.main()
            emit.assert_called_once_with(result['summary'])
            self.assertEqual(json.loads(path.read_bytes()),result)

    def test_state_trial_counts_only_new_commits_and_keeps_both_scans(self):
        windows=samples()
        pairs=hits=0
        for row in windows:
            if 'paired' in row:
                parts=row['paired']
                row['scanned']=[1]*len(parts['rows'])
                row['states']=[int(parts['pattern'][i%8]=='B')*2 for i in range(len(parts['rows']))]
                pairs+=sum(row['scanned'])
                hits+=sum(row['states'])
            row.update(pairs=pairs,stateHits=hits)
        result=trial.verify(windows,states=True)
        for order in result['states'].values():
            self.assertEqual(order,dict(enabledFrames=4,hitFrames=4,calls=8,callsPerFrame=2))
        states=windows[1]['states']
        states[:2]=[2,0]
        with self.assertRaisesRegex(ValueError,'disabled'):
            trial.verify(windows,states=True)
        states[:2]=[0,3]
        with self.assertRaisesRegex(ValueError,'state counts'):
            trial.verify(windows,states=True)
        states[:2]=[0,2]
        windows[1]['scanned']=[2*int(i%8 in (1,2,4,7)) for i in range(41)]
        windows[1]['scanned'][1]+=1
        with self.assertRaisesRegex(ValueError,'scan inactive'):
            trial.verify(windows,states=True)

    def test_inline_modes_keep_all_earlier_batches(self):
        code=self.paired_code(False,inline=True)
        self.assertEqual(code.count('rt.inlineMathBatch(trial.enabled())'),2)
        for method in ('math','scan','state'):
            self.assertEqual(code.count('rt.'+method+'Batch(true)'),1)
        self.assertLess(code.index('inlined.splice(0)'),code.index('if (swapped) rt.inlineMathBatch'))
        runtime,code=self.standalone_code(False,inline=True)
        self.assertIn(b'stateBatch(true);\n    inlineMathBatch(true);',runtime)
        self.assertIn(b'inlineHits:rt.inlineMathCount()',code)

    def test_inline_counts_are_a_subset_of_math_not_extra_steps(self):
        windows=samples()
        pairs=states=hits=0
        for row in windows:
            if 'paired' in row:
                parts=row['paired']
                row['scanned']=[1]*len(parts['rows'])
                row['states']=[3]*len(parts['rows'])
                row['inlined']=[int(parts['pattern'][i%8]=='B')*2 for i in range(len(parts['rows']))]
                pairs+=sum(row['scanned'])
                states+=sum(row['states'])
                hits+=sum(row['inlined'])
            row.update(pairs=pairs,stateHits=states,inlineHits=hits)
        result=trial.verify(windows,inline=True)
        self.assertEqual(result['inline']['ABBABAAB']['callsPerFrame'],2)
        counts=windows[1]['inlined']
        counts[:2]=[2,0]
        with self.assertRaisesRegex(ValueError,'disabled'):
            trial.verify(windows,inline=True)
        counts[:2]=[0,2]
        windows[1]['mathHits']=39
        with self.assertRaisesRegex(ValueError,'inline counts'):
            trial.verify(windows,inline=True)

    def test_paired_clock_marks_do_not_replace_per_frame_counts(self):
        code=self.paired_code(False,inline=True,trace=True)
        for label in ('clockRows','scanned','inlined','states'):
            self.assertEqual(code.count(label+':'+label+'.splice(0)'),1)
        self.assertEqual(code.count('rt.inlineMathBatch(trial.enabled())'),2)
        self.assertEqual(code.count('workerTiming.step=step'),1)
