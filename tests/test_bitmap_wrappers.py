import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import bitmap_wrappers as bitmap,cold_spike,locked_pair,approach,lock_soak


class BitmapWrappers(unittest.TestCase):
    def test_both_labels_are_required_and_fallback_is_retained(self):
        body=''
        for pc,key in bitmap.WRAPPERS:
            name=f'stack_zone_{pc&~511:08x}'
            body+=f'return {name}(c,va,left,prev);\n__attribute__((noinline)) bool {name}(X86* c,'
            body+=' uint32_t va, uint32_t& left, uint32_t& prev) {\n'
            for i in (0,7,15):
                body+=f'    L_{pc+i:08x}:\n        hot_{pc+i:08x}(c);\n'
            body+='}\n'
        fast=bitmap.transform(body,False)
        counted=bitmap.transform(body,True)
        self.assertNotIn('bitmap_select',fast)
        self.assertEqual(counted.count('++bitmap_hits'),2)
        for pc,key in bitmap.WRAPPERS:
            for code in (fast,counted):
                self.assertLess(code.index(f'absent_bitmap<{pc:#x}u,{key:#x}u>'),code.index(f'hot_{pc:08x}(c)'))
            for i in (0,7,15):
                with self.assertRaises(ValueError):
                    bitmap.transform(body.replace(f'L_{pc+i:08x}:',''),True)
        with self.assertRaises(ValueError):
            bitmap.transform(fast,True)

    def test_player_variants_cannot_mix(self):
        import argparse
        from tools.perf import play_compact as player
        cli=argparse.ArgumentParser()
        player.add_modes(cli,allow_scan=True)
        self.assertTrue(cli.parse_args(['--bitmap-wrappers']).bitmap_wrappers)
        self.assertFalse(cli.parse_args([]).bitmap_wrappers)
        def choose(**kw):
            return player.engine_hash(False,False,bitmap_wrappers=True,**kw)
        self.assertEqual(choose(scan=True),bitmap.BITMAP)
        self.assertEqual(choose(scan=True,lean_engine=True),bitmap.LEAN_BITMAP)
        for flags in ({},{'planes':True},{'scan':True,'zero_stos':True},
                      {'scan':True,'watch_pair':True},{'scan':True,'frontier':True}):
            with self.assertRaises(ValueError):
                choose(**flags)
        prefix=dict(source='prefix.cpp',sha256=cold_spike.COLD_PREFIX)
        driver=dict(source='driver.cpp',sha256=bitmap.BITMAP_DRIVER)
        def scan(d):
            return player.scan_objects(dict(latePrefix=True,objects=[d,prefix]),bitmap_wrappers=True)
        self.assertEqual(scan(driver)['objects'],[driver])
        with self.assertRaises(ValueError):
            scan(dict(driver,sha256=cold_spike.COLD_DRIVER))

    def test_measured_coverage_and_correctness(self):
        from tools import accept_exterior as exterior
        checks=json.loads((REPORT/'bitmap-wrapper-checks-local.json').read_bytes())
        data=json.loads((REPORT/'bitmap-wrappers-distance-1920x1080-bab676e77716-local.json').read_bytes())
        game=data['reload']
        for name,candidate in [('paired',game['wasmSha256']),('release',bitmap.BITMAP)]:
            group=checks[name]
            for result in group.values():
                self.assertEqual(result['candidate'],candidate)
            test=group['bitmap']
            self.assertEqual(test['baseline'],cold_spike.COLD)
            self.assertEqual((test['cases'],test['checks'],test['traps']),(932,1840,140))
            self.assertEqual([r['pc'] for r in test['bench']],[pc for pc,_ in bitmap.WRAPPERS])
            hot,cold=group['hot'],group['cold']
            self.assertEqual(hot['layout'],hot['candidateLayout'])
            self.assertEqual(sum(row['checks'] for row in hot['results']),100360)
            self.assertTrue(all(not row['mismatches'] for row in hot['results']))
            self.assertEqual((cold['checks'],cold['mismatches']),(18681,[]))
            for arm in [hot,cold]:
                self.assertEqual(arm['finalGuestFirstDiffPerPage'],[])
        self.assertEqual(checks['release']['spike']['two']['totalCovered'],214)
        self.assertEqual(checks['release']['traps']['checks'],128)
        exterior.check_audio(game,restart=True)
        exterior.check_batches(game['soak'])
        exterior.frame_io_summary(game['soak'])
        self.assertEqual(data['probe'],'bitmap')
        self.assertEqual(data['preset'],'distance')
        self.assertEqual(data['summary']['approach'],approach.verify(game))
        lock_soak.check_preset(data['ini'],'distance')
        result=locked_pair.verify(game['soak'],'bitmap')
        for key,value in result.items():
            self.assertEqual(data['summary'][key],value)
        self.assertEqual(sum(w['hits'] for w in result['probeCoverage'].values()),7589202)
        self.assertEqual(sum(w['bFaster'] for w in result['orders'].values()),211)

    def test_lean_upgrade_with_existing_cache(self):
        record=json.loads((REPORT/'bitmap-wrappers-stream-local.json').read_bytes())
        from tools.perf.lean_engine import LEAN_COLD
        old,new,load=record['previous'],record['anchored'],record['load']
        self.assertEqual((old['sha'],new['sha']),(LEAN_COLD,bitmap.LEAN_BITMAP))
        self.assertEqual((new['reusable'],new['blocks']),(110,116))
        self.assertEqual(new['upgrade'],load['upgrade']['changed']['requested'])
        self.assertEqual(new['cold'],load['cold']['requested'])
        self.assertEqual(new['metadata'],load['warm']['requested'])
        self.assertEqual((new['cold']-old['cold'],new['upgrade']),(238,880263))
        self.assertLessEqual(load['cold']['largest'],131072)

    def test_bitmap_release(self):
        from tools import accept_exterior as exterior
        from tools.perf import camera_match,frame_budget,lock_cache,opt_soak,stability
        data=json.loads((REPORT/'bitmap-wrappers-distance-120s-1920x1080-1212b34e95f5-local.json').read_bytes())
        game=data['reload']
        ref=json.loads((REPORT/'resident-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        self.assertEqual(game['wasmSha256'],bitmap.LEAN_BITMAP)
        self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
        self.assertEqual(data['soakSeconds'],120)
        exterior.check_audio(game,restart=True)
        rows=game['soak']
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        self.assertTrue(camera_match.compare(ref,data)['comparable'])
        self.assertFalse(any('probes' in w or 'paired' in w for w in rows))
        measured=opt_soak.verify(data,'distance')['all']
        budget=frame_budget.budget(rows)
        metrics=stability.analyze(data)['metrics']
        self.assertEqual((measured['intervals'],budget['received']),(6011,16056320))
        self.assertEqual(metrics['worst10sFps'],[47.4,47.5])
        self.assertAlmostEqual(measured['fps'],50.07,places=2)
        slow=[r for w in rows[1:] for r in w['demand']['rows'] if r[1]>100000]
        self.assertEqual(slow,[[5120,262200,0,300,0,0,0,0]])
        locks=[n for w in rows[1:] for n in w['locks']]
        self.assertEqual(locks[5119],236351)
