from contextlib import closing
from pathlib import Path
import sqlite3
from tempfile import TemporaryDirectory
import unittest

from tools.passage_cache import checkpoint,digest
from tools.trace_passage import check
from tests.test_trace_passage import pair


class PassageCache(unittest.TestCase):
    def test_independent_copy_and_build_lock(self):
        with TemporaryDirectory() as tmp:
            root=Path(tmp)
            source,copy,cache,wasm=[root/name for name in ('source','copy','cache','wasm')]
            source.mkdir()
            copy.mkdir()
            wasm.write_bytes(b'wasm')
            a,b=pair()
            for trace in [a,b]:
                trace['build'].update(wasmSha256=digest(wasm),pageReuse={},presents=30,startPresent=2)
            with closing(sqlite3.connect(source/'probe.sqlite')) as db:
                db.execute('CREATE TABLE slots(revision INTEGER,data BLOB)')
                db.executemany('INSERT INTO slots VALUES (1,?)',[(b'one',),(b'two',)])
                db.commit()
            self.assertEqual(checkpoint(cache,source,wasm,lambda:a),(a,False))
            def unexpected():
                self.fail('ran the New Game leg twice')
            actual,reused=checkpoint(cache,copy,wasm,unexpected)
            self.assertTrue(reused)
            self.assertEqual(check(actual,b),check(a,b))
            original=cache/digest(wasm)/'probe.sqlite'
            before=digest(original)
            with closing(sqlite3.connect(copy/'probe.sqlite')) as db:
                db.execute('UPDATE slots SET revision=2')
                db.commit()
            self.assertEqual(before,digest(original))
            with self.assertRaisesRegex(ValueError,'destination'):
                checkpoint(cache,copy,wasm,unexpected)
            original.write_bytes(b'corrupt')
            with self.assertRaisesRegex(ValueError,'changed passage'):
                checkpoint(cache,source,wasm,unexpected)
            wasm.write_bytes(b'new')
            with self.assertRaisesRegex(ValueError,'incomplete'):
                checkpoint(cache,source,wasm,lambda:a)
            self.assertFalse((cache/digest(wasm)).exists())

    def test_gear_checkpoint_pins_second_generation_and_does_not_overwrite(self):
        from tools.passage_cache import gear_checkpoint
        from tests.test_gear_restore import continuation
        from tools.trace_passage import gear_restore
        with TemporaryDirectory() as tmp:
            root=Path(tmp)
            source,copy,cache,wasm=[root/name for name in ('source','copy','cache','wasm')]
            source.mkdir()
            copy.mkdir()
            wasm.write_bytes(b'wasm')
            before,after=continuation()
            for trace in (before,after):
                trace['build']['wasmSha256']=digest(wasm)
            with closing(sqlite3.connect(source/'probe.sqlite')) as db:
                db.execute('CREATE TABLE slots(revision INTEGER,data BLOB)')
                db.executemany('INSERT INTO slots VALUES (1,?)',[(b'A',),(b'B',)])
                db.commit()
                with self.assertRaisesRegex(ValueError,'generation 2'):
                    gear_checkpoint(cache,source,wasm,before)
                db.execute('UPDATE slots SET revision=2')
                db.commit()
            self.assertTrue(gear_checkpoint(cache,source,wasm,before))
            self.assertFalse(gear_checkpoint(cache,source,wasm,before))
            actual=gear_checkpoint(cache,copy,wasm)
            self.assertEqual(gear_restore(actual,after),gear_restore(before,after))
            original=cache/digest(wasm)/'gear'/'probe.sqlite'
            copied=copy/'probe.sqlite'
            self.assertFalse(original.samefile(copied))
            copied.write_bytes(b'changed')
            self.assertEqual(digest(original),actual['database'])
            original.write_bytes(b'changed')
            with self.assertRaisesRegex(ValueError,'changed gear'):
                gear_checkpoint(cache,copy,wasm)
            wasm.write_bytes(b'new')
            with self.assertRaisesRegex(ValueError,'gear-roundtrip'):
                gear_checkpoint(cache,copy,wasm)
