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

    def test_scan_changes_after_checkpoint_and_keeps_math(self):
        paths=[SAVE,SOAK,'/tests/host/exterior_worker.mjs',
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
            trial.install(routes,host)
        code=routes[SOAK][1]().decode()
        self.assertEqual(code.count('rt.scanBatch(trial.enabled())'),2)
        self.assertEqual(code.count('rt.mathBatch(true)'),1)
        self.assertLess(code.index('const paired=trial?.take()'),code.index('if (swapped) rt.scanBatch'))
        subprocess.run(['node','--input-type=module','--check'],input=code,text=True,check=True)

    def test_standalone_uses_one_direct_import_and_reports_scan_pairs(self):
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
                trial.standalone(routes,host)
        runtime=routes['/web/host/runtime.mjs'][1]()
        self.assertIn(b'run:w.sidecarRun,advance',runtime)
        self.assertIn(b'scanBatch(true);',runtime)
        code=routes[SOAK][1]()
        self.assertIn(b'pairs:rt.scanCount()',code)
        self.assertNotIn(b'trial.enabled()',code)
        subprocess.run(['node','--input-type=module','--check'],input=code,check=True)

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
