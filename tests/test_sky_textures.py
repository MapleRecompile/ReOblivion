"""Check both wrappers and the queued texture reply against the staged PE."""
import json
import unittest

from tools.analyze import pe
from tools.analyze.aot_virtuals import sky_texture_replies
from tools.analyze.renderer import original_instructions

MAP=pe.ROOT/'generated/post/source-map.json'


@unittest.skipUnless(pe.EXE.exists() and MAP.exists(),'requires staged PE and post map')
class SkyTextures(unittest.TestCase):
    def test_texture_registration_and_dispatch(self):
        image,_,_=pe.load()
        mapping=json.loads(MAP.read_bytes())
        ins=original_instructions(image,sorted(int(k,16) for k in mapping),mapping)
        self.assertEqual(sky_texture_replies(image,ins),{
            0x136340:0x130b93,0x1363a0:0x130b9a,0x136400:0x13137d,0x136430:0x13138e,
            0x136460:0x131ccd,0x136490:0x131cde,0x1364c0:0x138365,0x1364f0:0x1383b0})
        for at in (0x130b9a,0x130ba8,0x1313ad,0x138734,0x1386de,0x135444,0x138268,
                   0x138d96,0x138da8,0x138c99,0x138d0f,0x138c3d,0x138c41,0x138c43):
            with self.subTest(at=at),self.assertRaisesRegex(ValueError,'changed sky texture path'):
                sky_texture_replies(image,lambda pc: ('nop','') if pc==at else ins(pc))
