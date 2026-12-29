import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import routes,prepare
from tools.analyze.pe import REPORT,ROOT
from tools.perf import distance_tier as engine,distance_tier_soak as soak,ini_soak
from tools.perf.scalar_soak import SOAK


class DistanceTier(unittest.TestCase):
    def test_mixed_bucket_and_control_flow(self):
        pcs=(0x401020,0x401024,0x401204)
        rows={p:dict(entry=f'fn_{p:08x}',guestVA=hex(p),targets=['1024','1204']) for p in pcs}
        code=engine.generate(pcs,rows,{0x401040,0x401410})
        self.assertIn('case 1u:\n        if (ordinary_2008(c,va,left,prev)) goto hit;\n'
                      '        ++tier_counts[2]; return spike_zone_00401000',code)
        self.assertIn('case 3u:\n        ++tier_counts[2]; return spike_zone_00401400',code)
        self.assertEqual(code.count('goto L_00401204;'),1)
        self.assertEqual(code.count('goto L_00401024;'),2)
        self.assertEqual(code.count('static_cast<volatile uint32_t&>(prev)'),3)
        self.assertIn('if (g_watch_len|g_dirty_count|recomp_frame_watch) return false;',code)
        for wrong in ((),pcs[::-1],pcs+pcs):
            with self.assertRaises(ValueError):
                engine.generate(wrong,rows,set())
        with self.assertRaises(ValueError):
            engine.generate(pcs,rows,{pcs[0]})
        rows[pcs[0]]['entry']='wrong'
        with self.assertRaises(ValueError):
            engine.generate(pcs,rows,set())

    def test_paired_worker(self):
        files=routes()
        profile=ini_soak.PROFILE
        files[profile]=('text/javascript',(ROOT/profile[1:]).read_bytes)
        with TemporaryDirectory() as folder:
            host=Path(folder)
            prepare(host)
            soak.install(files,host)
            code=files[SOAK][1]()
            self.assertEqual(code.count(b'trial.select();'),2)
            self.assertNotIn(b'trial.enabled()',code)
            self.assertIn(b'rt.lockBatch(true);',code)
            self.assertIn(b'tier.push(counts());',code)
            subprocess.run(['node','--input-type=module','--check'],input=code,check=True)

    def test_all_secondary_addresses_executed(self):
        result=json.loads((REPORT/'tier-distance-entries-9487ba5a374c-local.json').read_bytes())
        self.assertEqual(result['wasm'],'9487ba5a374cd2803cb0dbe8ac3915f1bf33e7010d57e274df57a08fbdc95ccb')
        self.assertEqual((result['entries'],result['covered'],result['repeat']),(5553,5553,44))
        self.assertEqual(result['excluded'],[])
        self.assertEqual(result['checks'],result['single']+result['multi']+sum(result['fallback'].values()))
        self.assertEqual((result['checks'],result['multi'],result['guestBytes']),(76201,5256,1<<30))
        self.assertEqual((result['traps'],result['fallbackTraps']),(134,42))

    def test_paired_capture(self):
        from tools import accept_exterior as exterior
        from tools.perf import lock_cache
        data=json.loads((REPORT/'tier-distance-1920x1080-9487ba5a374c-local.json').read_bytes())
        trial=json.loads((REPORT/'tier-distance-entries-9487ba5a374c-local.json').read_bytes())
        game=data['reload']
        self.assertEqual(game['wasmSha256'],trial['wasm'])
        self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
        self.assertEqual(data['tierModes'],dict(A='off',B='on'))
        self.assertTrue(data['asyncMusicStart'])
        exterior.check_audio(game,restart=True)
        exterior.check_batches(game['soak'])
        exterior.frame_io_summary(game['soak'])
        checked=soak.verify(data)
        for key,value in checked.items():
            self.assertEqual(data['summary'][key],value)
        self.assertEqual(sum(w['groups'] for w in checked['orders'].values()),375)
        self.assertEqual(sum(w['bFaster'] for w in checked['orders'].values()),186)
        self.assertEqual(sum(w['blocks'] for w in checked['tier'].values()),35956155)
        for w in game['soak'][1:]:
            self.assertEqual(len(w['paired']['tier']),len(w['paired']['rows'])+1)
