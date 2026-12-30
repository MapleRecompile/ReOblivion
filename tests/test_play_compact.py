from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import play_compact as player


class CompactPlayer(unittest.TestCase):
    def test_default_and_legacy_player_commands_are_unrestricted(self):
        for args in [[],['--budget','balanced-audio']]:
            with patch('sys.argv',['player',*args]),patch.object(player,'player_env') as environment, \
                    patch.object(player.subprocess,'run') as run,patch('builtins.print') as output:
                environment.return_value.__enter__.return_value = {'REOBLIVION_PACKS':'build/packs'}
                player.main()
                self.assertEqual(run.call_args.args[0],['node','tools/play.mjs','8937'])
                self.assertTrue(output.call_args.args[0].endswith('/#unlimited-engine-io3-packed'))

    def test_simulated_server_budget(self):
        for budget,profile in [('balanced','balanced'),('balanced-audio','balanced-audio')]:
            with self.subTest(budget=budget),patch('sys.argv',['player','--simulate-budget',budget]), \
                 patch.object(player,'player_env') as environment,patch.object(player.subprocess,'run') as run, \
                 patch('builtins.print') as output:
                environment.return_value.__enter__.return_value = {}
                player.main()
                self.assertEqual(run.call_args.args[0],['node','tools/play.mjs','8937','--simulate-budget',budget])
                self.assertTrue(output.call_args.args[0].endswith(f'/#{profile}-engine-io3'))
                environment.return_value.__enter__.return_value = {'REOBLIVION_PACKS':'build/packs-sound'}
                player.main()
                self.assertTrue(output.call_args.args[0].endswith(f'/#{profile}-engine-io3-packed'))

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

    def test_scan_requires_exact_late_prefix_and_validates_remaining_objects(self):
        from tools.perf.reference_engine import rewrite
        prefix=dict(source='prefix.cpp',sha256=player.SCAN_PREFIX)
        driver=dict(source='driver.cpp',sha256='trial')
        valid=dict(latePrefix=True,objects=[driver,prefix])
        for changed in (dict(latePrefix=1),dict(latePrefix=False),dict(objects=[]),dict(objects=[None]),
                        dict(objects=[prefix,driver]),dict(objects=[prefix,prefix]),
                        dict(objects=[driver,dict(prefix,sha256='bad')])):
            with self.assertRaisesRegex(ValueError,'scan prefix'):
                player.scan_objects({**valid,**changed})
        with TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp)), \
                patch.object(player,'measured',side_effect=[{},valid]) as measured, \
                patch.object(player,'verify_visits') as verify,patch.object(player,'build_trial') as build, \
                patch.object(player,'private_scripts',side_effect=ValueError('no helper')):
            (Path(tmp)/'build').mkdir()
            with player.player_env(scan=True) as env:
                path=Path(env['REOBLIVION_PLAY_DISPATCH'])
                build.assert_called_once()
                self.assertEqual(build.call_args.args[0].resolve(),path)
                self.assertEqual(build.call_args.args[1:],(True,rewrite))
                self.assertEqual(build.call_args.kwargs,dict(late_prefix=True))
                self.assertEqual(measured.call_args.args[1],player.SCAN)
                verify.assert_called_once_with({},dict(latePrefix=True,objects=[driver]))
                self.assertNotIn('REOBLIVION_PLAY_SIDECAR',env)
                self.assertEqual(env['REOBLIVION_PLAY_BATCH'],'1')
            self.assertFalse(path.parent.exists())

    def test_scan_option_is_local_to_players_and_exclusive(self):
        import argparse
        common=argparse.ArgumentParser()
        player.add_modes(common)
        self.assertNotIn('--scan',common.format_help())
        self.assertNotIn('--cold-spike',common.format_help())
        self.assertNotIn('--zero-stos',common.format_help())
        self.assertNotIn('--lean-engine',common.format_help())
        self.assertNotIn('--states',common.format_help())
        self.assertNotIn('--inline-math',common.format_help())
        self.assertNotIn('--planes',common.format_help())
        self.assertNotIn('--lock-cache',common.format_help())
        self.assertNotIn('--merge-passes',common.format_help())
        self.assertNotIn('--async-music',common.format_help())
        self.assertNotIn('--short-distance',common.format_help())
        self.assertNotIn('--reduced-graphics',common.format_help())
        local=argparse.ArgumentParser(exit_on_error=False)
        player.add_modes(local,allow_scan=True)
        self.assertFalse(local.parse_args([]).short_distance)
        self.assertTrue(local.parse_args(['--lock-cache','--short-distance']).short_distance)
        with self.assertRaises(argparse.ArgumentError):
            local.parse_args(['--short-distance','--reduced-graphics'])
        with self.assertRaisesRegex(ValueError,'single graphics preset'):
            with player.player_env(short_distance=True,reduced_graphics=True):
                self.fail('accepted conflicting graphics presets')
        self.assertFalse(local.parse_args([]).lean_engine)
        self.assertFalse(local.parse_args([]).cold_spike)
        self.assertFalse(local.parse_args([]).zero_stos)
        self.assertFalse(local.parse_args([]).lock_cache)
        for mode in ('planes','inline-math','states','scan','lookup','virtual','setters'):
            with self.assertRaises(argparse.ArgumentError):
                local.parse_args(['--lock-cache','--'+mode])
        self.assertTrue(local.parse_args(['--scan']).scan)
        self.assertTrue(local.parse_args(['--states']).states)
        self.assertTrue(local.parse_args(['--inline-math']).inline_math)
        self.assertFalse(local.parse_args([]).planes)
        self.assertTrue(local.parse_args(['--planes']).planes)
        self.assertNotEqual(player.SCAN,player.PLANES)
        self.assertEqual(player.engine_hash(False,False,planes=True),player.PLANES)
        self.assertEqual(player.engine_hash(False,False,scan=True,planes=True),player.PLANES)
        for other in ('virtual','lookup','setters'):
            with self.assertRaisesRegex(ValueError,'single player variant'):
                player.engine_hash(**{'virtual':False,'lookup':False,other:True,'scan':True})
            with self.assertRaisesRegex(ValueError,'single player variant'):
                player.engine_hash(**{'virtual':False,'lookup':False,other:True,'planes':True})

    def test_lean_engine_only_accepts_the_scan_family(self):
        with patch.object(player,'measured') as measured:
            for mode in ({},dict(virtual=True),dict(lookup=True),dict(setters=True),dict(planes=True),dict(math=True)):
                for flags in (dict(lean_engine=True),dict(cold_spike=True),dict(lean_engine=True,cold_spike=True),
                              dict(zero_stos=True),dict(lean_engine=True,zero_stos=True)):
                    with self.subTest(mode=mode,flags=flags),self.assertRaisesRegex(ValueError,'requires --scan'):
                        with player.player_env(**flags,**mode):
                            self.fail('accepted incompatible engine')
            measured.assert_not_called()

    def test_cold_spike_rejects_mixed_driver_or_prefix(self):
        from tools.perf import cold_spike as cold
        driver=dict(source='driver.cpp',sha256=cold.COLD_DRIVER)
        prefix=dict(source='prefix.cpp',sha256=cold.COLD_PREFIX)
        trial=dict(latePrefix=True,objects=[driver,prefix])
        self.assertEqual(player.scan_objects(trial,cold_spike=True)['objects'],[driver])
        zero=dict(driver,sha256=player.ZERO_STOS_DRIVER)
        with self.assertRaisesRegex(ValueError,'cold spike driver'):
            player.scan_objects(trial,zero_stos=True)
        with self.assertRaisesRegex(ValueError,'cold spike driver'):
            player.scan_objects(dict(trial,objects=[zero,prefix]),cold_spike=True)
        with self.assertRaisesRegex(ValueError,'scan prefix'):
            player.scan_objects(dict(trial,objects=[zero,dict(prefix,sha256=player.SCAN_PREFIX)]),zero_stos=True)
        with self.assertRaisesRegex(ValueError,'scan prefix'):
            player.scan_objects(trial)
        for objects in ([driver,dict(prefix,sha256=player.SCAN_PREFIX)],[prefix],[driver,driver,prefix],
                        [driver,prefix,prefix],[dict(driver,sha256='wrong'),prefix]):
            with self.subTest(objects=objects),self.assertRaises(ValueError):
                player.scan_objects(dict(trial,objects=objects),cold_spike=True)

    def test_cold_spike_build_and_reuse_with_and_without_stripping(self):
        self.check_scan_build(True)

    def test_lean_copy_validates_scan_then_serves_only_the_private_output(self):
        self.check_scan_build(False)

    def test_zero_stos_build_and_reuse_with_and_without_stripping(self):
        self.check_scan_build(False,zero_stos=True)

    def check_scan_build(self,cold_spike,zero_stos=False):
        from tools.perf import cold_spike as cold,lean_engine as lean,reference_engine,zero_stos as zero
        flags=dict(cold_spike=cold_spike,zero_stos=zero_stos)
        if zero_stos:
            engine,module,base,reduced=zero,player,'ZERO_STOS','LEAN_ZERO_STOS'
            driver,prefix=player.ZERO_STOS_DRIVER,cold.COLD_PREFIX
        elif cold_spike:
            engine,module,base,reduced=cold,cold,'COLD','LEAN_COLD'
            driver,prefix=cold.COLD_DRIVER,cold.COLD_PREFIX
        else:
            engine,module,base,reduced=reference_engine,player,'SCAN','LEAN'
            driver,prefix='scan',player.SCAN_PREFIX
        output=b'\0asm\1\0\0\0'
        source=output+b'\0\5\4name'
        pin=sha256(source).hexdigest()
        original=dict(objects=[dict(source='driver.cpp',sha256='stack')])
        trial=dict(latePrefix=True,objects=[dict(source='driver.cpp',sha256=driver),
                                          dict(source='prefix.cpp',sha256=prefix)],
                   wasm=dict(path='oblivion.wasm',sha256=pin))
        measured=player.measured

        def candidate(path,*args,**kwargs):
            path.mkdir()
            (path/'oblivion.wasm').write_bytes(source)
            (path/'objects.json').write_text(json.dumps(trial))

        with TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp)), \
                patch.object(module,base,pin),patch.object(lean,base,pin), \
                patch.object(lean,reduced,sha256(output).hexdigest()), \
                patch.object(player,'measured',side_effect=lambda path,d: original if path==player.STACK else measured(path,d)), \
                patch.object(player,'build_trial',side_effect=candidate) as build, \
                patch.object(player,'private_scripts',return_value='helper'):
            root=Path(tmp)/'build'
            root.mkdir()
            saved=root/'saved'
            candidate(saved)
            for mode in ('scan','states','inline','lock_cache'):
                for strip in (False,True):
                    reuse=None if mode=='scan' else saved
                    with self.subTest(mode=mode,strip=strip),player.player_env(
                            reuse,lean_engine=strip,**flags,**{mode:True}) as env:
                        path=Path(env['REOBLIVION_PLAY_DISPATCH'])
                        if strip:
                            self.assertEqual(path.name,'lean')
                        self.assertEqual((path/'oblivion.wasm').read_bytes(),output if strip else source)
                        self.assertEqual(env.get('REOBLIVION_PLAY_LOCK_CACHE'),'1' if mode=='lock_cache' else None)
                        if not reuse:
                            self.assertEqual(build.call_args.args[1:],(True,engine.rewrite))
                            self.assertEqual(build.call_args.kwargs,dict(late_prefix=True))
                    self.assertEqual(list(root.iterdir()),[saved])
            self.assertEqual(build.call_count,2)
            self.assertEqual((saved/'oblivion.wasm').read_bytes(),source)
            with self.assertRaisesRegex(ValueError,'unexpected reference module'):
                with player.player_env(saved,scan=True,cold_spike=not cold_spike):
                    self.fail('reused the wrong scan engine')
            with patch.object(lean,'strip_build',side_effect=lambda src,dest: candidate(dest)):
                with self.assertRaisesRegex(ValueError,'unexpected reference module'):
                    with player.player_env(saved,scan=True,lean_engine=True,**flags):
                        self.fail('served an unstripped copy')
            with patch.object(lean,'strip_build') as strip:
                if cold_spike or zero_stos:
                    (saved/'objects.json').write_text(json.dumps(dict(trial,postLink={})))
                    with self.assertRaisesRegex(ValueError,'original cold spike'):
                        with player.player_env(saved,scan=True,lean_engine=True,**flags):
                            self.fail('used a post-link build as an original')
                trial['objects'][0]['sha256']='stack'
                (saved/'objects.json').write_text(json.dumps(trial))
                with self.assertRaisesRegex(ValueError,'cold spike driver' if cold_spike or zero_stos else 'only driver.cpp'):
                    with player.player_env(saved,scan=True,lean_engine=True,**flags):
                        self.fail('reused an unverified engine')
                strip.assert_not_called()
            self.assertEqual(list(root.iterdir()),[saved])

    def test_planes_selects_the_matching_late_prefix_and_private_scripts(self):
        from tools.perf.plane_engine import rewrite
        driver=dict(source='driver.cpp',sha256='trial')
        prefix=dict(source='prefix.cpp',sha256=player.SCAN_PREFIX)
        scan=dict(latePrefix=True,objects=[driver,prefix])
        # Pin the late-linked engine, not the earlier in-driver experiment.
        self.assertEqual(player.PLANES,'3f73b7b18a8fae92ed0e44f93c4fb5559bbc0a6626249050164ee667733aaaf5')
        self.assertEqual(player.PLANE_PREFIX,'fe65b777d3b1ffdcfe45ceb500eebac6c5385af9f54ec9a14bf6a9473c5a92b4')
        planes=dict(scan,objects=[driver,dict(prefix,sha256=player.PLANE_PREFIX)])
        stripped=dict(scan,objects=[driver])
        with TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp)), \
                patch.object(player,'build_trial') as build, \
                patch.object(player,'measured',side_effect=[{},planes,{},scan]) as measured, \
                patch.object(player,'verify_visits') as verify, \
                patch.object(player,'private_scripts',return_value='plane-helper') as scripts:
            self.assertEqual(player.scan_objects(scan),stripped)
            self.assertEqual(player.scan_objects(planes,planes=True),stripped)
            with self.assertRaises(ValueError):
                player.scan_objects(planes)
            with self.assertRaises(ValueError):
                player.scan_objects(scan,planes=True)
            (Path(tmp)/'build').mkdir()
            with player.player_env(planes=True) as env:
                path=Path(env['REOBLIVION_PLAY_DISPATCH'])
                build.assert_called_once()
                self.assertEqual(build.call_args.args[0].resolve(),path)
                self.assertIs(build.call_args.args[1],True)
                generate=build.call_args.args[2]
                self.assertIs(generate.func,rewrite)
                self.assertEqual(generate.keywords,dict(late=True))
                self.assertEqual(build.call_args.kwargs,dict(late_prefix=True))
                self.assertEqual(measured.call_args.args[1],player.PLANES)
                verify.assert_called_once_with({},stripped)
                self.assertIs(scripts.call_args.kwargs['planes'],True)
                self.assertEqual(env['REOBLIVION_PLAY_SIDECAR'],'plane-helper')
            self.assertFalse(path.parent.exists())
            # A supplied build must pass the same prefix check before a
            # second helper can be prepared.
            with self.assertRaisesRegex(ValueError,'scan prefix'):
                with player.player_env(Path(tmp),planes=True):
                    self.fail('accepted a reference-only prefix')
            build.assert_called_once()
            scripts.assert_called_once()

    def test_planes_cli_passes_the_selection_to_the_player(self):
        with patch('sys.argv',['player','--planes','--merge-passes']),patch.object(player,'player_env') as session, \
                patch.object(player.subprocess,'run'):
            player.main()
            self.assertIs(session.call_args.kwargs['planes'],True)
            self.assertIs(session.call_args.kwargs['merge_passes'],True)

    def test_store_pair_checks_full_input_and_private_release(self):
        from tools.perf import cold_spike, compose_cold, store_release
        base=compose_cold.COMBINED_TRANSFORM
        driver=dict(source='driver.cpp',sha256=compose_cold.COMBINED_TRANSFORM_DRIVER)
        prefix=dict(source='prefix.cpp',sha256=cold_spike.COLD_PREFIX)
        original=dict(objects=[dict(source='driver.cpp',sha256='stack')])
        trial=dict(latePrefix=True,objects=[driver,prefix],wasm=dict(path='oblivion.wasm',sha256=base))
        with TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp).resolve()), \
                patch.object(player,'private_scripts',return_value='helper'), \
                patch.object(player,'measured',side_effect=[original,trial,{},original,dict(trial,postLink={})]) as measure, \
                patch.object(store_release,'release') as release,patch.object(player.subprocess,'run') as run, \
                patch('sys.argv',['player','--build','saved','--lock-cache','--lean-engine','--combined-transform','--store-pair']):
            (Path(tmp)/'build').mkdir()
            player.main()
            output=Path(run.call_args.kwargs['env']['REOBLIVION_PLAY_DISPATCH'])
            self.assertEqual(output.name,'lean')
            self.assertFalse(output.parent.exists())
            self.assertEqual(run.call_args.kwargs['env']['REOBLIVION_ENGINE_PARENT'], str(Path('saved').resolve()))
            release.assert_called_once_with(Path('saved'),output)
            self.assertEqual(measure.call_args_list[1].args,(Path('saved'),base))
            self.assertEqual(measure.call_args_list[2].args,(output,store_release.LEAN))
            with self.assertRaisesRegex(ValueError,'original cold spike'):
                player.main()
            self.assertEqual(release.call_count,1)
            self.assertEqual(run.call_count,1)

    def test_object_chain_uses_its_own_driver_with_list_prefix(self):
        from tools.perf import compose_cold, list_miss, object_list, store_release
        driver=dict(source='driver.cpp',sha256=object_list.DRIVER)
        prefix=dict(source='prefix.cpp',sha256=list_miss.PREFIX)
        original=dict(objects=[dict(source='driver.cpp',sha256='stack')])
        trial=dict(latePrefix=True,objects=[driver,prefix],wasm=dict(path='oblivion.wasm',sha256=object_list.FULL))
        with self.assertRaisesRegex(ValueError,'--object-chain requires'):
            player.engine_hash(False,False,scan=True,combined_transform=True,lean_engine=True,store_pair=True,object_chain=True)
        with self.assertRaisesRegex(ValueError,'cold spike driver'):
            player.scan_objects(trial,combined_transform=True,list_miss=True)
        old=dict(driver,sha256=compose_cold.COMBINED_TRANSFORM_DRIVER)
        with self.assertRaisesRegex(ValueError,'cold spike driver'):
            player.scan_objects(dict(trial,objects=[old,prefix]),combined_transform=True,list_miss=True,object_chain=True)
        for extra in ([],['--build','saved']):
            flags=['player','--lock-cache','--lean-engine','--combined-transform','--store-pair',
                   '--list-miss','--object-chain',*extra]
            with self.subTest(extra=extra),TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp).resolve()), \
                    patch.object(player,'private_scripts',return_value='helper'),patch.object(player,'build_trial') as build, \
                    patch.object(player,'measured',side_effect=[original,trial,{}]) as measure, \
                    patch.object(store_release,'release') as release,patch.object(player.subprocess,'run') as run, \
                    patch('sys.argv',flags):
                (Path(tmp)/'build').mkdir()
                player.main()
                env=run.call_args.kwargs['env']
                output=Path(env['REOBLIVION_PLAY_DISPATCH'])
                parent=Path('saved') if extra else output.parent/'candidate'
                if extra:
                    build.assert_not_called()
                else:
                    build.assert_called_once_with(parent,True,object_list.rewrite,late_prefix=True)
                self.assertEqual(env['REOBLIVION_ENGINE_PARENT'],str(parent.resolve()))
                release.assert_called_once_with(parent,output,list_miss=True,object_chain=True)
                self.assertEqual(measure.call_args_list[1].args,(parent,object_list.FULL))
                self.assertEqual(measure.call_args_list[2].args,(output,object_list.LEAN))

    def test_lean_cli_passes_the_selection_to_the_player(self):
        with patch('sys.argv',['player','--lock-cache','--lean-engine','--cold-spike']),patch.object(player,'player_env') as session, \
                patch.object(player.subprocess,'run'):
            player.main()
            self.assertTrue(session.call_args.kwargs['lean_engine'])
            self.assertTrue(session.call_args.kwargs['cold_spike'])
            self.assertFalse(session.call_args.kwargs['zero_stos'])
            self.assertTrue(session.call_args.kwargs['lock_cache'])
        with patch('sys.argv',['player','--scan','--zero-stos']),patch.object(player,'player_env') as session, \
                patch.object(player.subprocess,'run'):
            player.main()
            self.assertTrue(session.call_args.kwargs['zero_stos'])

    def test_merge_and_async_music_are_opt_in_and_independent_of_sidecar(self):
        flag='REOBLIVION_PLAY_MERGE_PASSES'
        music='REOBLIVION_PLAY_ASYNC_MUSIC'
        resume='REOBLIVION_PLAY_MUSIC_RESUME'
        timer='REOBLIVION_PLAY_MUSIC_TIMER'
        shared='REOBLIVION_PLAY_SHARED_MUSIC'
        reduced='REOBLIVION_PLAY_REDUCED_GRAPHICS'
        short='REOBLIVION_PLAY_SHORT_DISTANCE'
        light='REOBLIVION_PLAY_REDUCED_LIGHTING'
        paths='REOBLIVION_PLAY_BACKGROUND_PATHING'
        with TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp)), \
                patch.dict(player.os.environ,{flag:'1',music:'1',resume:'1',timer:'1',shared:'1',reduced:'0',short:'0',paths:'1',light:'1'}),patch.object(player,'measured') as measured, \
                patch.object(player,'verify_visits'),patch.object(player.subprocess,'run') as run, \
                patch.object(player,'private_scripts',side_effect=['helper',ValueError('bad helper')]) as scripts:
            (Path(tmp)/'build').mkdir()
            for options,digest,helper in [([],player.COMPACT,None),(['--merge-passes'],player.COMPACT,None),
                                          (['--async-music'],player.COMPACT,None),
                                          (['--music-resume'],player.COMPACT,None),
                                          (['--music-timer'],player.COMPACT,None),
                                          (['--shared-music'],player.COMPACT,None),
                                          (['--shared-music','--music-timer','--async-music'],player.COMPACT,None),
                                          (['--music-resume','--music-timer'],player.COMPACT,None),
                                          (['--reduced-graphics'],player.COMPACT,None),
                                          (['--short-distance'],player.COMPACT,None),
                                          (['--background-pathing'],player.COMPACT,None),
                                          (['--reduced-lighting'],player.COMPACT,None),
                                          (['--reduced-lighting','--short-distance','--background-pathing'],player.COMPACT,None),
                                          (['--merge-passes','--async-music','--music-resume','--lookup','--sidecar'],player.LOOKUP,'helper'),
                                          (['--merge-passes','--async-music','--math'],player.COMPACT,None)]:
                with self.subTest(options=options),patch('sys.argv',['player','--build',tmp,*options]):
                    player.main()
                    env=run.call_args.kwargs['env']
                    self.assertEqual(env.get(flag),'1' if '--merge-passes' in options else None)
                    self.assertEqual(env.get(light),'1' if '--reduced-lighting' in options else None)
                    self.assertEqual(env.get(paths),'1' if '--background-pathing' in options else None)
                    self.assertEqual(env.get(short),'1' if '--short-distance' in options else None)
                    self.assertEqual(env.get(reduced),'1' if '--reduced-graphics' in options or '--short-distance' in options else None)
                    self.assertEqual((player.os.environ[reduced],player.os.environ[short]),('0','0'))
                    self.assertEqual(env.get(shared),'1' if '--shared-music' in options else None)
                    self.assertEqual(env.get(timer),'1' if {'--shared-music','--music-timer'} & set(options) else None)
                    self.assertEqual(env.get(resume),'1' if {'--shared-music','--music-timer','--music-resume'} & set(options) else None)
                    if '--async-music' in options:
                        self.assertEqual(env[music],'1')
                    else:
                        self.assertNotIn(music,env)
                    self.assertEqual(player.os.environ[music],'1')
                    self.assertEqual(env.get('REOBLIVION_PLAY_SIDECAR'),helper)
                    self.assertEqual(measured.call_args.args[1],digest)
            self.assertEqual(scripts.call_count,2)
            self.assertFalse(any((Path(tmp)/'build').iterdir()))

    def test_lock_cache_uses_scan_and_sets_flag_only_after_helper_validation(self):
        flag='REOBLIVION_PLAY_LOCK_CACHE'
        trial=dict(latePrefix=True,objects=[dict(source='prefix.cpp',sha256=player.SCAN_PREFIX)])
        with TemporaryDirectory() as tmp,patch.object(player,'ROOT',Path(tmp)), \
                patch.dict(player.os.environ,{flag:'1'}),patch.object(player,'measured',return_value=trial) as measured, \
                patch.object(player,'verify_visits'),patch.object(player.subprocess,'run') as run, \
                patch.object(player,'private_scripts',side_effect=['locks',ValueError('bad helper'),'inline']) as scripts:
            (Path(tmp)/'build').mkdir()
            with self.assertRaisesRegex(ValueError,'single player variant'):
                with player.player_env(planes=True,lock_cache=True):
                    self.fail('accepted incompatible engines')
            for mode,helper in [('--lock-cache','locks'),('--lock-cache',None),('--inline-math','inline')]:
                args=['player','--build',tmp,mode,'--merge-passes','--async-music']
                with self.subTest(helper=helper),patch('sys.argv',args):
                    player.main()
                    self.assertEqual(measured.call_args.args[1],player.SCAN)
                    self.assertTrue(scripts.call_args.kwargs['inline'])
                    self.assertEqual(scripts.call_args.kwargs['lock_cache'],mode=='--lock-cache')
                    env=run.call_args.kwargs['env']
                    self.assertEqual(env.get(flag),'1' if helper=='locks' else None)
                    self.assertEqual(env.get('REOBLIVION_PLAY_SIDECAR'),helper)
                    self.assertEqual(env['REOBLIVION_PLAY_MERGE_PASSES'],'1')
                    self.assertEqual(env['REOBLIVION_PLAY_ASYNC_MUSIC'],'1')
            self.assertFalse(any((Path(tmp)/'build').iterdir()))

    def test_scan_private_runtime_requires_one_math_activation(self):
        from tools.perf import reference_batch,state_batch,inline_math,lock_cache
        self.assertEqual(player.helper_for(lock_cache=True,inline=True),(lock_cache.prepare,lock_cache.DIGEST))
        self.assertEqual(player.helper_for(inline=True),(inline_math.prepare,inline_math.DIGEST))
        self.assertEqual(player.helper_for(states=True),(state_batch.prepare,state_batch.DIGEST))
        self.assertEqual(player.helper_for(scan=True),(reference_batch.prepare,reference_batch.DIGEST))

        def prepare(host):
            scripts=host/'web/host'
            scripts.mkdir(parents=True)
            for name in ('runtime','locals','startup'):
                (scripts/(name+'.mjs')).write_text(runtime if name=='runtime' else '')
            (scripts/'critical.mjs').write_text(critical)
            return b'helper'

        with TemporaryDirectory() as tmp,patch.object(player,'helper_for',
                return_value=(prepare,sha256(b'helper').hexdigest())) as helper:
            session=Path(tmp)
            critical='unchanged'
            for copies in (0,2):
                runtime='sidecarActive:!!candidate,'+'mathBatch(true);'*copies
                with self.assertRaisesRegex(ValueError,'math activation'):
                    player.private_scripts(session,scan=True)
                self.assertFalse((session/'scalar-scripts.json').exists())
            runtime='sidecarActive:!!candidate,mathBatch(true);'
            with self.assertRaisesRegex(ValueError,'state activation'):
                player.private_scripts(session,states=True)
            runtime+='function stateBatch(on) {}'
            with TemporaryDirectory() as other:
                player.private_scripts(Path(other),states=True)
                enhanced=json.loads((Path(other)/'scalar-scripts.json').read_bytes())['runtime']
                self.assertIn('scanBatch(true);\n    stateBatch(true);',enhanced)
                self.assertIn('continuousBatch:!!candidate,',enhanced)
            with self.assertRaisesRegex(ValueError,'inline activation'):
                player.private_scripts(session,inline=True)
            with self.assertRaisesRegex(ValueError,'inline activation'):
                player.private_scripts(session,planes=True)
            runtime+='function inlineMathBatch(on) {}'
            for planes in (False,True):
                with TemporaryDirectory() as other:
                    player.private_scripts(Path(other),inline=not planes,planes=planes)
                    self.assertIs(helper.call_args.kwargs['inline'],True)
                    bundle=json.loads((Path(other)/'scalar-scripts.json').read_bytes())
                    self.assertNotIn('critical',bundle)
                    enhanced=bundle['runtime']
                    for name in ('scan','state','math','inlineMath'):
                        self.assertEqual(enhanced.count(name+'Batch(true);'),1)
                    self.assertEqual(enhanced.count('w.plane_select(1);'),int(planes))
                    self.assertIn('continuousBatch:!!candidate,',enhanced)
            with self.assertRaisesRegex(ValueError,'lock provider'):
                player.private_scripts(session,lock_cache=True)
            critical='function lockProvider(module) {}'
            with self.assertRaisesRegex(ValueError,'lock activation'):
                player.private_scripts(session,lock_cache=True)
            runtime+='function lockBatch(on) {}'
            with TemporaryDirectory() as other:
                player.private_scripts(Path(other),lock_cache=True)
                bundle=json.loads((Path(other)/'scalar-scripts.json').read_bytes())
                self.assertEqual(bundle['critical'],critical)
                self.assertIn('inlineMathBatch(true);\n    lockBatch(true);',bundle['runtime'])
                self.assertNotIn('plane_select',bundle['runtime'])
            player.private_scripts(session,scan=True)
            code=json.loads((session/'scalar-scripts.json').read_bytes())['runtime']
            self.assertIn('continuousBatch:!!candidate,',code)
            self.assertRegex(code,r'mathBatch\(true\);\s*scanBatch\(true\);')
