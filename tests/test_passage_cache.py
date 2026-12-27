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

    def test_dungeon_cache_rejects_wrong_generation_digest_and_path(self):
        from tools.passage_cache import dungeon_checkpoint
        from tests.test_dungeon_save import checkpoint as dungeon_pair
        with TemporaryDirectory() as tmp:
            root=Path(tmp)
            work,copy,cache=(root/name for name in ('work','copy','cache'))
            work.mkdir()
            copy.mkdir()
            _,b=dungeon_pair()
            key=b['wasmSha256']='a'*64
            with self.assertRaisesRegex(ValueError,'digest'):
                dungeon_checkpoint(cache,work,'../other')
            with closing(sqlite3.connect(work/'probe.sqlite')) as db:
                db.execute('CREATE TABLE slots(revision INTEGER,data BLOB)')
                db.executemany('INSERT INTO slots VALUES (2,?)',[(b'A',),(b'B',)])
                db.commit()
                with self.assertRaisesRegex(ValueError,'generation'):
                    dungeon_checkpoint(cache,work,key,dict(build=b))
                db.execute('UPDATE slots SET revision=3 WHERE rowid=2')
                db.commit()
            self.assertTrue(dungeon_checkpoint(cache,work,key,dict(build=b)))
            self.assertFalse(dungeon_checkpoint(cache,work,key,dict(build=b)))
            saved=dungeon_checkpoint(cache,copy,key)
            self.assertEqual(saved['build']['dungeon'],b['dungeon'])
            original=cache/key/'dungeon'/'probe.sqlite'
            self.assertFalse(original.samefile(copy/'probe.sqlite'))
            original.write_bytes(b'altered')
            with self.assertRaisesRegex(ValueError,'changed dungeon'):
                dungeon_checkpoint(cache,copy,key)

    def test_west_checkpoint_requires_distinct_fourth_generation(self):
        from tools.passage_cache import dungeon_checkpoint
        from tests.test_dungeon_save import checkpoint as dungeon_pair
        with TemporaryDirectory() as tmp:
            root=Path(tmp)
            work,copy,cache=(root/name for name in ('work','copy','cache'))
            work.mkdir()
            copy.mkdir()
            _,b=dungeon_pair()
            key=b['wasmSha256']='b'*64
            b['zombie']=b.pop('dungeon')
            with self.assertRaisesRegex(ValueError,'incomplete'):
                dungeon_checkpoint(cache,work,key,dict(build=b),hall=True)
            b['saveProbe'].update(before=[2,3],after=[2,4])
            with closing(sqlite3.connect(work/'probe.sqlite')) as db:
                db.execute('CREATE TABLE slots(revision INTEGER,data BLOB)')
                db.executemany('INSERT INTO slots VALUES (?,?)',[(2,b'A'),(4,b'B')])
                db.commit()
            self.assertTrue(dungeon_checkpoint(cache,work,key,dict(build=b),hall=True))
            with self.assertRaisesRegex(ValueError,'save-dungeon'):
                dungeon_checkpoint(cache,copy,key)
            saved=dungeon_checkpoint(cache,copy,key,hall=True)
            self.assertEqual(saved['build']['zombie'],b['zombie'])

    def test_tripwire_cache_requires_both_script_save_and_sixth_f5(self):
        from tools.passage_cache import dungeon_checkpoint
        from tests.test_dungeon_save import checkpoint
        with TemporaryDirectory() as tmp:
            work,copy,cache=(Path(tmp)/name for name in ('work','copy','cache'))
            work.mkdir()
            copy.mkdir()
            _,b=checkpoint()
            key=b['wasmSha256']='c'*64
            b['tripwire']=b.pop('dungeon')
            b['saveProbe'].update(before=[2,5],after=[3,6])
            with closing(sqlite3.connect(work/'probe.sqlite')) as db:
                db.execute('CREATE TABLE slots(revision INTEGER,data BLOB)')
                db.executemany('INSERT INTO slots VALUES (?,?)',[(2,b'A'),(6,b'B')])
                db.commit()
                with self.assertRaisesRegex(ValueError,'generation'):
                    dungeon_checkpoint(cache,work,key,dict(build=b),tripwire=True)
                db.execute('UPDATE slots SET revision=3 WHERE revision=2')
                db.commit()
            self.assertTrue(dungeon_checkpoint(cache,work,key,dict(build=b),tripwire=True))
            loaded=dungeon_checkpoint(cache,copy,key,tripwire=True)
            self.assertEqual(loaded['build']['saveProbe']['after'],[3,6])
            with self.assertRaisesRegex(ValueError,'conflicting'):
                dungeon_checkpoint(cache,copy,key,cavern=True,tripwire=True)

    def test_chest_checkpoint_retains_patrol_autosave_and_seventh_quicksave(self):
        from tools.passage_cache import dungeon_checkpoint
        from tests.test_dungeon_save import checkpoint
        with TemporaryDirectory() as tmp:
            work,copy,cache=(Path(tmp)/name for name in ('work','copy','cache'))
            work.mkdir()
            copy.mkdir()
            _,b=checkpoint()
            key=b['wasmSha256']='d'*64
            b['fire']=b.pop('dungeon')
            b['saveProbe'].update(before=[2,6],after=[3,7])
            with closing(sqlite3.connect(work/'probe.sqlite')) as db:
                db.execute('CREATE TABLE slots(revision INTEGER,data BLOB)')
                db.executemany('INSERT INTO slots VALUES (?,?)',[(3,b'A'),(7,b'B')])
                db.commit()
            with self.assertRaisesRegex(ValueError,'incomplete'):
                dungeon_checkpoint(cache,work,key,dict(build=b),chest=True)
            b['saveProbe']['before']=[3,6]
            self.assertTrue(dungeon_checkpoint(cache,work,key,dict(build=b),chest=True))
            loaded=dungeon_checkpoint(cache,copy,key,chest=True)
            self.assertEqual(loaded['build']['fire'],b['fire'])
            with self.assertRaisesRegex(ValueError,'conflicting'):
                dungeon_checkpoint(cache,copy,key,chest=True,tripwire=True)

    def test_subterrane_checkpoint_requires_eighth_quicksave_and_separate_cache(self):
        from tools.passage_cache import dungeon_checkpoint
        from tests.test_dungeon_save import checkpoint
        with TemporaryDirectory() as tmp:
            work,copy,cache=(Path(tmp)/name for name in ('work','copy','cache'))
            work.mkdir()
            copy.mkdir()
            _,b=checkpoint()
            key=b['wasmSha256']='e'*64
            b['camp']=b.pop('dungeon')
            b['saveProbe'].update(before=[3,7],after=[3,8])
            with closing(sqlite3.connect(work/'probe.sqlite')) as db:
                db.execute('CREATE TABLE slots(revision INTEGER,data BLOB)')
                db.executemany('INSERT INTO slots VALUES (?,?)',[(3,b'A'),(8,b'B')])
                db.commit()
            self.assertTrue(dungeon_checkpoint(cache,work,key,dict(build=b),subterrane=True))
            with self.assertRaisesRegex(ValueError,'conflicting'):
                dungeon_checkpoint(cache,copy,key,chest=True,subterrane=True)
            with self.assertRaisesRegex(ValueError,'save-chest'):
                dungeon_checkpoint(cache,copy,key,chest=True)
            loaded=dungeon_checkpoint(cache,copy,key,subterrane=True)
            self.assertEqual(loaded['build']['camp'],b['camp'])

    def test_ninth_f5_retains_the_same_autosave_and_separate_sign_slot(self):
        from tools.passage_cache import dungeon_checkpoint
        from tests.test_dungeon_save import checkpoint
        with TemporaryDirectory() as tmp:
            work,copy,cache=(Path(tmp)/name for name in ('work','copy','cache'))
            work.mkdir()
            copy.mkdir()
            _,b=checkpoint()
            key=b['wasmSha256']='f'*64
            b['ambush']=b.pop('dungeon')
            b['saveProbe'].update(before=[3,8],after=[3,9])
            with closing(sqlite3.connect(work/'probe.sqlite')) as db:
                db.execute('CREATE TABLE slots(revision INTEGER,data BLOB)')
                db.executemany('INSERT INTO slots VALUES (?,?)',[(3,b'A'),(9,b'B')])
                db.commit()
            self.assertTrue(dungeon_checkpoint(cache,work,key,dict(build=b),sign=True))
            with self.assertRaisesRegex(ValueError,'conflicting'):
                dungeon_checkpoint(cache,copy,key,subterrane=True,sign=True)
            with self.assertRaisesRegex(ValueError,'save-subterrane'):
                dungeon_checkpoint(cache,copy,key,subterrane=True)
            loaded=dungeon_checkpoint(cache,copy,key,sign=True)
            self.assertEqual(loaded['build']['ambush'],b['ambush'])

    def test_tenth_f5_has_its_own_sanctum_slot(self):
        from tools.passage_cache import dungeon_checkpoint
        from tests.test_dungeon_save import checkpoint
        with TemporaryDirectory() as tmp:
            work,copy,cache=(Path(tmp)/name for name in ('work','copy','cache'))
            work.mkdir()
            copy.mkdir()
            _,b=checkpoint()
            key=b['wasmSha256']='f'*64
            b['sanctum']=b.pop('dungeon')
            b['saveProbe'].update(before=[3,9],after=[3,10])
            with closing(sqlite3.connect(work/'probe.sqlite')) as db:
                db.execute('CREATE TABLE slots(revision INTEGER,data BLOB)')
                db.executemany('INSERT INTO slots VALUES (?,?)',[(3,b'A'),(10,b'B')])
                db.commit()
            self.assertTrue(dungeon_checkpoint(cache,work,key,dict(build=b),sanctum=True))
            with self.assertRaisesRegex(ValueError,'conflicting'):
                dungeon_checkpoint(cache,copy,key,sign=True,sanctum=True)
            with self.assertRaisesRegex(ValueError,'save-sign'):
                dungeon_checkpoint(cache,copy,key,sign=True)
            loaded=dungeon_checkpoint(cache,copy,key,sanctum=True)
            self.assertEqual(loaded['build']['sanctum'],b['sanctum'])

    def test_exit_key_slot_requires_both_rotations(self):
        from tools.passage_cache import dungeon_checkpoint
        from tests.test_dungeon_save import checkpoint
        with TemporaryDirectory() as tmp:
            work,copy,cache=(Path(tmp)/name for name in ('work','copy','cache'))
            work.mkdir()
            copy.mkdir()
            _,b=checkpoint()
            key=b['wasmSha256']='e'*64
            b['amulet']=b.pop('dungeon')
            b['saveProbe'].update(before=[3,10],after=[3,11])
            with closing(sqlite3.connect(work/'probe.sqlite')) as db:
                db.execute('CREATE TABLE slots(revision INTEGER,data BLOB)')
                db.executemany('INSERT INTO slots VALUES (?,?)',[(4,b'A'),(11,b'B')])
                db.commit()
            with self.assertRaisesRegex(ValueError,'incomplete'):
                dungeon_checkpoint(cache,work,key,dict(build=b),exit_key=True)
            b['saveProbe']['after']=[4,11]
            self.assertTrue(dungeon_checkpoint(cache,work,key,dict(build=b),exit_key=True))
            with self.assertRaisesRegex(ValueError,'conflicting'):
                dungeon_checkpoint(cache,copy,key,exit_key=True,sanctum=True)
            loaded=dungeon_checkpoint(cache,copy,key,exit_key=True)
            self.assertEqual(loaded['build']['amulet'],b['amulet'])

    def test_sewer_slot_keeps_fourth_autosave(self):
        from tools.passage_cache import dungeon_checkpoint
        from tests.test_dungeon_save import checkpoint
        with TemporaryDirectory() as tmp:
            work,copy,cache=(Path(tmp)/name for name in ('work','copy','cache'))
            work.mkdir()
            copy.mkdir()
            _,b=checkpoint()
            key=b['wasmSha256']='f'*64
            b['sewer']=b.pop('dungeon')
            b['saveProbe'].update(before=[4,11],after=[5,12])
            with closing(sqlite3.connect(work/'probe.sqlite')) as db:
                db.execute('CREATE TABLE slots(revision INTEGER,data BLOB)')
                db.executemany('INSERT INTO slots VALUES (?,?)',[(4,b'A'),(12,b'B')])
                db.commit()
            with self.assertRaisesRegex(ValueError,'incomplete'):
                dungeon_checkpoint(cache,work,key,dict(build=b),sewer=True)
            b['saveProbe']['after']=[4,12]
            self.assertTrue(dungeon_checkpoint(cache,work,key,dict(build=b),sewer=True))
            with self.assertRaisesRegex(ValueError,'conflicting'):
                dungeon_checkpoint(cache,copy,key,exit_key=True,sewer=True)
            loaded=dungeon_checkpoint(cache,copy,key,sewer=True)
            self.assertEqual(loaded['build']['sewer'],b['sewer'])
