import os
import struct
from types import SimpleNamespace as NS
import unittest

from tools.analyze import pe
from tools.core_loader import activate


class Mapping(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        activate()

    def test_overlaps(self):
        for base, size, stack in [(0x500000,pe.SIZE,4096),(pe.BASE,0x800001,4096),
                                  (pe.BASE,pe.SIZE,0x200000)]:
            with self.assertRaises(ValueError):
                pe.layout(base, size, stack)
        for arena in (512,768,1024):
            config = pe.layout(pe.BASE,pe.SIZE,0x100000,arena)
            self.assertEqual(int(config['regions']['heap']['endVA'],16),arena<<20)
        with self.assertRaises(ValueError):
            pe.check_spans([(100,16,'a'),(100,1,'b')],200)

    def test_tls_callbacks(self):
        index = pe.check_spans([(0x10,0x10,('code','rx')),(0x20,0x30,('data','rw'))],0x50)
        tls = NS(StartAddressOfRawData=0x20, EndAddressOfRawData=0x30,
                 AddressOfIndex=0x30, AddressOfCallBacks=0x48, SizeOfZeroFill=0)
        data = bytearray(0x50)
        struct.pack_into('<I',data,0x48,0x10)
        self.assertEqual(pe.tls_info(data,0,tls,index)['callbacks'],[pe.hx(0x10)])
        with self.assertRaisesRegex(ValueError,'expected empty'):
            pe.tls_info(data,0,tls,index,True)
        with self.assertRaisesRegex(ValueError,'truncated'):
            pe.tls_info(data[:-1],0,tls,index)
        struct.pack_into('<I',data,0x48,0x20)
        with self.assertRaisesRegex(ValueError,'permissions'):
            pe.tls_info(data,0,tls,index)
        tls.EndAddressOfRawData = 0x51
        with self.assertRaisesRegex(ValueError,'truncated'):
            pe.tls_info(data,0,tls,index)

    def test_ordinal(self):
        iat = NS(VirtualAddress=4,Size=8)
        rows = [[4,'KERNEL32.dll','GetLastError'],[8,'DSOUND.dll',11]]
        named = {4:'GetLastError'}
        table = pe.import_table(rows,named,0,iat)
        self.assertEqual(table[1]['ordinal'],11)
        self.assertEqual(table[0]['stackWords'],0)
        for bad in (rows[:1],rows+rows,[[12,'DSOUND.dll',11],rows[0]]):
            with self.assertRaises(ValueError):
                pe.import_table(bad,named,0,iat)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE'), 'requires staged input')
    def test_mapping(self):
        for path, data in pe.inspect().items():
            self.assertEqual(pe.json.loads(path.read_bytes()),data,path.name)
