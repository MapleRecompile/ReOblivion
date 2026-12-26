import json
from types import SimpleNamespace
import struct
import tempfile
from pathlib import Path
import unittest

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from tools.analyze.cfg import Graph, write, TABLE
from tools.analyze.evidence import BASE, switch, vtable, RDATA


def synthetic(code):
    source = SimpleNamespace(md=Cs(CS_ARCH_X86,CS_MODE_32), data=bytes(0x1000)+code)
    graph = Graph(source,{},(0x1000,len(source.data)))
    graph.add(0x1000,'entry',0)
    graph.fixed_point()
    return graph


class ControlFlow(unittest.TestCase):
    def test_backward_target_and_unreachable_trap(self):
        g=synthetic(bytes.fromhex('90 90 75 FD C3 CC'))
        self.assertEqual([(p,k,t) for p,run,k,t in g.blocks()],
                         [(4096,'fallthrough',(4097,)),(4097,'branch',(4097,4100)),(4100,'return',())])
        self.assertFalse(g.traps)
        self.assertEqual(synthetic(b'\xcc').traps,{4096:'int3'})

    def test_interior_must_be_rejected(self):
        g=synthetic(bytes.fromhex('B8 00 00 00 00 EB FA'))
        self.assertEqual(g.rejected[0]['rva'],0x1001)
        with tempfile.TemporaryDirectory() as folder:
            report=write(g,{},Path(folder))
            self.assertEqual(report['blockedEdges'],1)
            self.assertEqual(len(json.loads((Path(folder)/'cfg.json').read_text())['blocks']),1)

    def test_switch_guards(self):
        code=bytes.fromhex('83 F8 01 77 09 FF 24 85 0F 10 40 00 C3 C3 C3')
        g=synthetic(code+struct.pack('<II',BASE+0x100c,BASE+0x100d))
        self.assertEqual(g.switches[0x1005]['targets'],[0x100c,0x100d])
        self.assertEqual(g.sizes[0x100f],TABLE)
        self.assertFalse(g.rejected)
        self.assertFalse(synthetic(code).switches)

    def test_selective_switches_require_a_reached_site(self):
        code=bytes.fromhex('83 F8 01 77 09 FF 24 85 0F 10 40 00 C3 C3 C3')
        data=bytes(0x1000)+code+struct.pack('<II',BASE+0x100c,BASE+0x100d)
        image=SimpleNamespace(md=Cs(CS_ARCH_X86,CS_MODE_32),data=data)
        g=Graph(image,{},(0x1000,len(data)))
        g.add(0x1000,'entry',0)
        g.walk()
        g.discover_switches([])
        self.assertFalse(g.switches)
        with self.assertRaises(ValueError):
            g.discover_switches([0x1006])
        g.discover_switches([0x1005])
        g.walk()
        self.assertEqual(g.edges[0x1005],('switch',(0x100c,0x100d)))
        self.assertNotIn(0x1005,g.indirect)

    def test_byte_mapped_index(self):
        data=bytearray(0x1020)
        data[0x1010:0x1013]=bytes([1,0,1])
        struct.pack_into('<II',data,0x1014,BASE+0x100c,BASE+0x100d)
        trace=[(0,'cmp','eax, 2'),(3,'ja','0x40100f'),
               (5,'movzx','ecx, byte ptr [eax + 0x401010]'),
               (12,'jmp','dword ptr [ecx*4 + 0x401014]')]
        self.assertEqual(switch(data,trace,lambda r:False)['targets'],[0x100c,0x100d])
        self.assertIsNone(switch(data,trace,lambda r:r==5))
        self.assertIsNone(switch(data,trace[1:],lambda r:False))
        trace[0]=(0,'cmp','edx, 2')
        self.assertIsNone(switch(data,trace,lambda r:False))

    def test_table_without_locator(self):
        d=bytearray(RDATA[0]+32)
        struct.pack_into('<II',d,RDATA[0]+4,BASE+0x1000,BASE+0x1010)
        self.assertIsNone(vtable(d,RDATA[0]+4))
