from collections import Counter
import unittest

from tools.perf.spike_subset import bodies, evaluate, pack


class SpikeSubset(unittest.TestCase):
    def test_length_proxy_excludes_name_and_length_fields(self):
        def field(b):
            return bytes([len(b)])+b
        names=b'\2\0'+field(b'other')+b'\1'+field(b'fn_00401234(X86*)')
        custom=field(b'name')+b'\1'+field(names)
        data=b'\0asm\1\0\0\0\x0a'+field(b'\2'+field(b'AA')+field(b'BBB'))+b'\0'+field(custom)
        self.assertEqual(bodies(data,{0x401234}),{0x401234:3})
        with self.assertRaises(ValueError):
            bodies(data,{0x401235})

    def test_cost_cap_requires_two_smaller_groups(self):
        groups={0:[0,1],512:[512],1024:[1024]}
        train={0:5,1:5,512:8,1024:8}
        cost={0:2,1:3,512:3,1024:3}
        self.assertEqual(pack(groups,train,cost,2,6),(512,1024))
        self.assertEqual(pack(groups,train,cost,1,6),(0,))

    def test_held_data_does_not_affect_choice(self):
        rows=[(1,10,0),(513,6,2),(514,3,5),(1025,3,50)]
        old=Counter({0:2})
        cost={p:1 for p,_,_ in rows}
        a=evaluate(rows,old,cost,2,75)['plans']
        b=evaluate([(p,n,100-k) for p,n,k in reversed(rows)],old,cost,2,75)['plans']
        for name in a:
            self.assertEqual(a[name].get('bases'),b[name].get('bases'))
        self.assertEqual(a['minZones50']['zones'],2)
        self.assertEqual(a['compact']['held'],7)
        self.assertEqual(a['newOnly']['added'],3)
        self.assertEqual(a['existingOnly']['existingPCs'],2)
