import unittest

from tools.perf.driver_sizes import compare, inspect
from tools.perf.state_access import leb


def block(data):
    return leb(len(data))+data


def fixture(rows):
    count=leb(len(rows))
    labels=count+b''.join(leb(i)+block(name) for i,(name,_) in enumerate(rows))
    bodies=count+b''.join(block(code) for _,code in rows)
    return (b'\0asm\1\0\0\0'+b'\x0a'+block(bodies)+
            b'\0'+block(block(b'name')+b'\0'+block(block(b'test'))+b'\1'+block(labels)))


class DriverSizes(unittest.TestCase):
    def test_match_names_after_reordering_and_keep_each_zone_family(self):
        short=b'\0\x0b'
        long=b'\0'+b'\x01'*130+b'\x0b'
        zone=b'zone_00402000(X86*)'
        stack=b'stack_zone_00402000(X86*)'
        cold=(b'fn_00402000(X86*)',short)
        meta,old=inspect(fixture([(b'run',short),(zone,long),(stack,short),cold]))
        _,new=inspect(fixture([(stack,short),(b'run',long),(b'arena_zone_00402000',long),cold]))
        self.assertEqual(meta['functions'],4)
        self.assertEqual(meta['bodyBytes'],138)
        self.assertEqual(len(old),3)
        report=compare(old,new,True)
        self.assertEqual(report['run']['deltaBytes'],130)
        self.assertEqual(report['zone']['removedBytes'],132)
        self.assertEqual(report['arena_zone']['addedBytes'],132)
        self.assertEqual(report['stack_zone']['identical'],1)
        self.assertTrue(report['functions']['stack_zone_00402000']['identical'])
        self.assertEqual(report['total']['identicalBytes'],2)
        self.assertEqual(report['total']['changed'],1)

    def test_same_size_does_not_imply_identical(self):
        counts=compare({'run':b'abc'},{'run':b'xyz'})['run']
        self.assertEqual(counts['sameSizeChanged'],1)
        self.assertEqual(counts['identical'],0)
        self.assertEqual(counts['deltaBytes'],0)

    def test_helper_boundary_does_not_include_same_named_cold_helpers(self):
        def sample(helper):
            names=[b'run',helper,b'reob_initialize',b'zone_00402000(X86*)',helper]
            return inspect(fixture([(n,b'\0\x0b') for n in names]))[1]
        report=compare(sample(b'rep_movsd'),sample(b'start_cpu'))
        self.assertEqual(report['removedNames'],['driver.rep_movsd'])
        self.assertEqual(report['addedNames'],['driver.start_cpu'])
        self.assertEqual(report['hot']['identical'],2)
        self.assertEqual(report['total']['after'],3)

    def test_bad_indices_lengths_and_ambiguous_names(self):
        row=(b'run',b'\0\x0b')
        valid=fixture([row])
        for bad in [b'',valid[:-1],valid+b'\0\x80',valid+b'\x02\x01\0',
                    fixture([row,row]),fixture([(b'unrelated',row[1])]),
                    valid.replace(b'\0\3run',b'\1\3run')]:
            with self.assertRaises(ValueError):
                inspect(bad)
