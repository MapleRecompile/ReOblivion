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
__attribute__((noinline)) void fn_00809673(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00809673 RET 0x8 */
}
__attribute__((noinline)) void fn_00809680(X86 *RECOMP_CTX c) {
    {   /* 00809680 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00809681 MOV EBP,ESP */
    {   /* 00809683 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00809686 SUB ESP,0x4c */
        uint32_t a_ = c->r[4], b_ = 0x4cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00809689 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0080968a MOV ESI,ECX */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0080968c MOV ECX,dword ptr [EBP + 0x8] */
    c->r[0] = (c->r[6] + 0x20u);  /* 0080968f LEA EAX,dword ptr [ESI + 0x20] */
    {   /* 00809692 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809693 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00809694 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00809698 CALL 0x759760 */
        c->r[4] -= 4; wr32(c->r[4], 0x80969du);
        recomp_call(c, 0x759760u);
    }
    c->eip = 0x809698u; recomp_jump(c, 0x80969du); return;
}
__attribute__((noinline)) void fn_0080969d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0080969d MOV EAX,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 008096a0 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[2] = rd32(c->r[1]);  /* 008096a3 MOV EDX,dword ptr [ECX] */
    {   /* 008096a5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 008096a6 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 008096a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 008096aa LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 008096ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008096af CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x8096b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8096afu; recomp_jump(c, 0x8096b2u); return;
}
__attribute__((noinline)) void fn_008096b2(X86 *RECOMP_CTX c) {
    {   /* 008096b2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 008096b3 MOV ESP,EBP */
    {   /* 008096b5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 008096b6 RET 0xc */
}
__attribute__((noinline)) void fn_008096c0(X86 *RECOMP_CTX c) {
    {   /* 008096c0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 008096c1 MOV EBP,ESP */
    {   /* 008096c3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008096c6 SUB ESP,0x18 */
        uint32_t a_ = c->r[4], b_ = 0x18u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008096c9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008096ca MOV ESI,ECX */
    {   /* 008096cc MOVAPS XMM3,xmmword ptr [ESI + 0x40] */
        uint32_t s0_ = rd32((c->r[6] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x40u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 008096d0 MOVAPS XMM2,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 008096d4 MOVAPS XMM5,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 008096d8 MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 008096db MOVAPS XMM4,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 008096de SHUFPS XMM4,XMM3,0x44 */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = d0_;
        c->xmm[4][1] = d1_;
        c->xmm[4][2] = s0_;
        c->xmm[4][3] = s1_;
    }
    {   /* 008096e2 MOVAPS XMM7,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 008096e5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 008096e6 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 008096e9 MOVAPS XMM1,xmmword ptr [EDI] */
        uint32_t s0_ = rd32(c->r[7] + 0u);
        uint32_t s1_ = rd32(c->r[7] + 4u);
        uint32_t s2_ = rd32(c->r[7] + 8u);
        uint32_t s3_ = rd32(c->r[7] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 008096ec MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 008096ef SHUFPS XMM0,XMM5,0x44 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[5][0];
        uint32_t s1_ = c->xmm[5][1];
        uint32_t s2_ = c->xmm[5][2];
        uint32_t s3_ = c->xmm[5][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d1_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s1_;
    }
    {   /* 008096f3 SHUFPS XMM7,XMM3,0xee */
        uint32_t d0_ = c->xmm[7][0];
        uint32_t d1_ = c->xmm[7][1];
        uint32_t d2_ = c->xmm[7][2];
        uint32_t d3_ = c->xmm[7][3];
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = d2_;
        c->xmm[7][1] = d3_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 008096f7 SHUFPS XMM2,XMM5,0xee */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[5][0];
        uint32_t s1_ = c->xmm[5][1];
        uint32_t s2_ = c->xmm[5][2];
        uint32_t s3_ = c->xmm[5][3];
        c->xmm[2][0] = d2_;
        c->xmm[2][1] = d3_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 008096fb MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 008096fe MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00809701 SHUFPS XMM3,XMM1,0x55 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = d1_;
        c->xmm[3][1] = d1_;
        c->xmm[3][2] = s1_;
        c->xmm[3][3] = s1_;
    }
    {   /* 00809705 SHUFPS XMM5,XMM4,0xdd */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[5][0] = d1_;
        c->xmm[5][1] = d3_;
        c->xmm[5][2] = s1_;
        c->xmm[5][3] = s3_;
    }
    {   /* 00809709 MULPS XMM5,XMM3 */
        float a0_ = sse_float(c->xmm[5][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[5][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[5][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[5][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[5][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[5][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[5][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[5][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0080970c SHUFPS XMM0,XMM4,0x88 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s2_;
    }
    {   /* 00809710 MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00809713 MOVAPS XMM6,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 00809716 SHUFPS XMM3,XMM1,0x0 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = d0_;
        c->xmm[3][1] = d0_;
        c->xmm[3][2] = s0_;
        c->xmm[3][3] = s0_;
    }
    {   /* 0080971a MULPS XMM0,XMM3 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0080971d SHUFPS XMM6,XMM1,0xaa */
        uint32_t d0_ = c->xmm[6][0];
        uint32_t d1_ = c->xmm[6][1];
        uint32_t d2_ = c->xmm[6][2];
        uint32_t d3_ = c->xmm[6][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[6][0] = d2_;
        c->xmm[6][1] = d2_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s2_;
    }
    {   /* 00809721 SHUFPS XMM2,XMM7,0x88 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[7][0];
        uint32_t s1_ = c->xmm[7][1];
        uint32_t s2_ = c->xmm[7][2];
        uint32_t s3_ = c->xmm[7][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d2_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s2_;
    }
    {   /* 00809725 MULPS XMM2,XMM6 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[6][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[6][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[6][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[6][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809728 ADDPS XMM0,XMM5 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0080972b ADDPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 0080972e LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00809732 MOVAPS xmmword ptr [ESP + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x10u) + 0u, s0_);
        wr32((c->r[4] + 0x10u) + 4u, s1_);
        wr32((c->r[4] + 0x10u) + 8u, s2_);
        wr32((c->r[4] + 0x10u) + 12u, s3_);
    }
    c->r[0] = rd32(c->r[1]);  /* 00809737 MOV EAX,dword ptr [ECX] */
    {   /* 00809739 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080973a CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x80973du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x80973au; recomp_jump(c, 0x80973du); return;
}
__attribute__((noinline)) void fn_0080973d(X86 *RECOMP_CTX c) {
    {   /* 0080973d FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00809741 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 00809747 MOVAPS XMM1,xmmword ptr [ESP + 0x10] */
        uint32_t s0_ = rd32((c->r[4] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0080974c MOVAPS XMM4,xmmword ptr [ESI + 0x40] */
        uint32_t s0_ = rd32((c->r[6] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x40u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 00809750 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00809753 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 00809757 MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0080975a MOVAPS XMM2,xmmword ptr [ESI + 0x50] */
        uint32_t s0_ = rd32((c->r[6] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x50u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0080975e MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809761 MOVAPS XMM1,xmmword ptr [EDI] */
        uint32_t s0_ = rd32(c->r[7] + 0u);
        uint32_t s1_ = rd32(c->r[7] + 4u);
        uint32_t s2_ = rd32(c->r[7] + 8u);
        uint32_t s3_ = rd32(c->r[7] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 00809764 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00809767 SHUFPS XMM3,XMM0,0xaa */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d2_;
        c->xmm[3][1] = d2_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s2_;
    }
    {   /* 0080976b MULPS XMM4,XMM3 */
        float a0_ = sse_float(c->xmm[4][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[4][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[4][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[4][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[4][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[4][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[4][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[4][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0080976e MOVAPS XMM3,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00809772 ADDPS XMM4,XMM2 */
        float a0_ = sse_float(c->xmm[4][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[4][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[4][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[4][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[4][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[4][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[4][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[4][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809775 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00809778 SHUFPS XMM2,XMM0,0x55 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d1_;
        c->xmm[2][1] = d1_;
        c->xmm[2][2] = s1_;
        c->xmm[2][3] = s1_;
    }
    {   /* 0080977c MULPS XMM3,XMM2 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0080977f MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00809782 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 00809786 MOVAPS XMM0,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0080978a MULPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0080978d ADDPS XMM0,XMM3 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809790 ADDPS XMM0,XMM4 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[4][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[4][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[4][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[4][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809793 MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809796 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 00809799 SHUFPS XMM1,XMM0,0x55 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s1_;
    }
    {   /* 0080979d MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 008097a0 ADDSS XMM1,XMM0 */
    {   /* 008097a4 SHUFPS XMM2,XMM0,0xaa */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d2_;
        c->xmm[2][1] = d2_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s2_;
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 008097a8 LEA EAX,dword ptr [ESP + 0xc] */
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 1));  /* 008097ac ADDSS XMM2,XMM1 */
    {   /* 008097b0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wrf32(c->r[0], xmm_f32(c, 2));  /* 008097b1 MOVSS dword ptr [EAX],XMM2 */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 008097b5 FLD float ptr [ESP + 0x8] */
    {   /* 008097b9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 008097ba MOV ESP,EBP */
    {   /* 008097bc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008097bd RET 0x4 */
}
__attribute__((noinline)) void fn_008097c0(X86 *RECOMP_CTX c) {
    {   /* 008097c0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 008097c1 MOV EBP,ESP */
    {   /* 008097c3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008097c6 SUB ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(0xb54440u);  /* 008097c9 MOV EDX,dword ptr [0xb54440] */
    {   /* 008097cf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 008097d0 MOV EBX,ECX */
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 008097d2 MOV ECX,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 008097d9 MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 008097dc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 008097dd MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 008097e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008097e4 CMP ESI,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x8097eau; recomp_jump(c, 0x809810u); return; }  /* 008097ea JAE 0x809810 */
    c->eip = 0x8097eau; recomp_jump(c, 0x8097ecu); return;
}
__attribute__((noinline)) void fn_008097ec(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008097ec MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 008097ee MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4f1e4u));  /* 008097f4 MOV dword ptr [ECX],0xa4f1e4 */
    reob_stop(c,6u,0x8097fau); return;  /* 008097fa RDTSC */
    c->eip = 0x8097fau; recomp_jump(c, 0x8097fcu); return;
}
__attribute__((noinline)) void fn_008097fc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 008097fc MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00809800 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00809804 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 00809807 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 0080980a MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x80980au; recomp_jump(c, 0x809810u); return;
}
__attribute__((noinline)) void fn_00809810(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00809810 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 00809813 MOVAPS XMM3,xmmword ptr [EBX + 0x40] */
        uint32_t s0_ = rd32((c->r[3] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x40u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00809817 MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0080981a MOVAPS XMM1,xmmword ptr [EBX + 0x50] */
        uint32_t s0_ = rd32((c->r[3] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0080981e MOVAPS XMM2,xmmword ptr [EBX + 0x20] */
        uint32_t s0_ = rd32((c->r[3] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x20u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00809822 MOVAPS XMM5,xmmword ptr [EBX + 0x30] */
        uint32_t s0_ = rd32((c->r[3] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x30u) + 12u);
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 00809826 SUBPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    c->r[6] = c->r[0];  /* 00809829 MOV ESI,EAX */
    {   /* 0080982b MOVAPS XMM4,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 0080982e SHUFPS XMM4,XMM3,0x44 */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = d0_;
        c->xmm[4][1] = d1_;
        c->xmm[4][2] = s0_;
        c->xmm[4][3] = s1_;
    }
    {   /* 00809832 MOVAPS XMM7,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 00809835 SHUFPS XMM7,XMM3,0xee */
        uint32_t d0_ = c->xmm[7][0];
        uint32_t d1_ = c->xmm[7][1];
        uint32_t d2_ = c->xmm[7][2];
        uint32_t d3_ = c->xmm[7][3];
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = d2_;
        c->xmm[7][1] = d3_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 00809839 MOVAPS XMM1,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0080983c SHUFPS XMM1,XMM5,0x44 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[5][0];
        uint32_t s1_ = c->xmm[5][1];
        uint32_t s2_ = c->xmm[5][2];
        uint32_t s3_ = c->xmm[5][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s1_;
    }
    {   /* 00809840 SHUFPS XMM2,XMM5,0xee */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[5][0];
        uint32_t s1_ = c->xmm[5][1];
        uint32_t s2_ = c->xmm[5][2];
        uint32_t s3_ = c->xmm[5][3];
        c->xmm[2][0] = d2_;
        c->xmm[2][1] = d3_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00809844 MOVAPS XMM5,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    c->r[1] = 0xcu;  /* 00809847 MOV ECX,0xc */
    c->r[7] = (c->r[4] + 0x30u);  /* 0080984c LEA EDI,dword ptr [ESP + 0x30] */
    rep_movsd(c);  /* 00809850 MOVSD.REP */
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 00809852 MOV EDI,dword ptr [EBP + 0x10] */
    c->r[6] = (c->r[3] + 0x20u);  /* 00809855 LEA ESI,dword ptr [EBX + 0x20] */
    c->r[1] = rd32((c->r[3] + 0x10u));  /* 00809858 MOV ECX,dword ptr [EBX + 0x10] */
    {   /* 0080985b SHUFPS XMM1,XMM4,0x88 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d2_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s2_;
    }
    {   /* 0080985f SHUFPS XMM5,XMM4,0xdd */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[5][0] = d1_;
        c->xmm[5][1] = d3_;
        c->xmm[5][2] = s1_;
        c->xmm[5][3] = s3_;
    }
    {   /* 00809863 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00809866 SHUFPS XMM3,XMM0,0x55 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d1_;
        c->xmm[3][1] = d1_;
        c->xmm[3][2] = s1_;
        c->xmm[3][3] = s1_;
    }
    {   /* 0080986a MULPS XMM5,XMM3 */
        float a0_ = sse_float(c->xmm[5][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[5][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[5][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[5][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[5][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[5][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[5][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[5][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0080986d SHUFPS XMM2,XMM7,0x88 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[7][0];
        uint32_t s1_ = c->xmm[7][1];
        uint32_t s2_ = c->xmm[7][2];
        uint32_t s3_ = c->xmm[7][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d2_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s2_;
    }
    {   /* 00809871 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00809874 SHUFPS XMM3,XMM0,0x0 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d0_;
        c->xmm[3][1] = d0_;
        c->xmm[3][2] = s0_;
        c->xmm[3][3] = s0_;
    }
    {   /* 00809878 MULPS XMM1,XMM3 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0080987b MOVAPS XMM3,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0080987f ADDPS XMM1,XMM5 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809882 MOVAPS XMM5,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 00809886 MOVAPS XMM6,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 00809889 SHUFPS XMM6,XMM0,0xaa */
        uint32_t d0_ = c->xmm[6][0];
        uint32_t d1_ = c->xmm[6][1];
        uint32_t d2_ = c->xmm[6][2];
        uint32_t d3_ = c->xmm[6][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = d2_;
        c->xmm[6][1] = d2_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s2_;
    }
    {   /* 0080988d MOVAPS XMM0,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00809891 MULPS XMM2,XMM6 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[6][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[6][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[6][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[6][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809894 ADDPS XMM1,XMM2 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809897 MOVAPS XMM2,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0080989a MOVAPS xmmword ptr [ESP + 0x30],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 0080989f MOVAPS XMM1,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 008098a3 SUBPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 008098a6 MOVAPS XMM4,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 008098a9 SHUFPS XMM4,XMM3,0x44 */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = d0_;
        c->xmm[4][1] = d1_;
        c->xmm[4][2] = s0_;
        c->xmm[4][3] = s1_;
    }
    {   /* 008098ad MOVAPS XMM7,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 008098b0 MOVAPS XMM1,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 008098b3 SHUFPS XMM1,XMM5,0x44 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[5][0];
        uint32_t s1_ = c->xmm[5][1];
        uint32_t s2_ = c->xmm[5][2];
        uint32_t s3_ = c->xmm[5][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s1_;
    }
    {   /* 008098b7 SHUFPS XMM7,XMM3,0xee */
        uint32_t d0_ = c->xmm[7][0];
        uint32_t d1_ = c->xmm[7][1];
        uint32_t d2_ = c->xmm[7][2];
        uint32_t d3_ = c->xmm[7][3];
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = d2_;
        c->xmm[7][1] = d3_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 008098bb SHUFPS XMM2,XMM5,0xee */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[5][0];
        uint32_t s1_ = c->xmm[5][1];
        uint32_t s2_ = c->xmm[5][2];
        uint32_t s3_ = c->xmm[5][3];
        c->xmm[2][0] = d2_;
        c->xmm[2][1] = d3_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 008098bf MOVAPS XMM5,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 008098c2 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 008098c5 SHUFPS XMM3,XMM0,0x55 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d1_;
        c->xmm[3][1] = d1_;
        c->xmm[3][2] = s1_;
        c->xmm[3][3] = s1_;
    }
    {   /* 008098c9 SHUFPS XMM5,XMM4,0xdd */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[5][0] = d1_;
        c->xmm[5][1] = d3_;
        c->xmm[5][2] = s1_;
        c->xmm[5][3] = s3_;
    }
    {   /* 008098cd MULPS XMM5,XMM3 */
        float a0_ = sse_float(c->xmm[5][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[5][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[5][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[5][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[5][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[5][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[5][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[5][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 008098d0 SHUFPS XMM1,XMM4,0x88 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d2_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s2_;
    }
    {   /* 008098d4 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 008098d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008098d8 MOVAPS XMM6,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 008098db SHUFPS XMM3,XMM0,0x0 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d0_;
        c->xmm[3][1] = d0_;
        c->xmm[3][2] = s0_;
        c->xmm[3][3] = s0_;
    }
    {   /* 008098df MULPS XMM1,XMM3 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    c->r[0] = (c->r[4] + 0x34u);  /* 008098e2 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 008098e6 SHUFPS XMM6,XMM0,0xaa */
        uint32_t d0_ = c->xmm[6][0];
        uint32_t d1_ = c->xmm[6][1];
        uint32_t d2_ = c->xmm[6][2];
        uint32_t d3_ = c->xmm[6][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = d2_;
        c->xmm[6][1] = d2_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s2_;
    }
    {   /* 008098ea SHUFPS XMM2,XMM7,0x88 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[7][0];
        uint32_t s1_ = c->xmm[7][1];
        uint32_t s2_ = c->xmm[7][2];
        uint32_t s3_ = c->xmm[7][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d2_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s2_;
    }
    {   /* 008098ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008098ef MULPS XMM2,XMM6 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[6][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[6][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[6][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[6][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 008098f2 ADDPS XMM1,XMM5 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 008098f5 ADDPS XMM1,XMM2 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 008098f8 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 008098fc MOVAPS xmmword ptr [ESP + 0x48],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x48u) + 0u, s0_);
        wr32((c->r[4] + 0x48u) + 4u, s1_);
        wr32((c->r[4] + 0x48u) + 8u, s2_);
        wr32((c->r[4] + 0x48u) + 12u, s3_);
    }
    c->r[2] = rd32(c->r[1]);  /* 00809901 MOV EDX,dword ptr [ECX] */
    {   /* 00809903 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809904 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x809907u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x809904u; recomp_jump(c, 0x809907u); return;
}
__attribute__((noinline)) void fn_00809907(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 00809907 MOV AL,byte ptr [ESP + 0x18] */
    {   /* 0080990b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x80990du; recomp_jump(c, 0x809939u); return; }  /* 0080990d JE 0x809939 */
    c->eip = 0x80990du; recomp_jump(c, 0x80990fu); return;
}
__attribute__((noinline)) void fn_0080990f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0080990f MOV ECX,EDI */
    c->r[2] = rd32(c->r[1]);  /* 00809911 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 00809913 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 00809916 MOV dword ptr [ESP + 0x20],EDX */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0080991a MOV EDX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0080991d MOV dword ptr [ESP + 0x24],EAX */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 00809921 MOV EAX,dword ptr [ECX + 0xc] */
    c->r[1] = (c->r[4] + 0x20u);  /* 00809924 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 00809928 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809929 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0080992a MOV ECX,EDI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 0080992c MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 00809930 MOV dword ptr [ESP + 0x34],EAX */
    {   /* 00809934 CALL 0x718df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x809939u);
        recomp_call(c, 0x718df0u);
    }
    c->eip = 0x809934u; recomp_jump(c, 0x809939u); return;
}
__attribute__((noinline)) void fn_00809939(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 00809939 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 00809940 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 00809946 MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 00809949 MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 0080994f CMP ESI,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x809955u; recomp_jump(c, 0x80998du); return; }  /* 00809955 JAE 0x80998d */
    c->eip = 0x809955u; recomp_jump(c, 0x809957u); return;
}
__attribute__((noinline)) void fn_00809957(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00809957 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 00809959 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 0080995f MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x809965u); return;  /* 00809965 RDTSC */
    c->eip = 0x809965u; recomp_jump(c, 0x809967u); return;
}
__attribute__((noinline)) void fn_00809967(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00809967 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0080996b MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0080996f MOV EAX,dword ptr [EBP + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 00809972 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 00809975 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 00809978 MOV dword ptr [ESI + 0x1a4],ECX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0080997e MOV CL,byte ptr [ESP + 0x18] */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 00809982 MOV byte ptr [EAX],CL */
    {   /* 00809984 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00809985 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00809986 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00809987 MOV ESP,EBP */
    {   /* 00809989 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0080998a RET 0xc */
}
__attribute__((noinline)) void fn_0080998d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0080998d MOV EAX,dword ptr [EBP + 0x8] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 00809990 MOV DL,byte ptr [ESP + 0x18] */
    {   /* 00809994 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00809995 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 00809996 MOV byte ptr [EAX],DL */
    {   /* 00809998 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00809999 MOV ESP,EBP */
    {   /* 0080999b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0080999c RET 0xc */
}
__attribute__((noinline)) void fn_008099a0(X86 *RECOMP_CTX c) {
    {   /* 008099a0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 008099a1 MOV EBP,ESP */
    {   /* 008099a3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008099a6 SUB ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 008099a9 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 008099ac MOVAPS XMM1,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 008099af PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008099b0 MOV ESI,ECX */
    {   /* 008099b2 MOVAPS XMM3,xmmword ptr [ESI + 0x40] */
        uint32_t s0_ = rd32((c->r[6] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x40u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 008099b6 MOVAPS XMM2,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 008099ba MOVAPS XMM5,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 008099be MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 008099c1 MOVAPS XMM4,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 008099c4 SHUFPS XMM4,XMM3,0x44 */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = d0_;
        c->xmm[4][1] = d1_;
        c->xmm[4][2] = s0_;
        c->xmm[4][3] = s1_;
    }
    {   /* 008099c8 MOVAPS XMM7,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 008099cb MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 008099ce SHUFPS XMM0,XMM5,0x44 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[5][0];
        uint32_t s1_ = c->xmm[5][1];
        uint32_t s2_ = c->xmm[5][2];
        uint32_t s3_ = c->xmm[5][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d1_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s1_;
    }
    {   /* 008099d2 SHUFPS XMM7,XMM3,0xee */
        uint32_t d0_ = c->xmm[7][0];
        uint32_t d1_ = c->xmm[7][1];
        uint32_t d2_ = c->xmm[7][2];
        uint32_t d3_ = c->xmm[7][3];
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = d2_;
        c->xmm[7][1] = d3_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 008099d6 SHUFPS XMM2,XMM5,0xee */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[5][0];
        uint32_t s1_ = c->xmm[5][1];
        uint32_t s2_ = c->xmm[5][2];
        uint32_t s3_ = c->xmm[5][3];
        c->xmm[2][0] = d2_;
        c->xmm[2][1] = d3_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 008099da MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 008099dd MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 008099e0 SHUFPS XMM3,XMM1,0x55 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = d1_;
        c->xmm[3][1] = d1_;
        c->xmm[3][2] = s1_;
        c->xmm[3][3] = s1_;
    }
    {   /* 008099e4 SHUFPS XMM5,XMM4,0xdd */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[5][0] = d1_;
        c->xmm[5][1] = d3_;
        c->xmm[5][2] = s1_;
        c->xmm[5][3] = s3_;
    }
    {   /* 008099e8 MULPS XMM5,XMM3 */
        float a0_ = sse_float(c->xmm[5][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[5][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[5][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[5][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[5][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[5][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[5][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[5][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 008099eb SHUFPS XMM0,XMM4,0x88 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s2_;
    }
    {   /* 008099ef MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 008099f2 MOVAPS XMM6,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 008099f5 SHUFPS XMM3,XMM1,0x0 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = d0_;
        c->xmm[3][1] = d0_;
        c->xmm[3][2] = s0_;
        c->xmm[3][3] = s0_;
    }
    {   /* 008099f9 MULPS XMM0,XMM3 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    c->r[0] = (c->r[4] + 0x10u);  /* 008099fc LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00809a00 SHUFPS XMM6,XMM1,0xaa */
        uint32_t d0_ = c->xmm[6][0];
        uint32_t d1_ = c->xmm[6][1];
        uint32_t d2_ = c->xmm[6][2];
        uint32_t d3_ = c->xmm[6][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[6][0] = d2_;
        c->xmm[6][1] = d2_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s2_;
    }
    {   /* 00809a04 SHUFPS XMM2,XMM7,0x88 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[7][0];
        uint32_t s1_ = c->xmm[7][1];
        uint32_t s2_ = c->xmm[7][2];
        uint32_t s3_ = c->xmm[7][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d2_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s2_;
    }
    {   /* 00809a08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809a09 MULPS XMM2,XMM6 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[6][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[6][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[6][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[6][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809a0c ADDPS XMM0,XMM5 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809a0f ADDPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 00809a12 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 00809a16 MOVAPS xmmword ptr [ESP + 0x24],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x24u) + 0u, s0_);
        wr32((c->r[4] + 0x24u) + 4u, s1_);
        wr32((c->r[4] + 0x24u) + 8u, s2_);
        wr32((c->r[4] + 0x24u) + 12u, s3_);
    }
    c->r[2] = rd32(c->r[1]);  /* 00809a1b MOV EDX,dword ptr [ECX] */
    {   /* 00809a1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809a1e CALL dword ptr [EDX + 0x24] */
        uint32_t t_ = rd32((c->r[2] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x809a21u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x809a1eu; recomp_jump(c, 0x809a21u); return;
}
__attribute__((noinline)) void fn_00809a21(X86 *RECOMP_CTX c) {
    {   /* 00809a21 MOVAPS XMM0,xmmword ptr [ESP + 0x10] */
        uint32_t s0_ = rd32((c->r[4] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00809a26 MOVAPS XMM1,xmmword ptr [ESI + 0x50] */
        uint32_t s0_ = rd32((c->r[6] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 00809a2a MOVAPS XMM3,xmmword ptr [ESI + 0x40] */
        uint32_t s0_ = rd32((c->r[6] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x40u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00809a2e MOV EAX,dword ptr [EBP + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00809a31 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00809a35 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00809a38 SHUFPS XMM2,XMM0,0xaa */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d2_;
        c->xmm[2][1] = d2_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s2_;
    }
    {   /* 00809a3c MULPS XMM3,XMM2 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809a3f MOVAPS XMM2,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00809a43 ADDPS XMM3,XMM1 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809a46 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 00809a49 SHUFPS XMM1,XMM0,0x55 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s1_;
    }
    {   /* 00809a4d MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809a50 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 00809a53 SHUFPS XMM1,XMM0,0x0 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d0_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s0_;
    }
    {   /* 00809a57 MOVAPS XMM0,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00809a5b MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809a5e ADDPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809a61 ADDPS XMM0,XMM3 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809a64 MOVAPS xmmword ptr [EAX],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[0] + 0u, s0_);
        wr32(c->r[0] + 4u, s1_);
        wr32(c->r[0] + 8u, s2_);
        wr32(c->r[0] + 12u, s3_);
    }
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 00809a67 MOV dword ptr [EAX + 0xc],ECX */
    {   /* 00809a6a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 00809a6b MOV ESP,EBP */
    {   /* 00809a6d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00809a6e RET 0x8 */
}
__attribute__((noinline)) void fn_00809a80(X86 *RECOMP_CTX c) {
    {   /* 00809a80 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00809a81 MOV EBP,ESP */
    {   /* 00809a83 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00809a86 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 00809a87 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 00809a8a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 00809a8b MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 00809a8e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809a8f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 00809a90 MOV EDI,dword ptr [EBP + 0x10] */
    {   /* 00809a93 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00809a94 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 00809a96 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[0] = rd32(c->r[1]);  /* 00809a99 MOV EAX,dword ptr [ECX] */
    {   /* 00809a9b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809a9c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809a9d CALL dword ptr [EAX + 0x28] */
        uint32_t t_ = rd32((c->r[0] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x809aa0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x809a9du; recomp_jump(c, 0x809aa0u); return;
}
__attribute__((noinline)) void fn_00809aa0(X86 *RECOMP_CTX c) {
    {   /* 00809aa0 MOVAPS XMM1,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 00809aa4 MOVAPS XMM2,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00809aa8 MOVAPS XMM3,xmmword ptr [ESI + 0x40] */
        uint32_t s0_ = rd32((c->r[6] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x40u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00809aac MOVAPS XMM4,xmmword ptr [ESI + 0x50] */
        uint32_t s0_ = rd32((c->r[6] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x50u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    c->r[1] = c->r[3];  /* 00809ab0 MOV ECX,EBX */
    c->r[0] = c->r[7];  /* 00809ab2 MOV EAX,EDI */
    c->eip = 0x809ab2u; recomp_jump(c, 0x809ab4u); return;
}
__attribute__((noinline)) void fn_00809ab4(X86 *RECOMP_CTX c) {
L_00809ab4: ;
    {   /* 00809ab4 MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 00809ab7 FLD float ptr [EAX + 0xc] */
    {   /* 00809aba MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 00809abd SHUFPS XMM5,XMM0,0xaa */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = d2_;
        c->xmm[5][1] = d2_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s2_;
    }
    {   /* 00809ac1 MOVAPS XMM6,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 00809ac4 MULPS XMM6,XMM5 */
        float a0_ = sse_float(c->xmm[6][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[6][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[6][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[6][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[6][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[6][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[6][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[6][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809ac7 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 00809aca SHUFPS XMM5,XMM0,0x55 */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = d1_;
        c->xmm[5][1] = d1_;
        c->xmm[5][2] = s1_;
        c->xmm[5][3] = s1_;
    }
    {   /* 00809ace MOVAPS XMM7,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 00809ad1 MULPS XMM7,XMM5 */
        float a0_ = sse_float(c->xmm[7][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[7][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[7][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[7][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[7][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[7][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[7][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[7][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809ad4 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 00809ad7 SHUFPS XMM5,XMM0,0x0 */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = d0_;
        c->xmm[5][1] = d0_;
        c->xmm[5][2] = s0_;
        c->xmm[5][3] = s0_;
    }
    {   /* 00809adb MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00809ade MULPS XMM0,XMM5 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809ae1 ADDPS XMM6,XMM4 */
        float a0_ = sse_float(c->xmm[6][0]);
        float b0_ = sse_float(c->xmm[4][0]);
        float a1_ = sse_float(c->xmm[6][1]);
        float b1_ = sse_float(c->xmm[4][1]);
        float a2_ = sse_float(c->xmm[6][2]);
        float b2_ = sse_float(c->xmm[4][2]);
        float a3_ = sse_float(c->xmm[6][3]);
        float b3_ = sse_float(c->xmm[4][3]);
        c->xmm[6][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[6][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[6][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[6][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809ae4 ADDPS XMM0,XMM7 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[7][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[7][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[7][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[7][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809ae7 ADDPS XMM0,XMM6 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[6][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[6][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[6][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[6][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809aea MOVAPS xmmword ptr [EAX],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[0] + 0u, s0_);
        wr32(c->r[0] + 4u, s1_);
        wr32(c->r[0] + 8u, s2_);
        wr32(c->r[0] + 12u, s3_);
    }
    {   /* 00809aed FSTP float ptr [EAX + 0xc] */
        wrf32((c->r[0] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00809af0 ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 00809af3 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00809af4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { recomp_jump(c, 0x00809ab4u); }  /* 00809af6 JG 0x809ab4 */
    c->eip = 0x809af6u; recomp_jump(c, 0x809af8u); return;
}
__attribute__((noinline)) void fn_00809af8(X86 *RECOMP_CTX c) {
    {   /* 00809af8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00809af9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00809afa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00809afb MOV ESP,EBP */
    {   /* 00809afd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00809afe RET 0xc */
}
__attribute__((noinline)) void fn_00809b10(X86 *RECOMP_CTX c) {
    {   /* 00809b10 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00809b11 MOV EBP,ESP */
    {   /* 00809b13 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00809b16 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00809b19 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00809b1a MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 00809b1c MOV ECX,dword ptr [ESI + 0x10] */
    c->r[0] = rd32(c->r[1]);  /* 00809b1f MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[4] + 0x10u);  /* 00809b21 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00809b25 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809b26 CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x809b29u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x809b26u; recomp_jump(c, 0x809b29u); return;
}
__attribute__((noinline)) void fn_00809b29(X86 *RECOMP_CTX c) {
    {   /* 00809b29 MOVAPS XMM0,xmmword ptr [ESP + 0x10] */
        uint32_t s0_ = rd32((c->r[4] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00809b2e MOVAPS XMM1,xmmword ptr [ESI + 0x50] */
        uint32_t s0_ = rd32((c->r[6] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 00809b32 MOVAPS XMM3,xmmword ptr [ESI + 0x40] */
        uint32_t s0_ = rd32((c->r[6] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x40u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00809b36 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 00809b39 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00809b3c SHUFPS XMM2,XMM0,0xaa */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d2_;
        c->xmm[2][1] = d2_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s2_;
    }
    {   /* 00809b40 MULPS XMM3,XMM2 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809b43 MOVAPS XMM2,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00809b47 ADDPS XMM3,XMM1 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809b4a MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 00809b4d SHUFPS XMM1,XMM0,0x55 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d1_;
        c->xmm[1][1] = d1_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s1_;
    }
    {   /* 00809b51 MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809b54 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 00809b57 SHUFPS XMM1,XMM0,0x0 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d0_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s0_;
    }
    {   /* 00809b5b MOVAPS XMM0,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00809b5f MULPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809b62 ADDPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809b65 ADDPS XMM0,XMM3 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809b68 MOVAPS xmmword ptr [EAX],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[0] + 0u, s0_);
        wr32(c->r[0] + 4u, s1_);
        wr32(c->r[0] + 8u, s2_);
        wr32(c->r[0] + 12u, s3_);
    }
    {   /* 00809b6b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 00809b6c MOV ESP,EBP */
    {   /* 00809b6e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00809b6f RET 0x4 */
}
__attribute__((noinline)) void fn_00809b80(X86 *RECOMP_CTX c) {
    {   /* 00809b80 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00809b81 MOV EBP,ESP */
    {   /* 00809b83 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00809b86 SUB ESP,0x14 */
        uint32_t a_ = c->r[4], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00809b89 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 00809b8a MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 00809b8d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00809b8e MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 00809b90 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[0] = rd32(c->r[1]);  /* 00809b93 MOV EAX,dword ptr [ECX] */
    {   /* 00809b95 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809b96 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809b97 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x809b9au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x809b97u; recomp_jump(c, 0x809b9au); return;
}
__attribute__((noinline)) void fn_00809b9a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 00809b9a MOV ECX,dword ptr [ESI + 0x10] */
    c->r[2] = rd32(c->r[1]);  /* 00809b9d MOV EDX,dword ptr [ECX] */
    c->r[7] = c->r[0];  /* 00809b9f MOV EDI,EAX */
    c->r[0] = (c->r[4] + 0x18u);  /* 00809ba1 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00809ba5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00809ba6 CALL dword ptr [EDX + 0x1c] */
        uint32_t t_ = rd32((c->r[2] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x809ba9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x809ba6u; recomp_jump(c, 0x809ba9u); return;
}
__attribute__((noinline)) void fn_00809ba9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00809ba9 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00809bad MOVAPS XMM1,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 00809bb1 MOVAPS XMM2,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00809bb5 MOVAPS XMM3,xmmword ptr [ESI + 0x40] */
        uint32_t s0_ = rd32((c->r[6] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x40u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00809bb9 MOVAPS XMM4,xmmword ptr [ESI + 0x50] */
        uint32_t s0_ = rd32((c->r[6] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x50u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    c->r[1] = c->r[3];  /* 00809bbd MOV ECX,EBX */
    c->r[0] = c->r[7];  /* 00809bbf MOV EAX,EDI */
    {   /* 00809bc1 SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x809bc1u; recomp_jump(c, 0x809bc3u); return;
}
__attribute__((noinline)) void fn_00809bc3(X86 *RECOMP_CTX c) {
L_00809bc3: ;
    {   /* 00809bc3 MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 00809bc6 FLD float ptr [EAX + 0xc] */
    {   /* 00809bc9 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 00809bcc SHUFPS XMM5,XMM0,0xaa */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = d2_;
        c->xmm[5][1] = d2_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s2_;
    }
    {   /* 00809bd0 MOVAPS XMM6,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 00809bd3 MULPS XMM6,XMM5 */
        float a0_ = sse_float(c->xmm[6][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[6][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[6][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[6][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[6][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[6][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[6][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[6][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809bd6 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 00809bd9 SHUFPS XMM5,XMM0,0x55 */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = d1_;
        c->xmm[5][1] = d1_;
        c->xmm[5][2] = s1_;
        c->xmm[5][3] = s1_;
    }
    {   /* 00809bdd MOVAPS XMM7,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 00809be0 MULPS XMM7,XMM5 */
        float a0_ = sse_float(c->xmm[7][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[7][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[7][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[7][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[7][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[7][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[7][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[7][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809be3 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 00809be6 SHUFPS XMM5,XMM0,0x0 */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = d0_;
        c->xmm[5][1] = d0_;
        c->xmm[5][2] = s0_;
        c->xmm[5][3] = s0_;
    }
    {   /* 00809bea MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00809bed MULPS XMM0,XMM5 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 00809bf0 ADDPS XMM6,XMM4 */
        float a0_ = sse_float(c->xmm[6][0]);
        float b0_ = sse_float(c->xmm[4][0]);
        float a1_ = sse_float(c->xmm[6][1]);
        float b1_ = sse_float(c->xmm[4][1]);
        float a2_ = sse_float(c->xmm[6][2]);
        float b2_ = sse_float(c->xmm[4][2]);
        float a3_ = sse_float(c->xmm[6][3]);
        float b3_ = sse_float(c->xmm[4][3]);
        c->xmm[6][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[6][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[6][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[6][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809bf3 ADDPS XMM0,XMM7 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[7][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[7][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[7][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[7][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809bf6 ADDPS XMM0,XMM6 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[6][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[6][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[6][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[6][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 00809bf9 MOVAPS xmmword ptr [ECX + EAX*0x1],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[1] + c->r[0]) + 0u, s0_);
        wr32((c->r[1] + c->r[0]) + 4u, s1_);
        wr32((c->r[1] + c->r[0]) + 8u, s2_);
        wr32((c->r[1] + c->r[0]) + 12u, s3_);
    }
    {   /* 00809bfd FSTP float ptr [ECX + EAX*0x1 + 0xc] */
        wrf32((c->r[1] + c->r[0] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00809c01 ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 00809c04 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00809c05 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { recomp_jump(c, 0x00809bc3u); }  /* 00809c07 JG 0x809bc3 */
    c->eip = 0x809c07u; recomp_jump(c, 0x809c09u); return;
}
__attribute__((noinline)) void fn_00809c09(X86 *RECOMP_CTX c) {
    {   /* 00809c09 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00809c0a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 00809c0b MOV EAX,EBX */
    {   /* 00809c0d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00809c0e MOV ESP,EBP */
    {   /* 00809c10 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00809c11 RET 0x4 */
}
__attribute__((noinline)) void fn_0080a120(X86 *RECOMP_CTX c) {
    {   /* 0080a120 CALL 0x83a7b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x80a125u);
        recomp_call(c, 0x83a7b0u);
    }
    c->eip = 0x80a120u; recomp_jump(c, 0x80a125u); return;
}
__attribute__((noinline)) void fn_0080a125(X86 *RECOMP_CTX c) {
    {   /* 0080a125 CALL 0x83a4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x80a12au);
        recomp_call(c, 0x83a4f0u);
    }
    c->eip = 0x80a125u; recomp_jump(c, 0x80a12au); return;
}
__attribute__((noinline)) void fn_0080a12a(X86 *RECOMP_CTX c) {
    c->eip = 0x80a12au; recomp_jump(c, 0x839410u); return;  /* 0080a12a JMP 0x839410 */
}
__attribute__((noinline)) void fn_0080aa00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0080aa00 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0080aa06 PUSH 0x80a920 */
        uint32_t v_ = 0x80a920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080aa0b PUSH 0xa4f30c */
        uint32_t v_ = 0xa4f30cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080aa10 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x80aa15u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x80aa10u; recomp_jump(c, 0x80aa15u); return;
}
__attribute__((noinline)) void fn_0080aa15(X86 *RECOMP_CTX c) {
    wr32(0xb4d810u, (uint32_t)(c->r[0]));  /* 0080aa15 MOV dword ptr [0xb4d810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080aa1a RET */
}
__attribute__((noinline)) void fn_0080ac40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0080ac40 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0080ac46 PUSH 0x80abf0 */
        uint32_t v_ = 0x80abf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080ac4b PUSH 0xa45bd4 */
        uint32_t v_ = 0xa45bd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080ac50 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x80ac55u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x80ac50u; recomp_jump(c, 0x80ac55u); return;
}
__attribute__((noinline)) void fn_0080ac55(X86 *RECOMP_CTX c) {
    wr32(0xb4d814u, (uint32_t)(c->r[0]));  /* 0080ac55 MOV dword ptr [0xb4d814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080ac5a RET */
}
__attribute__((noinline)) void fn_0080aff0(X86 *RECOMP_CTX c) {
    {   /* 0080aff0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0080aff1 MOV ESI,ECX */
    {   /* 0080aff3 CALL 0x826c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x80aff8u);
        recomp_call(c, 0x826c80u);
    }
    c->eip = 0x80aff3u; recomp_jump(c, 0x80aff8u); return;
}
__attribute__((noinline)) void fn_0080aff8(X86 *RECOMP_CTX c) {
    {   /* 0080aff8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x80affdu; recomp_jump(c, 0x80b012u); return; }  /* 0080affd JE 0x80b012 */
    c->eip = 0x80affdu; recomp_jump(c, 0x80afffu); return;
}
__attribute__((noinline)) void fn_0080afff(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x4u)));  /* 0080afff MOVZX EDX,word ptr [ESI + 0x4] */
    c->r[1] = rd32(0xb49468u);  /* 0080b003 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0080b009 MOV EAX,dword ptr [ECX] */
    {   /* 0080b00b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080b00d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080b00e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080b00f CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x80b012u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x80b00fu; recomp_jump(c, 0x80b012u); return;
}
__attribute__((noinline)) void fn_0080b012(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0080b012 MOV EAX,ESI */
    {   /* 0080b014 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0080b015 RET 0x4 */
}
__attribute__((noinline)) void fn_0080b050(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0080b050 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0080b056 PUSH 0x80b020 */
        uint32_t v_ = 0x80b020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080b05b PUSH 0xa4f388 */
        uint32_t v_ = 0xa4f388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080b060 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x80b065u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x80b060u; recomp_jump(c, 0x80b065u); return;
}
__attribute__((noinline)) void fn_0080b065(X86 *RECOMP_CTX c) {
    wr32(0xb4d818u, (uint32_t)(c->r[0]));  /* 0080b065 MOV dword ptr [0xb4d818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080b06a RET */
}
__attribute__((noinline)) void fn_0080bc10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0080bc10 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0080bc16 PUSH 0x80bbe0 */
        uint32_t v_ = 0x80bbe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080bc1b PUSH 0xa4f3f8 */
        uint32_t v_ = 0xa4f3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080bc20 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x80bc25u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x80bc20u; recomp_jump(c, 0x80bc25u); return;
}
__attribute__((noinline)) void fn_0080bc25(X86 *RECOMP_CTX c) {
    wr32(0xb4d81cu, (uint32_t)(c->r[0]));  /* 0080bc25 MOV dword ptr [0xb4d81c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080bc2a RET */
}
__attribute__((noinline)) void fn_0080c8a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0080c8a0 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0080c8a6 PUSH 0x80c870 */
        uint32_t v_ = 0x80c870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080c8ab PUSH 0xa4f498 */
        uint32_t v_ = 0xa4f498u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080c8b0 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x80c8b5u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x80c8b0u; recomp_jump(c, 0x80c8b5u); return;
}
__attribute__((noinline)) void fn_0080c8b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d820u, (uint32_t)(c->r[0]));  /* 0080c8b5 MOV dword ptr [0xb4d820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080c8ba RET */
}
__attribute__((noinline)) void fn_0080d2e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0080d2e0 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0080d2e6 PUSH 0x80d2b0 */
        uint32_t v_ = 0x80d2b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080d2eb PUSH 0xa4f590 */
        uint32_t v_ = 0xa4f590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080d2f0 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x80d2f5u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x80d2f0u; recomp_jump(c, 0x80d2f5u); return;
}
__attribute__((noinline)) void fn_0080d2f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d82cu, (uint32_t)(c->r[0]));  /* 0080d2f5 MOV dword ptr [0xb4d82c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080d2fa RET */
}
__attribute__((noinline)) void fn_0080dd50(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0080dd50 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0080dd56 PUSH 0x80dd20 */
        uint32_t v_ = 0x80dd20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080dd5b PUSH 0xa3a354 */
        uint32_t v_ = 0xa3a354u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080dd60 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x80dd65u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x80dd60u; recomp_jump(c, 0x80dd65u); return;
}
__attribute__((noinline)) void fn_0080dd65(X86 *RECOMP_CTX c) {
    wr32(0xb4d838u, (uint32_t)(c->r[0]));  /* 0080dd65 MOV dword ptr [0xb4d838],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080dd6a RET */
}
__attribute__((noinline)) void fn_0080e7f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0080e7f0 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0080e7f6 PUSH 0x80e7c0 */
        uint32_t v_ = 0x80e7c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080e7fb PUSH 0xa4f6f4 */
        uint32_t v_ = 0xa4f6f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080e800 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x80e805u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x80e800u; recomp_jump(c, 0x80e805u); return;
}
__attribute__((noinline)) void fn_0080e805(X86 *RECOMP_CTX c) {
    wr32(0xb4d844u, (uint32_t)(c->r[0]));  /* 0080e805 MOV dword ptr [0xb4d844],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080e80a RET */
}
__attribute__((noinline)) void fn_0080eb30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0080eb30 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0080eb36 MOV EAX,dword ptr [ECX] */
    {   /* 0080eb38 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080eb3a PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080eb3c CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x80eb3fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x80eb3cu; recomp_jump(c, 0x80eb3fu); return;
}
__attribute__((noinline)) void fn_0080eb3f(X86 *RECOMP_CTX c) {
    wr16((c->r[0] + 0x4u), (uint16_t)(0x14u));  /* 0080eb3f MOV word ptr [EAX + 0x4],0x14 */
    wr16((c->r[0] + 0x6u), (uint16_t)(0x1u));  /* 0080eb45 MOV word ptr [EAX + 0x6],0x1 */
    wr32(c->r[0], (uint32_t)(0xa4f790u));  /* 0080eb4b MOV dword ptr [EAX],0xa4f790 */
    {   /* 0080eb51 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0080eb53 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0080eb56 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(0x80000000u));  /* 0080eb59 MOV dword ptr [EAX + 0x10],0x80000000 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080eb60 RET */
}
__attribute__((noinline)) void fn_0080eb70(X86 *RECOMP_CTX c) {
    {   /* 0080eb70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0080eb71 MOV ESI,ECX */
    {   /* 0080eb73 CALL 0x80eba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x80eb78u);
        recomp_call(c, 0x80eba0u);
    }
    c->eip = 0x80eb73u; recomp_jump(c, 0x80eb78u); return;
}
__attribute__((noinline)) void fn_0080eb78(X86 *RECOMP_CTX c) {
    {   /* 0080eb78 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x80eb7du; recomp_jump(c, 0x80eb92u); return; }  /* 0080eb7d JE 0x80eb92 */
    c->eip = 0x80eb7du; recomp_jump(c, 0x80eb7fu); return;
}
__attribute__((noinline)) void fn_0080eb7f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x4u)));  /* 0080eb7f MOVZX EDX,word ptr [ESI + 0x4] */
    c->r[1] = rd32(0xb49468u);  /* 0080eb83 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0080eb89 MOV EAX,dword ptr [ECX] */
    {   /* 0080eb8b PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080eb8d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080eb8e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080eb8f CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x80eb92u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x80eb8fu; recomp_jump(c, 0x80eb92u); return;
}
__attribute__((noinline)) void fn_0080eb92(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0080eb92 MOV EAX,ESI */
    {   /* 0080eb94 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0080eb95 RET 0x4 */
}
__attribute__((noinline)) void fn_0080eba0(X86 *RECOMP_CTX c) {
    {   /* 0080eba0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0080eba1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0080eba3 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0080eba6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x80eba8u; recomp_jump(c, 0x80ebdeu); return; }  /* 0080eba8 JS 0x80ebde */
    c->eip = 0x80eba8u; recomp_jump(c, 0x80ebaau); return;
}
__attribute__((noinline)) void fn_0080ebaa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0080ebaa MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0080ebb0 MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0080ebb7 MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0080ebba MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0080ebc0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x80ebc2u; recomp_jump(c, 0x80ebcau); return; }  /* 0080ebc2 JNE 0x80ebca */
    c->eip = 0x80ebc2u; recomp_jump(c, 0x80ebc4u); return;
}
__attribute__((noinline)) void fn_0080ebc4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0080ebc4 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x80ebc4u; recomp_jump(c, 0x80ebcau); return;
}
__attribute__((noinline)) void fn_0080ebca(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0080ebca MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0080ebcd AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0080ebd2 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0080ebd4 SHL EAX,0x2 */
    {   /* 0080ebd7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080ebd8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080ebd9 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x80ebdeu);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x80ebd9u; recomp_jump(c, 0x80ebdeu); return;
}
__attribute__((noinline)) void fn_0080ebde(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa01ce4u));  /* 0080ebde MOV dword ptr [ESI],0xa01ce4 */
    {   /* 0080ebe4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080ebe5 RET */
}
__attribute__((noinline)) void fn_0080ee60(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0080ee60 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0080ee66 PUSH 0x80ebf0 */
        uint32_t v_ = 0x80ebf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080ee6b PUSH 0xa3a348 */
        uint32_t v_ = 0xa3a348u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080ee70 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x80ee75u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x80ee70u; recomp_jump(c, 0x80ee75u); return;
}
__attribute__((noinline)) void fn_0080ee75(X86 *RECOMP_CTX c) {
    wr32(0xb4d848u, (uint32_t)(c->r[0]));  /* 0080ee75 MOV dword ptr [0xb4d848],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080ee7a RET */
}
__attribute__((noinline)) void fn_0080f780(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0080f780 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0080f786 PUSH 0x80f700 */
        uint32_t v_ = 0x80f700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080f78b PUSH 0xa4f83c */
        uint32_t v_ = 0xa4f83cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080f790 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x80f795u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x80f790u; recomp_jump(c, 0x80f795u); return;
}
__attribute__((noinline)) void fn_0080f795(X86 *RECOMP_CTX c) {
    wr32(0xb4d854u, (uint32_t)(c->r[0]));  /* 0080f795 MOV dword ptr [0xb4d854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080f79a RET */
}
__attribute__((noinline)) void fn_0080fca0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4eaf4u);  /* 0080fca0 MOV ECX,dword ptr [0xb4eaf4] */
    {   /* 0080fca6 PUSH 0x80fc20 */
        uint32_t v_ = 0x80fc20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080fcab PUSH 0xa4f8a8 */
        uint32_t v_ = 0xa4f8a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0080fcb0 CALL 0x83ab90 */
        c->r[4] -= 4; wr32(c->r[4], 0x80fcb5u);
        recomp_call(c, 0x83ab90u);
    }
    c->eip = 0x80fcb0u; recomp_jump(c, 0x80fcb5u); return;
}
__attribute__((noinline)) void fn_0080fcb5(X86 *RECOMP_CTX c) {
    wr32(0xb4d858u, (uint32_t)(c->r[0]));  /* 0080fcb5 MOV dword ptr [0xb4d858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0080fcba RET */
}
bool unit_00809673(X86* c, uint32_t va) {
    switch (va) {
    case 0x809673: fn_00809673(c); return true;
    case 0x809680: fn_00809680(c); return true;
    case 0x80969d: fn_0080969d(c); return true;
    case 0x8096b2: fn_008096b2(c); return true;
    case 0x8096c0: fn_008096c0(c); return true;
    case 0x80973d: fn_0080973d(c); return true;
    case 0x8097c0: fn_008097c0(c); return true;
    case 0x8097ec: fn_008097ec(c); return true;
    case 0x8097fc: fn_008097fc(c); return true;
    case 0x809810: fn_00809810(c); return true;
    case 0x809907: fn_00809907(c); return true;
    case 0x80990f: fn_0080990f(c); return true;
    case 0x809939: fn_00809939(c); return true;
    case 0x809957: fn_00809957(c); return true;
    case 0x809967: fn_00809967(c); return true;
    case 0x80998d: fn_0080998d(c); return true;
    case 0x8099a0: fn_008099a0(c); return true;
    case 0x809a21: fn_00809a21(c); return true;
    case 0x809a80: fn_00809a80(c); return true;
    case 0x809aa0: fn_00809aa0(c); return true;
    case 0x809ab4: fn_00809ab4(c); return true;
    case 0x809af8: fn_00809af8(c); return true;
    case 0x809b10: fn_00809b10(c); return true;
    case 0x809b29: fn_00809b29(c); return true;
    case 0x809b80: fn_00809b80(c); return true;
    case 0x809b9a: fn_00809b9a(c); return true;
    case 0x809ba9: fn_00809ba9(c); return true;
    case 0x809bc3: fn_00809bc3(c); return true;
    case 0x809c09: fn_00809c09(c); return true;
    case 0x80a120: fn_0080a120(c); return true;
    case 0x80a125: fn_0080a125(c); return true;
    case 0x80a12a: fn_0080a12a(c); return true;
    case 0x80aa00: fn_0080aa00(c); return true;
    case 0x80aa15: fn_0080aa15(c); return true;
    case 0x80ac40: fn_0080ac40(c); return true;
    case 0x80ac55: fn_0080ac55(c); return true;
    case 0x80aff0: fn_0080aff0(c); return true;
    case 0x80aff8: fn_0080aff8(c); return true;
    case 0x80afff: fn_0080afff(c); return true;
    case 0x80b012: fn_0080b012(c); return true;
    case 0x80b050: fn_0080b050(c); return true;
    case 0x80b065: fn_0080b065(c); return true;
    case 0x80bc10: fn_0080bc10(c); return true;
    case 0x80bc25: fn_0080bc25(c); return true;
    case 0x80c8a0: fn_0080c8a0(c); return true;
    case 0x80c8b5: fn_0080c8b5(c); return true;
    case 0x80d2e0: fn_0080d2e0(c); return true;
    case 0x80d2f5: fn_0080d2f5(c); return true;
    case 0x80dd50: fn_0080dd50(c); return true;
    case 0x80dd65: fn_0080dd65(c); return true;
    case 0x80e7f0: fn_0080e7f0(c); return true;
    case 0x80e805: fn_0080e805(c); return true;
    case 0x80eb30: fn_0080eb30(c); return true;
    case 0x80eb3f: fn_0080eb3f(c); return true;
    case 0x80eb70: fn_0080eb70(c); return true;
    case 0x80eb78: fn_0080eb78(c); return true;
    case 0x80eb7f: fn_0080eb7f(c); return true;
    case 0x80eb92: fn_0080eb92(c); return true;
    case 0x80eba0: fn_0080eba0(c); return true;
    case 0x80ebaa: fn_0080ebaa(c); return true;
    case 0x80ebc4: fn_0080ebc4(c); return true;
    case 0x80ebca: fn_0080ebca(c); return true;
    case 0x80ebde: fn_0080ebde(c); return true;
    case 0x80ee60: fn_0080ee60(c); return true;
    case 0x80ee75: fn_0080ee75(c); return true;
    case 0x80f780: fn_0080f780(c); return true;
    case 0x80f795: fn_0080f795(c); return true;
    case 0x80fca0: fn_0080fca0(c); return true;
    case 0x80fcb5: fn_0080fcb5(c); return true;
    default: return false;
    }
}
