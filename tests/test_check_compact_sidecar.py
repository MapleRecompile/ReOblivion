import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import Mock, patch

from tools.perf import check_compact_sidecar as probe


class CompactGraphics(unittest.TestCase):
    def run_probe(self,enabled,profile,changed=None,*,async_music=False,music_resume=False,music_timer=False,shared_music=False,reduced_graphics=False,short_distance=False,
                  background_pathing=False,reduced_lighting=False):
        def get(path):
            if path=='/profile':
                return json.dumps({'batchPoll':True,**profile}).encode()
            source=(probe.ROOT/path[1:]).read_bytes()
            return source+b'\n' if changed==path else source

        with TemporaryDirectory() as tmp:
            host=Path(tmp)
            (host/'web/gpu').mkdir(parents=True)
            probe.check_graphics(get,host,enabled,async_music=async_music,music_resume=music_resume,music_timer=music_timer,shared_music=shared_music,
                                 reduced_graphics=reduced_graphics,short_distance=short_distance,
                                 background_pathing=background_pathing,reduced_lighting=reduced_lighting)

    def test_lighting_requires_the_opt_in_from_profile_and_launcher(self):
        self.run_probe(False, {'reducedLighting':True}, reduced_lighting=True)
        for wrong in ({}, {'reducedLighting':1}, {'reducedLighting':'true'}):
            with self.assertRaises(ValueError):
                self.run_probe(False, wrong, reduced_lighting=True)
        with self.assertRaises(ValueError):
            self.run_probe(False, {'reducedLighting':True})

    def test_background_pathing_is_independent_and_explicit(self):
        self.run_probe(False, {'backgroundPathing':True}, background_pathing=True)
        for profile in ({}, {'backgroundPathing':1}, {'backgroundPathing':'true'}):
            with self.assertRaisesRegex(ValueError, 'wrong background pathing'):
                self.run_probe(False, profile, background_pathing=True)
        with self.assertRaisesRegex(ValueError, 'wrong background pathing'):
            self.run_probe(False, {'backgroundPathing':True})

    def test_short_distance_requires_both_flags_and_explicit_selection(self):
        profile={'reducedGraphics':True,'shortDistance':True}
        self.run_probe(False,profile,short_distance=True)
        with self.assertRaisesRegex(ValueError,'wrong distance preset'):
            self.run_probe(False,profile,reduced_graphics=True)
        for wrong in ({'shortDistance':True},{'reducedGraphics':True},dict(profile,shortDistance=1)):
            with self.assertRaisesRegex(ValueError,'wrong .* preset'):
                self.run_probe(False,wrong,short_distance=True)
        with self.assertRaisesRegex(ValueError,'single graphics preset'):
            probe.check(short_distance=True,reduced_graphics=True)

    def test_reduced_graphics_only_when_requested(self):
        self.run_probe(False,{'reducedGraphics':True},reduced_graphics=True)
        for value in (0,1,False,'1',None):
            with self.assertRaisesRegex(ValueError,'wrong graphics preset'):
                self.run_probe(False,{'reducedGraphics':value},reduced_graphics=True)
        with self.assertRaisesRegex(ValueError,'wrong graphics preset'):
            self.run_probe(False,{'reducedGraphics':True})
        with self.assertRaisesRegex(ValueError,'changed profile service'):
            self.run_probe(False,{'reducedGraphics':True},'/web/vfs/profile.mjs',reduced_graphics=True)

    def test_submissions_match_the_served_profile_in_both_modes(self):
        self.run_probe(False,{})
        self.run_probe(True,{'mergePasses':True})

    def test_only_explicit_boolean_true_enables_merging_and_default_is_absent(self):
        for flag in (None,False,True,1,'true'):
            with self.assertRaisesRegex(ValueError,'render pass policy'):
                self.run_probe(False,{'mergePasses':flag})
            if flag is not True:
                with self.assertRaisesRegex(ValueError,'render pass policy'):
                    self.run_probe(True,{'mergePasses':flag})
        with self.assertRaisesRegex(ValueError,'render pass policy'):
            self.run_probe(True,{})
        with self.assertRaisesRegex(ValueError,'batch disabled'):
            self.run_probe(True,dict(batchPoll=False,mergePasses=True))

    def test_worker_and_renderer_must_be_the_deployed_sources(self):
        for path in ('/web/play-worker.mjs','/web/gpu/display.mjs','/web/gpu/programmable.mjs'):
            with self.assertRaisesRegex(ValueError,'changed'):
                self.run_probe(True,{'mergePasses':True},path)

    def test_buffered_timer_requires_both_profile_flags(self):
        profile={'musicResume':True,'musicTimer':True}
        self.run_probe(False,profile,music_timer=True)
        with self.assertRaisesRegex(ValueError,'music timer policy'):
            self.run_probe(False,profile,music_resume=True)
        with self.assertRaisesRegex(ValueError,'music timer policy'):
            self.run_probe(False,dict(profile,musicTimer=1),music_timer=True)
        with self.assertRaisesRegex(ValueError,'music resume policy'):
            self.run_probe(False,{'musicTimer':True},music_timer=True)

    def test_shared_music_verifies_page_and_worker_isolation(self):
        policies={'Cross-Origin-Opener-Policy':'same-origin','Cross-Origin-Embedder-Policy':'require-corp'}
        for path in ('/','/web/play-worker.mjs','/web/page-worker.mjs'):
            for enabled in (True,False):
                response=Mock()
                response.getheader.side_effect=(policies if enabled else {}).get
                probe.check_isolation(response,path,enabled)
                with self.assertRaisesRegex(ValueError,'Cross-Origin'):
                    probe.check_isolation(response,path,not enabled)
            for name in policies:
                response.getheader.side_effect={**policies,name:'unsafe-none'}.get
                with self.assertRaisesRegex(ValueError,name):
                    probe.check_isolation(response,path,True)

    def test_shared_music_requires_timer_resume_and_matching_helpers(self):
        profile=dict(sharedMusic=True,musicTimer=True,musicResume=True)
        self.run_probe(False,profile,shared_music=True)
        for key in profile:
            with self.assertRaisesRegex(ValueError,'policy'):
                self.run_probe(False,{**profile,key:1},shared_music=True)
        with self.assertRaisesRegex(ValueError,'shared music policy'):
            self.run_probe(False,profile,music_timer=True)
        for path in ('/web/worker-assets.mjs','/web/page-worker.mjs','/web/host/music_resume.mjs',
                     '/web/play-worker.mjs'):
            with self.assertRaisesRegex(ValueError,'changed'):
                self.run_probe(False,profile,path,shared_music=True)

    def test_shared_music_cli_forwards_only_on_request(self):
        for extra in ([],['--music-timer'],['--shared-music']):
            with patch('sys.argv',['probe','--lock-cache',*extra]),patch.object(probe.socket,'socket') as sock, \
                    patch.object(probe.subprocess,'Popen',side_effect=RuntimeError('mock launch')) as launch:
                sock.return_value.__enter__.return_value.getsockname.return_value=('127.0.0.1',1234)
                with self.assertRaisesRegex(RuntimeError,'mock launch'):
                    probe.main()
                command=launch.call_args.args[0]
                self.assertEqual(command.count('--shared-music'),extra.count('--shared-music'))
                self.assertEqual(command.count('--music-timer'),extra.count('--music-timer'))

    def test_music_resume_requires_verified_modules_and_explicit_enable(self):
        self.run_probe(False,{'musicResume':True},music_resume=True)
        with self.assertRaisesRegex(ValueError,'music resume policy'):
            self.run_probe(False,{'musicResume':True})
        with self.assertRaisesRegex(ValueError,'music resume policy'):
            self.run_probe(False,{'musicResume':1},music_resume=True)
        for path in ('/web/host/media_graph.mjs','/web/host/music_resume.mjs'):
            with self.assertRaisesRegex(ValueError,'changed music helper'):
                self.run_probe(False,{'musicResume':True},path,music_resume=True)

    def test_async_music_requires_true_or_absence(self):
        self.run_probe(False,{'asyncMusicStart':True},async_music=True)
        with self.assertRaisesRegex(ValueError,'music start policy'):
            self.run_probe(False,{},async_music=True)
        for flag in (None,False,True,1,'true'):
            with self.assertRaisesRegex(ValueError,'music start policy'):
                self.run_probe(False,{'asyncMusicStart':flag})
            if flag is not True:
                with self.assertRaisesRegex(ValueError,'music start policy'):
                    self.run_probe(False,{'asyncMusicStart':flag},async_music=True)

    def test_cli_combines_merge_and_async_music_with_the_existing_inline_player(self):
        for enabled,music in ((False,False),(True,False),(False,True),(True,True)):
            args=['probe','--inline-math','--build','candidate']
            if enabled:
                args.append('--merge-passes')
            if music:
                args.append('--async-music')
            with patch('sys.argv',args),patch('builtins.print'),patch.object(probe,'check',return_value={}) as check:
                probe.main()
            self.assertIs(check.call_args.kwargs['merge_passes'],enabled)
            self.assertIs(check.call_args.kwargs['async_music'],music)
            self.assertIs(check.call_args.kwargs['inline'],True)
            self.assertEqual(check.call_args.kwargs['reuse'],Path('candidate'))

    def test_check_stream_selects_matching_audio_budget_only_when_requested(self):
        with patch.object(probe.socket,'socket') as socket, \
                patch.object(probe.subprocess,'Popen',side_effect=RuntimeError('mock launch')) as launch:
            socket.return_value.__enter__.return_value.getsockname.return_value=('127.0.0.1',1234)
            for extra in ([],['--check-stream']):
                with patch('sys.argv',['probe','--lock-cache',*extra]),self.assertRaisesRegex(RuntimeError,'mock launch'):
                    probe.main()
                cmd=launch.call_args.args[0]
                self.assertNotIn('--check-stream',cmd)
                self.assertEqual(cmd.count('--simulate-budget'),int(bool(extra)))
                if extra:
                    self.assertEqual(cmd[cmd.index('--simulate-budget')+1],'balanced-audio')

    def test_lean_probe_requires_scan_and_forwards_the_original_build(self):
        from tools.perf.cold_spike import COLD
        from tools.perf.lean_engine import LEAN,LEAN_COLD,LEAN_ZERO_STOS
        from tools.perf.play_compact import ZERO_STOS
        self.assertEqual(probe.engine_hash(False,False,scan=True,lean_engine=True),LEAN)
        self.assertEqual(probe.engine_hash(False,False,scan=True,cold_spike=True),COLD)
        self.assertEqual(probe.engine_hash(False,False,scan=True,cold_spike=True,lean_engine=True),LEAN_COLD)
        for cold in (False,True):
            for strip,digest in ((False,ZERO_STOS),(True,LEAN_ZERO_STOS)):
                self.assertEqual(probe.engine_hash(False,False,scan=True,cold_spike=cold,
                                                   lean_engine=strip,zero_stos=True),digest)
        with patch.object(probe.socket,'socket') as socket, \
                patch.object(probe.subprocess,'Popen',side_effect=RuntimeError('mock launch')) as launch:
            with self.assertRaisesRegex(ValueError,'--lean-engine requires'):
                probe.check(planes=True,lean_engine=True)
            with self.assertRaisesRegex(ValueError,'--cold-spike requires'):
                probe.check(planes=True,cold_spike=True)
            with self.assertRaisesRegex(ValueError,'--zero-stos requires'):
                probe.check(planes=True,zero_stos=True)
            with self.assertRaisesRegex(ValueError,'--object-chain requires'):
                probe.check(scan=True,object_chain=True,store_pair=True,lean_engine=True,combined_transform=True)
            with self.assertRaisesRegex(ValueError,'--list-miss requires'):
                probe.check(scan=True,list_miss=True,lean_engine=True,combined_transform=True)
            for opts in ({},{'lean_engine':True},{'combined_transform':True}):
                with self.assertRaisesRegex(ValueError,'--store-pair requires'):
                    probe.check(scan=True,store_pair=True,**opts)
            with self.assertRaisesRegex(ValueError,'compatible scan engine'):
                probe.check(planes=True,lean_engine=True,combined_transform=True,store_pair=True)
            socket.assert_not_called()
            socket.return_value.__enter__.return_value.getsockname.return_value=('127.0.0.1',1234)
            for extra in (['--combined-transform','--lean-engine','--store-pair','--list-miss','--object-chain'],
                          ['--combined-transform','--lean-engine','--store-pair','--list-miss'],
                          ['--combined-transform','--lean-engine','--store-pair'],
                          ['--lean-engine'],['--cold-spike'],['--lean-engine','--cold-spike'],
                          ['--zero-stos'],['--lean-engine','--zero-stos'],['--cold-spike','--zero-stos']):
                args=['probe','--lock-cache',*extra,'--build','original']
                with patch('sys.argv',args),self.assertRaisesRegex(RuntimeError,'mock launch'):
                    probe.main()
                command=launch.call_args.args[0]
                for flag in ('--lean-engine','--cold-spike','--zero-stos','--combined-transform','--store-pair','--list-miss','--object-chain'):
                    self.assertEqual(command.count(flag),int(flag in extra))
                self.assertIn('--lock-cache',command)
                self.assertEqual(command[command.index('--build')+1],str(Path('original').resolve()))

    def test_probe_forwards_async_music_to_the_launcher_only_on_request(self):
        for enabled in (False,True):
            with patch.object(probe.socket,'socket') as socket, \
                    patch.object(probe.subprocess,'Popen',side_effect=RuntimeError('mock launch')) as launch:
                socket.return_value.__enter__.return_value.getsockname.return_value=('127.0.0.1',1234)
                with self.assertRaisesRegex(RuntimeError,'mock launch'):
                    probe.check(inline=True,merge_passes=True,async_music=enabled)
                command=launch.call_args.args[0]
                self.assertEqual(command.count('--async-music'),int(enabled))
                self.assertIn('--merge-passes',command)
