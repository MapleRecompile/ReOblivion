from base64 import b64decode, b64encode
from copy import deepcopy
import struct
from types import SimpleNamespace
import unittest

from tools.diff.run import BLOCKS, code, compare, fixture, vectors


class DifferentialDriverTests(unittest.TestCase):
    def setUp(self):
        self.ref = dict(regs=[0] * 16, memory=[b64encode(bytes(4096)).decode()] * 2)
        self.observed = deepcopy(self.ref)

    def test_mask_only_undefined_af(self):
        self.observed["regs"][8] = 16
        self.assertEqual(compare("integer", self.ref, self.observed), {})
        self.assertIn("EFLAGS", compare("entry", self.ref, self.observed))
        self.observed["regs"][8] |= 1
        self.assertIn("EFLAGS", compare("integer", self.ref, self.observed))

    def test_observes_stack_canary_and_writes(self):
        self.observed["memory"][0] = b64encode(bytes(4095) + b"x").decode()
        self.observed["regs"][14] = 1
        diff = compare("copy", self.ref, self.observed)
        self.assertEqual(diff["0x00018FFF"], [0, 120])
        self.assertIn("writeStart", diff)

    def test_live_nan_payload_is_significant(self):
        for result in (self.ref, self.observed):
            result["regs"][10] = 7
            result["regs"][13] = 0x7FF80000
        self.observed["regs"][12] = 1
        self.assertIn("ST0.lo", compare("caller", self.ref, self.observed))

    def test_inputs_are_replayable(self):
        self.assertEqual(vectors(), vectors())
        stack = b64decode(fixture("x87", 7)["memory"][0])
        self.assertEqual(struct.unpack_from("<I", stack, 0x804)[0], 0x7FC00000)

    def test_rejects_changed_code_and_reports_traps(self):
        with self.assertRaisesRegex(ValueError, "block changed"):
            code(SimpleNamespace(data=b""), BLOCKS["entry"])
        self.assertEqual(compare("entry", self.ref, {"trap": "failed"}), {"trap": "failed"})
