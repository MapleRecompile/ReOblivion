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
