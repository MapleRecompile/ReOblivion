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
__attribute__((noinline)) void fn_00790280(X86 *RECOMP_CTX c) {
    {   /* 00790280 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00790281 MOV ESI,ECX */
    {   /* 00790283 CALL 0x802300 */
        c->r[4] -= 4; wr32(c->r[4], 0x790288u);
        recomp_call(c, 0x802300u);
    }
    c->eip = 0x790283u; recomp_jump(c, 0x790288u); return;
}
__attribute__((noinline)) void fn_00790288(X86 *RECOMP_CTX c) {
    {   /* 00790288 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79028du; recomp_jump(c, 0x7902a2u); return; }  /* 0079028d JE 0x7902a2 */
    c->eip = 0x79028du; recomp_jump(c, 0x79028fu); return;
}
__attribute__((noinline)) void fn_0079028f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x4u)));  /* 0079028f MOVZX EDX,word ptr [ESI + 0x4] */
    c->r[1] = rd32(0xb49468u);  /* 00790293 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 00790299 MOV EAX,dword ptr [ECX] */
    {   /* 0079029b PUSH 0x29 */
        uint32_t v_ = 0x29u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079029d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079029e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079029f CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x7902a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x79029fu; recomp_jump(c, 0x7902a2u); return;
}
__attribute__((noinline)) void fn_007902a2(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007902a2 MOV EAX,ESI */
    {   /* 007902a4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007902a5 RET 0x4 */
}
__attribute__((noinline)) void fn_007902b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb4ba40u;  /* 007902b0 MOV EAX,0xb4ba40 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007902b5 RET */
}
bool unit_00790280(X86* c, uint32_t va) {
    switch (va) {
    case 0x790280: fn_00790280(c); return true;
    case 0x790288: fn_00790288(c); return true;
    case 0x79028f: fn_0079028f(c); return true;
    case 0x7902a2: fn_007902a2(c); return true;
    case 0x7902b0: fn_007902b0(c); return true;
    default: return false;
    }
}
