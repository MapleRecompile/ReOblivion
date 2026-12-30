import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.analyze.pe import REPORT
from tools.perf import cold_spike, compose_cold, list_miss as trial, outdoor_engine
from tools.perf import play_compact as player, store_release


class ListMiss(unittest.TestCase):
    def test_only_after_existing_guard(self):
        code = trial.ROUTER+'\n'+trial.GUARD+'\n    switch (va>>9) {\n    default: return false;\n    }\n}'
        changed = trial.transform(code)
        self.assertIn(trial.GUARD+'\n    if (va==0x467c50u && list_miss(c,left,prev))', changed)
        self.assertEqual(changed.count('switch (va>>9)'), 1)
        for invalid in (code+code, code.replace(trial.GUARD, ''), changed):
            with self.assertRaisesRegex(ValueError,'cold router'):
                trial.transform(invalid)

    def test_private_variant(self):
        self.assertEqual(outdoor_engine.ENGINES['list-miss'], trial.LEAN)
        for option in ({}, dict(combined_transform=True, lean_engine=True)):
            with self.assertRaisesRegex(ValueError,'--list-miss requires'):
                player.engine_hash(False, False, False, True, list_miss=True, **option)
        driver = dict(source='driver.cpp',sha256=compose_cold.COMBINED_TRANSFORM_DRIVER)
        prefix = dict(source='prefix.cpp',sha256=trial.PREFIX)
        original = dict(objects=[dict(source='driver.cpp',sha256='stack')])
        build = dict(latePrefix=True,objects=[driver,prefix],wasm=dict(path='oblivion.wasm',sha256=trial.FULL))
        with self.assertRaisesRegex(ValueError, 'scan prefix'):
            player.scan_objects(build, combined_transform=True)
        with self.assertRaisesRegex(ValueError, 'scan prefix'):
            player.scan_objects(dict(build,objects=[driver,dict(prefix,sha256=cold_spike.COLD_PREFIX)]),
                                combined_transform=True,list_miss=True)
        flags = ['player','--build','saved','--lock-cache','--lean-engine','--combined-transform',
                 '--store-pair','--list-miss']
        with TemporaryDirectory() as tmp, patch.object(player,'ROOT',Path(tmp).resolve()), \
                patch.object(player,'private_scripts',return_value='helper'), \
                patch.object(player,'measured',side_effect=[original,build,{}]) as measure, \
                patch.object(store_release,'release') as release, patch.object(player.subprocess,'run') as run, \
                patch('sys.argv',flags):
            (Path(tmp)/'build').mkdir()
            player.main()
            env = run.call_args.kwargs['env']
            output = Path(env['REOBLIVION_PLAY_DISPATCH'])
            self.assertEqual(env['REOBLIVION_ENGINE_PARENT'], str(Path('saved').resolve()))
            self.assertFalse(output.parent.exists())
            release.assert_called_once_with(Path('saved'),output,list_miss=True)
            self.assertEqual(measure.call_args_list[1].args,(Path('saved'),trial.FULL))
            self.assertEqual(measure.call_args_list[2].args,(output,trial.LEAN))

    def test_combined_release(self):
        loop = json.loads((REPORT/'list-miss-loop-7059923b76d0-local.json').read_bytes())
        guards = json.loads((REPORT/'list-miss-lean-entries-7059923b76d0-local.json').read_bytes())
        self.assertEqual(loop['baseline'], store_release.LEAN)
        self.assertEqual(guards['baseline'], compose_cold.COMBINED_TRANSFORM)
        for row in (loop, guards):
            self.assertEqual(row['candidate'], trial.LEAN)
            self.assertEqual(row['guestBytes'], 1 << 30)
        self.assertEqual((loop['checks'],loop['traps'],loop['resumes']), (28701,204,13821))
        self.assertEqual(loop['bench']['misses'], 71666)
        self.assertEqual((guards['checks'],guards['traps'],guards['routes']), (2968,2636,88))
        self.assertEqual(sum(r['checks'] for r in guards['results']), 100360)
        self.assertTrue(all(not r['mismatches'] for r in guards['results']))

    def test_previous_store_cache(self):
        first, final = [json.loads((REPORT/name).read_bytes()) for name in (
            'list-miss-stream-f358545cc792-local.json',
            'list-miss-stream-7059923b76d0-local.json')]
        self.assertEqual(first['previous'], final['previous'])
        self.assertEqual(final['previous']['sha'], store_release.LEAN)
        self.assertEqual(final['previousParent'], compose_cold.COMBINED_TRANSFORM)
        self.assertEqual(final['parent'], trial.FULL)
        self.assertEqual(final['anchored']['sha'], trial.LEAN)
        for row, reused, fetched in ((first,7,13277814),(final,112,303302)):
            self.assertEqual(row['anchored']['blocks'], 115)
            self.assertEqual(row['anchored']['reusable'], reused)
            self.assertEqual(row['load']['upgrade']['changed']['requested'], fetched)
            self.assertEqual(row['load']['warm']['requested'], 18306)
            self.assertEqual(row['load']['warm']['ranges'], 0)
        self.assertEqual(final['load']['cold']['requested'], 16251301)
