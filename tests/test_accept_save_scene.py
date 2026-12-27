import json
import unittest
from unittest.mock import patch

from tools.accept_save_scene import verify


class SaveScene(unittest.TestCase):
    def run_pair(self,*,gap=0,digest='same',warm_engine=0,variation=True):
        meta={'engine':{'encodedBytes':7},'restored':False}
        manifests=[('catalog',2)]
        def browser(*args,restart,**kwargs):
            common=dict(after=[1],frames=120,menus=[1004],saveBytes=10,saveOpens=[{'result':9}],
                        last=dict(frame=120,checked=640*480,changed=20))
            cold=dict(common,resume=False,before=[],entry=0x51e6e0,digest='same',
                      previews=[dict(variation=variation)],io=dict(arrived=dict(bytes=12)),
                      saveIO=dict(writes=1,events=[dict(tes4Signature=True)]))
            restart(json.dumps(cold),[('/engine/e',0,7),('/assets/a',0,3)])
            self.assertTrue(meta['restored'])
            self.assertFalse(manifests)
            manifests.append(('catalog',2))
            ok=dict(result=1,handle=9)
            warm=dict(common,resume=True,before=[1],entry=0x45ea00,digest=digest,
                      io=dict(arrived=dict(bytes=2+warm_engine)),
                      saveIO=dict(writes=0,events=[
                          dict(ok,op='ReadFile',at=0,bytes=4),dict(ok,op='ReadFile',at=4+gap,bytes=6-gap),
                          dict(ok,op='CloseHandle')]))
            return json.dumps(warm),[('/engine/e',0,warm_engine)] if warm_engine else []
        with patch('tools.accept_save_scene.check_browser',browser):
            return verify(None,{}, {},meta,manifests)

    def test_restart_evidence(self):
        self.assertEqual(self.run_pair()['reopened']['readCoverage'],10)
        for change in [dict(gap=1),dict(digest='other'),dict(warm_engine=1),dict(variation=False)]:
            with self.subTest(change=change),self.assertRaises(ValueError):
                self.run_pair(**change)
