from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import lean_engine as lean
from tools.perf.opt_driver import block,HEADER


def custom(name,payload=b''):
    return b'\0'+block(block(name)+payload)


class LeanEngine(unittest.TestCase):
    def setUp(self):
        # The input has custom sections before, between, and after the
        # standard sections. A producer name in the data must survive.
        types=b'\1\4\1\x60\0\0'
        code=b'\3\2\1\0\5\3\1\0\1\x0a\4\1\2\0\x0b'
        data=b'\x0b'+block(b'\1\0\x41\0\x0b'+block(b'producers'+b'x'*160))
        more=custom(b'target_features',b'\0')+custom(b'name-alias',b'x'*155)
        self.original=HEADER+custom(b'.debug_info')+types+custom(b'name')+code+data+more+custom(b'producers')
        self.lean=HEADER+types+code+data+more

    def test_unmodified_code_and_unrelated_custom_sections(self):
        dest=BytesIO()
        lean.copy_release(self.original,dest)
        self.assertEqual(dest.getvalue(),self.lean)
        for bad in (self.original[:-1],self.original+b'\0\1\2',b'garbage'):
            with self.assertRaises(ValueError):
                lean.copy_release(bad,BytesIO())

    def test_cold_pair_never_uses_the_ordinary_output_digest(self):
        old=sha256(self.original).hexdigest()
        expected=sha256(self.lean).hexdigest()
        with TemporaryDirectory() as tmp,patch.object(lean,'COLD',old),patch.object(lean,'LEAN_COLD',expected):
            root=Path(tmp)
            wasm=root/'oblivion.wasm'
            wasm.write_bytes(self.original)
            (root/'objects.json').write_text(json.dumps(dict(latePrefix=True,
                wasm=dict(path=wasm.name,sha256=old))))
            with patch.object(lean,'LEAN_COLD','different'),patch.object(lean,'LEAN',expected):
                with self.assertRaisesRegex(ValueError,'unexpected lean binary'):
                    lean.strip_build(root,root/'out')
            info=lean.strip_build(root,root/'out')
            self.assertEqual(info['postLink'],dict(mode='lean',base=old))
            self.assertEqual(info['wasm']['sha256'],expected)
            self.assertEqual((root/'out'/wasm.name).read_bytes(),self.lean)

    def test_lookup_clear_requires_exact_driver_and_module(self):
        raw=sha256(self.original).hexdigest()
        reduced=sha256(self.lean).hexdigest()
        with TemporaryDirectory() as folder,patch.object(lean,'LOOKUP_CLEAR',raw),patch.object(lean,'LEAN_LOOKUP_CLEAR',reduced):
            root=Path(folder)
            wasm=root/'oblivion.wasm'
            wasm.write_bytes(self.original)
            record=dict(latePrefix=True,wasm=dict(path=wasm.name,sha256=raw))
            for drivers in ([],['wrong'],[lean.LOOKUP_DRIVER]*2,[lean.LOOKUP_DRIVER]):
                record['objects']=[dict(source='driver.cpp',sha256=d) for d in drivers]
                (root/'objects.json').write_text(json.dumps(record))
                if drivers==[lean.LOOKUP_DRIVER]:
                    result=lean.strip_build(root,root/'out')
                    self.assertEqual(result['wasm']['sha256'],reduced)
                else:
                    with self.assertRaisesRegex(ValueError,'lookup clear driver'):
                        lean.strip_build(root,root/'out')

    def test_pinned_new_directory_and_cleanup(self):
        base=sha256(self.original).hexdigest()
        reduced=sha256(self.lean).hexdigest()
        with TemporaryDirectory() as folder,patch.object(lean,'SCAN',base),patch.object(lean,'LEAN',reduced):
            root=Path(folder)
            out=root/'release'
            wasm=root/'oblivion.wasm'
            wasm.write_bytes(self.original)
            info=dict(latePrefix=True,objects=[dict(source='prefix.cpp')],
                      wasm=dict(path=wasm.name,sha256=base))
            meta=root/'objects.json'
            meta.write_text(json.dumps(info))
            with patch.object(lean,'LEAN','wrong'):
                with self.assertRaisesRegex(ValueError,'lean binary'):
                    lean.strip_build(root,out)
            self.assertEqual(set(root.iterdir()),{wasm,meta})
            result=lean.strip_build(root,out)
            self.assertEqual(result['wasm']['sha256'],reduced)
            self.assertEqual(result['objects'],info['objects'])
            self.assertEqual(result['postLink'],dict(mode='lean',base=base))
            self.assertEqual((out/wasm.name).read_bytes(),self.lean)
            self.assertEqual(json.loads((out/meta.name).read_text()),result)
            self.assertEqual(wasm.read_bytes(),self.original)
            self.assertEqual(json.loads(meta.read_text()),info)
            with self.assertRaisesRegex(ValueError,'fresh lean'):
                lean.strip_build(root,out)
            with self.assertRaisesRegex(ValueError,'pinned scan'):
                lean.strip_build(out,root/'another')
            wasm.write_bytes(self.lean)
            with self.assertRaisesRegex(ValueError,'changed scan'):
                lean.strip_build(root,root/'another')

    def test_zero_stos_requires_its_own_driver_and_lean_digest(self):
        from tools.perf.cold_spike import COLD_DRIVER,COLD_PREFIX
        from tools.perf.play_compact import ZERO_STOS_DRIVER
        old=sha256(self.original).hexdigest()
        expected=sha256(self.lean).hexdigest()
        with TemporaryDirectory() as tmp,patch.object(lean,'ZERO_STOS',old),patch.object(lean,'LEAN_COLD',expected):
            root=Path(tmp)
            wasm=root/'oblivion.wasm'
            wasm.write_bytes(self.original)
            driver=dict(source='driver.cpp',sha256=COLD_DRIVER)
            record=dict(latePrefix=True,wasm=dict(path=wasm.name,sha256=old),
                        objects=[driver,dict(source='prefix.cpp',sha256=COLD_PREFIX)])
            meta=root/'objects.json'
            meta.write_text(json.dumps(record))
            with self.assertRaisesRegex(ValueError,'cold spike driver'):
                lean.strip_build(root,root/'out')
            driver['sha256']=ZERO_STOS_DRIVER
            meta.write_text(json.dumps(record))
            with self.assertRaisesRegex(ValueError,'unexpected lean binary'):
                lean.strip_build(root,root/'out')
            with patch.object(lean,'LEAN_ZERO_STOS',expected):
                info=lean.strip_build(root,root/'out')
            self.assertEqual(info['postLink'],dict(mode='lean',base=old))
            self.assertEqual(info['wasm']['sha256'],expected)

    def test_cold_variants_keep_their_own_driver_and_the_original_late_prefix(self):
        for key, driver, output, error in [
            ('PAIRED_FLAGS', lean.PAIRED_FLAGS_DRIVER, 'LEAN_PAIRED_FLAGS', 'paired flags objects'),
            ('COMPOSE_COLD', lean.COMPOSE_DRIVER, 'LEAN_COMPOSE', 'compose objects'),
        ]:
            with self.subTest(key=key):
                self.check_cold_variant(key, driver, output, error)

    def check_cold_variant(self, key, expected_driver, output, error):
        from tools.perf.cold_spike import COLD_PREFIX
        from tools.perf.combined import INLINE_DRIVER
        full=sha256(self.original).hexdigest()
        reduced=sha256(self.lean).hexdigest()
        with TemporaryDirectory() as tmp, patch.object(lean,key,full), patch.object(lean,output,reduced):
            root=Path(tmp)
            wasm=root/'oblivion.wasm'
            wasm.write_bytes(self.original)
            driver=dict(source='driver.cpp',sha256=expected_driver)
            prefix=dict(source='prefix.cpp',sha256=COLD_PREFIX)
            def copy(objects):
                data=dict(latePrefix=True,wasm=dict(path=wasm.name,sha256=full),objects=objects)
                (root/'objects.json').write_text(json.dumps(data))
                return lean.strip_build(root,root/'out')
            for objects in ([prefix,driver],[driver,prefix,prefix],[driver,driver,prefix],
                            [dict(driver,sha256=INLINE_DRIVER),prefix],[driver,dict(prefix,sha256=full)]):
                with self.assertRaisesRegex(ValueError,error):
                    copy(objects)
            self.assertEqual(copy([driver,prefix])['wasm']['sha256'],reduced)
