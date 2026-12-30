from collections import Counter
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import prepare, routes
from tests.test_slow_cpu import fixture
from tools.analyze.pe import REPORT, ROOT
from tools.perf import approach, ini_soak, opt_soak, outdoor_io, phase_cpu, quick_soak
from tools.perf.scalar_soak import SOAK


class PhaseCPU(unittest.TestCase):
    def test_markers_survive_paced_host(self):
        files = routes()
        for name in ('/web/host/media_graph.mjs',ini_soak.PROFILE):
            files[name] = 'text/javascript',(ROOT/name[1:]).read_bytes
        with TemporaryDirectory() as folder:
            host = Path(folder)
            prepare(host)
            phase_cpu.install(files,host,timing=True,seconds=120)
            opt_soak.instrument(files)
            approach.install(files)
            ini_soak.install(files,'distance',async_music=True)
            outdoor_io.instrument_timer(files)
            self.assertIn(b'end-begin<25',files['/tools/perf/spike_anchor.mjs'][1]())
            code = quick_soak.receipt_snapshots(files[SOAK][1]().decode())
            for mark in ("console.profile('walk-phases')","console.profileEnd('walk-phases')",
                         'firstDraw!==frame','spike,yieldMs:parked,frameRows,parks:',
                         'Math.round((drawAt-start)*1000)','spike=undefined;'):
                self.assertEqual(code.count(mark),1)
            subprocess.run(['node','--input-type=module','--check'],input=code,text=True,check=True)

    def test_exclude_ambiguous_ticks_and_anchor_and_keep_music_separate(self):
        data,profiles = fixture()
        prev,row,_ = data['reload']['soak']
        row['parks'] = [[256,20,0]]
        row['frameRows'] = [[60000 if n in (256,257) else 40000,800,0,100] for n in range(1,750)]
        for f in row['spike']['rows']:
            f.insert(1,f[1]-30000)
        p = profiles[0]
        p['ticks'] = sorted(p['ticks']+[[210000,1],[232000,3],[245000,2]])
        frames,_ = phase_cpu.classify(prev,row,p)
        self.assertNotIn(251,frames)
        self.assertFalse(frames[256]['ordinary'])
        self.assertTrue(frames[257]['ordinary'])
        self.assertEqual(frames[256]['before'],Counter({('js','runtime.mjs'):1,('zone','00500000'):1}))
        self.assertEqual(frames[256]['drawing'],Counter({('zone','00500000'):1}))
        row['spike']['rows'][0][1]=0
        with self.assertRaisesRegex(ValueError,'misaligned'):
            phase_cpu.classify(prev,row,p)

    def test_holdout_cannot_select_hot_labels(self):
        a,b = ('js','a'),('js','b')
        self.assertEqual(phase_cpu.top([Counter({a:1}),Counter({a:2}),Counter({b:20}),Counter({a:3})],'js'),
                         [['a',1,2,0,3]])

    def test_retained_prefix_does_not_certify_the_fourth_profile(self):
        data = json.loads((REPORT/'outdoor-object-list-phases-500-io3-120s-1920x1080-14650ca66371-local.json').read_bytes())
        with self.assertRaisesRegex(ValueError,'regressing CPU tick'):
            phase_cpu.summarize(data)
        result = phase_cpu.summarize(data,first_three=True)
        self.assertEqual(result['omitted'],[4])
        self.assertIsNone(result['burst'])
        self.assertEqual([w['frames'] for w in result['groups']],[514,591,671])
        self.assertEqual(sum(w['before']['active'] for w in result['groups']),8070)
        self.assertEqual(sum(w['drawing']['active'] for w in result['groups']),13788)
        self.assertEqual(result['ranking']['drawing']['js'][0],['d3d_draw.mjs:52',174,123,44])
        # Sorting the two adjacent samples would still leave a missing clock anchor.
        data['phaseProfiles'][-1]['ticks'].sort(key=lambda tick:tick[0])
        with self.assertRaisesRegex(ValueError,'incomplete leading CPU anchor'):
            phase_cpu.summarize(data)
