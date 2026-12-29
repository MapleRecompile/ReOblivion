from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import play_compact as player


class CompactPlayer(unittest.TestCase):
    def test_shutdown_cleans_only_a_private_build(self):
        with TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp)), \
             patch.object(player,'measured',return_value={'objects':[]}), \
             patch.object(player,'verify_visits') as verify,patch.object(player,'build_trial') as build:
            root=Path(tmp)/'build'
            root.mkdir()
            saved=root/'mine'
            saved.mkdir()
            with self.assertRaises(KeyboardInterrupt):
                with player.player_env() as env:
                    path=Path(env['REOBLIVION_PLAY_DISPATCH'])
                    self.assertEqual(path,build.call_args.args[0].resolve())
                    self.assertEqual(env['REOBLIVION_PLAY_BATCH'],'1')
                    self.assertEqual(Path(env['REOBLIVION_PREVIOUS_DISPATCH']),player.STACK)
                    self.assertFalse(build.call_args.args[1])
                    self.assertEqual(build.call_args.args[2].keywords,
                                     dict(compact=True,direct=True,inline_shared=True))
                    path.mkdir()
                    (path/'test').write_text('session')
                    raise KeyboardInterrupt
            self.assertFalse(path.parent.exists())
            with player.player_env(saved) as env:
                self.assertEqual(Path(env['REOBLIVION_PLAY_DISPATCH']),saved.resolve())
            self.assertEqual(list(root.iterdir()),[saved])
            self.assertEqual(verify.call_count,2)
            build.assert_called_once()

    def test_failed_validation_never_starts_a_server(self):
        with patch.object(player,'measured',side_effect=ValueError('wrong build')), \
             patch.object(player.subprocess,'run') as run,patch('sys.argv',['player']):
            with self.assertRaisesRegex(ValueError,'wrong build'):
                player.main()
            run.assert_not_called()

    def test_virtual_session_selects_only_the_pinned_virtual_build(self):
        with TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp)), \
             patch.object(player,'measured',return_value={'objects':[]}) as measure, \
             patch.object(player,'verify_visits'),patch.object(player,'build_trial') as build:
            (Path(tmp)/'build').mkdir()
            with player.player_env(virtual=True) as env:
                self.assertNotEqual(player.VIRTUAL,player.COMPACT)
                self.assertRegex(player.VIRTUAL,r'^[a-f0-9]{64}$')
                self.assertEqual(measure.call_args.args[1],player.VIRTUAL)
                self.assertEqual(build.call_args.args[2].keywords,
                    dict(virtual=True,direct=True,inline_shared=True,anchor_indices=True))
                self.assertNotIn('REOBLIVION_PLAY_SIDECAR',env)
                self.assertEqual(env['REOBLIVION_PLAY_BATCH'],'1')
            self.assertFalse(any((Path(tmp)/'build').iterdir()))

    def test_lookup_uses_the_clean_single_entry_and_the_correct_digest(self):
        from tools.perf.virtual_lookup import rewrite
        with self.assertRaisesRegex(ValueError,'single player variant'):
            player.engine_hash(True,True)
        with TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp)), \
             patch.object(player,'measured',return_value={'objects':[]}) as measure, \
             patch.object(player,'verify_visits'),patch.object(player,'build_trial') as build:
            (Path(tmp)/'build').mkdir()
            with player.player_env(lookup=True) as env:
                self.assertEqual(len({player.VIRTUAL,player.COMPACT,player.LOOKUP}),3)
                self.assertEqual(measure.call_args.args[1],player.LOOKUP)
                self.assertIs(build.call_args.args[2],rewrite)
                self.assertFalse(build.call_args.args[1])
                self.assertEqual(env['REOBLIVION_PLAY_BATCH'],'1')
            self.assertFalse(any((Path(tmp)/'build').iterdir()))

    def test_continuous_requests_helper_and_keeps_fallback_on_validation_error(self):
        marker='sidecarActive:!!candidate,'
        self.assertEqual(player.continuous_runtime(marker),marker+'continuousBatch:!!candidate,')
        for bad in ('',marker*2):
            with self.assertRaises(ValueError):
                player.continuous_runtime(bad)
        with TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp)), \
             patch.object(player,'measured',return_value={'objects':[]}), \
             patch.object(player,'verify_visits'),patch.object(player,'private_scripts') as scripts:
            (Path(tmp)/'build').mkdir()
            scripts.side_effect=ValueError('test digest mismatch')
            with player.player_env(Path(tmp),continuous=True) as env:
                self.assertIs(scripts.call_args.args[1],True)
                self.assertNotIn('REOBLIVION_PLAY_SIDECAR',env)
                self.assertEqual(env['REOBLIVION_PLAY_BATCH'],'1')
            self.assertFalse(any((Path(tmp)/'build').iterdir()))

    def test_setters_use_verified_standalone_rewrite_and_no_other_engine(self):
        from tools.perf.virtual_setter import rewrite
        for flags in ((True,False),(False,True)):
            with self.assertRaisesRegex(ValueError,'single player variant'):
                player.engine_hash(*flags,setters=True)
        with TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp)), \
             patch.object(player,'measured',return_value={'objects':[]}) as measure, \
             patch.object(player,'verify_visits'),patch.object(player,'build_trial') as build:
            (Path(tmp)/'build').mkdir()
            with player.player_env(setters=True) as env:
                self.assertIs(build.call_args.args[2],rewrite)
                self.assertIs(build.call_args.args[1],False)
                self.assertEqual(measure.call_args.args[1],player.SETTERS)
                self.assertNotIn('REOBLIVION_PLAY_SIDECAR',env)
            self.assertFalse(any((Path(tmp)/'build').iterdir()))
