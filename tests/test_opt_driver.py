import unittest

from tools.perf import opt_driver as opt


def code(*items):
    return opt.size(len(items))+b''.join(map(opt.block,items))


def fixture():
    a,b,c=opt.STUB,b'\0\x01\x0b',b'\0'+b'\x01'*132+b'\x0b'
    std={1:b'\1\x60\0\0',3:b'\3\0\0\0',5:b'\1\0\1',6:b'\1\x7f\1\x41\0\x0b',7:b'\0',
         10:code(a,b,c),11:b'\1\0\x41\0\x0b\3abc'}
    meta={b'name':b'\1'+opt.block(opt.indexed_names(3)),b'.debug_info':b'offsets',
          b'target_features':b'\0',b'producers':b'\0'}
    return std,meta


class OptDriver(unittest.TestCase):
    def setUp(self):
        self.std,self.meta=fixture()
        self.selected={0,2}
        slim,self.ids=opt.skeleton(self.std,self.meta,3,self.selected)
        self.compact,self.info,_=opt.parse(slim)

    def apply(self):
        return opt.transplant(self.std,self.meta,self.selected,self.ids,opt.module(self.compact,self.info))

    def test_regenerate_only_selected_and_keep_original_trap(self):
        self.assertNotIn(11,self.compact)
        self.assertEqual(self.compact[10],code(opt.STUB,opt.STUB,b'\0'+b'\1'*132+b'\x0b'))
        self.compact[10]=code(opt.STUB,opt.STUB,b'\0\x0b')
        data,stats=self.apply()
        std,meta,count=opt.parse(data)
        self.assertEqual(count,3)
        self.assertEqual(std,{**self.std,10:code(opt.STUB,b'\0\1\x0b',b'\0\x0b')})
        self.assertEqual(stats,dict(selected=2,changed=1,before=137,after=5))
        self.assertEqual(meta,{k:v for k,v in self.meta.items() if k!=b'.debug_info'})

    def test_reject_changed_signatures_indices_and_other_sections(self):
        for k in (1,3,5,6,7):
            original=self.compact[k]
            self.compact[k]+=b'\0'
            with self.assertRaisesRegex(ValueError,'ABI'):
                self.apply()
            self.compact[k]=original
        self.info[b'name']=self.info[b'name'].replace(b'f1',b'f2')
        with self.assertRaisesRegex(ValueError,'function indices'):
            self.apply()

    def test_reject_modified_stub_and_lost_function(self):
        normal=b'\0\x0b'
        for bodies in [(opt.STUB,normal,normal),(normal,opt.STUB,normal),(opt.STUB,)*3]:
            self.compact[10]=code(*bodies)
            with self.assertRaises(ValueError):
                self.apply()

    def test_unexpected_table_import_or_truncation(self):
        data=opt.module(self.std,self.meta)
        for suffix in (b'\2\1\0',b'\4\1\0',b'\x0a\1\0'):
            with self.assertRaises(ValueError):
                opt.parse(data+suffix)
        with self.assertRaises(ValueError):
            opt.parse(data[:-1])
        for n in (0,127,128,65535,2**32-1):
            val=opt.size(n)
            self.assertEqual(opt.number(val,0,len(val)),(n,len(val)))
        for n in (-1,2**32):
            with self.assertRaises(ValueError):
                opt.size(n)
