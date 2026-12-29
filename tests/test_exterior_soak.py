from copy import deepcopy
import unittest

from tools.accept_exterior import check, check_soak, check_balanced_worker, check_resident, check_packed_worker


class Soak(unittest.TestCase):
    def test_poll_soak_retains_full_present_events_and_can_profile_threads(self):
        from tools.accept_exterior import ROOT, poll_soak_routes
        from tools.perf.soak_threads import instrument
        startup='/web/host/startup.mjs'
        worker='/tests/host/exterior_soak.mjs'
        routes={path:('text/javascript',(ROOT/path[1:]).read_bytes)
                for path in (startup,worker,'/web/host/scheduler.mjs')}
        poll_soak_routes(routes)
        instrument(routes)
        self.assertIn(b"present:symbol==='@com!IDirect3DDevice9#17.Present'",routes[startup][1]())
        self.assertIn(b'binding.present?undefined:brief',routes[startup][1]())
        self.assertIn(b'rt.poll(65536)',routes[worker][1]())
        self.assertIn(b'stop.next!==0x6d22f1',routes[worker][1]())
        self.assertIn(b'clock.take(at)',routes[worker][1]())
        with self.assertRaises(ValueError):
            poll_soak_routes(routes)

    def test_bounded_peak_import_probe_matches_the_actual_paired_frame(self):
        from tools.accept_exterior import ROOT, check_import_spikes, import_spike_routes, poll_soak_routes
        routes={path:('text/javascript',(ROOT/path[1:]).read_bytes) for path in
                ('/web/host/startup.mjs','/tests/host/exterior_soak.mjs')}
        poll_soak_routes(routes)
        import_spike_routes(routes)
        self.assertIn(b'spikes.commit(site,symbol,next)',routes['/web/host/startup.mjs'][1]())
        self.assertIn(b'importSpikes',routes['/tools/perf/import_spikes.mjs'][1]())
        peak=dict(frame=2,ms=100,draws=1,count=12,dropped=0,top=[dict(hits=6,site=1,symbol='read')])
        record=dict(frame=2,imports=dict(peak=peak,total=17),timing=dict(longestMs=100,intervals=2),
                    paired=dict(rows=[[20000,6,1],[100000,12,1]]))
        check_import_spikes([dict(frame=0),record])
        peak.update(top=[dict(hits=6,site=0x401010,symbol='kernel32.dll!EnterCriticalSection')],
                    enterReturns=[[0x410000,5],[0x420000,1]])
        check_import_spikes([dict(frame=0),record])
        for key,val in [('count',13),('dropped',1),('draws',2),('ms',90),('frame',1),
                        ('enterReturns',[[0x410000,7]]),('enterReturns',[[0x410000,1]]*2)]:
            bad=deepcopy(record)
            bad['imports']['peak'][key]=val
            with self.assertRaises(ValueError):
                check_import_spikes([dict(frame=0),bad])

    def test_boundary_explains_exactly_one_interval(self):
        from tools.accept_exterior import check_boundary
        timing=dict(intervals=5,ms=300,longestMs=100,overMs={'50':2,'100':0})
        row=dict(firstMs=100,setupMs=43,readbackMs=11,progressMs=32,
                 continuous=dict(intervals=4,ms=200,fps=20,longestMs=80,overMs={'50':1,'100':0}))
        check_boundary(timing,row)
        with self.assertRaises(ValueError):
            check_boundary(timing,row,True)
        check_boundary(timing,dict(row,readbackMs=0),True)
        for patch in [dict(setupMs=42),dict(progressMs=-1),dict(firstMs=101),dict(setupMs=101),
                      dict(continuous=dict(row['continuous'],overMs={'50':0,'100':0}))]:
            with self.assertRaises(ValueError):
                check_boundary(timing,{**row,**patch})

    def test_soak_summary_includes_only_timed_windows_and_weights_by_duration(self):
        from tools.accept_exterior import soak_summary
        def window(frame,elapsed,peak,slow):
            return dict(frame=frame,elapsedMs=elapsed,switches=17,waitMs=2,yieldMs=1,
                        timing=dict(longestMs=peak,overMs={'16.67':slow,'100':0}))
        rows=[dict(frame=0,elapsedMs=0,switches=15,mode='poll'),
              window(500,30100,75,400),window(1300,60025,90,650)]
        self.assertEqual(soak_summary(rows),dict(mode='poll',intervals=1300,ms=60025,
                         fps=1300000/60025,meanMs=60025/1300,longestMs=90,
                         overMs={'16.67':1050,'100':0},waitMs=4,yieldMs=2,switches=2))

    def test_paired_windows_check_every_interval_and_each_wait(self):
        from tools.accept_exterior import check_pairs, without_prefix
        rows=[[40000,56000,700,100,200] for _ in range(40)]
        record=dict(paired=dict(pattern='ABBABAAB',rows=rows),timing=dict(intervals=40,ms=1600),
                    waitMs=4,yieldMs=8)
        check_pairs([{},record])
        reverse=deepcopy(record)
        reverse['paired']['pattern']='BAABABBA'
        check_pairs([{},reverse],'BAABABBA')
        with self.assertRaises(ValueError):
            check_pairs([{},reverse],'ABBABAAB')
        with self.assertRaises(ValueError):
            check_pairs([{},record,reverse])
        for i in range(5):
            broken=deepcopy(record)
            broken['paired']['rows'][12][i]=0
            with self.assertRaises(ValueError):
                check_pairs([{},broken])
        base=dict(objects=[dict(source='driver.cpp')])
        with self.assertRaises(ValueError):
            without_prefix(base)
        trial=dict(objects=base['objects']+[dict(source='prefix.cpp')])
        self.assertEqual(without_prefix(trial),base)
        with self.assertRaises(ValueError):
            without_prefix(dict(objects=trial['objects']*2))

    def test_pair_summary_ignores_each_warmup_and_unbalanced_tail(self):
        from tools.accept_exterior import pair_summary
        pattern='ABBABAAB'
        rows=[[90000,10,8,0,0]]*32
        rows+=[[41000 if c=='A' else 38000,5,3,0,0] for c in pattern]
        rows+=[[100000,15,20,0,0]]
        sample=dict(paired=dict(pattern=pattern,rows=rows),waitMs=0,yieldMs=0,
                    timing=dict(intervals=41,ms=sum(r[0] for r in rows)/1000))
        out=pair_summary([{},sample,sample])
        self.assertEqual((out['groups'],out['bFaster'],out['medianSavedMs']),(2,2,3))
        self.assertEqual((out['A']['n'],out['B']['draws'],out['B']['meanMs']),(8,24,38))
        sample['paired']['pattern']='BAABABBA'
        self.assertEqual(pair_summary([{},sample])['medianSavedMs'],-3)

    def test_pair_residual_removes_only_waits_and_yields_in_balanced_groups(self):
        from tools.accept_exterior import pair_summary
        for pattern in ('ABBABAAB','BAABABBA'):
            rows=[[200000,1,1,190000,0]]*32
            rows+=[[42000,5,3,5000,2000] if c=='A' else [39000,5,3,1000,2000] for c in pattern]
            rows+=[[45000,1,1,0,0]]*8+[[90000,1,1,0,80000]]
            sample=dict(paired=dict(pattern=pattern,rows=rows),
                        waitMs=sum(r[3] for r in rows)/1000,yieldMs=sum(r[4] for r in rows)/1000,
                        timing=dict(intervals=len(rows),ms=sum(r[0] for r in rows)/1000))
            out=pair_summary([{},sample])
            self.assertEqual(out['medianSavedMs'],1.5)
            self.assertEqual(out['residual'],dict(medianAMinusBMs=-.5,aFaster=1,bFaster=0))

    def test_pair_tail_metrics_use_each_sides_slowest_intervals(self):
        from tools.accept_exterior import pair_summary
        for pattern in ('ABBABAAB','BAABABBA'):
            # 104 intervals per kernel, so p99 is second slowest and 1%
            # low uses two intervals. Exclude both warmup and tail.
            times=iter([120000,80000]+[20000]*102)
            rows=[[200000,1,1,0,0]]*32
            rows+=[[next(times) if c=='A' else 25000,1,1,0,0] for c in pattern*26]
            rows+=[[200000,1,1,0,0]]
            item=dict(paired=dict(pattern=pattern,rows=rows),waitMs=0,yieldMs=0,
                      timing=dict(intervals=len(rows),ms=sum(r[0] for r in rows)/1000))
            out=pair_summary([{},item])
            for side,expected in [('A',(80,10,120,1)),('B',(25,40,25,0))]:
                self.assertEqual(tuple(out[side][k] for k in
                                       ('p99Ms','low1Fps','longestMs','over100')),expected)

    def test_scheduler_wakes_reconcile_totals_and_slow_frame_details(self):
        from tools.accept_exterior import check_wakes
        site=dict(index=0,thread=2,site=1,symbol='read',reason='io',count=2,
                  totalUs=9000,maxUs=8000,frame=2)
        wakes=dict(sites=[site],slow=[[2,0,8000]])
        sample=dict(frame=3,waitMs=9,demand=dict(wakes=wakes,rows=[[1,31000,1000],[2,35000,8000]]))
        check_wakes(dict(frame=0),sample)
        for key,val in [('slow',[]),('slow',[[1,0,8000]]),('slow',[[2,0,8000]]*2),
                        ('sites',[dict(site,thread=0)]),('sites',[dict(site,totalUs=10000)])]:
            bad=deepcopy(sample)
            bad['demand']['wakes'][key]=val
            with self.assertRaises(ValueError):
                check_wakes(dict(frame=0),bad)

    def test_wake_summary_ranks_across_windows_by_thread_import_and_address(self):
        from tools.accept_exterior import wake_summary
        def window(frame,durations):
            sites=[dict(index=i,thread=1,site=50+i,symbol='read',reason='io',count=1,
                       totalUs=us,maxUs=us,frame=frame) for i,us in enumerate(durations)]
            return dict(frame=frame,waitMs=sum(durations)/1000,demand=dict(wakes=dict(sites=sites),rows=[]))
        ordered=wake_summary([dict(frame=0),window(1,[40,5]),window(2,[12,62])])
        self.assertEqual([(r['site'],r['count'],r['totalUs'],r['frame']) for r in ordered],
                         [(51,2,67,2),(50,2,52,1)])

    def test_frame_io_summary_validates_each_window_and_counts_wait_dominance(self):
        from tools.accept_exterior import frame_io_summary
        rows=[[1,110000,60000,50,1000,0,0,0],[2,110000,20,50,0,0,500,0],[3,50500,0,50,0,0,0,0]]
        sample=dict(frame=3,timing=dict(overMs={'100':2}),waitMs=60.02,demand=dict(received=1500,rows=rows))
        samples=[dict(frame=0),sample]
        self.assertEqual(frame_io_summary(samples),dict(longFrames=2,longUs=220000,waitUs=60020,
                         soundBytes=1000,voiceBytes=0,musicBytes=500,otherBytes=0,soundFrames=1,
                         soundAndMajorityWait=1,stillLongWithoutWait=1))
        for i,value in [(0,2),(1,100000),(2,200000),(4,0)]:
            broken=deepcopy(samples)
            broken[1]['demand']['rows'][0][i]=value
            with self.assertRaises(ValueError):
                frame_io_summary(broken)

    def test_resident_counts_require_a_complete_hit(self):
        data=dict(assets=dict(hits=4))
        check_resident(data,False)
        with self.assertRaises(ValueError):
            check_resident(data,True)
        data['assets']['resident']=dict(reads=2,bytes=512)
        check_resident(data,True)
        with self.assertRaises(ValueError):
            check_resident(data,False)
        for reads,size in [(0,0),(5,5),(1,131073),(2,1)]:
            data['assets']['resident']=dict(reads=reads,bytes=size)
            with self.assertRaises(ValueError):
                check_resident(data,True)

    def test_require_complete_windows_and_distinct_presented_frames(self):
        base=dict(cell=0x5e3d,stage=100,frame=0,position=[47000,82000,250],elapsedMs=0,
                  files=9,threads=2,switches=42,objects=100,received=65536,
                  gpu=dict(images=100,depth=200,buffers=10,total=310))
        images=[dict(frame=n,programs=700,visible=100,checked=640*480,returnPC=0x6d22f1,changed=20)
                for n in (599,600)]
        final=dict(base,frame=600,elapsedMs=30000,images=images,waitMs=1,yieldMs=12,
                   timing=dict(fps=20,intervals=600,ms=30000,longestMs=100))
        data=dict(soak=[base,final],clock=dict(seconds=218))
        rss={0:dict(rssKiB=1200000),1:dict(rssKiB=1200010)}
        check_soak(data,rss,30)
        self.assertEqual(final['rssKiB'],1200010)
        for key,value,detail in [('position',[47010,82000,250],'drift=10'),
                                 ('elapsedMs',40000,'elapsedMs=40000'),
                                 ('gpu',dict(base['gpu'],images=99),'GPU accounting'),
                                 ('files',0,'files=0'),('threads',0,'threads=0'),('objects',0,'objects=0')]:
            with self.subTest(key=key),self.assertRaisesRegex(ValueError,'sample 1 .*'+detail):
                check_soak(dict(data,soak=[base,dict(final,**{key:value})]),rss,30)
        with self.assertRaisesRegex(ValueError,'sample 0 rssKiB=0'):
            check_soak(deepcopy(data),{**rss,0:dict(rssKiB=0)},30)
        for key,value in [('cell',0x5e3e),('stage',99),('frame',601),('elapsedMs',29000),
                          ('position',[46800,82000,250]),('switches',0),('waitMs',29999),
                          ('gpu',dict(base['gpu'],images=101)),
                          ('images',[images[0],dict(images[1],changed=0)])]:
            with self.subTest(key=key),self.assertRaises(ValueError):
                check_soak(dict(data,soak=[base,dict(final,**{key:value})]),rss,30)
        with self.assertRaises(ValueError):
            check_soak(deepcopy(data),{0:rss[0]},30)
        with self.assertRaises(ValueError):
            check_soak(deepcopy(data),rss,60)

    def test_invalid_or_combined_routes_rejected_before_browser_launch(self):
        for options in [dict(soak=s) for s in (-30,1,59,1801,True)]+[dict(poll_soak=True),dict(paired_soak=True,soak=30),dict(soak=60,cross=True),dict(soak=60,returns=1),
                dict(audio_window=True),dict(frame_io=True,soak=150),dict(frame_io=True),
                dict(persistent_io3=True,packs=True,audio_window=True),
                dict(balanced_io3=True,recovery_io3=True),dict(persistent_io3=True,balanced_io3=True)]:
            with self.assertRaises(ValueError):
                check(None,None,None,**options)

    def test_packed_worker_accounts_for_each_response_and_reused_engine(self):
        release=dict(wasmBytes=10000,catalogBytes=400)
        metadata=dict(catalog=82,indexes=[20])
        sizes=[('/stream/engine/test',0,500),('/packs/assets/test',0,300)]
        disk=dict(queued=0,used=320,written=1,restoredPages=0,restoredIndexes=0)
        engine=dict(raw=10000,cached=0,encoded=500,requested=1412)
        pace=dict(profile='balanced',rate=2097152,cancelled=0,flight=0,
                  arrived=1814,requested=1814,requestPeak1s=1814,
                  engine=engine,packed=dict(inFlight=0,disk=disk))
        data=dict(assets=dict(received=65536,pace=pace,readWindow=dict(width=3,overlapped=1),
                  ioWorker=dict(requests=1,responses=1,errors=0,pending=0,transferred=65536)))
        check_packed_worker(data,sizes,metadata,release,False)
        with self.assertRaises(ValueError):
            check_packed_worker(data,sizes,dict(catalog=82,indexes=[]),release,False)
        engine.update(cached=500,requested=912)
        pace.update(requested=1314,arrived=1314)
        with self.assertRaises(ValueError):
            check_packed_worker(data,sizes[1:],metadata,release,True)
        disk.update(restoredPages=1,restoredIndexes=1)
        check_packed_worker(data,sizes[1:],metadata,release,True)
        with self.assertRaises(ValueError):
            check_packed_worker(data,sizes,metadata,release,True)

        # Only count a cached catalog if the exact new release length was
        # restored and the server saw no request for it.
        metadata.update(catalog=0,catalogBytes=82)
        disk.update(restoredCatalogBytes=82)
        pace.update(requested=1232,arrived=1232)
        check_packed_worker(data,sizes[1:],metadata,release,True)
        for network,local in ((0,81),(0,0),(82,82),(82,True),(164,0)):
            disk['restoredCatalogBytes']=local
            with self.assertRaisesRegex(ValueError,'catalog traffic'):
                check_packed_worker(data,sizes[1:],dict(metadata,catalog=network),release,True)

    def test_real_packed_catalog_and_engine_cache_restart(self):
        import json
        from tools.analyze.pe import REPORT
        from tools.accept_exterior import check_asset_catalog
        report=json.loads((REPORT/'play-engine-balanced-io3-packed-76eefdad55d6-local.json').read_bytes())
        self.assertEqual(report['cold']['pace']['arrived'],20481428)
        self.assertEqual(report['warm']['pace']['arrived'],17245)
        catalog=json.loads((REPORT/'packs-sound.json').read_bytes())['catalogBytes']
        for key in ('cold','warm'):
            row=report[key]
            pace=row['pace']
            ranges=row['assetRanges']
            disk=pace['packed']['disk']
            check_asset_catalog(dict(catalog=ranges['catalog'],catalogBytes=catalog),disk,key=='warm')
            self.assertEqual(row['pageNetworkBytes'],sum(ranges[k] for k in ('catalog','payload','index')))
            self.assertEqual(pace['arrived'],pace['engine']['requested']+row['pageNetworkBytes'])
        self.assertEqual((disk['restoredCatalogBytes'],disk['restoredIndexes'],disk['restoredPages']),
                         (34459,11,202))
        self.assertEqual((row['ranges'],ranges['count'],row['pageNetworkBytes']), (0,0,0))

    def test_combined_worker_requires_real_overlap_and_accounted_payloads(self):
        rate=2*1024**2
        data=dict(assets=dict(received=196608,
            readWindow=dict(width=3,batches=1,overlapped=1),
            ioWorker=dict(requests=3,responses=3,errors=0,cancelled=0,pending=0,transferred=196608),
            pace=dict(profile='balanced',rate=rate,cancelled=0,arrived=131072,requested=131072,
                      cachedBytes=65536,requestPeak1s=131072)))
        check_balanced_worker(data)
        with self.assertRaises(ValueError):
            check_balanced_worker(data,'balanced-recovery')
        local=deepcopy(data)
        pace=local['assets']['pace']
        pace.update(arrived=65536,requested=65536,disk=dict(available=True,invalid=0,
                    queued=0,hits=1,bytes=65536,written=1))
        check_balanced_worker(local,persistent=True,warm=True)
        with self.assertRaises(ValueError):
            check_balanced_worker(local)
        for key,value in [('available',False),('invalid',1),('queued',1),('hits',0),('bytes',1)]:
            other=deepcopy(local)
            other['assets']['pace']['disk'][key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                check_balanced_worker(other,persistent=True,warm=True)
        other=deepcopy(local)
        other['assets']['pace']['disk'].update(queued=1234,path='should-never-leak')
        with self.assertRaisesRegex(ValueError,"'queued': 1234") as caught:
            check_balanced_worker(other,persistent=True)
        self.assertNotIn('should-never-leak',str(caught.exception))
        pace.update(arrived=131072,requested=131072)
        pace['disk'].update(hits=0,bytes=0)
        check_balanced_worker(local,persistent=True)
        with self.assertRaises(ValueError):
            check_balanced_worker(local,persistent=True,warm=True)
        recovery=deepcopy(data)
        recovery['assets']['pace']['profile']='balanced-recovery'
        check_balanced_worker(recovery,'balanced-recovery')
        for group,key,value in [('readWindow','overlapped',0),('readWindow','width',1),
                                ('ioWorker','pending',1),('ioWorker','cancelled',1),
                                ('pace','requested',196608),('pace','cachedBytes',0),
                                ('pace','rate',rate*2),('pace','requestPeak1s',rate+262145)]:
            other=deepcopy(data)
            other['assets'][group][key]=value
            with self.subTest(group=group,key=key),self.assertRaises(ValueError):
                check_balanced_worker(other)
