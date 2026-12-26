from pathlib import Path
import tempfile
import unittest

from tools.export.bulk import controlled, dispatch, finish_unit
from tools.core_loader import translator
from tools.diff.synthetic import image_for_tests


class WholeProgram(unittest.TestCase):
    def test_dispatch_shards(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            first=finish_unit(root,'one.cpp',['// header\n'],[0x401000,0x401011])
            second=finish_unit(root,'two.cpp',['// header\n'],[0x420000])
            self.assertEqual((root/'one.cpp').read_text().count('return true;'),2)
            self.assertIn('unit_00420000',dispatch([first,second]))
            for invalid in ([second,first],[first,first],[]):
                with self.assertRaises(ValueError):
                    dispatch(invalid)

    def test_yield_at_instruction(self):
        kit,_=translator()
        from recompcore.translate import translate_block
        with tempfile.TemporaryDirectory() as tmp:
            image=image_for_tests(kit,Path(tmp))
            stops={}
            engine=controlled(kit,image,stops)
            for raw,code in [('cc',5),('0f31',6),('0fa2',7),('ffe0',None)]:
                image.data=bytearray(image.data)
                size=len(raw)//2
                image.data[0x1000:0x1000+size]=bytes.fromhex(raw)
                body='\n'.join(translate_block(kit,engine,[(0x1000,size)]))
                if code:
                    self.assertIn(f'reob_stop(c,{code}u,0x401000u)',body)
                else:
                    self.assertIn('recomp_jump(c,t_)',body)
                    self.assertNotIn('TAIL_FN',body)
