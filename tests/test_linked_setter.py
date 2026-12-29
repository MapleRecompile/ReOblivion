import json
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_locked_pair import fixture, prepare, routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import linked_setter_soak as soak
from tools.perf import linked_setter as trial


class LinkedSetter(unittest.TestCase):
    def test_full_modules(self):
        from tools.perf import entry_hash_check
        general = json.loads((REPORT/'linked-setter-driver-6e0e159820b0-local.json').read_bytes())
        self.assertEqual(entry_hash_check.check(general), 100360)
        self.assertEqual((general['routeChecks'], general['routeCount']), (88, 100448))
        self.assertEqual(general['candidate'], soak.CANDIDATE)
        focused = json.loads((REPORT/'linked-setter-full-6e0e159820b0-local.json').read_bytes())
        self.assertEqual(focused, dict(baseline=entry_hash_check.BASE, candidate=soak.CANDIDATE,
                         checks=3094, enabledChecks=1547, nodes=4541, hits=670, attempts=1874, guestBytes=1 << 30))

    def test_real_paired_clock(self):
        from tools.perf import paired_clock
        data = json.loads((REPORT/'linked-setter-pair-1920x1080-6e0e159820b0-local.json').read_bytes())
        report = paired_clock.evidence(data)
        for key, groups, attempts, merged, nodes in [
            ('ABBABAAB', 164, 245094, 162598, 1189592),
            ('BAABABBA', 176, 264164, 175833, 1296681)
        ]:
            self.assertEqual(report['cpu'][key]['groups'], groups)
            coverage = report['probeCoverage'][key]
            self.assertEqual((coverage['attempts'], coverage['merged'], coverage['nodes']),
                             (attempts, merged, nodes))
        data['summary']['probeCoverage']['ABBABAAB']['nodes'] += 1
        with self.assertRaisesRegex(ValueError, 'changed paired report'):
            paired_clock.evidence(data)

    def test_reference_route_and_fallback(self):
        name = trial.ORIGINAL
        call = 'return '+name+'(c,va,left,prev);'
        router = trial.ROUTER+'calls_region(...) {\n    '+call+'\n}\n'
        kernel = 'extern "C" {\n'+trial.route_engine.KERNEL+'\n    return 0;\n}\n}\n'
        body = trial.DEF+name+'''(...) {
    L_006d7510:
        hot_006d7510(c);
        if (c->eip==0x6dfe40u && !g_watch_len) {
            stack_zone_006dfe00(c,0x6dfe40u,left,prev);
        }
    L_006d7524:
        hot_006d7524(c);
        return true;
}
'''
        source = router+kernel+body
        code = trial.transform(source)
        self.assertIn(body, code)
        self.assertIn('if (route_enabled) return linked_zone(c,va,left,prev); '+call, code)
        self.assertEqual(code.count('route_runs+=route_enabled;'), 1)
        extra = code.split(trial.DEF+'linked_zone(', 1)[1]
        self.assertLess(extra.index('goto L_006d7524;'), extra.index('hot_006d7510(c);'))
        for marker in ('0x6dfe40u', 'L_006d7524:', 'stack_zone_006dfe00', call):
            with self.subTest(marker=marker), self.assertRaises(ValueError):
                trial.transform(source.replace(marker, 'changed'))
        with self.assertRaises(ValueError):
            trial.transform(code)

    def test_browser_instrumentation_and_counters(self):
        files = routes()
        profile = soak.pair.ini_soak.PROFILE
        files[profile] = ('text/javascript', (ROOT/profile[1:]).read_bytes)
        with TemporaryDirectory() as folder:
            prepare(Path(folder))
            soak.install(files, Path(folder), soak.MODE)
            runtime = files[soak.pair.lock_soak.RUNTIME][1]()
            self.assertIn(b'linked:()=>[w.linked_attempts()', runtime)
            subprocess.run(['node','--check','--input-type=module'],
                           input=files[soak.pair.SOAK][1](), check=True)
            self.assertIn(b'detail:rt.linked()', files[soak.pair.SOAK][1]())
        samples = fixture('source-fixed')
        for frame in samples[1:]:
            for row in frame['probes']:
                row.extend([5,3,17] if row[0] else [0,0,0])
        summary = soak.verify(samples, soak.MODE)
        for result in summary['probeCoverage'].values():
            self.assertEqual(result['nodesPerFrame'], 17)
        samples[1]['probes'][0][-1] = 1000
        with self.assertRaises(ValueError):
            soak.verify(samples, soak.MODE)

    @unittest.skipUnless((ROOT/'generated/post/regions.cpp').is_file() and
                         shutil.which('em++') and shutil.which('node'),
                         'requires the private post translation, emsdk and Node')
    def test_generated_call_and_loop_wasm(self):
        trial.run()


if __name__ == '__main__':
    unittest.main()
