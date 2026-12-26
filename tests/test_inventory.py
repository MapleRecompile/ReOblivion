import hashlib
import json
from pathlib import Path
import tempfile
import unittest

from tools.core_loader import ROOT, PROFILE
from tools.image import inventory
from tools.image.source import open_source


class Inventory(unittest.TestCase):
    def test_allowlist(self):
        for path in ('Data/obse/test.dll', 'Data/Updater.EXE', 'Data/file.CmD'):
            with self.assertRaises(ValueError):
                inventory.role(path)
        self.assertEqual(inventory.role('BINKW32.DLL'), 'referenceOnly')
        self.assertEqual(inventory.role('OblivionLauncher.exe'), 'referenceOnly')

    def test_compare_and_stage(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root/'Data').mkdir()
            (root/'Data/file.bsa').write_bytes(b'data')
            (root/'Oblivion.exe').write_bytes(b'translate')
            (root/'Oblivion_default.ini').write_bytes(b'ini')
            (root/'BINKW32.DLL').write_bytes(b'dll')
            with open_source(root, image=False) as src:
                lock = inventory.collect(src)
                self.assertEqual(lock['data/file.bsa']['sha256'], hashlib.sha256(b'data').hexdigest())
                player = {k:v for k,v in lock.items() if v['role']=='playerAssets'}
                inventory.compare(lock, player, True)
                with self.assertRaisesRegex(ValueError, 'unexpected oblivion.exe'):
                    inventory.compare(lock, lock, True)
                with self.assertRaisesRegex(ValueError, 'missing oblivion.exe'):
                    inventory.compare(lock, player)
                out = root/'stage'
                inventory.stage(src, lock, out)
                inventory.stage(src, lock, out)
                self.assertEqual([f.name for f in out.iterdir()], ['Oblivion.exe'])
                (out/'Oblivion.exe').write_bytes(b'keep')
                with self.assertRaisesRegex(ValueError, 'overwrite'):
                    inventory.stage(src, lock, out)
                self.assertEqual((out/'Oblivion.exe').read_bytes(), b'keep')
                (root/'Data/file.bsa').write_bytes(b'edit')
                with self.assertRaisesRegex(ValueError, 'file.bsa sha256'):
                    inventory.compare(lock, inventory.collect(src))

    def test_profile(self):
        lock = json.loads((ROOT/'profiles'/PROFILE/'inputs.lock.json').read_bytes())
        files = lock['files']
        data = [f for k,f in files.items() if k.startswith('data/')]
        self.assertEqual((len(data), sum(f['bytes'] for f in data)), (64, 4657103153))
        self.assertEqual([k for k,f in files.items() if f['role']=='translationInputs'], ['oblivion.exe'])
        for key, f in files.items():
            self.assertEqual(key, f['path'].casefold())
            self.assertEqual(f['role'], inventory.role(key))
        self.assertEqual(files['oblivion.exe']['sha256'], 'cb6aa2fba15f51e35836d4c31dc77661c85e118d05c7cfa58a62947e6bb11a16')
        self.assertEqual(files['data/oblivion.esm']['sha256'], 'c85fad852fe77b42a8443094c703b349058322564cdc9982e15062b8db597b99')
        self.assertEqual(files['oblivion_default.ini']['sha256'], '1111363369502f4d3546435878b61b7744512b5e817c120796d4c8c8fd4a5f1a')
        report = json.loads((ROOT/'reports'/PROFILE/'inventory.json').read_bytes())['resources']
        self.assertEqual(len(report['bsa']['archives']), 6)
        self.assertEqual(len(next(iter(report['esm'].values()))['groups']), 56)
        self.assertEqual(report['sdp']['uniqueShaders'], 970)
