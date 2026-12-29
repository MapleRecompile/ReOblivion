from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import routes,prepare,samples
from tools.analyze.pe import ROOT
from tools.perf import locked_pair as pair


def fixture(mode):
    rows=samples()
    for i,row in enumerate(rows):
        row['lockHits']=82*i
        if i:
            row['locks']=[2]*41
            row['probes']=[([1,1,2] if mode=='draw' else [7,0]) if row['paired']['pattern'][n%8]=='B'
                           else ([0,0,0] if mode=='draw' else [0,0]) for n in range(41)]
            if mode in ('compose','object-chain'):
                for p in row['probes']:
                    p.extend([12,10] if p[0] else [0,0])
    return rows


class LockedPair(unittest.TestCase):
    def test_probe_hooks_keep_all_existing_modes(self):
        for mode in pair.MODES:
            files=routes()
            path=pair.ini_soak.PROFILE
            files[path]=('text/javascript',(ROOT/path[1:]).read_bytes)
            gpu='/web/gpu/programmable.mjs'
            files[gpu]=('text/javascript',(ROOT/gpu[1:]).read_bytes)
            with TemporaryDirectory() as tmp:
                prepare(Path(tmp))
                for name in ('d3d_draw','d3d_state'):
                    path=Path('web/host')/(name+'.mjs')
                    (Path(tmp)/path).write_bytes((ROOT/path).read_bytes())
                    files['/'+str(path)]=('text/javascript',(ROOT/path).read_bytes)
                pair.install(files,Path(tmp),mode,distance=mode in pair.COUNTED)
                code=files[pair.SOAK][1]().decode()
                subprocess.run(['node','--check','--input-type=module'],input=code,text=True,check=True)
                for marker in ('rt.lockBatch(true);','rt.inlineMathBatch(true);','probes.splice(0)'):
                    self.assertEqual(code.count(marker),1)
                method={'cold-map':'rt.coldSelect(','constant-resume':'rt.resumeMode(',**dict.fromkeys(('combined','dynamic-tail','lod-math'),'rt.selectGroup('),'state-parent':'rt.parentSelect(','bitmap':'rt.bitmapSelect(','draw':'cacheDrawState(',**dict.fromkeys(pair.ROUTES,'rt.routeSelect('),'list':'rt.listSelect(','returns':'rt.listSelect(','sampler':'selectSamplerTrial('}[mode]
                if mode=='cold-map':
                    runtime=files[pair.lock_soak.RUNTIME][1]().decode()
                    for name in ('cold_enabled','cold_hits','cold_misses'):
                        self.assertEqual(runtime.count('w.'+name+'.value'),1)
                    self.assertIn('(next.misses-prior.misses)>>>0',code)
                if mode=='sampler':
                    body=files[gpu][1]().decode()
                    subprocess.run(['node','--check','--input-type=module'],input=body,text=True,check=True)
                    self.assertIn('if (reuse) hits++; else misses++;',body)
                    self.assertIn('let pos=2;',body)
                    self.assertIn('let pos=2,index=0;',body)
                self.assertEqual(code.count(method),2)
                self.assertLess(code.index('probes.splice(0)'),code.index('if (swapped) '+method))
                self.assertNotIn('rt.lockBatch(trial',code)

    def test_frame_alignment_and_coverage(self):
        for mode in ('draw','priority','context','source-fixed','direct-region'):
            data=fixture(mode)
            result=pair.verify(data,mode)
            for window in ('ABBABAAB','BAABABBA'):
                self.assertEqual(result['probeCoverage'][window],
                                 dict(frames=4,hits=4,misses=4,completed=8,extraAttempts=0) if mode=='draw' else dict(frames=4,hits=28,misses=0))
            for i,replacement in [(0,[1,0]),(1,[0,0]),(1,[11,0]),(1,[False,2]),(1,[1,-1])]:
                data=fixture(mode)
                data[1]['probes'][i]=replacement
                with self.assertRaises(ValueError):
                    pair.verify(data,mode)
            data=fixture(mode)
            data[2]['probes'].pop()
            with self.assertRaisesRegex(ValueError,'counter rows'):
                pair.verify(data,mode)
            data=fixture(mode)
            data[1]['locks'][:2]=[0,4]
            with self.assertRaisesRegex(ValueError,'inactive standalone'):
                pair.verify(data,mode)

    def test_transform_must_fit_charged_budget(self):
        sample=fixture('compose')
        coverage=pair.verify(sample,'compose')['probeCoverage']
        for row in coverage.values():
            self.assertEqual((row['attempts'],row['composed'],row['perFrame']), (48,40,10))
        for i,counts in ((32,[1,0]),(33,[0,1]),(33,[1,True]),(33,[100000,100000])):
            sample=fixture('compose')
            sample[1]['probes'][i][2:]=counts
            with self.assertRaisesRegex(ValueError,'transform count'):
                pair.verify(sample,'compose')

    def test_cold_entries_can_exceed_polls_but_not_block_budget(self):
        data=fixture('cold-map')
        data[1]['probes'][33]=[9000,1200]
        stats=pair.verify(data,'cold-map')['probeCoverage']['ABBABAAB']
        self.assertEqual(stats['hits'],9021)
        self.assertAlmostEqual(stats['hitRate'],9021/10221)
        data[1]['probes'][33]=[65536*data[1]['paired']['rows'][33][1],1]
        with self.assertRaisesRegex(ValueError,'cold dispatch'):
            pair.verify(data,'cold-map')

    def test_object_budget_charges_at_least_nineteen_blocks(self):
        data=fixture('object-chain')
        probe=data[1]['probes'][33]
        probe[:]=[1,0,3454,3449]
        coverage=pair.verify(data,'object-chain')['probeCoverage']['ABBABAAB']
        self.assertEqual((coverage['attempts'],coverage['composed']), (3490,3479))
        probe[2]+=1
        with self.assertRaisesRegex(ValueError,'transform count'):
            pair.verify(data,'object-chain')

    def test_list_counts_can_exceed_poll_count_and_require_valid_node_totals(self):
        data=fixture('priority')
        for window in data[1:]:
            pattern=window['paired']['pattern']
            window['probes']=[[18,9,72] if pattern[i%8]=='B' else [0,0,0] for i in range(41)]
        data[1]['probes'][33]=[0,0,0]
        self.assertEqual(pair.verify(data,'list')['probeCoverage']['ABBABAAB'],
                         dict(frames=4,hits=54,misses=27,nodes=216,nodesPerGroup=4))
        for bad in ([2,1,3],[1,0,33],[0,1,1],[1,0,2.0],[2,0]):
            data[1]['probes'][33]=bad
            with self.assertRaises(ValueError):
                pair.verify(data,'list')
        data[1]['probes'][33]=[1,0,32]
        data[1]['probes'][32]=[1,0,2]
        with self.assertRaisesRegex(ValueError,'wrong arm'):
            pair.verify(data,'list')

    def test_three_returns_count_exactly_and_report_complete_misses(self):
        data=fixture('draw')
        for window in data[1:]:
            for i,probe in enumerate(window['probes']):
                if probe[0]:
                    window['probes'][i]=[5,3,15]
        coverage=pair.verify(data,'returns')['probeCoverage']['ABBABAAB']
        self.assertEqual(coverage,dict(frames=4,hits=20,misses=12,blocks=60,chainsPerFrame=5,hitRate=5/8))
        for count in (14,16,15.0):
            data[1]['probes'][33][2]=count
            with self.assertRaisesRegex(ValueError,'merged returns'):
                pair.verify(data,'returns')
        for probe in data[1]['probes']:
            if probe[0]:
                probe[:]=[0,3,0]
        self.assertEqual(pair.verify(data,'returns')['probeCoverage']['ABBABAAB']['hitRate'],0)

    def test_combined_counters_and_selectors(self):
        data=fixture('priority')
        for w in data[1:]:
            for row in w['probes']:
                row.extend([row[0],0]+[0]*10)
        result=pair.verify(data,'combined')['probeCoverage']['ABBABAAB']
        self.assertEqual(result['paths']['bitmap'],dict(hits=28,misses=0,hitsPerFrame=7))
        self.assertEqual(result['paths']['type_miss']['hits'],0)
        for i,value in ((0,1),(1,8),(2,-1),(3,False)):
            row=data[1]['probes'][33]
            before=row[i]
            row[i]=value
            with self.assertRaises(ValueError):
                pair.verify(data,'combined')
            row[i]=before
        for mode in ('dynamic-tail','lod-math'):
            sample=fixture('priority')
            result=pair.verify(sample,mode)['probeCoverage']['ABBABAAB']
            self.assertEqual(result['hitRate'],1)
            sample[1]['probes'][33]=[1000000,1]
            with self.assertRaises(ValueError):
                pair.verify(sample,mode)

    def test_parent_masks_have_variable_cost(self):
        data=fixture('priority')
        data[1]['probes'][33]=[11,2]
        result=pair.verify(data,'state-parent')['probeCoverage']['ABBABAAB']
        self.assertEqual(result,dict(frames=4,hits=32,misses=2,minBlocks=2720,maxBlocks=4256,
                                     hitsPerFrame=8,hitRate=32/34))
        for row in data[1]['probes']:
            if row[0]:
                row[:]=[0,4]
        self.assertEqual(pair.verify(data,'state-parent')['probeCoverage']['ABBABAAB']['hits'],0)
        for i,probe in ((32,[1,0]),(33,[1,-1]),(33,[1,2,3]),(33,[10000,1])):
            data=fixture('priority')
            data[1]['probes'][i]=probe
            with self.assertRaises(ValueError):
                pair.verify(data,'state-parent')

    def test_bitmap_accounting(self):
        data=fixture('priority')
        data[1]['probes'][33]=[11,2]
        result=pair.verify(data,'bitmap')['probeCoverage']['ABBABAAB']
        self.assertEqual(result,dict(frames=4,hits=32,misses=2,blocks=224,hitsPerFrame=8,hitRate=32/34))
        for index,probe in [(32,[1,0]),(33,[0,-1]),(33,[1,2,3]),(33,[1000000,1])]:
            data=fixture('priority')
            data[1]['probes'][index]=probe
            with self.assertRaises(ValueError):
                pair.verify(data,'bitmap')

    def test_sampler_slots_are_independent_of_draw_counts(self):
        data=fixture('draw')
        data[1]['probes'][33]=[0,0,2]
        data[1]['probes'][34]=[4,2,2]
        coverage=pair.verify(data,'sampler')['probeCoverage']['ABBABAAB']
        self.assertEqual(coverage,dict(frames=4,hits=6,misses=4,completed=8,slots=10,slotHitRatio=.6))
        for index,probe in [(32,[1,0,0]),(32,[0,0,1]),(33,[1,1,1]),(33,[1,1,2.0])]:
            data=fixture('draw')
            data[1]['probes'][index]=probe
            with self.assertRaises(ValueError):
                pair.verify(data,'sampler')

    def test_upload_retries_do_not_inflate_completed_draws(self):
        data=fixture('draw')
        data[1]['probes'][33]=[2,1,2]
        result=pair.verify(data,'draw')['probeCoverage']['ABBABAAB']
        self.assertEqual(result['completed'],8)
        self.assertEqual(result['extraAttempts'],1)
        for row in ([2,1,3],[1,0,2],[2,1,True],[2,1,-1]):
            data[1]['probes'][33]=row
            with self.assertRaisesRegex(ValueError,'wrong number of draws'):
                pair.verify(data,'draw')

    def test_constant_resume_attempts_are_bounded_by_callbacks(self):
        data=fixture('priority')
        for window in data[1:]:
            window['probes']=[[3,1] if window['paired']['pattern'][i%8]=='B' else [0,0]
                              for i in range(41)]
        coverage=pair.verify(data,'constant-resume')['probeCoverage']
        self.assertEqual(coverage['ABBABAAB'],dict(frames=4,hits=12,misses=4,hitsPerFrame=3,hitRate=.75))
        data[1]['probes'][1]=[10,1]
        with self.assertRaisesRegex(ValueError,'more shader resumes'):
            pair.verify(data,'constant-resume')
        data[1]['probes']=[[6,1] if step[0] else [0,0] for step in data[1]['probes']]
        with self.assertRaisesRegex(ValueError,'constant commits'):
            pair.verify(data,'constant-resume')

    def test_recorded_constant_resumes(self):
        import json
        from tools import accept_exterior
        from tools.analyze.pe import REPORT
        from tools.perf import approach, constant_resume
        path = REPORT / f'constant-resume-distance-60s-1920x1080-{constant_resume.DIGEST[:12]}-local.json'
        data = json.loads(path.read_bytes())
        game = data['reload']
        self.assertEqual(data['sidecarSha256'], constant_resume.DIGEST)
        self.assertEqual(game['wasmSha256'], constant_resume.LEAN_COLD)
        self.assertEqual(data['probe'], 'constant-resume')
        self.assertEqual(data['probeModes'], dict(A='off', B='on'))
        self.assertEqual(data['summary']['approach'], approach.verify(game))
        pair.lock_soak.check_preset(data['ini'], 'distance')
        accept_exterior.check_audio(game, restart=True)
        accept_exterior.frame_io_summary(game['soak'])
        accept_exterior.check_batches(game['soak'])
        result = pair.verify(game['soak'], data['probe'])
        for key, value in result.items():
            self.assertEqual(value, data['summary'][key])
        self.assertEqual(sum(w['hits'] for w in result['probeCoverage'].values()), 2364602)
        self.assertEqual(sum(w['groups'] for w in result['orders'].values()), 353)
        self.assertEqual(sum(w['bFaster'] for w in result['orders'].values()), 184)
