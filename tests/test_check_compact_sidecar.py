import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import check_compact_sidecar as probe


class CompactGraphics(unittest.TestCase):
    def run_probe(self,enabled,profile,changed=None):
        def get(path):
            if path=='/profile':
                return json.dumps({'batchPoll':True,**profile}).encode()
            source=(probe.ROOT/path[1:]).read_bytes()
            return source+b'\n' if changed==path else source

        with TemporaryDirectory() as tmp:
            host=Path(tmp)
            (host/'web/gpu').mkdir(parents=True)
            probe.check_graphics(get,host,enabled)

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

    def test_cli_combines_merge_with_the_existing_inline_player(self):
        for enabled in (False,True):
            args=['probe','--inline-math','--build','candidate']
            if enabled:
                args.append('--merge-passes')
            with patch('sys.argv',args),patch('builtins.print'),patch.object(probe,'check',return_value={}) as check:
                probe.main()
            self.assertIs(check.call_args.kwargs['merge_passes'],enabled)
            self.assertIs(check.call_args.kwargs['inline'],True)
            self.assertEqual(check.call_args.kwargs['reuse'],Path('candidate'))
