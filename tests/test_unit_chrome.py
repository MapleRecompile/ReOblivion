import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import unit_chrome


def manifest(driver,regions):
    return dict(profile='tes4-1.0.228-cb6aa2fb',schema=1,
                objects=[dict(source=k,sha256=v) for k,v in (
                    ('driver.cpp',driver),('regions.cpp',regions),('cold.cpp','unchanged'))],
                wasm={'sha256':driver})


class UnitChrome(unittest.TestCase):
    def test_only_driver(self):
        post=manifest('main','base')
        wide=manifest('wide','same')
        trial=manifest('packed','same')
        unit_chrome.verify(post,wide,trial)
        for bad in [wide,post,manifest('packed','other'),manifest('main','same')]:
            with self.assertRaises(ValueError):
                unit_chrome.verify(post,wide,bad)
        trial['objects'].pop()
        with self.assertRaises(ValueError):
            unit_chrome.verify(post,wide,trial)

    def test_frozen_client_and_order(self):
        with TemporaryDirectory() as tmp:
            root=Path(tmp)
            post=root/'build/post'
            a,b=root/'wide',root/'packed'
            for folder in (post,a,b):
                folder.mkdir(parents=True)
                record=manifest(folder.name,'base' if folder==post else 'same')
                (folder/'objects.json').write_text(json.dumps(record))
            def pair(*args,walk,modules):
                modules.setdefault('client',walk.name)
                return dict(wasmSha256=walk.name,moduleSha256=modules['client'])
            with patch.object(unit_chrome,'ROOT',root),patch.object(unit_chrome,'pair',pair), \
                    patch.object(unit_chrome,'digest',lambda path:path.parent.name):
                for order in (False,True):
                    result=unit_chrome.run(None,None,None,a,b,order)
                    self.assertEqual(list(result)[0],'candidate' if order else 'baseline')
                    self.assertEqual(result['candidate']['moduleSha256'],(b if order else a).name)
                with patch.object(unit_chrome,'digest',return_value='changed'),self.assertRaises(ValueError):
                    unit_chrome.run(None,None,None,a,b)
