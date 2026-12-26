import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
import unittest

from tools.build_client import ROOT, snapshot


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

    def run_build(self, success=True):
        result = subprocess.run([ROOT / 'build.sh', 'wasm', '--source', self.src,
                                 '--output', self.out], capture_output=True, text=True)
        self.assertEqual(result.returncode == 0, success, result.stderr)
        self.assertFalse(list(self.out.glob('.client-*')))
        return result.stderr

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
