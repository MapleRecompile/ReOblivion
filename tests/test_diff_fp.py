from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.export import fp


class AdapterTests(unittest.TestCase):
    def test_audit_guard(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            (root / "runtime").mkdir()
            (root / "runtime/x86.h").write_text("unreviewed")
            with self.assertRaisesRegex(ValueError, "re-audit"):
                fp.X87Adapter(root)

    def test_only_adjacent_m32(self):
        with patch.object(fp, "AUDITED", {}):
            adapter = fp.X87Adapter(Path("."))
        lines = ["fpush(c, (double)rdf32(a));", "{", "double v_ = (double)rdf32(b);",
                 "fset(c, 0, fx87(c, ST(c, 0) + v_));", "}",
                 "{", "wrf32(addr, fto_float(c, ST(c, 0)));", "fdrop(c);", "}"]
        for before, after in ((" + ", " - "), ("rdf32", "rdf64"), ("ST(c, 0)", "ST(c, 1)")):
            other = [line.replace(before, after) for line in lines]
            self.assertEqual(adapter.adapt(other), other)
        split = lines[:1] + ["label:"] + lines[1:]
        self.assertEqual(adapter.adapt(split), split)
        rewritten = adapter.adapt(lines)
        self.assertEqual(adapter.counts, {"add": 1, "multiply": 0, "store": 1})
        self.assertEqual(adapter.adapt(rewritten), rewritten)

    @unittest.skipUnless(shutil.which("clang++"), "needs clang++")
    def test_invalid_goes_to_runtime_but_qnan_does_not(self):
        stub = """
        #include <cstdint>
        #include <cassert>
        #include <cmath>
        struct X86 { double top; int calls; };
        double ST(X86 *c, int) { return c->top; }
        double fx87(X86 *c, double value) {
            ++c->calls;
            assert(std::isnan(value));
            return -42;
        }
        float fto_float(const X86 *, double v) { return float(v); }
        """
        checks = """
        int main() {
            X86 c{INFINITY, 0};
            assert(reob_x87_binary<true>(&c, 0x7f800000, 0) == -42);
            assert(reob_x87_binary<false>(&c, 0x7f800000, 0xff800000) == -42);
            auto q = reob_x87_binary<true>(&c, 0x7f800000, 0xffc00005);
            assert(std::bit_cast<uint32_t>(reob_x87_store(&c, q)) == 0xffc00005);
            assert(c.calls == 2);
        }
        """
        with TemporaryDirectory() as temp:
            test = Path(temp) / "fp"
            subprocess.run(["clang++", "-std=c++20", "-x", "c++", "-", "-o", test],
                           input=stub + fp.PRELUDE + checks, text=True, check=True)
            subprocess.run([test], check=True)
