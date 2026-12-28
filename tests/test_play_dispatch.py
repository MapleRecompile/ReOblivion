import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import play_dispatch as dispatch


class PlayDispatch(unittest.TestCase):
    def test_merge_checks_overlaps_snapshot_and_routes(self):
        original=(0x401000,0x974100)
        report=dict(sourceMap='old',selection=dict(verifiedRegionSources={'new':'checked'},
                                                   added=['0x402001']))
        selected=dispatch.selection(original,'new',[report])
        self.assertEqual(selected,tuple(sorted((*original,*dispatch.WALK_PCS,0x402001))))
        for extra in ['0x402001','0x401000','0x459310','0x975000']:
            second=dict(sourceMap='new',selection=dict(added=[extra]))
            with self.assertRaises(ValueError):
                dispatch.selection(original,'new',[report,second])
        with self.assertRaisesRegex(ValueError,'different source map'):
            dispatch.selection(original,'other',[report])

    def test_no_install_when_compiler_output_is_unmeasured(self):
        with TemporaryDirectory() as tmp:
            root=Path(tmp)
            base=root/'build/post'
            base.mkdir(parents=True)
            target=root/'trial'
            pins=json.loads(Path(dispatch.__file__).with_name('dispatch_builds.json').read_text())
            old=dict(profile='tes4-1.0.228-cb6aa2fb',schema=1,wasm=dict(sha256=pins['baseline']),
                     objects=[dict(source=name,sha256='a') for name in ('driver.cpp','regions.cpp')])
            (base/'objects.json').write_text(json.dumps(old))
            def compile_candidate(source,output,*args):
                output.mkdir()
                (output/'oblivion.wasm').write_bytes(b'unknown')
                return dict(old,wasm=dict(sha256='different'),
                            objects=[dict(row,sha256='b') for row in old['objects']])
            with patch.object(dispatch,'ROOT',root),patch.object(dispatch,'sha',return_value=pins['baseline']), \
                    patch.object(dispatch,'prepare'),patch.object(dispatch,'build',side_effect=compile_candidate):
                with self.assertRaisesRegex(ValueError,'unmeasured dispatcher'):
                    dispatch.generate('visits',target)
                self.assertEqual(list(root.iterdir()),[root/'build'])
                target.mkdir()
                with self.assertRaisesRegex(ValueError,'fresh build'):
                    dispatch.generate('visits',target)
