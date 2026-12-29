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

from tools.perf import check_compact_sidecar as probe, play_compact as player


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

    def test_lock_cache_routes_require_scan_engine_and_matching_critical_module(self):
        script="""
          import {compactScripts} from './tools/perf/compact_scripts.mjs';
          import {createHash} from 'node:crypto';
          import {mkdir,writeFile} from 'node:fs/promises';
          import assert from 'node:assert/strict';
          const [root,scan,...others]=process.argv.slice(1);
          const session='.compact-play-1234abcd',dir=root+'/build/'+session;
          await mkdir(dir);
          async function save(extra) {
            const bytes=JSON.stringify({runtime:'runtime',startup:'startup',locals:'locals',...extra});
            await writeFile(dir+'/scalar-scripts.json',bytes);
            return session+':'+createHash('sha256').update(bytes).digest('hex');
          }
          const plain=await save({});
          assert.equal((await compactScripts(root,plain,scan,'1')).size,3);
          await assert.rejects(compactScripts(root,plain,scan,'1',true),/lock cache/);
          for (const critical of ['',null,42]) {
            const bad=await save({critical});
            await assert.rejects(compactScripts(root,bad,scan,'1',true),/incomplete/);
          }
          const key=await save({critical:'cached'});
          await assert.rejects(compactScripts(root,key,scan,'1'),/lock cache/);
          await assert.rejects(compactScripts(root,key,scan,'1',false),/lock cache/);
          await assert.rejects(compactScripts(root,key,scan,'1','1'),/lock cache/);
          await assert.rejects(compactScripts(root,key,scan,'0',true),/compact/);
          for (const engine of others)
            await assert.rejects(compactScripts(root,key,engine,'1',true),/scan engine/);
          const routes=await compactScripts(root,key,scan,'1',true);
          assert.equal(routes.size,4);
          assert.equal(routes.get('/web/host/critical.mjs').toString(),'cached');
        """
        subprocess.run(['node','--input-type=module','-e',script,self.root,player.SCAN,player.COMPACT,
                        player.VIRTUAL,player.LOOKUP,player.SETTERS,player.PLANES],check=True)

    def test_lock_cache_uses_the_served_private_module_or_the_unchanged_default(self):
        original=(probe.ROOT/'web/host/critical.mjs').read_bytes()
        path=self.root/'web/host'
        path.mkdir(parents=True)
        plain=dict(runtime='rt',startup='startup',locals='locals')
        cached=dict(plain,runtime='rt lockBatch(true);',critical='cached')
        def receive(url):
            return served[Path(url).stem]
        served={k:v.encode() for k,v in plain.items()}
        served['critical']=original
        probe.check_scripts(receive,self.root,plain,False)
        with self.assertRaisesRegex(ValueError,'missing private script'):
            served['runtime']=cached['runtime'].encode()
            probe.check_scripts(receive,self.root,cached,True)
        served['critical']=b'cached'
        probe.check_scripts(receive,self.root,cached,True)
        self.assertEqual((path/'critical.mjs').read_bytes(),b'cached')
        with self.assertRaisesRegex(ValueError,'lock cache policy'):
            probe.check_scripts(receive,self.root,dict(cached,runtime='rt'),True)
        served['runtime']=b'rt'
        with self.assertRaisesRegex(ValueError,'default critical'):
            probe.check_scripts(receive,self.root,plain,False)
        for bundle,enabled in [(plain,True),(cached,False)]:
            with self.assertRaisesRegex(ValueError,'script set'):
                probe.check_scripts(receive,self.root,bundle,enabled)

    def test_lock_cache_check_forwards_only_one_variant_with_both_player_options(self):
        args=['probe','--lock-cache','--merge-passes','--async-music','--build',str(self.saved)]
        with patch('sys.argv',args),patch.object(probe.socket,'socket') as sock, \
                patch.object(probe.subprocess,'Popen',side_effect=RuntimeError('mock launch')) as launch:
            sock.return_value.__enter__.return_value.getsockname.return_value=('127.0.0.1',1234)
            with self.assertRaisesRegex(RuntimeError,'mock launch'):
                probe.main()
            cmd=launch.call_args.args[0]
            for flag in ('--lock-cache','--merge-passes','--async-music'):
                self.assertEqual(cmd.count(flag),1)
            self.assertFalse({'--scan','--states','--inline-math','--planes'} & set(cmd))
        for flag in ('--scan','--inline-math','--planes'):
            with patch('sys.argv',args+[flag]),redirect_stderr(io.StringIO()),patch.object(probe,'check') as check:
                with self.assertRaises(SystemExit) as failure:
                    probe.main()
                self.assertEqual(failure.exception.code,2)
                check.assert_not_called()
        subprocess.run(['node','--input-type=module','--check'],input=probe.LOCK_PROBE,text=True,check=True)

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
