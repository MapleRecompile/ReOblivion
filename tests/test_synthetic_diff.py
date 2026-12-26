from base64 import b64decode
from copy import deepcopy
import struct
import unittest

from tools.diff.synthetic import COUNT, PAGE, PC, RUN, SAMPLES, differences, fixture


class SyntheticTests(unittest.TestCase):
    def test_slots_and_vectors(self):
        self.assertLessEqual(len(SAMPLES), 16)
        for name, raw in SAMPLES.items():
            self.assertLessEqual(len(bytes.fromhex(raw)), 32, name)
        for name in RUN:
            for index in range(COUNT):
                case = fixture(name, index)
                self.assertEqual(len(b64decode(case["memory"][0])), 4096)
                self.assertEqual(case["pc"], PC[name])

    def test_tables(self):
        for name, target in (("indirect", "stdcall"), ("virtual", "thiscall"), ("switch", "case0")):
            row = fixture(name, 0)
            data = b64decode(row["memory"][0])
            self.assertEqual(struct.unpack_from("<I", data, 0x100)[0], PC[target])
            if name == "virtual":
                self.assertEqual(struct.unpack_from("<I", data, row["initial"][1] - PAGE)[0], PAGE + 0x100)

    def test_flag_masks(self):
        ref = dict(regs=[0]*16, xmm=[0]*8, memory=["AA=="])
        for count, mask in ((0, 0), (1, 16), (2, 2064), (32, 0), (33, 16)):
            got = deepcopy(ref)
            got["regs"][8] = mask
            case = dict(initial=[0, count])
            self.assertFalse(differences("shl", case, ref, got))
            got["regs"][8] |= 1
            self.assertIn("EFLAGS", differences("shl", case, ref, got))

    def test_xmm_and_memory(self):
        ref = dict(regs=[0]*16, xmm=[0]*8, memory=["AA=="])
        got = deepcopy(ref)
        got["xmm"][7] = 1
        got["memory"] = ["AQ=="]
        self.assertEqual(set(differences("sse", {}, ref, got)), {"xmm", "0x00018000"})
