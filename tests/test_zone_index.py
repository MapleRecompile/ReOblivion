import unittest

from tools.perf.zone_index import indices, specialize


def zone(base,pcs):
    body=''.join(f'    case {pc:#x}u:\n        hot_{pc:08x}(c);\n        return true;\n' for pc in pcs)
    return f'''__attribute__((noinline)) bool zone_{base:08x}(unsigned va) {{
    switch (va) {{
{body}    default: return false;
    }}
}}
'''


class ZoneIndex(unittest.TestCase):
    def test_every_offset_and_hole(self):
        group=[0x401000,0x401003,0x40117a,0x40117b,0x4011ff]
        small=[0x401200,0x401201,0x401202,0x401203]
        pcs=small+group
        tables=indices(pcs)
        self.assertEqual(set(tables),{0x401000})
        for slot,index in enumerate(tables[0x401000]):
            pc=slot+0x401000
            self.assertEqual(group[index-1] if index else None,pc if pc in group else None)
        code,changed=specialize(zone(0x401000,group)+zone(0x401200,small),pcs)
        self.assertEqual(changed,set(tables))
        self.assertNotIn('00401200',code)
        self.assertIn('default: return false;',code)
        for i,pc in enumerate(group,1):
            self.assertIn(f'case {i}u:\n        hot_{pc:08x}(c);',code)

    def test_reject_unknown_layout(self):
        pcs=list(range(0x401000,0x401005))
        code=zone(pcs[0],pcs)
        for bad in (code+code,code.replace('switch (va)','switch (other)'),
                    code.replace('0x401001u','0x401000u'),code.replace('default: return false;','')):
            with self.assertRaises(ValueError):
                specialize(bad,pcs)
        for bad in (pcs+pcs,list(range(256))):
            with self.assertRaises(ValueError):
                indices(bad)
