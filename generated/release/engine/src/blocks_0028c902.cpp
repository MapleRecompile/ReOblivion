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
__attribute__((noinline)) void fn_0068c902(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0068c902 MOV ECX,dword ptr [EDI + 0x3c] */
    {   /* 0068c905 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68c907u; recomp_jump(c, 0x68c910u); return; }  /* 0068c907 JE 0x68c910 */
    c->eip = 0x68c907u; recomp_jump(c, 0x68c909u); return;
}
__attribute__((noinline)) void fn_0068c909(X86 *RECOMP_CTX c) {
    {   /* 0068c909 CALL 0x4f0420 */
        c->r[4] -= 4; wr32(c->r[4], 0x68c90eu);
        recomp_call(c, 0x4f0420u);
    }
    c->eip = 0x68c909u; recomp_jump(c, 0x68c90eu); return;
}
__attribute__((noinline)) void fn_0068c90e(X86 *RECOMP_CTX c) {
    {   /* 0068c90e ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68c90eu; recomp_jump(c, 0x68c910u); return;
}
__attribute__((noinline)) void fn_0068c910(X86 *RECOMP_CTX c) {
    {   /* 0068c910 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[6]) & 0xffffu);  /* 0068c911 MOV AX,SI */
    {   /* 0068c914 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068c915 RET 0x4 */
}
__attribute__((noinline)) void fn_0068c920(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068c920 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0068c924 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068c925 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068c926 MOV ESI,ECX */
    {   /* 0068c928 CALL 0x677420 */
        c->r[4] -= 4; wr32(c->r[4], 0x68c92du);
        recomp_call(c, 0x677420u);
    }
    c->eip = 0x68c928u; recomp_jump(c, 0x68c92du); return;
}
__attribute__((noinline)) void fn_0068c92d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068c92d MOV ECX,dword ptr [0xad7800] */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0068c933 MOV dword ptr [ESP + 0x8],0x0 */
    {   /* 0068c93b CMP byte ptr [ECX + 0x80],0x2a */
        uint32_t ad_ = (c->r[1] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x2au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x68c942u; recomp_jump(c, 0x68c966u); return; }  /* 0068c942 JB 0x68c966 */
    c->eip = 0x68c942u; recomp_jump(c, 0x68c944u); return;
}
__attribute__((noinline)) void fn_0068c944(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068c944 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0068c947 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68c949u; recomp_jump(c, 0x68c954u); return; }  /* 0068c949 JE 0x68c954 */
    c->eip = 0x68c949u; recomp_jump(c, 0x68c94bu); return;
}
__attribute__((noinline)) void fn_0068c94b(X86 *RECOMP_CTX c) {
    {   /* 0068c94b CALL 0x4f0420 */
        c->r[4] -= 4; wr32(c->r[4], 0x68c950u);
        recomp_call(c, 0x4f0420u);
    }
    c->eip = 0x68c94bu; recomp_jump(c, 0x68c950u); return;
}
__attribute__((noinline)) void fn_0068c950(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0068c950 MOV dword ptr [ESP + 0x8],EAX */
    c->eip = 0x68c950u; recomp_jump(c, 0x68c954u); return;
}
__attribute__((noinline)) void fn_0068c954(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068c954 MOV ECX,dword ptr [0xad7800] */
    {   /* 0068c95a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0068c95c LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0068c960 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068c961 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68c966u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x68c961u; recomp_jump(c, 0x68c966u); return;
}
__attribute__((noinline)) void fn_0068c966(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0068c966 MOV EAX,dword ptr [0xad7800] */
    {   /* 0068c96b CMP byte ptr [EAX + 0x80],0x2a */
        uint32_t ad_ = (c->r[0] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x2au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x68c972u; recomp_jump(c, 0x68c988u); return; }  /* 0068c972 JAE 0x68c988 */
    c->eip = 0x68c972u; recomp_jump(c, 0x68c974u); return;
}
__attribute__((noinline)) void fn_0068c974(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068c974 MOV ECX,dword ptr [ESI + 0x3c] */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x1u));  /* 0068c977 MOV dword ptr [ESP + 0x8],0x1 */
    {   /* 0068c97f CALL 0x4f0510 */
        c->r[4] -= 4; wr32(c->r[4], 0x68c984u);
        recomp_call(c, 0x4f0510u);
    }
    c->eip = 0x68c97fu; recomp_jump(c, 0x68c984u); return;
}
__attribute__((noinline)) void fn_0068c984(X86 *RECOMP_CTX c) {
    {   /* 0068c984 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068c985 RET 0x4 */
}
__attribute__((noinline)) void fn_0068c988(X86 *RECOMP_CTX c) {
    {   /* 0068c988 CMP word ptr [ESP + 0x8],0x0 */
        uint32_t ad_ = (c->r[4] + 0x8u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68c98eu; recomp_jump(c, 0x68c998u); return; }  /* 0068c98e JE 0x68c998 */
    c->eip = 0x68c98eu; recomp_jump(c, 0x68c990u); return;
}
__attribute__((noinline)) void fn_0068c990(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068c990 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0068c993 CALL 0x4f0510 */
        c->r[4] -= 4; wr32(c->r[4], 0x68c998u);
        recomp_call(c, 0x4f0510u);
    }
    c->eip = 0x68c993u; recomp_jump(c, 0x68c998u); return;
}
__attribute__((noinline)) void fn_0068c998(X86 *RECOMP_CTX c) {
    {   /* 0068c998 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068c999 RET 0x4 */
}
__attribute__((noinline)) void fn_0068c9a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068c9a0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0068c9a4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068c9a5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068c9a6 MOV ESI,ECX */
    {   /* 0068c9a8 CALL 0x6775e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68c9adu);
        recomp_call(c, 0x6775e0u);
    }
    c->eip = 0x68c9a8u; recomp_jump(c, 0x68c9adu); return;
}
__attribute__((noinline)) void fn_0068c9ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068c9ad MOV ECX,dword ptr [0xad7800] */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0068c9b3 MOV dword ptr [ESP + 0x8],0x0 */
    {   /* 0068c9bb CMP byte ptr [ECX + 0x80],0x2a */
        uint32_t ad_ = (c->r[1] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x2au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x68c9c2u; recomp_jump(c, 0x68c9dfu); return; }  /* 0068c9c2 JB 0x68c9df */
    c->eip = 0x68c9c2u; recomp_jump(c, 0x68c9c4u); return;
}
__attribute__((noinline)) void fn_0068c9c4(X86 *RECOMP_CTX c) {
    {   /* 0068c9c4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0068c9c6 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0068c9ca PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068c9cb CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x68c9d0u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x68c9cbu; recomp_jump(c, 0x68c9d0u); return;
}
__attribute__((noinline)) void fn_0068c9d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068c9d0 MOV ECX,dword ptr [0xad7800] */
    {   /* 0068c9d6 CMP byte ptr [ECX + 0x80],0x2a */
        uint32_t ad_ = (c->r[1] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x2au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x68c9ddu; recomp_jump(c, 0x68c9e9u); return; }  /* 0068c9dd JAE 0x68c9e9 */
    c->eip = 0x68c9ddu; recomp_jump(c, 0x68c9dfu); return;
}
__attribute__((noinline)) void fn_0068c9df(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(0x1u));  /* 0068c9df MOV dword ptr [ESP + 0x8],0x1 */
    c->eip = 0x68c9e7u; recomp_jump(c, 0x68c9f1u); return;  /* 0068c9e7 JMP 0x68c9f1 */
}
__attribute__((noinline)) void fn_0068c9e9(X86 *RECOMP_CTX c) {
    {   /* 0068c9e9 CMP word ptr [ESP + 0x8],0x0 */
        uint32_t ad_ = (c->r[4] + 0x8u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68c9efu; recomp_jump(c, 0x68ca26u); return; }  /* 0068c9ef JE 0x68ca26 */
    c->eip = 0x68c9efu; recomp_jump(c, 0x68c9f1u); return;
}
__attribute__((noinline)) void fn_0068c9f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0068c9f1 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0068c9f4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x68c9f6u; recomp_jump(c, 0x68ca09u); return; }  /* 0068c9f6 JNE 0x68ca09 */
    c->eip = 0x68c9f6u; recomp_jump(c, 0x68c9f8u); return;
}
__attribute__((noinline)) void fn_0068c9f8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0068c9f8 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0068c9fb CALL 0x4f1dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ca00u);
        recomp_call(c, 0x4f1dc0u);
    }
    c->eip = 0x68c9fbu; recomp_jump(c, 0x68ca00u); return;
}
__attribute__((noinline)) void fn_0068ca00(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 0068ca00 MOV dword ptr [ESI + 0x3c],EAX */
    c->r[1] = rd32(0xad7800u);  /* 0068ca03 MOV ECX,dword ptr [0xad7800] */
    c->eip = 0x68ca03u; recomp_jump(c, 0x68ca09u); return;
}
__attribute__((noinline)) void fn_0068ca09(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x3cu));  /* 0068ca09 MOV ESI,dword ptr [ESI + 0x3c] */
    {   /* 0068ca0c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68ca0eu; recomp_jump(c, 0x68ca1bu); return; }  /* 0068ca0e JE 0x68ca1b */
    c->eip = 0x68ca0eu; recomp_jump(c, 0x68ca10u); return;
}
__attribute__((noinline)) void fn_0068ca10(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0068ca10 MOV ECX,ESI */
    {   /* 0068ca12 CALL 0x4f0750 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ca17u);
        recomp_call(c, 0x4f0750u);
    }
    c->eip = 0x68ca12u; recomp_jump(c, 0x68ca17u); return;
}
__attribute__((noinline)) void fn_0068ca17(X86 *RECOMP_CTX c) {
    {   /* 0068ca17 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068ca18 RET 0x4 */
}
__attribute__((noinline)) void fn_0068ca1b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x8u)));  /* 0068ca1b MOVZX EAX,word ptr [ESP + 0x8] */
    {   /* 0068ca20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ca21 CALL 0x44cd90 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ca26u);
        recomp_call(c, 0x44cd90u);
    }
    c->eip = 0x68ca21u; recomp_jump(c, 0x68ca26u); return;
}
__attribute__((noinline)) void fn_0068ca26(X86 *RECOMP_CTX c) {
    {   /* 0068ca26 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068ca27 RET 0x4 */
}
__attribute__((noinline)) void fn_0068ca30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068ca30 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0068ca34 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ca35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068ca36 MOV ESI,ECX */
    {   /* 0068ca38 CALL 0x465800 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ca3du);
        recomp_call(c, 0x465800u);
    }
    c->eip = 0x68ca38u; recomp_jump(c, 0x68ca3du); return;
}
__attribute__((noinline)) void fn_0068ca3d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068ca3d MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0068ca40 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068ca42 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x68ca43u; recomp_jump(c, 0x68ca4au); return; }  /* 0068ca43 JE 0x68ca4a */
    c->eip = 0x68ca43u; recomp_jump(c, 0x68ca45u); return;
}
__attribute__((noinline)) void fn_0068ca45(X86 *RECOMP_CTX c) {
    {   /* 0068ca45 CALL 0x4f1b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ca4au);
        recomp_call(c, 0x4f1b30u);
    }
    c->eip = 0x68ca45u; recomp_jump(c, 0x68ca4au); return;
}
__attribute__((noinline)) void fn_0068ca4a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068ca4a RET 0x4 */
}
__attribute__((noinline)) void fn_0068ca50(X86 *RECOMP_CTX c) {
    {   /* 0068ca50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ca52 PUSH 0x986588 */
        uint32_t v_ = 0x986588u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0068ca57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0068ca5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0068ca5e MOV dword ptr FS:[0x0],ESP */
    {   /* 0068ca65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ca66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068ca67 MOV ESI,ECX */
    {   /* 0068ca69 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0068ca6a MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0xa33704u));  /* 0068ca6e MOV dword ptr [ESI],0xa33704 */
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0068ca74 MOV EDI,dword ptr [ESI + 0x3c] */
    {   /* 0068ca77 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0068ca79 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x68ca81u; recomp_jump(c, 0x68ca93u); return; }  /* 0068ca81 JE 0x68ca93 */
    c->eip = 0x68ca81u; recomp_jump(c, 0x68ca83u); return;
}
__attribute__((noinline)) void fn_0068ca83(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0068ca83 MOV ECX,EDI */
    {   /* 0068ca85 CALL 0x4f19e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ca8au);
        recomp_call(c, 0x4f19e0u);
    }
    c->eip = 0x68ca85u; recomp_jump(c, 0x68ca8au); return;
}
__attribute__((noinline)) void fn_0068ca8a(X86 *RECOMP_CTX c) {
    {   /* 0068ca8a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068ca8b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68ca90u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x68ca8bu; recomp_jump(c, 0x68ca90u); return;
}
__attribute__((noinline)) void fn_0068ca90(X86 *RECOMP_CTX c) {
    {   /* 0068ca90 ADD ESP,0x4 */
        uint32_t a_ = c->r[4], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68ca90u; recomp_jump(c, 0x68ca93u); return;
}
__attribute__((noinline)) void fn_0068ca93(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0068ca93 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0068ca95 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0068ca9d CALL 0x677110 */
        c->r[4] -= 4; wr32(c->r[4], 0x68caa2u);
        recomp_call(c, 0x677110u);
    }
    c->eip = 0x68ca9du; recomp_jump(c, 0x68caa2u); return;
}
__attribute__((noinline)) void fn_0068caa2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0068caa2 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0068caa6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068caa7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0068caa8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0068caaf ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0068cab2 RET */
}
__attribute__((noinline)) void fn_0068cac0(X86 *RECOMP_CTX c) {
    {   /* 0068cac0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068cac1 MOV ESI,ECX */
    {   /* 0068cac3 CALL 0x68ca50 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cac8u);
        recomp_call(c, 0x68ca50u);
    }
    c->eip = 0x68cac3u; recomp_jump(c, 0x68cac8u); return;
}
__attribute__((noinline)) void fn_0068cac8(X86 *RECOMP_CTX c) {
    {   /* 0068cac8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68cacdu; recomp_jump(c, 0x68cad8u); return; }  /* 0068cacd JE 0x68cad8 */
    c->eip = 0x68cacdu; recomp_jump(c, 0x68cacfu); return;
}
__attribute__((noinline)) void fn_0068cacf(X86 *RECOMP_CTX c) {
    {   /* 0068cacf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cad0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cad5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x68cad0u; recomp_jump(c, 0x68cad5u); return;
}
__attribute__((noinline)) void fn_0068cad5(X86 *RECOMP_CTX c) {
    {   /* 0068cad5 ADD ESP,0x4 */
        uint32_t a_ = c->r[4], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68cad5u; recomp_jump(c, 0x68cad8u); return;
}
__attribute__((noinline)) void fn_0068cad8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0068cad8 MOV EAX,ESI */
    {   /* 0068cada POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068cadb RET 0x4 */
}
__attribute__((noinline)) void fn_0068cae0(X86 *RECOMP_CTX c) {
    {   /* 0068cae0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cae1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0068cae2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0068cae6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068cae7 MOV ESI,ECX */
    {   /* 0068cae9 CALL 0x68fcb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68caeeu);
        recomp_call(c, 0x68fcb0u);
    }
    c->eip = 0x68cae9u; recomp_jump(c, 0x68caeeu); return;
}
__attribute__((noinline)) void fn_0068caee(X86 *RECOMP_CTX c) {
    {   /* 0068caee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068caf0 PUSH 0xac0f5c */
        uint32_t v_ = 0xac0f5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068caf5 PUSH 0xabfc64 */
        uint32_t v_ = 0xabfc64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cafa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cafc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cafd CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x68cb02u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x68cafdu; recomp_jump(c, 0x68cb02u); return;
}
__attribute__((noinline)) void fn_0068cb02(X86 *RECOMP_CTX c) {
    {   /* 0068cb02 ADD ESP,0x14 */
        uint32_t a_ = c->r[4], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068cb05 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x68cb07u; recomp_jump(c, 0x68cb0fu); return; }  /* 0068cb07 JE 0x68cb0f */
    c->eip = 0x68cb07u; recomp_jump(c, 0x68cb09u); return;
}
__attribute__((noinline)) void fn_0068cb09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0068cb09 MOV ECX,dword ptr [ESI + 0x3c] */
    wr32((c->r[0] + 0x3cu), (uint32_t)(c->r[1]));  /* 0068cb0c MOV dword ptr [EAX + 0x3c],ECX */
    c->eip = 0x68cb0cu; recomp_jump(c, 0x68cb0fu); return;
}
__attribute__((noinline)) void fn_0068cb0f(X86 *RECOMP_CTX c) {
    {   /* 0068cb0f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0068cb10 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068cb11 RET 0x4 */
}
__attribute__((noinline)) void fn_0068cb20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068cb20 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0068cb24 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cb25 CALL 0x6773a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cb2au);
        recomp_call(c, 0x6773a0u);
    }
    c->eip = 0x68cb25u; recomp_jump(c, 0x68cb2au); return;
}
__attribute__((noinline)) void fn_0068cb2a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068cb2a MOV ECX,dword ptr [0xad7800] */
    {   /* 0068cb30 CMP byte ptr [ECX + 0x80],0x6e */
        uint32_t ad_ = (c->r[1] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x6eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x68cb37u; recomp_jump(c, 0x68cb3cu); return; }  /* 0068cb37 JB 0x68cb3c */
    c->eip = 0x68cb37u; recomp_jump(c, 0x68cb39u); return;
}
__attribute__((noinline)) void fn_0068cb39(X86 *RECOMP_CTX c) {
    {   /* 0068cb39 ADD EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x68cb39u; recomp_jump(c, 0x68cb3cu); return;
}
__attribute__((noinline)) void fn_0068cb3c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068cb3c RET 0x4 */
}
__attribute__((noinline)) void fn_0068cb40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068cb40 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0068cb44 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cb45 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068cb46 MOV ESI,ECX */
    {   /* 0068cb48 CALL 0x677420 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cb4du);
        recomp_call(c, 0x677420u);
    }
    c->eip = 0x68cb48u; recomp_jump(c, 0x68cb4du); return;
}
__attribute__((noinline)) void fn_0068cb4d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068cb4d MOV ECX,dword ptr [0xad7800] */
    {   /* 0068cb53 CMP byte ptr [ECX + 0x80],0x6e */
        uint32_t ad_ = (c->r[1] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x6eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x68cb5au; recomp_jump(c, 0x68cb67u); return; }  /* 0068cb5a JB 0x68cb67 */
    c->eip = 0x68cb5au; recomp_jump(c, 0x68cb5cu); return;
}
__attribute__((noinline)) void fn_0068cb5c(X86 *RECOMP_CTX c) {
    {   /* 0068cb5c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cb5e ADD ESI,0x3c */
        uint32_t a_ = c->r[6], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068cb61 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cb62 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cb67u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x68cb62u; recomp_jump(c, 0x68cb67u); return;
}
__attribute__((noinline)) void fn_0068cb67(X86 *RECOMP_CTX c) {
    {   /* 0068cb67 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068cb68 RET 0x4 */
}
__attribute__((noinline)) void fn_0068cb70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0068cb70 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0068cb74 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cb75 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068cb76 MOV ESI,ECX */
    {   /* 0068cb78 CALL 0x6775e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cb7du);
        recomp_call(c, 0x6775e0u);
    }
    c->eip = 0x68cb78u; recomp_jump(c, 0x68cb7du); return;
}
__attribute__((noinline)) void fn_0068cb7d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0068cb7d MOV ECX,dword ptr [0xad7800] */
    {   /* 0068cb83 CMP byte ptr [ECX + 0x80],0x6e */
        uint32_t ad_ = (c->r[1] + 0x80u);
        uint32_t a_ = rd8(ad_), b_ = 0x6eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x68cb8au; recomp_jump(c, 0x68cb97u); return; }  /* 0068cb8a JB 0x68cb97 */
    c->eip = 0x68cb8au; recomp_jump(c, 0x68cb8cu); return;
}
__attribute__((noinline)) void fn_0068cb8c(X86 *RECOMP_CTX c) {
    {   /* 0068cb8c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cb8e ADD ESI,0x3c */
        uint32_t a_ = c->r[6], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0068cb91 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cb92 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cb97u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x68cb92u; recomp_jump(c, 0x68cb97u); return;
}
__attribute__((noinline)) void fn_0068cb97(X86 *RECOMP_CTX c) {
    {   /* 0068cb97 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0068cb98 RET 0x4 */
}
__attribute__((noinline)) void fn_0068cba0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0068cba0 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0068cba4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cba5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0068cba6 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0068cbaa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068cbab MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0068cbad MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0068cbb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0068cbb2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0068cbb3 MOV ECX,ESI */
    {   /* 0068cbb5 CALL 0x68fde0 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cbbau);
        recomp_call(c, 0x68fde0u);
    }
    c->eip = 0x68cbb5u; recomp_jump(c, 0x68cbbau); return;
}
__attribute__((noinline)) void fn_0068cbba(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa33754u));  /* 0068cbba MOV dword ptr [ESI],0xa33754 */
    {   /* 0068cbc0 CMP dword ptr [EDI],0x444c4853 */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd32(ad_), b_ = 0x444c4853u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0068cbc6 MOV EAX,ESI */
    if (c->eflags_zf) { c->eip = 0x68cbc8u; recomp_jump(c, 0x68cbdcu); return; }  /* 0068cbc8 JE 0x68cbdc */
    c->eip = 0x68cbc8u; recomp_jump(c, 0x68cbcau); return;
}
__attribute__((noinline)) void fn_0068cbca(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x14u));  /* 0068cbca MOV EDX,dword ptr [EDI + 0x14] */
    {   /* 0068cbcd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[2]));  /* 0068cbce MOV dword ptr [ESI + 0x38],EDX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(0x2bu));  /* 0068cbd1 MOV dword ptr [ESI + 0x3c],0x2b */
    {   /* 0068cbd8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0068cbd9 RET 0xc */
}
__attribute__((noinline)) void fn_0068cbdc(X86 *RECOMP_CTX c) {
    {   /* 0068cbdc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(0x48u));  /* 0068cbdd MOV dword ptr [ESI + 0x3c],0x48 */
    {   /* 0068cbe4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0068cbe5 RET 0xc */
}
__attribute__((noinline)) void fn_0068cbf0(X86 *RECOMP_CTX c) {
    {   /* 0068cbf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0068cbf1 MOV ESI,ECX */
    {   /* 0068cbf3 CALL 0x68d030 */
        c->r[4] -= 4; wr32(c->r[4], 0x68cbf8u);
        recomp_call(c, 0x68d030u);
    }
    c->eip = 0x68cbf3u; recomp_jump(c, 0x68cbf8u); return;
}
bool unit_0068c902(X86* c, uint32_t va) {
    switch (va) {
    case 0x68c902: fn_0068c902(c); return true;
    case 0x68c909: fn_0068c909(c); return true;
    case 0x68c90e: fn_0068c90e(c); return true;
    case 0x68c910: fn_0068c910(c); return true;
    case 0x68c920: fn_0068c920(c); return true;
    case 0x68c92d: fn_0068c92d(c); return true;
    case 0x68c944: fn_0068c944(c); return true;
    case 0x68c94b: fn_0068c94b(c); return true;
    case 0x68c950: fn_0068c950(c); return true;
    case 0x68c954: fn_0068c954(c); return true;
    case 0x68c966: fn_0068c966(c); return true;
    case 0x68c974: fn_0068c974(c); return true;
    case 0x68c984: fn_0068c984(c); return true;
    case 0x68c988: fn_0068c988(c); return true;
    case 0x68c990: fn_0068c990(c); return true;
    case 0x68c998: fn_0068c998(c); return true;
    case 0x68c9a0: fn_0068c9a0(c); return true;
    case 0x68c9ad: fn_0068c9ad(c); return true;
    case 0x68c9c4: fn_0068c9c4(c); return true;
    case 0x68c9d0: fn_0068c9d0(c); return true;
    case 0x68c9df: fn_0068c9df(c); return true;
    case 0x68c9e9: fn_0068c9e9(c); return true;
    case 0x68c9f1: fn_0068c9f1(c); return true;
    case 0x68c9f8: fn_0068c9f8(c); return true;
    case 0x68ca00: fn_0068ca00(c); return true;
    case 0x68ca09: fn_0068ca09(c); return true;
    case 0x68ca10: fn_0068ca10(c); return true;
    case 0x68ca17: fn_0068ca17(c); return true;
    case 0x68ca1b: fn_0068ca1b(c); return true;
    case 0x68ca26: fn_0068ca26(c); return true;
    case 0x68ca30: fn_0068ca30(c); return true;
    case 0x68ca3d: fn_0068ca3d(c); return true;
    case 0x68ca45: fn_0068ca45(c); return true;
    case 0x68ca4a: fn_0068ca4a(c); return true;
    case 0x68ca50: fn_0068ca50(c); return true;
    case 0x68ca83: fn_0068ca83(c); return true;
    case 0x68ca8a: fn_0068ca8a(c); return true;
    case 0x68ca90: fn_0068ca90(c); return true;
    case 0x68ca93: fn_0068ca93(c); return true;
    case 0x68caa2: fn_0068caa2(c); return true;
    case 0x68cac0: fn_0068cac0(c); return true;
    case 0x68cac8: fn_0068cac8(c); return true;
    case 0x68cacf: fn_0068cacf(c); return true;
    case 0x68cad5: fn_0068cad5(c); return true;
    case 0x68cad8: fn_0068cad8(c); return true;
    case 0x68cae0: fn_0068cae0(c); return true;
    case 0x68caee: fn_0068caee(c); return true;
    case 0x68cb02: fn_0068cb02(c); return true;
    case 0x68cb09: fn_0068cb09(c); return true;
    case 0x68cb0f: fn_0068cb0f(c); return true;
    case 0x68cb20: fn_0068cb20(c); return true;
    case 0x68cb2a: fn_0068cb2a(c); return true;
    case 0x68cb39: fn_0068cb39(c); return true;
    case 0x68cb3c: fn_0068cb3c(c); return true;
    case 0x68cb40: fn_0068cb40(c); return true;
    case 0x68cb4d: fn_0068cb4d(c); return true;
    case 0x68cb5c: fn_0068cb5c(c); return true;
    case 0x68cb67: fn_0068cb67(c); return true;
    case 0x68cb70: fn_0068cb70(c); return true;
    case 0x68cb7d: fn_0068cb7d(c); return true;
    case 0x68cb8c: fn_0068cb8c(c); return true;
    case 0x68cb97: fn_0068cb97(c); return true;
    case 0x68cba0: fn_0068cba0(c); return true;
    case 0x68cbba: fn_0068cbba(c); return true;
    case 0x68cbca: fn_0068cbca(c); return true;
    case 0x68cbdc: fn_0068cbdc(c); return true;
    case 0x68cbf0: fn_0068cbf0(c); return true;
    default: return false;
    }
}
