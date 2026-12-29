import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

from tools.build_client import ROOT, snapshot, build


class BuildClientTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.src = Path(tmp.name) / 'sample client'
        self.out = Path(tmp.name) / 'web'
        (self.src / 'include').mkdir(parents=True)
        (self.src / 'initializers').mkdir()
        (self.src / 'include/api.h').write_text('int init();')
        self.driver = self.src / 'driver.cpp'
        self.driver.write_text('#include <api.h>\nextern "C" int guest(){return init();}')
        self.init = self.src / 'initializers/initializers.cpp'
        self.init.write_text('int init(){return 12;}')
        self.seal()

    def seal(self):
        files = {p.relative_to(self.src).as_posix(): hashlib.sha256(p.read_bytes()).hexdigest()
                 for p in self.src.rglob('*') if p.is_file() and p.name != 'manifest.json'}
        self.manifest = dict(schema=1, profile='test', files=files, exports=['guest'],
                             sources=sorted(n for n in files if n.endswith('.cpp')))
        self.write_manifest()

    def write_manifest(self):
        (self.src / 'manifest.json').write_text(json.dumps(self.manifest))

    def run_build(self, success=True, extra=()):
        result = subprocess.run([ROOT / 'build.sh', 'wasm', '--source', self.src,
                                 '--output', self.out, *extra], capture_output=True, text=True)
        self.assertEqual(result.returncode == 0, success, result.stderr)
        self.assertFalse(list(self.out.glob('.client-*')))
        return result.stderr

    def test_invalid_driver_optimization_does_not_start_build(self):
        cache = self.src.parent / 'objects'
        with patch('tools.build_client.subprocess.check_output') as probe:
            for invalid in ('', '-O2', '-Oz', '-Ofast', '-O3 -flto', False):
                with self.subTest(invalid=invalid), self.assertRaisesRegex(
                        ValueError, '^Invalid driver optimization$'):
                    build(self.src, self.out, 1, cache, driver_opt=invalid)
            self.driver.rename(self.src / 'other.cpp')
            self.seal()
            with self.assertRaisesRegex(ValueError, '^Invalid driver optimization$'):
                build(self.src, self.out, 1, cache, driver_opt='-O3')
            probe.assert_not_called()
        self.assertFalse(cache.exists())
        self.assertFalse(self.out.exists())

    def test_driver_optimization_is_local_and_preserves_shard_cache(self):
        cache = self.src.parent / 'objects'
        (self.src / 'src').mkdir()
        (self.src / 'prefix.cpp').write_text('int extra(){return 2;}')
        shard = 'src/blocks_00001000.cpp'
        (self.src / shard).write_text('#include "layout.h"\n#include "x86.h"\n'
                                      '#include "intrinsics.h"\n#include <bit>\n')
        self.seal()
        self.manifest['scope'] = 'discovered-cfg'
        self.write_manifest()

        # Make each simulated object reflect the exact compiler arguments.
        # Two real optimization levels can produce identical bytes on tiny inputs.
        commands = {}

        def run(args, *, cwd, check):
            dst = cwd / args[args.index('-o') + 1]
            if '-c' in args:
                name = args[args.index('-c') + 1].removeprefix('./')
                commands[name] = args[:args.index('-o')]
                dst.write_text(json.dumps(commands[name]))
            else:
                self.assertNotIn('-O3', args)
                self.assertNotIn('-Os', args)
                dst.write_bytes(b'\0asm\x01\0\0\0')

        def compile_sample(cache_dir=cache, **options):
            commands.clear()
            with patch('tools.build_client.subprocess.check_output',
                       side_effect=['em++ 7.0.5', 'wasm-ld', str(self.init)]), \
                    patch('tools.build_client.subprocess.run', side_effect=run):
                result = build(self.src, self.out, 1, cache_dir, **options)
            self.assertEqual(result, json.loads((self.out / 'objects.json').read_text()))
            return result

        baseline = compile_sample()
        self.assertNotIn('driverOpt', baseline)
        self.assertIn(shard, commands)
        saved, = cache.glob('*.o')
        for level in ('-O3', '-Os', None):
            with self.subTest(level=level):
                trial = compile_sample(driver_opt=level)
                self.assertNotIn(shard, commands)
                self.assertEqual(list(cache.glob('*.o')), [saved])
                self.assertEqual(trial['objects'][1:], baseline['objects'][1:])
                flags = [s for s in commands['driver.cpp'] if s.startswith('-O')]
                self.assertEqual(flags, [level or '-O2'])
                if level is None:
                    self.assertEqual(trial, baseline)
                else:
                    self.assertEqual(trial['driverOpt'], level)
                    self.assertNotEqual(trial['objects'][0], baseline['objects'][0])
                    # Check the shard command itself as well as the warm-cache hit.
                    self.assertEqual(compile_sample(None, driver_opt=level), trial)
                    self.assertIn(shard, commands)

    def test_tail_calls_are_opt_in_for_dispatch_sources_only(self):
        for invalid in ('src/blocks_00001000.cpp','initializers/initializers.cpp','prefix.cpp',''):
            with self.assertRaisesRegex(ValueError,'tail dispatch source'):
                build(self.src,self.out,1,tail_source=invalid)
        ordinary=build(self.src,self.out,1)
        self.assertNotIn('tailSource',ordinary)
        self.driver.write_text('#include <api.h>\nextern "C" int guest(){[[clang::musttail]] return init();}')
        self.seal()
        trial=build(self.src,self.out,1,tail_source='driver.cpp')
        self.assertEqual(trial['tailSource'],'driver.cpp')
        self.assertEqual(ordinary['objects'][1],trial['objects'][1])
        self.assertNotEqual(ordinary['objects'][0],trial['objects'][0])
        tool=subprocess.check_output(['em++','-print-prog-name=llvm-objdump'],text=True).strip()
        code=subprocess.check_output([tool,'-d',self.out/'oblivion.wasm'],text=True)
        self.assertIn('return_call',code)

    def test_simd_is_opt_in_and_does_not_change_unrelated_objects(self):
        for invalid in ('src/blocks_00001000.cpp','initializers/initializers.cpp','prefix.cpp',''):
            with self.assertRaisesRegex(ValueError,'SIMD dispatch source'):
                build(self.src,self.out,1,simd_source=invalid)
        self.driver.write_text('''#include <api.h>
#ifdef __wasm_simd128__
#include <wasm_simd128.h>
extern "C" int guest(int* p){wasm_v128_store(p,wasm_i32x4_splat(init()));return p[0];}
#else
extern "C" int guest(int* p){return *p=init();}
#endif''')
        self.seal()
        ordinary=build(self.src,self.out,1)
        trial=build(self.src,self.out,1,simd_source='driver.cpp')
        self.assertNotIn('simdSource',ordinary)
        self.assertEqual(trial['simdSource'],'driver.cpp')
        self.assertNotIn('tailSource',trial)
        self.assertEqual(ordinary['objects'][1],trial['objects'][1])
        tool=subprocess.check_output(['em++','-print-prog-name=llvm-objdump'],text=True).strip()
        code=subprocess.check_output([tool,'-d',self.out/'oblivion.wasm'],text=True)
        self.assertIn('v128.store',code)
        self.assertEqual(build(self.src,self.out,1),ordinary)

    def test_optional_last_object_follows_linked_math(self):
        with self.assertRaisesRegex(ValueError,'final prefix'):
            build(self.src,self.out,1,late_prefix=True)
        self.driver.write_text('''#include <math.h>
int extension(int);
extern "C" float guest(float value){return nextafterf(value,0)+extension(10);}''')
        (self.src/'prefix.cpp').write_text('int extension(int x){return x+1;}')
        self.seal()
        tool=subprocess.check_output(['em++','-print-prog-name=llvm-objdump'],text=True).strip()
        def linked(late):
            result=build(self.src,self.out,1,late_prefix=late)
            code=subprocess.check_output([tool,'-d',self.out/'oblivion.wasm'],text=True)
            positions=[line for line in code.splitlines() if line.endswith('>:')]
            names='\n'.join(positions)
            self.assertEqual(names.index('<nextafterf>')<names.index('<extension('),late)
            return result
        ordinary=linked(False)
        trial=linked(True)
        self.assertNotIn('latePrefix',ordinary)
        self.assertTrue(trial['latePrefix'])
        self.assertEqual(ordinary['objects'],trial['objects'])

    def test_opt_in_cache_integrity_and_dependencies(self):
        cache = self.src.parent / 'objects'
        (self.src / 'src').mkdir()
        (self.src / 'initializers/initializers.h').touch()
        for name in ('layout.h', 'intrinsics.h', 'x86.h'):
            (self.src / 'include' / name).touch()
        unit = self.src / 'src/blocks_00001000.cpp'
        unit.write_text('#include "layout.h"\n#include "x86.h"\n#include "intrinsics.h"\n'
                        '#include <bit>\nint example(){return 1;}\n')

        def build():
            self.seal()
            self.manifest['scope'] = 'discovered-cfg'
            self.write_manifest()
            self.run_build(extra=['--cache', cache])
            return (self.out / 'objects.json').read_bytes()

        record = build()
        obj, = cache.glob('*.o')
        before = obj.stat().st_ino
        self.assertEqual(build(), record)
        self.assertEqual(before, obj.stat().st_ino)
        obj.write_bytes(b'corrupted')
        self.assertEqual(build(), record)
        self.assertNotEqual(obj.read_bytes(), b'corrupted')
        (self.src / 'include/layout.h').write_text('// changed')
        build()
        self.assertEqual(len(list(cache.glob('*.o'))), 2)
        (self.src / 'src/layout.h').write_text('#error shadow')
        self.seal()
        self.manifest['scope'] = 'discovered-cfg'
        self.write_manifest()
        self.run_build(False, ['--cache', cache])

    def test_clean_rebuild_and_reject_imports(self):
        self.run_build()
        wasm = self.out / 'oblivion.wasm'
        report = self.out / 'objects.json'
        first = json.loads(report.read_text())
        self.assertEqual(first['wasm']['sha256'], hashlib.sha256(wasm.read_bytes()).hexdigest())
        self.assertEqual([o['source'] for o in first['objects']], self.manifest['sources'])
        self.assertNotIn(str(self.src.parent), report.read_text())
        self.run_build()
        self.assertEqual(json.loads(report.read_text()), first)
        self.init.write_text('int init(){return 42;}')
        self.seal()
        self.run_build()
        good = wasm.read_bytes(), report.read_bytes()
        self.assertNotEqual(first['wasm']['sha256'], hashlib.sha256(good[0]).hexdigest())
        for attribute, message in [('', 'undefined symbol'),
                                   ('__attribute__((import_module("env"), import_name("bad")))',
                                    'External Wasm imports forbidden')]:
            self.init.write_text(f'extern "C" {attribute} int bad(); int init(){{return bad();}}')
            self.seal()
            self.assertIn(message, self.run_build(False))
            self.assertEqual((wasm.read_bytes(), report.read_bytes()), good)

    def test_snapshot(self):
        snapshot(self.src)
        extra = self.src / 'old.o'
        extra.touch()
        with self.assertRaisesRegex(ValueError, 'file mismatch'):
            snapshot(self.src)
        extra.unlink()
        extra.symlink_to(self.src / 'include')
        with self.assertRaisesRegex(ValueError, 'Symlink'):
            snapshot(self.src)
        extra.unlink()
        self.manifest['files']['../outside'] = '0' * 64
        self.write_manifest()
        with self.assertRaisesRegex(ValueError, 'file mismatch'):
            snapshot(self.src)
        self.seal()
        self.manifest['sources'].pop()
        self.write_manifest()
        with self.assertRaisesRegex(ValueError, 'sources'):
            snapshot(self.src)
        self.seal()
        self.driver.write_text('tampered')
        with self.assertRaisesRegex(ValueError, 'Digest mismatch'):
            snapshot(self.src)
        self.init.unlink()
        with self.assertRaisesRegex(ValueError, 'file mismatch'):
            snapshot(self.src)
