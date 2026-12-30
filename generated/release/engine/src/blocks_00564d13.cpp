#include "layout.h"
#include "x86.h"
#include "intrinsics.h"
// The guest CALL already pushed the continuation. Transfer control to the
// outer dispatcher before the translator's synthetic fallthrough can run.
#define REOB_TRANSFER(ctx, va) do { uint32_t next_ = (va); (ctx)->eip = next_; return; } while (0)
#define recomp_call REOB_TRANSFER
#define recomp_shim_call REOB_TRANSFER
#define recomp_jump REOB_TRANSFER
#define recomp_return(ctx) do { return; } while (0)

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

extern unsigned reob_fault;
void reob_stop(X86*,unsigned,unsigned);
__attribute__((noinline)) void fn_00964d13(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964d13 RET */
}
__attribute__((noinline)) void fn_00964d14(X86 *RECOMP_CTX c) {
    {   /* 00964d14 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964d16 CALL 0x965889 */
        c->r[4] -= 4; wr32(c->r[4], 0x964d1bu);
        recomp_call(c, 0x965889u);
    }
    c->eip = 0x964d16u; recomp_jump(c, 0x964d1bu); return;
}
__attribute__((noinline)) void fn_00964d1b(X86 *RECOMP_CTX c) {
    {   /* 00964d1b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964d1c RET */
}
__attribute__((noinline)) void fn_00964d1d(X86 *RECOMP_CTX c) {
    {   /* 00964d1d PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964d1f PUSH 0xa60d00 */
        uint32_t v_ = 0xa60d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964d24 CALL 0x966478 */
        c->r[4] -= 4; wr32(c->r[4], 0x964d29u);
        recomp_call(c, 0x966478u);
    }
    c->eip = 0x964d24u; recomp_jump(c, 0x964d29u); return;
}
__attribute__((noinline)) void fn_00964d29(X86 *RECOMP_CTX c) {
    {   /* 00964d29 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964d2b CMP dword ptr [EBP + 0x8],ESI */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x964d2eu; recomp_jump(c, 0x964d39u); return; }  /* 00964d2e JNE 0x964d39 */
    c->eip = 0x964d2eu; recomp_jump(c, 0x964d30u); return;
}
__attribute__((noinline)) void fn_00964d30(X86 *RECOMP_CTX c) {
    {   /* 00964d30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964d31 CALL 0x964c48 */
        c->r[4] -= 4; wr32(c->r[4], 0x964d36u);
        recomp_call(c, 0x964c48u);
    }
    c->eip = 0x964d31u; recomp_jump(c, 0x964d36u); return;
}
bool unit_00964d13(X86* c, uint32_t va) {
    switch (va) {
    case 0x964d13: fn_00964d13(c); return true;
    case 0x964d14: fn_00964d14(c); return true;
    case 0x964d1b: fn_00964d1b(c); return true;
    case 0x964d1d: fn_00964d1d(c); return true;
    case 0x964d29: fn_00964d29(c); return true;
    case 0x964d30: fn_00964d30(c); return true;
    default: return false;
    }
}
