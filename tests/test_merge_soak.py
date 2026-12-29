from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tests.test_plane_soak import windows
from tools.analyze.pe import ROOT
from tools.perf.merge_soak import direct_overlay,install,run,verify
from tools.perf.scalar_soak import SAVE,SOAK


def samples(direct_uniforms=False):
    rows=windows()
    for cur in rows[1:]:
        pattern=cur['paired']['pattern']
        cur['passCounts']=[[1,2,1,1,1,2] if pattern[i%8]=='B' else [0,2,1,3,2,2] for i in range(41)]
        if direct_uniforms:
            for counts in cur['passCounts']:
                counts[3:5]=[1,1]
                counts.append(counts[0]*4)
    return rows


class MergeSoak(unittest.TestCase):
    def test_direct_uploads_match_bindings_and_preserve_padding(self):
        paths=('/web/gpu/display.mjs','/web/gpu/programmable.mjs')
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
        direct_overlay(routes)
        with TemporaryDirectory() as folder:
            root=Path(folder)
            for path in (*paths,'/web/gpu/texture.mjs','/web/gpu/fixed.mjs',
                         '/tests/host/display.test.mjs','/tests/perf/direct_uniforms.mjs'):
                file=root/path[1:]
                file.parent.mkdir(parents=True,exist_ok=True)
                file.write_bytes(routes[path][1]() if path in routes else (ROOT/path[1:]).read_bytes())
            subprocess.run(['node','--test','--test-reporter=dot','tests/perf/direct_uniforms.mjs'],
                           cwd=root,check=True)

    def probe(self,direct_uniforms):
        display='/web/gpu/display.mjs'
        program='/web/gpu/programmable.mjs'
        paths=[SAVE,SOAK,display,program,'/tests/host/exterior_worker.mjs',
               *['/web/host/'+name+'.mjs' for name in ('runtime','startup','locals')]]
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
        routes['/profile']=('application/json',lambda:b'{"path":null}')
        with TemporaryDirectory() as folder:
            host=Path(folder)
            (host/'web/host').mkdir(parents=True)
            (host/'web/host/runtime.mjs').write_text(
                'memory:w.memory,run:w.run,advance\nsidecarActive:!!candidate,')
            for name in ('startup','locals'):
                path=Path('web/host')/(name+'.mjs')
                (host/path).write_bytes((ROOT/path).read_bytes())
            install(routes,host,direct_uniforms=direct_uniforms)
        worker='/tests/host/exterior_worker.mjs'
        for name in (SOAK,display,program,worker):
            subprocess.run(['node','--input-type=module','--check'],input=routes[name][1](),check=True)
        code=routes[SOAK][1]().decode()
        self.assertEqual(code.count('gpu:'),1)
        self.assertIn('gpu:memory()',code)
        self.assertIn('passCounts:gpu.splice(0)',code)
        self.assertIn('rt.inlineMathBatch(true)',code)
        self.assertNotIn('lockBatch(',code)
        self.assertEqual('mergePasses:true' in routes[worker][1]().decode(),direct_uniforms)
        self.assertEqual('mergePasses?+directUniforms:-1' in routes[display][1]().decode(),direct_uniforms)
        self.assertEqual('programs.directCount()' in routes[display][1]().decode(),direct_uniforms)
        return code

    def test_browser_probe_keeps_gpu_memory_and_submits_separate(self):
        code=self.probe(False)
        self.assertNotIn('target.setDirectUniforms',code)
        self.assertEqual(code.count('target.setMergePasses(trial.enabled())'),2)
        self.assertLess(code.index('passCounts:gpu.splice(0)'),code.index('if (swapped) target.setMergePasses'))

    def test_direct_uniforms_never_toggle_merge_or_flush(self):
        code=self.probe(True)
        self.assertNotIn('target.setMergePasses',code)
        self.assertNotIn('target.flush(',code)
        self.assertEqual(code.count('target.setDirectUniforms(trial.enabled())'),2)
        self.assertLess(code.index('passCounts:gpu.splice(0)'),code.index('if (swapped) target.setDirectUniforms'))

    def test_direct_uniforms_require_merging_in_both_arms(self):
        data=samples(True)
        for row in data[1]['passCounts']:
            if not row[0]:
                row[3]=3
        with self.assertRaisesRegex(ValueError,'no submissions merged'):
            verify(data,direct_uniforms=True)
        with self.assertRaisesRegex(ValueError,'invalid GPU'):
            verify(samples(),direct_uniforms=True)
        with self.assertRaisesRegex(ValueError,'GPU'):
            verify(samples(True))
        data=samples(True)
        data[1]['passCounts'][40][0]=-1
        with self.assertRaisesRegex(ValueError,'invalid GPU'):
            verify(data,direct_uniforms=True)
        for direct in (False,True):
            result=dict(summary={},reload=dict(soak=samples(direct)))
            with patch('tools.perf.plane_soak.inline_run',return_value=result):
                report=run(None,None,None,None,None,direct_uniforms=direct)
            modes={'A':'off','B':'on'}
            self.assertEqual(report['mergeModes'],'on' if direct else modes)
            self.assertEqual(report.get('directModes'),modes if direct else None)
            for order in report['summary']['gpu'].values():
                self.assertEqual(order['A']['submits'],4 if direct else 12)
                self.assertEqual(order['A'].get('directWrites'),0 if direct else None)
                self.assertEqual(order['B'].get('directWrites'),16 if direct else None)

    def test_direct_writes_checked_during_warmup_body_and_tail(self):
        for i,value in [(0,1),(1,0),(33,5),(40,1),(33,True)]:
            data=samples(True)
            data[1]['passCounts'][i][6]=value
            with self.assertRaisesRegex(ValueError,'GPU'):
                verify(data,direct_uniforms=True)

    def test_excludes_warmup_and_incomplete_tail(self):
        report=verify(samples())
        self.assertEqual(len(report['gpu']),2)
        for order in report['gpu'].values():
            self.assertEqual(order['A']['submits'],12)
            self.assertEqual(order['B'],dict(frames=4,passes=8,clears=4,submits=4,uploads=4,draws=8))

    def test_inconsistent_draws_submissions_and_modes(self):
        for i,j,value in [(0,0,1),(1,0,0),(32,1,3),(32,2,0),(32,3,1),(33,3,4),
                          (33,4,2),(40,5,3),(40,5,True)]:
            data=samples()
            data[1]['passCounts'][i][j]=value
            with self.assertRaisesRegex(ValueError,'GPU'):
                verify(data)
        data=samples()
        data[1]['passCounts'].pop()
        with self.assertRaisesRegex(ValueError,'missing GPU'):
            verify(data)

    def test_enabled_but_no_passes_merged(self):
        data=samples()
        for row in data[2]['passCounts'][32:40]:
            row[3]=3
        with self.assertRaisesRegex(ValueError,'no submissions merged'):
            verify(data)
