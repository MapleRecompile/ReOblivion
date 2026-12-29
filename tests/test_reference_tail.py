import json
import unittest

from tests.test_long_frames import fixture
from tools.analyze.pe import REPORT
from tools.perf import quick_soak, reference_tail as tail


def recorded(stem):
    return json.loads((REPORT/(stem+'-local.json')).read_bytes())


class ReferenceTail(unittest.TestCase):
    def test_join_by_absolute_frame_and_rank_again_after_pauses(self):
        rows=fixture([[(1,120000,0,0),(33,90000,60000,0),(36,60000,0,0)],
                      [(33,80000,0,48000),(40,51000,0,0)]])['soak']
        rows[2]['paired']['pattern']='BAABABBA'
        out=tail.paired(rows,quick_soak.order_summaries(rows,False))['orders']
        a=out['ABBABAAB']['A']
        self.assertEqual((a['p99Ms'],a['residualP99Ms']),(90,60))
        self.assertEqual(a['residualSlowest1Pct'],[36])
        self.assertEqual(a['majority'],{'wait':1})
        b=out['BAABABBA']['B']['slowest1Pct'][0]
        self.assertEqual((b['frame'],b['offset'],b['majority']),(73,33,'yield'))
        self.assertTrue(out['BAABABBA']['A']['slowest1Pct'][0]['capture'])
        rows[2]['demand']['rows'][0][0]=33
        with self.assertRaisesRegex(ValueError,'frame demand'):
            tail.paired(rows,quick_soak.order_summaries(rows,False))

    def test_both_builds_and_math_control_use_balanced_windows(self):
        for stem,anchor in [('math-batch-1920x1080-e498f94dc7f1',71),
                            ('refscan-1920x1080-a43f5b70b267',309),
                            ('refscan-1920x1080-ec00c32b8cf3',35)]:
            data=recorded(stem)
            result=tail.report(data)
            for pattern,arms in result['orders'].items():
                for arm,stats in arms.items():
                    expected=data['summary']['orders'][pattern][arm]
                    for key in ('n','p95Ms','p99Ms'):
                        self.assertEqual(stats[key],expected[key])
                    self.assertEqual(len(stats['slowest1Pct']),5)
            peaks=result['lag10s']
            self.assertEqual(peaks[0]['frame'],anchor)
            self.assertEqual(len(peaks),6)
            self.assertEqual(sum(not p['controlN'] for p in peaks),int(anchor==309))
            for p in peaks[1:]:
                self.assertLessEqual(abs(p['deltaUs']),50000)
                if p['controlN']:
                    self.assertGreater(p['residualUs'],p['controlPeakUs'])
        first=result['orders']['ABBABAAB']['B']
        self.assertEqual(first['residualP99Ms'],35.8)
        event=first['slowest1Pct'][1]
        self.assertEqual((event['frame'],event['wakes'][0]['us']),(586,26000))
        self.assertEqual([e['frame'] for e in result['lag10s']],[35,357,681,1006,1324,1649])
        data['reload']['soak'][1]['scanned'][0]=1
        with self.assertRaisesRegex(ValueError,'pair counts'):
            tail.report(data)

    def test_lag_check_keeps_empty_bands_and_skips_captures(self):
        def event(frame,ms,us,capture=False):
            return dict(frame=frame,elapsedUs=ms*1000,residualUs=us,capture=capture,
                        entries=100,draws=25,mode='A')
        self.assertEqual(tail.cadence([event(1,0,50000)]),[])
        out=tail.cadence([event(1,0,51000),event(2,5000,32000),event(3,10000,82000,True),
                          event(4,20051,70000)])
        self.assertEqual(out[0]['controlPeakUs'],32000)
        self.assertEqual([p['n'] for p in out],[1,0,0])

    def test_sparse_timing_has_no_per_arm_claims(self):
        out=tail.report(recorded('refscan-time-1920x1080-ec00c32b8cf3'))
        self.assertNotIn('orders',out)
        self.assertEqual(out['ordinary']['residualOver50'],4)
        self.assertEqual(out['longestOrdinary'][0]['frame'],728)

    def test_state_batch_keeps_scan_active_after_warmup(self):
        data=recorded('refscan-states-1920x1080-ec00c32b8cf3')
        result=tail.report(data)
        self.assertEqual(result['toggle'],'states')
        for order in result['orders'].values():
            self.assertEqual(order['A']['workload']['stateHits']['p95'],0)
            self.assertGreater(order['B']['workload']['stateHits']['median'],0)
        window=data['reload']['soak'][1]
        counts=window['scanned']
        for i in range(32,len(counts)//8*8,8):
            for j in (0,3,5,6):
                counts[i+1]+=counts[i+j]
                counts[i+j]=0
        with self.assertRaisesRegex(ValueError,'scan inactive'):
            tail.report(data)

    def test_inline_math_tail_compares_only_inline_hits(self):
        data=recorded('refscan-inline-1920x1080-ec00c32b8cf3')
        result=tail.report(data)
        self.assertEqual(result['toggle'],'inline')
        for pattern,order in result['orders'].items():
            self.assertEqual(order['A']['workload']['inlineHits']['p95'],0)
            self.assertGreater(order['B']['workload']['inlineHits']['median'],0)
            for arm in 'AB':
                stats=order[arm]
                self.assertGreater(stats['workload']['stateHits']['median'],0)
                self.assertEqual(stats['p99Ms'],data['summary']['orders'][pattern][arm]['p99Ms'])
        data['stateModes']={'A':'off','B':'on'}
        with self.assertRaisesRegex(ValueError,'wrong inline'):
            tail.report(data)

    def test_thread_comparison_keeps_inline_math_active(self):
        data=recorded('thread-pairs-1920x1080-1d61988667c1')
        result=tail.report(data)
        self.assertEqual(result['toggle'],'threads')
        for pattern,order in result['orders'].items():
            self.assertEqual(order['A']['workload']['threadHits']['p95'],0)
            self.assertGreater(order['B']['workload']['threadHits']['median'],0)
            for arm in 'AB':
                stats=order[arm]
                self.assertGreater(stats['workload']['inlineHits']['median'],0)
                self.assertEqual(stats['p99Ms'],data['summary']['orders'][pattern][arm]['p99Ms'])
        data['inlineModes']={'A':'off','B':'on'}
        with self.assertRaisesRegex(ValueError,'wrong thread'):
            tail.report(data)

    def test_plane_comparison_uses_only_complete_groups(self):
        data=recorded('plane-pair-1920x1080-f78a8618ef36')
        out=tail.report(data)
        self.assertEqual(out['toggle'],'planes')
        for pattern,arms in out['orders'].items():
            self.assertEqual(arms['A']['workload']['planeHits']['p95'],0)
            self.assertGreater(arms['B']['workload']['planeHits']['median'],0)
            for arm in 'AB':
                self.assertGreater(arms[arm]['workload']['inlineHits']['median'],0)
                self.assertEqual(arms[arm]['p99Ms'],data['summary']['orders'][pattern][arm]['p99Ms'])
        data['threadModes']='on'
        with self.assertRaisesRegex(ValueError,'wrong plane'):
            tail.report(data)

    def test_route_comparison_keeps_the_inline_scan_fixed(self):
        data=recorded('route-pair-1920x1080-5f7eea4a815b')
        out=tail.report(data)
        self.assertEqual(out['toggle'],'routes')
        for pattern,arms in out['orders'].items():
            self.assertEqual(arms['A']['workload']['routeHits']['p95'],0)
            self.assertGreater(arms['B']['workload']['routeHits']['median'],0)
            for arm in 'AB':
                self.assertGreater(arms[arm]['workload']['inlineHits']['median'],0)
                self.assertEqual(arms[arm]['p99Ms'],data['summary']['orders'][pattern][arm]['p99Ms'])
        data['planeModes']=data['routeModes']
        with self.assertRaisesRegex(ValueError,'wrong route'):
            tail.report(data)

    def test_merged_gpu_passes_keep_workload_and_memory_separate(self):
        data=recorded('gpu-merge-pair-1920x1080-ec00c32b8cf3')
        out=tail.report(data)
        self.assertEqual(out['toggle'],'merge')
        for pattern,arms in out['orders'].items():
            self.assertEqual(arms['A']['workload']['submits']['median'],34)
            self.assertEqual(arms['B']['workload']['submits']['median'],4)
            for arm in 'AB':
                self.assertGreater(arms[arm]['workload']['programPasses']['median'],0)
                self.assertEqual(arms[arm]['p99Ms'],data['summary']['orders'][pattern][arm]['p99Ms'])
        self.assertTrue(all(r['gpu']['total']>0 for r in data['reload']['soak']))
        data['routeModes']=data['mergeModes']
        with self.assertRaisesRegex(ValueError,'wrong merge'):
            tail.report(data)

    def test_constant_chain_keeps_gpu_merging_enabled(self):
        data=recorded('constant-chain-pair-1920x1080-afaadb208844')
        out=tail.report(data)
        self.assertEqual(out['toggle'],'chains')
        for pattern,arms in out['orders'].items():
            self.assertEqual(arms['A']['workload']['chainHits']['p95'],0)
            self.assertGreater(arms['B']['workload']['chainHits']['median'],4400)
            for arm in 'AB':
                self.assertEqual(arms[arm]['p99Ms'],data['summary']['orders'][pattern][arm]['p99Ms'])
        data['mergeModes']={'A':'off','B':'on'}
        with self.assertRaisesRegex(ValueError,'wrong chain'):
            tail.report(data)

    def test_lock_counts_require_merged_inline_player(self):
        data=recorded('lock-cache-pair-1920x1080-ec00c32b8cf3')
        out=tail.report(data)
        self.assertEqual(out['toggle'],'locks')
        for pattern,arms in out['orders'].items():
            self.assertEqual(arms['A']['workload']['lockHits']['p95'],0)
            self.assertGreater(arms['B']['workload']['lockHits']['median'],0)
            for arm in 'AB':
                self.assertEqual(arms[arm]['p99Ms'],data['summary']['orders'][pattern][arm]['p99Ms'])
        data['mergeModes']={'A':'off','B':'on'}
        with self.assertRaisesRegex(ValueError,'wrong lock'):
            tail.report(data)

    def test_direct_uniforms_compare_only_constant_writes(self):
        data=recorded('gpu-direct-uniform-pair-1920x1080-ec00c32b8cf3')
        out=tail.report(data)
        self.assertEqual(out['toggle'],'directUniforms')
        for pattern,arms in out['orders'].items():
            self.assertEqual(arms['A']['workload']['directWrites']['p95'],0)
            self.assertGreater(arms['B']['workload']['directWrites']['median'],0)
            for arm in 'AB':
                self.assertLess(arms[arm]['workload']['submits']['median'],10)
                self.assertEqual(arms[arm]['p99Ms'],data['summary']['orders'][pattern][arm]['p99Ms'])
        data['mergeModes']=data['directModes']
        with self.assertRaisesRegex(ValueError,'wrong direct'):
            tail.report(data)

    def test_store_dispatch_counts_are_runs_on_the_merged_player(self):
        data=recorded('store-guard-pair-1920x1080-4145e32b0b1f')
        out=tail.report(data)
        self.assertEqual(out['toggle'],'stores')
        for pattern,arms in out['orders'].items():
            self.assertEqual(arms['A']['workload']['storeHits']['p95'],0)
            self.assertGreater(arms['B']['workload']['storeHits']['median'],0)
            for arm in 'AB':
                self.assertEqual(arms[arm]['p99Ms'],data['summary']['orders'][pattern][arm]['p99Ms'])
        data['lockModes']='on'
        with self.assertRaisesRegex(ValueError,'wrong store'):
            tail.report(data)

    def test_inline_query_keeps_lock_cache_on_in_both_arms(self):
        data=recorded('lock-query-pair-1920x1080-ec00c32b8cf3')
        result=tail.report(data)
        self.assertEqual(result['toggle'],'queries')
        for name,arms in result['orders'].items():
            self.assertEqual(arms['A']['workload']['threadHits']['p95'],0)
            self.assertGreater(arms['B']['workload']['threadHits']['median'],0)
            for arm in 'AB':
                self.assertGreater(arms[arm]['workload']['lockHits']['median'],0)
                self.assertEqual(arms[arm]['p99Ms'],data['summary']['orders'][name][arm]['p99Ms'])
        data['lockModes']=data['queryModes']
        with self.assertRaisesRegex(ValueError,'wrong query'):
            tail.report(data)

    def test_priority_route_is_measured_with_both_lock_caches_enabled(self):
        data=recorded('zone-priority-pair-1920x1080-e1b9d7cee43f')
        result=tail.report(data)
        self.assertEqual(result['toggle'],'priority')
        for key,arms in result['orders'].items():
            self.assertEqual(arms['A']['workload']['probeHits']['p95'],0)
            self.assertGreater(arms['B']['workload']['probeHits']['median'],0)
            for side in 'AB':
                self.assertGreater(arms[side]['workload']['lockHits']['median'],0)
                self.assertEqual(arms[side]['p99Ms'],data['summary']['orders'][key][side]['p99Ms'])
        for field in ('lockModes','mergeModes','asyncMusicStart'):
            with self.assertRaisesRegex(ValueError,'wrong locked player'):
                tail.report({**data,field:False})

    def test_draw_probe_retains_successes_and_extra_attempts(self):
        from tools.perf.locked_pair import verify
        data=recorded('draw-validation-pair-1920x1080-ec00c32b8cf3')
        self.assertEqual(tail.report(data)['toggle'],'draw')
        actual=verify(data['reload']['soak'],'draw')['probeCoverage']
        self.assertEqual(actual,data['summary']['probeCoverage'])
        self.assertEqual(sum(row['extraAttempts'] for row in actual.values()),1)
        for pattern,stats in actual.items():
            self.assertEqual(stats['completed'],data['summary']['orders'][pattern]['B']['draws'])

    def test_priority_upgrade_and_timing_share_the_same_wasm(self):
        from tools.perf.play_compact import SCAN
        from tools.perf.lock_cache import DIGEST
        layouts=json.loads((REPORT/'zone-priority-engine-reuse-local.json').read_bytes())
        self.assertEqual(layouts['driver']['sharedAnchor'],layouts['late']['sharedAnchor'])
        for layout in layouts.values():
            self.assertEqual(layout['previous']['sha'],SCAN)
            expected=layout['anchored']
            load=layout['load']
            self.assertEqual(load['sha'],expected['sha'])
            self.assertEqual(load['cold']['requested'],expected['cold'])
            self.assertEqual(load['warm']['requested'],expected['metadata'])
            changed=load['upgrade']['changed']
            self.assertEqual(changed['requested'],expected['upgrade'])
            self.assertEqual(changed['engine']['cached']+changed['requested'],expected['cold'])
            data=recorded('zone-priority-pair-1920x1080-'+expected['sha'][:12])
            self.assertEqual(data['reload']['wasmSha256'],expected['sha'])
            self.assertEqual(data['sidecarSha256'],DIGEST)
            self.assertEqual(tail.report(data)['toggle'],'priority')
