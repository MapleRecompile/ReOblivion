"""Check the 1.0.228 player observer against the input executable."""
import unittest

from tools.analyze import pe
from tools.analyze.evidence import vtable, word


@unittest.skipUnless(pe.EXE.exists(),'requires staged PE')
class PlayerInput(unittest.TestCase):
    def test_player_singleton_and_transform(self):
        image,_,_=pe.load()
        def ins(pc):
            off=pc-pe.BASE
            return next(image.md.disasm_lite(image.data[off:off+15],pc))[2:]
        for caller,store in [(0x406183,0x406196),(0x45e0c4,0x45e0db)]:
            self.assertEqual(ins(caller),('call','0x653b80'))
            self.assertEqual(ins(store),('mov','dword ptr [0xad51d4], eax'))
            self.assertEqual(ins(store+5),('call','0x465fd0'))
        self.assertEqual(ins(0x465fd3),('mov','eax, dword ptr [esi + 0xc]'))
        for addr,offset,site in [(0xa302ac,0,0x653ba8),(0xa302a4,24,0x653bae),
                                 (0xa3025c,92,0x653bb5),(0xa30228,104,0x653bbc)]:
            table=vtable(image.data,addr-pe.BASE)
            name=table['descriptor']+8
            self.assertEqual(image.data[name:name+22],b'.?AVPlayerCharacter@@\0')
            self.assertEqual(word(image.data,table['locator']+4),offset)
            member=f'esi + {offset:#x}' if offset else 'esi'
            self.assertEqual(ins(site),('mov',f'dword ptr [{member}], {addr:#x}'))
        self.assertEqual(ins(0x654c8f),('lea','eax, [ebp + 0x2c]'))
        self.assertEqual(ins(0x654cab),('call','dword ptr [eax + 0x1e0]'))
        self.assertEqual(word(image.data,0xa302ac-pe.BASE+0x1e0),0x649e00)
        self.assertEqual(ins(0x649e03),('call','0x61bb90'))
        self.assertEqual(ins(0x61bb90),('fld','dword ptr [ecx + 0x28]'))

    @unittest.skipUnless((pe.ROOT/'generated/post/source-map.json').exists(),'requires post map')
    def test_quest_registration_and_dispatch(self):
        import json
        from tools.analyze.aot_virtuals import quest_replies
        from tools.analyze.renderer import original_instructions

        image,_,_=pe.load()
        mapping=json.loads((pe.ROOT/'generated/post/source-map.json').read_bytes())
        ins=original_instructions(image,sorted(int(k,16) for k in mapping),mapping)
        self.assertEqual(quest_replies(image,ins),{0x251d90:0x2566cb,0x251db0:0x25678f})
        for at in (0x2566cb,0x25678f,0x256799,0x16e8ce,0x196bc1,0x1966c5,0x176fde,0x176fe8):
            with self.subTest(at=at),self.assertRaises(ValueError):
                quest_replies(image,lambda pc: ('nop','') if pc==at else ins(pc))
