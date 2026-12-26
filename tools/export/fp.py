"""Narrow x87 qNaN propagation for adjacent FLD m32 + FADD/FMUL m32."""

from hashlib import sha256
import re


AUDITED = {
    "runtime/x86.h": "d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d",
    "tools/recomp/translate.py": "f8c130413a4cc57d50d50dafc97b048651130b9989e294253331cb7c1e245921",
}

# Wasm floating-point conversions may canonicalize NaNs. Keep the two original
# operands as integers through selection, widening and the immediate FSTP.
PRELUDE = r"""
#include <bit>
template<bool Multiply>
static inline double reob_x87_binary(X86 *c, uint32_t left, uint32_t right) {
    const auto a = left & 0x7fffffffu, b = right & 0x7fffffffu;
    const bool signaling = (a > 0x7f800000u && a < 0x7fc00000u) ||
                           (b > 0x7f800000u && b < 0x7fc00000u);
    if (!signaling && (a >= 0x7fc00000u || b >= 0x7fc00000u)) {
        // Larger significand wins. Equal payloads prefer positive.
        uint32_t q = a == b ? left & right : (a > b ? left : right);
        uint64_t bits = (uint64_t(q >> 31) << 63) | 0x7ff0000000000000ull |
                        (uint64_t(q & 0x7fffff) << 29);
        return std::bit_cast<double>(bits);
    }
    // In particular, infinity * zero and infinity + -infinity still set IE.
    const double lhs = ST(c, 0), rhs = std::bit_cast<float>(right);
    return fx87(c, Multiply ? lhs * rhs : lhs + rhs);
}

static inline float reob_x87_store(const X86 *c, double value) {
    const auto bits = std::bit_cast<uint64_t>(value);
    if ((bits & 0x7ff8000000000000ull) == 0x7ff8000000000000ull) {
        uint32_t q = uint32_t(bits >> 63) << 31 | 0x7f800000u |
                     uint32_t((bits >> 29) & 0x7fffff);
        return std::bit_cast<float>(q);
    }
    return fto_float(c, value);
}
"""


class X87Adapter:
    """Audit once per export, emit PRELUDE once per C++ unit, adapt each function."""

    def __init__(self, kit):
        for name, expected in AUDITED.items():
            if sha256((kit / name).read_bytes()).hexdigest() != expected:
                raise ValueError(f"re-audit x87 emission before using changed {name}")
        self.counts = {"add": 0, "multiply": 0, "store": 0}

    def adapt(self, lines):
        result = list(lines)
        statements = [line.partition("/*")[0].strip() for line in lines]
        for i in range(len(lines) - 4):
            push, brace, load, op, end = statements[i:i+5]
            if brace != "{" or end != "}":
                continue
            lhs = re.fullmatch(r"fpush\(c, \(double\)rdf32\(([^;]+)\)\);", push)
            rhs = re.fullmatch(r"double v_ = \(double\)rdf32\(([^;]+)\);", load)
            binary = re.fullmatch(r"fset\(c, 0, fx87\(c, ST\(c, 0\) ([+*]) v_\)\);", op)
            if not (lhs and rhs and binary):
                continue
            multiply = binary[1] == "*"
            self.counts["multiply" if multiply else "add"] += 1
            # Preserve load order and the original push. Labels or intervening
            # instructions prevent this match, including split-block entries.
            result[i:i+4] = [
                f"    {{ const uint32_t left_ = rd32({lhs[1]});",
                "      fpush(c, (double)std::bit_cast<float>(left_));",
                f"      const uint32_t right_ = rd32({rhs[1]});",
                f"      fset(c, 0, reob_x87_binary<{str(multiply).lower()}>(c, left_, right_));",
            ]
            tail = statements[i+5:i+9]
            if (len(tail) == 4 and tail[0] == "{" and tail[2:] == ["fdrop(c);", "}"]
                    and re.fullmatch(r"wrf32\([^;]+, fto_float\(c, ST\(c, 0\)\)\);", tail[1])):
                result[i+6] = result[i+6].replace("fto_float(", "reob_x87_store(")
                self.counts["store"] += 1
        return result
