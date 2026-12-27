"""Verify the calling conventions at the three original sorters."""
import json
import unittest

from tools.analyze import pe
from tools.analyze.aot_virtuals import sort_comparators
from tools.analyze.renderer import original_instructions

MAP=pe.ROOT/'generated/post/source-map.json'


@unittest.skipUnless(pe.EXE.exists() and MAP.exists(),'requires staged PE and post map')
class SortComparators(unittest.TestCase):
    def test_registration_and_dispatch(self):
        image,_,_=pe.load()
        mapping=json.loads(MAP.read_bytes())
        ins=original_instructions(image,sorted(int(k,16) for k in mapping),mapping)
        entries=sort_comparators(image,ins)
        self.assertEqual(len(entries),14)
        self.assertEqual(entries[0x51fc0],0x58fe6)
        self.assertEqual(entries[0x1c60a0],0x1c7040)
        for at in (0x58fe6,0x58ff7,0x1c704d,0x2055c7,0x2055cb,
                   0x459da7,0x458457,0x36a624,0x563f8a,0x563f91):
            with self.subTest(at=at),self.assertRaisesRegex(ValueError,'comparator'):
                sort_comparators(image,lambda pc: ('nop','') if pc==at else ins(pc))
