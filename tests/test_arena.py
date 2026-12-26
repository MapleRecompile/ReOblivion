from pathlib import Path
import json
import tempfile
import unittest

from tools.analyze.pe import PROFILE, CONFIG
from tools.build_client import snapshot, sha
from tools.export.arena import derive


class Trial(unittest.TestCase):
    def test_derived_layout_and_header_agree(self):
        with tempfile.TemporaryDirectory() as tmp:
            src=Path(tmp)/'source'
            out=Path(tmp)/'trial'
            (src/'initializers').mkdir(parents=True)
            (src/'include').mkdir()
            header=src/'include/layout.h'
            header.write_text('#define GUEST_SIZE 536870912u\n')
            (src/'driver.cpp').write_text('int test(){return 0;}')
            (src/'initializers/initializers.json').write_text(json.dumps({
                'layout':json.loads((CONFIG/'layout.json').read_bytes())}))
            files={p.relative_to(src).as_posix():sha(p) for p in src.rglob('*') if p.is_file()}
            (src/'manifest.json').write_text(json.dumps(dict(schema=1,profile=PROFILE,files=files,
                sources=['driver.cpp'],exports=['test'],observedSha256='test',generator={})))
            for mib in (768,1024):
                dst=out/str(mib)
                derive(src,dst,mib)
                self.assertEqual(snapshot(dst)['arenaMiB'],mib)
                layout=json.loads((dst/'initializers/initializers.json').read_text())['layout']
                self.assertEqual(layout['guestBytes'],mib<<20)
                self.assertEqual(int(layout['regions']['heap']['endVA'],16),mib<<20)
                self.assertIn(str(mib<<20),(dst/'include/layout.h').read_text())
            self.assertEqual(sha(header),files['include/layout.h'])
            with self.assertRaises(ValueError):
                derive(src,out,640)
            with self.assertRaisesRegex(ValueError,'different arena'):
                derive(src,out/'768',1024)
