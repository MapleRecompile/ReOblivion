import json
import os
import unittest
from types import SimpleNamespace

import capstone

from tools.analyze import pe
from tools.export.refine import verify_seed, extend


class Evidence(unittest.TestCase):
    def test_requires_matching_store_and_call_boundaries(self):
        image = SimpleNamespace(md=capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32),
                                data=bytes.fromhex('c7050001500020004000 ff1500015000'))
        row = dict(kind='stored-callback', rva='20', sourceRva='0', callRva='a', slotVA='500100')
        mapping = {pe.hx(0): dict(endRva='10')}
        self.assertEqual(verify_seed(image, row, [0], mapping), (32, 0))
        for bad in (dict(rva='21'), dict(callRva='b'), dict(slotVA='500101'),
                    dict(sourceRva='-1'), dict(sourceRva='11'), dict(kind='guess')):
            with self.assertRaises(ValueError):
                verify_seed(image, row | bad, [0], mapping)

    @unittest.skipUnless(os.environ.get('REOBLIVION_IMAGE') and
                         (pe.ROOT/'analysis'/pe.PROFILE/'cfg.json').exists(), 'requires staged CFG')
    def test_tls_thunk_and_return(self):
        image, _, _ = pe.load()
        mapping = {pe.hx(0x568257): dict(endRva='56827F'),
                   pe.hx(0x56827F): dict(endRva='56828A')}
        seed = json.loads((pe.CONFIG/'observed.json').read_text())[0]
        blocks = extend(image, mapping, [seed])
        self.assertEqual([(r, k) for r, _, k, _ in blocks],
                         [(0x568012, 'iat-call'), (0x568018, 'return')])
        mapping[pe.hx(0x568011)] = dict(endRva='568018')
        with self.assertRaisesRegex(ValueError, 'overlapping-instruction'):
            extend(image, mapping, [seed])
