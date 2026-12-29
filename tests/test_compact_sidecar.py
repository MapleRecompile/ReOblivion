import io
import json
import os
from contextlib import redirect_stderr
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import play_compact as player


class CompactSidecar(unittest.TestCase):
    def setUp(self):
        temp = TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name).resolve()
        self.build = self.root / 'build'
        self.build.mkdir()
        self.saved = self.build / 'user-build'
        self.saved.mkdir()
        for context in [patch.object(player, 'ROOT', self.root), patch.object(player, 'measured'),
                        patch.object(player, 'verify_visits')]:
            context.start()
            self.addCleanup(context.stop)

    def test_default_and_failed_compilation_keep_js_and_clear_inherited_key(self):
        with patch.dict(os.environ, REOBLIVION_PLAY_SIDECAR='old'), \
                patch.object(player, 'private_scripts', side_effect=FileNotFoundError('no clang')) as generate:
            with player.player_env(self.saved) as env:
                self.assertNotIn('REOBLIVION_PLAY_SIDECAR', env)
            generate.assert_not_called()
            output = io.StringIO()
            with redirect_stderr(output), player.player_env(self.saved, sidecar=True) as env:
                self.assertNotIn('REOBLIVION_PLAY_SIDECAR', env)
                self.assertEqual(env['REOBLIVION_PLAY_BATCH'], '1')
            self.assertIn('keeping JS batches', output.getvalue())
        self.assertEqual(list(self.build.iterdir()), [self.saved])

    @unittest.skipUnless(shutil.which('emcc'), 'requires Emscripten clang')
    def test_private_scripts_verified_before_serving_and_removed_on_exit(self):
        with player.player_env(self.saved, sidecar=True) as env:
            key = env['REOBLIVION_PLAY_SIDECAR']
            bundle = self.build / key.split(':')[0] / 'scalar-scripts.json'
            self.assertEqual(set(json.loads(bundle.read_bytes())), {'runtime', 'startup', 'locals'})
            script = """
              import {compactScripts} from './tools/perf/compact_scripts.mjs';
              import {writeFile,rename,symlink} from 'node:fs/promises';
              import assert from 'node:assert/strict';
              const [root,key,sha,path,virtual,lookup,setters]=process.argv.slice(1);
              const routes=await compactScripts(root,key,sha,'1');
              assert.equal(routes.size,3);
              assert.equal((await compactScripts(root,key,virtual,'1')).size,3);
              assert.equal((await compactScripts(root,key,lookup,'1')).size,3);
              assert.equal((await compactScripts(root,key,setters,'1')).size,3);
              assert.match(routes.get('/web/host/runtime.mjs').toString(),/sidecarActive/);
              assert.equal(routes.has('/web/host/d3d9.mjs'),false);
              await assert.rejects(compactScripts(root,key,sha,'0'),/compact/);
              await assert.rejects(compactScripts(root,key,'other','1'),/compact/);
              await assert.rejects(compactScripts(root,'../'+key,sha,'1'),/invalid sidecar/);
              await rename(path,path+'.copy');
              await symlink(path+'.copy',path);
              await assert.rejects(compactScripts(root,key,sha,'1'),/invalid sidecar/);
              await rename(path+'.copy',path);
              await writeFile(path,'{}');
              await assert.rejects(compactScripts(root,key,sha,'1'),/changed sidecar/);
              assert.match(routes.get('/web/host/runtime.mjs').toString(),/sidecarActive/);
            """
            subprocess.run(['node', '--input-type=module', '-e', script, self.root, key, player.COMPACT, bundle, player.VIRTUAL, player.LOOKUP, player.SETTERS], check=True)
        self.assertEqual(list(self.build.iterdir()), [self.saved])

    @unittest.skipUnless(shutil.which('emcc'), 'requires Emscripten clang')
    def test_constants_are_session_local_and_imply_continuous_batches(self):
        with player.player_env(self.saved, constants=True, lookup=True) as env:
            key=env['REOBLIVION_PLAY_SIDECAR']
            bundle=self.build / key.split(':')[0] / 'scalar-scripts.json'
            runtime=json.loads(bundle.read_bytes())['runtime']
            self.assertIn('continuousBatch:!!candidate,',runtime)
            self.assertIn('constantCount:()=>constants',runtime)
            self.assertEqual(env['REOBLIVION_PLAY_BATCH'],'1')
        self.assertFalse(bundle.exists())
        with player.player_env(self.saved,math=True) as env:
            key=env['REOBLIVION_PLAY_SIDECAR']
            bundle=self.build / key.split(':')[0] / 'scalar-scripts.json'
            runtime=json.loads(bundle.read_bytes())['runtime']
            self.assertIn('continuousBatch:!!candidate,',runtime)
            self.assertIn('constantCount:()=>constants',runtime)
            self.assertIn('mathCount:()=>mathCalls',runtime)
        self.assertFalse(bundle.exists())
        with patch('tools.perf.constant_batch.DIGEST','invalid'):
            with player.player_env(self.saved, constants=True) as env:
                self.assertNotIn('REOBLIVION_PLAY_SIDECAR',env)
        self.assertEqual(list(self.build.iterdir()),[self.saved])
