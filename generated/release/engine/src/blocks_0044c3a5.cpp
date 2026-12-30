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
__attribute__((noinline)) void fn_0084c3a5(X86 *RECOMP_CTX c) {
    {   /* 0084c3a5 ADD ECX,0x50 */
        uint32_t a_ = c->r[1], b_ = 0x50u;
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
    c->r[0] = (c->r[6] + 0x10b0u);  /* 0084c3a8 LEA EAX,dword ptr [ESI + 0x10b0] */
    {   /* 0084c3ae CMP ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84c3b0u; recomp_jump(c, 0x84c360u); return; }  /* 0084c3b0 JNE 0x84c360 */
    c->eip = 0x84c3b0u; recomp_jump(c, 0x84c3b2u); return;
}
__attribute__((noinline)) void fn_0084c3b2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0084c3b2 MOV EDI,dword ptr [ESP + 0xc] */
    c->eip = 0x84c3b2u; recomp_jump(c, 0x84c3b6u); return;
}
__attribute__((noinline)) void fn_0084c3b6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x1060u);  /* 0084c3b6 LEA ECX,dword ptr [ESI + 0x1060] */
    {   /* 0084c3bc CALL 0x84bd00 */
        c->r[4] -= 4; wr32(c->r[4], 0x84c3c1u);
        recomp_call(c, 0x84bd00u);
    }
    c->eip = 0x84c3bcu; recomp_jump(c, 0x84c3c1u); return;
}
__attribute__((noinline)) void fn_0084c3c1(X86 *RECOMP_CTX c) {
    {   /* 0084c3c1 MOVAPS XMM0,xmmword ptr [ESI + 0x60] */
        uint32_t s0_ = rd32((c->r[6] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c3c5 MOVAPS XMM2,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0084c3c9 MOVAPS XMM1,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0084c3cc SUBPS XMM2,XMM0 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    c->r[2] = (c->r[6] + 0x60u);  /* 0084c3cf LEA EDX,dword ptr [ESI + 0x60] */
    c->r[3] = (c->r[6] + 0x20u);  /* 0084c3d2 LEA EBX,dword ptr [ESI + 0x20] */
    {   /* 0084c3d5 MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c3d8 MULPS XMM0,XMM1 */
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
    {   /* 0084c3db MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0084c3de SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 0084c3e2 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 0084c3e5 LEA EAX,dword ptr [ESP + 0xc] */
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0084c3e9 ADDSS XMM1,XMM0 */
    {   /* 0084c3ed SHUFPS XMM2,XMM0,0xaa */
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
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 1));  /* 0084c3f1 ADDSS XMM2,XMM1 */
    wrf32(c->r[0], xmm_f32(c, 2));  /* 0084c3f5 MOVSS dword ptr [EAX],XMM2 */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0084c3f9 FLD float ptr [ESP + 0xc] */
    {   /* 0084c3fd FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0084c403 FNSTSW AX */
    {   /* 0084c405 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84c408u; recomp_jump(c, 0x84c425u); return; }  /* 0084c408 JNE 0x84c425 */
    c->eip = 0x84c408u; recomp_jump(c, 0x84c40au); return;
}
__attribute__((noinline)) void fn_0084c40a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x1024u), (uint32_t)(c->r[2]));  /* 0084c40a MOV dword ptr [ESI + 0x1024],EDX */
    wr32((c->r[6] + 0xfd4u), (uint32_t)(c->r[2]));  /* 0084c410 MOV dword ptr [ESI + 0xfd4],EDX */
    wr32((c->r[7] + 0x14u), (uint32_t)(c->r[2]));  /* 0084c416 MOV dword ptr [EDI + 0x14],EDX */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[3]));  /* 0084c419 MOV dword ptr [ECX + 0x14],EBX */
    wr32((c->r[6] + 0xfe4u), (uint32_t)(c->r[3]));  /* 0084c41c MOV dword ptr [ESI + 0xfe4],EBX */
    wr32((c->r[7] + 0x34u), (uint32_t)(c->r[3]));  /* 0084c422 MOV dword ptr [EDI + 0x34],EBX */
    c->eip = 0x84c422u; recomp_jump(c, 0x84c425u); return;
}
__attribute__((noinline)) void fn_0084c425(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0084c425 MOV ECX,EDI */
    c->r[6] = 0x4u;  /* 0084c427 MOV ESI,0x4 */
    c->r[4] = c->r[4];  /* 0084c42c LEA ESP,dword ptr [ESP] */
    c->eip = 0x84c42cu; recomp_jump(c, 0x84c430u); return;
}
__attribute__((noinline)) void fn_0084c430(X86 *RECOMP_CTX c) {
    {   /* 0084c430 CALL 0x84bd00 */
        c->r[4] -= 4; wr32(c->r[4], 0x84c435u);
        recomp_call(c, 0x84bd00u);
    }
    c->eip = 0x84c430u; recomp_jump(c, 0x84c435u); return;
}
__attribute__((noinline)) void fn_0084c435(X86 *RECOMP_CTX c) {
    {   /* 0084c435 ADD ECX,0x50 */
        uint32_t a_ = c->r[1], b_ = 0x50u;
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
    {   /* 0084c438 DEC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84c439u; recomp_jump(c, 0x84c430u); return; }  /* 0084c439 JNE 0x84c430 */
    c->eip = 0x84c439u; recomp_jump(c, 0x84c43bu); return;
}
__attribute__((noinline)) void fn_0084c43b(X86 *RECOMP_CTX c) {
    {   /* 0084c43b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0084c43c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0084c43d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0084c43e MOV ESP,EBP */
    {   /* 0084c440 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084c441 RET */
}
__attribute__((noinline)) void fn_0084c450(X86 *RECOMP_CTX c) {
    {   /* 0084c450 SUB ESP,0x19c */
        uint32_t a_ = c->r[4], b_ = 0x19cu;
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
    {   /* 0084c456 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1a4u));  /* 0084c457 MOV ESI,dword ptr [ESP + 0x1a4] */
    {   /* 0084c45e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x8u);  /* 0084c45f LEA EDX,dword ptr [ESP + 0x8] */
    c->r[0] = (c->r[4] + 0x14u);  /* 0084c463 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0084c467 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0084c468 MOV dword ptr [ESP + 0xc],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0084c46c MOV dword ptr [ESP + 0x10],0x0 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x80000064u));  /* 0084c474 MOV dword ptr [ESP + 0x14],0x80000064 */
    {   /* 0084c47c CALL 0x84ba50 */
        c->r[4] -= 4; wr32(c->r[4], 0x84c481u);
        recomp_call(c, 0x84ba50u);
    }
    c->eip = 0x84c47cu; recomp_jump(c, 0x84c481u); return;
}
__attribute__((noinline)) void fn_0084c481(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1a8u));  /* 0084c481 MOV EDX,dword ptr [ESP + 0x1a8] */
    c->r[0] = (c->r[4] + 0x1acu);  /* 0084c488 LEA EAX,dword ptr [ESP + 0x1ac] */
    {   /* 0084c48f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084c490 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084c491 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x10u);  /* 0084c492 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0084c496 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084c497 CALL 0x84bad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84c49cu);
        recomp_call(c, 0x84bad0u);
    }
    c->eip = 0x84c497u; recomp_jump(c, 0x84c49cu); return;
}
__attribute__((noinline)) void fn_0084c49c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0084c49c MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0084c49e MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0084c4a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x84c4a4u; recomp_jump(c, 0x84c4d0u); return; }  /* 0084c4a4 JS 0x84c4d0 */
    c->eip = 0x84c4a4u; recomp_jump(c, 0x84c4a6u); return;
}
__attribute__((noinline)) void fn_0084c4a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0084c4a6 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32(0xb54440u);  /* 0084c4aa MOV EDX,dword ptr [0xb54440] */
    {   /* 0084c4b0 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084c4b5 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0084c4b7 SHL EAX,0x2 */
    {   /* 0084c4ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->fs_base + 0x2cu));  /* 0084c4bb MOV EAX,dword ptr FS:[0x2c] */
    {   /* 0084c4c1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[0] + c->r[2] * 4u));  /* 0084c4c2 MOV ECX,dword ptr [EAX + EDX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0084c4c5 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0084c4cb CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x84c4d0u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x84c4cbu; recomp_jump(c, 0x84c4d0u); return;
}
__attribute__((noinline)) void fn_0084c4d0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0084c4d0 MOV EAX,ESI */
    {   /* 0084c4d2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0084c4d3 ADD ESP,0x19c */
        uint32_t a_ = c->r[4], b_ = 0x19cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0084c4d9 RET 0xc */
}
__attribute__((noinline)) void fn_0084c4e0(X86 *RECOMP_CTX c) {
    {   /* 0084c4e0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0084c4e1 MOV EBP,ESP */
    {   /* 0084c4e3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084c4e6 SUB ESP,0x2c */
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
    {   /* 0084c4e9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0084c4ea MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 0084c4ed MOVAPS XMM0,xmmword ptr [EBX] */
        uint32_t s0_ = rd32(c->r[3] + 0u);
        uint32_t s1_ = rd32(c->r[3] + 4u);
        uint32_t s2_ = rd32(c->r[3] + 8u);
        uint32_t s3_ = rd32(c->r[3] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c4f0 MOVAPS xmmword ptr [EDI + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[7] + 0x20u) + 0u, s0_);
        wr32((c->r[7] + 0x20u) + 4u, s1_);
        wr32((c->r[7] + 0x20u) + 8u, s2_);
        wr32((c->r[7] + 0x20u) + 12u, s3_);
    }
    {   /* 0084c4f4 MOVAPS XMM0,xmmword ptr [0xa3cf00] */
        uint32_t s0_ = rd32(0xa3cf00u + 0u);
        uint32_t s1_ = rd32(0xa3cf00u + 4u);
        uint32_t s2_ = rd32(0xa3cf00u + 8u);
        uint32_t s3_ = rd32(0xa3cf00u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c4fb MOVAPS XMM1,xmmword ptr [EBX] */
        uint32_t s0_ = rd32(c->r[3] + 0u);
        uint32_t s1_ = rd32(c->r[3] + 4u);
        uint32_t s2_ = rd32(c->r[3] + 8u);
        uint32_t s3_ = rd32(c->r[3] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[0] = rd32(c->r[1]);  /* 0084c4fe MOV EAX,dword ptr [ECX] */
    {   /* 0084c500 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0084c501 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0084c505 XORPS XMM1,XMM0 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d0_ ^ s0_;
        c->xmm[1][1] = d1_ ^ s1_;
        c->xmm[1][2] = d2_ ^ s2_;
        c->xmm[1][3] = d3_ ^ s3_;
    }
    {   /* 0084c508 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084c509 MOVAPS xmmword ptr [ESP + 0x18],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x18u) + 0u, s0_);
        wr32((c->r[4] + 0x18u) + 4u, s1_);
        wr32((c->r[4] + 0x18u) + 8u, s2_);
        wr32((c->r[4] + 0x18u) + 12u, s3_);
    }
    {   /* 0084c50e CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x84c511u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84c50eu; recomp_jump(c, 0x84c511u); return;
}
__attribute__((noinline)) void fn_0084c511(X86 *RECOMP_CTX c) {
    {   /* 0084c511 MOVAPS XMM3,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0084c515 MOVAPS XMM1,xmmword ptr [EBX] */
        uint32_t s0_ = rd32(c->r[3] + 0u);
        uint32_t s1_ = rd32(c->r[3] + 4u);
        uint32_t s2_ = rd32(c->r[3] + 8u);
        uint32_t s3_ = rd32(c->r[3] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0084c518 MOVAPS XMM2,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0084c51b MOVAPS XMM5,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0084c51f MOV ECX,dword ptr [EBP + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 0084c522 MOV EAX,dword ptr [ECX] */
    {   /* 0084c524 MOVAPS XMM4,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 0084c527 SHUFPS XMM4,XMM3,0x44 */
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
    {   /* 0084c52b MOVAPS XMM7,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 0084c52e MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c531 SHUFPS XMM0,XMM5,0x44 */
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
    {   /* 0084c535 SHUFPS XMM7,XMM3,0xee */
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
    {   /* 0084c539 SHUFPS XMM2,XMM5,0xee */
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
    {   /* 0084c53d MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0084c540 MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0084c543 SHUFPS XMM3,XMM1,0x55 */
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
    {   /* 0084c547 SHUFPS XMM5,XMM4,0xdd */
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
    {   /* 0084c54b MULPS XMM5,XMM3 */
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
    {   /* 0084c54e SHUFPS XMM0,XMM4,0x88 */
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
    {   /* 0084c552 MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0084c555 MOVAPS XMM6,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 0084c558 SHUFPS XMM3,XMM1,0x0 */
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
    {   /* 0084c55c MULPS XMM0,XMM3 */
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
    c->r[3] = (c->r[7] + 0x10u);  /* 0084c55f LEA EBX,dword ptr [EDI + 0x10] */
    {   /* 0084c562 SHUFPS XMM6,XMM1,0xaa */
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
    {   /* 0084c566 SHUFPS XMM2,XMM7,0x88 */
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
    {   /* 0084c56a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0084c56b LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0084c56f MULPS XMM2,XMM6 */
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
    {   /* 0084c572 ADDPS XMM0,XMM5 */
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
    {   /* 0084c575 ADDPS XMM0,XMM2 */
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
    {   /* 0084c578 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084c579 MOVAPS xmmword ptr [ESP + 0x28],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x28u) + 0u, s0_);
        wr32((c->r[4] + 0x28u) + 4u, s1_);
        wr32((c->r[4] + 0x28u) + 8u, s2_);
        wr32((c->r[4] + 0x28u) + 12u, s3_);
    }
    {   /* 0084c57e CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x84c581u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84c57eu; recomp_jump(c, 0x84c581u); return;
}
__attribute__((noinline)) void fn_0084c581(X86 *RECOMP_CTX c) {
    {   /* 0084c581 MOVAPS XMM0,xmmword ptr [EBX] */
        uint32_t s0_ = rd32(c->r[3] + 0u);
        uint32_t s1_ = rd32(c->r[3] + 4u);
        uint32_t s2_ = rd32(c->r[3] + 8u);
        uint32_t s3_ = rd32(c->r[3] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c584 MOVAPS XMM2,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0084c588 MOVAPS XMM4,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 0084c58c MOVAPS XMM1,xmmword ptr [EDI + 0x20] */
        uint32_t s0_ = rd32((c->r[7] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0084c590 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0084c593 SHUFPS XMM3,XMM0,0xaa */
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
    {   /* 0084c597 MULPS XMM4,XMM3 */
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
    {   /* 0084c59a MOVAPS XMM3,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0084c59e ADDPS XMM4,XMM2 */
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
    {   /* 0084c5a1 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0084c5a4 SHUFPS XMM2,XMM0,0x55 */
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
    {   /* 0084c5a8 MULPS XMM3,XMM2 */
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
    {   /* 0084c5ab MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0084c5ae SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 0084c5b2 MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c5b5 MULPS XMM0,XMM2 */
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
    {   /* 0084c5b8 MOVAPS XMM2,xmmword ptr [EDI] */
        uint32_t s0_ = rd32(c->r[7] + 0u);
        uint32_t s1_ = rd32(c->r[7] + 4u);
        uint32_t s2_ = rd32(c->r[7] + 8u);
        uint32_t s3_ = rd32(c->r[7] + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0084c5bb ADDPS XMM0,XMM3 */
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
    {   /* 0084c5be ADDPS XMM0,XMM4 */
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
    {   /* 0084c5c1 SUBPS XMM2,XMM0 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0084c5c4 MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c5c7 MULPS XMM0,XMM1 */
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
    {   /* 0084c5ca MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0084c5cd SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 0084c5d1 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0084c5d4 ADDSS XMM1,XMM0 */
    {   /* 0084c5d8 SHUFPS XMM2,XMM0,0xaa */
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
    c->r[0] = (c->r[4] + 0xcu);  /* 0084c5dc LEA EAX,dword ptr [ESP + 0xc] */
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 1));  /* 0084c5e0 ADDSS XMM2,XMM1 */
    wrf32(c->r[0], xmm_f32(c, 2));  /* 0084c5e4 MOVSS dword ptr [EAX],XMM2 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084c5e8 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[7] + 0x2cu), (uint32_t)(c->r[1]));  /* 0084c5ec MOV dword ptr [EDI + 0x2c],ECX */
    {   /* 0084c5ef POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0084c5f0 MOV ESP,EBP */
    {   /* 0084c5f2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084c5f3 RET */
}
__attribute__((noinline)) void fn_0084c600(X86 *RECOMP_CTX c) {
    {   /* 0084c600 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0084c601 MOV EBP,ESP */
    {   /* 0084c603 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084c606 SUB ESP,0xf4 */
        uint32_t a_ = c->r[4], b_ = 0xf4u;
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
    {   /* 0084c60c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0084c60d MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 0084c610 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 0084c611 MOV ESI,dword ptr [EBP + 0x10] */
    {   /* 0084c614 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x5cu), (uint32_t)(0xff7fffffu));  /* 0084c615 MOV dword ptr [ESP + 0x5c],0xff7fffff */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xad12e0u));  /* 0084c61d MOV dword ptr [ESP + 0x18],0xad12e0 */
    c->eip = 0x84c61du; recomp_jump(c, 0x84c625u); return;
}
__attribute__((noinline)) void fn_0084c625(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0084c625 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32(c->r[0]);  /* 0084c629 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0084c62b MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0084c62e MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0084c632 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0084c635 MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0084c639 MOV EDX,dword ptr [EAX + 0xc] */
    c->r[0] = (c->r[4] + 0x20u);  /* 0084c63c LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0084c640 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 0084c641 MOV dword ptr [ESP + 0x2c],ECX */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0084c645 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0084c648 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[4] + 0x68u);  /* 0084c649 LEA EDI,dword ptr [ESP + 0x68] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 0084c64d MOV dword ptr [ESP + 0x34],EDX */
    {   /* 0084c651 CALL 0x84c4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84c656u);
        recomp_call(c, 0x84c4e0u);
    }
    c->eip = 0x84c651u; recomp_jump(c, 0x84c656u); return;
}
__attribute__((noinline)) void fn_0084c656(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x94u)));  /* 0084c656 FLD float ptr [ESP + 0x94] */
    {   /* 0084c65d FCOMP float ptr [ESP + 0x64] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x64u)));
        fdrop(c);
    }
    {   /* 0084c661 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0084c664 FNSTSW AX */
    {   /* 0084c666 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84c669u; recomp_jump(c, 0x84c68cu); return; }  /* 0084c669 JNE 0x84c68c */
    c->eip = 0x84c669u; recomp_jump(c, 0x84c66bu); return;
}
__attribute__((noinline)) void fn_0084c66b(X86 *RECOMP_CTX c) {
    {   /* 0084c66b MOVAPS XMM0,xmmword ptr [ESP + 0x60] */
        uint32_t s0_ = rd32((c->r[4] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c670 MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 0084c675 MOVAPS XMM0,xmmword ptr [ESP + 0x70] */
        uint32_t s0_ = rd32((c->r[4] + 0x70u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x70u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x70u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x70u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c67a MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    {   /* 0084c67f MOVAPS XMM0,xmmword ptr [ESP + 0x80] */
        uint32_t s0_ = rd32((c->r[4] + 0x80u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x80u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x80u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x80u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c687 MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    c->eip = 0x84c687u; recomp_jump(c, 0x84c68cu); return;
}
__attribute__((noinline)) void fn_0084c68c(X86 *RECOMP_CTX c) {
    {   /* 0084c68c MOVAPS XMM0,xmmword ptr [0xa3cf00] */
        uint32_t s0_ = rd32(0xa3cf00u + 0u);
        uint32_t s1_ = rd32(0xa3cf00u + 4u);
        uint32_t s2_ = rd32(0xa3cf00u + 8u);
        uint32_t s3_ = rd32(0xa3cf00u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c693 MOVAPS XMM1,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0084c698 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0084c69c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0084c69d MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0084c6a0 XORPS XMM1,XMM0 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d0_ ^ s0_;
        c->xmm[1][1] = d1_ ^ s1_;
        c->xmm[1][2] = d2_ ^ s2_;
        c->xmm[1][3] = d3_ ^ s3_;
    }
    {   /* 0084c6a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[4] + 0x68u);  /* 0084c6a4 LEA EDI,dword ptr [ESP + 0x68] */
    {   /* 0084c6a8 MOVAPS xmmword ptr [ESP + 0x28],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x28u) + 0u, s0_);
        wr32((c->r[4] + 0x28u) + 4u, s1_);
        wr32((c->r[4] + 0x28u) + 8u, s2_);
        wr32((c->r[4] + 0x28u) + 12u, s3_);
    }
    {   /* 0084c6ad CALL 0x84c4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84c6b2u);
        recomp_call(c, 0x84c4e0u);
    }
    c->eip = 0x84c6adu; recomp_jump(c, 0x84c6b2u); return;
}
__attribute__((noinline)) void fn_0084c6b2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x94u)));  /* 0084c6b2 FLD float ptr [ESP + 0x94] */
    {   /* 0084c6b9 FCOMP float ptr [ESP + 0x64] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x64u)));
        fdrop(c);
    }
    {   /* 0084c6bd ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0084c6c0 FNSTSW AX */
    {   /* 0084c6c2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84c6c5u; recomp_jump(c, 0x84c6e8u); return; }  /* 0084c6c5 JNE 0x84c6e8 */
    c->eip = 0x84c6c5u; recomp_jump(c, 0x84c6c7u); return;
}
__attribute__((noinline)) void fn_0084c6c7(X86 *RECOMP_CTX c) {
    {   /* 0084c6c7 MOVAPS XMM0,xmmword ptr [ESP + 0x60] */
        uint32_t s0_ = rd32((c->r[4] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c6cc MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 0084c6d1 MOVAPS XMM0,xmmword ptr [ESP + 0x70] */
        uint32_t s0_ = rd32((c->r[4] + 0x70u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x70u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x70u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x70u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c6d6 MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    {   /* 0084c6db MOVAPS XMM0,xmmword ptr [ESP + 0x80] */
        uint32_t s0_ = rd32((c->r[4] + 0x80u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x80u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x80u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x80u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c6e3 MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    c->eip = 0x84c6e3u; recomp_jump(c, 0x84c6e8u); return;
}
__attribute__((noinline)) void fn_0084c6e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0084c6e8 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0084c6ec ADD EAX,0x10 */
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
    {   /* 0084c6ef CMP EAX,0xad1310 */
        uint32_t a_ = c->r[0], b_ = 0xad1310u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0084c6f4 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x84c6f8u; recomp_jump(c, 0x84c625u); return; }  /* 0084c6f8 JL 0x84c625 */
    c->eip = 0x84c6f8u; recomp_jump(c, 0x84c6feu); return;
}
__attribute__((noinline)) void fn_0084c6fe(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0084c6fe FLD float ptr [0x9eb4e0] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x40400000u));  /* 0084c704 MOV dword ptr [ESP + 0x18],0x40400000 */
    {   /* 0084c70c MOVSS XMM6,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 6, rdf32((c->r[4] + 0x18u)));
        c->xmm[6][1] = 0u;
        c->xmm[6][2] = 0u;
        c->xmm[6][3] = 0u;
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f000000u));  /* 0084c712 MOV dword ptr [ESP + 0x18],0x3f000000 */
    {   /* 0084c71a MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0084c720 MOVAPS xmmword ptr [ESP + 0xb0],XMM6 */
        uint32_t s0_ = c->xmm[6][0];
        uint32_t s1_ = c->xmm[6][1];
        uint32_t s2_ = c->xmm[6][2];
        uint32_t s3_ = c->xmm[6][3];
        wr32((c->r[4] + 0xb0u) + 0u, s0_);
        wr32((c->r[4] + 0xb0u) + 4u, s1_);
        wr32((c->r[4] + 0xb0u) + 8u, s2_);
        wr32((c->r[4] + 0xb0u) + 12u, s3_);
    }
    {   /* 0084c728 MOVAPS xmmword ptr [ESP + 0xa0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xa0u) + 0u, s0_);
        wr32((c->r[4] + 0xa0u) + 4u, s1_);
        wr32((c->r[4] + 0xa0u) + 8u, s2_);
        wr32((c->r[4] + 0xa0u) + 12u, s3_);
    }
    c->eip = 0x84c730u; recomp_jump(c, 0x84c740u); return;  /* 0084c730 JMP 0x84c740 */
}
__attribute__((noinline)) void fn_0084c732(X86 *RECOMP_CTX c) {
    {   /* 0084c732 MOVAPS XMM6,xmmword ptr [ESP + 0xb0] */
        uint32_t s0_ = rd32((c->r[4] + 0xb0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xb0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xb0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xb0u) + 12u);
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    c->r[3] = c->r[3];  /* 0084c73a LEA EBX,dword ptr [EBX] */
    c->eip = 0x84c73au; recomp_jump(c, 0x84c740u); return;
}
__attribute__((noinline)) void fn_0084c740(X86 *RECOMP_CTX c) {
    {   /* 0084c740 FMUL float ptr [0xa35dc4] */
        double v_ = (double)rdf32(0xa35dc4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0084c746 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 0084c748 FLD float ptr [ESP + 0x50] */
    c->r[2] = 0x1u;  /* 0084c74c MOV EDX,0x1 */
    fset(c, 0, fabs(ST(c, 0)));  /* 0084c751 FABS */
    c->r[7] = 0x2u;  /* 0084c753 MOV EDI,0x2 */
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 0084c758 FLD float ptr [ESP + 0x54] */
    fset(c, 0, fabs(ST(c, 0)));  /* 0084c75c FABS */
    wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));  /* 0084c75e FST float ptr [ESP + 0x18] */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 0084c762 FLD float ptr [ESP + 0x58] */
    fset(c, 0, fabs(ST(c, 0)));  /* 0084c766 FABS */
    {   /* 0084c768 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0084c76c FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0084c76e FNSTSW AX */
    {   /* 0084c770 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x84c773u; recomp_jump(c, 0x84c782u); return; }  /* 0084c773 JP 0x84c782 */
    c->eip = 0x84c773u; recomp_jump(c, 0x84c775u); return;
}
__attribute__((noinline)) void fn_0084c775(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0084c775 FSTP ST0 */
    {   /* 0084c777 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0084c779 FLD float ptr [ESP + 0x18] */
    c->r[1] = 0x1u;  /* 0084c77d MOV ECX,0x1 */
    c->eip = 0x84c77du; recomp_jump(c, 0x84c782u); return;
}
__attribute__((noinline)) void fn_0084c782(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0084c782 FLD float ptr [ESP + 0x1c] */
    {   /* 0084c786 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0084c788 FNSTSW AX */
    fdrop(c);  /* 0084c78a FSTP ST0 */
    {   /* 0084c78c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x84c78fu; recomp_jump(c, 0x84c798u); return; }  /* 0084c78f JP 0x84c798 */
    c->eip = 0x84c78fu; recomp_jump(c, 0x84c791u); return;
}
__attribute__((noinline)) void fn_0084c791(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[1];  /* 0084c791 MOV EDI,ECX */
    c->r[1] = 0x2u;  /* 0084c793 MOV ECX,0x2 */
    c->eip = 0x84c793u; recomp_jump(c, 0x84c798u); return;
}
__attribute__((noinline)) void fn_0084c798(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + c->r[2] * 4u + 0x50u)));  /* 0084c798 FLD float ptr [ESP + EDX*0x4 + 0x50] */
    c->r[0] = rd32((c->r[4] + c->r[7] * 4u + 0x50u));  /* 0084c79c MOV EAX,dword ptr [ESP + EDI*0x4 + 0x50] */
    wr32((c->r[4] + c->r[1] * 4u + 0x20u), (uint32_t)(0x0u));  /* 0084c7a0 MOV dword ptr [ESP + ECX*0x4 + 0x20],0x0 */
    fset(c, 0, -(ST(c, 0)));  /* 0084c7a8 FCHS */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0084c7aa MOV dword ptr [ESP + 0x2c],0x0 */
    wr32((c->r[4] + c->r[2] * 4u + 0x20u), (uint32_t)(c->r[0]));  /* 0084c7b2 MOV dword ptr [ESP + EDX*0x4 + 0x20],EAX */
    {   /* 0084c7b6 FSTP float ptr [ESP + EDI*0x4 + 0x20] */
        wrf32((c->r[4] + c->r[7] * 4u + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0084c7ba MOVAPS XMM2,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0084c7bf MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));  /* 0084c7c2 FST float ptr [ESP + 0x1c] */
    {   /* 0084c7c6 MULPS XMM0,XMM2 */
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
    {   /* 0084c7c9 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0084c7cc SHUFPS XMM1,XMM0,0x55 */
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
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0084c7d0 ADDSS XMM1,XMM0 */
    {   /* 0084c7d4 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0084c7d7 SHUFPS XMM3,XMM0,0xaa */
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
    {   /* 0084c7db MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 1));  /* 0084c7de ADDSS XMM0,XMM1 */
    {   /* 0084c7e2 MOVAPS xmmword ptr [ESP + 0x90],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x90u) + 0u, s0_);
        wr32((c->r[4] + 0x90u) + 4u, s1_);
        wr32((c->r[4] + 0x90u) + 8u, s2_);
        wr32((c->r[4] + 0x90u) + 12u, s3_);
    }
    {   /* 0084c7ea RSQRTSS XMM1,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[1][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0x90u), xmm_f32(c, 1));  /* 0084c7ee MOVSS dword ptr [ESP + 0x90],XMM1 */
    {   /* 0084c7f7 MOVAPS XMM1,xmmword ptr [ESP + 0x90] */
        uint32_t s0_ = rd32((c->r[4] + 0x90u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x90u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x90u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x90u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 0084c7ff MULSS XMM0,XMM1 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 0084c803 MULSS XMM0,XMM1 */
    {   /* 0084c807 MOVAPS XMM3,XMM6 */
        uint32_t s0_ = c->xmm[6][0];
        uint32_t s1_ = c->xmm[6][1];
        uint32_t s2_ = c->xmm[6][2];
        uint32_t s3_ = c->xmm[6][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) - xmm_f32(c, 0));  /* 0084c80a SUBSS XMM3,XMM0 */
    {   /* 0084c80e MOVAPS XMM0,xmmword ptr [ESP + 0xa0] */
        uint32_t s0_ = rd32((c->r[4] + 0xa0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xa0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xa0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xa0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 0084c816 MULSS XMM0,XMM1 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 3));  /* 0084c81a MULSS XMM0,XMM3 */
    {   /* 0084c81e MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0084c821 SHUFPS XMM1,XMM0,0x0 */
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
    {   /* 0084c825 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c828 MULPS XMM0,XMM2 */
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
    {   /* 0084c82b MOVSS XMM2,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 2, rdf32((c->r[4] + 0x1cu)));
        c->xmm[2][1] = 0u;
        c->xmm[2][2] = 0u;
        c->xmm[2][3] = 0u;
    }
    {   /* 0084c831 MOVAPS XMM4,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 0084c834 SHUFPS XMM4,XMM0,0xd2 */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = d2_;
        c->xmm[4][1] = d0_;
        c->xmm[4][2] = s1_;
        c->xmm[4][3] = s3_;
    }
    {   /* 0084c838 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0084c83b SHUFPS XMM5,XMM0,0xc9 */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = d1_;
        c->xmm[5][1] = d2_;
        c->xmm[5][2] = s0_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0084c83f MOVAPS XMM1,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0084c842 SHUFPS XMM1,XMM2,0x0 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d0_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s0_;
    }
    {   /* 0084c846 MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0084c849 MOVAPS XMM1,xmmword ptr [ESP + 0x50] */
        uint32_t s0_ = rd32((c->r[4] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0084c84e MULPS XMM3,XMM0 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0084c851 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c854 SHUFPS XMM0,XMM1,0xd2 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = d2_;
        c->xmm[0][1] = d0_;
        c->xmm[0][2] = s1_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c858 MULPS XMM0,XMM5 */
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
    {   /* 0084c85b MOVAPS XMM5,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0084c85e SHUFPS XMM5,XMM1,0xc9 */
        uint32_t d0_ = c->xmm[5][0];
        uint32_t d1_ = c->xmm[5][1];
        uint32_t d2_ = c->xmm[5][2];
        uint32_t d3_ = c->xmm[5][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[5][0] = d1_;
        c->xmm[5][1] = d2_;
        c->xmm[5][2] = s0_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0084c862 MULPS XMM5,XMM4 */
        float a0_ = sse_float(c->xmm[5][0]);
        float b0_ = sse_float(c->xmm[4][0]);
        float a1_ = sse_float(c->xmm[5][1]);
        float b1_ = sse_float(c->xmm[4][1]);
        float a2_ = sse_float(c->xmm[5][2]);
        float b2_ = sse_float(c->xmm[4][2]);
        float a3_ = sse_float(c->xmm[5][3]);
        float b3_ = sse_float(c->xmm[4][3]);
        c->xmm[5][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[5][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[5][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[5][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0084c865 SUBPS XMM5,XMM0 */
        float a0_ = sse_float(c->xmm[5][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[5][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[5][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[5][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[5][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[5][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[5][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[5][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0084c868 MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c86b SHUFPS XMM0,XMM2,0x0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d0_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s0_;
    }
    {   /* 0084c86f MOVAPS XMM4,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 0084c872 MULPS XMM4,XMM5 */
        float a0_ = sse_float(c->xmm[4][0]);
        float b0_ = sse_float(c->xmm[5][0]);
        float a1_ = sse_float(c->xmm[4][1]);
        float b1_ = sse_float(c->xmm[5][1]);
        float a2_ = sse_float(c->xmm[4][2]);
        float b2_ = sse_float(c->xmm[5][2]);
        float a3_ = sse_float(c->xmm[4][3]);
        float b3_ = sse_float(c->xmm[5][3]);
        c->xmm[4][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[4][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[4][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[4][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0084c875 MOVAPS XMM2,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0084c878 ADDPS XMM2,XMM3 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0084c87b MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c87e MULPS XMM0,XMM2 */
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
    {   /* 0084c881 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0084c884 SHUFPS XMM5,XMM0,0x55 */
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
    xmm_set_f32(c, 5, xmm_f32(c, 5) + xmm_f32(c, 0));  /* 0084c888 ADDSS XMM5,XMM0 */
    {   /* 0084c88c MOVAPS XMM7,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 0084c88f SHUFPS XMM7,XMM0,0xaa */
        uint32_t d0_ = c->xmm[7][0];
        uint32_t d1_ = c->xmm[7][1];
        uint32_t d2_ = c->xmm[7][2];
        uint32_t d3_ = c->xmm[7][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[7][0] = d2_;
        c->xmm[7][1] = d2_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s2_;
    }
    {   /* 0084c893 MOVAPS XMM0,XMM7 */
        uint32_t s0_ = c->xmm[7][0];
        uint32_t s1_ = c->xmm[7][1];
        uint32_t s2_ = c->xmm[7][2];
        uint32_t s3_ = c->xmm[7][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 5));  /* 0084c896 ADDSS XMM0,XMM5 */
    {   /* 0084c89a MOVAPS xmmword ptr [ESP + 0x90],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x90u) + 0u, s0_);
        wr32((c->r[4] + 0x90u) + 4u, s1_);
        wr32((c->r[4] + 0x90u) + 8u, s2_);
        wr32((c->r[4] + 0x90u) + 12u, s3_);
    }
    {   /* 0084c8a2 RSQRTSS XMM5,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[5][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0x90u), xmm_f32(c, 5));  /* 0084c8a6 MOVSS dword ptr [ESP + 0x90],XMM5 */
    {   /* 0084c8af MOVAPS XMM5,xmmword ptr [ESP + 0x90] */
        uint32_t s0_ = rd32((c->r[4] + 0x90u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x90u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x90u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x90u) + 12u);
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 5));  /* 0084c8b7 MULSS XMM0,XMM5 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 5));  /* 0084c8bb MULSS XMM0,XMM5 */
    xmm_set_f32(c, 6, xmm_f32(c, 6) - xmm_f32(c, 0));  /* 0084c8bf SUBSS XMM6,XMM0 */
    {   /* 0084c8c3 MOVAPS XMM0,xmmword ptr [ESP + 0xa0] */
        uint32_t s0_ = rd32((c->r[4] + 0xa0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xa0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xa0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xa0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 5));  /* 0084c8cb MULSS XMM0,XMM5 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 6));  /* 0084c8cf MULSS XMM0,XMM6 */
    {   /* 0084c8d3 SHUFPS XMM0,XMM0,0x0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d0_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s0_;
    }
    {   /* 0084c8d7 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 0084c8da MULPS XMM5,XMM2 */
        float a0_ = sse_float(c->xmm[5][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[5][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[5][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[5][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[5][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[5][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[5][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[5][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0084c8dd MOVAPS xmmword ptr [ESP + 0x20],XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 0084c8e2 MOVAPS xmmword ptr [ESP + 0xd0],XMM5 */
        uint32_t s0_ = c->xmm[5][0];
        uint32_t s1_ = c->xmm[5][1];
        uint32_t s2_ = c->xmm[5][2];
        uint32_t s3_ = c->xmm[5][3];
        wr32((c->r[4] + 0xd0u) + 0u, s0_);
        wr32((c->r[4] + 0xd0u) + 4u, s1_);
        wr32((c->r[4] + 0xd0u) + 8u, s2_);
        wr32((c->r[4] + 0xd0u) + 12u, s3_);
    }
    {   /* 0084c8ea MOVAPS XMM2,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0084c8ed SUBPS XMM2,XMM3 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0084c8f0 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0084c8f3 MULPS XMM3,XMM2 */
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
    c->r[1] = (c->r[4] + 0xd0u);  /* 0084c8f6 LEA ECX,dword ptr [ESP + 0xd0] */
    {   /* 0084c8fd MOVAPS xmmword ptr [ESP + 0xf0],XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        wr32((c->r[4] + 0xf0u) + 0u, s0_);
        wr32((c->r[4] + 0xf0u) + 4u, s1_);
        wr32((c->r[4] + 0xf0u) + 8u, s2_);
        wr32((c->r[4] + 0xf0u) + 12u, s3_);
    }
    {   /* 0084c905 MOVAPS XMM2,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0084c908 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0084c909 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0084c90c MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0084c90f ADDPS XMM2,XMM4 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[4][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[4][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[4][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[4][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 0084c912 SUBPS XMM1,XMM4 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[4][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[4][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[4][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[4][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0084c915 MULPS XMM3,XMM2 */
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
    {   /* 0084c918 MULPS XMM0,XMM1 */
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
    {   /* 0084c91b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[4] + 0x68u);  /* 0084c91c LEA EDI,dword ptr [ESP + 0x68] */
    {   /* 0084c920 MOVAPS xmmword ptr [ESP + 0xe8],XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        wr32((c->r[4] + 0xe8u) + 0u, s0_);
        wr32((c->r[4] + 0xe8u) + 4u, s1_);
        wr32((c->r[4] + 0xe8u) + 8u, s2_);
        wr32((c->r[4] + 0xe8u) + 12u, s3_);
    }
    {   /* 0084c928 MOVAPS xmmword ptr [ESP + 0xc8],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xc8u) + 0u, s0_);
        wr32((c->r[4] + 0xc8u) + 4u, s1_);
        wr32((c->r[4] + 0xc8u) + 8u, s2_);
        wr32((c->r[4] + 0xc8u) + 12u, s3_);
    }
    {   /* 0084c930 CALL 0x84c4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84c935u);
        recomp_call(c, 0x84c4e0u);
    }
    c->eip = 0x84c930u; recomp_jump(c, 0x84c935u); return;
}
__attribute__((noinline)) void fn_0084c935(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x94u)));  /* 0084c935 FLD float ptr [ESP + 0x94] */
    {   /* 0084c93c FCOMP float ptr [ESP + 0x64] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x64u)));
        fdrop(c);
    }
    {   /* 0084c940 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0084c943 FNSTSW AX */
    {   /* 0084c945 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84c948u; recomp_jump(c, 0x84c970u); return; }  /* 0084c948 JE 0x84c970 */
    c->eip = 0x84c948u; recomp_jump(c, 0x84c94au); return;
}
__attribute__((noinline)) void fn_0084c94a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0084c94a MOV ECX,dword ptr [EBP + 0x8] */
    c->r[2] = (c->r[4] + 0xf0u);  /* 0084c94d LEA EDX,dword ptr [ESP + 0xf0] */
    {   /* 0084c954 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084c955 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084c956 CALL 0x84c4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84c95bu);
        recomp_call(c, 0x84c4e0u);
    }
    c->eip = 0x84c956u; recomp_jump(c, 0x84c95bu); return;
}
__attribute__((noinline)) void fn_0084c95b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x94u)));  /* 0084c95b FLD float ptr [ESP + 0x94] */
    {   /* 0084c962 FCOMP float ptr [ESP + 0x64] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x64u)));
        fdrop(c);
    }
    {   /* 0084c966 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0084c969 FNSTSW AX */
    {   /* 0084c96b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84c96eu; recomp_jump(c, 0x84c993u); return; }  /* 0084c96e JNE 0x84c993 */
    c->eip = 0x84c96eu; recomp_jump(c, 0x84c970u); return;
}
__attribute__((noinline)) void fn_0084c970(X86 *RECOMP_CTX c) {
    {   /* 0084c970 MOVAPS XMM0,xmmword ptr [ESP + 0x60] */
        uint32_t s0_ = rd32((c->r[4] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c975 MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 0084c97a MOVAPS XMM0,xmmword ptr [ESP + 0x70] */
        uint32_t s0_ = rd32((c->r[4] + 0x70u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x70u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x70u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x70u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c97f MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    {   /* 0084c984 MOVAPS XMM0,xmmword ptr [ESP + 0x80] */
        uint32_t s0_ = rd32((c->r[4] + 0x80u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x80u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x80u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x80u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0084c98c MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    c->eip = 0x84c991u; recomp_jump(c, 0x84c9e9u); return;  /* 0084c991 JMP 0x84c9e9 */
}
__attribute__((noinline)) void fn_0084c993(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0084c993 MOV ECX,dword ptr [EBP + 0x8] */
    c->r[0] = (c->r[4] + 0xe0u);  /* 0084c996 LEA EAX,dword ptr [ESP + 0xe0] */
    {   /* 0084c99d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084c99e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[4] + 0x68u);  /* 0084c99f LEA EDI,dword ptr [ESP + 0x68] */
    {   /* 0084c9a3 CALL 0x84c4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84c9a8u);
        recomp_call(c, 0x84c4e0u);
    }
    c->eip = 0x84c9a3u; recomp_jump(c, 0x84c9a8u); return;
}
__attribute__((noinline)) void fn_0084c9a8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x94u)));  /* 0084c9a8 FLD float ptr [ESP + 0x94] */
    {   /* 0084c9af FCOMP float ptr [ESP + 0x64] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x64u)));
        fdrop(c);
    }
    {   /* 0084c9b3 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0084c9b6 FNSTSW AX */
    {   /* 0084c9b8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84c9bbu; recomp_jump(c, 0x84c970u); return; }  /* 0084c9bb JE 0x84c970 */
    c->eip = 0x84c9bbu; recomp_jump(c, 0x84c9bdu); return;
}
__attribute__((noinline)) void fn_0084c9bd(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xc0u);  /* 0084c9bd LEA ECX,dword ptr [ESP + 0xc0] */
    {   /* 0084c9c4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0084c9c5 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0084c9c8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084c9c9 CALL 0x84c4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84c9ceu);
        recomp_call(c, 0x84c4e0u);
    }
    c->eip = 0x84c9c9u; recomp_jump(c, 0x84c9ceu); return;
}
__attribute__((noinline)) void fn_0084c9ce(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x94u)));  /* 0084c9ce FLD float ptr [ESP + 0x94] */
    {   /* 0084c9d5 FCOMP float ptr [ESP + 0x64] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x64u)));
        fdrop(c);
    }
    {   /* 0084c9d9 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0084c9dc FNSTSW AX */
    {   /* 0084c9de TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84c9e1u; recomp_jump(c, 0x84c970u); return; }  /* 0084c9e1 JE 0x84c970 */
    c->eip = 0x84c9e1u; recomp_jump(c, 0x84c9e3u); return;
}
__attribute__((noinline)) void fn_0084c9e3(X86 *RECOMP_CTX c) {
    {   /* 0084c9e3 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->eip = 0x84c9e3u; recomp_jump(c, 0x84c9e9u); return;
}
__attribute__((noinline)) void fn_0084c9e9(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0x9ebf1cu));  /* 0084c9e9 FCOM float ptr [0x9ebf1c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0084c9ef FNSTSW AX */
    {   /* 0084c9f1 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84c9f4u; recomp_jump(c, 0x84c732u); return; }  /* 0084c9f4 JE 0x84c732 */
    c->eip = 0x84c9f4u; recomp_jump(c, 0x84c9fau); return;
}
__attribute__((noinline)) void fn_0084c9fa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x14u));  /* 0084c9fa MOV EDX,dword ptr [EBP + 0x14] */
    fdrop(c);  /* 0084c9fd FSTP ST0 */
    {   /* 0084c9ff MOVAPS XMM0,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 0084ca04 FLD float ptr [ESP + 0x5c] */
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 0084ca08 MOV EAX,dword ptr [EBP + 0x18] */
    {   /* 0084ca0b MOVAPS XMM1,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0084ca10 MOVAPS xmmword ptr [EDX],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[2] + 0u, s0_);
        wr32(c->r[2] + 4u, s1_);
        wr32(c->r[2] + 8u, s2_);
        wr32(c->r[2] + 12u, s3_);
    }
    {   /* 0084ca13 MOVAPS xmmword ptr [EAX],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32(c->r[0] + 0u, s0_);
        wr32(c->r[0] + 4u, s1_);
        wr32(c->r[0] + 8u, s2_);
        wr32(c->r[0] + 12u, s3_);
    }
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 0084ca16 MOV EAX,dword ptr [EBP + 0x1c] */
    {   /* 0084ca19 MOVAPS XMM1,xmmword ptr [ESP + 0x50] */
        uint32_t s0_ = rd32((c->r[4] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0084ca1e FSTP float ptr [EAX + 0x20] */
        wrf32((c->r[0] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0084ca21 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0084ca22 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0084ca23 MOVAPS xmmword ptr [EAX],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32(c->r[0] + 0u, s0_);
        wr32(c->r[0] + 4u, s1_);
        wr32(c->r[0] + 8u, s2_);
        wr32(c->r[0] + 12u, s3_);
    }
    {   /* 0084ca26 MOVAPS xmmword ptr [EAX + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x10u) + 0u, s0_);
        wr32((c->r[0] + 0x10u) + 4u, s1_);
        wr32((c->r[0] + 0x10u) + 8u, s2_);
        wr32((c->r[0] + 0x10u) + 12u, s3_);
    }
    wr32((c->r[0] + 0x24u), (uint32_t)(0x3f000000u));  /* 0084ca2a MOV dword ptr [EAX + 0x24],0x3f000000 */
    {   /* 0084ca31 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0084ca32 MOV ESP,EBP */
    {   /* 0084ca34 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ca35 RET */
}
__attribute__((noinline)) void fn_0084ca50(X86 *RECOMP_CTX c) {
    {   /* 0084ca50 SUB ESP,0x114 */
        uint32_t a_ = c->r[4], b_ = 0x114u;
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
    c->r[0] = rd32(0xad3404u);  /* 0084ca56 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x110u), (uint32_t)(c->r[0]));  /* 0084ca5b MOV dword ptr [ESP + 0x110],EAX */
    c->r[0] = rd32((c->r[4] + 0x11cu));  /* 0084ca62 MOV EAX,dword ptr [ESP + 0x11c] */
    c->r[2] = (c->r[4] + 0xcu);  /* 0084ca69 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0084ca6d SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    ;  /* 0084ca6f NOP */
    c->eip = 0x84ca6fu; recomp_jump(c, 0x84ca70u); return;
}
__attribute__((noinline)) void fn_0084ca70(X86 *RECOMP_CTX c) {
L_0084ca70: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0084ca70 MOV CL,byte ptr [EAX] */
    wr8((c->r[2] + c->r[0]), (uint8_t)((uint8_t)c->r[1]));  /* 0084ca72 MOV byte ptr [EDX + EAX*0x1],CL */
    {   /* 0084ca75 INC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084ca76 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0084ca70u); }  /* 0084ca78 JNE 0x84ca70 */
    c->eip = 0x84ca78u; recomp_jump(c, 0x84ca7au); return;
}
__attribute__((noinline)) void fn_0084ca7a(X86 *RECOMP_CTX c) {
    {   /* 0084ca7a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x11cu));  /* 0084ca7b MOV EBX,dword ptr [ESP + 0x11c] */
    {   /* 0084ca82 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ca83 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0084ca84 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0084ca88 PUSH 0x2e */
        uint32_t v_ = 0x2eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ca8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(c->r[3], (uint8_t)((uint8_t)c->r[1]));  /* 0084ca8b MOV byte ptr [EBX],CL */
    {   /* 0084ca8d CALL 0x962650 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ca92u);
        recomp_call(c, 0x962650u);
    }
    c->eip = 0x84ca8du; recomp_jump(c, 0x84ca92u); return;
}
__attribute__((noinline)) void fn_0084ca92(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0084ca92 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0084ca96 PUSH 0x5c */
        uint32_t v_ = 0x5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ca98 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0084ca99 MOV EDI,EAX */
    {   /* 0084ca9b CALL 0x962650 */
        c->r[4] -= 4; wr32(c->r[4], 0x84caa0u);
        recomp_call(c, 0x962650u);
    }
    c->eip = 0x84ca9bu; recomp_jump(c, 0x84caa0u); return;
}
__attribute__((noinline)) void fn_0084caa0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x28u);  /* 0084caa0 LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 0084caa4 PUSH 0x5f */
        uint32_t v_ = 0x5fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084caa6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0084caa7 MOV ESI,EAX */
    {   /* 0084caa9 CALL 0x962650 */
        c->r[4] -= 4; wr32(c->r[4], 0x84caaeu);
        recomp_call(c, 0x962650u);
    }
    c->eip = 0x84caa9u; recomp_jump(c, 0x84caaeu); return;
}
__attribute__((noinline)) void fn_0084caae(X86 *RECOMP_CTX c) {
    {   /* 0084caae ADD ESP,0x18 */
        uint32_t a_ = c->r[4], b_ = 0x18u;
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
    {   /* 0084cab1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84cab3u; recomp_jump(c, 0x84cabfu); return; }  /* 0084cab3 JE 0x84cabf */
    c->eip = 0x84cab3u; recomp_jump(c, 0x84cab5u); return;
}
__attribute__((noinline)) void fn_0084cab5(X86 *RECOMP_CTX c) {
    {   /* 0084cab5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84cab7u; recomp_jump(c, 0x84cabfu); return; }  /* 0084cab7 JE 0x84cabf */
    c->eip = 0x84cab7u; recomp_jump(c, 0x84cab9u); return;
}
__attribute__((noinline)) void fn_0084cab9(X86 *RECOMP_CTX c) {
    {   /* 0084cab9 CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x84cabbu; recomp_jump(c, 0x84cabfu); return; }  /* 0084cabb JAE 0x84cabf */
    c->eip = 0x84cabbu; recomp_jump(c, 0x84cabdu); return;
}
__attribute__((noinline)) void fn_0084cabd(X86 *RECOMP_CTX c) {
    {   /* 0084cabd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x84cabdu; recomp_jump(c, 0x84cabfu); return;
}
__attribute__((noinline)) void fn_0084cabf(X86 *RECOMP_CTX c) {
    {   /* 0084cabf TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84cac1u; recomp_jump(c, 0x84cb42u); return; }  /* 0084cac1 JE 0x84cb42 */
    c->eip = 0x84cac1u; recomp_jump(c, 0x84cac3u); return;
}
__attribute__((noinline)) void fn_0084cac3(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[4] + 0xcu);  /* 0084cac3 LEA ESI,dword ptr [ESP + 0xc] */
    c->r[1] = c->r[7];  /* 0084cac7 MOV ECX,EDI */
    {   /* 0084cac9 SUB ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x84cacbu; recomp_jump(c, 0x84cad0u); return;  /* 0084cacb JMP 0x84cad0 */
}
__attribute__((noinline)) void fn_0084cad0(X86 *RECOMP_CTX c) {
L_0084cad0: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0084cad0 MOV DL,byte ptr [ECX] */
    wr8((c->r[6] + c->r[1]), (uint8_t)((uint8_t)c->r[2]));  /* 0084cad2 MOV byte ptr [ESI + ECX*0x1],DL */
    {   /* 0084cad5 INC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084cad6 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0084cad0u); }  /* 0084cad8 JNE 0x84cad0 */
    c->eip = 0x84cad8u; recomp_jump(c, 0x84cadau); return;
}
__attribute__((noinline)) void fn_0084cada(X86 *RECOMP_CTX c) {
    {   /* 0084cada TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84cadcu; recomp_jump(c, 0x84cae0u); return; }  /* 0084cadc JE 0x84cae0 */
    c->eip = 0x84cadcu; recomp_jump(c, 0x84cadeu); return;
}
__attribute__((noinline)) void fn_0084cade(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 0084cade MOV byte ptr [EAX],DL */
    c->eip = 0x84cadeu; recomp_jump(c, 0x84cae0u); return;
}
__attribute__((noinline)) void fn_0084cae0(X86 *RECOMP_CTX c) {
    wr8(c->r[7], (uint8_t)(0x0u));  /* 0084cae0 MOV byte ptr [EDI],0x0 */
    {   /* 0084cae3 CMP byte ptr [ESP + 0x18],0x5c */
        uint32_t ad_ = (c->r[4] + 0x18u);
        uint32_t a_ = rd8(ad_), b_ = 0x5cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84cae8u; recomp_jump(c, 0x84cb22u); return; }  /* 0084cae8 JE 0x84cb22 */
    c->eip = 0x84cae8u; recomp_jump(c, 0x84caeau); return;
}
__attribute__((noinline)) void fn_0084caea(X86 *RECOMP_CTX c) {
    {   /* 0084caea CMP byte ptr [ESP + 0x19],0x3a */
        uint32_t ad_ = (c->r[4] + 0x19u);
        uint32_t a_ = rd8(ad_), b_ = 0x3au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84caefu; recomp_jump(c, 0x84cb22u); return; }  /* 0084caef JE 0x84cb22 */
    c->eip = 0x84caefu; recomp_jump(c, 0x84caf1u); return;
}
__attribute__((noinline)) void fn_0084caf1(X86 *RECOMP_CTX c) {
    {   /* 0084caf1 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0084caf3 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0084caf7 PUSH 0xa33df0 */
        uint32_t v_ = 0xa33df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cafc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cafd CALL 0x962c4d */
        c->r[4] -= 4; wr32(c->r[4], 0x84cb02u);
        recomp_call(c, 0x962c4du);
    }
    c->eip = 0x84cafdu; recomp_jump(c, 0x84cb02u); return;
}
__attribute__((noinline)) void fn_0084cb02(X86 *RECOMP_CTX c) {
    {   /* 0084cb02 ADD ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    {   /* 0084cb05 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84cb07u; recomp_jump(c, 0x84cb22u); return; }  /* 0084cb07 JE 0x84cb22 */
    c->eip = 0x84cb07u; recomp_jump(c, 0x84cb09u); return;
}
__attribute__((noinline)) void fn_0084cb09(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x12cu));  /* 0084cb09 MOV EDX,dword ptr [ESP + 0x12c] */
    c->r[1] = (c->r[4] + 0xcu);  /* 0084cb10 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0084cb14 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cb15 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0084cb16 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0084cb1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cb1b PUSH 0xa55d9c */
        uint32_t v_ = 0xa55d9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x84cb20u; recomp_jump(c, 0x84cb39u); return;  /* 0084cb20 JMP 0x84cb39 */
}
__attribute__((noinline)) void fn_0084cb22(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x12cu));  /* 0084cb22 MOV EDX,dword ptr [ESP + 0x12c] */
    c->r[1] = (c->r[4] + 0xcu);  /* 0084cb29 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0084cb2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cb2e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0084cb2f LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0084cb33 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cb34 PUSH 0x9eb494 */
        uint32_t v_ = 0x9eb494u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x84cb34u; recomp_jump(c, 0x84cb39u); return;
}
__attribute__((noinline)) void fn_0084cb39(X86 *RECOMP_CTX c) {
    {   /* 0084cb39 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cb3a CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cb3fu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x84cb3au; recomp_jump(c, 0x84cb3fu); return;
}
__attribute__((noinline)) void fn_0084cb3f(X86 *RECOMP_CTX c) {
    {   /* 0084cb3f ADD ESP,0x14 */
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
    c->eip = 0x84cb3fu; recomp_jump(c, 0x84cb42u); return;
}
__attribute__((noinline)) void fn_0084cb42(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x11cu));  /* 0084cb42 MOV ECX,dword ptr [ESP + 0x11c] */
    {   /* 0084cb49 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0084cb4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0084cb4b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0084cb4c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84cb51u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84cb4cu; recomp_jump(c, 0x84cb51u); return;
}
__attribute__((noinline)) void fn_0084cb51(X86 *RECOMP_CTX c) {
    {   /* 0084cb51 ADD ESP,0x114 */
        uint32_t a_ = c->r[4], b_ = 0x114u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cb57 RET */
}
__attribute__((noinline)) void fn_0084cb60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0084cb60 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0084cb64 MOV ECX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] * 4u + 0xb4f24cu), (uint32_t)(c->r[0]));  /* 0084cb68 MOV dword ptr [ECX*0x4 + 0xb4f24c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cb6f RET */
}
__attribute__((noinline)) void fn_0084cb70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0084cb70 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[0] * 4u + 0xb4f24cu));  /* 0084cb74 MOV EAX,dword ptr [EAX*0x4 + 0xb4f24c] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cb7b RET */
}
__attribute__((noinline)) void fn_0084cb80(X86 *RECOMP_CTX c) {
    {   /* 0084cb80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0084cb81 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0084cb85 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084cb87 CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x84cb89u; recomp_jump(c, 0x84cd98u); return; }  /* 0084cb89 JL 0x84cd98 */
    c->eip = 0x84cb89u; recomp_jump(c, 0x84cb8fu); return;
}
__attribute__((noinline)) void fn_0084cb8f(X86 *RECOMP_CTX c) {
    {   /* 0084cb8f CMP ESI,0x1c */
        uint32_t a_ = c->r[6], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x84cb92u; recomp_jump(c, 0x84cd98u); return; }  /* 0084cb92 JGE 0x84cd98 */
    c->eip = 0x84cb92u; recomp_jump(c, 0x84cb98u); return;
}
__attribute__((noinline)) void fn_0084cb98(X86 *RECOMP_CTX c) {
    {   /* 0084cb98 CMP dword ptr [ESI*0x4 + 0xb4f1b0],ECX */
        uint32_t ad_ = (c->r[6] * 4u + 0xb4f1b0u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84cb9fu; recomp_jump(c, 0x84cd8fu); return; }  /* 0084cb9f JNE 0x84cd8f */
    c->eip = 0x84cb9fu; recomp_jump(c, 0x84cba5u); return;
}
__attribute__((noinline)) void fn_0084cba5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0xffffffffu);  /* 0084cba5 LEA EAX,dword ptr [ESI + -0x1] */
    {   /* 0084cba8 CMP EAX,0x1a */
        uint32_t a_ = c->r[0], b_ = 0x1au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x84cbabu; recomp_jump(c, 0x84cd8fu); return; }  /* 0084cbab JA 0x84cd8f */
    c->eip = 0x84cbabu; recomp_jump(c, 0x84cbb1u); return;
}
__attribute__((noinline)) void fn_0084cbb1(X86 *RECOMP_CTX c) {
    {   /* 0084cbb1 JMP dword ptr [EAX*0x4 + 0x84cd9c] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x84cd9cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0084cbb8(X86 *RECOMP_CTX c) {
    {   /* 0084cbb8 CALL 0x874190 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cbbdu);
        recomp_call(c, 0x874190u);
    }
    c->eip = 0x84cbb8u; recomp_jump(c, 0x84cbbdu); return;
}
__attribute__((noinline)) void fn_0084cbbd(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cbbd MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cbc4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cbc5 RET */
}
__attribute__((noinline)) void fn_0084cbc6(X86 *RECOMP_CTX c) {
    {   /* 0084cbc6 CALL 0x88f6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cbcbu);
        recomp_call(c, 0x88f6b0u);
    }
    c->eip = 0x84cbc6u; recomp_jump(c, 0x84cbcbu); return;
}
__attribute__((noinline)) void fn_0084cbcb(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cbcb MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cbd2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cbd3 RET */
}
__attribute__((noinline)) void fn_0084cbd4(X86 *RECOMP_CTX c) {
    {   /* 0084cbd4 CALL 0x8b01f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cbd9u);
        recomp_call(c, 0x8b01f0u);
    }
    c->eip = 0x84cbd4u; recomp_jump(c, 0x84cbd9u); return;
}
__attribute__((noinline)) void fn_0084cbd9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cbd9 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cbe0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cbe1 RET */
}
__attribute__((noinline)) void fn_0084cbe2(X86 *RECOMP_CTX c) {
    {   /* 0084cbe2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cbe4 CALL 0x84cb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cbe9u);
        recomp_call(c, 0x84cb80u);
    }
    c->eip = 0x84cbe4u; recomp_jump(c, 0x84cbe9u); return;
}
__attribute__((noinline)) void fn_0084cbe9(X86 *RECOMP_CTX c) {
    {   /* 0084cbe9 ADD ESP,0x4 */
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
    {   /* 0084cbec CALL 0x8aeaa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cbf1u);
        recomp_call(c, 0x8aeaa0u);
    }
    c->eip = 0x84cbecu; recomp_jump(c, 0x84cbf1u); return;
}
__attribute__((noinline)) void fn_0084cbf1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cbf1 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cbf8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cbf9 RET */
}
__attribute__((noinline)) void fn_0084cbfa(X86 *RECOMP_CTX c) {
    {   /* 0084cbfa CALL 0x8accf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cbffu);
        recomp_call(c, 0x8accf0u);
    }
    c->eip = 0x84cbfau; recomp_jump(c, 0x84cbffu); return;
}
__attribute__((noinline)) void fn_0084cbff(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cbff MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cc06 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cc07 RET */
}
__attribute__((noinline)) void fn_0084cc08(X86 *RECOMP_CTX c) {
    {   /* 0084cc08 CALL 0x895510 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cc0du);
        recomp_call(c, 0x895510u);
    }
    c->eip = 0x84cc08u; recomp_jump(c, 0x84cc0du); return;
}
__attribute__((noinline)) void fn_0084cc0d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cc0d MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cc14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cc15 RET */
}
__attribute__((noinline)) void fn_0084cc16(X86 *RECOMP_CTX c) {
    {   /* 0084cc16 CMP dword ptr [0xb4f240],0x2 */
        uint32_t ad_ = 0xb4f240u;
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x84cc1du; recomp_jump(c, 0x84cc2du); return; }  /* 0084cc1d JL 0x84cc2d */
    c->eip = 0x84cc1du; recomp_jump(c, 0x84cc1fu); return;
}
__attribute__((noinline)) void fn_0084cc1f(X86 *RECOMP_CTX c) {
    {   /* 0084cc1f CALL 0x890cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cc24u);
        recomp_call(c, 0x890cb0u);
    }
    c->eip = 0x84cc1fu; recomp_jump(c, 0x84cc24u); return;
}
__attribute__((noinline)) void fn_0084cc24(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cc24 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cc2b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cc2c RET */
}
__attribute__((noinline)) void fn_0084cc2d(X86 *RECOMP_CTX c) {
    {   /* 0084cc2d CALL 0x85fc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cc32u);
        recomp_call(c, 0x85fc60u);
    }
    c->eip = 0x84cc2du; recomp_jump(c, 0x84cc32u); return;
}
__attribute__((noinline)) void fn_0084cc32(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cc32 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cc39 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cc3a RET */
}
__attribute__((noinline)) void fn_0084cc3b(X86 *RECOMP_CTX c) {
    {   /* 0084cc3b CMP byte ptr [0xb4f365],CL */
        uint32_t ad_ = 0xb4f365u;
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84cc41u; recomp_jump(c, 0x84cd78u); return; }  /* 0084cc41 JE 0x84cd78 */
    c->eip = 0x84cc41u; recomp_jump(c, 0x84cc47u); return;
}
__attribute__((noinline)) void fn_0084cc47(X86 *RECOMP_CTX c) {
    {   /* 0084cc47 CALL 0x870560 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cc4cu);
        recomp_call(c, 0x870560u);
    }
    c->eip = 0x84cc47u; recomp_jump(c, 0x84cc4cu); return;
}
__attribute__((noinline)) void fn_0084cc4c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cc4c MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cc53 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cc54 RET */
}
__attribute__((noinline)) void fn_0084cc55(X86 *RECOMP_CTX c) {
    {   /* 0084cc55 CALL 0x8abb60 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cc5au);
        recomp_call(c, 0x8abb60u);
    }
    c->eip = 0x84cc55u; recomp_jump(c, 0x84cc5au); return;
}
__attribute__((noinline)) void fn_0084cc5a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cc5a MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cc61 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cc62 RET */
}
__attribute__((noinline)) void fn_0084cc63(X86 *RECOMP_CTX c) {
    {   /* 0084cc63 CALL 0x855c60 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cc68u);
        recomp_call(c, 0x855c60u);
    }
    c->eip = 0x84cc63u; recomp_jump(c, 0x84cc68u); return;
}
__attribute__((noinline)) void fn_0084cc68(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cc68 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cc6f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cc70 RET */
}
__attribute__((noinline)) void fn_0084cc71(X86 *RECOMP_CTX c) {
    {   /* 0084cc71 CMP dword ptr [0xb4f240],0x2 */
        uint32_t ad_ = 0xb4f240u;
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x84cc78u; recomp_jump(c, 0x84cd78u); return; }  /* 0084cc78 JL 0x84cd78 */
    c->eip = 0x84cc78u; recomp_jump(c, 0x84cc7eu); return;
}
__attribute__((noinline)) void fn_0084cc7e(X86 *RECOMP_CTX c) {
    {   /* 0084cc7e CALL 0x892650 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cc83u);
        recomp_call(c, 0x892650u);
    }
    c->eip = 0x84cc7eu; recomp_jump(c, 0x84cc83u); return;
}
__attribute__((noinline)) void fn_0084cc83(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cc83 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cc8a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cc8b RET */
}
__attribute__((noinline)) void fn_0084cc8c(X86 *RECOMP_CTX c) {
    {   /* 0084cc8c CALL 0x8aaa30 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cc91u);
        recomp_call(c, 0x8aaa30u);
    }
    c->eip = 0x84cc8cu; recomp_jump(c, 0x84cc91u); return;
}
__attribute__((noinline)) void fn_0084cc91(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cc91 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cc98 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cc99 RET */
}
__attribute__((noinline)) void fn_0084cc9a(X86 *RECOMP_CTX c) {
    {   /* 0084cc9a CALL 0x8a8130 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cc9fu);
        recomp_call(c, 0x8a8130u);
    }
    c->eip = 0x84cc9au; recomp_jump(c, 0x84cc9fu); return;
}
__attribute__((noinline)) void fn_0084cc9f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cc9f MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cca6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cca7 RET */
}
__attribute__((noinline)) void fn_0084cca8(X86 *RECOMP_CTX c) {
    {   /* 0084cca8 CALL 0x8a6200 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ccadu);
        recomp_call(c, 0x8a6200u);
    }
    c->eip = 0x84cca8u; recomp_jump(c, 0x84ccadu); return;
}
__attribute__((noinline)) void fn_0084ccad(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084ccad MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084ccb4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ccb5 RET */
}
__attribute__((noinline)) void fn_0084ccb6(X86 *RECOMP_CTX c) {
    {   /* 0084ccb6 CALL 0x8a3200 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ccbbu);
        recomp_call(c, 0x8a3200u);
    }
    c->eip = 0x84ccb6u; recomp_jump(c, 0x84ccbbu); return;
}
__attribute__((noinline)) void fn_0084ccbb(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084ccbb MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084ccc2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ccc3 RET */
}
__attribute__((noinline)) void fn_0084ccc4(X86 *RECOMP_CTX c) {
    {   /* 0084ccc4 CALL 0x885d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ccc9u);
        recomp_call(c, 0x885d20u);
    }
    c->eip = 0x84ccc4u; recomp_jump(c, 0x84ccc9u); return;
}
__attribute__((noinline)) void fn_0084ccc9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084ccc9 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084ccd0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ccd1 RET */
}
__attribute__((noinline)) void fn_0084ccd2(X86 *RECOMP_CTX c) {
    {   /* 0084ccd2 CALL 0x8998e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ccd7u);
        recomp_call(c, 0x8998e0u);
    }
    c->eip = 0x84ccd2u; recomp_jump(c, 0x84ccd7u); return;
}
__attribute__((noinline)) void fn_0084ccd7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084ccd7 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084ccde POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ccdf RET */
}
__attribute__((noinline)) void fn_0084cce0(X86 *RECOMP_CTX c) {
    {   /* 0084cce0 CALL 0x882b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cce5u);
        recomp_call(c, 0x882b60u);
    }
    c->eip = 0x84cce0u; recomp_jump(c, 0x84cce5u); return;
}
__attribute__((noinline)) void fn_0084cce5(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cce5 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084ccec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cced RET */
}
__attribute__((noinline)) void fn_0084ccee(X86 *RECOMP_CTX c) {
    {   /* 0084ccee CALL 0x8871e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ccf3u);
        recomp_call(c, 0x8871e0u);
    }
    c->eip = 0x84cceeu; recomp_jump(c, 0x84ccf3u); return;
}
__attribute__((noinline)) void fn_0084ccf3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084ccf3 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084ccfa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ccfb RET */
}
__attribute__((noinline)) void fn_0084ccfc(X86 *RECOMP_CTX c) {
    {   /* 0084ccfc CMP dword ptr [0xb4f240],0x2 */
        uint32_t ad_ = 0xb4f240u;
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x84cd03u; recomp_jump(c, 0x84cd78u); return; }  /* 0084cd03 JL 0x84cd78 */
    c->eip = 0x84cd03u; recomp_jump(c, 0x84cd05u); return;
}
__attribute__((noinline)) void fn_0084cd05(X86 *RECOMP_CTX c) {
    {   /* 0084cd05 CALL 0x8a1bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cd0au);
        recomp_call(c, 0x8a1bc0u);
    }
    c->eip = 0x84cd05u; recomp_jump(c, 0x84cd0au); return;
}
__attribute__((noinline)) void fn_0084cd0a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cd0a MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cd11 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cd12 RET */
}
__attribute__((noinline)) void fn_0084cd13(X86 *RECOMP_CTX c) {
    {   /* 0084cd13 CALL 0x889180 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cd18u);
        recomp_call(c, 0x889180u);
    }
    c->eip = 0x84cd13u; recomp_jump(c, 0x84cd18u); return;
}
__attribute__((noinline)) void fn_0084cd18(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cd18 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cd1f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cd20 RET */
}
__attribute__((noinline)) void fn_0084cd21(X86 *RECOMP_CTX c) {
    {   /* 0084cd21 CALL 0x897050 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cd26u);
        recomp_call(c, 0x897050u);
    }
    c->eip = 0x84cd21u; recomp_jump(c, 0x84cd26u); return;
}
__attribute__((noinline)) void fn_0084cd26(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cd26 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cd2d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cd2e RET */
}
__attribute__((noinline)) void fn_0084cd2f(X86 *RECOMP_CTX c) {
    {   /* 0084cd2f CALL 0x8a0c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cd34u);
        recomp_call(c, 0x8a0c80u);
    }
    c->eip = 0x84cd2fu; recomp_jump(c, 0x84cd34u); return;
}
__attribute__((noinline)) void fn_0084cd34(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cd34 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cd3b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cd3c RET */
}
__attribute__((noinline)) void fn_0084cd3d(X86 *RECOMP_CTX c) {
    {   /* 0084cd3d CMP dword ptr [0xb4f240],0x2 */
        uint32_t ad_ = 0xb4f240u;
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x84cd44u; recomp_jump(c, 0x84cd78u); return; }  /* 0084cd44 JL 0x84cd78 */
    c->eip = 0x84cd44u; recomp_jump(c, 0x84cd46u); return;
}
__attribute__((noinline)) void fn_0084cd46(X86 *RECOMP_CTX c) {
    {   /* 0084cd46 CALL 0x85e7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cd4bu);
        recomp_call(c, 0x85e7c0u);
    }
    c->eip = 0x84cd46u; recomp_jump(c, 0x84cd4bu); return;
}
__attribute__((noinline)) void fn_0084cd4b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cd4b MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cd52 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cd53 RET */
}
__attribute__((noinline)) void fn_0084cd54(X86 *RECOMP_CTX c) {
    {   /* 0084cd54 CALL 0x860c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cd59u);
        recomp_call(c, 0x860c20u);
    }
    c->eip = 0x84cd54u; recomp_jump(c, 0x84cd59u); return;
}
__attribute__((noinline)) void fn_0084cd59(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cd59 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cd60 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cd61 RET */
}
__attribute__((noinline)) void fn_0084cd62(X86 *RECOMP_CTX c) {
    {   /* 0084cd62 CMP byte ptr [0xb4f1ac],CL */
        uint32_t ad_ = 0xb4f1acu;
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84cd68u; recomp_jump(c, 0x84cd78u); return; }  /* 0084cd68 JE 0x84cd78 */
    c->eip = 0x84cd68u; recomp_jump(c, 0x84cd6au); return;
}
__attribute__((noinline)) void fn_0084cd6a(X86 *RECOMP_CTX c) {
    {   /* 0084cd6a CALL 0x89bfe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cd6fu);
        recomp_call(c, 0x89bfe0u);
    }
    c->eip = 0x84cd6au; recomp_jump(c, 0x84cd6fu); return;
}
__attribute__((noinline)) void fn_0084cd6f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cd6f MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    {   /* 0084cd76 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cd77 RET */
}
__attribute__((noinline)) void fn_0084cd78(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[1]));  /* 0084cd78 MOV dword ptr [ESI*0x4 + 0xb4f1b0],ECX */
    c->r[0] = c->r[1];  /* 0084cd7f MOV EAX,ECX */
    {   /* 0084cd81 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cd82 RET */
}
__attribute__((noinline)) void fn_0084cd83(X86 *RECOMP_CTX c) {
    {   /* 0084cd83 CALL 0x892ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cd88u);
        recomp_call(c, 0x892ea0u);
    }
    c->eip = 0x84cd83u; recomp_jump(c, 0x84cd88u); return;
}
__attribute__((noinline)) void fn_0084cd88(X86 *RECOMP_CTX c) {
    wr32((c->r[6] * 4u + 0xb4f1b0u), (uint32_t)(c->r[0]));  /* 0084cd88 MOV dword ptr [ESI*0x4 + 0xb4f1b0],EAX */
    c->eip = 0x84cd88u; recomp_jump(c, 0x84cd8fu); return;
}
__attribute__((noinline)) void fn_0084cd8f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] * 4u + 0xb4f1b0u));  /* 0084cd8f MOV EAX,dword ptr [ESI*0x4 + 0xb4f1b0] */
    {   /* 0084cd96 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cd97 RET */
}
__attribute__((noinline)) void fn_0084cd98(X86 *RECOMP_CTX c) {
    {   /* 0084cd98 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084cd9a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cd9b RET */
}
__attribute__((noinline)) void fn_0084ce10(X86 *RECOMP_CTX c) {
    {   /* 0084ce10 SUB ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ce13 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0084ce17 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0084ce1a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ce1b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[1]);  /* 0084ce1c MOV EDI,dword ptr [ECX] */
    {   /* 0084ce1e SUB EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0084ce20 CDQ */
    {   /* 0084ce21 SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 0084ce23 MOV EDX,dword ptr [ECX + 0xc] */
    c->r[6] = c->r[0];  /* 0084ce26 MOV ESI,EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0084ce28 MOV EAX,dword ptr [ECX + 0x4] */
    c->r[6] = sar32_f(c, c->r[6], 0x1u);  /* 0084ce2b SAR ESI,0x1 */
    {   /* 0084ce2d ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084ce2f SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0084ce31 MOV dword ptr [ESP + 0x14],EDI */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0084ce35 CDQ */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0084ce36 FILD dword ptr [ESP + 0x14] */
    {   /* 0084ce3a SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 0084ce3c SAR EAX,0x1 */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0084ce3e MOV dword ptr [ESP + 0x8],ESI */
    {   /* 0084ce42 FSTP float ptr [0xb4f3e4] */
        wrf32(0xb4f3e4u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 0084ce48 MOV ECX,dword ptr [ECX + 0xc] */
    {   /* 0084ce4b ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0084ce4d MOV dword ptr [ESP + 0x14],ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0084ce51 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0084ce55 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0084ce56 FILD dword ptr [ESP + 0x10] */
    {   /* 0084ce5a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0084ce5b FSTP float ptr [0xb4f3e8] */
        wrf32(0xb4f3e8u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(c->r[4]));  /* 0084ce61 FILD dword ptr [ESP] */
    {   /* 0084ce64 FSTP float ptr [0xb4f3ec] */
        wrf32(0xb4f3ecu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x4u)));  /* 0084ce6a FILD dword ptr [ESP + 0x4] */
    {   /* 0084ce6e FSTP float ptr [0xb4f3f0] */
        wrf32(0xb4f3f0u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0084ce74 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ce77 RET */
}
__attribute__((noinline)) void fn_0084ce80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f240u);  /* 0084ce80 MOV EAX,dword ptr [0xb4f240] */
    {   /* 0084ce85 DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x6u;  /* 0084ce86 MOV ECX,0x6 */
    {   /* 0084ce8b CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x84ce8du; recomp_jump(c, 0x84cea8u); return; }  /* 0084ce8d JA 0x84cea8 */
    c->eip = 0x84ce8du; recomp_jump(c, 0x84ce8fu); return;
}
__attribute__((noinline)) void fn_0084ce8f(X86 *RECOMP_CTX c) {
    {   /* 0084ce8f JMP dword ptr [EAX*0x4 + 0x84ceb4] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x84ceb4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0084cea8(X86 *RECOMP_CTX c) {
    wr32(0xb4f16cu, (uint32_t)(0x2u));  /* 0084cea8 MOV dword ptr [0xb4f16c],0x2 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ceb2 RET */
}
__attribute__((noinline)) void fn_0084ced0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0084ced0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0084ced4 CMP AH,0x2 */
        uint32_t a_ = (uint8_t)(c->r[0] >> 8), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0084ced7 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0084cedb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_cf) { c->eip = 0x84cedcu; recomp_jump(c, 0x84cf65u); return; }  /* 0084cedc JB 0x84cf65 */
    c->eip = 0x84cedcu; recomp_jump(c, 0x84cee2u); return;
}
__attribute__((noinline)) void fn_0084cee2(X86 *RECOMP_CTX c) {
    {   /* 0084cee2 CMP CH,0x2 */
        uint32_t a_ = (uint8_t)(c->r[1] >> 8), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x84cee5u; recomp_jump(c, 0x84cf65u); return; }  /* 0084cee5 JB 0x84cf65 */
    c->eip = 0x84cee5u; recomp_jump(c, 0x84cee7u); return;
}
__attribute__((noinline)) void fn_0084cee7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0084cee7 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0084ceeb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = 0x2u;  /* 0084ceed MOV EDX,0x2 */
    wr32(0xb4f240u, (uint32_t)(c->r[2]));  /* 0084cef2 MOV dword ptr [0xb4f240],EDX */
    wr32(0xb4f234u, (uint32_t)(0x2fu));  /* 0084cef8 MOV dword ptr [0xb4f234],0x2f */
    if (c->eflags_zf) { c->eip = 0x84cf02u; recomp_jump(c, 0x84cfcdu); return; }  /* 0084cf02 JE 0x84cfcd */
    c->eip = 0x84cf02u; recomp_jump(c, 0x84cf08u); return;
}
__attribute__((noinline)) void fn_0084cf08(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0084cf08 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 0084cf0c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84cf0eu; recomp_jump(c, 0x84cfcdu); return; }  /* 0084cf0e JE 0x84cfcd */
    c->eip = 0x84cf0eu; recomp_jump(c, 0x84cf14u); return;
}
__attribute__((noinline)) void fn_0084cf14(X86 *RECOMP_CTX c) {
    {   /* 0084cf14 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cf16 PUSH 0x9fa004 */
        uint32_t v_ = 0x9fa004u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cf1b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cf1c CALL 0x962c4d */
        c->r[4] -= 4; wr32(c->r[4], 0x84cf21u);
        recomp_call(c, 0x962c4du);
    }
    c->eip = 0x84cf1cu; recomp_jump(c, 0x84cf21u); return;
}
__attribute__((noinline)) void fn_0084cf21(X86 *RECOMP_CTX c) {
    {   /* 0084cf21 ADD ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    {   /* 0084cf24 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84cf26u; recomp_jump(c, 0x84cfeeu); return; }  /* 0084cf26 JNE 0x84cfee */
    c->eip = 0x84cf26u; recomp_jump(c, 0x84cf2cu); return;
}
__attribute__((noinline)) void fn_0084cf2c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0084cf2c MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0084cf30 CMP EAX,0x60 */
        uint32_t a_ = c->r[0], b_ = 0x60u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(0xb4f240u);  /* 0084cf33 MOV EDX,dword ptr [0xb4f240] */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x84cf39u; recomp_jump(c, 0x84cf9du); return; }  /* 0084cf39 JLE 0x84cf9d */
    c->eip = 0x84cf39u; recomp_jump(c, 0x84cf3bu); return;
}
__attribute__((noinline)) void fn_0084cf3b(X86 *RECOMP_CTX c) {
    {   /* 0084cf3b CMP EDX,0x2 */
        uint32_t a_ = c->r[2], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84cf3eu; recomp_jump(c, 0x84cf4bu); return; }  /* 0084cf3e JNE 0x84cf4b */
    c->eip = 0x84cf3eu; recomp_jump(c, 0x84cf40u); return;
}
__attribute__((noinline)) void fn_0084cf40(X86 *RECOMP_CTX c) {
    c->r[2] = 0x6u;  /* 0084cf40 MOV EDX,0x6 */
    wr32(0xb4f240u, (uint32_t)(c->r[2]));  /* 0084cf45 MOV dword ptr [0xb4f240],EDX */
    c->eip = 0x84cf45u; recomp_jump(c, 0x84cf4bu); return;
}
__attribute__((noinline)) void fn_0084cf4b(X86 *RECOMP_CTX c) {
    {   /* 0084cf4b CMP EAX,0xff */
        uint32_t a_ = c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb4f05cu, (uint32_t)(0x6u));  /* 0084cf50 MOV dword ptr [0xb4f05c],0x6 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x84cf5au; recomp_jump(c, 0x84cfb7u); return; }  /* 0084cf5a JLE 0x84cfb7 */
    c->eip = 0x84cf5au; recomp_jump(c, 0x84cf5cu); return;
}
__attribute__((noinline)) void fn_0084cf5c(X86 *RECOMP_CTX c) {
    wr8(0xb4f1acu, (uint8_t)(0x1u));  /* 0084cf5c MOV byte ptr [0xb4f1ac],0x1 */
    c->eip = 0x84cf63u; recomp_jump(c, 0x84cfb7u); return;  /* 0084cf63 JMP 0x84cfb7 */
}
__attribute__((noinline)) void fn_0084cf65(X86 *RECOMP_CTX c) {
    {   /* 0084cf65 CMP AH,0x1 */
        uint32_t a_ = (uint8_t)(c->r[0] >> 8), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x84cf68u; recomp_jump(c, 0x84cf8du); return; }  /* 0084cf68 JB 0x84cf8d */
    c->eip = 0x84cf68u; recomp_jump(c, 0x84cf6au); return;
}
__attribute__((noinline)) void fn_0084cf6a(X86 *RECOMP_CTX c) {
    {   /* 0084cf6a CMP CH,0x1 */
        uint32_t a_ = (uint8_t)(c->r[1] >> 8), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x84cf6du; recomp_jump(c, 0x84cf8du); return; }  /* 0084cf6d JB 0x84cf8d */
    c->eip = 0x84cf6du; recomp_jump(c, 0x84cf6fu); return;
}
__attribute__((noinline)) void fn_0084cf6f(X86 *RECOMP_CTX c) {
    c->r[2] = 0x1u;  /* 0084cf6f MOV EDX,0x1 */
    wr32(0xb4f240u, (uint32_t)(c->r[2]));  /* 0084cf74 MOV dword ptr [0xb4f240],EDX */
    wr8(0xb4f365u, (uint8_t)(0x0u));  /* 0084cf7a MOV byte ptr [0xb4f365],0x0 */
    wr32(0xb4f234u, (uint32_t)(0xfu));  /* 0084cf81 MOV dword ptr [0xb4f234],0xf */
    c->eip = 0x84cf8bu; recomp_jump(c, 0x84cfc6u); return;  /* 0084cf8b JMP 0x84cfc6 */
}
__attribute__((noinline)) void fn_0084cf8d(X86 *RECOMP_CTX c) {
    {   /* 0084cf8d XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb4f240u, (uint32_t)(c->r[2]));  /* 0084cf8f MOV dword ptr [0xb4f240],EDX */
    wr8(0xb4f365u, (uint8_t)((uint8_t)c->r[2]));  /* 0084cf95 MOV byte ptr [0xb4f365],DL */
    c->eip = 0x84cf9bu; recomp_jump(c, 0x84cfc6u); return;  /* 0084cf9b JMP 0x84cfc6 */
}
__attribute__((noinline)) void fn_0084cf9d(X86 *RECOMP_CTX c) {
    {   /* 0084cf9d CMP EDX,0x2 */
        uint32_t a_ = c->r[2], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84cfa0u; recomp_jump(c, 0x84cfadu); return; }  /* 0084cfa0 JNE 0x84cfad */
    c->eip = 0x84cfa0u; recomp_jump(c, 0x84cfa2u); return;
}
__attribute__((noinline)) void fn_0084cfa2(X86 *RECOMP_CTX c) {
    c->r[2] = 0x4u;  /* 0084cfa2 MOV EDX,0x4 */
    wr32(0xb4f240u, (uint32_t)(c->r[2]));  /* 0084cfa7 MOV dword ptr [0xb4f240],EDX */
    c->eip = 0x84cfa7u; recomp_jump(c, 0x84cfadu); return;
}
__attribute__((noinline)) void fn_0084cfad(X86 *RECOMP_CTX c) {
    wr32(0xb4f05cu, (uint32_t)(0x6u));  /* 0084cfad MOV dword ptr [0xb4f05c],0x6 */
    c->eip = 0x84cfadu; recomp_jump(c, 0x84cfb7u); return;
}
__attribute__((noinline)) void fn_0084cfb7(X86 *RECOMP_CTX c) {
    wr32(0xad216cu, (uint32_t)(0x15u));  /* 0084cfb7 MOV dword ptr [0xad216c],0x15 */
    c->eip = 0x84cfb7u; recomp_jump(c, 0x84cfc1u); return;
}
__attribute__((noinline)) void fn_0084cfc1(X86 *RECOMP_CTX c) {
    {   /* 0084cfc1 CMP EDX,0x2 */
        uint32_t a_ = c->r[2], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x84cfc4u; recomp_jump(c, 0x84cfcdu); return; }  /* 0084cfc4 JGE 0x84cfcd */
    c->eip = 0x84cfc4u; recomp_jump(c, 0x84cfc6u); return;
}
__attribute__((noinline)) void fn_0084cfc6(X86 *RECOMP_CTX c) {
    {   /* 0084cfc6 AND dword ptr [0xb4f234],0xffffffef */
        uint32_t ad_ = 0xb4f234u;
        uint32_t r_ = (rd32(ad_) & 0xffffffefu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x84cfc6u; recomp_jump(c, 0x84cfcdu); return;
}
__attribute__((noinline)) void fn_0084cfcd(X86 *RECOMP_CTX c) {
    {   /* 0084cfcd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cfce CALL 0x84ce80 */
        c->r[4] -= 4; wr32(c->r[4], 0x84cfd3u);
        recomp_call(c, 0x84ce80u);
    }
    c->eip = 0x84cfceu; recomp_jump(c, 0x84cfd3u); return;
}
__attribute__((noinline)) void fn_0084cfd3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0084cfd3 MOV AL,byte ptr [ESP + 0x14] */
    {   /* 0084cfd7 ADD ESP,0x4 */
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
    {   /* 0084cfda TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084cfdc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x84cfddu; recomp_jump(c, 0x84cfedu); return; }  /* 0084cfdd JE 0x84cfed */
    c->eip = 0x84cfddu; recomp_jump(c, 0x84cfdfu); return;
}
__attribute__((noinline)) void fn_0084cfdf(X86 *RECOMP_CTX c) {
    {   /* 0084cfdf TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84cfe1u; recomp_jump(c, 0x84cfedu); return; }  /* 0084cfe1 JE 0x84cfed */
    c->eip = 0x84cfe1u; recomp_jump(c, 0x84cfe3u); return;
}
__attribute__((noinline)) void fn_0084cfe3(X86 *RECOMP_CTX c) {
    wr32(0xb4f240u, (uint32_t)(0x1u));  /* 0084cfe3 MOV dword ptr [0xb4f240],0x1 */
    c->eip = 0x84cfe3u; recomp_jump(c, 0x84cfedu); return;
}
__attribute__((noinline)) void fn_0084cfed(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cfed RET */
}
__attribute__((noinline)) void fn_0084cfee(X86 *RECOMP_CTX c) {
    {   /* 0084cfee PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cff0 PUSH 0x9f9fdc */
        uint32_t v_ = 0x9f9fdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cff5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084cff6 CALL 0x962c4d */
        c->r[4] -= 4; wr32(c->r[4], 0x84cffbu);
        recomp_call(c, 0x962c4du);
    }
    c->eip = 0x84cff6u; recomp_jump(c, 0x84cffbu); return;
}
__attribute__((noinline)) void fn_0084cffb(X86 *RECOMP_CTX c) {
    {   /* 0084cffb ADD ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    {   /* 0084cffe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84d000u; recomp_jump(c, 0x84d05au); return; }  /* 0084d000 JNE 0x84d05a */
    c->eip = 0x84d000u; recomp_jump(c, 0x84d002u); return;
}
__attribute__((noinline)) void fn_0084d002(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0084d002 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0084d006 CMP EAX,0x60 */
        uint32_t a_ = c->r[0], b_ = 0x60u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(0xb4f240u);  /* 0084d009 MOV EDX,dword ptr [0xb4f240] */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x84d00fu; recomp_jump(c, 0x84d03bu); return; }  /* 0084d00f JLE 0x84d03b */
    c->eip = 0x84d00fu; recomp_jump(c, 0x84d011u); return;
}
__attribute__((noinline)) void fn_0084d011(X86 *RECOMP_CTX c) {
    {   /* 0084d011 CMP EDX,0x2 */
        uint32_t a_ = c->r[2], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84d014u; recomp_jump(c, 0x84d021u); return; }  /* 0084d014 JNE 0x84d021 */
    c->eip = 0x84d014u; recomp_jump(c, 0x84d016u); return;
}
__attribute__((noinline)) void fn_0084d016(X86 *RECOMP_CTX c) {
    c->r[2] = 0x5u;  /* 0084d016 MOV EDX,0x5 */
    wr32(0xb4f240u, (uint32_t)(c->r[2]));  /* 0084d01b MOV dword ptr [0xb4f240],EDX */
    c->eip = 0x84d01bu; recomp_jump(c, 0x84d021u); return;
}
__attribute__((noinline)) void fn_0084d021(X86 *RECOMP_CTX c) {
    {   /* 0084d021 CMP EAX,0xff */
        uint32_t a_ = c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb4f05cu, (uint32_t)(0x5u));  /* 0084d026 MOV dword ptr [0xb4f05c],0x5 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x84d030u; recomp_jump(c, 0x84cfc1u); return; }  /* 0084d030 JLE 0x84cfc1 */
    c->eip = 0x84d030u; recomp_jump(c, 0x84d032u); return;
}
__attribute__((noinline)) void fn_0084d032(X86 *RECOMP_CTX c) {
    wr8(0xb4f1acu, (uint8_t)(0x1u));  /* 0084d032 MOV byte ptr [0xb4f1ac],0x1 */
    c->eip = 0x84d039u; recomp_jump(c, 0x84cfc1u); return;  /* 0084d039 JMP 0x84cfc1 */
}
__attribute__((noinline)) void fn_0084d03b(X86 *RECOMP_CTX c) {
    {   /* 0084d03b CMP EDX,0x2 */
        uint32_t a_ = c->r[2], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84d03eu; recomp_jump(c, 0x84d04bu); return; }  /* 0084d03e JNE 0x84d04b */
    c->eip = 0x84d03eu; recomp_jump(c, 0x84d040u); return;
}
__attribute__((noinline)) void fn_0084d040(X86 *RECOMP_CTX c) {
    c->r[2] = 0x3u;  /* 0084d040 MOV EDX,0x3 */
    wr32(0xb4f240u, (uint32_t)(c->r[2]));  /* 0084d045 MOV dword ptr [0xb4f240],EDX */
    c->eip = 0x84d045u; recomp_jump(c, 0x84d04bu); return;
}
__attribute__((noinline)) void fn_0084d04b(X86 *RECOMP_CTX c) {
    wr32(0xb4f05cu, (uint32_t)(0x5u));  /* 0084d04b MOV dword ptr [0xb4f05c],0x5 */
    c->eip = 0x84d055u; recomp_jump(c, 0x84cfc1u); return;  /* 0084d055 JMP 0x84cfc1 */
}
__attribute__((noinline)) void fn_0084d05a(X86 *RECOMP_CTX c) {
    c->r[2] = 0x2u;  /* 0084d05a MOV EDX,0x2 */
    wr32(0xb4f240u, (uint32_t)(c->r[2]));  /* 0084d05f MOV dword ptr [0xb4f240],EDX */
    wr32(0xb4f05cu, (uint32_t)(c->r[2]));  /* 0084d065 MOV dword ptr [0xb4f05c],EDX */
    c->eip = 0x84d06bu; recomp_jump(c, 0x84cfcdu); return;  /* 0084d06b JMP 0x84cfcd */
}
__attribute__((noinline)) void fn_0084d070(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0084d070 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0084d074 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xb4f05cu);  /* 0084d076 MOV EAX,dword ptr [0xb4f05c] */
    if (!c->eflags_zf) { c->eip = 0x84d07bu; recomp_jump(c, 0x84d082u); return; }  /* 0084d07b JNE 0x84d082 */
    c->eip = 0x84d07bu; recomp_jump(c, 0x84d07du); return;
}
__attribute__((noinline)) void fn_0084d07d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f240u);  /* 0084d07d MOV EAX,dword ptr [0xb4f240] */
    c->eip = 0x84d07du; recomp_jump(c, 0x84d082u); return;
}
__attribute__((noinline)) void fn_0084d082(X86 *RECOMP_CTX c) {
    {   /* 0084d082 DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084d083 CMP EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x84d086u; recomp_jump(c, 0x84d0adu); return; }  /* 0084d086 JA 0x84d0ad */
    c->eip = 0x84d086u; recomp_jump(c, 0x84d088u); return;
}
__attribute__((noinline)) void fn_0084d088(X86 *RECOMP_CTX c) {
    {   /* 0084d088 JMP dword ptr [EAX*0x4 + 0x84d0b0] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x84d0b0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0084d08f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55dc8u;  /* 0084d08f MOV EAX,0xa55dc8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d094 RET */
}
__attribute__((noinline)) void fn_0084d095(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55dc0u;  /* 0084d095 MOV EAX,0xa55dc0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d09a RET */
}
__attribute__((noinline)) void fn_0084d09b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55db8u;  /* 0084d09b MOV EAX,0xa55db8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d0a0 RET */
}
__attribute__((noinline)) void fn_0084d0a1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55db0u;  /* 0084d0a1 MOV EAX,0xa55db0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d0a6 RET */
}
__attribute__((noinline)) void fn_0084d0a7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55da8u;  /* 0084d0a7 MOV EAX,0xa55da8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d0ac RET */
}
__attribute__((noinline)) void fn_0084d0ad(X86 *RECOMP_CTX c) {
    {   /* 0084d0ad XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d0af RET */
}
__attribute__((noinline)) void fn_0084d0d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f240u);  /* 0084d0d0 MOV EAX,dword ptr [0xb4f240] */
    {   /* 0084d0d5 DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084d0d6 CMP EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x84d0d9u; recomp_jump(c, 0x84d0f4u); return; }  /* 0084d0d9 JA 0x84d0f4 */
    c->eip = 0x84d0d9u; recomp_jump(c, 0x84d0dbu); return;
}
__attribute__((noinline)) void fn_0084d0db(X86 *RECOMP_CTX c) {
    {   /* 0084d0db JMP dword ptr [EAX*0x4 + 0x84d0f8] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x84d0f8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0084d0e2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55de0u;  /* 0084d0e2 MOV EAX,0xa55de0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d0e7 RET */
}
__attribute__((noinline)) void fn_0084d0e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55dd8u;  /* 0084d0e8 MOV EAX,0xa55dd8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d0ed RET */
}
__attribute__((noinline)) void fn_0084d0ee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55dd0u;  /* 0084d0ee MOV EAX,0xa55dd0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d0f3 RET */
}
__attribute__((noinline)) void fn_0084d0f4(X86 *RECOMP_CTX c) {
    {   /* 0084d0f4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d0f6 RET */
}
__attribute__((noinline)) void fn_0084d120(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0084d120 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0084d124 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0084d128 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad2050u, (uint32_t)(c->r[0]));  /* 0084d12c MOV dword ptr [0xad2050],EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0084d131 MOV EAX,dword ptr [ESP + 0x10] */
    wr32(0xad2054u, (uint32_t)(c->r[1]));  /* 0084d135 MOV dword ptr [0xad2054],ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0084d13b MOV ECX,dword ptr [ESP + 0x14] */
    wr32(0xad2058u, (uint32_t)(c->r[2]));  /* 0084d13f MOV dword ptr [0xad2058],EDX */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0084d145 MOV EDX,dword ptr [ESP + 0x18] */
    wr32(0xad2120u, (uint32_t)(c->r[0]));  /* 0084d149 MOV dword ptr [0xad2120],EAX */
    wr32(0xad2124u, (uint32_t)(c->r[1]));  /* 0084d14e MOV dword ptr [0xad2124],ECX */
    wr32(0xad2128u, (uint32_t)(c->r[2]));  /* 0084d154 MOV dword ptr [0xad2128],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d15a RET */
}
__attribute__((noinline)) void fn_0084d160(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0084d160 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0084d164 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0084d168 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xb52a28u, (uint32_t)(c->r[0]));  /* 0084d16c MOV dword ptr [0xb52a28],EAX */
    wr32(0xb52a2cu, (uint32_t)(c->r[1]));  /* 0084d171 MOV dword ptr [0xb52a2c],ECX */
    wr32(0xb52a30u, (uint32_t)(c->r[2]));  /* 0084d177 MOV dword ptr [0xb52a30],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d17d RET */
}
__attribute__((noinline)) void fn_0084d180(X86 *RECOMP_CTX c) {
    {   /* 0084d180 CMP dword ptr [0xb4f194],0x4 */
        uint32_t ad_ = 0xb4f194u;
        uint32_t a_ = rd32(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084d187 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[4] + 0x8u))) & 0xffffu);  /* 0084d188 MOV SI,word ptr [ESP + 0x8] */
    if (c->eflags_zf) { c->eip = 0x84d18du; recomp_jump(c, 0x84d1a9u); return; }  /* 0084d18d JE 0x84d1a9 */
    c->eip = 0x84d18du; recomp_jump(c, 0x84d18fu); return;
}
__attribute__((noinline)) void fn_0084d18f(X86 *RECOMP_CTX c) {
    {   /* 0084d18f CMP SI,0x4 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84d193u; recomp_jump(c, 0x84d19fu); return; }  /* 0084d193 JNE 0x84d19f */
    c->eip = 0x84d193u; recomp_jump(c, 0x84d195u); return;
}
__attribute__((noinline)) void fn_0084d195(X86 *RECOMP_CTX c) {
    {   /* 0084d195 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084d197 CALL 0x85a510 */
        c->r[4] -= 4; wr32(c->r[4], 0x84d19cu);
        recomp_call(c, 0x85a510u);
    }
    c->eip = 0x84d197u; recomp_jump(c, 0x84d19cu); return;
}
__attribute__((noinline)) void fn_0084d19c(X86 *RECOMP_CTX c) {
    {   /* 0084d19c ADD ESP,0x4 */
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
    c->eip = 0x84d19cu; recomp_jump(c, 0x84d19fu); return;
}
__attribute__((noinline)) void fn_0084d19f(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 0084d19f MOVZX EAX,SI */
    wr32(0xb4f194u, (uint32_t)(c->r[0]));  /* 0084d1a2 MOV dword ptr [0xb4f194],EAX */
    {   /* 0084d1a7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d1a8 RET */
}
__attribute__((noinline)) void fn_0084d1a9(X86 *RECOMP_CTX c) {
    {   /* 0084d1a9 CMP SI,0x4 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84d1adu; recomp_jump(c, 0x84d1c4u); return; }  /* 0084d1ad JE 0x84d1c4 */
    c->eip = 0x84d1adu; recomp_jump(c, 0x84d1afu); return;
}
__attribute__((noinline)) void fn_0084d1af(X86 *RECOMP_CTX c) {
    {   /* 0084d1af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084d1b1 CALL 0x85a510 */
        c->r[4] -= 4; wr32(c->r[4], 0x84d1b6u);
        recomp_call(c, 0x85a510u);
    }
    c->eip = 0x84d1b1u; recomp_jump(c, 0x84d1b6u); return;
}
__attribute__((noinline)) void fn_0084d1b6(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[6]);  /* 0084d1b6 MOVZX ECX,SI */
    {   /* 0084d1b9 ADD ESP,0x4 */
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
    wr32(0xb4f194u, (uint32_t)(c->r[1]));  /* 0084d1bc MOV dword ptr [0xb4f194],ECX */
    {   /* 0084d1c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d1c3 RET */
}
__attribute__((noinline)) void fn_0084d1c4(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[6]);  /* 0084d1c4 MOVZX EDX,SI */
    wr32(0xb4f194u, (uint32_t)(c->r[2]));  /* 0084d1c7 MOV dword ptr [0xb4f194],EDX */
    {   /* 0084d1cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d1ce RET */
}
__attribute__((noinline)) void fn_0084d1d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0084d1d0 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0084d1d4 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0084d1d8 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0084d1dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084d1dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb4f164u);  /* 0084d1de MOV ECX,dword ptr [0xb4f164] */
    {   /* 0084d1e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084d1e5 CALL 0x899e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x84d1eau);
        recomp_call(c, 0x899e10u);
    }
    c->eip = 0x84d1e5u; recomp_jump(c, 0x84d1eau); return;
}
__attribute__((noinline)) void fn_0084d1ea(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d1ea RET */
}
__attribute__((noinline)) void fn_0084d1f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0084d1f0 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d1f4 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0084d1f8 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0084d1fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0084d1fd MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0084d201 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb4f164u);  /* 0084d202 MOV ECX,dword ptr [0xb4f164] */
    {   /* 0084d208 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084d209 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084d20a CALL 0x899d50 */
        c->r[4] -= 4; wr32(c->r[4], 0x84d20fu);
        recomp_call(c, 0x899d50u);
    }
    c->eip = 0x84d20au; recomp_jump(c, 0x84d20fu); return;
}
__attribute__((noinline)) void fn_0084d20f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d20f RET */
}
__attribute__((noinline)) void fn_0084d210(X86 *RECOMP_CTX c) {
    {   /* 0084d210 SUB ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    c->r[0] = rd32(0xad3404u);  /* 0084d213 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0084d218 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0084d21c MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0084d220 CMP EAX,0x1a1 */
        uint32_t a_ = c->r[0], b_ = 0x1a1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x84d225u; recomp_jump(c, 0x84ef4eu); return; }  /* 0084d225 JA 0x84ef4e */
    c->eip = 0x84d225u; recomp_jump(c, 0x84d22bu); return;
}
__attribute__((noinline)) void fn_0084d22b(X86 *RECOMP_CTX c) {
    {   /* 0084d22b JMP dword ptr [EAX*0x4 + 0x84ef74] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x84ef74u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0084d232(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57c48u;  /* 0084d232 MOV EAX,0xa57c48 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d237 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d23b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d240u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d23bu; recomp_jump(c, 0x84d240u); return;
}
__attribute__((noinline)) void fn_0084d240(X86 *RECOMP_CTX c) {
    {   /* 0084d240 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d243 RET */
}
__attribute__((noinline)) void fn_0084d244(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57c38u;  /* 0084d244 MOV EAX,0xa57c38 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d249 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d24d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d252u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d24du; recomp_jump(c, 0x84d252u); return;
}
__attribute__((noinline)) void fn_0084d252(X86 *RECOMP_CTX c) {
    {   /* 0084d252 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d255 RET */
}
__attribute__((noinline)) void fn_0084d256(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57c28u;  /* 0084d256 MOV EAX,0xa57c28 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d25b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d25f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d264u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d25fu; recomp_jump(c, 0x84d264u); return;
}
__attribute__((noinline)) void fn_0084d264(X86 *RECOMP_CTX c) {
    {   /* 0084d264 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d267 RET */
}
__attribute__((noinline)) void fn_0084d268(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57c10u;  /* 0084d268 MOV EAX,0xa57c10 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d26d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d271 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d276u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d271u; recomp_jump(c, 0x84d276u); return;
}
__attribute__((noinline)) void fn_0084d276(X86 *RECOMP_CTX c) {
    {   /* 0084d276 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d279 RET */
}
__attribute__((noinline)) void fn_0084d27a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57c00u;  /* 0084d27a MOV EAX,0xa57c00 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d27f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d283 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d288u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d283u; recomp_jump(c, 0x84d288u); return;
}
__attribute__((noinline)) void fn_0084d288(X86 *RECOMP_CTX c) {
    {   /* 0084d288 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d28b RET */
}
__attribute__((noinline)) void fn_0084d28c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57becu;  /* 0084d28c MOV EAX,0xa57bec */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d291 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d295 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d29au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d295u; recomp_jump(c, 0x84d29au); return;
}
__attribute__((noinline)) void fn_0084d29a(X86 *RECOMP_CTX c) {
    {   /* 0084d29a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d29d RET */
}
__attribute__((noinline)) void fn_0084d29e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57bdcu;  /* 0084d29e MOV EAX,0xa57bdc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d2a3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d2a7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d2acu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d2a7u; recomp_jump(c, 0x84d2acu); return;
}
__attribute__((noinline)) void fn_0084d2ac(X86 *RECOMP_CTX c) {
    {   /* 0084d2ac ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d2af RET */
}
__attribute__((noinline)) void fn_0084d2b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57bc8u;  /* 0084d2b0 MOV EAX,0xa57bc8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d2b5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d2b9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d2beu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d2b9u; recomp_jump(c, 0x84d2beu); return;
}
__attribute__((noinline)) void fn_0084d2be(X86 *RECOMP_CTX c) {
    {   /* 0084d2be ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d2c1 RET */
}
__attribute__((noinline)) void fn_0084d2c2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57bb0u;  /* 0084d2c2 MOV EAX,0xa57bb0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d2c7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d2cb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d2d0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d2cbu; recomp_jump(c, 0x84d2d0u); return;
}
__attribute__((noinline)) void fn_0084d2d0(X86 *RECOMP_CTX c) {
    {   /* 0084d2d0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d2d3 RET */
}
__attribute__((noinline)) void fn_0084d2d4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57b94u;  /* 0084d2d4 MOV EAX,0xa57b94 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d2d9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d2dd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d2e2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d2ddu; recomp_jump(c, 0x84d2e2u); return;
}
__attribute__((noinline)) void fn_0084d2e2(X86 *RECOMP_CTX c) {
    {   /* 0084d2e2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d2e5 RET */
}
__attribute__((noinline)) void fn_0084d2e6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57b88u;  /* 0084d2e6 MOV EAX,0xa57b88 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d2eb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d2ef CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d2f4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d2efu; recomp_jump(c, 0x84d2f4u); return;
}
__attribute__((noinline)) void fn_0084d2f4(X86 *RECOMP_CTX c) {
    {   /* 0084d2f4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d2f7 RET */
}
__attribute__((noinline)) void fn_0084d2f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57b7cu;  /* 0084d2f8 MOV EAX,0xa57b7c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d2fd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d301 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d306u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d301u; recomp_jump(c, 0x84d306u); return;
}
__attribute__((noinline)) void fn_0084d306(X86 *RECOMP_CTX c) {
    {   /* 0084d306 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d309 RET */
}
__attribute__((noinline)) void fn_0084d30a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57b6cu;  /* 0084d30a MOV EAX,0xa57b6c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d30f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d313 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d318u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d313u; recomp_jump(c, 0x84d318u); return;
}
__attribute__((noinline)) void fn_0084d318(X86 *RECOMP_CTX c) {
    {   /* 0084d318 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d31b RET */
}
__attribute__((noinline)) void fn_0084d31c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57b5cu;  /* 0084d31c MOV EAX,0xa57b5c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d321 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d325 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d32au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d325u; recomp_jump(c, 0x84d32au); return;
}
__attribute__((noinline)) void fn_0084d32a(X86 *RECOMP_CTX c) {
    {   /* 0084d32a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d32d RET */
}
__attribute__((noinline)) void fn_0084d32e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57b4cu;  /* 0084d32e MOV EAX,0xa57b4c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d333 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d337 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d33cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d337u; recomp_jump(c, 0x84d33cu); return;
}
__attribute__((noinline)) void fn_0084d33c(X86 *RECOMP_CTX c) {
    {   /* 0084d33c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d33f RET */
}
__attribute__((noinline)) void fn_0084d340(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57b38u;  /* 0084d340 MOV EAX,0xa57b38 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d345 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d349 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d34eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d349u; recomp_jump(c, 0x84d34eu); return;
}
__attribute__((noinline)) void fn_0084d34e(X86 *RECOMP_CTX c) {
    {   /* 0084d34e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d351 RET */
}
__attribute__((noinline)) void fn_0084d352(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57b28u;  /* 0084d352 MOV EAX,0xa57b28 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d357 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d35b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d360u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d35bu; recomp_jump(c, 0x84d360u); return;
}
__attribute__((noinline)) void fn_0084d360(X86 *RECOMP_CTX c) {
    {   /* 0084d360 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d363 RET */
}
__attribute__((noinline)) void fn_0084d364(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57b18u;  /* 0084d364 MOV EAX,0xa57b18 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d369 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d36d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d372u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d36du; recomp_jump(c, 0x84d372u); return;
}
__attribute__((noinline)) void fn_0084d372(X86 *RECOMP_CTX c) {
    {   /* 0084d372 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d375 RET */
}
__attribute__((noinline)) void fn_0084d376(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57b04u;  /* 0084d376 MOV EAX,0xa57b04 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d37b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d37f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d384u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d37fu; recomp_jump(c, 0x84d384u); return;
}
__attribute__((noinline)) void fn_0084d384(X86 *RECOMP_CTX c) {
    {   /* 0084d384 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d387 RET */
}
__attribute__((noinline)) void fn_0084d388(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57af0u;  /* 0084d388 MOV EAX,0xa57af0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d38d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d391 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d396u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d391u; recomp_jump(c, 0x84d396u); return;
}
__attribute__((noinline)) void fn_0084d396(X86 *RECOMP_CTX c) {
    {   /* 0084d396 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d399 RET */
}
__attribute__((noinline)) void fn_0084d39a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57ae0u;  /* 0084d39a MOV EAX,0xa57ae0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d39f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d3a3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d3a8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d3a3u; recomp_jump(c, 0x84d3a8u); return;
}
__attribute__((noinline)) void fn_0084d3a8(X86 *RECOMP_CTX c) {
    {   /* 0084d3a8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d3ab RET */
}
__attribute__((noinline)) void fn_0084d3ac(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57ad0u;  /* 0084d3ac MOV EAX,0xa57ad0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d3b1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d3b5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d3bau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d3b5u; recomp_jump(c, 0x84d3bau); return;
}
__attribute__((noinline)) void fn_0084d3ba(X86 *RECOMP_CTX c) {
    {   /* 0084d3ba ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d3bd RET */
}
__attribute__((noinline)) void fn_0084d3be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57abcu;  /* 0084d3be MOV EAX,0xa57abc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d3c3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d3c7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d3ccu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d3c7u; recomp_jump(c, 0x84d3ccu); return;
}
__attribute__((noinline)) void fn_0084d3cc(X86 *RECOMP_CTX c) {
    {   /* 0084d3cc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d3cf RET */
}
__attribute__((noinline)) void fn_0084d3d0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57aa8u;  /* 0084d3d0 MOV EAX,0xa57aa8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d3d5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d3d9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d3deu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d3d9u; recomp_jump(c, 0x84d3deu); return;
}
__attribute__((noinline)) void fn_0084d3de(X86 *RECOMP_CTX c) {
    {   /* 0084d3de ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d3e1 RET */
}
__attribute__((noinline)) void fn_0084d3e2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57a94u;  /* 0084d3e2 MOV EAX,0xa57a94 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d3e7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d3eb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d3f0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d3ebu; recomp_jump(c, 0x84d3f0u); return;
}
__attribute__((noinline)) void fn_0084d3f0(X86 *RECOMP_CTX c) {
    {   /* 0084d3f0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d3f3 RET */
}
__attribute__((noinline)) void fn_0084d3f4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57a80u;  /* 0084d3f4 MOV EAX,0xa57a80 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d3f9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d3fd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d402u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d3fdu; recomp_jump(c, 0x84d402u); return;
}
__attribute__((noinline)) void fn_0084d402(X86 *RECOMP_CTX c) {
    {   /* 0084d402 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d405 RET */
}
__attribute__((noinline)) void fn_0084d406(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57a6cu;  /* 0084d406 MOV EAX,0xa57a6c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d40b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d40f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d414u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d40fu; recomp_jump(c, 0x84d414u); return;
}
__attribute__((noinline)) void fn_0084d414(X86 *RECOMP_CTX c) {
    {   /* 0084d414 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d417 RET */
}
__attribute__((noinline)) void fn_0084d418(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57a58u;  /* 0084d418 MOV EAX,0xa57a58 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d41d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d421 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d426u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d421u; recomp_jump(c, 0x84d426u); return;
}
__attribute__((noinline)) void fn_0084d426(X86 *RECOMP_CTX c) {
    {   /* 0084d426 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d429 RET */
}
__attribute__((noinline)) void fn_0084d42a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57a40u;  /* 0084d42a MOV EAX,0xa57a40 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d42f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d433 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d438u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d433u; recomp_jump(c, 0x84d438u); return;
}
__attribute__((noinline)) void fn_0084d438(X86 *RECOMP_CTX c) {
    {   /* 0084d438 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d43b RET */
}
__attribute__((noinline)) void fn_0084d43c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57a2cu;  /* 0084d43c MOV EAX,0xa57a2c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d441 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d445 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d44au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d445u; recomp_jump(c, 0x84d44au); return;
}
__attribute__((noinline)) void fn_0084d44a(X86 *RECOMP_CTX c) {
    {   /* 0084d44a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d44d RET */
}
__attribute__((noinline)) void fn_0084d44e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57a18u;  /* 0084d44e MOV EAX,0xa57a18 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d453 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d457 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d45cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d457u; recomp_jump(c, 0x84d45cu); return;
}
__attribute__((noinline)) void fn_0084d45c(X86 *RECOMP_CTX c) {
    {   /* 0084d45c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d45f RET */
}
__attribute__((noinline)) void fn_0084d460(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57a04u;  /* 0084d460 MOV EAX,0xa57a04 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d465 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d469 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d46eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d469u; recomp_jump(c, 0x84d46eu); return;
}
__attribute__((noinline)) void fn_0084d46e(X86 *RECOMP_CTX c) {
    {   /* 0084d46e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d471 RET */
}
__attribute__((noinline)) void fn_0084d472(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa579f0u;  /* 0084d472 MOV EAX,0xa579f0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d477 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d47b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d480u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d47bu; recomp_jump(c, 0x84d480u); return;
}
__attribute__((noinline)) void fn_0084d480(X86 *RECOMP_CTX c) {
    {   /* 0084d480 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d483 RET */
}
__attribute__((noinline)) void fn_0084d484(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa579d8u;  /* 0084d484 MOV EAX,0xa579d8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d489 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d48d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d492u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d48du; recomp_jump(c, 0x84d492u); return;
}
__attribute__((noinline)) void fn_0084d492(X86 *RECOMP_CTX c) {
    {   /* 0084d492 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d495 RET */
}
__attribute__((noinline)) void fn_0084d496(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa579c4u;  /* 0084d496 MOV EAX,0xa579c4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d49b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d49f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d4a4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d49fu; recomp_jump(c, 0x84d4a4u); return;
}
__attribute__((noinline)) void fn_0084d4a4(X86 *RECOMP_CTX c) {
    {   /* 0084d4a4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d4a7 RET */
}
__attribute__((noinline)) void fn_0084d4a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa579acu;  /* 0084d4a8 MOV EAX,0xa579ac */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d4ad MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d4b1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d4b6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d4b1u; recomp_jump(c, 0x84d4b6u); return;
}
__attribute__((noinline)) void fn_0084d4b6(X86 *RECOMP_CTX c) {
    {   /* 0084d4b6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d4b9 RET */
}
__attribute__((noinline)) void fn_0084d4ba(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57998u;  /* 0084d4ba MOV EAX,0xa57998 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d4bf MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d4c3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d4c8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d4c3u; recomp_jump(c, 0x84d4c8u); return;
}
__attribute__((noinline)) void fn_0084d4c8(X86 *RECOMP_CTX c) {
    {   /* 0084d4c8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d4cb RET */
}
__attribute__((noinline)) void fn_0084d4cc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57984u;  /* 0084d4cc MOV EAX,0xa57984 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d4d1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d4d5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d4dau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d4d5u; recomp_jump(c, 0x84d4dau); return;
}
__attribute__((noinline)) void fn_0084d4da(X86 *RECOMP_CTX c) {
    {   /* 0084d4da ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d4dd RET */
}
__attribute__((noinline)) void fn_0084d4de(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57970u;  /* 0084d4de MOV EAX,0xa57970 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d4e3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d4e7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d4ecu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d4e7u; recomp_jump(c, 0x84d4ecu); return;
}
__attribute__((noinline)) void fn_0084d4ec(X86 *RECOMP_CTX c) {
    {   /* 0084d4ec ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d4ef RET */
}
__attribute__((noinline)) void fn_0084d4f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57958u;  /* 0084d4f0 MOV EAX,0xa57958 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d4f5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d4f9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d4feu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d4f9u; recomp_jump(c, 0x84d4feu); return;
}
__attribute__((noinline)) void fn_0084d4fe(X86 *RECOMP_CTX c) {
    {   /* 0084d4fe ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d501 RET */
}
__attribute__((noinline)) void fn_0084d502(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57940u;  /* 0084d502 MOV EAX,0xa57940 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d507 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d50b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d510u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d50bu; recomp_jump(c, 0x84d510u); return;
}
__attribute__((noinline)) void fn_0084d510(X86 *RECOMP_CTX c) {
    {   /* 0084d510 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d513 RET */
}
__attribute__((noinline)) void fn_0084d514(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57928u;  /* 0084d514 MOV EAX,0xa57928 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d519 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d51d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d522u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d51du; recomp_jump(c, 0x84d522u); return;
}
__attribute__((noinline)) void fn_0084d522(X86 *RECOMP_CTX c) {
    {   /* 0084d522 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d525 RET */
}
__attribute__((noinline)) void fn_0084d526(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57914u;  /* 0084d526 MOV EAX,0xa57914 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d52b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d52f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d534u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d52fu; recomp_jump(c, 0x84d534u); return;
}
__attribute__((noinline)) void fn_0084d534(X86 *RECOMP_CTX c) {
    {   /* 0084d534 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d537 RET */
}
__attribute__((noinline)) void fn_0084d538(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57900u;  /* 0084d538 MOV EAX,0xa57900 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d53d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d541 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d546u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d541u; recomp_jump(c, 0x84d546u); return;
}
__attribute__((noinline)) void fn_0084d546(X86 *RECOMP_CTX c) {
    {   /* 0084d546 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d549 RET */
}
__attribute__((noinline)) void fn_0084d54a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa578ecu;  /* 0084d54a MOV EAX,0xa578ec */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d54f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d553 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d558u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d553u; recomp_jump(c, 0x84d558u); return;
}
__attribute__((noinline)) void fn_0084d558(X86 *RECOMP_CTX c) {
    {   /* 0084d558 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d55b RET */
}
__attribute__((noinline)) void fn_0084d55c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa578d4u;  /* 0084d55c MOV EAX,0xa578d4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d561 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d565 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d56au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d565u; recomp_jump(c, 0x84d56au); return;
}
__attribute__((noinline)) void fn_0084d56a(X86 *RECOMP_CTX c) {
    {   /* 0084d56a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d56d RET */
}
__attribute__((noinline)) void fn_0084d56e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa578c0u;  /* 0084d56e MOV EAX,0xa578c0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d573 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d577 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d57cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d577u; recomp_jump(c, 0x84d57cu); return;
}
__attribute__((noinline)) void fn_0084d57c(X86 *RECOMP_CTX c) {
    {   /* 0084d57c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d57f RET */
}
__attribute__((noinline)) void fn_0084d580(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa578a8u;  /* 0084d580 MOV EAX,0xa578a8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d585 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d589 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d58eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d589u; recomp_jump(c, 0x84d58eu); return;
}
__attribute__((noinline)) void fn_0084d58e(X86 *RECOMP_CTX c) {
    {   /* 0084d58e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d591 RET */
}
__attribute__((noinline)) void fn_0084d592(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57894u;  /* 0084d592 MOV EAX,0xa57894 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d597 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d59b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d5a0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d59bu; recomp_jump(c, 0x84d5a0u); return;
}
__attribute__((noinline)) void fn_0084d5a0(X86 *RECOMP_CTX c) {
    {   /* 0084d5a0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d5a3 RET */
}
__attribute__((noinline)) void fn_0084d5a4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5787cu;  /* 0084d5a4 MOV EAX,0xa5787c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d5a9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d5ad CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d5b2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d5adu; recomp_jump(c, 0x84d5b2u); return;
}
__attribute__((noinline)) void fn_0084d5b2(X86 *RECOMP_CTX c) {
    {   /* 0084d5b2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d5b5 RET */
}
__attribute__((noinline)) void fn_0084d5b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57868u;  /* 0084d5b6 MOV EAX,0xa57868 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d5bb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d5bf CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d5c4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d5bfu; recomp_jump(c, 0x84d5c4u); return;
}
__attribute__((noinline)) void fn_0084d5c4(X86 *RECOMP_CTX c) {
    {   /* 0084d5c4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d5c7 RET */
}
__attribute__((noinline)) void fn_0084d5c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57850u;  /* 0084d5c8 MOV EAX,0xa57850 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d5cd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d5d1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d5d6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d5d1u; recomp_jump(c, 0x84d5d6u); return;
}
__attribute__((noinline)) void fn_0084d5d6(X86 *RECOMP_CTX c) {
    {   /* 0084d5d6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d5d9 RET */
}
__attribute__((noinline)) void fn_0084d5da(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5783cu;  /* 0084d5da MOV EAX,0xa5783c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d5df MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d5e3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d5e8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d5e3u; recomp_jump(c, 0x84d5e8u); return;
}
__attribute__((noinline)) void fn_0084d5e8(X86 *RECOMP_CTX c) {
    {   /* 0084d5e8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d5eb RET */
}
__attribute__((noinline)) void fn_0084d5ec(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57824u;  /* 0084d5ec MOV EAX,0xa57824 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d5f1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d5f5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d5fau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d5f5u; recomp_jump(c, 0x84d5fau); return;
}
__attribute__((noinline)) void fn_0084d5fa(X86 *RECOMP_CTX c) {
    {   /* 0084d5fa ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d5fd RET */
}
__attribute__((noinline)) void fn_0084d5fe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57810u;  /* 0084d5fe MOV EAX,0xa57810 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d603 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d607 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d60cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d607u; recomp_jump(c, 0x84d60cu); return;
}
__attribute__((noinline)) void fn_0084d60c(X86 *RECOMP_CTX c) {
    {   /* 0084d60c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d60f RET */
}
__attribute__((noinline)) void fn_0084d610(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa577f8u;  /* 0084d610 MOV EAX,0xa577f8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d615 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d619 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d61eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d619u; recomp_jump(c, 0x84d61eu); return;
}
__attribute__((noinline)) void fn_0084d61e(X86 *RECOMP_CTX c) {
    {   /* 0084d61e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d621 RET */
}
__attribute__((noinline)) void fn_0084d622(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa577e4u;  /* 0084d622 MOV EAX,0xa577e4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d627 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d62b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d630u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d62bu; recomp_jump(c, 0x84d630u); return;
}
__attribute__((noinline)) void fn_0084d630(X86 *RECOMP_CTX c) {
    {   /* 0084d630 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d633 RET */
}
__attribute__((noinline)) void fn_0084d634(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa577ccu;  /* 0084d634 MOV EAX,0xa577cc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d639 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d63d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d642u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d63du; recomp_jump(c, 0x84d642u); return;
}
__attribute__((noinline)) void fn_0084d642(X86 *RECOMP_CTX c) {
    {   /* 0084d642 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d645 RET */
}
__attribute__((noinline)) void fn_0084d646(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa577b4u;  /* 0084d646 MOV EAX,0xa577b4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d64b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d64f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d654u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d64fu; recomp_jump(c, 0x84d654u); return;
}
__attribute__((noinline)) void fn_0084d654(X86 *RECOMP_CTX c) {
    {   /* 0084d654 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d657 RET */
}
__attribute__((noinline)) void fn_0084d658(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5779cu;  /* 0084d658 MOV EAX,0xa5779c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d65d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d661 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d666u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d661u; recomp_jump(c, 0x84d666u); return;
}
__attribute__((noinline)) void fn_0084d666(X86 *RECOMP_CTX c) {
    {   /* 0084d666 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d669 RET */
}
__attribute__((noinline)) void fn_0084d66a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57784u;  /* 0084d66a MOV EAX,0xa57784 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d66f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d673 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d678u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d673u; recomp_jump(c, 0x84d678u); return;
}
__attribute__((noinline)) void fn_0084d678(X86 *RECOMP_CTX c) {
    {   /* 0084d678 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d67b RET */
}
__attribute__((noinline)) void fn_0084d67c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5776cu;  /* 0084d67c MOV EAX,0xa5776c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d681 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d685 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d68au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d685u; recomp_jump(c, 0x84d68au); return;
}
__attribute__((noinline)) void fn_0084d68a(X86 *RECOMP_CTX c) {
    {   /* 0084d68a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d68d RET */
}
__attribute__((noinline)) void fn_0084d68e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57754u;  /* 0084d68e MOV EAX,0xa57754 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d693 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d697 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d69cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d697u; recomp_jump(c, 0x84d69cu); return;
}
__attribute__((noinline)) void fn_0084d69c(X86 *RECOMP_CTX c) {
    {   /* 0084d69c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d69f RET */
}
__attribute__((noinline)) void fn_0084d6a0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57740u;  /* 0084d6a0 MOV EAX,0xa57740 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d6a5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d6a9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d6aeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d6a9u; recomp_jump(c, 0x84d6aeu); return;
}
__attribute__((noinline)) void fn_0084d6ae(X86 *RECOMP_CTX c) {
    {   /* 0084d6ae ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d6b1 RET */
}
__attribute__((noinline)) void fn_0084d6b2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5772cu;  /* 0084d6b2 MOV EAX,0xa5772c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d6b7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d6bb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d6c0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d6bbu; recomp_jump(c, 0x84d6c0u); return;
}
__attribute__((noinline)) void fn_0084d6c0(X86 *RECOMP_CTX c) {
    {   /* 0084d6c0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d6c3 RET */
}
__attribute__((noinline)) void fn_0084d6c4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57714u;  /* 0084d6c4 MOV EAX,0xa57714 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d6c9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d6cd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d6d2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d6cdu; recomp_jump(c, 0x84d6d2u); return;
}
__attribute__((noinline)) void fn_0084d6d2(X86 *RECOMP_CTX c) {
    {   /* 0084d6d2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d6d5 RET */
}
__attribute__((noinline)) void fn_0084d6d6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa576fcu;  /* 0084d6d6 MOV EAX,0xa576fc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d6db MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d6df CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d6e4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d6dfu; recomp_jump(c, 0x84d6e4u); return;
}
__attribute__((noinline)) void fn_0084d6e4(X86 *RECOMP_CTX c) {
    {   /* 0084d6e4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d6e7 RET */
}
__attribute__((noinline)) void fn_0084d6e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa576e4u;  /* 0084d6e8 MOV EAX,0xa576e4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d6ed MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d6f1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d6f6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d6f1u; recomp_jump(c, 0x84d6f6u); return;
}
__attribute__((noinline)) void fn_0084d6f6(X86 *RECOMP_CTX c) {
    {   /* 0084d6f6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d6f9 RET */
}
__attribute__((noinline)) void fn_0084d6fa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa576d8u;  /* 0084d6fa MOV EAX,0xa576d8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d6ff MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d703 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d708u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d703u; recomp_jump(c, 0x84d708u); return;
}
__attribute__((noinline)) void fn_0084d708(X86 *RECOMP_CTX c) {
    {   /* 0084d708 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d70b RET */
}
__attribute__((noinline)) void fn_0084d70c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa576ccu;  /* 0084d70c MOV EAX,0xa576cc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d711 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d715 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d71au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d715u; recomp_jump(c, 0x84d71au); return;
}
__attribute__((noinline)) void fn_0084d71a(X86 *RECOMP_CTX c) {
    {   /* 0084d71a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d71d RET */
}
__attribute__((noinline)) void fn_0084d71e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa576c0u;  /* 0084d71e MOV EAX,0xa576c0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d723 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d727 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d72cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d727u; recomp_jump(c, 0x84d72cu); return;
}
__attribute__((noinline)) void fn_0084d72c(X86 *RECOMP_CTX c) {
    {   /* 0084d72c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d72f RET */
}
__attribute__((noinline)) void fn_0084d730(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa576b4u;  /* 0084d730 MOV EAX,0xa576b4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d735 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d739 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d73eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d739u; recomp_jump(c, 0x84d73eu); return;
}
__attribute__((noinline)) void fn_0084d73e(X86 *RECOMP_CTX c) {
    {   /* 0084d73e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d741 RET */
}
__attribute__((noinline)) void fn_0084d742(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa576a4u;  /* 0084d742 MOV EAX,0xa576a4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d747 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d74b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d750u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d74bu; recomp_jump(c, 0x84d750u); return;
}
__attribute__((noinline)) void fn_0084d750(X86 *RECOMP_CTX c) {
    {   /* 0084d750 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d753 RET */
}
__attribute__((noinline)) void fn_0084d754(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57698u;  /* 0084d754 MOV EAX,0xa57698 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d759 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d75d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d762u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d75du; recomp_jump(c, 0x84d762u); return;
}
__attribute__((noinline)) void fn_0084d762(X86 *RECOMP_CTX c) {
    {   /* 0084d762 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d765 RET */
}
__attribute__((noinline)) void fn_0084d766(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5768cu;  /* 0084d766 MOV EAX,0xa5768c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d76b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d76f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d774u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d76fu; recomp_jump(c, 0x84d774u); return;
}
__attribute__((noinline)) void fn_0084d774(X86 *RECOMP_CTX c) {
    {   /* 0084d774 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d777 RET */
}
__attribute__((noinline)) void fn_0084d778(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5767cu;  /* 0084d778 MOV EAX,0xa5767c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d77d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d781 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d786u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d781u; recomp_jump(c, 0x84d786u); return;
}
__attribute__((noinline)) void fn_0084d786(X86 *RECOMP_CTX c) {
    {   /* 0084d786 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d789 RET */
}
__attribute__((noinline)) void fn_0084d78a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57670u;  /* 0084d78a MOV EAX,0xa57670 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d78f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d793 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d798u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d793u; recomp_jump(c, 0x84d798u); return;
}
__attribute__((noinline)) void fn_0084d798(X86 *RECOMP_CTX c) {
    {   /* 0084d798 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d79b RET */
}
__attribute__((noinline)) void fn_0084d79c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57660u;  /* 0084d79c MOV EAX,0xa57660 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d7a1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d7a5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d7aau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d7a5u; recomp_jump(c, 0x84d7aau); return;
}
__attribute__((noinline)) void fn_0084d7aa(X86 *RECOMP_CTX c) {
    {   /* 0084d7aa ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d7ad RET */
}
__attribute__((noinline)) void fn_0084d7ae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57650u;  /* 0084d7ae MOV EAX,0xa57650 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d7b3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d7b7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d7bcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d7b7u; recomp_jump(c, 0x84d7bcu); return;
}
__attribute__((noinline)) void fn_0084d7bc(X86 *RECOMP_CTX c) {
    {   /* 0084d7bc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d7bf RET */
}
__attribute__((noinline)) void fn_0084d7c0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57644u;  /* 0084d7c0 MOV EAX,0xa57644 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d7c5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d7c9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d7ceu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d7c9u; recomp_jump(c, 0x84d7ceu); return;
}
__attribute__((noinline)) void fn_0084d7ce(X86 *RECOMP_CTX c) {
    {   /* 0084d7ce ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d7d1 RET */
}
__attribute__((noinline)) void fn_0084d7d2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57634u;  /* 0084d7d2 MOV EAX,0xa57634 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d7d7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d7db CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d7e0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d7dbu; recomp_jump(c, 0x84d7e0u); return;
}
__attribute__((noinline)) void fn_0084d7e0(X86 *RECOMP_CTX c) {
    {   /* 0084d7e0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d7e3 RET */
}
__attribute__((noinline)) void fn_0084d7e4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57624u;  /* 0084d7e4 MOV EAX,0xa57624 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d7e9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d7ed CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d7f2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d7edu; recomp_jump(c, 0x84d7f2u); return;
}
__attribute__((noinline)) void fn_0084d7f2(X86 *RECOMP_CTX c) {
    {   /* 0084d7f2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d7f5 RET */
}
__attribute__((noinline)) void fn_0084d7f6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57614u;  /* 0084d7f6 MOV EAX,0xa57614 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d7fb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d7ff CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d804u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d7ffu; recomp_jump(c, 0x84d804u); return;
}
__attribute__((noinline)) void fn_0084d804(X86 *RECOMP_CTX c) {
    {   /* 0084d804 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d807 RET */
}
__attribute__((noinline)) void fn_0084d808(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57604u;  /* 0084d808 MOV EAX,0xa57604 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d80d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d811 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d816u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d811u; recomp_jump(c, 0x84d816u); return;
}
__attribute__((noinline)) void fn_0084d816(X86 *RECOMP_CTX c) {
    {   /* 0084d816 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d819 RET */
}
__attribute__((noinline)) void fn_0084d81a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa575f4u;  /* 0084d81a MOV EAX,0xa575f4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d81f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d823 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d828u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d823u; recomp_jump(c, 0x84d828u); return;
}
__attribute__((noinline)) void fn_0084d828(X86 *RECOMP_CTX c) {
    {   /* 0084d828 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d82b RET */
}
__attribute__((noinline)) void fn_0084d82c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa575e4u;  /* 0084d82c MOV EAX,0xa575e4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d831 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d835 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d83au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d835u; recomp_jump(c, 0x84d83au); return;
}
__attribute__((noinline)) void fn_0084d83a(X86 *RECOMP_CTX c) {
    {   /* 0084d83a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d83d RET */
}
__attribute__((noinline)) void fn_0084d83e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa575d4u;  /* 0084d83e MOV EAX,0xa575d4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d843 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d847 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d84cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d847u; recomp_jump(c, 0x84d84cu); return;
}
__attribute__((noinline)) void fn_0084d84c(X86 *RECOMP_CTX c) {
    {   /* 0084d84c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d84f RET */
}
__attribute__((noinline)) void fn_0084d850(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa575c4u;  /* 0084d850 MOV EAX,0xa575c4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d855 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d859 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d85eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d859u; recomp_jump(c, 0x84d85eu); return;
}
__attribute__((noinline)) void fn_0084d85e(X86 *RECOMP_CTX c) {
    {   /* 0084d85e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d861 RET */
}
__attribute__((noinline)) void fn_0084d862(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa575b0u;  /* 0084d862 MOV EAX,0xa575b0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d867 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d86b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d870u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d86bu; recomp_jump(c, 0x84d870u); return;
}
__attribute__((noinline)) void fn_0084d870(X86 *RECOMP_CTX c) {
    {   /* 0084d870 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d873 RET */
}
__attribute__((noinline)) void fn_0084d874(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa575a0u;  /* 0084d874 MOV EAX,0xa575a0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d879 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d87d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d882u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d87du; recomp_jump(c, 0x84d882u); return;
}
__attribute__((noinline)) void fn_0084d882(X86 *RECOMP_CTX c) {
    {   /* 0084d882 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d885 RET */
}
__attribute__((noinline)) void fn_0084d886(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57590u;  /* 0084d886 MOV EAX,0xa57590 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d88b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d88f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d894u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d88fu; recomp_jump(c, 0x84d894u); return;
}
__attribute__((noinline)) void fn_0084d894(X86 *RECOMP_CTX c) {
    {   /* 0084d894 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d897 RET */
}
__attribute__((noinline)) void fn_0084d898(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57584u;  /* 0084d898 MOV EAX,0xa57584 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d89d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d8a1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d8a6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d8a1u; recomp_jump(c, 0x84d8a6u); return;
}
__attribute__((noinline)) void fn_0084d8a6(X86 *RECOMP_CTX c) {
    {   /* 0084d8a6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d8a9 RET */
}
__attribute__((noinline)) void fn_0084d8aa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57578u;  /* 0084d8aa MOV EAX,0xa57578 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d8af MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d8b3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d8b8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d8b3u; recomp_jump(c, 0x84d8b8u); return;
}
__attribute__((noinline)) void fn_0084d8b8(X86 *RECOMP_CTX c) {
    {   /* 0084d8b8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d8bb RET */
}
__attribute__((noinline)) void fn_0084d8bc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5756cu;  /* 0084d8bc MOV EAX,0xa5756c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d8c1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d8c5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d8cau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d8c5u; recomp_jump(c, 0x84d8cau); return;
}
__attribute__((noinline)) void fn_0084d8ca(X86 *RECOMP_CTX c) {
    {   /* 0084d8ca ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d8cd RET */
}
__attribute__((noinline)) void fn_0084d8ce(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5755cu;  /* 0084d8ce MOV EAX,0xa5755c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d8d3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d8d7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d8dcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d8d7u; recomp_jump(c, 0x84d8dcu); return;
}
__attribute__((noinline)) void fn_0084d8dc(X86 *RECOMP_CTX c) {
    {   /* 0084d8dc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d8df RET */
}
__attribute__((noinline)) void fn_0084d8e0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57550u;  /* 0084d8e0 MOV EAX,0xa57550 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d8e5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d8e9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d8eeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d8e9u; recomp_jump(c, 0x84d8eeu); return;
}
__attribute__((noinline)) void fn_0084d8ee(X86 *RECOMP_CTX c) {
    {   /* 0084d8ee ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d8f1 RET */
}
__attribute__((noinline)) void fn_0084d8f2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57544u;  /* 0084d8f2 MOV EAX,0xa57544 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d8f7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d8fb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d900u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d8fbu; recomp_jump(c, 0x84d900u); return;
}
__attribute__((noinline)) void fn_0084d900(X86 *RECOMP_CTX c) {
    {   /* 0084d900 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d903 RET */
}
__attribute__((noinline)) void fn_0084d904(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57534u;  /* 0084d904 MOV EAX,0xa57534 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d909 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d90d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d912u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d90du; recomp_jump(c, 0x84d912u); return;
}
__attribute__((noinline)) void fn_0084d912(X86 *RECOMP_CTX c) {
    {   /* 0084d912 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d915 RET */
}
__attribute__((noinline)) void fn_0084d916(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57528u;  /* 0084d916 MOV EAX,0xa57528 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d91b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d91f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d924u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d91fu; recomp_jump(c, 0x84d924u); return;
}
__attribute__((noinline)) void fn_0084d924(X86 *RECOMP_CTX c) {
    {   /* 0084d924 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d927 RET */
}
__attribute__((noinline)) void fn_0084d928(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57518u;  /* 0084d928 MOV EAX,0xa57518 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d92d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d931 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d936u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d931u; recomp_jump(c, 0x84d936u); return;
}
__attribute__((noinline)) void fn_0084d936(X86 *RECOMP_CTX c) {
    {   /* 0084d936 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d939 RET */
}
__attribute__((noinline)) void fn_0084d93a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57508u;  /* 0084d93a MOV EAX,0xa57508 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d93f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d943 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d948u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d943u; recomp_jump(c, 0x84d948u); return;
}
__attribute__((noinline)) void fn_0084d948(X86 *RECOMP_CTX c) {
    {   /* 0084d948 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d94b RET */
}
__attribute__((noinline)) void fn_0084d94c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa574fcu;  /* 0084d94c MOV EAX,0xa574fc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d951 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d955 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d95au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d955u; recomp_jump(c, 0x84d95au); return;
}
__attribute__((noinline)) void fn_0084d95a(X86 *RECOMP_CTX c) {
    {   /* 0084d95a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d95d RET */
}
__attribute__((noinline)) void fn_0084d95e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa574ecu;  /* 0084d95e MOV EAX,0xa574ec */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d963 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d967 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d96cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d967u; recomp_jump(c, 0x84d96cu); return;
}
__attribute__((noinline)) void fn_0084d96c(X86 *RECOMP_CTX c) {
    {   /* 0084d96c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d96f RET */
}
__attribute__((noinline)) void fn_0084d970(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa574dcu;  /* 0084d970 MOV EAX,0xa574dc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d975 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d979 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d97eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d979u; recomp_jump(c, 0x84d97eu); return;
}
__attribute__((noinline)) void fn_0084d97e(X86 *RECOMP_CTX c) {
    {   /* 0084d97e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d981 RET */
}
__attribute__((noinline)) void fn_0084d982(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa574ccu;  /* 0084d982 MOV EAX,0xa574cc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d987 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d98b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d990u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d98bu; recomp_jump(c, 0x84d990u); return;
}
__attribute__((noinline)) void fn_0084d990(X86 *RECOMP_CTX c) {
    {   /* 0084d990 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d993 RET */
}
__attribute__((noinline)) void fn_0084d994(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa574bcu;  /* 0084d994 MOV EAX,0xa574bc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d999 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d99d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d9a2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d99du; recomp_jump(c, 0x84d9a2u); return;
}
__attribute__((noinline)) void fn_0084d9a2(X86 *RECOMP_CTX c) {
    {   /* 0084d9a2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d9a5 RET */
}
__attribute__((noinline)) void fn_0084d9a6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa574acu;  /* 0084d9a6 MOV EAX,0xa574ac */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d9ab MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d9af CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d9b4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d9afu; recomp_jump(c, 0x84d9b4u); return;
}
__attribute__((noinline)) void fn_0084d9b4(X86 *RECOMP_CTX c) {
    {   /* 0084d9b4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d9b7 RET */
}
__attribute__((noinline)) void fn_0084d9b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5749cu;  /* 0084d9b8 MOV EAX,0xa5749c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d9bd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d9c1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d9c6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d9c1u; recomp_jump(c, 0x84d9c6u); return;
}
__attribute__((noinline)) void fn_0084d9c6(X86 *RECOMP_CTX c) {
    {   /* 0084d9c6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d9c9 RET */
}
__attribute__((noinline)) void fn_0084d9ca(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5748cu;  /* 0084d9ca MOV EAX,0xa5748c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d9cf MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d9d3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d9d8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d9d3u; recomp_jump(c, 0x84d9d8u); return;
}
__attribute__((noinline)) void fn_0084d9d8(X86 *RECOMP_CTX c) {
    {   /* 0084d9d8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d9db RET */
}
__attribute__((noinline)) void fn_0084d9dc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5747cu;  /* 0084d9dc MOV EAX,0xa5747c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d9e1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d9e5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d9eau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d9e5u; recomp_jump(c, 0x84d9eau); return;
}
__attribute__((noinline)) void fn_0084d9ea(X86 *RECOMP_CTX c) {
    {   /* 0084d9ea ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d9ed RET */
}
__attribute__((noinline)) void fn_0084d9ee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57468u;  /* 0084d9ee MOV EAX,0xa57468 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084d9f3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084d9f7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84d9fcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84d9f7u; recomp_jump(c, 0x84d9fcu); return;
}
__attribute__((noinline)) void fn_0084d9fc(X86 *RECOMP_CTX c) {
    {   /* 0084d9fc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084d9ff RET */
}
__attribute__((noinline)) void fn_0084da00(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57458u;  /* 0084da00 MOV EAX,0xa57458 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084da05 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084da09 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84da0eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84da09u; recomp_jump(c, 0x84da0eu); return;
}
__attribute__((noinline)) void fn_0084da0e(X86 *RECOMP_CTX c) {
    {   /* 0084da0e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084da11 RET */
}
__attribute__((noinline)) void fn_0084da12(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57448u;  /* 0084da12 MOV EAX,0xa57448 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084da17 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084da1b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84da20u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84da1bu; recomp_jump(c, 0x84da20u); return;
}
__attribute__((noinline)) void fn_0084da20(X86 *RECOMP_CTX c) {
    {   /* 0084da20 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084da23 RET */
}
__attribute__((noinline)) void fn_0084da24(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5743cu;  /* 0084da24 MOV EAX,0xa5743c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084da29 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084da2d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84da32u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84da2du; recomp_jump(c, 0x84da32u); return;
}
__attribute__((noinline)) void fn_0084da32(X86 *RECOMP_CTX c) {
    {   /* 0084da32 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084da35 RET */
}
__attribute__((noinline)) void fn_0084da36(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57430u;  /* 0084da36 MOV EAX,0xa57430 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084da3b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084da3f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84da44u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84da3fu; recomp_jump(c, 0x84da44u); return;
}
__attribute__((noinline)) void fn_0084da44(X86 *RECOMP_CTX c) {
    {   /* 0084da44 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084da47 RET */
}
__attribute__((noinline)) void fn_0084da48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57424u;  /* 0084da48 MOV EAX,0xa57424 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084da4d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084da51 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84da56u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84da51u; recomp_jump(c, 0x84da56u); return;
}
__attribute__((noinline)) void fn_0084da56(X86 *RECOMP_CTX c) {
    {   /* 0084da56 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084da59 RET */
}
__attribute__((noinline)) void fn_0084da5a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57418u;  /* 0084da5a MOV EAX,0xa57418 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084da5f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084da63 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84da68u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84da63u; recomp_jump(c, 0x84da68u); return;
}
__attribute__((noinline)) void fn_0084da68(X86 *RECOMP_CTX c) {
    {   /* 0084da68 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084da6b RET */
}
__attribute__((noinline)) void fn_0084da6c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5740cu;  /* 0084da6c MOV EAX,0xa5740c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084da71 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084da75 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84da7au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84da75u; recomp_jump(c, 0x84da7au); return;
}
__attribute__((noinline)) void fn_0084da7a(X86 *RECOMP_CTX c) {
    {   /* 0084da7a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084da7d RET */
}
__attribute__((noinline)) void fn_0084da7e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa573fcu;  /* 0084da7e MOV EAX,0xa573fc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084da83 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084da87 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84da8cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84da87u; recomp_jump(c, 0x84da8cu); return;
}
__attribute__((noinline)) void fn_0084da8c(X86 *RECOMP_CTX c) {
    {   /* 0084da8c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084da8f RET */
}
__attribute__((noinline)) void fn_0084da90(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa573f0u;  /* 0084da90 MOV EAX,0xa573f0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084da95 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084da99 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84da9eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84da99u; recomp_jump(c, 0x84da9eu); return;
}
__attribute__((noinline)) void fn_0084da9e(X86 *RECOMP_CTX c) {
    {   /* 0084da9e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084daa1 RET */
}
__attribute__((noinline)) void fn_0084daa2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa573e4u;  /* 0084daa2 MOV EAX,0xa573e4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084daa7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084daab CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dab0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84daabu; recomp_jump(c, 0x84dab0u); return;
}
__attribute__((noinline)) void fn_0084dab0(X86 *RECOMP_CTX c) {
    {   /* 0084dab0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dab3 RET */
}
__attribute__((noinline)) void fn_0084dab4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa573d8u;  /* 0084dab4 MOV EAX,0xa573d8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dab9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dabd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dac2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dabdu; recomp_jump(c, 0x84dac2u); return;
}
__attribute__((noinline)) void fn_0084dac2(X86 *RECOMP_CTX c) {
    {   /* 0084dac2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dac5 RET */
}
__attribute__((noinline)) void fn_0084dac6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa573c8u;  /* 0084dac6 MOV EAX,0xa573c8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dacb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dacf CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dad4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dacfu; recomp_jump(c, 0x84dad4u); return;
}
__attribute__((noinline)) void fn_0084dad4(X86 *RECOMP_CTX c) {
    {   /* 0084dad4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dad7 RET */
}
__attribute__((noinline)) void fn_0084dad8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa573b8u;  /* 0084dad8 MOV EAX,0xa573b8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dadd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dae1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dae6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dae1u; recomp_jump(c, 0x84dae6u); return;
}
__attribute__((noinline)) void fn_0084dae6(X86 *RECOMP_CTX c) {
    {   /* 0084dae6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dae9 RET */
}
__attribute__((noinline)) void fn_0084daea(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa573a8u;  /* 0084daea MOV EAX,0xa573a8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084daef MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084daf3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84daf8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84daf3u; recomp_jump(c, 0x84daf8u); return;
}
__attribute__((noinline)) void fn_0084daf8(X86 *RECOMP_CTX c) {
    {   /* 0084daf8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dafb RET */
}
__attribute__((noinline)) void fn_0084dafc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5739cu;  /* 0084dafc MOV EAX,0xa5739c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084db01 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084db05 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84db0au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84db05u; recomp_jump(c, 0x84db0au); return;
}
__attribute__((noinline)) void fn_0084db0a(X86 *RECOMP_CTX c) {
    {   /* 0084db0a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084db0d RET */
}
__attribute__((noinline)) void fn_0084db0e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57390u;  /* 0084db0e MOV EAX,0xa57390 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084db13 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084db17 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84db1cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84db17u; recomp_jump(c, 0x84db1cu); return;
}
__attribute__((noinline)) void fn_0084db1c(X86 *RECOMP_CTX c) {
    {   /* 0084db1c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084db1f RET */
}
__attribute__((noinline)) void fn_0084db20(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57380u;  /* 0084db20 MOV EAX,0xa57380 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084db25 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084db29 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84db2eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84db29u; recomp_jump(c, 0x84db2eu); return;
}
__attribute__((noinline)) void fn_0084db2e(X86 *RECOMP_CTX c) {
    {   /* 0084db2e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084db31 RET */
}
__attribute__((noinline)) void fn_0084db32(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57370u;  /* 0084db32 MOV EAX,0xa57370 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084db37 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084db3b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84db40u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84db3bu; recomp_jump(c, 0x84db40u); return;
}
__attribute__((noinline)) void fn_0084db40(X86 *RECOMP_CTX c) {
    {   /* 0084db40 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084db43 RET */
}
__attribute__((noinline)) void fn_0084db44(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57360u;  /* 0084db44 MOV EAX,0xa57360 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084db49 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084db4d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84db52u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84db4du; recomp_jump(c, 0x84db52u); return;
}
__attribute__((noinline)) void fn_0084db52(X86 *RECOMP_CTX c) {
    {   /* 0084db52 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084db55 RET */
}
__attribute__((noinline)) void fn_0084db56(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57350u;  /* 0084db56 MOV EAX,0xa57350 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084db5b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084db5f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84db64u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84db5fu; recomp_jump(c, 0x84db64u); return;
}
__attribute__((noinline)) void fn_0084db64(X86 *RECOMP_CTX c) {
    {   /* 0084db64 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084db67 RET */
}
__attribute__((noinline)) void fn_0084db68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57340u;  /* 0084db68 MOV EAX,0xa57340 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084db6d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084db71 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84db76u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84db71u; recomp_jump(c, 0x84db76u); return;
}
__attribute__((noinline)) void fn_0084db76(X86 *RECOMP_CTX c) {
    {   /* 0084db76 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084db79 RET */
}
__attribute__((noinline)) void fn_0084db7a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57330u;  /* 0084db7a MOV EAX,0xa57330 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084db7f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084db83 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84db88u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84db83u; recomp_jump(c, 0x84db88u); return;
}
__attribute__((noinline)) void fn_0084db88(X86 *RECOMP_CTX c) {
    {   /* 0084db88 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084db8b RET */
}
__attribute__((noinline)) void fn_0084db8c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57320u;  /* 0084db8c MOV EAX,0xa57320 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084db91 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084db95 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84db9au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84db95u; recomp_jump(c, 0x84db9au); return;
}
__attribute__((noinline)) void fn_0084db9a(X86 *RECOMP_CTX c) {
    {   /* 0084db9a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084db9d RET */
}
__attribute__((noinline)) void fn_0084db9e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57310u;  /* 0084db9e MOV EAX,0xa57310 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dba3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dba7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dbacu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dba7u; recomp_jump(c, 0x84dbacu); return;
}
__attribute__((noinline)) void fn_0084dbac(X86 *RECOMP_CTX c) {
    {   /* 0084dbac ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dbaf RET */
}
__attribute__((noinline)) void fn_0084dbb0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57300u;  /* 0084dbb0 MOV EAX,0xa57300 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dbb5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dbb9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dbbeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dbb9u; recomp_jump(c, 0x84dbbeu); return;
}
__attribute__((noinline)) void fn_0084dbbe(X86 *RECOMP_CTX c) {
    {   /* 0084dbbe ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dbc1 RET */
}
__attribute__((noinline)) void fn_0084dbc2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa572f0u;  /* 0084dbc2 MOV EAX,0xa572f0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dbc7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dbcb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dbd0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dbcbu; recomp_jump(c, 0x84dbd0u); return;
}
__attribute__((noinline)) void fn_0084dbd0(X86 *RECOMP_CTX c) {
    {   /* 0084dbd0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dbd3 RET */
}
__attribute__((noinline)) void fn_0084dbd4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa572e0u;  /* 0084dbd4 MOV EAX,0xa572e0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dbd9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dbdd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dbe2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dbddu; recomp_jump(c, 0x84dbe2u); return;
}
__attribute__((noinline)) void fn_0084dbe2(X86 *RECOMP_CTX c) {
    {   /* 0084dbe2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dbe5 RET */
}
__attribute__((noinline)) void fn_0084dbe6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa572ccu;  /* 0084dbe6 MOV EAX,0xa572cc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dbeb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dbef CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dbf4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dbefu; recomp_jump(c, 0x84dbf4u); return;
}
__attribute__((noinline)) void fn_0084dbf4(X86 *RECOMP_CTX c) {
    {   /* 0084dbf4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dbf7 RET */
}
__attribute__((noinline)) void fn_0084dbf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa572bcu;  /* 0084dbf8 MOV EAX,0xa572bc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dbfd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dc01 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dc06u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dc01u; recomp_jump(c, 0x84dc06u); return;
}
__attribute__((noinline)) void fn_0084dc06(X86 *RECOMP_CTX c) {
    {   /* 0084dc06 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dc09 RET */
}
__attribute__((noinline)) void fn_0084dc0a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa572acu;  /* 0084dc0a MOV EAX,0xa572ac */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dc0f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dc13 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dc18u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dc13u; recomp_jump(c, 0x84dc18u); return;
}
__attribute__((noinline)) void fn_0084dc18(X86 *RECOMP_CTX c) {
    {   /* 0084dc18 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dc1b RET */
}
__attribute__((noinline)) void fn_0084dc1c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa572a0u;  /* 0084dc1c MOV EAX,0xa572a0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dc21 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dc25 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dc2au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dc25u; recomp_jump(c, 0x84dc2au); return;
}
__attribute__((noinline)) void fn_0084dc2a(X86 *RECOMP_CTX c) {
    {   /* 0084dc2a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dc2d RET */
}
__attribute__((noinline)) void fn_0084dc2e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57294u;  /* 0084dc2e MOV EAX,0xa57294 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dc33 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dc37 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dc3cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dc37u; recomp_jump(c, 0x84dc3cu); return;
}
__attribute__((noinline)) void fn_0084dc3c(X86 *RECOMP_CTX c) {
    {   /* 0084dc3c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dc3f RET */
}
__attribute__((noinline)) void fn_0084dc40(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57284u;  /* 0084dc40 MOV EAX,0xa57284 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dc45 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dc49 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dc4eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dc49u; recomp_jump(c, 0x84dc4eu); return;
}
__attribute__((noinline)) void fn_0084dc4e(X86 *RECOMP_CTX c) {
    {   /* 0084dc4e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dc51 RET */
}
__attribute__((noinline)) void fn_0084dc52(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57274u;  /* 0084dc52 MOV EAX,0xa57274 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dc57 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dc5b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dc60u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dc5bu; recomp_jump(c, 0x84dc60u); return;
}
__attribute__((noinline)) void fn_0084dc60(X86 *RECOMP_CTX c) {
    {   /* 0084dc60 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dc63 RET */
}
__attribute__((noinline)) void fn_0084dc64(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57264u;  /* 0084dc64 MOV EAX,0xa57264 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dc69 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dc6d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dc72u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dc6du; recomp_jump(c, 0x84dc72u); return;
}
__attribute__((noinline)) void fn_0084dc72(X86 *RECOMP_CTX c) {
    {   /* 0084dc72 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dc75 RET */
}
__attribute__((noinline)) void fn_0084dc76(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57258u;  /* 0084dc76 MOV EAX,0xa57258 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dc7b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dc7f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dc84u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dc7fu; recomp_jump(c, 0x84dc84u); return;
}
__attribute__((noinline)) void fn_0084dc84(X86 *RECOMP_CTX c) {
    {   /* 0084dc84 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dc87 RET */
}
__attribute__((noinline)) void fn_0084dc88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5724cu;  /* 0084dc88 MOV EAX,0xa5724c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dc8d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dc91 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dc96u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dc91u; recomp_jump(c, 0x84dc96u); return;
}
__attribute__((noinline)) void fn_0084dc96(X86 *RECOMP_CTX c) {
    {   /* 0084dc96 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dc99 RET */
}
__attribute__((noinline)) void fn_0084dc9a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5723cu;  /* 0084dc9a MOV EAX,0xa5723c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dc9f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dca3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dca8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dca3u; recomp_jump(c, 0x84dca8u); return;
}
__attribute__((noinline)) void fn_0084dca8(X86 *RECOMP_CTX c) {
    {   /* 0084dca8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dcab RET */
}
__attribute__((noinline)) void fn_0084dcac(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5722cu;  /* 0084dcac MOV EAX,0xa5722c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dcb1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dcb5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dcbau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dcb5u; recomp_jump(c, 0x84dcbau); return;
}
__attribute__((noinline)) void fn_0084dcba(X86 *RECOMP_CTX c) {
    {   /* 0084dcba ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dcbd RET */
}
__attribute__((noinline)) void fn_0084dcbe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5721cu;  /* 0084dcbe MOV EAX,0xa5721c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dcc3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dcc7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dcccu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dcc7u; recomp_jump(c, 0x84dcccu); return;
}
__attribute__((noinline)) void fn_0084dccc(X86 *RECOMP_CTX c) {
    {   /* 0084dccc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dccf RET */
}
__attribute__((noinline)) void fn_0084dcd0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5720cu;  /* 0084dcd0 MOV EAX,0xa5720c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dcd5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dcd9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dcdeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dcd9u; recomp_jump(c, 0x84dcdeu); return;
}
__attribute__((noinline)) void fn_0084dcde(X86 *RECOMP_CTX c) {
    {   /* 0084dcde ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dce1 RET */
}
__attribute__((noinline)) void fn_0084dce2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa571fcu;  /* 0084dce2 MOV EAX,0xa571fc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dce7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dceb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dcf0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dcebu; recomp_jump(c, 0x84dcf0u); return;
}
__attribute__((noinline)) void fn_0084dcf0(X86 *RECOMP_CTX c) {
    {   /* 0084dcf0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dcf3 RET */
}
__attribute__((noinline)) void fn_0084dcf4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa571ecu;  /* 0084dcf4 MOV EAX,0xa571ec */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dcf9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dcfd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dd02u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dcfdu; recomp_jump(c, 0x84dd02u); return;
}
__attribute__((noinline)) void fn_0084dd02(X86 *RECOMP_CTX c) {
    {   /* 0084dd02 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dd05 RET */
}
__attribute__((noinline)) void fn_0084dd06(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa571dcu;  /* 0084dd06 MOV EAX,0xa571dc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dd0b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dd0f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dd14u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dd0fu; recomp_jump(c, 0x84dd14u); return;
}
__attribute__((noinline)) void fn_0084dd14(X86 *RECOMP_CTX c) {
    {   /* 0084dd14 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dd17 RET */
}
__attribute__((noinline)) void fn_0084dd18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa571ccu;  /* 0084dd18 MOV EAX,0xa571cc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dd1d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dd21 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dd26u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dd21u; recomp_jump(c, 0x84dd26u); return;
}
__attribute__((noinline)) void fn_0084dd26(X86 *RECOMP_CTX c) {
    {   /* 0084dd26 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dd29 RET */
}
__attribute__((noinline)) void fn_0084dd2a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa571bcu;  /* 0084dd2a MOV EAX,0xa571bc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dd2f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dd33 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dd38u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dd33u; recomp_jump(c, 0x84dd38u); return;
}
__attribute__((noinline)) void fn_0084dd38(X86 *RECOMP_CTX c) {
    {   /* 0084dd38 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dd3b RET */
}
__attribute__((noinline)) void fn_0084dd3c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa571acu;  /* 0084dd3c MOV EAX,0xa571ac */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dd41 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dd45 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dd4au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dd45u; recomp_jump(c, 0x84dd4au); return;
}
__attribute__((noinline)) void fn_0084dd4a(X86 *RECOMP_CTX c) {
    {   /* 0084dd4a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dd4d RET */
}
__attribute__((noinline)) void fn_0084dd4e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57198u;  /* 0084dd4e MOV EAX,0xa57198 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dd53 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dd57 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dd5cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dd57u; recomp_jump(c, 0x84dd5cu); return;
}
__attribute__((noinline)) void fn_0084dd5c(X86 *RECOMP_CTX c) {
    {   /* 0084dd5c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dd5f RET */
}
__attribute__((noinline)) void fn_0084dd60(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57188u;  /* 0084dd60 MOV EAX,0xa57188 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dd65 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dd69 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dd6eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dd69u; recomp_jump(c, 0x84dd6eu); return;
}
__attribute__((noinline)) void fn_0084dd6e(X86 *RECOMP_CTX c) {
    {   /* 0084dd6e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dd71 RET */
}
__attribute__((noinline)) void fn_0084dd72(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57178u;  /* 0084dd72 MOV EAX,0xa57178 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dd77 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dd7b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dd80u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dd7bu; recomp_jump(c, 0x84dd80u); return;
}
__attribute__((noinline)) void fn_0084dd80(X86 *RECOMP_CTX c) {
    {   /* 0084dd80 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dd83 RET */
}
__attribute__((noinline)) void fn_0084dd84(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57168u;  /* 0084dd84 MOV EAX,0xa57168 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dd89 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dd8d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dd92u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dd8du; recomp_jump(c, 0x84dd92u); return;
}
__attribute__((noinline)) void fn_0084dd92(X86 *RECOMP_CTX c) {
    {   /* 0084dd92 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dd95 RET */
}
__attribute__((noinline)) void fn_0084dd96(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57154u;  /* 0084dd96 MOV EAX,0xa57154 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dd9b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dd9f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dda4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dd9fu; recomp_jump(c, 0x84dda4u); return;
}
__attribute__((noinline)) void fn_0084dda4(X86 *RECOMP_CTX c) {
    {   /* 0084dda4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dda7 RET */
}
__attribute__((noinline)) void fn_0084dda8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57140u;  /* 0084dda8 MOV EAX,0xa57140 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ddad MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ddb1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ddb6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ddb1u; recomp_jump(c, 0x84ddb6u); return;
}
__attribute__((noinline)) void fn_0084ddb6(X86 *RECOMP_CTX c) {
    {   /* 0084ddb6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ddb9 RET */
}
__attribute__((noinline)) void fn_0084ddba(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5712cu;  /* 0084ddba MOV EAX,0xa5712c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ddbf MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ddc3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ddc8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ddc3u; recomp_jump(c, 0x84ddc8u); return;
}
__attribute__((noinline)) void fn_0084ddc8(X86 *RECOMP_CTX c) {
    {   /* 0084ddc8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ddcb RET */
}
__attribute__((noinline)) void fn_0084ddcc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5711cu;  /* 0084ddcc MOV EAX,0xa5711c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ddd1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ddd5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dddau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ddd5u; recomp_jump(c, 0x84dddau); return;
}
__attribute__((noinline)) void fn_0084ddda(X86 *RECOMP_CTX c) {
    {   /* 0084ddda ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dddd RET */
}
__attribute__((noinline)) void fn_0084ddde(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5710cu;  /* 0084ddde MOV EAX,0xa5710c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dde3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dde7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ddecu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dde7u; recomp_jump(c, 0x84ddecu); return;
}
__attribute__((noinline)) void fn_0084ddec(X86 *RECOMP_CTX c) {
    {   /* 0084ddec ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ddef RET */
}
__attribute__((noinline)) void fn_0084ddf0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57100u;  /* 0084ddf0 MOV EAX,0xa57100 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ddf5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ddf9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ddfeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ddf9u; recomp_jump(c, 0x84ddfeu); return;
}
__attribute__((noinline)) void fn_0084ddfe(X86 *RECOMP_CTX c) {
    {   /* 0084ddfe ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084de01 RET */
}
__attribute__((noinline)) void fn_0084de02(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa570f4u;  /* 0084de02 MOV EAX,0xa570f4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084de07 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084de0b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84de10u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84de0bu; recomp_jump(c, 0x84de10u); return;
}
__attribute__((noinline)) void fn_0084de10(X86 *RECOMP_CTX c) {
    {   /* 0084de10 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084de13 RET */
}
__attribute__((noinline)) void fn_0084de14(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa570e8u;  /* 0084de14 MOV EAX,0xa570e8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084de19 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084de1d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84de22u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84de1du; recomp_jump(c, 0x84de22u); return;
}
__attribute__((noinline)) void fn_0084de22(X86 *RECOMP_CTX c) {
    {   /* 0084de22 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084de25 RET */
}
__attribute__((noinline)) void fn_0084de26(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa570d8u;  /* 0084de26 MOV EAX,0xa570d8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084de2b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084de2f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84de34u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84de2fu; recomp_jump(c, 0x84de34u); return;
}
__attribute__((noinline)) void fn_0084de34(X86 *RECOMP_CTX c) {
    {   /* 0084de34 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084de37 RET */
}
__attribute__((noinline)) void fn_0084de38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa570c8u;  /* 0084de38 MOV EAX,0xa570c8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084de3d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084de41 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84de46u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84de41u; recomp_jump(c, 0x84de46u); return;
}
__attribute__((noinline)) void fn_0084de46(X86 *RECOMP_CTX c) {
    {   /* 0084de46 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084de49 RET */
}
__attribute__((noinline)) void fn_0084de4a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa570b8u;  /* 0084de4a MOV EAX,0xa570b8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084de4f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084de53 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84de58u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84de53u; recomp_jump(c, 0x84de58u); return;
}
__attribute__((noinline)) void fn_0084de58(X86 *RECOMP_CTX c) {
    {   /* 0084de58 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084de5b RET */
}
__attribute__((noinline)) void fn_0084de5c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa570acu;  /* 0084de5c MOV EAX,0xa570ac */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084de61 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084de65 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84de6au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84de65u; recomp_jump(c, 0x84de6au); return;
}
__attribute__((noinline)) void fn_0084de6a(X86 *RECOMP_CTX c) {
    {   /* 0084de6a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084de6d RET */
}
__attribute__((noinline)) void fn_0084de6e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5709cu;  /* 0084de6e MOV EAX,0xa5709c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084de73 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084de77 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84de7cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84de77u; recomp_jump(c, 0x84de7cu); return;
}
__attribute__((noinline)) void fn_0084de7c(X86 *RECOMP_CTX c) {
    {   /* 0084de7c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084de7f RET */
}
__attribute__((noinline)) void fn_0084de80(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5708cu;  /* 0084de80 MOV EAX,0xa5708c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084de85 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084de89 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84de8eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84de89u; recomp_jump(c, 0x84de8eu); return;
}
__attribute__((noinline)) void fn_0084de8e(X86 *RECOMP_CTX c) {
    {   /* 0084de8e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084de91 RET */
}
__attribute__((noinline)) void fn_0084de92(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5707cu;  /* 0084de92 MOV EAX,0xa5707c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084de97 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084de9b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dea0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84de9bu; recomp_jump(c, 0x84dea0u); return;
}
__attribute__((noinline)) void fn_0084dea0(X86 *RECOMP_CTX c) {
    {   /* 0084dea0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dea3 RET */
}
__attribute__((noinline)) void fn_0084dea4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5706cu;  /* 0084dea4 MOV EAX,0xa5706c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dea9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dead CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84deb2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84deadu; recomp_jump(c, 0x84deb2u); return;
}
__attribute__((noinline)) void fn_0084deb2(X86 *RECOMP_CTX c) {
    {   /* 0084deb2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084deb5 RET */
}
__attribute__((noinline)) void fn_0084deb6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5705cu;  /* 0084deb6 MOV EAX,0xa5705c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084debb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084debf CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dec4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84debfu; recomp_jump(c, 0x84dec4u); return;
}
__attribute__((noinline)) void fn_0084dec4(X86 *RECOMP_CTX c) {
    {   /* 0084dec4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dec7 RET */
}
__attribute__((noinline)) void fn_0084dec8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5704cu;  /* 0084dec8 MOV EAX,0xa5704c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084decd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ded1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ded6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ded1u; recomp_jump(c, 0x84ded6u); return;
}
__attribute__((noinline)) void fn_0084ded6(X86 *RECOMP_CTX c) {
    {   /* 0084ded6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ded9 RET */
}
__attribute__((noinline)) void fn_0084deda(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5703cu;  /* 0084deda MOV EAX,0xa5703c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dedf MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dee3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dee8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dee3u; recomp_jump(c, 0x84dee8u); return;
}
__attribute__((noinline)) void fn_0084dee8(X86 *RECOMP_CTX c) {
    {   /* 0084dee8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084deeb RET */
}
__attribute__((noinline)) void fn_0084deec(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5702cu;  /* 0084deec MOV EAX,0xa5702c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084def1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084def5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84defau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84def5u; recomp_jump(c, 0x84defau); return;
}
__attribute__((noinline)) void fn_0084defa(X86 *RECOMP_CTX c) {
    {   /* 0084defa ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084defd RET */
}
__attribute__((noinline)) void fn_0084defe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5701cu;  /* 0084defe MOV EAX,0xa5701c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084df03 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084df07 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84df0cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84df07u; recomp_jump(c, 0x84df0cu); return;
}
__attribute__((noinline)) void fn_0084df0c(X86 *RECOMP_CTX c) {
    {   /* 0084df0c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084df0f RET */
}
__attribute__((noinline)) void fn_0084df10(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5700cu;  /* 0084df10 MOV EAX,0xa5700c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084df15 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084df19 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84df1eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84df19u; recomp_jump(c, 0x84df1eu); return;
}
__attribute__((noinline)) void fn_0084df1e(X86 *RECOMP_CTX c) {
    {   /* 0084df1e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084df21 RET */
}
__attribute__((noinline)) void fn_0084df22(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56ffcu;  /* 0084df22 MOV EAX,0xa56ffc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084df27 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084df2b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84df30u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84df2bu; recomp_jump(c, 0x84df30u); return;
}
__attribute__((noinline)) void fn_0084df30(X86 *RECOMP_CTX c) {
    {   /* 0084df30 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084df33 RET */
}
__attribute__((noinline)) void fn_0084df34(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56fe8u;  /* 0084df34 MOV EAX,0xa56fe8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084df39 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084df3d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84df42u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84df3du; recomp_jump(c, 0x84df42u); return;
}
__attribute__((noinline)) void fn_0084df42(X86 *RECOMP_CTX c) {
    {   /* 0084df42 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084df45 RET */
}
__attribute__((noinline)) void fn_0084df46(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56fd8u;  /* 0084df46 MOV EAX,0xa56fd8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084df4b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084df4f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84df54u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84df4fu; recomp_jump(c, 0x84df54u); return;
}
__attribute__((noinline)) void fn_0084df54(X86 *RECOMP_CTX c) {
    {   /* 0084df54 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084df57 RET */
}
__attribute__((noinline)) void fn_0084df58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56fc8u;  /* 0084df58 MOV EAX,0xa56fc8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084df5d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084df61 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84df66u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84df61u; recomp_jump(c, 0x84df66u); return;
}
__attribute__((noinline)) void fn_0084df66(X86 *RECOMP_CTX c) {
    {   /* 0084df66 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084df69 RET */
}
__attribute__((noinline)) void fn_0084df6a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56fb8u;  /* 0084df6a MOV EAX,0xa56fb8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084df6f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084df73 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84df78u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84df73u; recomp_jump(c, 0x84df78u); return;
}
__attribute__((noinline)) void fn_0084df78(X86 *RECOMP_CTX c) {
    {   /* 0084df78 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084df7b RET */
}
__attribute__((noinline)) void fn_0084df7c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56fa4u;  /* 0084df7c MOV EAX,0xa56fa4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084df81 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084df85 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84df8au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84df85u; recomp_jump(c, 0x84df8au); return;
}
__attribute__((noinline)) void fn_0084df8a(X86 *RECOMP_CTX c) {
    {   /* 0084df8a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084df8d RET */
}
__attribute__((noinline)) void fn_0084df8e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56f90u;  /* 0084df8e MOV EAX,0xa56f90 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084df93 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084df97 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84df9cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84df97u; recomp_jump(c, 0x84df9cu); return;
}
__attribute__((noinline)) void fn_0084df9c(X86 *RECOMP_CTX c) {
    {   /* 0084df9c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084df9f RET */
}
__attribute__((noinline)) void fn_0084dfa0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56f7cu;  /* 0084dfa0 MOV EAX,0xa56f7c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dfa5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dfa9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dfaeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dfa9u; recomp_jump(c, 0x84dfaeu); return;
}
__attribute__((noinline)) void fn_0084dfae(X86 *RECOMP_CTX c) {
    {   /* 0084dfae ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dfb1 RET */
}
__attribute__((noinline)) void fn_0084dfb2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56f6cu;  /* 0084dfb2 MOV EAX,0xa56f6c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dfb7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dfbb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dfc0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dfbbu; recomp_jump(c, 0x84dfc0u); return;
}
__attribute__((noinline)) void fn_0084dfc0(X86 *RECOMP_CTX c) {
    {   /* 0084dfc0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dfc3 RET */
}
__attribute__((noinline)) void fn_0084dfc4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56f60u;  /* 0084dfc4 MOV EAX,0xa56f60 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dfc9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dfcd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dfd2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dfcdu; recomp_jump(c, 0x84dfd2u); return;
}
__attribute__((noinline)) void fn_0084dfd2(X86 *RECOMP_CTX c) {
    {   /* 0084dfd2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dfd5 RET */
}
__attribute__((noinline)) void fn_0084dfd6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56f50u;  /* 0084dfd6 MOV EAX,0xa56f50 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dfdb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dfdf CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dfe4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dfdfu; recomp_jump(c, 0x84dfe4u); return;
}
__attribute__((noinline)) void fn_0084dfe4(X86 *RECOMP_CTX c) {
    {   /* 0084dfe4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dfe7 RET */
}
__attribute__((noinline)) void fn_0084dfe8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56f40u;  /* 0084dfe8 MOV EAX,0xa56f40 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dfed MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084dff1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84dff6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84dff1u; recomp_jump(c, 0x84dff6u); return;
}
__attribute__((noinline)) void fn_0084dff6(X86 *RECOMP_CTX c) {
    {   /* 0084dff6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084dff9 RET */
}
__attribute__((noinline)) void fn_0084dffa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56f30u;  /* 0084dffa MOV EAX,0xa56f30 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084dfff MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e003 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e008u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e003u; recomp_jump(c, 0x84e008u); return;
}
__attribute__((noinline)) void fn_0084e008(X86 *RECOMP_CTX c) {
    {   /* 0084e008 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e00b RET */
}
__attribute__((noinline)) void fn_0084e00c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56f20u;  /* 0084e00c MOV EAX,0xa56f20 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e011 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e015 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e01au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e015u; recomp_jump(c, 0x84e01au); return;
}
__attribute__((noinline)) void fn_0084e01a(X86 *RECOMP_CTX c) {
    {   /* 0084e01a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e01d RET */
}
__attribute__((noinline)) void fn_0084e01e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56f10u;  /* 0084e01e MOV EAX,0xa56f10 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e023 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e027 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e02cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e027u; recomp_jump(c, 0x84e02cu); return;
}
__attribute__((noinline)) void fn_0084e02c(X86 *RECOMP_CTX c) {
    {   /* 0084e02c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e02f RET */
}
__attribute__((noinline)) void fn_0084e030(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56f00u;  /* 0084e030 MOV EAX,0xa56f00 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e035 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e039 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e03eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e039u; recomp_jump(c, 0x84e03eu); return;
}
__attribute__((noinline)) void fn_0084e03e(X86 *RECOMP_CTX c) {
    {   /* 0084e03e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e041 RET */
}
__attribute__((noinline)) void fn_0084e042(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56ef0u;  /* 0084e042 MOV EAX,0xa56ef0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e047 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e04b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e050u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e04bu; recomp_jump(c, 0x84e050u); return;
}
__attribute__((noinline)) void fn_0084e050(X86 *RECOMP_CTX c) {
    {   /* 0084e050 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e053 RET */
}
__attribute__((noinline)) void fn_0084e054(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56ee0u;  /* 0084e054 MOV EAX,0xa56ee0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e059 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e05d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e062u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e05du; recomp_jump(c, 0x84e062u); return;
}
__attribute__((noinline)) void fn_0084e062(X86 *RECOMP_CTX c) {
    {   /* 0084e062 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e065 RET */
}
__attribute__((noinline)) void fn_0084e066(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56ed0u;  /* 0084e066 MOV EAX,0xa56ed0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e06b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e06f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e074u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e06fu; recomp_jump(c, 0x84e074u); return;
}
__attribute__((noinline)) void fn_0084e074(X86 *RECOMP_CTX c) {
    {   /* 0084e074 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e077 RET */
}
__attribute__((noinline)) void fn_0084e078(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56ec0u;  /* 0084e078 MOV EAX,0xa56ec0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e07d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e081 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e086u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e081u; recomp_jump(c, 0x84e086u); return;
}
__attribute__((noinline)) void fn_0084e086(X86 *RECOMP_CTX c) {
    {   /* 0084e086 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e089 RET */
}
__attribute__((noinline)) void fn_0084e08a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56eb0u;  /* 0084e08a MOV EAX,0xa56eb0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e08f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e093 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e098u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e093u; recomp_jump(c, 0x84e098u); return;
}
__attribute__((noinline)) void fn_0084e098(X86 *RECOMP_CTX c) {
    {   /* 0084e098 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e09b RET */
}
__attribute__((noinline)) void fn_0084e09c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56ea0u;  /* 0084e09c MOV EAX,0xa56ea0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e0a1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e0a5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e0aau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e0a5u; recomp_jump(c, 0x84e0aau); return;
}
__attribute__((noinline)) void fn_0084e0aa(X86 *RECOMP_CTX c) {
    {   /* 0084e0aa ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e0ad RET */
}
__attribute__((noinline)) void fn_0084e0ae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56e90u;  /* 0084e0ae MOV EAX,0xa56e90 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e0b3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e0b7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e0bcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e0b7u; recomp_jump(c, 0x84e0bcu); return;
}
__attribute__((noinline)) void fn_0084e0bc(X86 *RECOMP_CTX c) {
    {   /* 0084e0bc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e0bf RET */
}
__attribute__((noinline)) void fn_0084e0c0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56e80u;  /* 0084e0c0 MOV EAX,0xa56e80 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e0c5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e0c9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e0ceu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e0c9u; recomp_jump(c, 0x84e0ceu); return;
}
__attribute__((noinline)) void fn_0084e0ce(X86 *RECOMP_CTX c) {
    {   /* 0084e0ce ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e0d1 RET */
}
__attribute__((noinline)) void fn_0084e0d2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56e70u;  /* 0084e0d2 MOV EAX,0xa56e70 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e0d7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e0db CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e0e0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e0dbu; recomp_jump(c, 0x84e0e0u); return;
}
__attribute__((noinline)) void fn_0084e0e0(X86 *RECOMP_CTX c) {
    {   /* 0084e0e0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e0e3 RET */
}
__attribute__((noinline)) void fn_0084e0e4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56e5cu;  /* 0084e0e4 MOV EAX,0xa56e5c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e0e9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e0ed CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e0f2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e0edu; recomp_jump(c, 0x84e0f2u); return;
}
__attribute__((noinline)) void fn_0084e0f2(X86 *RECOMP_CTX c) {
    {   /* 0084e0f2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e0f5 RET */
}
__attribute__((noinline)) void fn_0084e0f6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56e48u;  /* 0084e0f6 MOV EAX,0xa56e48 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e0fb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e0ff CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e104u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e0ffu; recomp_jump(c, 0x84e104u); return;
}
__attribute__((noinline)) void fn_0084e104(X86 *RECOMP_CTX c) {
    {   /* 0084e104 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e107 RET */
}
__attribute__((noinline)) void fn_0084e108(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56e34u;  /* 0084e108 MOV EAX,0xa56e34 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e10d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e111 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e116u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e111u; recomp_jump(c, 0x84e116u); return;
}
__attribute__((noinline)) void fn_0084e116(X86 *RECOMP_CTX c) {
    {   /* 0084e116 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e119 RET */
}
__attribute__((noinline)) void fn_0084e11a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56e24u;  /* 0084e11a MOV EAX,0xa56e24 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e11f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e123 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e128u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e123u; recomp_jump(c, 0x84e128u); return;
}
__attribute__((noinline)) void fn_0084e128(X86 *RECOMP_CTX c) {
    {   /* 0084e128 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e12b RET */
}
__attribute__((noinline)) void fn_0084e12c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56e10u;  /* 0084e12c MOV EAX,0xa56e10 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e131 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e135 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e13au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e135u; recomp_jump(c, 0x84e13au); return;
}
__attribute__((noinline)) void fn_0084e13a(X86 *RECOMP_CTX c) {
    {   /* 0084e13a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e13d RET */
}
__attribute__((noinline)) void fn_0084e13e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56dfcu;  /* 0084e13e MOV EAX,0xa56dfc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e143 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e147 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e14cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e147u; recomp_jump(c, 0x84e14cu); return;
}
__attribute__((noinline)) void fn_0084e14c(X86 *RECOMP_CTX c) {
    {   /* 0084e14c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e14f RET */
}
__attribute__((noinline)) void fn_0084e150(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56de8u;  /* 0084e150 MOV EAX,0xa56de8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e155 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e159 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e15eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e159u; recomp_jump(c, 0x84e15eu); return;
}
__attribute__((noinline)) void fn_0084e15e(X86 *RECOMP_CTX c) {
    {   /* 0084e15e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e161 RET */
}
__attribute__((noinline)) void fn_0084e162(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56dd4u;  /* 0084e162 MOV EAX,0xa56dd4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e167 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e16b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e170u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e16bu; recomp_jump(c, 0x84e170u); return;
}
__attribute__((noinline)) void fn_0084e170(X86 *RECOMP_CTX c) {
    {   /* 0084e170 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e173 RET */
}
__attribute__((noinline)) void fn_0084e174(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56dc0u;  /* 0084e174 MOV EAX,0xa56dc0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e179 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e17d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e182u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e17du; recomp_jump(c, 0x84e182u); return;
}
__attribute__((noinline)) void fn_0084e182(X86 *RECOMP_CTX c) {
    {   /* 0084e182 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e185 RET */
}
__attribute__((noinline)) void fn_0084e186(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56dacu;  /* 0084e186 MOV EAX,0xa56dac */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e18b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e18f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e194u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e18fu; recomp_jump(c, 0x84e194u); return;
}
__attribute__((noinline)) void fn_0084e194(X86 *RECOMP_CTX c) {
    {   /* 0084e194 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e197 RET */
}
__attribute__((noinline)) void fn_0084e198(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56d98u;  /* 0084e198 MOV EAX,0xa56d98 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e19d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e1a1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e1a6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e1a1u; recomp_jump(c, 0x84e1a6u); return;
}
__attribute__((noinline)) void fn_0084e1a6(X86 *RECOMP_CTX c) {
    {   /* 0084e1a6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e1a9 RET */
}
__attribute__((noinline)) void fn_0084e1aa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56d84u;  /* 0084e1aa MOV EAX,0xa56d84 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e1af MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e1b3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e1b8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e1b3u; recomp_jump(c, 0x84e1b8u); return;
}
__attribute__((noinline)) void fn_0084e1b8(X86 *RECOMP_CTX c) {
    {   /* 0084e1b8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e1bb RET */
}
__attribute__((noinline)) void fn_0084e1bc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56d74u;  /* 0084e1bc MOV EAX,0xa56d74 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e1c1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e1c5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e1cau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e1c5u; recomp_jump(c, 0x84e1cau); return;
}
__attribute__((noinline)) void fn_0084e1ca(X86 *RECOMP_CTX c) {
    {   /* 0084e1ca ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e1cd RET */
}
__attribute__((noinline)) void fn_0084e1ce(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56d64u;  /* 0084e1ce MOV EAX,0xa56d64 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e1d3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e1d7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e1dcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e1d7u; recomp_jump(c, 0x84e1dcu); return;
}
__attribute__((noinline)) void fn_0084e1dc(X86 *RECOMP_CTX c) {
    {   /* 0084e1dc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e1df RET */
}
__attribute__((noinline)) void fn_0084e1e0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56d50u;  /* 0084e1e0 MOV EAX,0xa56d50 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e1e5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e1e9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e1eeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e1e9u; recomp_jump(c, 0x84e1eeu); return;
}
__attribute__((noinline)) void fn_0084e1ee(X86 *RECOMP_CTX c) {
    {   /* 0084e1ee ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e1f1 RET */
}
__attribute__((noinline)) void fn_0084e1f2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56d3cu;  /* 0084e1f2 MOV EAX,0xa56d3c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e1f7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e1fb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e200u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e1fbu; recomp_jump(c, 0x84e200u); return;
}
__attribute__((noinline)) void fn_0084e200(X86 *RECOMP_CTX c) {
    {   /* 0084e200 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e203 RET */
}
__attribute__((noinline)) void fn_0084e204(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56d28u;  /* 0084e204 MOV EAX,0xa56d28 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e209 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e20d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e212u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e20du; recomp_jump(c, 0x84e212u); return;
}
__attribute__((noinline)) void fn_0084e212(X86 *RECOMP_CTX c) {
    {   /* 0084e212 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e215 RET */
}
__attribute__((noinline)) void fn_0084e216(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56d14u;  /* 0084e216 MOV EAX,0xa56d14 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e21b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e21f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e224u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e21fu; recomp_jump(c, 0x84e224u); return;
}
__attribute__((noinline)) void fn_0084e224(X86 *RECOMP_CTX c) {
    {   /* 0084e224 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e227 RET */
}
__attribute__((noinline)) void fn_0084e228(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56d04u;  /* 0084e228 MOV EAX,0xa56d04 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e22d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e231 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e236u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e231u; recomp_jump(c, 0x84e236u); return;
}
__attribute__((noinline)) void fn_0084e236(X86 *RECOMP_CTX c) {
    {   /* 0084e236 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e239 RET */
}
__attribute__((noinline)) void fn_0084e23a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56cf0u;  /* 0084e23a MOV EAX,0xa56cf0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e23f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e243 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e248u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e243u; recomp_jump(c, 0x84e248u); return;
}
__attribute__((noinline)) void fn_0084e248(X86 *RECOMP_CTX c) {
    {   /* 0084e248 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e24b RET */
}
__attribute__((noinline)) void fn_0084e24c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56cdcu;  /* 0084e24c MOV EAX,0xa56cdc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e251 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e255 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e25au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e255u; recomp_jump(c, 0x84e25au); return;
}
__attribute__((noinline)) void fn_0084e25a(X86 *RECOMP_CTX c) {
    {   /* 0084e25a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e25d RET */
}
__attribute__((noinline)) void fn_0084e25e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56cc8u;  /* 0084e25e MOV EAX,0xa56cc8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e263 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e267 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e26cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e267u; recomp_jump(c, 0x84e26cu); return;
}
__attribute__((noinline)) void fn_0084e26c(X86 *RECOMP_CTX c) {
    {   /* 0084e26c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e26f RET */
}
__attribute__((noinline)) void fn_0084e270(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56cb4u;  /* 0084e270 MOV EAX,0xa56cb4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e275 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e279 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e27eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e279u; recomp_jump(c, 0x84e27eu); return;
}
__attribute__((noinline)) void fn_0084e27e(X86 *RECOMP_CTX c) {
    {   /* 0084e27e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e281 RET */
}
__attribute__((noinline)) void fn_0084e282(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56ca0u;  /* 0084e282 MOV EAX,0xa56ca0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e287 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e28b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e290u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e28bu; recomp_jump(c, 0x84e290u); return;
}
__attribute__((noinline)) void fn_0084e290(X86 *RECOMP_CTX c) {
    {   /* 0084e290 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e293 RET */
}
__attribute__((noinline)) void fn_0084e294(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56c8cu;  /* 0084e294 MOV EAX,0xa56c8c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e299 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e29d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e2a2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e29du; recomp_jump(c, 0x84e2a2u); return;
}
__attribute__((noinline)) void fn_0084e2a2(X86 *RECOMP_CTX c) {
    {   /* 0084e2a2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e2a5 RET */
}
__attribute__((noinline)) void fn_0084e2a6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56c78u;  /* 0084e2a6 MOV EAX,0xa56c78 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e2ab MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e2af CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e2b4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e2afu; recomp_jump(c, 0x84e2b4u); return;
}
__attribute__((noinline)) void fn_0084e2b4(X86 *RECOMP_CTX c) {
    {   /* 0084e2b4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e2b7 RET */
}
__attribute__((noinline)) void fn_0084e2b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56c60u;  /* 0084e2b8 MOV EAX,0xa56c60 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e2bd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e2c1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e2c6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e2c1u; recomp_jump(c, 0x84e2c6u); return;
}
__attribute__((noinline)) void fn_0084e2c6(X86 *RECOMP_CTX c) {
    {   /* 0084e2c6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e2c9 RET */
}
__attribute__((noinline)) void fn_0084e2ca(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56c48u;  /* 0084e2ca MOV EAX,0xa56c48 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e2cf MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e2d3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e2d8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e2d3u; recomp_jump(c, 0x84e2d8u); return;
}
__attribute__((noinline)) void fn_0084e2d8(X86 *RECOMP_CTX c) {
    {   /* 0084e2d8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e2db RET */
}
__attribute__((noinline)) void fn_0084e2dc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56c30u;  /* 0084e2dc MOV EAX,0xa56c30 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e2e1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e2e5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e2eau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e2e5u; recomp_jump(c, 0x84e2eau); return;
}
__attribute__((noinline)) void fn_0084e2ea(X86 *RECOMP_CTX c) {
    {   /* 0084e2ea ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e2ed RET */
}
__attribute__((noinline)) void fn_0084e2ee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56c18u;  /* 0084e2ee MOV EAX,0xa56c18 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e2f3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e2f7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e2fcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e2f7u; recomp_jump(c, 0x84e2fcu); return;
}
__attribute__((noinline)) void fn_0084e2fc(X86 *RECOMP_CTX c) {
    {   /* 0084e2fc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e2ff RET */
}
__attribute__((noinline)) void fn_0084e300(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56c00u;  /* 0084e300 MOV EAX,0xa56c00 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e305 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e309 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e30eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e309u; recomp_jump(c, 0x84e30eu); return;
}
__attribute__((noinline)) void fn_0084e30e(X86 *RECOMP_CTX c) {
    {   /* 0084e30e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e311 RET */
}
__attribute__((noinline)) void fn_0084e312(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56be8u;  /* 0084e312 MOV EAX,0xa56be8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e317 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e31b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e320u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e31bu; recomp_jump(c, 0x84e320u); return;
}
__attribute__((noinline)) void fn_0084e320(X86 *RECOMP_CTX c) {
    {   /* 0084e320 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e323 RET */
}
__attribute__((noinline)) void fn_0084e324(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56bd8u;  /* 0084e324 MOV EAX,0xa56bd8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e329 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e32d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e332u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e32du; recomp_jump(c, 0x84e332u); return;
}
__attribute__((noinline)) void fn_0084e332(X86 *RECOMP_CTX c) {
    {   /* 0084e332 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e335 RET */
}
__attribute__((noinline)) void fn_0084e336(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56bc4u;  /* 0084e336 MOV EAX,0xa56bc4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e33b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e33f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e344u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e33fu; recomp_jump(c, 0x84e344u); return;
}
__attribute__((noinline)) void fn_0084e344(X86 *RECOMP_CTX c) {
    {   /* 0084e344 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e347 RET */
}
__attribute__((noinline)) void fn_0084e348(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56bb0u;  /* 0084e348 MOV EAX,0xa56bb0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e34d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e351 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e356u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e351u; recomp_jump(c, 0x84e356u); return;
}
__attribute__((noinline)) void fn_0084e356(X86 *RECOMP_CTX c) {
    {   /* 0084e356 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e359 RET */
}
__attribute__((noinline)) void fn_0084e35a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56b9cu;  /* 0084e35a MOV EAX,0xa56b9c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e35f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e363 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e368u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e363u; recomp_jump(c, 0x84e368u); return;
}
__attribute__((noinline)) void fn_0084e368(X86 *RECOMP_CTX c) {
    {   /* 0084e368 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e36b RET */
}
__attribute__((noinline)) void fn_0084e36c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56b88u;  /* 0084e36c MOV EAX,0xa56b88 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e371 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e375 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e37au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e375u; recomp_jump(c, 0x84e37au); return;
}
__attribute__((noinline)) void fn_0084e37a(X86 *RECOMP_CTX c) {
    {   /* 0084e37a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e37d RET */
}
__attribute__((noinline)) void fn_0084e37e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56b74u;  /* 0084e37e MOV EAX,0xa56b74 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e383 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e387 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e38cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e387u; recomp_jump(c, 0x84e38cu); return;
}
__attribute__((noinline)) void fn_0084e38c(X86 *RECOMP_CTX c) {
    {   /* 0084e38c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e38f RET */
}
__attribute__((noinline)) void fn_0084e390(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56b60u;  /* 0084e390 MOV EAX,0xa56b60 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e395 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e399 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e39eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e399u; recomp_jump(c, 0x84e39eu); return;
}
__attribute__((noinline)) void fn_0084e39e(X86 *RECOMP_CTX c) {
    {   /* 0084e39e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e3a1 RET */
}
__attribute__((noinline)) void fn_0084e3a2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56b4cu;  /* 0084e3a2 MOV EAX,0xa56b4c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e3a7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e3ab CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e3b0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e3abu; recomp_jump(c, 0x84e3b0u); return;
}
__attribute__((noinline)) void fn_0084e3b0(X86 *RECOMP_CTX c) {
    {   /* 0084e3b0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e3b3 RET */
}
__attribute__((noinline)) void fn_0084e3b4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56b34u;  /* 0084e3b4 MOV EAX,0xa56b34 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e3b9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e3bd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e3c2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e3bdu; recomp_jump(c, 0x84e3c2u); return;
}
__attribute__((noinline)) void fn_0084e3c2(X86 *RECOMP_CTX c) {
    {   /* 0084e3c2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e3c5 RET */
}
__attribute__((noinline)) void fn_0084e3c6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56b1cu;  /* 0084e3c6 MOV EAX,0xa56b1c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e3cb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e3cf CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e3d4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e3cfu; recomp_jump(c, 0x84e3d4u); return;
}
__attribute__((noinline)) void fn_0084e3d4(X86 *RECOMP_CTX c) {
    {   /* 0084e3d4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e3d7 RET */
}
__attribute__((noinline)) void fn_0084e3d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56b04u;  /* 0084e3d8 MOV EAX,0xa56b04 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e3dd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e3e1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e3e6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e3e1u; recomp_jump(c, 0x84e3e6u); return;
}
__attribute__((noinline)) void fn_0084e3e6(X86 *RECOMP_CTX c) {
    {   /* 0084e3e6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e3e9 RET */
}
__attribute__((noinline)) void fn_0084e3ea(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56aecu;  /* 0084e3ea MOV EAX,0xa56aec */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e3ef MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e3f3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e3f8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e3f3u; recomp_jump(c, 0x84e3f8u); return;
}
__attribute__((noinline)) void fn_0084e3f8(X86 *RECOMP_CTX c) {
    {   /* 0084e3f8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e3fb RET */
}
__attribute__((noinline)) void fn_0084e3fc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56ad4u;  /* 0084e3fc MOV EAX,0xa56ad4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e401 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e405 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e40au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e405u; recomp_jump(c, 0x84e40au); return;
}
__attribute__((noinline)) void fn_0084e40a(X86 *RECOMP_CTX c) {
    {   /* 0084e40a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e40d RET */
}
__attribute__((noinline)) void fn_0084e40e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56abcu;  /* 0084e40e MOV EAX,0xa56abc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e413 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e417 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e41cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e417u; recomp_jump(c, 0x84e41cu); return;
}
__attribute__((noinline)) void fn_0084e41c(X86 *RECOMP_CTX c) {
    {   /* 0084e41c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e41f RET */
}
__attribute__((noinline)) void fn_0084e420(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56aacu;  /* 0084e420 MOV EAX,0xa56aac */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e425 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e429 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e42eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e429u; recomp_jump(c, 0x84e42eu); return;
}
__attribute__((noinline)) void fn_0084e42e(X86 *RECOMP_CTX c) {
    {   /* 0084e42e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e431 RET */
}
__attribute__((noinline)) void fn_0084e432(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56a9cu;  /* 0084e432 MOV EAX,0xa56a9c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e437 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e43b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e440u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e43bu; recomp_jump(c, 0x84e440u); return;
}
__attribute__((noinline)) void fn_0084e440(X86 *RECOMP_CTX c) {
    {   /* 0084e440 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e443 RET */
}
__attribute__((noinline)) void fn_0084e444(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56a8cu;  /* 0084e444 MOV EAX,0xa56a8c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e449 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e44d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e452u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e44du; recomp_jump(c, 0x84e452u); return;
}
__attribute__((noinline)) void fn_0084e452(X86 *RECOMP_CTX c) {
    {   /* 0084e452 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e455 RET */
}
__attribute__((noinline)) void fn_0084e456(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56a7cu;  /* 0084e456 MOV EAX,0xa56a7c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e45b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e45f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e464u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e45fu; recomp_jump(c, 0x84e464u); return;
}
__attribute__((noinline)) void fn_0084e464(X86 *RECOMP_CTX c) {
    {   /* 0084e464 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e467 RET */
}
__attribute__((noinline)) void fn_0084e468(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56a6cu;  /* 0084e468 MOV EAX,0xa56a6c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e46d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e471 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e476u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e471u; recomp_jump(c, 0x84e476u); return;
}
__attribute__((noinline)) void fn_0084e476(X86 *RECOMP_CTX c) {
    {   /* 0084e476 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e479 RET */
}
__attribute__((noinline)) void fn_0084e47a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56a58u;  /* 0084e47a MOV EAX,0xa56a58 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e47f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e483 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e488u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e483u; recomp_jump(c, 0x84e488u); return;
}
__attribute__((noinline)) void fn_0084e488(X86 *RECOMP_CTX c) {
    {   /* 0084e488 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e48b RET */
}
__attribute__((noinline)) void fn_0084e48c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56a44u;  /* 0084e48c MOV EAX,0xa56a44 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e491 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e495 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e49au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e495u; recomp_jump(c, 0x84e49au); return;
}
__attribute__((noinline)) void fn_0084e49a(X86 *RECOMP_CTX c) {
    {   /* 0084e49a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e49d RET */
}
__attribute__((noinline)) void fn_0084e49e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56a34u;  /* 0084e49e MOV EAX,0xa56a34 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e4a3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e4a7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e4acu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e4a7u; recomp_jump(c, 0x84e4acu); return;
}
__attribute__((noinline)) void fn_0084e4ac(X86 *RECOMP_CTX c) {
    {   /* 0084e4ac ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e4af RET */
}
__attribute__((noinline)) void fn_0084e4b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56a24u;  /* 0084e4b0 MOV EAX,0xa56a24 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e4b5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e4b9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e4beu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e4b9u; recomp_jump(c, 0x84e4beu); return;
}
__attribute__((noinline)) void fn_0084e4be(X86 *RECOMP_CTX c) {
    {   /* 0084e4be ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e4c1 RET */
}
__attribute__((noinline)) void fn_0084e4c2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56a14u;  /* 0084e4c2 MOV EAX,0xa56a14 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e4c7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e4cb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e4d0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e4cbu; recomp_jump(c, 0x84e4d0u); return;
}
__attribute__((noinline)) void fn_0084e4d0(X86 *RECOMP_CTX c) {
    {   /* 0084e4d0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e4d3 RET */
}
__attribute__((noinline)) void fn_0084e4d4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56a00u;  /* 0084e4d4 MOV EAX,0xa56a00 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e4d9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e4dd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e4e2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e4ddu; recomp_jump(c, 0x84e4e2u); return;
}
__attribute__((noinline)) void fn_0084e4e2(X86 *RECOMP_CTX c) {
    {   /* 0084e4e2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e4e5 RET */
}
__attribute__((noinline)) void fn_0084e4e6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa569ecu;  /* 0084e4e6 MOV EAX,0xa569ec */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e4eb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e4ef CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e4f4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e4efu; recomp_jump(c, 0x84e4f4u); return;
}
__attribute__((noinline)) void fn_0084e4f4(X86 *RECOMP_CTX c) {
    {   /* 0084e4f4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e4f7 RET */
}
__attribute__((noinline)) void fn_0084e4f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa569dcu;  /* 0084e4f8 MOV EAX,0xa569dc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e4fd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e501 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e506u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e501u; recomp_jump(c, 0x84e506u); return;
}
__attribute__((noinline)) void fn_0084e506(X86 *RECOMP_CTX c) {
    {   /* 0084e506 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e509 RET */
}
__attribute__((noinline)) void fn_0084e50a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa569c8u;  /* 0084e50a MOV EAX,0xa569c8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e50f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e513 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e518u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e513u; recomp_jump(c, 0x84e518u); return;
}
__attribute__((noinline)) void fn_0084e518(X86 *RECOMP_CTX c) {
    {   /* 0084e518 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e51b RET */
}
__attribute__((noinline)) void fn_0084e51c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa569b4u;  /* 0084e51c MOV EAX,0xa569b4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e521 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e525 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e52au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e525u; recomp_jump(c, 0x84e52au); return;
}
__attribute__((noinline)) void fn_0084e52a(X86 *RECOMP_CTX c) {
    {   /* 0084e52a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e52d RET */
}
__attribute__((noinline)) void fn_0084e52e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa569a0u;  /* 0084e52e MOV EAX,0xa569a0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e533 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e537 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e53cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e537u; recomp_jump(c, 0x84e53cu); return;
}
__attribute__((noinline)) void fn_0084e53c(X86 *RECOMP_CTX c) {
    {   /* 0084e53c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e53f RET */
}
__attribute__((noinline)) void fn_0084e540(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56988u;  /* 0084e540 MOV EAX,0xa56988 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e545 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e549 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e54eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e549u; recomp_jump(c, 0x84e54eu); return;
}
__attribute__((noinline)) void fn_0084e54e(X86 *RECOMP_CTX c) {
    {   /* 0084e54e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e551 RET */
}
__attribute__((noinline)) void fn_0084e552(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56970u;  /* 0084e552 MOV EAX,0xa56970 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e557 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e55b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e560u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e55bu; recomp_jump(c, 0x84e560u); return;
}
__attribute__((noinline)) void fn_0084e560(X86 *RECOMP_CTX c) {
    {   /* 0084e560 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e563 RET */
}
__attribute__((noinline)) void fn_0084e564(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56958u;  /* 0084e564 MOV EAX,0xa56958 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e569 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e56d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e572u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e56du; recomp_jump(c, 0x84e572u); return;
}
__attribute__((noinline)) void fn_0084e572(X86 *RECOMP_CTX c) {
    {   /* 0084e572 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e575 RET */
}
__attribute__((noinline)) void fn_0084e576(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56940u;  /* 0084e576 MOV EAX,0xa56940 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e57b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e57f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e584u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e57fu; recomp_jump(c, 0x84e584u); return;
}
__attribute__((noinline)) void fn_0084e584(X86 *RECOMP_CTX c) {
    {   /* 0084e584 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e587 RET */
}
__attribute__((noinline)) void fn_0084e588(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56928u;  /* 0084e588 MOV EAX,0xa56928 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e58d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e591 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e596u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e591u; recomp_jump(c, 0x84e596u); return;
}
__attribute__((noinline)) void fn_0084e596(X86 *RECOMP_CTX c) {
    {   /* 0084e596 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e599 RET */
}
__attribute__((noinline)) void fn_0084e59a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56910u;  /* 0084e59a MOV EAX,0xa56910 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e59f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e5a3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e5a8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e5a3u; recomp_jump(c, 0x84e5a8u); return;
}
__attribute__((noinline)) void fn_0084e5a8(X86 *RECOMP_CTX c) {
    {   /* 0084e5a8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e5ab RET */
}
__attribute__((noinline)) void fn_0084e5ac(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa568f8u;  /* 0084e5ac MOV EAX,0xa568f8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e5b1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e5b5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e5bau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e5b5u; recomp_jump(c, 0x84e5bau); return;
}
__attribute__((noinline)) void fn_0084e5ba(X86 *RECOMP_CTX c) {
    {   /* 0084e5ba ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e5bd RET */
}
__attribute__((noinline)) void fn_0084e5be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa568dcu;  /* 0084e5be MOV EAX,0xa568dc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e5c3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e5c7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e5ccu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e5c7u; recomp_jump(c, 0x84e5ccu); return;
}
__attribute__((noinline)) void fn_0084e5cc(X86 *RECOMP_CTX c) {
    {   /* 0084e5cc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e5cf RET */
}
__attribute__((noinline)) void fn_0084e5d0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa568c0u;  /* 0084e5d0 MOV EAX,0xa568c0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e5d5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e5d9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e5deu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e5d9u; recomp_jump(c, 0x84e5deu); return;
}
__attribute__((noinline)) void fn_0084e5de(X86 *RECOMP_CTX c) {
    {   /* 0084e5de ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e5e1 RET */
}
__attribute__((noinline)) void fn_0084e5e2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa568a4u;  /* 0084e5e2 MOV EAX,0xa568a4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e5e7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e5eb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e5f0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e5ebu; recomp_jump(c, 0x84e5f0u); return;
}
__attribute__((noinline)) void fn_0084e5f0(X86 *RECOMP_CTX c) {
    {   /* 0084e5f0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e5f3 RET */
}
__attribute__((noinline)) void fn_0084e5f4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56888u;  /* 0084e5f4 MOV EAX,0xa56888 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e5f9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e5fd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e602u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e5fdu; recomp_jump(c, 0x84e602u); return;
}
__attribute__((noinline)) void fn_0084e602(X86 *RECOMP_CTX c) {
    {   /* 0084e602 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e605 RET */
}
__attribute__((noinline)) void fn_0084e606(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5686cu;  /* 0084e606 MOV EAX,0xa5686c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e60b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e60f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e614u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e60fu; recomp_jump(c, 0x84e614u); return;
}
__attribute__((noinline)) void fn_0084e614(X86 *RECOMP_CTX c) {
    {   /* 0084e614 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e617 RET */
}
__attribute__((noinline)) void fn_0084e618(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56850u;  /* 0084e618 MOV EAX,0xa56850 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e61d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e621 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e626u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e621u; recomp_jump(c, 0x84e626u); return;
}
__attribute__((noinline)) void fn_0084e626(X86 *RECOMP_CTX c) {
    {   /* 0084e626 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e629 RET */
}
__attribute__((noinline)) void fn_0084e62a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5683cu;  /* 0084e62a MOV EAX,0xa5683c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e62f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e633 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e638u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e633u; recomp_jump(c, 0x84e638u); return;
}
__attribute__((noinline)) void fn_0084e638(X86 *RECOMP_CTX c) {
    {   /* 0084e638 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e63b RET */
}
__attribute__((noinline)) void fn_0084e63c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56824u;  /* 0084e63c MOV EAX,0xa56824 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e641 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e645 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e64au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e645u; recomp_jump(c, 0x84e64au); return;
}
__attribute__((noinline)) void fn_0084e64a(X86 *RECOMP_CTX c) {
    {   /* 0084e64a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e64d RET */
}
__attribute__((noinline)) void fn_0084e64e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5680cu;  /* 0084e64e MOV EAX,0xa5680c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e653 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e657 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e65cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e657u; recomp_jump(c, 0x84e65cu); return;
}
__attribute__((noinline)) void fn_0084e65c(X86 *RECOMP_CTX c) {
    {   /* 0084e65c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e65f RET */
}
__attribute__((noinline)) void fn_0084e660(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa567f4u;  /* 0084e660 MOV EAX,0xa567f4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e665 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e669 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e66eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e669u; recomp_jump(c, 0x84e66eu); return;
}
__attribute__((noinline)) void fn_0084e66e(X86 *RECOMP_CTX c) {
    {   /* 0084e66e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e671 RET */
}
__attribute__((noinline)) void fn_0084e672(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa567dcu;  /* 0084e672 MOV EAX,0xa567dc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e677 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e67b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e680u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e67bu; recomp_jump(c, 0x84e680u); return;
}
__attribute__((noinline)) void fn_0084e680(X86 *RECOMP_CTX c) {
    {   /* 0084e680 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e683 RET */
}
__attribute__((noinline)) void fn_0084e684(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa567c4u;  /* 0084e684 MOV EAX,0xa567c4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e689 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e68d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e692u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e68du; recomp_jump(c, 0x84e692u); return;
}
__attribute__((noinline)) void fn_0084e692(X86 *RECOMP_CTX c) {
    {   /* 0084e692 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e695 RET */
}
__attribute__((noinline)) void fn_0084e696(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa567acu;  /* 0084e696 MOV EAX,0xa567ac */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e69b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e69f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e6a4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e69fu; recomp_jump(c, 0x84e6a4u); return;
}
__attribute__((noinline)) void fn_0084e6a4(X86 *RECOMP_CTX c) {
    {   /* 0084e6a4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e6a7 RET */
}
__attribute__((noinline)) void fn_0084e6a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5679cu;  /* 0084e6a8 MOV EAX,0xa5679c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e6ad MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e6b1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e6b6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e6b1u; recomp_jump(c, 0x84e6b6u); return;
}
__attribute__((noinline)) void fn_0084e6b6(X86 *RECOMP_CTX c) {
    {   /* 0084e6b6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e6b9 RET */
}
__attribute__((noinline)) void fn_0084e6ba(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5678cu;  /* 0084e6ba MOV EAX,0xa5678c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e6bf MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e6c3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e6c8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e6c3u; recomp_jump(c, 0x84e6c8u); return;
}
__attribute__((noinline)) void fn_0084e6c8(X86 *RECOMP_CTX c) {
    {   /* 0084e6c8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e6cb RET */
}
__attribute__((noinline)) void fn_0084e6cc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5677cu;  /* 0084e6cc MOV EAX,0xa5677c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e6d1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e6d5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e6dau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e6d5u; recomp_jump(c, 0x84e6dau); return;
}
__attribute__((noinline)) void fn_0084e6da(X86 *RECOMP_CTX c) {
    {   /* 0084e6da ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e6dd RET */
}
__attribute__((noinline)) void fn_0084e6de(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56768u;  /* 0084e6de MOV EAX,0xa56768 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e6e3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e6e7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e6ecu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e6e7u; recomp_jump(c, 0x84e6ecu); return;
}
__attribute__((noinline)) void fn_0084e6ec(X86 *RECOMP_CTX c) {
    {   /* 0084e6ec ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e6ef RET */
}
__attribute__((noinline)) void fn_0084e6f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56758u;  /* 0084e6f0 MOV EAX,0xa56758 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e6f5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e6f9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e6feu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e6f9u; recomp_jump(c, 0x84e6feu); return;
}
__attribute__((noinline)) void fn_0084e6fe(X86 *RECOMP_CTX c) {
    {   /* 0084e6fe ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e701 RET */
}
__attribute__((noinline)) void fn_0084e702(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5674cu;  /* 0084e702 MOV EAX,0xa5674c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e707 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e70b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e710u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e70bu; recomp_jump(c, 0x84e710u); return;
}
__attribute__((noinline)) void fn_0084e710(X86 *RECOMP_CTX c) {
    {   /* 0084e710 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e713 RET */
}
__attribute__((noinline)) void fn_0084e714(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5673cu;  /* 0084e714 MOV EAX,0xa5673c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e719 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e71d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e722u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e71du; recomp_jump(c, 0x84e722u); return;
}
__attribute__((noinline)) void fn_0084e722(X86 *RECOMP_CTX c) {
    {   /* 0084e722 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e725 RET */
}
__attribute__((noinline)) void fn_0084e726(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56728u;  /* 0084e726 MOV EAX,0xa56728 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e72b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e72f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e734u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e72fu; recomp_jump(c, 0x84e734u); return;
}
__attribute__((noinline)) void fn_0084e734(X86 *RECOMP_CTX c) {
    {   /* 0084e734 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e737 RET */
}
__attribute__((noinline)) void fn_0084e738(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56718u;  /* 0084e738 MOV EAX,0xa56718 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e73d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e741 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e746u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e741u; recomp_jump(c, 0x84e746u); return;
}
__attribute__((noinline)) void fn_0084e746(X86 *RECOMP_CTX c) {
    {   /* 0084e746 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e749 RET */
}
__attribute__((noinline)) void fn_0084e74a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56708u;  /* 0084e74a MOV EAX,0xa56708 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e74f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e753 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e758u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e753u; recomp_jump(c, 0x84e758u); return;
}
__attribute__((noinline)) void fn_0084e758(X86 *RECOMP_CTX c) {
    {   /* 0084e758 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e75b RET */
}
__attribute__((noinline)) void fn_0084e75c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa566f4u;  /* 0084e75c MOV EAX,0xa566f4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e761 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e765 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e76au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e765u; recomp_jump(c, 0x84e76au); return;
}
__attribute__((noinline)) void fn_0084e76a(X86 *RECOMP_CTX c) {
    {   /* 0084e76a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e76d RET */
}
__attribute__((noinline)) void fn_0084e76e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa566dcu;  /* 0084e76e MOV EAX,0xa566dc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e773 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e777 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e77cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e777u; recomp_jump(c, 0x84e77cu); return;
}
__attribute__((noinline)) void fn_0084e77c(X86 *RECOMP_CTX c) {
    {   /* 0084e77c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e77f RET */
}
__attribute__((noinline)) void fn_0084e780(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa566c8u;  /* 0084e780 MOV EAX,0xa566c8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e785 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e789 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e78eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e789u; recomp_jump(c, 0x84e78eu); return;
}
__attribute__((noinline)) void fn_0084e78e(X86 *RECOMP_CTX c) {
    {   /* 0084e78e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e791 RET */
}
__attribute__((noinline)) void fn_0084e792(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa566b0u;  /* 0084e792 MOV EAX,0xa566b0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e797 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e79b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e7a0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e79bu; recomp_jump(c, 0x84e7a0u); return;
}
__attribute__((noinline)) void fn_0084e7a0(X86 *RECOMP_CTX c) {
    {   /* 0084e7a0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e7a3 RET */
}
__attribute__((noinline)) void fn_0084e7a4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56698u;  /* 0084e7a4 MOV EAX,0xa56698 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e7a9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e7ad CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e7b2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e7adu; recomp_jump(c, 0x84e7b2u); return;
}
__attribute__((noinline)) void fn_0084e7b2(X86 *RECOMP_CTX c) {
    {   /* 0084e7b2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e7b5 RET */
}
__attribute__((noinline)) void fn_0084e7b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56680u;  /* 0084e7b6 MOV EAX,0xa56680 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e7bb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e7bf CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e7c4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e7bfu; recomp_jump(c, 0x84e7c4u); return;
}
__attribute__((noinline)) void fn_0084e7c4(X86 *RECOMP_CTX c) {
    {   /* 0084e7c4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e7c7 RET */
}
__attribute__((noinline)) void fn_0084e7c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56668u;  /* 0084e7c8 MOV EAX,0xa56668 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e7cd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e7d1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e7d6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e7d1u; recomp_jump(c, 0x84e7d6u); return;
}
__attribute__((noinline)) void fn_0084e7d6(X86 *RECOMP_CTX c) {
    {   /* 0084e7d6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e7d9 RET */
}
__attribute__((noinline)) void fn_0084e7da(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5664cu;  /* 0084e7da MOV EAX,0xa5664c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e7df MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e7e3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e7e8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e7e3u; recomp_jump(c, 0x84e7e8u); return;
}
__attribute__((noinline)) void fn_0084e7e8(X86 *RECOMP_CTX c) {
    {   /* 0084e7e8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e7eb RET */
}
__attribute__((noinline)) void fn_0084e7ec(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56634u;  /* 0084e7ec MOV EAX,0xa56634 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e7f1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e7f5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e7fau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e7f5u; recomp_jump(c, 0x84e7fau); return;
}
__attribute__((noinline)) void fn_0084e7fa(X86 *RECOMP_CTX c) {
    {   /* 0084e7fa ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e7fd RET */
}
__attribute__((noinline)) void fn_0084e7fe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56624u;  /* 0084e7fe MOV EAX,0xa56624 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e803 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e807 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e80cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e807u; recomp_jump(c, 0x84e80cu); return;
}
__attribute__((noinline)) void fn_0084e80c(X86 *RECOMP_CTX c) {
    {   /* 0084e80c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e80f RET */
}
__attribute__((noinline)) void fn_0084e810(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56610u;  /* 0084e810 MOV EAX,0xa56610 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e815 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e819 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e81eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e819u; recomp_jump(c, 0x84e81eu); return;
}
__attribute__((noinline)) void fn_0084e81e(X86 *RECOMP_CTX c) {
    {   /* 0084e81e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e821 RET */
}
__attribute__((noinline)) void fn_0084e822(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56600u;  /* 0084e822 MOV EAX,0xa56600 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e827 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e82b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e830u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e82bu; recomp_jump(c, 0x84e830u); return;
}
__attribute__((noinline)) void fn_0084e830(X86 *RECOMP_CTX c) {
    {   /* 0084e830 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e833 RET */
}
__attribute__((noinline)) void fn_0084e834(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa565f0u;  /* 0084e834 MOV EAX,0xa565f0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e839 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e83d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e842u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e83du; recomp_jump(c, 0x84e842u); return;
}
__attribute__((noinline)) void fn_0084e842(X86 *RECOMP_CTX c) {
    {   /* 0084e842 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e845 RET */
}
__attribute__((noinline)) void fn_0084e846(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa565e0u;  /* 0084e846 MOV EAX,0xa565e0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e84b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e84f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e854u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e84fu; recomp_jump(c, 0x84e854u); return;
}
__attribute__((noinline)) void fn_0084e854(X86 *RECOMP_CTX c) {
    {   /* 0084e854 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e857 RET */
}
__attribute__((noinline)) void fn_0084e858(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa565ccu;  /* 0084e858 MOV EAX,0xa565cc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e85d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e861 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e866u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e861u; recomp_jump(c, 0x84e866u); return;
}
__attribute__((noinline)) void fn_0084e866(X86 *RECOMP_CTX c) {
    {   /* 0084e866 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e869 RET */
}
__attribute__((noinline)) void fn_0084e86a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa565b4u;  /* 0084e86a MOV EAX,0xa565b4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e86f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e873 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e878u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e873u; recomp_jump(c, 0x84e878u); return;
}
__attribute__((noinline)) void fn_0084e878(X86 *RECOMP_CTX c) {
    {   /* 0084e878 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e87b RET */
}
__attribute__((noinline)) void fn_0084e87c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa565a0u;  /* 0084e87c MOV EAX,0xa565a0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e881 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e885 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e88au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e885u; recomp_jump(c, 0x84e88au); return;
}
__attribute__((noinline)) void fn_0084e88a(X86 *RECOMP_CTX c) {
    {   /* 0084e88a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e88d RET */
}
__attribute__((noinline)) void fn_0084e88e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5658cu;  /* 0084e88e MOV EAX,0xa5658c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e893 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e897 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e89cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e897u; recomp_jump(c, 0x84e89cu); return;
}
__attribute__((noinline)) void fn_0084e89c(X86 *RECOMP_CTX c) {
    {   /* 0084e89c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e89f RET */
}
__attribute__((noinline)) void fn_0084e8a0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56578u;  /* 0084e8a0 MOV EAX,0xa56578 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e8a5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e8a9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e8aeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e8a9u; recomp_jump(c, 0x84e8aeu); return;
}
__attribute__((noinline)) void fn_0084e8ae(X86 *RECOMP_CTX c) {
    {   /* 0084e8ae ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e8b1 RET */
}
__attribute__((noinline)) void fn_0084e8b2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56564u;  /* 0084e8b2 MOV EAX,0xa56564 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e8b7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e8bb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e8c0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e8bbu; recomp_jump(c, 0x84e8c0u); return;
}
__attribute__((noinline)) void fn_0084e8c0(X86 *RECOMP_CTX c) {
    {   /* 0084e8c0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e8c3 RET */
}
__attribute__((noinline)) void fn_0084e8c4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56550u;  /* 0084e8c4 MOV EAX,0xa56550 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e8c9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e8cd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e8d2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e8cdu; recomp_jump(c, 0x84e8d2u); return;
}
__attribute__((noinline)) void fn_0084e8d2(X86 *RECOMP_CTX c) {
    {   /* 0084e8d2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e8d5 RET */
}
__attribute__((noinline)) void fn_0084e8d6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5653cu;  /* 0084e8d6 MOV EAX,0xa5653c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e8db MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e8df CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e8e4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e8dfu; recomp_jump(c, 0x84e8e4u); return;
}
__attribute__((noinline)) void fn_0084e8e4(X86 *RECOMP_CTX c) {
    {   /* 0084e8e4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e8e7 RET */
}
__attribute__((noinline)) void fn_0084e8e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56528u;  /* 0084e8e8 MOV EAX,0xa56528 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e8ed MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e8f1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e8f6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e8f1u; recomp_jump(c, 0x84e8f6u); return;
}
__attribute__((noinline)) void fn_0084e8f6(X86 *RECOMP_CTX c) {
    {   /* 0084e8f6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e8f9 RET */
}
__attribute__((noinline)) void fn_0084e8fa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56510u;  /* 0084e8fa MOV EAX,0xa56510 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e8ff MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e903 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e908u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e903u; recomp_jump(c, 0x84e908u); return;
}
__attribute__((noinline)) void fn_0084e908(X86 *RECOMP_CTX c) {
    {   /* 0084e908 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e90b RET */
}
__attribute__((noinline)) void fn_0084e90c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa564fcu;  /* 0084e90c MOV EAX,0xa564fc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e911 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e915 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e91au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e915u; recomp_jump(c, 0x84e91au); return;
}
__attribute__((noinline)) void fn_0084e91a(X86 *RECOMP_CTX c) {
    {   /* 0084e91a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e91d RET */
}
__attribute__((noinline)) void fn_0084e91e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa564e4u;  /* 0084e91e MOV EAX,0xa564e4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e923 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e927 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e92cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e927u; recomp_jump(c, 0x84e92cu); return;
}
__attribute__((noinline)) void fn_0084e92c(X86 *RECOMP_CTX c) {
    {   /* 0084e92c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e92f RET */
}
__attribute__((noinline)) void fn_0084e930(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa564d0u;  /* 0084e930 MOV EAX,0xa564d0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e935 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e939 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e93eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e939u; recomp_jump(c, 0x84e93eu); return;
}
__attribute__((noinline)) void fn_0084e93e(X86 *RECOMP_CTX c) {
    {   /* 0084e93e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e941 RET */
}
__attribute__((noinline)) void fn_0084e942(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa564b8u;  /* 0084e942 MOV EAX,0xa564b8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e947 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e94b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e950u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e94bu; recomp_jump(c, 0x84e950u); return;
}
__attribute__((noinline)) void fn_0084e950(X86 *RECOMP_CTX c) {
    {   /* 0084e950 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e953 RET */
}
__attribute__((noinline)) void fn_0084e954(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa564a0u;  /* 0084e954 MOV EAX,0xa564a0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e959 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e95d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e962u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e95du; recomp_jump(c, 0x84e962u); return;
}
__attribute__((noinline)) void fn_0084e962(X86 *RECOMP_CTX c) {
    {   /* 0084e962 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e965 RET */
}
__attribute__((noinline)) void fn_0084e966(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56488u;  /* 0084e966 MOV EAX,0xa56488 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e96b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e96f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e974u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e96fu; recomp_jump(c, 0x84e974u); return;
}
__attribute__((noinline)) void fn_0084e974(X86 *RECOMP_CTX c) {
    {   /* 0084e974 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e977 RET */
}
__attribute__((noinline)) void fn_0084e978(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56470u;  /* 0084e978 MOV EAX,0xa56470 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e97d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e981 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e986u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e981u; recomp_jump(c, 0x84e986u); return;
}
__attribute__((noinline)) void fn_0084e986(X86 *RECOMP_CTX c) {
    {   /* 0084e986 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e989 RET */
}
__attribute__((noinline)) void fn_0084e98a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56458u;  /* 0084e98a MOV EAX,0xa56458 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e98f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e993 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e998u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e993u; recomp_jump(c, 0x84e998u); return;
}
__attribute__((noinline)) void fn_0084e998(X86 *RECOMP_CTX c) {
    {   /* 0084e998 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e99b RET */
}
__attribute__((noinline)) void fn_0084e99c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56440u;  /* 0084e99c MOV EAX,0xa56440 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e9a1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e9a5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e9aau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e9a5u; recomp_jump(c, 0x84e9aau); return;
}
__attribute__((noinline)) void fn_0084e9aa(X86 *RECOMP_CTX c) {
    {   /* 0084e9aa ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e9ad RET */
}
__attribute__((noinline)) void fn_0084e9ae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56428u;  /* 0084e9ae MOV EAX,0xa56428 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e9b3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e9b7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e9bcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e9b7u; recomp_jump(c, 0x84e9bcu); return;
}
__attribute__((noinline)) void fn_0084e9bc(X86 *RECOMP_CTX c) {
    {   /* 0084e9bc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e9bf RET */
}
__attribute__((noinline)) void fn_0084e9c0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56410u;  /* 0084e9c0 MOV EAX,0xa56410 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e9c5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e9c9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e9ceu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e9c9u; recomp_jump(c, 0x84e9ceu); return;
}
__attribute__((noinline)) void fn_0084e9ce(X86 *RECOMP_CTX c) {
    {   /* 0084e9ce ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e9d1 RET */
}
__attribute__((noinline)) void fn_0084e9d2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa563f8u;  /* 0084e9d2 MOV EAX,0xa563f8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e9d7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e9db CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e9e0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e9dbu; recomp_jump(c, 0x84e9e0u); return;
}
__attribute__((noinline)) void fn_0084e9e0(X86 *RECOMP_CTX c) {
    {   /* 0084e9e0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e9e3 RET */
}
__attribute__((noinline)) void fn_0084e9e4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa563e0u;  /* 0084e9e4 MOV EAX,0xa563e0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e9e9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e9ed CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84e9f2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e9edu; recomp_jump(c, 0x84e9f2u); return;
}
__attribute__((noinline)) void fn_0084e9f2(X86 *RECOMP_CTX c) {
    {   /* 0084e9f2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084e9f5 RET */
}
__attribute__((noinline)) void fn_0084e9f6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa563c8u;  /* 0084e9f6 MOV EAX,0xa563c8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084e9fb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084e9ff CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ea04u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84e9ffu; recomp_jump(c, 0x84ea04u); return;
}
__attribute__((noinline)) void fn_0084ea04(X86 *RECOMP_CTX c) {
    {   /* 0084ea04 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ea07 RET */
}
__attribute__((noinline)) void fn_0084ea08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa563b0u;  /* 0084ea08 MOV EAX,0xa563b0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ea0d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ea11 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ea16u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ea11u; recomp_jump(c, 0x84ea16u); return;
}
__attribute__((noinline)) void fn_0084ea16(X86 *RECOMP_CTX c) {
    {   /* 0084ea16 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ea19 RET */
}
__attribute__((noinline)) void fn_0084ea1a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa563a0u;  /* 0084ea1a MOV EAX,0xa563a0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ea1f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ea23 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ea28u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ea23u; recomp_jump(c, 0x84ea28u); return;
}
__attribute__((noinline)) void fn_0084ea28(X86 *RECOMP_CTX c) {
    {   /* 0084ea28 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ea2b RET */
}
__attribute__((noinline)) void fn_0084ea2c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56390u;  /* 0084ea2c MOV EAX,0xa56390 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ea31 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ea35 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ea3au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ea35u; recomp_jump(c, 0x84ea3au); return;
}
__attribute__((noinline)) void fn_0084ea3a(X86 *RECOMP_CTX c) {
    {   /* 0084ea3a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ea3d RET */
}
__attribute__((noinline)) void fn_0084ea3e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5637cu;  /* 0084ea3e MOV EAX,0xa5637c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ea43 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ea47 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ea4cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ea47u; recomp_jump(c, 0x84ea4cu); return;
}
__attribute__((noinline)) void fn_0084ea4c(X86 *RECOMP_CTX c) {
    {   /* 0084ea4c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ea4f RET */
}
__attribute__((noinline)) void fn_0084ea50(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56368u;  /* 0084ea50 MOV EAX,0xa56368 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ea55 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ea59 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ea5eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ea59u; recomp_jump(c, 0x84ea5eu); return;
}
__attribute__((noinline)) void fn_0084ea5e(X86 *RECOMP_CTX c) {
    {   /* 0084ea5e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ea61 RET */
}
__attribute__((noinline)) void fn_0084ea62(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56358u;  /* 0084ea62 MOV EAX,0xa56358 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ea67 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ea6b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ea70u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ea6bu; recomp_jump(c, 0x84ea70u); return;
}
__attribute__((noinline)) void fn_0084ea70(X86 *RECOMP_CTX c) {
    {   /* 0084ea70 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ea73 RET */
}
__attribute__((noinline)) void fn_0084ea74(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56344u;  /* 0084ea74 MOV EAX,0xa56344 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ea79 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ea7d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ea82u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ea7du; recomp_jump(c, 0x84ea82u); return;
}
__attribute__((noinline)) void fn_0084ea82(X86 *RECOMP_CTX c) {
    {   /* 0084ea82 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ea85 RET */
}
__attribute__((noinline)) void fn_0084ea86(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56330u;  /* 0084ea86 MOV EAX,0xa56330 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ea8b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ea8f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ea94u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ea8fu; recomp_jump(c, 0x84ea94u); return;
}
__attribute__((noinline)) void fn_0084ea94(X86 *RECOMP_CTX c) {
    {   /* 0084ea94 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ea97 RET */
}
__attribute__((noinline)) void fn_0084ea98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56310u;  /* 0084ea98 MOV EAX,0xa56310 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ea9d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eaa1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eaa6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eaa1u; recomp_jump(c, 0x84eaa6u); return;
}
__attribute__((noinline)) void fn_0084eaa6(X86 *RECOMP_CTX c) {
    {   /* 0084eaa6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eaa9 RET */
}
__attribute__((noinline)) void fn_0084eaaa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa562f0u;  /* 0084eaaa MOV EAX,0xa562f0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eaaf MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eab3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eab8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eab3u; recomp_jump(c, 0x84eab8u); return;
}
__attribute__((noinline)) void fn_0084eab8(X86 *RECOMP_CTX c) {
    {   /* 0084eab8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eabb RET */
}
__attribute__((noinline)) void fn_0084eabc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa562d0u;  /* 0084eabc MOV EAX,0xa562d0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eac1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eac5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eacau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eac5u; recomp_jump(c, 0x84eacau); return;
}
__attribute__((noinline)) void fn_0084eaca(X86 *RECOMP_CTX c) {
    {   /* 0084eaca ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eacd RET */
}
__attribute__((noinline)) void fn_0084eace(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa562acu;  /* 0084eace MOV EAX,0xa562ac */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ead3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ead7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eadcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ead7u; recomp_jump(c, 0x84eadcu); return;
}
__attribute__((noinline)) void fn_0084eadc(X86 *RECOMP_CTX c) {
    {   /* 0084eadc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eadf RET */
}
__attribute__((noinline)) void fn_0084eae0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5629cu;  /* 0084eae0 MOV EAX,0xa5629c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eae5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eae9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eaeeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eae9u; recomp_jump(c, 0x84eaeeu); return;
}
__attribute__((noinline)) void fn_0084eaee(X86 *RECOMP_CTX c) {
    {   /* 0084eaee ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eaf1 RET */
}
__attribute__((noinline)) void fn_0084eaf2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5628cu;  /* 0084eaf2 MOV EAX,0xa5628c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eaf7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eafb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eb00u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eafbu; recomp_jump(c, 0x84eb00u); return;
}
__attribute__((noinline)) void fn_0084eb00(X86 *RECOMP_CTX c) {
    {   /* 0084eb00 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eb03 RET */
}
__attribute__((noinline)) void fn_0084eb04(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5627cu;  /* 0084eb04 MOV EAX,0xa5627c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eb09 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eb0d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eb12u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eb0du; recomp_jump(c, 0x84eb12u); return;
}
__attribute__((noinline)) void fn_0084eb12(X86 *RECOMP_CTX c) {
    {   /* 0084eb12 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eb15 RET */
}
__attribute__((noinline)) void fn_0084eb16(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56268u;  /* 0084eb16 MOV EAX,0xa56268 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eb1b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eb1f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eb24u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eb1fu; recomp_jump(c, 0x84eb24u); return;
}
__attribute__((noinline)) void fn_0084eb24(X86 *RECOMP_CTX c) {
    {   /* 0084eb24 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eb27 RET */
}
__attribute__((noinline)) void fn_0084eb28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56250u;  /* 0084eb28 MOV EAX,0xa56250 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eb2d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eb31 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eb36u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eb31u; recomp_jump(c, 0x84eb36u); return;
}
__attribute__((noinline)) void fn_0084eb36(X86 *RECOMP_CTX c) {
    {   /* 0084eb36 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eb39 RET */
}
__attribute__((noinline)) void fn_0084eb3a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56238u;  /* 0084eb3a MOV EAX,0xa56238 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eb3f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eb43 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eb48u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eb43u; recomp_jump(c, 0x84eb48u); return;
}
__attribute__((noinline)) void fn_0084eb48(X86 *RECOMP_CTX c) {
    {   /* 0084eb48 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eb4b RET */
}
__attribute__((noinline)) void fn_0084eb4c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5621cu;  /* 0084eb4c MOV EAX,0xa5621c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eb51 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eb55 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eb5au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eb55u; recomp_jump(c, 0x84eb5au); return;
}
__attribute__((noinline)) void fn_0084eb5a(X86 *RECOMP_CTX c) {
    {   /* 0084eb5a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eb5d RET */
}
__attribute__((noinline)) void fn_0084eb5e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56200u;  /* 0084eb5e MOV EAX,0xa56200 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eb63 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eb67 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eb6cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eb67u; recomp_jump(c, 0x84eb6cu); return;
}
__attribute__((noinline)) void fn_0084eb6c(X86 *RECOMP_CTX c) {
    {   /* 0084eb6c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eb6f RET */
}
__attribute__((noinline)) void fn_0084eb70(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa561e0u;  /* 0084eb70 MOV EAX,0xa561e0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eb75 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eb79 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eb7eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eb79u; recomp_jump(c, 0x84eb7eu); return;
}
__attribute__((noinline)) void fn_0084eb7e(X86 *RECOMP_CTX c) {
    {   /* 0084eb7e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eb81 RET */
}
__attribute__((noinline)) void fn_0084eb82(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa561d0u;  /* 0084eb82 MOV EAX,0xa561d0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eb87 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eb8b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eb90u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eb8bu; recomp_jump(c, 0x84eb90u); return;
}
__attribute__((noinline)) void fn_0084eb90(X86 *RECOMP_CTX c) {
    {   /* 0084eb90 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eb93 RET */
}
__attribute__((noinline)) void fn_0084eb94(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa561bcu;  /* 0084eb94 MOV EAX,0xa561bc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eb99 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eb9d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eba2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eb9du; recomp_jump(c, 0x84eba2u); return;
}
__attribute__((noinline)) void fn_0084eba2(X86 *RECOMP_CTX c) {
    {   /* 0084eba2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eba5 RET */
}
__attribute__((noinline)) void fn_0084eba6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa561a4u;  /* 0084eba6 MOV EAX,0xa561a4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ebab MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ebaf CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ebb4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ebafu; recomp_jump(c, 0x84ebb4u); return;
}
__attribute__((noinline)) void fn_0084ebb4(X86 *RECOMP_CTX c) {
    {   /* 0084ebb4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ebb7 RET */
}
__attribute__((noinline)) void fn_0084ebb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56190u;  /* 0084ebb8 MOV EAX,0xa56190 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ebbd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ebc1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ebc6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ebc1u; recomp_jump(c, 0x84ebc6u); return;
}
__attribute__((noinline)) void fn_0084ebc6(X86 *RECOMP_CTX c) {
    {   /* 0084ebc6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ebc9 RET */
}
__attribute__((noinline)) void fn_0084ebca(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5617cu;  /* 0084ebca MOV EAX,0xa5617c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ebcf MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ebd3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ebd8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ebd3u; recomp_jump(c, 0x84ebd8u); return;
}
__attribute__((noinline)) void fn_0084ebd8(X86 *RECOMP_CTX c) {
    {   /* 0084ebd8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ebdb RET */
}
__attribute__((noinline)) void fn_0084ebdc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5616cu;  /* 0084ebdc MOV EAX,0xa5616c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ebe1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ebe5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ebeau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ebe5u; recomp_jump(c, 0x84ebeau); return;
}
__attribute__((noinline)) void fn_0084ebea(X86 *RECOMP_CTX c) {
    {   /* 0084ebea ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ebed RET */
}
__attribute__((noinline)) void fn_0084ebee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56158u;  /* 0084ebee MOV EAX,0xa56158 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ebf3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ebf7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ebfcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ebf7u; recomp_jump(c, 0x84ebfcu); return;
}
__attribute__((noinline)) void fn_0084ebfc(X86 *RECOMP_CTX c) {
    {   /* 0084ebfc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ebff RET */
}
__attribute__((noinline)) void fn_0084ec00(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5614cu;  /* 0084ec00 MOV EAX,0xa5614c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ec05 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ec09 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ec0eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ec09u; recomp_jump(c, 0x84ec0eu); return;
}
__attribute__((noinline)) void fn_0084ec0e(X86 *RECOMP_CTX c) {
    {   /* 0084ec0e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ec11 RET */
}
__attribute__((noinline)) void fn_0084ec12(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5613cu;  /* 0084ec12 MOV EAX,0xa5613c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ec17 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ec1b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ec20u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ec1bu; recomp_jump(c, 0x84ec20u); return;
}
__attribute__((noinline)) void fn_0084ec20(X86 *RECOMP_CTX c) {
    {   /* 0084ec20 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ec23 RET */
}
__attribute__((noinline)) void fn_0084ec24(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5612cu;  /* 0084ec24 MOV EAX,0xa5612c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ec29 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ec2d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ec32u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ec2du; recomp_jump(c, 0x84ec32u); return;
}
__attribute__((noinline)) void fn_0084ec32(X86 *RECOMP_CTX c) {
    {   /* 0084ec32 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ec35 RET */
}
__attribute__((noinline)) void fn_0084ec36(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56114u;  /* 0084ec36 MOV EAX,0xa56114 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ec3b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ec3f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ec44u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ec3fu; recomp_jump(c, 0x84ec44u); return;
}
__attribute__((noinline)) void fn_0084ec44(X86 *RECOMP_CTX c) {
    {   /* 0084ec44 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ec47 RET */
}
__attribute__((noinline)) void fn_0084ec48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56108u;  /* 0084ec48 MOV EAX,0xa56108 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ec4d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ec51 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ec56u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ec51u; recomp_jump(c, 0x84ec56u); return;
}
__attribute__((noinline)) void fn_0084ec56(X86 *RECOMP_CTX c) {
    {   /* 0084ec56 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ec59 RET */
}
__attribute__((noinline)) void fn_0084ec5a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa560f8u;  /* 0084ec5a MOV EAX,0xa560f8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ec5f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ec63 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ec68u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ec63u; recomp_jump(c, 0x84ec68u); return;
}
__attribute__((noinline)) void fn_0084ec68(X86 *RECOMP_CTX c) {
    {   /* 0084ec68 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ec6b RET */
}
__attribute__((noinline)) void fn_0084ec6c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa560e0u;  /* 0084ec6c MOV EAX,0xa560e0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ec71 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ec75 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ec7au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ec75u; recomp_jump(c, 0x84ec7au); return;
}
__attribute__((noinline)) void fn_0084ec7a(X86 *RECOMP_CTX c) {
    {   /* 0084ec7a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ec7d RET */
}
__attribute__((noinline)) void fn_0084ec7e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa560d0u;  /* 0084ec7e MOV EAX,0xa560d0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ec83 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ec87 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ec8cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ec87u; recomp_jump(c, 0x84ec8cu); return;
}
__attribute__((noinline)) void fn_0084ec8c(X86 *RECOMP_CTX c) {
    {   /* 0084ec8c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ec8f RET */
}
__attribute__((noinline)) void fn_0084ec90(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa560c4u;  /* 0084ec90 MOV EAX,0xa560c4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ec95 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ec99 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ec9eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ec99u; recomp_jump(c, 0x84ec9eu); return;
}
__attribute__((noinline)) void fn_0084ec9e(X86 *RECOMP_CTX c) {
    {   /* 0084ec9e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eca1 RET */
}
__attribute__((noinline)) void fn_0084eca2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa560b8u;  /* 0084eca2 MOV EAX,0xa560b8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eca7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ecab CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ecb0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ecabu; recomp_jump(c, 0x84ecb0u); return;
}
__attribute__((noinline)) void fn_0084ecb0(X86 *RECOMP_CTX c) {
    {   /* 0084ecb0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ecb3 RET */
}
__attribute__((noinline)) void fn_0084ecb4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa560a8u;  /* 0084ecb4 MOV EAX,0xa560a8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ecb9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ecbd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ecc2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ecbdu; recomp_jump(c, 0x84ecc2u); return;
}
__attribute__((noinline)) void fn_0084ecc2(X86 *RECOMP_CTX c) {
    {   /* 0084ecc2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ecc5 RET */
}
__attribute__((noinline)) void fn_0084ecc6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56098u;  /* 0084ecc6 MOV EAX,0xa56098 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eccb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eccf CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ecd4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eccfu; recomp_jump(c, 0x84ecd4u); return;
}
__attribute__((noinline)) void fn_0084ecd4(X86 *RECOMP_CTX c) {
    {   /* 0084ecd4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ecd7 RET */
}
__attribute__((noinline)) void fn_0084ecd8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56088u;  /* 0084ecd8 MOV EAX,0xa56088 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ecdd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ece1 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ece6u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ece1u; recomp_jump(c, 0x84ece6u); return;
}
__attribute__((noinline)) void fn_0084ece6(X86 *RECOMP_CTX c) {
    {   /* 0084ece6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ece9 RET */
}
__attribute__((noinline)) void fn_0084ecea(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56078u;  /* 0084ecea MOV EAX,0xa56078 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ecef MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ecf3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ecf8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ecf3u; recomp_jump(c, 0x84ecf8u); return;
}
__attribute__((noinline)) void fn_0084ecf8(X86 *RECOMP_CTX c) {
    {   /* 0084ecf8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ecfb RET */
}
__attribute__((noinline)) void fn_0084ecfc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56064u;  /* 0084ecfc MOV EAX,0xa56064 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ed01 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ed05 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ed0au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ed05u; recomp_jump(c, 0x84ed0au); return;
}
__attribute__((noinline)) void fn_0084ed0a(X86 *RECOMP_CTX c) {
    {   /* 0084ed0a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ed0d RET */
}
__attribute__((noinline)) void fn_0084ed0e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56050u;  /* 0084ed0e MOV EAX,0xa56050 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ed13 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ed17 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ed1cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ed17u; recomp_jump(c, 0x84ed1cu); return;
}
__attribute__((noinline)) void fn_0084ed1c(X86 *RECOMP_CTX c) {
    {   /* 0084ed1c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ed1f RET */
}
__attribute__((noinline)) void fn_0084ed20(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5603cu;  /* 0084ed20 MOV EAX,0xa5603c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ed25 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ed29 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ed2eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ed29u; recomp_jump(c, 0x84ed2eu); return;
}
__attribute__((noinline)) void fn_0084ed2e(X86 *RECOMP_CTX c) {
    {   /* 0084ed2e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ed31 RET */
}
__attribute__((noinline)) void fn_0084ed32(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa5602cu;  /* 0084ed32 MOV EAX,0xa5602c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ed37 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ed3b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ed40u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ed3bu; recomp_jump(c, 0x84ed40u); return;
}
__attribute__((noinline)) void fn_0084ed40(X86 *RECOMP_CTX c) {
    {   /* 0084ed40 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ed43 RET */
}
__attribute__((noinline)) void fn_0084ed44(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56018u;  /* 0084ed44 MOV EAX,0xa56018 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ed49 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ed4d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ed52u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ed4du; recomp_jump(c, 0x84ed52u); return;
}
__attribute__((noinline)) void fn_0084ed52(X86 *RECOMP_CTX c) {
    {   /* 0084ed52 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ed55 RET */
}
__attribute__((noinline)) void fn_0084ed56(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa56004u;  /* 0084ed56 MOV EAX,0xa56004 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ed5b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ed5f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ed64u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ed5fu; recomp_jump(c, 0x84ed64u); return;
}
__attribute__((noinline)) void fn_0084ed64(X86 *RECOMP_CTX c) {
    {   /* 0084ed64 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ed67 RET */
}
__attribute__((noinline)) void fn_0084ed68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55ff0u;  /* 0084ed68 MOV EAX,0xa55ff0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ed6d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ed71 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ed76u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ed71u; recomp_jump(c, 0x84ed76u); return;
}
__attribute__((noinline)) void fn_0084ed76(X86 *RECOMP_CTX c) {
    {   /* 0084ed76 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ed79 RET */
}
__attribute__((noinline)) void fn_0084ed7a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55fe0u;  /* 0084ed7a MOV EAX,0xa55fe0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ed7f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ed83 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ed88u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ed83u; recomp_jump(c, 0x84ed88u); return;
}
__attribute__((noinline)) void fn_0084ed88(X86 *RECOMP_CTX c) {
    {   /* 0084ed88 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ed8b RET */
}
__attribute__((noinline)) void fn_0084ed8c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55fccu;  /* 0084ed8c MOV EAX,0xa55fcc */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ed91 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ed95 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ed9au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ed95u; recomp_jump(c, 0x84ed9au); return;
}
__attribute__((noinline)) void fn_0084ed9a(X86 *RECOMP_CTX c) {
    {   /* 0084ed9a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ed9d RET */
}
__attribute__((noinline)) void fn_0084ed9e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55fc0u;  /* 0084ed9e MOV EAX,0xa55fc0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eda3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eda7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84edacu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eda7u; recomp_jump(c, 0x84edacu); return;
}
__attribute__((noinline)) void fn_0084edac(X86 *RECOMP_CTX c) {
    {   /* 0084edac ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084edaf RET */
}
__attribute__((noinline)) void fn_0084edb0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55fb0u;  /* 0084edb0 MOV EAX,0xa55fb0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084edb5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084edb9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84edbeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84edb9u; recomp_jump(c, 0x84edbeu); return;
}
__attribute__((noinline)) void fn_0084edbe(X86 *RECOMP_CTX c) {
    {   /* 0084edbe ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084edc1 RET */
}
__attribute__((noinline)) void fn_0084edc2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55fa4u;  /* 0084edc2 MOV EAX,0xa55fa4 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084edc7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084edcb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84edd0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84edcbu; recomp_jump(c, 0x84edd0u); return;
}
__attribute__((noinline)) void fn_0084edd0(X86 *RECOMP_CTX c) {
    {   /* 0084edd0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084edd3 RET */
}
__attribute__((noinline)) void fn_0084edd4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55f98u;  /* 0084edd4 MOV EAX,0xa55f98 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084edd9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eddd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ede2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84edddu; recomp_jump(c, 0x84ede2u); return;
}
__attribute__((noinline)) void fn_0084ede2(X86 *RECOMP_CTX c) {
    {   /* 0084ede2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ede5 RET */
}
__attribute__((noinline)) void fn_0084ede6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55f8cu;  /* 0084ede6 MOV EAX,0xa55f8c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084edeb MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084edef CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84edf4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84edefu; recomp_jump(c, 0x84edf4u); return;
}
__attribute__((noinline)) void fn_0084edf4(X86 *RECOMP_CTX c) {
    {   /* 0084edf4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084edf7 RET */
}
__attribute__((noinline)) void fn_0084edf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55f80u;  /* 0084edf8 MOV EAX,0xa55f80 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084edfd MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ee01 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ee06u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ee01u; recomp_jump(c, 0x84ee06u); return;
}
__attribute__((noinline)) void fn_0084ee06(X86 *RECOMP_CTX c) {
    {   /* 0084ee06 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ee09 RET */
}
__attribute__((noinline)) void fn_0084ee0a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55f74u;  /* 0084ee0a MOV EAX,0xa55f74 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ee0f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ee13 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ee18u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ee13u; recomp_jump(c, 0x84ee18u); return;
}
__attribute__((noinline)) void fn_0084ee18(X86 *RECOMP_CTX c) {
    {   /* 0084ee18 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ee1b RET */
}
__attribute__((noinline)) void fn_0084ee1c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55f60u;  /* 0084ee1c MOV EAX,0xa55f60 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ee21 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ee25 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ee2au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ee25u; recomp_jump(c, 0x84ee2au); return;
}
__attribute__((noinline)) void fn_0084ee2a(X86 *RECOMP_CTX c) {
    {   /* 0084ee2a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ee2d RET */
}
__attribute__((noinline)) void fn_0084ee2e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55f4cu;  /* 0084ee2e MOV EAX,0xa55f4c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ee33 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ee37 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ee3cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ee37u; recomp_jump(c, 0x84ee3cu); return;
}
__attribute__((noinline)) void fn_0084ee3c(X86 *RECOMP_CTX c) {
    {   /* 0084ee3c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ee3f RET */
}
__attribute__((noinline)) void fn_0084ee40(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55f38u;  /* 0084ee40 MOV EAX,0xa55f38 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ee45 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ee49 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ee4eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ee49u; recomp_jump(c, 0x84ee4eu); return;
}
__attribute__((noinline)) void fn_0084ee4e(X86 *RECOMP_CTX c) {
    {   /* 0084ee4e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ee51 RET */
}
__attribute__((noinline)) void fn_0084ee52(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55f20u;  /* 0084ee52 MOV EAX,0xa55f20 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ee57 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ee5b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ee60u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ee5bu; recomp_jump(c, 0x84ee60u); return;
}
__attribute__((noinline)) void fn_0084ee60(X86 *RECOMP_CTX c) {
    {   /* 0084ee60 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ee63 RET */
}
__attribute__((noinline)) void fn_0084ee64(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55f04u;  /* 0084ee64 MOV EAX,0xa55f04 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ee69 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ee6d CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ee72u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ee6du; recomp_jump(c, 0x84ee72u); return;
}
__attribute__((noinline)) void fn_0084ee72(X86 *RECOMP_CTX c) {
    {   /* 0084ee72 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ee75 RET */
}
__attribute__((noinline)) void fn_0084ee76(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55ee8u;  /* 0084ee76 MOV EAX,0xa55ee8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ee7b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ee7f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ee84u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ee7fu; recomp_jump(c, 0x84ee84u); return;
}
__attribute__((noinline)) void fn_0084ee84(X86 *RECOMP_CTX c) {
    {   /* 0084ee84 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ee87 RET */
}
__attribute__((noinline)) void fn_0084ee88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55ed0u;  /* 0084ee88 MOV EAX,0xa55ed0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ee8d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ee91 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ee96u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ee91u; recomp_jump(c, 0x84ee96u); return;
}
__attribute__((noinline)) void fn_0084ee96(X86 *RECOMP_CTX c) {
    {   /* 0084ee96 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ee99 RET */
}
__attribute__((noinline)) void fn_0084ee9a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55eb8u;  /* 0084ee9a MOV EAX,0xa55eb8 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ee9f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eea3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eea8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eea3u; recomp_jump(c, 0x84eea8u); return;
}
__attribute__((noinline)) void fn_0084eea8(X86 *RECOMP_CTX c) {
    {   /* 0084eea8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eeab RET */
}
__attribute__((noinline)) void fn_0084eeac(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55ea0u;  /* 0084eeac MOV EAX,0xa55ea0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eeb1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eeb5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eebau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eeb5u; recomp_jump(c, 0x84eebau); return;
}
__attribute__((noinline)) void fn_0084eeba(X86 *RECOMP_CTX c) {
    {   /* 0084eeba ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eebd RET */
}
__attribute__((noinline)) void fn_0084eebe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55e8cu;  /* 0084eebe MOV EAX,0xa55e8c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eec3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eec7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eeccu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eec7u; recomp_jump(c, 0x84eeccu); return;
}
__attribute__((noinline)) void fn_0084eecc(X86 *RECOMP_CTX c) {
    {   /* 0084eecc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eecf RET */
}
__attribute__((noinline)) void fn_0084eed0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55e74u;  /* 0084eed0 MOV EAX,0xa55e74 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eed5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eed9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eedeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eed9u; recomp_jump(c, 0x84eedeu); return;
}
__attribute__((noinline)) void fn_0084eede(X86 *RECOMP_CTX c) {
    {   /* 0084eede ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eee1 RET */
}
__attribute__((noinline)) void fn_0084eee2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55e5cu;  /* 0084eee2 MOV EAX,0xa55e5c */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eee7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eeeb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84eef0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eeebu; recomp_jump(c, 0x84eef0u); return;
}
__attribute__((noinline)) void fn_0084eef0(X86 *RECOMP_CTX c) {
    {   /* 0084eef0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084eef3 RET */
}
__attribute__((noinline)) void fn_0084eef4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55e40u;  /* 0084eef4 MOV EAX,0xa55e40 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084eef9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084eefd CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ef02u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84eefdu; recomp_jump(c, 0x84ef02u); return;
}
__attribute__((noinline)) void fn_0084ef02(X86 *RECOMP_CTX c) {
    {   /* 0084ef02 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ef05 RET */
}
__attribute__((noinline)) void fn_0084ef06(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55e24u;  /* 0084ef06 MOV EAX,0xa55e24 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ef0b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ef0f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ef14u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ef0fu; recomp_jump(c, 0x84ef14u); return;
}
__attribute__((noinline)) void fn_0084ef14(X86 *RECOMP_CTX c) {
    {   /* 0084ef14 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ef17 RET */
}
__attribute__((noinline)) void fn_0084ef18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55e14u;  /* 0084ef18 MOV EAX,0xa55e14 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ef1d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ef21 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ef26u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ef21u; recomp_jump(c, 0x84ef26u); return;
}
__attribute__((noinline)) void fn_0084ef26(X86 *RECOMP_CTX c) {
    {   /* 0084ef26 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ef29 RET */
}
__attribute__((noinline)) void fn_0084ef2a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55e04u;  /* 0084ef2a MOV EAX,0xa55e04 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ef2f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ef33 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ef38u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ef33u; recomp_jump(c, 0x84ef38u); return;
}
__attribute__((noinline)) void fn_0084ef38(X86 *RECOMP_CTX c) {
    {   /* 0084ef38 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ef3b RET */
}
__attribute__((noinline)) void fn_0084ef3c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa55df0u;  /* 0084ef3c MOV EAX,0xa55df0 */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0084ef41 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0084ef45 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ef4au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ef45u; recomp_jump(c, 0x84ef4au); return;
}
__attribute__((noinline)) void fn_0084ef4a(X86 *RECOMP_CTX c) {
    {   /* 0084ef4a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ef4d RET */
}
__attribute__((noinline)) void fn_0084ef4e(X86 *RECOMP_CTX c) {
    {   /* 0084ef4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x4u);  /* 0084ef4f LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 0084ef53 PUSH 0xa55de8 */
        uint32_t v_ = 0xa55de8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ef58 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ef59 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ef5eu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x84ef59u; recomp_jump(c, 0x84ef5eu); return;
}
__attribute__((noinline)) void fn_0084ef5e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0084ef5e MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0084ef62 ADD ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = 0xa36324u;  /* 0084ef65 MOV EAX,0xa36324 */
    {   /* 0084ef6a CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x84ef6fu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x84ef6au; recomp_jump(c, 0x84ef6fu); return;
}
__attribute__((noinline)) void fn_0084ef6f(X86 *RECOMP_CTX c) {
    {   /* 0084ef6f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ef72 RET */
}
__attribute__((noinline)) void fn_0084f600(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f240u);  /* 0084f600 MOV EAX,dword ptr [0xb4f240] */
    {   /* 0084f605 CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x84f608u; recomp_jump(c, 0x84f641u); return; }  /* 0084f608 JA 0x84f641 */
    c->eip = 0x84f608u; recomp_jump(c, 0x84f60au); return;
}
__attribute__((noinline)) void fn_0084f60a(X86 *RECOMP_CTX c) {
    {   /* 0084f60a JMP dword ptr [EAX*0x4 + 0x84f648] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x84f648u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0084f611(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57cb0u;  /* 0084f611 MOV EAX,0xa57cb0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f616 RET */
}
__attribute__((noinline)) void fn_0084f617(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57ca4u;  /* 0084f617 MOV EAX,0xa57ca4 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f61c RET */
}
__attribute__((noinline)) void fn_0084f61d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57c98u;  /* 0084f61d MOV EAX,0xa57c98 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f622 RET */
}
__attribute__((noinline)) void fn_0084f623(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57c88u;  /* 0084f623 MOV EAX,0xa57c88 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f628 RET */
}
__attribute__((noinline)) void fn_0084f629(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57c78u;  /* 0084f629 MOV EAX,0xa57c78 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f62e RET */
}
__attribute__((noinline)) void fn_0084f62f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57c6cu;  /* 0084f62f MOV EAX,0xa57c6c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f634 RET */
}
__attribute__((noinline)) void fn_0084f635(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57c60u;  /* 0084f635 MOV EAX,0xa57c60 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f63a RET */
}
__attribute__((noinline)) void fn_0084f63b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa57c54u;  /* 0084f63b MOV EAX,0xa57c54 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f640 RET */
}
__attribute__((noinline)) void fn_0084f641(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa36324u;  /* 0084f641 MOV EAX,0xa36324 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f646 RET */
}
__attribute__((noinline)) void fn_0084f670(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0084f67a FMUL float ptr [0x9fe874] */
        double v_ = (double)rdf32(0x9fe874u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 0);  /* 0084f680 FLD ST0 */
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0084f682 FSIN */
    fxch(c, 1);  /* 0084f684 FXCH ST0,ST1 */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0084f686 FCOS */
    fxch(c, 1);  /* 0084f688 FXCH ST0,ST1 */
    fxch(c, 1);  /* 0084f68a FXCH ST0,ST1 */
    {   /* 0084f68c FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    fpush(c, rdf64(0xa25630u));  /* 0084f68e FLD double ptr [0xa25630] */
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0084f694 FSIN */
    wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));  /* 0084f696 FST float ptr [ESP + 0x4] */
    fpush(c, rdf64(0xa25630u));  /* 0084f69a FLD double ptr [0xa25630] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0084f6a0 FCOS */
    wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));  /* 0084f6a2 FST float ptr [ESP + 0x4] */
    {   /* 0084f6a6 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 0084f6a8 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 0084f6aa FSTP float ptr [0xad2528] */
        wrf32(0xad2528u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f6b0 RET */
}
__attribute__((noinline)) void fn_0084f6c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0084f6c0 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0084f6c4 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0084f6c8 CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f6cau; recomp_jump(c, 0x84f6ddu); return; }  /* 0084f6ca JE 0x84f6dd */
    c->eip = 0x84f6cau; recomp_jump(c, 0x84f6ccu); return;
}
__attribute__((noinline)) void fn_0084f6cc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0084f6cc MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0084f6d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x84f6d0u; recomp_jump(c, 0x84f6d1u); return;
}
__attribute__((noinline)) void fn_0084f6d1(X86 *RECOMP_CTX c) {
L_0084f6d1: ;
    c->r[6] = rd32(c->r[2]);  /* 0084f6d1 MOV ESI,dword ptr [EDX] */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0084f6d3 MOV dword ptr [EAX],ESI */
    {   /* 0084f6d5 ADD EAX,0x4 */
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
    {   /* 0084f6d8 CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0084f6d1u); }  /* 0084f6da JNE 0x84f6d1 */
    c->eip = 0x84f6dau; recomp_jump(c, 0x84f6dcu); return;
}
__attribute__((noinline)) void fn_0084f6dc(X86 *RECOMP_CTX c) {
    {   /* 0084f6dc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x84f6dcu; recomp_jump(c, 0x84f6ddu); return;
}
__attribute__((noinline)) void fn_0084f6dd(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f6dd RET */
}
__attribute__((noinline)) void fn_0084f6e0(X86 *RECOMP_CTX c) {
    {   /* 0084f6e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f6e1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 0084f6e2 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 0084f6e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0084f6e7 MOV ESI,ECX */
    {   /* 0084f6e9 CMP dword ptr [ESI + 0x14],EBP */
        uint32_t ad_ = (c->r[6] + 0x14u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x84f6ecu; recomp_jump(c, 0x84f6f3u); return; }  /* 0084f6ec JAE 0x84f6f3 */
    c->eip = 0x84f6ecu; recomp_jump(c, 0x84f6eeu); return;
}
__attribute__((noinline)) void fn_0084f6ee(X86 *RECOMP_CTX c) {
    {   /* 0084f6ee CALL 0x95f43e */
        c->r[4] -= 4; wr32(c->r[4], 0x84f6f3u);
        recomp_call(c, 0x95f43eu);
    }
    c->eip = 0x84f6eeu; recomp_jump(c, 0x84f6f3u); return;
}
__attribute__((noinline)) void fn_0084f6f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0084f6f3 MOV EAX,dword ptr [ESI + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0084f6f6 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0084f6fa SUB EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084f6fc CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x84f6feu; recomp_jump(c, 0x84f702u); return; }  /* 0084f6fe JAE 0x84f702 */
    c->eip = 0x84f6feu; recomp_jump(c, 0x84f700u); return;
}
__attribute__((noinline)) void fn_0084f700(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 0084f700 MOV EDX,EAX */
    c->eip = 0x84f700u; recomp_jump(c, 0x84f702u); return;
}
__attribute__((noinline)) void fn_0084f702(X86 *RECOMP_CTX c) {
    {   /* 0084f702 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0084f704 MOV EBX,dword ptr [ESP + 0x1c] */
    if (c->eflags_zf) { c->eip = 0x84f708u; recomp_jump(c, 0x84f738u); return; }  /* 0084f708 JE 0x84f738 */
    c->eip = 0x84f708u; recomp_jump(c, 0x84f70au); return;
}
__attribute__((noinline)) void fn_0084f70a(X86 *RECOMP_CTX c) {
    {   /* 0084f70a CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[2];  /* 0084f70c MOV ECX,EDX */
    if (c->eflags_cf) { c->eip = 0x84f70eu; recomp_jump(c, 0x84f712u); return; }  /* 0084f70e JB 0x84f712 */
    c->eip = 0x84f70eu; recomp_jump(c, 0x84f710u); return;
}
__attribute__((noinline)) void fn_0084f710(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0084f710 MOV ECX,EBX */
    c->eip = 0x84f710u; recomp_jump(c, 0x84f712u); return;
}
__attribute__((noinline)) void fn_0084f712(X86 *RECOMP_CTX c) {
    {   /* 0084f712 CMP dword ptr [ESI + 0x18],0x10 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x84f716u; recomp_jump(c, 0x84f71du); return; }  /* 0084f716 JB 0x84f71d */
    c->eip = 0x84f716u; recomp_jump(c, 0x84f718u); return;
}
__attribute__((noinline)) void fn_0084f718(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0084f718 MOV EAX,dword ptr [ESI + 0x4] */
    c->eip = 0x84f71bu; recomp_jump(c, 0x84f720u); return;  /* 0084f71b JMP 0x84f720 */
}
__attribute__((noinline)) void fn_0084f71d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084f71d LEA EAX,dword ptr [ESI + 0x4] */
    c->eip = 0x84f71du; recomp_jump(c, 0x84f720u); return;
}
__attribute__((noinline)) void fn_0084f720(X86 *RECOMP_CTX c) {
    {   /* 0084f720 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0084f721 MOV EDI,dword ptr [ESP + 0x1c] */
    c->r[6] = (c->r[0] + c->r[5]);  /* 0084f725 LEA ESI,dword ptr [EAX + EBP*0x1] */
    {   /* 0084f728 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repe_cmpsb(c);  /* 0084f72a CMPSB.REPE */
    {   /* 0084f72c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x84f72du; recomp_jump(c, 0x84f734u); return; }  /* 0084f72d JE 0x84f734 */
    c->eip = 0x84f72du; recomp_jump(c, 0x84f72fu); return;
}
__attribute__((noinline)) void fn_0084f72f(X86 *RECOMP_CTX c) {
    {   /* 0084f72f SBB EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084f731 SBB EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x84f731u; recomp_jump(c, 0x84f734u); return;
}
__attribute__((noinline)) void fn_0084f734(X86 *RECOMP_CTX c) {
    {   /* 0084f734 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84f736u; recomp_jump(c, 0x84f74cu); return; }  /* 0084f736 JNE 0x84f74c */
    c->eip = 0x84f736u; recomp_jump(c, 0x84f738u); return;
}
__attribute__((noinline)) void fn_0084f738(X86 *RECOMP_CTX c) {
    {   /* 0084f738 CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x84f73au; recomp_jump(c, 0x84f745u); return; }  /* 0084f73a JAE 0x84f745 */
    c->eip = 0x84f73au; recomp_jump(c, 0x84f73cu); return;
}
__attribute__((noinline)) void fn_0084f73c(X86 *RECOMP_CTX c) {
    {   /* 0084f73c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0084f73d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0084f73e OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084f741 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0084f742 RET 0x10 */
}
__attribute__((noinline)) void fn_0084f745(X86 *RECOMP_CTX c) {
    {   /* 0084f745 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084f747 CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0084f749 SETNE AL */
    c->eip = 0x84f749u; recomp_jump(c, 0x84f74cu); return;
}
__attribute__((noinline)) void fn_0084f74c(X86 *RECOMP_CTX c) {
    {   /* 0084f74c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0084f74d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0084f74e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0084f74f RET 0x10 */
}
__attribute__((noinline)) void fn_0084f760(X86 *RECOMP_CTX c) {
    {   /* 0084f760 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f762 PUSH 0x98d523 */
        uint32_t v_ = 0x98d523u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0084f767 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0084f76d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0084f76e MOV dword ptr FS:[0x0],ESP */
    {   /* 0084f775 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f776 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f777 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f778 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0084f779 MOV EDI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0084f77b MOV dword ptr [ESP + 0xc],EDI */
    c->r[6] = rd32(c->r[7]);  /* 0084f77f MOV ESI,dword ptr [EDI] */
    {   /* 0084f781 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(0x9eb07cu);  /* 0084f783 MOV EBP,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 0084f789 MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x84f791u; recomp_jump(c, 0x84f7afu); return; }  /* 0084f791 JE 0x84f7af */
    c->eip = 0x84f791u; recomp_jump(c, 0x84f793u); return;
}
__attribute__((noinline)) void fn_0084f793(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084f793 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084f796 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f797 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x84f799u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f797u; recomp_jump(c, 0x84f799u); return;
}
__attribute__((noinline)) void fn_0084f799(X86 *RECOMP_CTX c) {
    {   /* 0084f799 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84f79bu; recomp_jump(c, 0x84f7a9u); return; }  /* 0084f79b JNE 0x84f7a9 */
    c->eip = 0x84f79bu; recomp_jump(c, 0x84f79du); return;
}
__attribute__((noinline)) void fn_0084f79d(X86 *RECOMP_CTX c) {
    {   /* 0084f79d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f79fu; recomp_jump(c, 0x84f7a9u); return; }  /* 0084f79f JE 0x84f7a9 */
    c->eip = 0x84f79fu; recomp_jump(c, 0x84f7a1u); return;
}
__attribute__((noinline)) void fn_0084f7a1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084f7a1 MOV EDX,dword ptr [ESI] */
    {   /* 0084f7a3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084f7a5 MOV ECX,ESI */
    {   /* 0084f7a7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84f7a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f7a7u; recomp_jump(c, 0x84f7a9u); return;
}
__attribute__((noinline)) void fn_0084f7a9(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0084f7a9 MOV dword ptr [EDI],0x0 */
    c->eip = 0x84f7a9u; recomp_jump(c, 0x84f7afu); return;
}
__attribute__((noinline)) void fn_0084f7af(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 0084f7af MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 0084f7b2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f7b4u; recomp_jump(c, 0x84f7d3u); return; }  /* 0084f7b4 JE 0x84f7d3 */
    c->eip = 0x84f7b4u; recomp_jump(c, 0x84f7b6u); return;
}
__attribute__((noinline)) void fn_0084f7b6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084f7b6 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084f7b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f7ba CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x84f7bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f7bau; recomp_jump(c, 0x84f7bcu); return;
}
__attribute__((noinline)) void fn_0084f7bc(X86 *RECOMP_CTX c) {
    {   /* 0084f7bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84f7beu; recomp_jump(c, 0x84f7ccu); return; }  /* 0084f7be JNE 0x84f7cc */
    c->eip = 0x84f7beu; recomp_jump(c, 0x84f7c0u); return;
}
__attribute__((noinline)) void fn_0084f7c0(X86 *RECOMP_CTX c) {
    {   /* 0084f7c0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f7c2u; recomp_jump(c, 0x84f7ccu); return; }  /* 0084f7c2 JE 0x84f7cc */
    c->eip = 0x84f7c2u; recomp_jump(c, 0x84f7c4u); return;
}
__attribute__((noinline)) void fn_0084f7c4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084f7c4 MOV EDX,dword ptr [ESI] */
    {   /* 0084f7c6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084f7c8 MOV ECX,ESI */
    {   /* 0084f7ca CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84f7ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f7cau; recomp_jump(c, 0x84f7ccu); return;
}
__attribute__((noinline)) void fn_0084f7cc(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x4u), (uint32_t)(0x0u));  /* 0084f7cc MOV dword ptr [EDI + 0x4],0x0 */
    c->eip = 0x84f7ccu; recomp_jump(c, 0x84f7d3u); return;
}
__attribute__((noinline)) void fn_0084f7d3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 0084f7d3 MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 0084f7d6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)(0x0u));  /* 0084f7d8 MOV byte ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x84f7ddu; recomp_jump(c, 0x84f7f5u); return; }  /* 0084f7dd JE 0x84f7f5 */
    c->eip = 0x84f7ddu; recomp_jump(c, 0x84f7dfu); return;
}
__attribute__((noinline)) void fn_0084f7df(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084f7df LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084f7e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f7e3 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x84f7e5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f7e3u; recomp_jump(c, 0x84f7e5u); return;
}
__attribute__((noinline)) void fn_0084f7e5(X86 *RECOMP_CTX c) {
    {   /* 0084f7e5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84f7e7u; recomp_jump(c, 0x84f7f5u); return; }  /* 0084f7e7 JNE 0x84f7f5 */
    c->eip = 0x84f7e7u; recomp_jump(c, 0x84f7e9u); return;
}
__attribute__((noinline)) void fn_0084f7e9(X86 *RECOMP_CTX c) {
    {   /* 0084f7e9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f7ebu; recomp_jump(c, 0x84f7f5u); return; }  /* 0084f7eb JE 0x84f7f5 */
    c->eip = 0x84f7ebu; recomp_jump(c, 0x84f7edu); return;
}
__attribute__((noinline)) void fn_0084f7ed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084f7ed MOV EDX,dword ptr [ESI] */
    {   /* 0084f7ef PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084f7f1 MOV ECX,ESI */
    {   /* 0084f7f3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84f7f5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f7f3u; recomp_jump(c, 0x84f7f5u); return;
}
__attribute__((noinline)) void fn_0084f7f5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0084f7f5 MOV ESI,dword ptr [EDI] */
    {   /* 0084f7f7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0084f7f9 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x84f801u; recomp_jump(c, 0x84f819u); return; }  /* 0084f801 JE 0x84f819 */
    c->eip = 0x84f801u; recomp_jump(c, 0x84f803u); return;
}
__attribute__((noinline)) void fn_0084f803(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084f803 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084f806 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f807 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x84f809u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f807u; recomp_jump(c, 0x84f809u); return;
}
__attribute__((noinline)) void fn_0084f809(X86 *RECOMP_CTX c) {
    {   /* 0084f809 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84f80bu; recomp_jump(c, 0x84f819u); return; }  /* 0084f80b JNE 0x84f819 */
    c->eip = 0x84f80bu; recomp_jump(c, 0x84f80du); return;
}
__attribute__((noinline)) void fn_0084f80d(X86 *RECOMP_CTX c) {
    {   /* 0084f80d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f80fu; recomp_jump(c, 0x84f819u); return; }  /* 0084f80f JE 0x84f819 */
    c->eip = 0x84f80fu; recomp_jump(c, 0x84f811u); return;
}
__attribute__((noinline)) void fn_0084f811(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084f811 MOV EDX,dword ptr [ESI] */
    {   /* 0084f813 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084f815 MOV ECX,ESI */
    {   /* 0084f817 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84f819u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f817u; recomp_jump(c, 0x84f819u); return;
}
__attribute__((noinline)) void fn_0084f819(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0084f819 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0084f81d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0084f81e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0084f81f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0084f820 MOV dword ptr FS:[0x0],ECX */
    {   /* 0084f827 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084f82a RET */
}
__attribute__((noinline)) void fn_0084f830(X86 *RECOMP_CTX c) {
    {   /* 0084f830 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f831 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f832 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f833 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f834 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0084f835 MOV EBP,ECX */
    {   /* 0084f837 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb4f1b0u, (uint32_t)(c->r[0]));  /* 0084f839 MOV dword ptr [0xb4f1b0],EAX */
    wr32(0xb4f1b4u, (uint32_t)(c->r[0]));  /* 0084f83e MOV dword ptr [0xb4f1b4],EAX */
    wr32(0xb4f1b8u, (uint32_t)(c->r[0]));  /* 0084f843 MOV dword ptr [0xb4f1b8],EAX */
    wr32(0xb4f1bcu, (uint32_t)(c->r[0]));  /* 0084f848 MOV dword ptr [0xb4f1bc],EAX */
    wr32(0xb4f1c0u, (uint32_t)(c->r[0]));  /* 0084f84d MOV dword ptr [0xb4f1c0],EAX */
    wr32(0xb4f1c4u, (uint32_t)(c->r[0]));  /* 0084f852 MOV dword ptr [0xb4f1c4],EAX */
    wr32(0xb4f1c8u, (uint32_t)(c->r[0]));  /* 0084f857 MOV dword ptr [0xb4f1c8],EAX */
    wr32(0xb4f1ccu, (uint32_t)(c->r[0]));  /* 0084f85c MOV dword ptr [0xb4f1cc],EAX */
    wr32(0xb4f1d0u, (uint32_t)(c->r[0]));  /* 0084f861 MOV dword ptr [0xb4f1d0],EAX */
    wr32(0xb4f1d4u, (uint32_t)(c->r[0]));  /* 0084f866 MOV dword ptr [0xb4f1d4],EAX */
    wr32(0xb4f1d8u, (uint32_t)(c->r[0]));  /* 0084f86b MOV dword ptr [0xb4f1d8],EAX */
    wr32(0xb4f1dcu, (uint32_t)(c->r[0]));  /* 0084f870 MOV dword ptr [0xb4f1dc],EAX */
    wr32(0xb4f1e0u, (uint32_t)(c->r[0]));  /* 0084f875 MOV dword ptr [0xb4f1e0],EAX */
    wr32(0xb4f1e4u, (uint32_t)(c->r[0]));  /* 0084f87a MOV dword ptr [0xb4f1e4],EAX */
    wr32(0xb4f1e8u, (uint32_t)(c->r[0]));  /* 0084f87f MOV dword ptr [0xb4f1e8],EAX */
    wr32(0xb4f1ecu, (uint32_t)(c->r[0]));  /* 0084f884 MOV dword ptr [0xb4f1ec],EAX */
    wr32(0xb4f1f0u, (uint32_t)(c->r[0]));  /* 0084f889 MOV dword ptr [0xb4f1f0],EAX */
    wr32(0xb4f1f4u, (uint32_t)(c->r[0]));  /* 0084f88e MOV dword ptr [0xb4f1f4],EAX */
    wr32(0xb4f1f8u, (uint32_t)(c->r[0]));  /* 0084f893 MOV dword ptr [0xb4f1f8],EAX */
    wr32(0xb4f1fcu, (uint32_t)(c->r[0]));  /* 0084f898 MOV dword ptr [0xb4f1fc],EAX */
    wr32(0xb4f200u, (uint32_t)(c->r[0]));  /* 0084f89d MOV dword ptr [0xb4f200],EAX */
    wr32(0xb4f204u, (uint32_t)(c->r[0]));  /* 0084f8a2 MOV dword ptr [0xb4f204],EAX */
    wr32(0xb4f208u, (uint32_t)(c->r[0]));  /* 0084f8a7 MOV dword ptr [0xb4f208],EAX */
    wr32(0xb4f20cu, (uint32_t)(c->r[0]));  /* 0084f8ac MOV dword ptr [0xb4f20c],EAX */
    wr32(0xb4f210u, (uint32_t)(c->r[0]));  /* 0084f8b1 MOV dword ptr [0xb4f210],EAX */
    {   /* 0084f8b6 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb4f214u, (uint32_t)(c->r[0]));  /* 0084f8b8 MOV dword ptr [0xb4f214],EAX */
    wr32(0xb4f218u, (uint32_t)(c->r[0]));  /* 0084f8bd MOV dword ptr [0xb4f218],EAX */
    wr32(0xb4f21cu, (uint32_t)(c->r[0]));  /* 0084f8c2 MOV dword ptr [0xb4f21c],EAX */
    c->r[0] = rd32(0xb4f3fcu);  /* 0084f8c7 MOV EAX,dword ptr [0xb4f3fc] */
    {   /* 0084f8cc CMP EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(0x9eb07cu);  /* 0084f8ce MOV EDI,dword ptr [0x9eb07c] */
    wr8(0xb4f260u, (uint8_t)((uint8_t)c->r[3]));  /* 0084f8d4 MOV byte ptr [0xb4f260],BL */
    wr8(0xb4f060u, (uint8_t)((uint8_t)c->r[3]));  /* 0084f8da MOV byte ptr [0xb4f060],BL */
    wr8(0xb4f364u, (uint8_t)(0x1u));  /* 0084f8e0 MOV byte ptr [0xb4f364],0x1 */
    wr32(0xb4f174u, (uint32_t)(0xffffffffu));  /* 0084f8e7 MOV dword ptr [0xb4f174],0xffffffff */
    wr32(0xb4f1a8u, (uint32_t)(c->r[3]));  /* 0084f8f1 MOV dword ptr [0xb4f1a8],EBX */
    wr8(0xb4f1aeu, (uint8_t)(0x1u));  /* 0084f8f7 MOV byte ptr [0xb4f1ae],0x1 */
    wr8(0xb4f169u, (uint8_t)((uint8_t)c->r[3]));  /* 0084f8fe MOV byte ptr [0xb4f169],BL */
    wr32(0xb4f234u, (uint32_t)(0x2fu));  /* 0084f904 MOV dword ptr [0xb4f234],0x2f */
    wr32(0xb4f058u, (uint32_t)(0x84ca40u));  /* 0084f90e MOV dword ptr [0xb4f058],0x84ca40 */
    wr32(0xb4f1a4u, (uint32_t)(c->r[3]));  /* 0084f918 MOV dword ptr [0xb4f1a4],EBX */
    wr32(0xb4f1a0u, (uint32_t)(c->r[3]));  /* 0084f91e MOV dword ptr [0xb4f1a0],EBX */
    wr8(0xb4f190u, (uint8_t)(0x1u));  /* 0084f924 MOV byte ptr [0xb4f190],0x1 */
    wr8(0xb4f225u, (uint8_t)((uint8_t)c->r[3]));  /* 0084f92b MOV byte ptr [0xb4f225],BL */
    wr8(0xb4f179u, (uint8_t)((uint8_t)c->r[3]));  /* 0084f931 MOV byte ptr [0xb4f179],BL */
    wr8(0xb4f16au, (uint8_t)((uint8_t)c->r[3]));  /* 0084f937 MOV byte ptr [0xb4f16a],BL */
    wr32(0xb4f220u, (uint32_t)(c->r[3]));  /* 0084f93d MOV dword ptr [0xb4f220],EBX */
    wr32(0xb4f240u, (uint32_t)(c->r[3]));  /* 0084f943 MOV dword ptr [0xb4f240],EBX */
    wr32(0xb4f05cu, (uint32_t)(c->r[3]));  /* 0084f949 MOV dword ptr [0xb4f05c],EBX */
    wr8(0xb4f178u, (uint8_t)(0x1u));  /* 0084f94f MOV byte ptr [0xb4f178],0x1 */
    wr8(0xb4f227u, (uint8_t)((uint8_t)c->r[3]));  /* 0084f956 MOV byte ptr [0xb4f227],BL */
    if (c->eflags_zf) { c->eip = 0x84f95cu; recomp_jump(c, 0x84f97cu); return; }  /* 0084f95c JE 0x84f97c */
    c->eip = 0x84f95cu; recomp_jump(c, 0x84f95eu); return;
}
__attribute__((noinline)) void fn_0084f95e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0084f95e MOV ESI,EAX */
    {   /* 0084f960 ADD EAX,0x4 */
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
    {   /* 0084f963 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f964 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84f966u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f964u; recomp_jump(c, 0x84f966u); return;
}
__attribute__((noinline)) void fn_0084f966(X86 *RECOMP_CTX c) {
    {   /* 0084f966 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84f968u; recomp_jump(c, 0x84f976u); return; }  /* 0084f968 JNE 0x84f976 */
    c->eip = 0x84f968u; recomp_jump(c, 0x84f96au); return;
}
__attribute__((noinline)) void fn_0084f96a(X86 *RECOMP_CTX c) {
    {   /* 0084f96a CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f96cu; recomp_jump(c, 0x84f976u); return; }  /* 0084f96c JE 0x84f976 */
    c->eip = 0x84f96cu; recomp_jump(c, 0x84f96eu); return;
}
__attribute__((noinline)) void fn_0084f96e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084f96e MOV EDX,dword ptr [ESI] */
    {   /* 0084f970 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084f972 MOV ECX,ESI */
    {   /* 0084f974 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84f976u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f974u; recomp_jump(c, 0x84f976u); return;
}
__attribute__((noinline)) void fn_0084f976(X86 *RECOMP_CTX c) {
    wr32(0xb4f3fcu, (uint32_t)(c->r[3]));  /* 0084f976 MOV dword ptr [0xb4f3fc],EBX */
    c->eip = 0x84f976u; recomp_jump(c, 0x84f97cu); return;
}
__attribute__((noinline)) void fn_0084f97c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f3d8u);  /* 0084f97c MOV ESI,dword ptr [0xb4f3d8] */
    {   /* 0084f982 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f984u; recomp_jump(c, 0x84f9a2u); return; }  /* 0084f984 JE 0x84f9a2 */
    c->eip = 0x84f984u; recomp_jump(c, 0x84f986u); return;
}
__attribute__((noinline)) void fn_0084f986(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084f986 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084f989 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f98a CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84f98cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f98au; recomp_jump(c, 0x84f98cu); return;
}
__attribute__((noinline)) void fn_0084f98c(X86 *RECOMP_CTX c) {
    {   /* 0084f98c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84f98eu; recomp_jump(c, 0x84f99cu); return; }  /* 0084f98e JNE 0x84f99c */
    c->eip = 0x84f98eu; recomp_jump(c, 0x84f990u); return;
}
__attribute__((noinline)) void fn_0084f990(X86 *RECOMP_CTX c) {
    {   /* 0084f990 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f992u; recomp_jump(c, 0x84f99cu); return; }  /* 0084f992 JE 0x84f99c */
    c->eip = 0x84f992u; recomp_jump(c, 0x84f994u); return;
}
__attribute__((noinline)) void fn_0084f994(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084f994 MOV EDX,dword ptr [ESI] */
    {   /* 0084f996 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084f998 MOV ECX,ESI */
    {   /* 0084f99a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84f99cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f99au; recomp_jump(c, 0x84f99cu); return;
}
__attribute__((noinline)) void fn_0084f99c(X86 *RECOMP_CTX c) {
    wr32(0xb4f3d8u, (uint32_t)(c->r[3]));  /* 0084f99c MOV dword ptr [0xb4f3d8],EBX */
    c->eip = 0x84f99cu; recomp_jump(c, 0x84f9a2u); return;
}
__attribute__((noinline)) void fn_0084f9a2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f400u);  /* 0084f9a2 MOV ESI,dword ptr [0xb4f400] */
    {   /* 0084f9a8 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f9aau; recomp_jump(c, 0x84f9c8u); return; }  /* 0084f9aa JE 0x84f9c8 */
    c->eip = 0x84f9aau; recomp_jump(c, 0x84f9acu); return;
}
__attribute__((noinline)) void fn_0084f9ac(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084f9ac LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084f9af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f9b0 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84f9b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f9b0u; recomp_jump(c, 0x84f9b2u); return;
}
__attribute__((noinline)) void fn_0084f9b2(X86 *RECOMP_CTX c) {
    {   /* 0084f9b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84f9b4u; recomp_jump(c, 0x84f9c2u); return; }  /* 0084f9b4 JNE 0x84f9c2 */
    c->eip = 0x84f9b4u; recomp_jump(c, 0x84f9b6u); return;
}
__attribute__((noinline)) void fn_0084f9b6(X86 *RECOMP_CTX c) {
    {   /* 0084f9b6 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f9b8u; recomp_jump(c, 0x84f9c2u); return; }  /* 0084f9b8 JE 0x84f9c2 */
    c->eip = 0x84f9b8u; recomp_jump(c, 0x84f9bau); return;
}
__attribute__((noinline)) void fn_0084f9ba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084f9ba MOV EDX,dword ptr [ESI] */
    {   /* 0084f9bc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084f9be MOV ECX,ESI */
    {   /* 0084f9c0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84f9c2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f9c0u; recomp_jump(c, 0x84f9c2u); return;
}
__attribute__((noinline)) void fn_0084f9c2(X86 *RECOMP_CTX c) {
    wr32(0xb4f400u, (uint32_t)(c->r[3]));  /* 0084f9c2 MOV dword ptr [0xb4f400],EBX */
    c->eip = 0x84f9c2u; recomp_jump(c, 0x84f9c8u); return;
}
__attribute__((noinline)) void fn_0084f9c8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f3c4u);  /* 0084f9c8 MOV ESI,dword ptr [0xb4f3c4] */
    {   /* 0084f9ce CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f9d0u; recomp_jump(c, 0x84f9eeu); return; }  /* 0084f9d0 JE 0x84f9ee */
    c->eip = 0x84f9d0u; recomp_jump(c, 0x84f9d2u); return;
}
__attribute__((noinline)) void fn_0084f9d2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084f9d2 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084f9d5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f9d6 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84f9d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f9d6u; recomp_jump(c, 0x84f9d8u); return;
}
__attribute__((noinline)) void fn_0084f9d8(X86 *RECOMP_CTX c) {
    {   /* 0084f9d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84f9dau; recomp_jump(c, 0x84f9e8u); return; }  /* 0084f9da JNE 0x84f9e8 */
    c->eip = 0x84f9dau; recomp_jump(c, 0x84f9dcu); return;
}
__attribute__((noinline)) void fn_0084f9dc(X86 *RECOMP_CTX c) {
    {   /* 0084f9dc CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f9deu; recomp_jump(c, 0x84f9e8u); return; }  /* 0084f9de JE 0x84f9e8 */
    c->eip = 0x84f9deu; recomp_jump(c, 0x84f9e0u); return;
}
__attribute__((noinline)) void fn_0084f9e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084f9e0 MOV EDX,dword ptr [ESI] */
    {   /* 0084f9e2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084f9e4 MOV ECX,ESI */
    {   /* 0084f9e6 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84f9e8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f9e6u; recomp_jump(c, 0x84f9e8u); return;
}
__attribute__((noinline)) void fn_0084f9e8(X86 *RECOMP_CTX c) {
    wr32(0xb4f3c4u, (uint32_t)(c->r[3]));  /* 0084f9e8 MOV dword ptr [0xb4f3c4],EBX */
    c->eip = 0x84f9e8u; recomp_jump(c, 0x84f9eeu); return;
}
__attribute__((noinline)) void fn_0084f9ee(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f40cu);  /* 0084f9ee MOV ESI,dword ptr [0xb4f40c] */
    {   /* 0084f9f4 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84f9f6u; recomp_jump(c, 0x84fa14u); return; }  /* 0084f9f6 JE 0x84fa14 */
    c->eip = 0x84f9f6u; recomp_jump(c, 0x84f9f8u); return;
}
__attribute__((noinline)) void fn_0084f9f8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084f9f8 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084f9fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084f9fc CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84f9feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84f9fcu; recomp_jump(c, 0x84f9feu); return;
}
__attribute__((noinline)) void fn_0084f9fe(X86 *RECOMP_CTX c) {
    {   /* 0084f9fe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fa00u; recomp_jump(c, 0x84fa0eu); return; }  /* 0084fa00 JNE 0x84fa0e */
    c->eip = 0x84fa00u; recomp_jump(c, 0x84fa02u); return;
}
__attribute__((noinline)) void fn_0084fa02(X86 *RECOMP_CTX c) {
    {   /* 0084fa02 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fa04u; recomp_jump(c, 0x84fa0eu); return; }  /* 0084fa04 JE 0x84fa0e */
    c->eip = 0x84fa04u; recomp_jump(c, 0x84fa06u); return;
}
__attribute__((noinline)) void fn_0084fa06(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084fa06 MOV EDX,dword ptr [ESI] */
    {   /* 0084fa08 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084fa0a MOV ECX,ESI */
    {   /* 0084fa0c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84fa0eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fa0cu; recomp_jump(c, 0x84fa0eu); return;
}
__attribute__((noinline)) void fn_0084fa0e(X86 *RECOMP_CTX c) {
    wr32(0xb4f40cu, (uint32_t)(c->r[3]));  /* 0084fa0e MOV dword ptr [0xb4f40c],EBX */
    c->eip = 0x84fa0eu; recomp_jump(c, 0x84fa14u); return;
}
__attribute__((noinline)) void fn_0084fa14(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f3dcu);  /* 0084fa14 MOV ESI,dword ptr [0xb4f3dc] */
    {   /* 0084fa1a CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fa1cu; recomp_jump(c, 0x84fa3au); return; }  /* 0084fa1c JE 0x84fa3a */
    c->eip = 0x84fa1cu; recomp_jump(c, 0x84fa1eu); return;
}
__attribute__((noinline)) void fn_0084fa1e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084fa1e LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084fa21 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fa22 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84fa24u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fa22u; recomp_jump(c, 0x84fa24u); return;
}
__attribute__((noinline)) void fn_0084fa24(X86 *RECOMP_CTX c) {
    {   /* 0084fa24 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fa26u; recomp_jump(c, 0x84fa34u); return; }  /* 0084fa26 JNE 0x84fa34 */
    c->eip = 0x84fa26u; recomp_jump(c, 0x84fa28u); return;
}
__attribute__((noinline)) void fn_0084fa28(X86 *RECOMP_CTX c) {
    {   /* 0084fa28 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fa2au; recomp_jump(c, 0x84fa34u); return; }  /* 0084fa2a JE 0x84fa34 */
    c->eip = 0x84fa2au; recomp_jump(c, 0x84fa2cu); return;
}
__attribute__((noinline)) void fn_0084fa2c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084fa2c MOV EDX,dword ptr [ESI] */
    {   /* 0084fa2e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084fa30 MOV ECX,ESI */
    {   /* 0084fa32 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84fa34u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fa32u; recomp_jump(c, 0x84fa34u); return;
}
__attribute__((noinline)) void fn_0084fa34(X86 *RECOMP_CTX c) {
    wr32(0xb4f3dcu, (uint32_t)(c->r[3]));  /* 0084fa34 MOV dword ptr [0xb4f3dc],EBX */
    c->eip = 0x84fa34u; recomp_jump(c, 0x84fa3au); return;
}
__attribute__((noinline)) void fn_0084fa3a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f408u);  /* 0084fa3a MOV ESI,dword ptr [0xb4f408] */
    {   /* 0084fa40 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fa42u; recomp_jump(c, 0x84fa60u); return; }  /* 0084fa42 JE 0x84fa60 */
    c->eip = 0x84fa42u; recomp_jump(c, 0x84fa44u); return;
}
__attribute__((noinline)) void fn_0084fa44(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084fa44 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084fa47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fa48 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84fa4au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fa48u; recomp_jump(c, 0x84fa4au); return;
}
__attribute__((noinline)) void fn_0084fa4a(X86 *RECOMP_CTX c) {
    {   /* 0084fa4a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fa4cu; recomp_jump(c, 0x84fa5au); return; }  /* 0084fa4c JNE 0x84fa5a */
    c->eip = 0x84fa4cu; recomp_jump(c, 0x84fa4eu); return;
}
__attribute__((noinline)) void fn_0084fa4e(X86 *RECOMP_CTX c) {
    {   /* 0084fa4e CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fa50u; recomp_jump(c, 0x84fa5au); return; }  /* 0084fa50 JE 0x84fa5a */
    c->eip = 0x84fa50u; recomp_jump(c, 0x84fa52u); return;
}
__attribute__((noinline)) void fn_0084fa52(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084fa52 MOV EDX,dword ptr [ESI] */
    {   /* 0084fa54 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084fa56 MOV ECX,ESI */
    {   /* 0084fa58 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84fa5au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fa58u; recomp_jump(c, 0x84fa5au); return;
}
__attribute__((noinline)) void fn_0084fa5a(X86 *RECOMP_CTX c) {
    wr32(0xb4f408u, (uint32_t)(c->r[3]));  /* 0084fa5a MOV dword ptr [0xb4f408],EBX */
    c->eip = 0x84fa5au; recomp_jump(c, 0x84fa60u); return;
}
__attribute__((noinline)) void fn_0084fa60(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f3ccu);  /* 0084fa60 MOV ESI,dword ptr [0xb4f3cc] */
    {   /* 0084fa66 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fa68u; recomp_jump(c, 0x84fa86u); return; }  /* 0084fa68 JE 0x84fa86 */
    c->eip = 0x84fa68u; recomp_jump(c, 0x84fa6au); return;
}
__attribute__((noinline)) void fn_0084fa6a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084fa6a LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084fa6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fa6e CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84fa70u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fa6eu; recomp_jump(c, 0x84fa70u); return;
}
__attribute__((noinline)) void fn_0084fa70(X86 *RECOMP_CTX c) {
    {   /* 0084fa70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fa72u; recomp_jump(c, 0x84fa80u); return; }  /* 0084fa72 JNE 0x84fa80 */
    c->eip = 0x84fa72u; recomp_jump(c, 0x84fa74u); return;
}
__attribute__((noinline)) void fn_0084fa74(X86 *RECOMP_CTX c) {
    {   /* 0084fa74 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fa76u; recomp_jump(c, 0x84fa80u); return; }  /* 0084fa76 JE 0x84fa80 */
    c->eip = 0x84fa76u; recomp_jump(c, 0x84fa78u); return;
}
__attribute__((noinline)) void fn_0084fa78(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084fa78 MOV EDX,dword ptr [ESI] */
    {   /* 0084fa7a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084fa7c MOV ECX,ESI */
    {   /* 0084fa7e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84fa80u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fa7eu; recomp_jump(c, 0x84fa80u); return;
}
__attribute__((noinline)) void fn_0084fa80(X86 *RECOMP_CTX c) {
    wr32(0xb4f3ccu, (uint32_t)(c->r[3]));  /* 0084fa80 MOV dword ptr [0xb4f3cc],EBX */
    c->eip = 0x84fa80u; recomp_jump(c, 0x84fa86u); return;
}
__attribute__((noinline)) void fn_0084fa86(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f3f8u);  /* 0084fa86 MOV ESI,dword ptr [0xb4f3f8] */
    {   /* 0084fa8c CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fa8eu; recomp_jump(c, 0x84faacu); return; }  /* 0084fa8e JE 0x84faac */
    c->eip = 0x84fa8eu; recomp_jump(c, 0x84fa90u); return;
}
__attribute__((noinline)) void fn_0084fa90(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084fa90 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084fa93 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fa94 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84fa96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fa94u; recomp_jump(c, 0x84fa96u); return;
}
__attribute__((noinline)) void fn_0084fa96(X86 *RECOMP_CTX c) {
    {   /* 0084fa96 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fa98u; recomp_jump(c, 0x84faa6u); return; }  /* 0084fa98 JNE 0x84faa6 */
    c->eip = 0x84fa98u; recomp_jump(c, 0x84fa9au); return;
}
__attribute__((noinline)) void fn_0084fa9a(X86 *RECOMP_CTX c) {
    {   /* 0084fa9a CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fa9cu; recomp_jump(c, 0x84faa6u); return; }  /* 0084fa9c JE 0x84faa6 */
    c->eip = 0x84fa9cu; recomp_jump(c, 0x84fa9eu); return;
}
__attribute__((noinline)) void fn_0084fa9e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084fa9e MOV EDX,dword ptr [ESI] */
    {   /* 0084faa0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084faa2 MOV ECX,ESI */
    {   /* 0084faa4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84faa6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84faa4u; recomp_jump(c, 0x84faa6u); return;
}
__attribute__((noinline)) void fn_0084faa6(X86 *RECOMP_CTX c) {
    wr32(0xb4f3f8u, (uint32_t)(c->r[3]));  /* 0084faa6 MOV dword ptr [0xb4f3f8],EBX */
    c->eip = 0x84faa6u; recomp_jump(c, 0x84faacu); return;
}
__attribute__((noinline)) void fn_0084faac(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f420u);  /* 0084faac MOV ESI,dword ptr [0xb4f420] */
    {   /* 0084fab2 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fab4u; recomp_jump(c, 0x84fad2u); return; }  /* 0084fab4 JE 0x84fad2 */
    c->eip = 0x84fab4u; recomp_jump(c, 0x84fab6u); return;
}
__attribute__((noinline)) void fn_0084fab6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084fab6 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084fab9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084faba CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84fabcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fabau; recomp_jump(c, 0x84fabcu); return;
}
__attribute__((noinline)) void fn_0084fabc(X86 *RECOMP_CTX c) {
    {   /* 0084fabc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fabeu; recomp_jump(c, 0x84faccu); return; }  /* 0084fabe JNE 0x84facc */
    c->eip = 0x84fabeu; recomp_jump(c, 0x84fac0u); return;
}
__attribute__((noinline)) void fn_0084fac0(X86 *RECOMP_CTX c) {
    {   /* 0084fac0 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fac2u; recomp_jump(c, 0x84faccu); return; }  /* 0084fac2 JE 0x84facc */
    c->eip = 0x84fac2u; recomp_jump(c, 0x84fac4u); return;
}
__attribute__((noinline)) void fn_0084fac4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084fac4 MOV EDX,dword ptr [ESI] */
    {   /* 0084fac6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084fac8 MOV ECX,ESI */
    {   /* 0084faca CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84faccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84facau; recomp_jump(c, 0x84faccu); return;
}
__attribute__((noinline)) void fn_0084facc(X86 *RECOMP_CTX c) {
    wr32(0xb4f420u, (uint32_t)(c->r[3]));  /* 0084facc MOV dword ptr [0xb4f420],EBX */
    c->eip = 0x84faccu; recomp_jump(c, 0x84fad2u); return;
}
__attribute__((noinline)) void fn_0084fad2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f3e0u);  /* 0084fad2 MOV ESI,dword ptr [0xb4f3e0] */
    {   /* 0084fad8 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fadau; recomp_jump(c, 0x84faf8u); return; }  /* 0084fada JE 0x84faf8 */
    c->eip = 0x84fadau; recomp_jump(c, 0x84fadcu); return;
}
__attribute__((noinline)) void fn_0084fadc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084fadc LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084fadf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fae0 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84fae2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fae0u; recomp_jump(c, 0x84fae2u); return;
}
__attribute__((noinline)) void fn_0084fae2(X86 *RECOMP_CTX c) {
    {   /* 0084fae2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fae4u; recomp_jump(c, 0x84faf2u); return; }  /* 0084fae4 JNE 0x84faf2 */
    c->eip = 0x84fae4u; recomp_jump(c, 0x84fae6u); return;
}
__attribute__((noinline)) void fn_0084fae6(X86 *RECOMP_CTX c) {
    {   /* 0084fae6 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fae8u; recomp_jump(c, 0x84faf2u); return; }  /* 0084fae8 JE 0x84faf2 */
    c->eip = 0x84fae8u; recomp_jump(c, 0x84faeau); return;
}
__attribute__((noinline)) void fn_0084faea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084faea MOV EDX,dword ptr [ESI] */
    {   /* 0084faec PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084faee MOV ECX,ESI */
    {   /* 0084faf0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84faf2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84faf0u; recomp_jump(c, 0x84faf2u); return;
}
__attribute__((noinline)) void fn_0084faf2(X86 *RECOMP_CTX c) {
    wr32(0xb4f3e0u, (uint32_t)(c->r[3]));  /* 0084faf2 MOV dword ptr [0xb4f3e0],EBX */
    c->eip = 0x84faf2u; recomp_jump(c, 0x84faf8u); return;
}
__attribute__((noinline)) void fn_0084faf8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f41cu);  /* 0084faf8 MOV ESI,dword ptr [0xb4f41c] */
    {   /* 0084fafe CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fb00u; recomp_jump(c, 0x84fb1eu); return; }  /* 0084fb00 JE 0x84fb1e */
    c->eip = 0x84fb00u; recomp_jump(c, 0x84fb02u); return;
}
__attribute__((noinline)) void fn_0084fb02(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084fb02 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084fb05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fb06 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84fb08u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fb06u; recomp_jump(c, 0x84fb08u); return;
}
__attribute__((noinline)) void fn_0084fb08(X86 *RECOMP_CTX c) {
    {   /* 0084fb08 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fb0au; recomp_jump(c, 0x84fb18u); return; }  /* 0084fb0a JNE 0x84fb18 */
    c->eip = 0x84fb0au; recomp_jump(c, 0x84fb0cu); return;
}
__attribute__((noinline)) void fn_0084fb0c(X86 *RECOMP_CTX c) {
    {   /* 0084fb0c CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fb0eu; recomp_jump(c, 0x84fb18u); return; }  /* 0084fb0e JE 0x84fb18 */
    c->eip = 0x84fb0eu; recomp_jump(c, 0x84fb10u); return;
}
__attribute__((noinline)) void fn_0084fb10(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084fb10 MOV EDX,dword ptr [ESI] */
    {   /* 0084fb12 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084fb14 MOV ECX,ESI */
    {   /* 0084fb16 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84fb18u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fb16u; recomp_jump(c, 0x84fb18u); return;
}
__attribute__((noinline)) void fn_0084fb18(X86 *RECOMP_CTX c) {
    wr32(0xb4f41cu, (uint32_t)(c->r[3]));  /* 0084fb18 MOV dword ptr [0xb4f41c],EBX */
    c->eip = 0x84fb18u; recomp_jump(c, 0x84fb1eu); return;
}
__attribute__((noinline)) void fn_0084fb1e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f3f4u);  /* 0084fb1e MOV ESI,dword ptr [0xb4f3f4] */
    {   /* 0084fb24 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fb26u; recomp_jump(c, 0x84fb44u); return; }  /* 0084fb26 JE 0x84fb44 */
    c->eip = 0x84fb26u; recomp_jump(c, 0x84fb28u); return;
}
__attribute__((noinline)) void fn_0084fb28(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084fb28 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084fb2b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fb2c CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84fb2eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fb2cu; recomp_jump(c, 0x84fb2eu); return;
}
__attribute__((noinline)) void fn_0084fb2e(X86 *RECOMP_CTX c) {
    {   /* 0084fb2e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fb30u; recomp_jump(c, 0x84fb3eu); return; }  /* 0084fb30 JNE 0x84fb3e */
    c->eip = 0x84fb30u; recomp_jump(c, 0x84fb32u); return;
}
__attribute__((noinline)) void fn_0084fb32(X86 *RECOMP_CTX c) {
    {   /* 0084fb32 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fb34u; recomp_jump(c, 0x84fb3eu); return; }  /* 0084fb34 JE 0x84fb3e */
    c->eip = 0x84fb34u; recomp_jump(c, 0x84fb36u); return;
}
__attribute__((noinline)) void fn_0084fb36(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084fb36 MOV EDX,dword ptr [ESI] */
    {   /* 0084fb38 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084fb3a MOV ECX,ESI */
    {   /* 0084fb3c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84fb3eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fb3cu; recomp_jump(c, 0x84fb3eu); return;
}
__attribute__((noinline)) void fn_0084fb3e(X86 *RECOMP_CTX c) {
    wr32(0xb4f3f4u, (uint32_t)(c->r[3]));  /* 0084fb3e MOV dword ptr [0xb4f3f4],EBX */
    c->eip = 0x84fb3eu; recomp_jump(c, 0x84fb44u); return;
}
__attribute__((noinline)) void fn_0084fb44(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f404u);  /* 0084fb44 MOV ESI,dword ptr [0xb4f404] */
    {   /* 0084fb4a CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb4f22cu, (uint32_t)(c->r[3]));  /* 0084fb4c MOV dword ptr [0xb4f22c],EBX */
    wr32(0xb4f228u, (uint32_t)(c->r[3]));  /* 0084fb52 MOV dword ptr [0xb4f228],EBX */
    wr8(0xb4f224u, (uint8_t)((uint8_t)c->r[3]));  /* 0084fb58 MOV byte ptr [0xb4f224],BL */
    wr8(0xb4f230u, (uint8_t)((uint8_t)c->r[3]));  /* 0084fb5e MOV byte ptr [0xb4f230],BL */
    wr8(0xb4f239u, (uint8_t)((uint8_t)c->r[3]));  /* 0084fb64 MOV byte ptr [0xb4f239],BL */
    wr32(0xb4f258u, (uint32_t)(c->r[3]));  /* 0084fb6a MOV dword ptr [0xb4f258],EBX */
    if (c->eflags_zf) { c->eip = 0x84fb70u; recomp_jump(c, 0x84fb8eu); return; }  /* 0084fb70 JE 0x84fb8e */
    c->eip = 0x84fb70u; recomp_jump(c, 0x84fb72u); return;
}
__attribute__((noinline)) void fn_0084fb72(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084fb72 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084fb75 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fb76 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84fb78u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fb76u; recomp_jump(c, 0x84fb78u); return;
}
__attribute__((noinline)) void fn_0084fb78(X86 *RECOMP_CTX c) {
    {   /* 0084fb78 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fb7au; recomp_jump(c, 0x84fb88u); return; }  /* 0084fb7a JNE 0x84fb88 */
    c->eip = 0x84fb7au; recomp_jump(c, 0x84fb7cu); return;
}
__attribute__((noinline)) void fn_0084fb7c(X86 *RECOMP_CTX c) {
    {   /* 0084fb7c CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fb7eu; recomp_jump(c, 0x84fb88u); return; }  /* 0084fb7e JE 0x84fb88 */
    c->eip = 0x84fb7eu; recomp_jump(c, 0x84fb80u); return;
}
__attribute__((noinline)) void fn_0084fb80(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084fb80 MOV EDX,dword ptr [ESI] */
    {   /* 0084fb82 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084fb84 MOV ECX,ESI */
    {   /* 0084fb86 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84fb88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fb86u; recomp_jump(c, 0x84fb88u); return;
}
__attribute__((noinline)) void fn_0084fb88(X86 *RECOMP_CTX c) {
    wr32(0xb4f404u, (uint32_t)(c->r[3]));  /* 0084fb88 MOV dword ptr [0xb4f404],EBX */
    c->eip = 0x84fb88u; recomp_jump(c, 0x84fb8eu); return;
}
__attribute__((noinline)) void fn_0084fb8e(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa57cc0u));  /* 0084fb8e FLD double ptr [0xa57cc0] */
    c->r[6] = rd32(0xb4f424u);  /* 0084fb94 MOV ESI,dword ptr [0xb4f424] */
    {   /* 0084fb9a CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0084fb9c FSIN */
    wr8(0xb4f19du, (uint8_t)((uint8_t)c->r[3]));  /* 0084fb9e MOV byte ptr [0xb4f19d],BL */
    wr8(0xb4f226u, (uint8_t)((uint8_t)c->r[3]));  /* 0084fba4 MOV byte ptr [0xb4f226],BL */
    wr8(0xb4f1adu, (uint8_t)((uint8_t)c->r[3]));  /* 0084fbaa MOV byte ptr [0xb4f1ad],BL */
    fpush(c, rdf64(0xa57cc0u));  /* 0084fbb0 FLD double ptr [0xa57cc0] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0084fbb6 FCOS */
    fxch(c, 1);  /* 0084fbb8 FXCH ST0,ST1 */
    fxch(c, 1);  /* 0084fbba FXCH ST0,ST1 */
    {   /* 0084fbbc FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    fpush(c, rdf64(0xa25630u));  /* 0084fbbe FLD double ptr [0xa25630] */
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0084fbc4 FSIN */
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 0084fbc6 FST float ptr [ESP + 0x10] */
    fpush(c, rdf64(0xa25630u));  /* 0084fbca FLD double ptr [0xa25630] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0084fbd0 FCOS */
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 0084fbd2 FST float ptr [ESP + 0x10] */
    {   /* 0084fbd6 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 0084fbd8 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 0084fbda FSTP float ptr [0xad2528] */
        wrf32(0xad2528u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x84fbe0u; recomp_jump(c, 0x84fbfeu); return; }  /* 0084fbe0 JE 0x84fbfe */
    c->eip = 0x84fbe0u; recomp_jump(c, 0x84fbe2u); return;
}
__attribute__((noinline)) void fn_0084fbe2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084fbe2 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084fbe5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fbe6 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84fbe8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fbe6u; recomp_jump(c, 0x84fbe8u); return;
}
__attribute__((noinline)) void fn_0084fbe8(X86 *RECOMP_CTX c) {
    {   /* 0084fbe8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fbeau; recomp_jump(c, 0x84fbf8u); return; }  /* 0084fbea JNE 0x84fbf8 */
    c->eip = 0x84fbeau; recomp_jump(c, 0x84fbecu); return;
}
__attribute__((noinline)) void fn_0084fbec(X86 *RECOMP_CTX c) {
    {   /* 0084fbec CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fbeeu; recomp_jump(c, 0x84fbf8u); return; }  /* 0084fbee JE 0x84fbf8 */
    c->eip = 0x84fbeeu; recomp_jump(c, 0x84fbf0u); return;
}
__attribute__((noinline)) void fn_0084fbf0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084fbf0 MOV EDX,dword ptr [ESI] */
    {   /* 0084fbf2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084fbf4 MOV ECX,ESI */
    {   /* 0084fbf6 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84fbf8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fbf6u; recomp_jump(c, 0x84fbf8u); return;
}
__attribute__((noinline)) void fn_0084fbf8(X86 *RECOMP_CTX c) {
    wr32(0xb4f424u, (uint32_t)(c->r[3]));  /* 0084fbf8 MOV dword ptr [0xb4f424],EBX */
    c->eip = 0x84fbf8u; recomp_jump(c, 0x84fbfeu); return;
}
__attribute__((noinline)) void fn_0084fbfe(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f428u);  /* 0084fbfe MOV ESI,dword ptr [0xb4f428] */
    {   /* 0084fc04 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(0xb4f168u, (uint8_t)((uint8_t)c->r[3]));  /* 0084fc06 MOV byte ptr [0xb4f168],BL */
    if (c->eflags_zf) { c->eip = 0x84fc0cu; recomp_jump(c, 0x84fc2au); return; }  /* 0084fc0c JE 0x84fc2a */
    c->eip = 0x84fc0cu; recomp_jump(c, 0x84fc0eu); return;
}
__attribute__((noinline)) void fn_0084fc0e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0084fc0e LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0084fc11 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fc12 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x84fc14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fc12u; recomp_jump(c, 0x84fc14u); return;
}
__attribute__((noinline)) void fn_0084fc14(X86 *RECOMP_CTX c) {
    {   /* 0084fc14 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fc16u; recomp_jump(c, 0x84fc24u); return; }  /* 0084fc16 JNE 0x84fc24 */
    c->eip = 0x84fc16u; recomp_jump(c, 0x84fc18u); return;
}
__attribute__((noinline)) void fn_0084fc18(X86 *RECOMP_CTX c) {
    {   /* 0084fc18 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fc1au; recomp_jump(c, 0x84fc24u); return; }  /* 0084fc1a JE 0x84fc24 */
    c->eip = 0x84fc1au; recomp_jump(c, 0x84fc1cu); return;
}
__attribute__((noinline)) void fn_0084fc1c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0084fc1c MOV EDX,dword ptr [ESI] */
    {   /* 0084fc1e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0084fc20 MOV ECX,ESI */
    {   /* 0084fc22 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x84fc24u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fc22u; recomp_jump(c, 0x84fc24u); return;
}
__attribute__((noinline)) void fn_0084fc24(X86 *RECOMP_CTX c) {
    wr32(0xb4f428u, (uint32_t)(c->r[3]));  /* 0084fc24 MOV dword ptr [0xb4f428],EBX */
    c->eip = 0x84fc24u; recomp_jump(c, 0x84fc2au); return;
}
__attribute__((noinline)) void fn_0084fc2a(X86 *RECOMP_CTX c) {
    {   /* 0084fc2a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0084fc2b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 0084fc2c MOV EAX,EBP */
    {   /* 0084fc2e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr8(0xb4f1acu, (uint8_t)((uint8_t)c->r[3]));  /* 0084fc2f MOV byte ptr [0xb4f1ac],BL */
    {   /* 0084fc35 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0084fc36 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084fc37 RET */
}
__attribute__((noinline)) void fn_0084fc40(X86 *RECOMP_CTX c) {
    {   /* 0084fc40 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fc42 PUSH 0x98d53b */
        uint32_t v_ = 0x98d53bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0084fc47 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0084fc4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0084fc4e MOV dword ptr FS:[0x0],ESP */
    {   /* 0084fc55 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xb4f404u);  /* 0084fc56 MOV EAX,dword ptr [0xb4f404] */
    {   /* 0084fc5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fc5du; recomp_jump(c, 0x84fcd8u); return; }  /* 0084fc5d JNE 0x84fcd8 */
    c->eip = 0x84fc5du; recomp_jump(c, 0x84fc5fu); return;
}
__attribute__((noinline)) void fn_0084fc5f(X86 *RECOMP_CTX c) {
    {   /* 0084fc5f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fc60 PUSH 0x1bb8 */
        uint32_t v_ = 0x1bb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fc65 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fc6au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x84fc65u; recomp_jump(c, 0x84fc6au); return;
}
__attribute__((noinline)) void fn_0084fc6a(X86 *RECOMP_CTX c) {
    {   /* 0084fc6a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0084fc6d MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0084fc71 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0084fc73 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x84fc7bu; recomp_jump(c, 0x84fc88u); return; }  /* 0084fc7b JE 0x84fc88 */
    c->eip = 0x84fc7bu; recomp_jump(c, 0x84fc7du); return;
}
__attribute__((noinline)) void fn_0084fc7d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0084fc7d MOV ECX,EAX */
    {   /* 0084fc7f CALL 0x85afb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fc84u);
        recomp_call(c, 0x85afb0u);
    }
    c->eip = 0x84fc7fu; recomp_jump(c, 0x84fc84u); return;
}
__attribute__((noinline)) void fn_0084fc84(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0084fc84 MOV ESI,EAX */
    c->eip = 0x84fc86u; recomp_jump(c, 0x84fc8au); return;  /* 0084fc86 JMP 0x84fc8a */
}
__attribute__((noinline)) void fn_0084fc88(X86 *RECOMP_CTX c) {
    {   /* 0084fc88 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x84fc88u; recomp_jump(c, 0x84fc8au); return;
}
__attribute__((noinline)) void fn_0084fc8a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f404u);  /* 0084fc8a MOV EAX,dword ptr [0xb4f404] */
    {   /* 0084fc8f CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0084fc91 MOV dword ptr [ESP + 0x10],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x84fc99u; recomp_jump(c, 0x84fcd7u); return; }  /* 0084fc99 JE 0x84fcd7 */
    c->eip = 0x84fc99u; recomp_jump(c, 0x84fc9bu); return;
}
__attribute__((noinline)) void fn_0084fc9b(X86 *RECOMP_CTX c) {
    {   /* 0084fc9b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fc9du; recomp_jump(c, 0x84fcbdu); return; }  /* 0084fc9d JE 0x84fcbd */
    c->eip = 0x84fc9du; recomp_jump(c, 0x84fc9fu); return;
}
__attribute__((noinline)) void fn_0084fc9f(X86 *RECOMP_CTX c) {
    {   /* 0084fc9f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0084fca0 MOV EDI,EAX */
    {   /* 0084fca2 ADD EAX,0x4 */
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
    {   /* 0084fca5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fca6 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x84fcacu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fca6u; recomp_jump(c, 0x84fcacu); return;
}
__attribute__((noinline)) void fn_0084fcac(X86 *RECOMP_CTX c) {
    {   /* 0084fcac TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fcaeu; recomp_jump(c, 0x84fcbcu); return; }  /* 0084fcae JNE 0x84fcbc */
    c->eip = 0x84fcaeu; recomp_jump(c, 0x84fcb0u); return;
}
__attribute__((noinline)) void fn_0084fcb0(X86 *RECOMP_CTX c) {
    {   /* 0084fcb0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fcb2u; recomp_jump(c, 0x84fcbcu); return; }  /* 0084fcb2 JE 0x84fcbc */
    c->eip = 0x84fcb2u; recomp_jump(c, 0x84fcb4u); return;
}
__attribute__((noinline)) void fn_0084fcb4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0084fcb4 MOV EAX,dword ptr [EDI] */
    {   /* 0084fcb6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0084fcb8 MOV ECX,EDI */
    {   /* 0084fcba CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x84fcbcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fcbau; recomp_jump(c, 0x84fcbcu); return;
}
__attribute__((noinline)) void fn_0084fcbc(X86 *RECOMP_CTX c) {
    {   /* 0084fcbc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x84fcbcu; recomp_jump(c, 0x84fcbdu); return;
}
__attribute__((noinline)) void fn_0084fcbd(X86 *RECOMP_CTX c) {
    {   /* 0084fcbd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0084fcbf MOV EAX,ESI */
    wr32(0xb4f404u, (uint32_t)(c->r[0]));  /* 0084fcc1 MOV dword ptr [0xb4f404],EAX */
    if (c->eflags_zf) { c->eip = 0x84fcc6u; recomp_jump(c, 0x84fcd7u); return; }  /* 0084fcc6 JE 0x84fcd7 */
    c->eip = 0x84fcc6u; recomp_jump(c, 0x84fcc8u); return;
}
__attribute__((noinline)) void fn_0084fcc8(X86 *RECOMP_CTX c) {
    {   /* 0084fcc8 ADD ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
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
    {   /* 0084fccb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fccc CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x84fcd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84fcccu; recomp_jump(c, 0x84fcd2u); return;
}
__attribute__((noinline)) void fn_0084fcd2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f404u);  /* 0084fcd2 MOV EAX,dword ptr [0xb4f404] */
    c->eip = 0x84fcd2u; recomp_jump(c, 0x84fcd7u); return;
}
__attribute__((noinline)) void fn_0084fcd7(X86 *RECOMP_CTX c) {
    {   /* 0084fcd7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x84fcd7u; recomp_jump(c, 0x84fcd8u); return;
}
__attribute__((noinline)) void fn_0084fcd8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0084fcd8 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0084fcdc MOV dword ptr FS:[0x0],ECX */
    {   /* 0084fce3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084fce6 RET */
}
__attribute__((noinline)) void fn_0084fcf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0084fcf0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0084fcf6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fcf8 PUSH 0x98d5a8 */
        uint32_t v_ = 0x98d5a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fcfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0084fcfe MOV dword ptr FS:[0x0],ESP */
    {   /* 0084fd05 SUB ESP,0x78 */
        uint32_t a_ = c->r[4], b_ = 0x78u;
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
    {   /* 0084fd08 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fd09 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x90u));  /* 0084fd0a MOV EBP,dword ptr [ESP + 0x90] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0084fd11 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0084fd14 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fd15 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084fd17 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084fd19 CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084fd1b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x84fd1cu; recomp_jump(c, 0x84fd34u); return; }  /* 0084fd1c JE 0x84fd34 */
    c->eip = 0x84fd1cu; recomp_jump(c, 0x84fd1eu); return;
}
__attribute__((noinline)) void fn_0084fd1e(X86 *RECOMP_CTX c) {
    {   /* 0084fd1e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fd20 PUSH 0xa010e0 */
        uint32_t v_ = 0xa010e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fd25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fd26 CALL 0x962c4d */
        c->r[4] -= 4; wr32(c->r[4], 0x84fd2bu);
        recomp_call(c, 0x962c4du);
    }
    c->eip = 0x84fd26u; recomp_jump(c, 0x84fd2bu); return;
}
__attribute__((noinline)) void fn_0084fd2b(X86 *RECOMP_CTX c) {
    {   /* 0084fd2b ADD ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    {   /* 0084fd2e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fd30u; recomp_jump(c, 0x84fd34u); return; }  /* 0084fd30 JNE 0x84fd34 */
    c->eip = 0x84fd30u; recomp_jump(c, 0x84fd32u); return;
}
__attribute__((noinline)) void fn_0084fd32(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0084fd32 MOV BL,0x1 */
    c->eip = 0x84fd32u; recomp_jump(c, 0x84fd34u); return;
}
__attribute__((noinline)) void fn_0084fd34(X86 *RECOMP_CTX c) {
    {   /* 0084fd34 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fd36 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fd3bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x84fd36u; recomp_jump(c, 0x84fd3bu); return;
}
__attribute__((noinline)) void fn_0084fd3b(X86 *RECOMP_CTX c) {
    {   /* 0084fd3b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[0]));  /* 0084fd3e MOV dword ptr [ESP + 0x60],EAX */
    {   /* 0084fd42 CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[6]));  /* 0084fd44 MOV dword ptr [ESP + 0x90],ESI */
    if (c->eflags_zf) { c->eip = 0x84fd4bu; recomp_jump(c, 0x84fd5cu); return; }  /* 0084fd4b JE 0x84fd5c */
    c->eip = 0x84fd4bu; recomp_jump(c, 0x84fd4du); return;
}
__attribute__((noinline)) void fn_0084fd4d(X86 *RECOMP_CTX c) {
    {   /* 0084fd4d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0084fd4f MOV ECX,EAX */
    {   /* 0084fd51 CALL 0x87b290 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fd56u);
        recomp_call(c, 0x87b290u);
    }
    c->eip = 0x84fd51u; recomp_jump(c, 0x84fd56u); return;
}
__attribute__((noinline)) void fn_0084fd56(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0084fd56 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x84fd5au; recomp_jump(c, 0x84fd60u); return;  /* 0084fd5a JMP 0x84fd60 */
}
__attribute__((noinline)) void fn_0084fd5c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0084fd5c MOV dword ptr [ESP + 0x1c],ESI */
    c->eip = 0x84fd5cu; recomp_jump(c, 0x84fd60u); return;
}
__attribute__((noinline)) void fn_0084fd60(X86 *RECOMP_CTX c) {
    {   /* 0084fd60 OR EDI,0xffffffff */
        uint32_t r_ = (c->r[7] | 0xffffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0084fd63 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[7]));  /* 0084fd65 MOV dword ptr [ESP + 0x90],EDI */
    if (c->eflags_zf) { c->eip = 0x84fd6cu; recomp_jump(c, 0x84fe21u); return; }  /* 0084fd6c JE 0x84fe21 */
    c->eip = 0x84fd6cu; recomp_jump(c, 0x84fd72u); return;
}
__attribute__((noinline)) void fn_0084fd72(X86 *RECOMP_CTX c) {
    {   /* 0084fd72 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fd74 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fd79u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x84fd74u; recomp_jump(c, 0x84fd79u); return;
}
__attribute__((noinline)) void fn_0084fd79(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0084fd79 MOV ESI,EAX */
    {   /* 0084fd7b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[6]));  /* 0084fd7e MOV dword ptr [ESP + 0x60],ESI */
    {   /* 0084fd82 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x1u));  /* 0084fd84 MOV dword ptr [ESP + 0x90],0x1 */
    if (c->eflags_zf) { c->eip = 0x84fd8fu; recomp_jump(c, 0x84fda4u); return; }  /* 0084fd8f JE 0x84fda4 */
    c->eip = 0x84fd8fu; recomp_jump(c, 0x84fd91u); return;
}
__attribute__((noinline)) void fn_0084fd91(X86 *RECOMP_CTX c) {
    {   /* 0084fd91 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fd96 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fd98 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fd9a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fd9b CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fda0u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x84fd9bu; recomp_jump(c, 0x84fda0u); return;
}
__attribute__((noinline)) void fn_0084fda0(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[6];  /* 0084fda0 MOV EBX,ESI */
    c->eip = 0x84fda2u; recomp_jump(c, 0x84fda6u); return;  /* 0084fda2 JMP 0x84fda6 */
}
__attribute__((noinline)) void fn_0084fda4(X86 *RECOMP_CTX c) {
    {   /* 0084fda4 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x84fda4u; recomp_jump(c, 0x84fda6u); return;
}
__attribute__((noinline)) void fn_0084fda6(X86 *RECOMP_CTX c) {
    {   /* 0084fda6 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[7]));  /* 0084fda8 MOV dword ptr [ESP + 0x94],EDI */
    {   /* 0084fdaf CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fdb4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x84fdafu; recomp_jump(c, 0x84fdb4u); return;
}
__attribute__((noinline)) void fn_0084fdb4(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0084fdb4 MOV ESI,EAX */
    {   /* 0084fdb6 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[6]));  /* 0084fdb9 MOV dword ptr [ESP + 0x60],ESI */
    {   /* 0084fdbd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x2u));  /* 0084fdbf MOV dword ptr [ESP + 0x90],0x2 */
    if (c->eflags_zf) { c->eip = 0x84fdcau; recomp_jump(c, 0x84fddfu); return; }  /* 0084fdca JE 0x84fddf */
    c->eip = 0x84fdcau; recomp_jump(c, 0x84fdccu); return;
}
__attribute__((noinline)) void fn_0084fdcc(X86 *RECOMP_CTX c) {
    {   /* 0084fdcc PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fdd1 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fdd3 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fdd5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fdd6 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fddbu);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x84fdd6u; recomp_jump(c, 0x84fddbu); return;
}
__attribute__((noinline)) void fn_0084fddb(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[6];  /* 0084fddb MOV EDX,ESI */
    c->eip = 0x84fdddu; recomp_jump(c, 0x84fde1u); return;  /* 0084fddd JMP 0x84fde1 */
}
__attribute__((noinline)) void fn_0084fddf(X86 *RECOMP_CTX c) {
    {   /* 0084fddf XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x84fddfu; recomp_jump(c, 0x84fde1u); return;
}
__attribute__((noinline)) void fn_0084fde1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0084fde1 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = 0xcu;  /* 0084fde5 MOV ECX,0xc */
    c->r[6] = 0xad1f8cu;  /* 0084fdea MOV ESI,0xad1f8c */
    c->r[7] = c->r[3];  /* 0084fdef MOV EDI,EBX */
    rep_movsd(c);  /* 0084fdf1 MOVSD.REP */
    c->r[7] = c->r[2];  /* 0084fdf3 MOV EDI,EDX */
    c->r[1] = 0xcu;  /* 0084fdf5 MOV ECX,0xc */
    c->r[6] = 0xad1fbcu;  /* 0084fdfa MOV ESI,0xad1fbc */
    rep_movsd(c);  /* 0084fdff MOVSD.REP */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[3]));  /* 0084fe01 MOV dword ptr [EAX + 0xc],EBX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[2]));  /* 0084fe04 MOV dword ptr [EAX + 0x10],EDX */
    c->r[2] = rd32((c->r[5] + 0x208u));  /* 0084fe07 MOV EDX,dword ptr [EBP + 0x208] */
    c->r[7] = rd32((c->r[2] + 0x20u));  /* 0084fe0d MOV EDI,dword ptr [EDX + 0x20] */
    c->r[1] = 0xcu;  /* 0084fe10 MOV ECX,0xc */
    c->r[6] = 0xad1fecu;  /* 0084fe15 MOV ESI,0xad1fec */
    rep_movsd(c);  /* 0084fe1a MOVSD.REP */
    c->eip = 0x84fe1cu; recomp_jump(c, 0x85052eu); return;  /* 0084fe1c JMP 0x85052e */
}
__attribute__((noinline)) void fn_0084fe21(X86 *RECOMP_CTX c) {
    {   /* 0084fe21 PUSH 0xa57e74 */
        uint32_t v_ = 0xa57e74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0084fe26 MOV ECX,EBP */
    {   /* 0084fe28 CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fe2du);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x84fe28u; recomp_jump(c, 0x84fe2du); return;
}
__attribute__((noinline)) void fn_0084fe2d(X86 *RECOMP_CTX c) {
    {   /* 0084fe2d CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84fe2fu; recomp_jump(c, 0x84ff19u); return; }  /* 0084fe2f JE 0x84ff19 */
    c->eip = 0x84fe2fu; recomp_jump(c, 0x84fe35u); return;
}
__attribute__((noinline)) void fn_0084fe35(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x208u));  /* 0084fe35 MOV ECX,dword ptr [EBP + 0x208] */
    c->r[6] = (uint32_t)(rd16((c->r[1] + 0x8u)));  /* 0084fe3b MOVZX ESI,word ptr [ECX + 0x8] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0084fe3f MOV EAX,dword ptr [EAX + 0xc] */
    c->r[3] = (c->r[6] + c->r[6] * 2u);  /* 0084fe42 LEA EBX,dword ptr [ESI + ESI*0x2] */
    c->r[3] = shl32_f(c, c->r[3], 0x2u);  /* 0084fe45 SHL EBX,0x2 */
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 0084fe48 MOV dword ptr [ESP + 0x54],EAX */
    {   /* 0084fe4c ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 0084fe4e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 0084fe4f MOV dword ptr [ESP + 0x5c],EAX */
    {   /* 0084fe53 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fe58u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x84fe53u; recomp_jump(c, 0x84fe58u); return;
}
__attribute__((noinline)) void fn_0084fe58(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0084fe58 MOV EDI,EAX */
    {   /* 0084fe5a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[7]));  /* 0084fe5d MOV dword ptr [ESP + 0x60],EDI */
    {   /* 0084fe61 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x3u));  /* 0084fe63 MOV dword ptr [ESP + 0x90],0x3 */
    if (c->eflags_zf) { c->eip = 0x84fe6eu; recomp_jump(c, 0x84fe80u); return; }  /* 0084fe6e JE 0x84fe80 */
    c->eip = 0x84fe6eu; recomp_jump(c, 0x84fe70u); return;
}
__attribute__((noinline)) void fn_0084fe70(X86 *RECOMP_CTX c) {
    {   /* 0084fe70 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fe75 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fe76 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fe78 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084fe79 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fe7eu);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x84fe79u; recomp_jump(c, 0x84fe7eu); return;
}
__attribute__((noinline)) void fn_0084fe7e(X86 *RECOMP_CTX c) {
    c->eip = 0x84fe7eu; recomp_jump(c, 0x84fe82u); return;  /* 0084fe7e JMP 0x84fe82 */
}
__attribute__((noinline)) void fn_0084fe80(X86 *RECOMP_CTX c) {
    {   /* 0084fe80 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x84fe80u; recomp_jump(c, 0x84fe82u); return;
}
__attribute__((noinline)) void fn_0084fe82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0084fe82 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0084fe86 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x94u), (uint32_t)(0xffffffffu));  /* 0084fe87 MOV dword ptr [ESP + 0x94],0xffffffff */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[7]));  /* 0084fe92 MOV dword ptr [ECX + 0xc],EDI */
    {   /* 0084fe95 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fe9au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x84fe95u; recomp_jump(c, 0x84fe9au); return;
}
__attribute__((noinline)) void fn_0084fe9a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0084fe9a MOV EDI,EAX */
    {   /* 0084fe9c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[7]));  /* 0084fe9f MOV dword ptr [ESP + 0x60],EDI */
    {   /* 0084fea3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x4u));  /* 0084fea5 MOV dword ptr [ESP + 0x90],0x4 */
    if (c->eflags_zf) { c->eip = 0x84feb0u; recomp_jump(c, 0x84fec2u); return; }  /* 0084feb0 JE 0x84fec2 */
    c->eip = 0x84feb0u; recomp_jump(c, 0x84feb2u); return;
}
__attribute__((noinline)) void fn_0084feb2(X86 *RECOMP_CTX c) {
    {   /* 0084feb2 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084feb7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084feb8 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084feba PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084febb CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x84fec0u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x84febbu; recomp_jump(c, 0x84fec0u); return;
}
__attribute__((noinline)) void fn_0084fec0(X86 *RECOMP_CTX c) {
    c->eip = 0x84fec0u; recomp_jump(c, 0x84fec4u); return;  /* 0084fec0 JMP 0x84fec4 */
}
__attribute__((noinline)) void fn_0084fec2(X86 *RECOMP_CTX c) {
    {   /* 0084fec2 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x84fec2u; recomp_jump(c, 0x84fec4u); return;
}
__attribute__((noinline)) void fn_0084fec4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0084fec4 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[6] = rd32((c->r[4] + 0x58u));  /* 0084fec8 MOV ESI,dword ptr [ESP + 0x58] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[7]));  /* 0084fecc MOV dword ptr [EAX + 0x10],EDI */
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 0084fecf MOV EDI,dword ptr [EAX + 0xc] */
    c->r[1] = c->r[3];  /* 0084fed2 MOV ECX,EBX */
    c->r[2] = c->r[1];  /* 0084fed4 MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0084fed6 SHR ECX,0x2 */
    rep_movsd(c);  /* 0084fed9 MOVSD.REP */
    c->r[1] = c->r[2];  /* 0084fedb MOV ECX,EDX */
    {   /* 0084fedd AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0084fee0 MOVSB.REP */
    c->r[6] = rd32((c->r[4] + 0x54u));  /* 0084fee2 MOV ESI,dword ptr [ESP + 0x54] */
    c->r[1] = c->r[3];  /* 0084fee6 MOV ECX,EBX */
    c->r[3] = c->r[0];  /* 0084fee8 MOV EBX,EAX */
    c->r[7] = rd32((c->r[3] + 0x10u));  /* 0084feea MOV EDI,dword ptr [EBX + 0x10] */
    c->r[0] = c->r[1];  /* 0084feed MOV EAX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0084feef SHR ECX,0x2 */
    rep_movsd(c);  /* 0084fef2 MOVSD.REP */
    c->r[1] = c->r[0];  /* 0084fef4 MOV ECX,EAX */
    {   /* 0084fef6 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0084fef9 MOVSB.REP */
    {   /* 0084fefb PUSH 0xa57e74 */
        uint32_t v_ = 0xa57e74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0084ff00 MOV ECX,EBP */
    wr32((c->r[4] + 0x94u), (uint32_t)(0xffffffffu));  /* 0084ff02 MOV dword ptr [ESP + 0x94],0xffffffff */
    {   /* 0084ff0d CALL 0x6f1b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ff12u);
        recomp_call(c, 0x6f1b20u);
    }
    c->eip = 0x84ff0du; recomp_jump(c, 0x84ff12u); return;
}
__attribute__((noinline)) void fn_0084ff12(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0084ff12 MOV EAX,EBX */
    c->eip = 0x84ff14u; recomp_jump(c, 0x85052eu); return;  /* 0084ff14 JMP 0x85052e */
}
__attribute__((noinline)) void fn_0084ff19(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0084ff19 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0084ff1c CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84ff1eu; recomp_jump(c, 0x84ff47u); return; }  /* 0084ff1e JE 0x84ff47 */
    c->eip = 0x84ff1eu; recomp_jump(c, 0x84ff20u); return;
}
__attribute__((noinline)) void fn_0084ff20(X86 *RECOMP_CTX c) {
    {   /* 0084ff20 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ff22 PUSH 0xa0dda4 */
        uint32_t v_ = 0xa0dda4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ff27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ff28 CALL 0x962760 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ff2du);
        recomp_call(c, 0x962760u);
    }
    c->eip = 0x84ff28u; recomp_jump(c, 0x84ff2du); return;
}
__attribute__((noinline)) void fn_0084ff2d(X86 *RECOMP_CTX c) {
    {   /* 0084ff2d ADD ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    {   /* 0084ff30 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84ff32u; recomp_jump(c, 0x84ff47u); return; }  /* 0084ff32 JE 0x84ff47 */
    c->eip = 0x84ff32u; recomp_jump(c, 0x84ff34u); return;
}
__attribute__((noinline)) void fn_0084ff34(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0084ff34 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0084ff37 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ff38 PUSH 0xa57e34 */
        uint32_t v_ = 0xa57e34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ff3d CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ff42u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x84ff3du; recomp_jump(c, 0x84ff42u); return;
}
__attribute__((noinline)) void fn_0084ff42(X86 *RECOMP_CTX c) {
    {   /* 0084ff42 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    c->eip = 0x84ff45u; recomp_jump(c, 0x84ff76u); return;  /* 0084ff45 JMP 0x84ff76 */
}
__attribute__((noinline)) void fn_0084ff47(X86 *RECOMP_CTX c) {
    {   /* 0084ff47 CMP dword ptr [EBP + 0x8],ESI */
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
    if (!c->eflags_zf) { c->eip = 0x84ff4au; recomp_jump(c, 0x84ff76u); return; }  /* 0084ff4a JNE 0x84ff76 */
    c->eip = 0x84ff4au; recomp_jump(c, 0x84ff4cu); return;
}
__attribute__((noinline)) void fn_0084ff4c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x104u));  /* 0084ff4c MOV EAX,dword ptr [EBP + 0x104] */
    {   /* 0084ff52 CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x84ff54u; recomp_jump(c, 0x84ff69u); return; }  /* 0084ff54 JE 0x84ff69 */
    c->eip = 0x84ff54u; recomp_jump(c, 0x84ff56u); return;
}
__attribute__((noinline)) void fn_0084ff56(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0084ff56 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0084ff59 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ff5a PUSH 0xa57df8 */
        uint32_t v_ = 0xa57df8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ff5f CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ff64u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x84ff5fu; recomp_jump(c, 0x84ff64u); return;
}
__attribute__((noinline)) void fn_0084ff64(X86 *RECOMP_CTX c) {
    {   /* 0084ff64 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    c->eip = 0x84ff67u; recomp_jump(c, 0x84ff76u); return;  /* 0084ff67 JMP 0x84ff76 */
}
__attribute__((noinline)) void fn_0084ff69(X86 *RECOMP_CTX c) {
    {   /* 0084ff69 PUSH 0xa57dc0 */
        uint32_t v_ = 0xa57dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ff6e CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ff73u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x84ff6eu; recomp_jump(c, 0x84ff73u); return;
}
__attribute__((noinline)) void fn_0084ff73(X86 *RECOMP_CTX c) {
    {   /* 0084ff73 ADD ESP,0x4 */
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
    c->eip = 0x84ff73u; recomp_jump(c, 0x84ff76u); return;
}
__attribute__((noinline)) void fn_0084ff76(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0084ff76 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0084ff79 MOV ECX,EBP */
    {   /* 0084ff7b CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x84ff7eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84ff7bu; recomp_jump(c, 0x84ff7eu); return;
}
__attribute__((noinline)) void fn_0084ff7e(X86 *RECOMP_CTX c) {
    {   /* 0084ff7e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84ff80u; recomp_jump(c, 0x84ff96u); return; }  /* 0084ff80 JNE 0x84ff96 */
    c->eip = 0x84ff80u; recomp_jump(c, 0x84ff82u); return;
}
__attribute__((noinline)) void fn_0084ff82(X86 *RECOMP_CTX c) {
    {   /* 0084ff82 PUSH 0xa57d40 */
        uint32_t v_ = 0xa57d40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ff87 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ff8cu);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x84ff87u; recomp_jump(c, 0x84ff8cu); return;
}
__attribute__((noinline)) void fn_0084ff8c(X86 *RECOMP_CTX c) {
    {   /* 0084ff8c ADD ESP,0x4 */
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
    {   /* 0084ff8f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x84ff91u; recomp_jump(c, 0x85052eu); return;  /* 0084ff91 JMP 0x85052e */
}
__attribute__((noinline)) void fn_0084ff96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0084ff96 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0084ff99 MOV ECX,EBP */
    {   /* 0084ff9b CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x84ff9eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x84ff9bu; recomp_jump(c, 0x84ff9eu); return;
}
__attribute__((noinline)) void fn_0084ff9e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0084ff9e MOV ESI,EAX */
    c->r[0] = rd32((c->r[6] + 0x208u));  /* 0084ffa0 MOV EAX,dword ptr [ESI + 0x208] */
    c->r[7] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 0084ffa6 MOVZX EDI,word ptr [EAX + 0x8] */
    c->r[1] = (uint32_t)(rd16((c->r[0] + 0x40u)));  /* 0084ffaa MOVZX ECX,word ptr [EAX + 0x40] */
    c->r[2] = rd32((c->r[0] + 0x20u));  /* 0084ffae MOV EDX,dword ptr [EAX + 0x20] */
    c->r[3] = rd32((c->r[0] + 0x1cu));  /* 0084ffb1 MOV EBX,dword ptr [EAX + 0x1c] */
    c->r[5] = rd32((c->r[0] + 0x28u));  /* 0084ffb4 MOV EBP,dword ptr [EAX + 0x28] */
    {   /* 0084ffb7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ffb8 PUSH 0xb48ec8 */
        uint32_t v_ = 0xb48ec8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[6]));  /* 0084ffbd MOV dword ptr [ESP + 0x64],ESI */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0084ffc1 MOV dword ptr [ESP + 0x38],EDI */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[1]));  /* 0084ffc5 MOV dword ptr [ESP + 0x5c],ECX */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[2]));  /* 0084ffc9 MOV dword ptr [ESP + 0x60],EDX */
    {   /* 0084ffcd CALL 0x405030 */
        c->r[4] -= 4; wr32(c->r[4], 0x84ffd2u);
        recomp_call(c, 0x405030u);
    }
    c->eip = 0x84ffcdu; recomp_jump(c, 0x84ffd2u); return;
}
__attribute__((noinline)) void fn_0084ffd2(X86 *RECOMP_CTX c) {
    {   /* 0084ffd2 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    {   /* 0084ffd5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[0]));  /* 0084ffd7 MOV byte ptr [ESP + 0x13],AL */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0084ffdb MOV dword ptr [ESP + 0x40],0x0 */
    if (c->eflags_zf) { c->eip = 0x84ffe3u; recomp_jump(c, 0x84fff2u); return; }  /* 0084ffe3 JE 0x84fff2 */
    c->eip = 0x84ffe3u; recomp_jump(c, 0x84ffe5u); return;
}
__attribute__((noinline)) void fn_0084ffe5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x208u));  /* 0084ffe5 MOV ESI,dword ptr [ESI + 0x208] */
    c->r[0] = rd32((c->r[6] + 0x4cu));  /* 0084ffeb MOV EAX,dword ptr [ESI + 0x4c] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0084ffee MOV dword ptr [ESP + 0x40],EAX */
    c->eip = 0x84ffeeu; recomp_jump(c, 0x84fff2u); return;
}
__attribute__((noinline)) void fn_0084fff2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x58u));  /* 0084fff2 MOV EAX,dword ptr [ESP + 0x58] */
    {   /* 0084fff6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x84fff8u; recomp_jump(c, 0x85000eu); return; }  /* 0084fff8 JNE 0x85000e */
    c->eip = 0x84fff8u; recomp_jump(c, 0x84fffau); return;
}
__attribute__((noinline)) void fn_0084fffa(X86 *RECOMP_CTX c) {
    {   /* 0084fffa PUSH 0xa57cc8 */
        uint32_t v_ = 0xa57cc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0084ffff CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x850004u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x84ffffu; recomp_jump(c, 0x850004u); return;
}
bool unit_0084c3a5(X86* c, uint32_t va) {
    switch (va) {
    case 0x84c3a5: fn_0084c3a5(c); return true;
    case 0x84c3b2: fn_0084c3b2(c); return true;
    case 0x84c3b6: fn_0084c3b6(c); return true;
    case 0x84c3c1: fn_0084c3c1(c); return true;
    case 0x84c40a: fn_0084c40a(c); return true;
    case 0x84c425: fn_0084c425(c); return true;
    case 0x84c430: fn_0084c430(c); return true;
    case 0x84c435: fn_0084c435(c); return true;
    case 0x84c43b: fn_0084c43b(c); return true;
    case 0x84c450: fn_0084c450(c); return true;
    case 0x84c481: fn_0084c481(c); return true;
    case 0x84c49c: fn_0084c49c(c); return true;
    case 0x84c4a6: fn_0084c4a6(c); return true;
    case 0x84c4d0: fn_0084c4d0(c); return true;
    case 0x84c4e0: fn_0084c4e0(c); return true;
    case 0x84c511: fn_0084c511(c); return true;
    case 0x84c581: fn_0084c581(c); return true;
    case 0x84c600: fn_0084c600(c); return true;
    case 0x84c625: fn_0084c625(c); return true;
    case 0x84c656: fn_0084c656(c); return true;
    case 0x84c66b: fn_0084c66b(c); return true;
    case 0x84c68c: fn_0084c68c(c); return true;
    case 0x84c6b2: fn_0084c6b2(c); return true;
    case 0x84c6c7: fn_0084c6c7(c); return true;
    case 0x84c6e8: fn_0084c6e8(c); return true;
    case 0x84c6fe: fn_0084c6fe(c); return true;
    case 0x84c732: fn_0084c732(c); return true;
    case 0x84c740: fn_0084c740(c); return true;
    case 0x84c775: fn_0084c775(c); return true;
    case 0x84c782: fn_0084c782(c); return true;
    case 0x84c791: fn_0084c791(c); return true;
    case 0x84c798: fn_0084c798(c); return true;
    case 0x84c935: fn_0084c935(c); return true;
    case 0x84c94a: fn_0084c94a(c); return true;
    case 0x84c95b: fn_0084c95b(c); return true;
    case 0x84c970: fn_0084c970(c); return true;
    case 0x84c993: fn_0084c993(c); return true;
    case 0x84c9a8: fn_0084c9a8(c); return true;
    case 0x84c9bd: fn_0084c9bd(c); return true;
    case 0x84c9ce: fn_0084c9ce(c); return true;
    case 0x84c9e3: fn_0084c9e3(c); return true;
    case 0x84c9e9: fn_0084c9e9(c); return true;
    case 0x84c9fa: fn_0084c9fa(c); return true;
    case 0x84ca50: fn_0084ca50(c); return true;
    case 0x84ca70: fn_0084ca70(c); return true;
    case 0x84ca7a: fn_0084ca7a(c); return true;
    case 0x84ca92: fn_0084ca92(c); return true;
    case 0x84caa0: fn_0084caa0(c); return true;
    case 0x84caae: fn_0084caae(c); return true;
    case 0x84cab5: fn_0084cab5(c); return true;
    case 0x84cab9: fn_0084cab9(c); return true;
    case 0x84cabd: fn_0084cabd(c); return true;
    case 0x84cabf: fn_0084cabf(c); return true;
    case 0x84cac3: fn_0084cac3(c); return true;
    case 0x84cad0: fn_0084cad0(c); return true;
    case 0x84cada: fn_0084cada(c); return true;
    case 0x84cade: fn_0084cade(c); return true;
    case 0x84cae0: fn_0084cae0(c); return true;
    case 0x84caea: fn_0084caea(c); return true;
    case 0x84caf1: fn_0084caf1(c); return true;
    case 0x84cb02: fn_0084cb02(c); return true;
    case 0x84cb09: fn_0084cb09(c); return true;
    case 0x84cb22: fn_0084cb22(c); return true;
    case 0x84cb39: fn_0084cb39(c); return true;
    case 0x84cb3f: fn_0084cb3f(c); return true;
    case 0x84cb42: fn_0084cb42(c); return true;
    case 0x84cb51: fn_0084cb51(c); return true;
    case 0x84cb60: fn_0084cb60(c); return true;
    case 0x84cb70: fn_0084cb70(c); return true;
    case 0x84cb80: fn_0084cb80(c); return true;
    case 0x84cb8f: fn_0084cb8f(c); return true;
    case 0x84cb98: fn_0084cb98(c); return true;
    case 0x84cba5: fn_0084cba5(c); return true;
    case 0x84cbb1: fn_0084cbb1(c); return true;
    case 0x84cbb8: fn_0084cbb8(c); return true;
    case 0x84cbbd: fn_0084cbbd(c); return true;
    case 0x84cbc6: fn_0084cbc6(c); return true;
    case 0x84cbcb: fn_0084cbcb(c); return true;
    case 0x84cbd4: fn_0084cbd4(c); return true;
    case 0x84cbd9: fn_0084cbd9(c); return true;
    case 0x84cbe2: fn_0084cbe2(c); return true;
    case 0x84cbe9: fn_0084cbe9(c); return true;
    case 0x84cbf1: fn_0084cbf1(c); return true;
    case 0x84cbfa: fn_0084cbfa(c); return true;
    case 0x84cbff: fn_0084cbff(c); return true;
    case 0x84cc08: fn_0084cc08(c); return true;
    case 0x84cc0d: fn_0084cc0d(c); return true;
    case 0x84cc16: fn_0084cc16(c); return true;
    case 0x84cc1f: fn_0084cc1f(c); return true;
    case 0x84cc24: fn_0084cc24(c); return true;
    case 0x84cc2d: fn_0084cc2d(c); return true;
    case 0x84cc32: fn_0084cc32(c); return true;
    case 0x84cc3b: fn_0084cc3b(c); return true;
    case 0x84cc47: fn_0084cc47(c); return true;
    case 0x84cc4c: fn_0084cc4c(c); return true;
    case 0x84cc55: fn_0084cc55(c); return true;
    case 0x84cc5a: fn_0084cc5a(c); return true;
    case 0x84cc63: fn_0084cc63(c); return true;
    case 0x84cc68: fn_0084cc68(c); return true;
    case 0x84cc71: fn_0084cc71(c); return true;
    case 0x84cc7e: fn_0084cc7e(c); return true;
    case 0x84cc83: fn_0084cc83(c); return true;
    case 0x84cc8c: fn_0084cc8c(c); return true;
    case 0x84cc91: fn_0084cc91(c); return true;
    case 0x84cc9a: fn_0084cc9a(c); return true;
    case 0x84cc9f: fn_0084cc9f(c); return true;
    case 0x84cca8: fn_0084cca8(c); return true;
    case 0x84ccad: fn_0084ccad(c); return true;
    case 0x84ccb6: fn_0084ccb6(c); return true;
    case 0x84ccbb: fn_0084ccbb(c); return true;
    case 0x84ccc4: fn_0084ccc4(c); return true;
    case 0x84ccc9: fn_0084ccc9(c); return true;
    case 0x84ccd2: fn_0084ccd2(c); return true;
    case 0x84ccd7: fn_0084ccd7(c); return true;
    case 0x84cce0: fn_0084cce0(c); return true;
    case 0x84cce5: fn_0084cce5(c); return true;
    case 0x84ccee: fn_0084ccee(c); return true;
    case 0x84ccf3: fn_0084ccf3(c); return true;
    case 0x84ccfc: fn_0084ccfc(c); return true;
    case 0x84cd05: fn_0084cd05(c); return true;
    case 0x84cd0a: fn_0084cd0a(c); return true;
    case 0x84cd13: fn_0084cd13(c); return true;
    case 0x84cd18: fn_0084cd18(c); return true;
    case 0x84cd21: fn_0084cd21(c); return true;
    case 0x84cd26: fn_0084cd26(c); return true;
    case 0x84cd2f: fn_0084cd2f(c); return true;
    case 0x84cd34: fn_0084cd34(c); return true;
    case 0x84cd3d: fn_0084cd3d(c); return true;
    case 0x84cd46: fn_0084cd46(c); return true;
    case 0x84cd4b: fn_0084cd4b(c); return true;
    case 0x84cd54: fn_0084cd54(c); return true;
    case 0x84cd59: fn_0084cd59(c); return true;
    case 0x84cd62: fn_0084cd62(c); return true;
    case 0x84cd6a: fn_0084cd6a(c); return true;
    case 0x84cd6f: fn_0084cd6f(c); return true;
    case 0x84cd78: fn_0084cd78(c); return true;
    case 0x84cd83: fn_0084cd83(c); return true;
    case 0x84cd88: fn_0084cd88(c); return true;
    case 0x84cd8f: fn_0084cd8f(c); return true;
    case 0x84cd98: fn_0084cd98(c); return true;
    case 0x84ce10: fn_0084ce10(c); return true;
    case 0x84ce80: fn_0084ce80(c); return true;
    case 0x84ce8f: fn_0084ce8f(c); return true;
    case 0x84cea8: fn_0084cea8(c); return true;
    case 0x84ced0: fn_0084ced0(c); return true;
    case 0x84cee2: fn_0084cee2(c); return true;
    case 0x84cee7: fn_0084cee7(c); return true;
    case 0x84cf08: fn_0084cf08(c); return true;
    case 0x84cf14: fn_0084cf14(c); return true;
    case 0x84cf21: fn_0084cf21(c); return true;
    case 0x84cf2c: fn_0084cf2c(c); return true;
    case 0x84cf3b: fn_0084cf3b(c); return true;
    case 0x84cf40: fn_0084cf40(c); return true;
    case 0x84cf4b: fn_0084cf4b(c); return true;
    case 0x84cf5c: fn_0084cf5c(c); return true;
    case 0x84cf65: fn_0084cf65(c); return true;
    case 0x84cf6a: fn_0084cf6a(c); return true;
    case 0x84cf6f: fn_0084cf6f(c); return true;
    case 0x84cf8d: fn_0084cf8d(c); return true;
    case 0x84cf9d: fn_0084cf9d(c); return true;
    case 0x84cfa2: fn_0084cfa2(c); return true;
    case 0x84cfad: fn_0084cfad(c); return true;
    case 0x84cfb7: fn_0084cfb7(c); return true;
    case 0x84cfc1: fn_0084cfc1(c); return true;
    case 0x84cfc6: fn_0084cfc6(c); return true;
    case 0x84cfcd: fn_0084cfcd(c); return true;
    case 0x84cfd3: fn_0084cfd3(c); return true;
    case 0x84cfdf: fn_0084cfdf(c); return true;
    case 0x84cfe3: fn_0084cfe3(c); return true;
    case 0x84cfed: fn_0084cfed(c); return true;
    case 0x84cfee: fn_0084cfee(c); return true;
    case 0x84cffb: fn_0084cffb(c); return true;
    case 0x84d002: fn_0084d002(c); return true;
    case 0x84d011: fn_0084d011(c); return true;
    case 0x84d016: fn_0084d016(c); return true;
    case 0x84d021: fn_0084d021(c); return true;
    case 0x84d032: fn_0084d032(c); return true;
    case 0x84d03b: fn_0084d03b(c); return true;
    case 0x84d040: fn_0084d040(c); return true;
    case 0x84d04b: fn_0084d04b(c); return true;
    case 0x84d05a: fn_0084d05a(c); return true;
    case 0x84d070: fn_0084d070(c); return true;
    case 0x84d07d: fn_0084d07d(c); return true;
    case 0x84d082: fn_0084d082(c); return true;
    case 0x84d088: fn_0084d088(c); return true;
    case 0x84d08f: fn_0084d08f(c); return true;
    case 0x84d095: fn_0084d095(c); return true;
    case 0x84d09b: fn_0084d09b(c); return true;
    case 0x84d0a1: fn_0084d0a1(c); return true;
    case 0x84d0a7: fn_0084d0a7(c); return true;
    case 0x84d0ad: fn_0084d0ad(c); return true;
    case 0x84d0d0: fn_0084d0d0(c); return true;
    case 0x84d0db: fn_0084d0db(c); return true;
    case 0x84d0e2: fn_0084d0e2(c); return true;
    case 0x84d0e8: fn_0084d0e8(c); return true;
    case 0x84d0ee: fn_0084d0ee(c); return true;
    case 0x84d0f4: fn_0084d0f4(c); return true;
    case 0x84d120: fn_0084d120(c); return true;
    case 0x84d160: fn_0084d160(c); return true;
    case 0x84d180: fn_0084d180(c); return true;
    case 0x84d18f: fn_0084d18f(c); return true;
    case 0x84d195: fn_0084d195(c); return true;
    case 0x84d19c: fn_0084d19c(c); return true;
    case 0x84d19f: fn_0084d19f(c); return true;
    case 0x84d1a9: fn_0084d1a9(c); return true;
    case 0x84d1af: fn_0084d1af(c); return true;
    case 0x84d1b6: fn_0084d1b6(c); return true;
    case 0x84d1c4: fn_0084d1c4(c); return true;
    case 0x84d1d0: fn_0084d1d0(c); return true;
    case 0x84d1ea: fn_0084d1ea(c); return true;
    case 0x84d1f0: fn_0084d1f0(c); return true;
    case 0x84d20f: fn_0084d20f(c); return true;
    case 0x84d210: fn_0084d210(c); return true;
    case 0x84d22b: fn_0084d22b(c); return true;
    case 0x84d232: fn_0084d232(c); return true;
    case 0x84d240: fn_0084d240(c); return true;
    case 0x84d244: fn_0084d244(c); return true;
    case 0x84d252: fn_0084d252(c); return true;
    case 0x84d256: fn_0084d256(c); return true;
    case 0x84d264: fn_0084d264(c); return true;
    case 0x84d268: fn_0084d268(c); return true;
    case 0x84d276: fn_0084d276(c); return true;
    case 0x84d27a: fn_0084d27a(c); return true;
    case 0x84d288: fn_0084d288(c); return true;
    case 0x84d28c: fn_0084d28c(c); return true;
    case 0x84d29a: fn_0084d29a(c); return true;
    case 0x84d29e: fn_0084d29e(c); return true;
    case 0x84d2ac: fn_0084d2ac(c); return true;
    case 0x84d2b0: fn_0084d2b0(c); return true;
    case 0x84d2be: fn_0084d2be(c); return true;
    case 0x84d2c2: fn_0084d2c2(c); return true;
    case 0x84d2d0: fn_0084d2d0(c); return true;
    case 0x84d2d4: fn_0084d2d4(c); return true;
    case 0x84d2e2: fn_0084d2e2(c); return true;
    case 0x84d2e6: fn_0084d2e6(c); return true;
    case 0x84d2f4: fn_0084d2f4(c); return true;
    case 0x84d2f8: fn_0084d2f8(c); return true;
    case 0x84d306: fn_0084d306(c); return true;
    case 0x84d30a: fn_0084d30a(c); return true;
    case 0x84d318: fn_0084d318(c); return true;
    case 0x84d31c: fn_0084d31c(c); return true;
    case 0x84d32a: fn_0084d32a(c); return true;
    case 0x84d32e: fn_0084d32e(c); return true;
    case 0x84d33c: fn_0084d33c(c); return true;
    case 0x84d340: fn_0084d340(c); return true;
    case 0x84d34e: fn_0084d34e(c); return true;
    case 0x84d352: fn_0084d352(c); return true;
    case 0x84d360: fn_0084d360(c); return true;
    case 0x84d364: fn_0084d364(c); return true;
    case 0x84d372: fn_0084d372(c); return true;
    case 0x84d376: fn_0084d376(c); return true;
    case 0x84d384: fn_0084d384(c); return true;
    case 0x84d388: fn_0084d388(c); return true;
    case 0x84d396: fn_0084d396(c); return true;
    case 0x84d39a: fn_0084d39a(c); return true;
    case 0x84d3a8: fn_0084d3a8(c); return true;
    case 0x84d3ac: fn_0084d3ac(c); return true;
    case 0x84d3ba: fn_0084d3ba(c); return true;
    case 0x84d3be: fn_0084d3be(c); return true;
    case 0x84d3cc: fn_0084d3cc(c); return true;
    case 0x84d3d0: fn_0084d3d0(c); return true;
    case 0x84d3de: fn_0084d3de(c); return true;
    case 0x84d3e2: fn_0084d3e2(c); return true;
    case 0x84d3f0: fn_0084d3f0(c); return true;
    case 0x84d3f4: fn_0084d3f4(c); return true;
    case 0x84d402: fn_0084d402(c); return true;
    case 0x84d406: fn_0084d406(c); return true;
    case 0x84d414: fn_0084d414(c); return true;
    case 0x84d418: fn_0084d418(c); return true;
    case 0x84d426: fn_0084d426(c); return true;
    case 0x84d42a: fn_0084d42a(c); return true;
    case 0x84d438: fn_0084d438(c); return true;
    case 0x84d43c: fn_0084d43c(c); return true;
    case 0x84d44a: fn_0084d44a(c); return true;
    case 0x84d44e: fn_0084d44e(c); return true;
    case 0x84d45c: fn_0084d45c(c); return true;
    case 0x84d460: fn_0084d460(c); return true;
    case 0x84d46e: fn_0084d46e(c); return true;
    case 0x84d472: fn_0084d472(c); return true;
    case 0x84d480: fn_0084d480(c); return true;
    case 0x84d484: fn_0084d484(c); return true;
    case 0x84d492: fn_0084d492(c); return true;
    case 0x84d496: fn_0084d496(c); return true;
    case 0x84d4a4: fn_0084d4a4(c); return true;
    case 0x84d4a8: fn_0084d4a8(c); return true;
    case 0x84d4b6: fn_0084d4b6(c); return true;
    case 0x84d4ba: fn_0084d4ba(c); return true;
    case 0x84d4c8: fn_0084d4c8(c); return true;
    case 0x84d4cc: fn_0084d4cc(c); return true;
    case 0x84d4da: fn_0084d4da(c); return true;
    case 0x84d4de: fn_0084d4de(c); return true;
    case 0x84d4ec: fn_0084d4ec(c); return true;
    case 0x84d4f0: fn_0084d4f0(c); return true;
    case 0x84d4fe: fn_0084d4fe(c); return true;
    case 0x84d502: fn_0084d502(c); return true;
    case 0x84d510: fn_0084d510(c); return true;
    case 0x84d514: fn_0084d514(c); return true;
    case 0x84d522: fn_0084d522(c); return true;
    case 0x84d526: fn_0084d526(c); return true;
    case 0x84d534: fn_0084d534(c); return true;
    case 0x84d538: fn_0084d538(c); return true;
    case 0x84d546: fn_0084d546(c); return true;
    case 0x84d54a: fn_0084d54a(c); return true;
    case 0x84d558: fn_0084d558(c); return true;
    case 0x84d55c: fn_0084d55c(c); return true;
    case 0x84d56a: fn_0084d56a(c); return true;
    case 0x84d56e: fn_0084d56e(c); return true;
    case 0x84d57c: fn_0084d57c(c); return true;
    case 0x84d580: fn_0084d580(c); return true;
    case 0x84d58e: fn_0084d58e(c); return true;
    case 0x84d592: fn_0084d592(c); return true;
    case 0x84d5a0: fn_0084d5a0(c); return true;
    case 0x84d5a4: fn_0084d5a4(c); return true;
    case 0x84d5b2: fn_0084d5b2(c); return true;
    case 0x84d5b6: fn_0084d5b6(c); return true;
    case 0x84d5c4: fn_0084d5c4(c); return true;
    case 0x84d5c8: fn_0084d5c8(c); return true;
    case 0x84d5d6: fn_0084d5d6(c); return true;
    case 0x84d5da: fn_0084d5da(c); return true;
    case 0x84d5e8: fn_0084d5e8(c); return true;
    case 0x84d5ec: fn_0084d5ec(c); return true;
    case 0x84d5fa: fn_0084d5fa(c); return true;
    case 0x84d5fe: fn_0084d5fe(c); return true;
    case 0x84d60c: fn_0084d60c(c); return true;
    case 0x84d610: fn_0084d610(c); return true;
    case 0x84d61e: fn_0084d61e(c); return true;
    case 0x84d622: fn_0084d622(c); return true;
    case 0x84d630: fn_0084d630(c); return true;
    case 0x84d634: fn_0084d634(c); return true;
    case 0x84d642: fn_0084d642(c); return true;
    case 0x84d646: fn_0084d646(c); return true;
    case 0x84d654: fn_0084d654(c); return true;
    case 0x84d658: fn_0084d658(c); return true;
    case 0x84d666: fn_0084d666(c); return true;
    case 0x84d66a: fn_0084d66a(c); return true;
    case 0x84d678: fn_0084d678(c); return true;
    case 0x84d67c: fn_0084d67c(c); return true;
    case 0x84d68a: fn_0084d68a(c); return true;
    case 0x84d68e: fn_0084d68e(c); return true;
    case 0x84d69c: fn_0084d69c(c); return true;
    case 0x84d6a0: fn_0084d6a0(c); return true;
    case 0x84d6ae: fn_0084d6ae(c); return true;
    case 0x84d6b2: fn_0084d6b2(c); return true;
    case 0x84d6c0: fn_0084d6c0(c); return true;
    case 0x84d6c4: fn_0084d6c4(c); return true;
    case 0x84d6d2: fn_0084d6d2(c); return true;
    case 0x84d6d6: fn_0084d6d6(c); return true;
    case 0x84d6e4: fn_0084d6e4(c); return true;
    case 0x84d6e8: fn_0084d6e8(c); return true;
    case 0x84d6f6: fn_0084d6f6(c); return true;
    case 0x84d6fa: fn_0084d6fa(c); return true;
    case 0x84d708: fn_0084d708(c); return true;
    case 0x84d70c: fn_0084d70c(c); return true;
    case 0x84d71a: fn_0084d71a(c); return true;
    case 0x84d71e: fn_0084d71e(c); return true;
    case 0x84d72c: fn_0084d72c(c); return true;
    case 0x84d730: fn_0084d730(c); return true;
    case 0x84d73e: fn_0084d73e(c); return true;
    case 0x84d742: fn_0084d742(c); return true;
    case 0x84d750: fn_0084d750(c); return true;
    case 0x84d754: fn_0084d754(c); return true;
    case 0x84d762: fn_0084d762(c); return true;
    case 0x84d766: fn_0084d766(c); return true;
    case 0x84d774: fn_0084d774(c); return true;
    case 0x84d778: fn_0084d778(c); return true;
    case 0x84d786: fn_0084d786(c); return true;
    case 0x84d78a: fn_0084d78a(c); return true;
    case 0x84d798: fn_0084d798(c); return true;
    case 0x84d79c: fn_0084d79c(c); return true;
    case 0x84d7aa: fn_0084d7aa(c); return true;
    case 0x84d7ae: fn_0084d7ae(c); return true;
    case 0x84d7bc: fn_0084d7bc(c); return true;
    case 0x84d7c0: fn_0084d7c0(c); return true;
    case 0x84d7ce: fn_0084d7ce(c); return true;
    case 0x84d7d2: fn_0084d7d2(c); return true;
    case 0x84d7e0: fn_0084d7e0(c); return true;
    case 0x84d7e4: fn_0084d7e4(c); return true;
    case 0x84d7f2: fn_0084d7f2(c); return true;
    case 0x84d7f6: fn_0084d7f6(c); return true;
    case 0x84d804: fn_0084d804(c); return true;
    case 0x84d808: fn_0084d808(c); return true;
    case 0x84d816: fn_0084d816(c); return true;
    case 0x84d81a: fn_0084d81a(c); return true;
    case 0x84d828: fn_0084d828(c); return true;
    case 0x84d82c: fn_0084d82c(c); return true;
    case 0x84d83a: fn_0084d83a(c); return true;
    case 0x84d83e: fn_0084d83e(c); return true;
    case 0x84d84c: fn_0084d84c(c); return true;
    case 0x84d850: fn_0084d850(c); return true;
    case 0x84d85e: fn_0084d85e(c); return true;
    case 0x84d862: fn_0084d862(c); return true;
    case 0x84d870: fn_0084d870(c); return true;
    case 0x84d874: fn_0084d874(c); return true;
    case 0x84d882: fn_0084d882(c); return true;
    case 0x84d886: fn_0084d886(c); return true;
    case 0x84d894: fn_0084d894(c); return true;
    case 0x84d898: fn_0084d898(c); return true;
    case 0x84d8a6: fn_0084d8a6(c); return true;
    case 0x84d8aa: fn_0084d8aa(c); return true;
    case 0x84d8b8: fn_0084d8b8(c); return true;
    case 0x84d8bc: fn_0084d8bc(c); return true;
    case 0x84d8ca: fn_0084d8ca(c); return true;
    case 0x84d8ce: fn_0084d8ce(c); return true;
    case 0x84d8dc: fn_0084d8dc(c); return true;
    case 0x84d8e0: fn_0084d8e0(c); return true;
    case 0x84d8ee: fn_0084d8ee(c); return true;
    case 0x84d8f2: fn_0084d8f2(c); return true;
    case 0x84d900: fn_0084d900(c); return true;
    case 0x84d904: fn_0084d904(c); return true;
    case 0x84d912: fn_0084d912(c); return true;
    case 0x84d916: fn_0084d916(c); return true;
    case 0x84d924: fn_0084d924(c); return true;
    case 0x84d928: fn_0084d928(c); return true;
    case 0x84d936: fn_0084d936(c); return true;
    case 0x84d93a: fn_0084d93a(c); return true;
    case 0x84d948: fn_0084d948(c); return true;
    case 0x84d94c: fn_0084d94c(c); return true;
    case 0x84d95a: fn_0084d95a(c); return true;
    case 0x84d95e: fn_0084d95e(c); return true;
    case 0x84d96c: fn_0084d96c(c); return true;
    case 0x84d970: fn_0084d970(c); return true;
    case 0x84d97e: fn_0084d97e(c); return true;
    case 0x84d982: fn_0084d982(c); return true;
    case 0x84d990: fn_0084d990(c); return true;
    case 0x84d994: fn_0084d994(c); return true;
    case 0x84d9a2: fn_0084d9a2(c); return true;
    case 0x84d9a6: fn_0084d9a6(c); return true;
    case 0x84d9b4: fn_0084d9b4(c); return true;
    case 0x84d9b8: fn_0084d9b8(c); return true;
    case 0x84d9c6: fn_0084d9c6(c); return true;
    case 0x84d9ca: fn_0084d9ca(c); return true;
    case 0x84d9d8: fn_0084d9d8(c); return true;
    case 0x84d9dc: fn_0084d9dc(c); return true;
    case 0x84d9ea: fn_0084d9ea(c); return true;
    case 0x84d9ee: fn_0084d9ee(c); return true;
    case 0x84d9fc: fn_0084d9fc(c); return true;
    case 0x84da00: fn_0084da00(c); return true;
    case 0x84da0e: fn_0084da0e(c); return true;
    case 0x84da12: fn_0084da12(c); return true;
    case 0x84da20: fn_0084da20(c); return true;
    case 0x84da24: fn_0084da24(c); return true;
    case 0x84da32: fn_0084da32(c); return true;
    case 0x84da36: fn_0084da36(c); return true;
    case 0x84da44: fn_0084da44(c); return true;
    case 0x84da48: fn_0084da48(c); return true;
    case 0x84da56: fn_0084da56(c); return true;
    case 0x84da5a: fn_0084da5a(c); return true;
    case 0x84da68: fn_0084da68(c); return true;
    case 0x84da6c: fn_0084da6c(c); return true;
    case 0x84da7a: fn_0084da7a(c); return true;
    case 0x84da7e: fn_0084da7e(c); return true;
    case 0x84da8c: fn_0084da8c(c); return true;
    case 0x84da90: fn_0084da90(c); return true;
    case 0x84da9e: fn_0084da9e(c); return true;
    case 0x84daa2: fn_0084daa2(c); return true;
    case 0x84dab0: fn_0084dab0(c); return true;
    case 0x84dab4: fn_0084dab4(c); return true;
    case 0x84dac2: fn_0084dac2(c); return true;
    case 0x84dac6: fn_0084dac6(c); return true;
    case 0x84dad4: fn_0084dad4(c); return true;
    case 0x84dad8: fn_0084dad8(c); return true;
    case 0x84dae6: fn_0084dae6(c); return true;
    case 0x84daea: fn_0084daea(c); return true;
    case 0x84daf8: fn_0084daf8(c); return true;
    case 0x84dafc: fn_0084dafc(c); return true;
    case 0x84db0a: fn_0084db0a(c); return true;
    case 0x84db0e: fn_0084db0e(c); return true;
    case 0x84db1c: fn_0084db1c(c); return true;
    case 0x84db20: fn_0084db20(c); return true;
    case 0x84db2e: fn_0084db2e(c); return true;
    case 0x84db32: fn_0084db32(c); return true;
    case 0x84db40: fn_0084db40(c); return true;
    case 0x84db44: fn_0084db44(c); return true;
    case 0x84db52: fn_0084db52(c); return true;
    case 0x84db56: fn_0084db56(c); return true;
    case 0x84db64: fn_0084db64(c); return true;
    case 0x84db68: fn_0084db68(c); return true;
    case 0x84db76: fn_0084db76(c); return true;
    case 0x84db7a: fn_0084db7a(c); return true;
    case 0x84db88: fn_0084db88(c); return true;
    case 0x84db8c: fn_0084db8c(c); return true;
    case 0x84db9a: fn_0084db9a(c); return true;
    case 0x84db9e: fn_0084db9e(c); return true;
    case 0x84dbac: fn_0084dbac(c); return true;
    case 0x84dbb0: fn_0084dbb0(c); return true;
    case 0x84dbbe: fn_0084dbbe(c); return true;
    case 0x84dbc2: fn_0084dbc2(c); return true;
    case 0x84dbd0: fn_0084dbd0(c); return true;
    case 0x84dbd4: fn_0084dbd4(c); return true;
    case 0x84dbe2: fn_0084dbe2(c); return true;
    case 0x84dbe6: fn_0084dbe6(c); return true;
    case 0x84dbf4: fn_0084dbf4(c); return true;
    case 0x84dbf8: fn_0084dbf8(c); return true;
    case 0x84dc06: fn_0084dc06(c); return true;
    case 0x84dc0a: fn_0084dc0a(c); return true;
    case 0x84dc18: fn_0084dc18(c); return true;
    case 0x84dc1c: fn_0084dc1c(c); return true;
    case 0x84dc2a: fn_0084dc2a(c); return true;
    case 0x84dc2e: fn_0084dc2e(c); return true;
    case 0x84dc3c: fn_0084dc3c(c); return true;
    case 0x84dc40: fn_0084dc40(c); return true;
    case 0x84dc4e: fn_0084dc4e(c); return true;
    case 0x84dc52: fn_0084dc52(c); return true;
    case 0x84dc60: fn_0084dc60(c); return true;
    case 0x84dc64: fn_0084dc64(c); return true;
    case 0x84dc72: fn_0084dc72(c); return true;
    case 0x84dc76: fn_0084dc76(c); return true;
    case 0x84dc84: fn_0084dc84(c); return true;
    case 0x84dc88: fn_0084dc88(c); return true;
    case 0x84dc96: fn_0084dc96(c); return true;
    case 0x84dc9a: fn_0084dc9a(c); return true;
    case 0x84dca8: fn_0084dca8(c); return true;
    case 0x84dcac: fn_0084dcac(c); return true;
    case 0x84dcba: fn_0084dcba(c); return true;
    case 0x84dcbe: fn_0084dcbe(c); return true;
    case 0x84dccc: fn_0084dccc(c); return true;
    case 0x84dcd0: fn_0084dcd0(c); return true;
    case 0x84dcde: fn_0084dcde(c); return true;
    case 0x84dce2: fn_0084dce2(c); return true;
    case 0x84dcf0: fn_0084dcf0(c); return true;
    case 0x84dcf4: fn_0084dcf4(c); return true;
    case 0x84dd02: fn_0084dd02(c); return true;
    case 0x84dd06: fn_0084dd06(c); return true;
    case 0x84dd14: fn_0084dd14(c); return true;
    case 0x84dd18: fn_0084dd18(c); return true;
    case 0x84dd26: fn_0084dd26(c); return true;
    case 0x84dd2a: fn_0084dd2a(c); return true;
    case 0x84dd38: fn_0084dd38(c); return true;
    case 0x84dd3c: fn_0084dd3c(c); return true;
    case 0x84dd4a: fn_0084dd4a(c); return true;
    case 0x84dd4e: fn_0084dd4e(c); return true;
    case 0x84dd5c: fn_0084dd5c(c); return true;
    case 0x84dd60: fn_0084dd60(c); return true;
    case 0x84dd6e: fn_0084dd6e(c); return true;
    case 0x84dd72: fn_0084dd72(c); return true;
    case 0x84dd80: fn_0084dd80(c); return true;
    case 0x84dd84: fn_0084dd84(c); return true;
    case 0x84dd92: fn_0084dd92(c); return true;
    case 0x84dd96: fn_0084dd96(c); return true;
    case 0x84dda4: fn_0084dda4(c); return true;
    case 0x84dda8: fn_0084dda8(c); return true;
    case 0x84ddb6: fn_0084ddb6(c); return true;
    case 0x84ddba: fn_0084ddba(c); return true;
    case 0x84ddc8: fn_0084ddc8(c); return true;
    case 0x84ddcc: fn_0084ddcc(c); return true;
    case 0x84ddda: fn_0084ddda(c); return true;
    case 0x84ddde: fn_0084ddde(c); return true;
    case 0x84ddec: fn_0084ddec(c); return true;
    case 0x84ddf0: fn_0084ddf0(c); return true;
    case 0x84ddfe: fn_0084ddfe(c); return true;
    case 0x84de02: fn_0084de02(c); return true;
    case 0x84de10: fn_0084de10(c); return true;
    case 0x84de14: fn_0084de14(c); return true;
    case 0x84de22: fn_0084de22(c); return true;
    case 0x84de26: fn_0084de26(c); return true;
    case 0x84de34: fn_0084de34(c); return true;
    case 0x84de38: fn_0084de38(c); return true;
    case 0x84de46: fn_0084de46(c); return true;
    case 0x84de4a: fn_0084de4a(c); return true;
    case 0x84de58: fn_0084de58(c); return true;
    case 0x84de5c: fn_0084de5c(c); return true;
    case 0x84de6a: fn_0084de6a(c); return true;
    case 0x84de6e: fn_0084de6e(c); return true;
    case 0x84de7c: fn_0084de7c(c); return true;
    case 0x84de80: fn_0084de80(c); return true;
    case 0x84de8e: fn_0084de8e(c); return true;
    case 0x84de92: fn_0084de92(c); return true;
    case 0x84dea0: fn_0084dea0(c); return true;
    case 0x84dea4: fn_0084dea4(c); return true;
    case 0x84deb2: fn_0084deb2(c); return true;
    case 0x84deb6: fn_0084deb6(c); return true;
    case 0x84dec4: fn_0084dec4(c); return true;
    case 0x84dec8: fn_0084dec8(c); return true;
    case 0x84ded6: fn_0084ded6(c); return true;
    case 0x84deda: fn_0084deda(c); return true;
    case 0x84dee8: fn_0084dee8(c); return true;
    case 0x84deec: fn_0084deec(c); return true;
    case 0x84defa: fn_0084defa(c); return true;
    case 0x84defe: fn_0084defe(c); return true;
    case 0x84df0c: fn_0084df0c(c); return true;
    case 0x84df10: fn_0084df10(c); return true;
    case 0x84df1e: fn_0084df1e(c); return true;
    case 0x84df22: fn_0084df22(c); return true;
    case 0x84df30: fn_0084df30(c); return true;
    case 0x84df34: fn_0084df34(c); return true;
    case 0x84df42: fn_0084df42(c); return true;
    case 0x84df46: fn_0084df46(c); return true;
    case 0x84df54: fn_0084df54(c); return true;
    case 0x84df58: fn_0084df58(c); return true;
    case 0x84df66: fn_0084df66(c); return true;
    case 0x84df6a: fn_0084df6a(c); return true;
    case 0x84df78: fn_0084df78(c); return true;
    case 0x84df7c: fn_0084df7c(c); return true;
    case 0x84df8a: fn_0084df8a(c); return true;
    case 0x84df8e: fn_0084df8e(c); return true;
    case 0x84df9c: fn_0084df9c(c); return true;
    case 0x84dfa0: fn_0084dfa0(c); return true;
    case 0x84dfae: fn_0084dfae(c); return true;
    case 0x84dfb2: fn_0084dfb2(c); return true;
    case 0x84dfc0: fn_0084dfc0(c); return true;
    case 0x84dfc4: fn_0084dfc4(c); return true;
    case 0x84dfd2: fn_0084dfd2(c); return true;
    case 0x84dfd6: fn_0084dfd6(c); return true;
    case 0x84dfe4: fn_0084dfe4(c); return true;
    case 0x84dfe8: fn_0084dfe8(c); return true;
    case 0x84dff6: fn_0084dff6(c); return true;
    case 0x84dffa: fn_0084dffa(c); return true;
    case 0x84e008: fn_0084e008(c); return true;
    case 0x84e00c: fn_0084e00c(c); return true;
    case 0x84e01a: fn_0084e01a(c); return true;
    case 0x84e01e: fn_0084e01e(c); return true;
    case 0x84e02c: fn_0084e02c(c); return true;
    case 0x84e030: fn_0084e030(c); return true;
    case 0x84e03e: fn_0084e03e(c); return true;
    case 0x84e042: fn_0084e042(c); return true;
    case 0x84e050: fn_0084e050(c); return true;
    case 0x84e054: fn_0084e054(c); return true;
    case 0x84e062: fn_0084e062(c); return true;
    case 0x84e066: fn_0084e066(c); return true;
    case 0x84e074: fn_0084e074(c); return true;
    case 0x84e078: fn_0084e078(c); return true;
    case 0x84e086: fn_0084e086(c); return true;
    case 0x84e08a: fn_0084e08a(c); return true;
    case 0x84e098: fn_0084e098(c); return true;
    case 0x84e09c: fn_0084e09c(c); return true;
    case 0x84e0aa: fn_0084e0aa(c); return true;
    case 0x84e0ae: fn_0084e0ae(c); return true;
    case 0x84e0bc: fn_0084e0bc(c); return true;
    case 0x84e0c0: fn_0084e0c0(c); return true;
    case 0x84e0ce: fn_0084e0ce(c); return true;
    case 0x84e0d2: fn_0084e0d2(c); return true;
    case 0x84e0e0: fn_0084e0e0(c); return true;
    case 0x84e0e4: fn_0084e0e4(c); return true;
    case 0x84e0f2: fn_0084e0f2(c); return true;
    case 0x84e0f6: fn_0084e0f6(c); return true;
    case 0x84e104: fn_0084e104(c); return true;
    case 0x84e108: fn_0084e108(c); return true;
    case 0x84e116: fn_0084e116(c); return true;
    case 0x84e11a: fn_0084e11a(c); return true;
    case 0x84e128: fn_0084e128(c); return true;
    case 0x84e12c: fn_0084e12c(c); return true;
    case 0x84e13a: fn_0084e13a(c); return true;
    case 0x84e13e: fn_0084e13e(c); return true;
    case 0x84e14c: fn_0084e14c(c); return true;
    case 0x84e150: fn_0084e150(c); return true;
    case 0x84e15e: fn_0084e15e(c); return true;
    case 0x84e162: fn_0084e162(c); return true;
    case 0x84e170: fn_0084e170(c); return true;
    case 0x84e174: fn_0084e174(c); return true;
    case 0x84e182: fn_0084e182(c); return true;
    case 0x84e186: fn_0084e186(c); return true;
    case 0x84e194: fn_0084e194(c); return true;
    case 0x84e198: fn_0084e198(c); return true;
    case 0x84e1a6: fn_0084e1a6(c); return true;
    case 0x84e1aa: fn_0084e1aa(c); return true;
    case 0x84e1b8: fn_0084e1b8(c); return true;
    case 0x84e1bc: fn_0084e1bc(c); return true;
    case 0x84e1ca: fn_0084e1ca(c); return true;
    case 0x84e1ce: fn_0084e1ce(c); return true;
    case 0x84e1dc: fn_0084e1dc(c); return true;
    case 0x84e1e0: fn_0084e1e0(c); return true;
    case 0x84e1ee: fn_0084e1ee(c); return true;
    case 0x84e1f2: fn_0084e1f2(c); return true;
    case 0x84e200: fn_0084e200(c); return true;
    case 0x84e204: fn_0084e204(c); return true;
    case 0x84e212: fn_0084e212(c); return true;
    case 0x84e216: fn_0084e216(c); return true;
    case 0x84e224: fn_0084e224(c); return true;
    case 0x84e228: fn_0084e228(c); return true;
    case 0x84e236: fn_0084e236(c); return true;
    case 0x84e23a: fn_0084e23a(c); return true;
    case 0x84e248: fn_0084e248(c); return true;
    case 0x84e24c: fn_0084e24c(c); return true;
    case 0x84e25a: fn_0084e25a(c); return true;
    case 0x84e25e: fn_0084e25e(c); return true;
    case 0x84e26c: fn_0084e26c(c); return true;
    case 0x84e270: fn_0084e270(c); return true;
    case 0x84e27e: fn_0084e27e(c); return true;
    case 0x84e282: fn_0084e282(c); return true;
    case 0x84e290: fn_0084e290(c); return true;
    case 0x84e294: fn_0084e294(c); return true;
    case 0x84e2a2: fn_0084e2a2(c); return true;
    case 0x84e2a6: fn_0084e2a6(c); return true;
    case 0x84e2b4: fn_0084e2b4(c); return true;
    case 0x84e2b8: fn_0084e2b8(c); return true;
    case 0x84e2c6: fn_0084e2c6(c); return true;
    case 0x84e2ca: fn_0084e2ca(c); return true;
    case 0x84e2d8: fn_0084e2d8(c); return true;
    case 0x84e2dc: fn_0084e2dc(c); return true;
    case 0x84e2ea: fn_0084e2ea(c); return true;
    case 0x84e2ee: fn_0084e2ee(c); return true;
    case 0x84e2fc: fn_0084e2fc(c); return true;
    case 0x84e300: fn_0084e300(c); return true;
    case 0x84e30e: fn_0084e30e(c); return true;
    case 0x84e312: fn_0084e312(c); return true;
    case 0x84e320: fn_0084e320(c); return true;
    case 0x84e324: fn_0084e324(c); return true;
    case 0x84e332: fn_0084e332(c); return true;
    case 0x84e336: fn_0084e336(c); return true;
    case 0x84e344: fn_0084e344(c); return true;
    case 0x84e348: fn_0084e348(c); return true;
    case 0x84e356: fn_0084e356(c); return true;
    case 0x84e35a: fn_0084e35a(c); return true;
    case 0x84e368: fn_0084e368(c); return true;
    case 0x84e36c: fn_0084e36c(c); return true;
    case 0x84e37a: fn_0084e37a(c); return true;
    case 0x84e37e: fn_0084e37e(c); return true;
    case 0x84e38c: fn_0084e38c(c); return true;
    case 0x84e390: fn_0084e390(c); return true;
    case 0x84e39e: fn_0084e39e(c); return true;
    case 0x84e3a2: fn_0084e3a2(c); return true;
    case 0x84e3b0: fn_0084e3b0(c); return true;
    case 0x84e3b4: fn_0084e3b4(c); return true;
    case 0x84e3c2: fn_0084e3c2(c); return true;
    case 0x84e3c6: fn_0084e3c6(c); return true;
    case 0x84e3d4: fn_0084e3d4(c); return true;
    case 0x84e3d8: fn_0084e3d8(c); return true;
    case 0x84e3e6: fn_0084e3e6(c); return true;
    case 0x84e3ea: fn_0084e3ea(c); return true;
    case 0x84e3f8: fn_0084e3f8(c); return true;
    case 0x84e3fc: fn_0084e3fc(c); return true;
    case 0x84e40a: fn_0084e40a(c); return true;
    case 0x84e40e: fn_0084e40e(c); return true;
    case 0x84e41c: fn_0084e41c(c); return true;
    case 0x84e420: fn_0084e420(c); return true;
    case 0x84e42e: fn_0084e42e(c); return true;
    case 0x84e432: fn_0084e432(c); return true;
    case 0x84e440: fn_0084e440(c); return true;
    case 0x84e444: fn_0084e444(c); return true;
    case 0x84e452: fn_0084e452(c); return true;
    case 0x84e456: fn_0084e456(c); return true;
    case 0x84e464: fn_0084e464(c); return true;
    case 0x84e468: fn_0084e468(c); return true;
    case 0x84e476: fn_0084e476(c); return true;
    case 0x84e47a: fn_0084e47a(c); return true;
    case 0x84e488: fn_0084e488(c); return true;
    case 0x84e48c: fn_0084e48c(c); return true;
    case 0x84e49a: fn_0084e49a(c); return true;
    case 0x84e49e: fn_0084e49e(c); return true;
    case 0x84e4ac: fn_0084e4ac(c); return true;
    case 0x84e4b0: fn_0084e4b0(c); return true;
    case 0x84e4be: fn_0084e4be(c); return true;
    case 0x84e4c2: fn_0084e4c2(c); return true;
    case 0x84e4d0: fn_0084e4d0(c); return true;
    case 0x84e4d4: fn_0084e4d4(c); return true;
    case 0x84e4e2: fn_0084e4e2(c); return true;
    case 0x84e4e6: fn_0084e4e6(c); return true;
    case 0x84e4f4: fn_0084e4f4(c); return true;
    case 0x84e4f8: fn_0084e4f8(c); return true;
    case 0x84e506: fn_0084e506(c); return true;
    case 0x84e50a: fn_0084e50a(c); return true;
    case 0x84e518: fn_0084e518(c); return true;
    case 0x84e51c: fn_0084e51c(c); return true;
    case 0x84e52a: fn_0084e52a(c); return true;
    case 0x84e52e: fn_0084e52e(c); return true;
    case 0x84e53c: fn_0084e53c(c); return true;
    case 0x84e540: fn_0084e540(c); return true;
    case 0x84e54e: fn_0084e54e(c); return true;
    case 0x84e552: fn_0084e552(c); return true;
    case 0x84e560: fn_0084e560(c); return true;
    case 0x84e564: fn_0084e564(c); return true;
    case 0x84e572: fn_0084e572(c); return true;
    case 0x84e576: fn_0084e576(c); return true;
    case 0x84e584: fn_0084e584(c); return true;
    case 0x84e588: fn_0084e588(c); return true;
    case 0x84e596: fn_0084e596(c); return true;
    case 0x84e59a: fn_0084e59a(c); return true;
    case 0x84e5a8: fn_0084e5a8(c); return true;
    case 0x84e5ac: fn_0084e5ac(c); return true;
    case 0x84e5ba: fn_0084e5ba(c); return true;
    case 0x84e5be: fn_0084e5be(c); return true;
    case 0x84e5cc: fn_0084e5cc(c); return true;
    case 0x84e5d0: fn_0084e5d0(c); return true;
    case 0x84e5de: fn_0084e5de(c); return true;
    case 0x84e5e2: fn_0084e5e2(c); return true;
    case 0x84e5f0: fn_0084e5f0(c); return true;
    case 0x84e5f4: fn_0084e5f4(c); return true;
    case 0x84e602: fn_0084e602(c); return true;
    case 0x84e606: fn_0084e606(c); return true;
    case 0x84e614: fn_0084e614(c); return true;
    case 0x84e618: fn_0084e618(c); return true;
    case 0x84e626: fn_0084e626(c); return true;
    case 0x84e62a: fn_0084e62a(c); return true;
    case 0x84e638: fn_0084e638(c); return true;
    case 0x84e63c: fn_0084e63c(c); return true;
    case 0x84e64a: fn_0084e64a(c); return true;
    case 0x84e64e: fn_0084e64e(c); return true;
    case 0x84e65c: fn_0084e65c(c); return true;
    case 0x84e660: fn_0084e660(c); return true;
    case 0x84e66e: fn_0084e66e(c); return true;
    case 0x84e672: fn_0084e672(c); return true;
    case 0x84e680: fn_0084e680(c); return true;
    case 0x84e684: fn_0084e684(c); return true;
    case 0x84e692: fn_0084e692(c); return true;
    case 0x84e696: fn_0084e696(c); return true;
    case 0x84e6a4: fn_0084e6a4(c); return true;
    case 0x84e6a8: fn_0084e6a8(c); return true;
    case 0x84e6b6: fn_0084e6b6(c); return true;
    case 0x84e6ba: fn_0084e6ba(c); return true;
    case 0x84e6c8: fn_0084e6c8(c); return true;
    case 0x84e6cc: fn_0084e6cc(c); return true;
    case 0x84e6da: fn_0084e6da(c); return true;
    case 0x84e6de: fn_0084e6de(c); return true;
    case 0x84e6ec: fn_0084e6ec(c); return true;
    case 0x84e6f0: fn_0084e6f0(c); return true;
    case 0x84e6fe: fn_0084e6fe(c); return true;
    case 0x84e702: fn_0084e702(c); return true;
    case 0x84e710: fn_0084e710(c); return true;
    case 0x84e714: fn_0084e714(c); return true;
    case 0x84e722: fn_0084e722(c); return true;
    case 0x84e726: fn_0084e726(c); return true;
    case 0x84e734: fn_0084e734(c); return true;
    case 0x84e738: fn_0084e738(c); return true;
    case 0x84e746: fn_0084e746(c); return true;
    case 0x84e74a: fn_0084e74a(c); return true;
    case 0x84e758: fn_0084e758(c); return true;
    case 0x84e75c: fn_0084e75c(c); return true;
    case 0x84e76a: fn_0084e76a(c); return true;
    case 0x84e76e: fn_0084e76e(c); return true;
    case 0x84e77c: fn_0084e77c(c); return true;
    case 0x84e780: fn_0084e780(c); return true;
    case 0x84e78e: fn_0084e78e(c); return true;
    case 0x84e792: fn_0084e792(c); return true;
    case 0x84e7a0: fn_0084e7a0(c); return true;
    case 0x84e7a4: fn_0084e7a4(c); return true;
    case 0x84e7b2: fn_0084e7b2(c); return true;
    case 0x84e7b6: fn_0084e7b6(c); return true;
    case 0x84e7c4: fn_0084e7c4(c); return true;
    case 0x84e7c8: fn_0084e7c8(c); return true;
    case 0x84e7d6: fn_0084e7d6(c); return true;
    case 0x84e7da: fn_0084e7da(c); return true;
    case 0x84e7e8: fn_0084e7e8(c); return true;
    case 0x84e7ec: fn_0084e7ec(c); return true;
    case 0x84e7fa: fn_0084e7fa(c); return true;
    case 0x84e7fe: fn_0084e7fe(c); return true;
    case 0x84e80c: fn_0084e80c(c); return true;
    case 0x84e810: fn_0084e810(c); return true;
    case 0x84e81e: fn_0084e81e(c); return true;
    case 0x84e822: fn_0084e822(c); return true;
    case 0x84e830: fn_0084e830(c); return true;
    case 0x84e834: fn_0084e834(c); return true;
    case 0x84e842: fn_0084e842(c); return true;
    case 0x84e846: fn_0084e846(c); return true;
    case 0x84e854: fn_0084e854(c); return true;
    case 0x84e858: fn_0084e858(c); return true;
    case 0x84e866: fn_0084e866(c); return true;
    case 0x84e86a: fn_0084e86a(c); return true;
    case 0x84e878: fn_0084e878(c); return true;
    case 0x84e87c: fn_0084e87c(c); return true;
    case 0x84e88a: fn_0084e88a(c); return true;
    case 0x84e88e: fn_0084e88e(c); return true;
    case 0x84e89c: fn_0084e89c(c); return true;
    case 0x84e8a0: fn_0084e8a0(c); return true;
    case 0x84e8ae: fn_0084e8ae(c); return true;
    case 0x84e8b2: fn_0084e8b2(c); return true;
    case 0x84e8c0: fn_0084e8c0(c); return true;
    case 0x84e8c4: fn_0084e8c4(c); return true;
    case 0x84e8d2: fn_0084e8d2(c); return true;
    case 0x84e8d6: fn_0084e8d6(c); return true;
    case 0x84e8e4: fn_0084e8e4(c); return true;
    case 0x84e8e8: fn_0084e8e8(c); return true;
    case 0x84e8f6: fn_0084e8f6(c); return true;
    case 0x84e8fa: fn_0084e8fa(c); return true;
    case 0x84e908: fn_0084e908(c); return true;
    case 0x84e90c: fn_0084e90c(c); return true;
    case 0x84e91a: fn_0084e91a(c); return true;
    case 0x84e91e: fn_0084e91e(c); return true;
    case 0x84e92c: fn_0084e92c(c); return true;
    case 0x84e930: fn_0084e930(c); return true;
    case 0x84e93e: fn_0084e93e(c); return true;
    case 0x84e942: fn_0084e942(c); return true;
    case 0x84e950: fn_0084e950(c); return true;
    case 0x84e954: fn_0084e954(c); return true;
    case 0x84e962: fn_0084e962(c); return true;
    case 0x84e966: fn_0084e966(c); return true;
    case 0x84e974: fn_0084e974(c); return true;
    case 0x84e978: fn_0084e978(c); return true;
    case 0x84e986: fn_0084e986(c); return true;
    case 0x84e98a: fn_0084e98a(c); return true;
    case 0x84e998: fn_0084e998(c); return true;
    case 0x84e99c: fn_0084e99c(c); return true;
    case 0x84e9aa: fn_0084e9aa(c); return true;
    case 0x84e9ae: fn_0084e9ae(c); return true;
    case 0x84e9bc: fn_0084e9bc(c); return true;
    case 0x84e9c0: fn_0084e9c0(c); return true;
    case 0x84e9ce: fn_0084e9ce(c); return true;
    case 0x84e9d2: fn_0084e9d2(c); return true;
    case 0x84e9e0: fn_0084e9e0(c); return true;
    case 0x84e9e4: fn_0084e9e4(c); return true;
    case 0x84e9f2: fn_0084e9f2(c); return true;
    case 0x84e9f6: fn_0084e9f6(c); return true;
    case 0x84ea04: fn_0084ea04(c); return true;
    case 0x84ea08: fn_0084ea08(c); return true;
    case 0x84ea16: fn_0084ea16(c); return true;
    case 0x84ea1a: fn_0084ea1a(c); return true;
    case 0x84ea28: fn_0084ea28(c); return true;
    case 0x84ea2c: fn_0084ea2c(c); return true;
    case 0x84ea3a: fn_0084ea3a(c); return true;
    case 0x84ea3e: fn_0084ea3e(c); return true;
    case 0x84ea4c: fn_0084ea4c(c); return true;
    case 0x84ea50: fn_0084ea50(c); return true;
    case 0x84ea5e: fn_0084ea5e(c); return true;
    case 0x84ea62: fn_0084ea62(c); return true;
    case 0x84ea70: fn_0084ea70(c); return true;
    case 0x84ea74: fn_0084ea74(c); return true;
    case 0x84ea82: fn_0084ea82(c); return true;
    case 0x84ea86: fn_0084ea86(c); return true;
    case 0x84ea94: fn_0084ea94(c); return true;
    case 0x84ea98: fn_0084ea98(c); return true;
    case 0x84eaa6: fn_0084eaa6(c); return true;
    case 0x84eaaa: fn_0084eaaa(c); return true;
    case 0x84eab8: fn_0084eab8(c); return true;
    case 0x84eabc: fn_0084eabc(c); return true;
    case 0x84eaca: fn_0084eaca(c); return true;
    case 0x84eace: fn_0084eace(c); return true;
    case 0x84eadc: fn_0084eadc(c); return true;
    case 0x84eae0: fn_0084eae0(c); return true;
    case 0x84eaee: fn_0084eaee(c); return true;
    case 0x84eaf2: fn_0084eaf2(c); return true;
    case 0x84eb00: fn_0084eb00(c); return true;
    case 0x84eb04: fn_0084eb04(c); return true;
    case 0x84eb12: fn_0084eb12(c); return true;
    case 0x84eb16: fn_0084eb16(c); return true;
    case 0x84eb24: fn_0084eb24(c); return true;
    case 0x84eb28: fn_0084eb28(c); return true;
    case 0x84eb36: fn_0084eb36(c); return true;
    case 0x84eb3a: fn_0084eb3a(c); return true;
    case 0x84eb48: fn_0084eb48(c); return true;
    case 0x84eb4c: fn_0084eb4c(c); return true;
    case 0x84eb5a: fn_0084eb5a(c); return true;
    case 0x84eb5e: fn_0084eb5e(c); return true;
    case 0x84eb6c: fn_0084eb6c(c); return true;
    case 0x84eb70: fn_0084eb70(c); return true;
    case 0x84eb7e: fn_0084eb7e(c); return true;
    case 0x84eb82: fn_0084eb82(c); return true;
    case 0x84eb90: fn_0084eb90(c); return true;
    case 0x84eb94: fn_0084eb94(c); return true;
    case 0x84eba2: fn_0084eba2(c); return true;
    case 0x84eba6: fn_0084eba6(c); return true;
    case 0x84ebb4: fn_0084ebb4(c); return true;
    case 0x84ebb8: fn_0084ebb8(c); return true;
    case 0x84ebc6: fn_0084ebc6(c); return true;
    case 0x84ebca: fn_0084ebca(c); return true;
    case 0x84ebd8: fn_0084ebd8(c); return true;
    case 0x84ebdc: fn_0084ebdc(c); return true;
    case 0x84ebea: fn_0084ebea(c); return true;
    case 0x84ebee: fn_0084ebee(c); return true;
    case 0x84ebfc: fn_0084ebfc(c); return true;
    case 0x84ec00: fn_0084ec00(c); return true;
    case 0x84ec0e: fn_0084ec0e(c); return true;
    case 0x84ec12: fn_0084ec12(c); return true;
    case 0x84ec20: fn_0084ec20(c); return true;
    case 0x84ec24: fn_0084ec24(c); return true;
    case 0x84ec32: fn_0084ec32(c); return true;
    case 0x84ec36: fn_0084ec36(c); return true;
    case 0x84ec44: fn_0084ec44(c); return true;
    case 0x84ec48: fn_0084ec48(c); return true;
    case 0x84ec56: fn_0084ec56(c); return true;
    case 0x84ec5a: fn_0084ec5a(c); return true;
    case 0x84ec68: fn_0084ec68(c); return true;
    case 0x84ec6c: fn_0084ec6c(c); return true;
    case 0x84ec7a: fn_0084ec7a(c); return true;
    case 0x84ec7e: fn_0084ec7e(c); return true;
    case 0x84ec8c: fn_0084ec8c(c); return true;
    case 0x84ec90: fn_0084ec90(c); return true;
    case 0x84ec9e: fn_0084ec9e(c); return true;
    case 0x84eca2: fn_0084eca2(c); return true;
    case 0x84ecb0: fn_0084ecb0(c); return true;
    case 0x84ecb4: fn_0084ecb4(c); return true;
    case 0x84ecc2: fn_0084ecc2(c); return true;
    case 0x84ecc6: fn_0084ecc6(c); return true;
    case 0x84ecd4: fn_0084ecd4(c); return true;
    case 0x84ecd8: fn_0084ecd8(c); return true;
    case 0x84ece6: fn_0084ece6(c); return true;
    case 0x84ecea: fn_0084ecea(c); return true;
    case 0x84ecf8: fn_0084ecf8(c); return true;
    case 0x84ecfc: fn_0084ecfc(c); return true;
    case 0x84ed0a: fn_0084ed0a(c); return true;
    case 0x84ed0e: fn_0084ed0e(c); return true;
    case 0x84ed1c: fn_0084ed1c(c); return true;
    case 0x84ed20: fn_0084ed20(c); return true;
    case 0x84ed2e: fn_0084ed2e(c); return true;
    case 0x84ed32: fn_0084ed32(c); return true;
    case 0x84ed40: fn_0084ed40(c); return true;
    case 0x84ed44: fn_0084ed44(c); return true;
    case 0x84ed52: fn_0084ed52(c); return true;
    case 0x84ed56: fn_0084ed56(c); return true;
    case 0x84ed64: fn_0084ed64(c); return true;
    case 0x84ed68: fn_0084ed68(c); return true;
    case 0x84ed76: fn_0084ed76(c); return true;
    case 0x84ed7a: fn_0084ed7a(c); return true;
    case 0x84ed88: fn_0084ed88(c); return true;
    case 0x84ed8c: fn_0084ed8c(c); return true;
    case 0x84ed9a: fn_0084ed9a(c); return true;
    case 0x84ed9e: fn_0084ed9e(c); return true;
    case 0x84edac: fn_0084edac(c); return true;
    case 0x84edb0: fn_0084edb0(c); return true;
    case 0x84edbe: fn_0084edbe(c); return true;
    case 0x84edc2: fn_0084edc2(c); return true;
    case 0x84edd0: fn_0084edd0(c); return true;
    case 0x84edd4: fn_0084edd4(c); return true;
    case 0x84ede2: fn_0084ede2(c); return true;
    case 0x84ede6: fn_0084ede6(c); return true;
    case 0x84edf4: fn_0084edf4(c); return true;
    case 0x84edf8: fn_0084edf8(c); return true;
    case 0x84ee06: fn_0084ee06(c); return true;
    case 0x84ee0a: fn_0084ee0a(c); return true;
    case 0x84ee18: fn_0084ee18(c); return true;
    case 0x84ee1c: fn_0084ee1c(c); return true;
    case 0x84ee2a: fn_0084ee2a(c); return true;
    case 0x84ee2e: fn_0084ee2e(c); return true;
    case 0x84ee3c: fn_0084ee3c(c); return true;
    case 0x84ee40: fn_0084ee40(c); return true;
    case 0x84ee4e: fn_0084ee4e(c); return true;
    case 0x84ee52: fn_0084ee52(c); return true;
    case 0x84ee60: fn_0084ee60(c); return true;
    case 0x84ee64: fn_0084ee64(c); return true;
    case 0x84ee72: fn_0084ee72(c); return true;
    case 0x84ee76: fn_0084ee76(c); return true;
    case 0x84ee84: fn_0084ee84(c); return true;
    case 0x84ee88: fn_0084ee88(c); return true;
    case 0x84ee96: fn_0084ee96(c); return true;
    case 0x84ee9a: fn_0084ee9a(c); return true;
    case 0x84eea8: fn_0084eea8(c); return true;
    case 0x84eeac: fn_0084eeac(c); return true;
    case 0x84eeba: fn_0084eeba(c); return true;
    case 0x84eebe: fn_0084eebe(c); return true;
    case 0x84eecc: fn_0084eecc(c); return true;
    case 0x84eed0: fn_0084eed0(c); return true;
    case 0x84eede: fn_0084eede(c); return true;
    case 0x84eee2: fn_0084eee2(c); return true;
    case 0x84eef0: fn_0084eef0(c); return true;
    case 0x84eef4: fn_0084eef4(c); return true;
    case 0x84ef02: fn_0084ef02(c); return true;
    case 0x84ef06: fn_0084ef06(c); return true;
    case 0x84ef14: fn_0084ef14(c); return true;
    case 0x84ef18: fn_0084ef18(c); return true;
    case 0x84ef26: fn_0084ef26(c); return true;
    case 0x84ef2a: fn_0084ef2a(c); return true;
    case 0x84ef38: fn_0084ef38(c); return true;
    case 0x84ef3c: fn_0084ef3c(c); return true;
    case 0x84ef4a: fn_0084ef4a(c); return true;
    case 0x84ef4e: fn_0084ef4e(c); return true;
    case 0x84ef5e: fn_0084ef5e(c); return true;
    case 0x84ef6f: fn_0084ef6f(c); return true;
    case 0x84f600: fn_0084f600(c); return true;
    case 0x84f60a: fn_0084f60a(c); return true;
    case 0x84f611: fn_0084f611(c); return true;
    case 0x84f617: fn_0084f617(c); return true;
    case 0x84f61d: fn_0084f61d(c); return true;
    case 0x84f623: fn_0084f623(c); return true;
    case 0x84f629: fn_0084f629(c); return true;
    case 0x84f62f: fn_0084f62f(c); return true;
    case 0x84f635: fn_0084f635(c); return true;
    case 0x84f63b: fn_0084f63b(c); return true;
    case 0x84f641: fn_0084f641(c); return true;
    case 0x84f670: fn_0084f670(c); return true;
    case 0x84f6c0: fn_0084f6c0(c); return true;
    case 0x84f6cc: fn_0084f6cc(c); return true;
    case 0x84f6d1: fn_0084f6d1(c); return true;
    case 0x84f6dc: fn_0084f6dc(c); return true;
    case 0x84f6dd: fn_0084f6dd(c); return true;
    case 0x84f6e0: fn_0084f6e0(c); return true;
    case 0x84f6ee: fn_0084f6ee(c); return true;
    case 0x84f6f3: fn_0084f6f3(c); return true;
    case 0x84f700: fn_0084f700(c); return true;
    case 0x84f702: fn_0084f702(c); return true;
    case 0x84f70a: fn_0084f70a(c); return true;
    case 0x84f710: fn_0084f710(c); return true;
    case 0x84f712: fn_0084f712(c); return true;
    case 0x84f718: fn_0084f718(c); return true;
    case 0x84f71d: fn_0084f71d(c); return true;
    case 0x84f720: fn_0084f720(c); return true;
    case 0x84f72f: fn_0084f72f(c); return true;
    case 0x84f734: fn_0084f734(c); return true;
    case 0x84f738: fn_0084f738(c); return true;
    case 0x84f73c: fn_0084f73c(c); return true;
    case 0x84f745: fn_0084f745(c); return true;
    case 0x84f74c: fn_0084f74c(c); return true;
    case 0x84f760: fn_0084f760(c); return true;
    case 0x84f793: fn_0084f793(c); return true;
    case 0x84f799: fn_0084f799(c); return true;
    case 0x84f79d: fn_0084f79d(c); return true;
    case 0x84f7a1: fn_0084f7a1(c); return true;
    case 0x84f7a9: fn_0084f7a9(c); return true;
    case 0x84f7af: fn_0084f7af(c); return true;
    case 0x84f7b6: fn_0084f7b6(c); return true;
    case 0x84f7bc: fn_0084f7bc(c); return true;
    case 0x84f7c0: fn_0084f7c0(c); return true;
    case 0x84f7c4: fn_0084f7c4(c); return true;
    case 0x84f7cc: fn_0084f7cc(c); return true;
    case 0x84f7d3: fn_0084f7d3(c); return true;
    case 0x84f7df: fn_0084f7df(c); return true;
    case 0x84f7e5: fn_0084f7e5(c); return true;
    case 0x84f7e9: fn_0084f7e9(c); return true;
    case 0x84f7ed: fn_0084f7ed(c); return true;
    case 0x84f7f5: fn_0084f7f5(c); return true;
    case 0x84f803: fn_0084f803(c); return true;
    case 0x84f809: fn_0084f809(c); return true;
    case 0x84f80d: fn_0084f80d(c); return true;
    case 0x84f811: fn_0084f811(c); return true;
    case 0x84f819: fn_0084f819(c); return true;
    case 0x84f830: fn_0084f830(c); return true;
    case 0x84f95e: fn_0084f95e(c); return true;
    case 0x84f966: fn_0084f966(c); return true;
    case 0x84f96a: fn_0084f96a(c); return true;
    case 0x84f96e: fn_0084f96e(c); return true;
    case 0x84f976: fn_0084f976(c); return true;
    case 0x84f97c: fn_0084f97c(c); return true;
    case 0x84f986: fn_0084f986(c); return true;
    case 0x84f98c: fn_0084f98c(c); return true;
    case 0x84f990: fn_0084f990(c); return true;
    case 0x84f994: fn_0084f994(c); return true;
    case 0x84f99c: fn_0084f99c(c); return true;
    case 0x84f9a2: fn_0084f9a2(c); return true;
    case 0x84f9ac: fn_0084f9ac(c); return true;
    case 0x84f9b2: fn_0084f9b2(c); return true;
    case 0x84f9b6: fn_0084f9b6(c); return true;
    case 0x84f9ba: fn_0084f9ba(c); return true;
    case 0x84f9c2: fn_0084f9c2(c); return true;
    case 0x84f9c8: fn_0084f9c8(c); return true;
    case 0x84f9d2: fn_0084f9d2(c); return true;
    case 0x84f9d8: fn_0084f9d8(c); return true;
    case 0x84f9dc: fn_0084f9dc(c); return true;
    case 0x84f9e0: fn_0084f9e0(c); return true;
    case 0x84f9e8: fn_0084f9e8(c); return true;
    case 0x84f9ee: fn_0084f9ee(c); return true;
    case 0x84f9f8: fn_0084f9f8(c); return true;
    case 0x84f9fe: fn_0084f9fe(c); return true;
    case 0x84fa02: fn_0084fa02(c); return true;
    case 0x84fa06: fn_0084fa06(c); return true;
    case 0x84fa0e: fn_0084fa0e(c); return true;
    case 0x84fa14: fn_0084fa14(c); return true;
    case 0x84fa1e: fn_0084fa1e(c); return true;
    case 0x84fa24: fn_0084fa24(c); return true;
    case 0x84fa28: fn_0084fa28(c); return true;
    case 0x84fa2c: fn_0084fa2c(c); return true;
    case 0x84fa34: fn_0084fa34(c); return true;
    case 0x84fa3a: fn_0084fa3a(c); return true;
    case 0x84fa44: fn_0084fa44(c); return true;
    case 0x84fa4a: fn_0084fa4a(c); return true;
    case 0x84fa4e: fn_0084fa4e(c); return true;
    case 0x84fa52: fn_0084fa52(c); return true;
    case 0x84fa5a: fn_0084fa5a(c); return true;
    case 0x84fa60: fn_0084fa60(c); return true;
    case 0x84fa6a: fn_0084fa6a(c); return true;
    case 0x84fa70: fn_0084fa70(c); return true;
    case 0x84fa74: fn_0084fa74(c); return true;
    case 0x84fa78: fn_0084fa78(c); return true;
    case 0x84fa80: fn_0084fa80(c); return true;
    case 0x84fa86: fn_0084fa86(c); return true;
    case 0x84fa90: fn_0084fa90(c); return true;
    case 0x84fa96: fn_0084fa96(c); return true;
    case 0x84fa9a: fn_0084fa9a(c); return true;
    case 0x84fa9e: fn_0084fa9e(c); return true;
    case 0x84faa6: fn_0084faa6(c); return true;
    case 0x84faac: fn_0084faac(c); return true;
    case 0x84fab6: fn_0084fab6(c); return true;
    case 0x84fabc: fn_0084fabc(c); return true;
    case 0x84fac0: fn_0084fac0(c); return true;
    case 0x84fac4: fn_0084fac4(c); return true;
    case 0x84facc: fn_0084facc(c); return true;
    case 0x84fad2: fn_0084fad2(c); return true;
    case 0x84fadc: fn_0084fadc(c); return true;
    case 0x84fae2: fn_0084fae2(c); return true;
    case 0x84fae6: fn_0084fae6(c); return true;
    case 0x84faea: fn_0084faea(c); return true;
    case 0x84faf2: fn_0084faf2(c); return true;
    case 0x84faf8: fn_0084faf8(c); return true;
    case 0x84fb02: fn_0084fb02(c); return true;
    case 0x84fb08: fn_0084fb08(c); return true;
    case 0x84fb0c: fn_0084fb0c(c); return true;
    case 0x84fb10: fn_0084fb10(c); return true;
    case 0x84fb18: fn_0084fb18(c); return true;
    case 0x84fb1e: fn_0084fb1e(c); return true;
    case 0x84fb28: fn_0084fb28(c); return true;
    case 0x84fb2e: fn_0084fb2e(c); return true;
    case 0x84fb32: fn_0084fb32(c); return true;
    case 0x84fb36: fn_0084fb36(c); return true;
    case 0x84fb3e: fn_0084fb3e(c); return true;
    case 0x84fb44: fn_0084fb44(c); return true;
    case 0x84fb72: fn_0084fb72(c); return true;
    case 0x84fb78: fn_0084fb78(c); return true;
    case 0x84fb7c: fn_0084fb7c(c); return true;
    case 0x84fb80: fn_0084fb80(c); return true;
    case 0x84fb88: fn_0084fb88(c); return true;
    case 0x84fb8e: fn_0084fb8e(c); return true;
    case 0x84fbe2: fn_0084fbe2(c); return true;
    case 0x84fbe8: fn_0084fbe8(c); return true;
    case 0x84fbec: fn_0084fbec(c); return true;
    case 0x84fbf0: fn_0084fbf0(c); return true;
    case 0x84fbf8: fn_0084fbf8(c); return true;
    case 0x84fbfe: fn_0084fbfe(c); return true;
    case 0x84fc0e: fn_0084fc0e(c); return true;
    case 0x84fc14: fn_0084fc14(c); return true;
    case 0x84fc18: fn_0084fc18(c); return true;
    case 0x84fc1c: fn_0084fc1c(c); return true;
    case 0x84fc24: fn_0084fc24(c); return true;
    case 0x84fc2a: fn_0084fc2a(c); return true;
    case 0x84fc40: fn_0084fc40(c); return true;
    case 0x84fc5f: fn_0084fc5f(c); return true;
    case 0x84fc6a: fn_0084fc6a(c); return true;
    case 0x84fc7d: fn_0084fc7d(c); return true;
    case 0x84fc84: fn_0084fc84(c); return true;
    case 0x84fc88: fn_0084fc88(c); return true;
    case 0x84fc8a: fn_0084fc8a(c); return true;
    case 0x84fc9b: fn_0084fc9b(c); return true;
    case 0x84fc9f: fn_0084fc9f(c); return true;
    case 0x84fcac: fn_0084fcac(c); return true;
    case 0x84fcb0: fn_0084fcb0(c); return true;
    case 0x84fcb4: fn_0084fcb4(c); return true;
    case 0x84fcbc: fn_0084fcbc(c); return true;
    case 0x84fcbd: fn_0084fcbd(c); return true;
    case 0x84fcc8: fn_0084fcc8(c); return true;
    case 0x84fcd2: fn_0084fcd2(c); return true;
    case 0x84fcd7: fn_0084fcd7(c); return true;
    case 0x84fcd8: fn_0084fcd8(c); return true;
    case 0x84fcf0: fn_0084fcf0(c); return true;
    case 0x84fd1e: fn_0084fd1e(c); return true;
    case 0x84fd2b: fn_0084fd2b(c); return true;
    case 0x84fd32: fn_0084fd32(c); return true;
    case 0x84fd34: fn_0084fd34(c); return true;
    case 0x84fd3b: fn_0084fd3b(c); return true;
    case 0x84fd4d: fn_0084fd4d(c); return true;
    case 0x84fd56: fn_0084fd56(c); return true;
    case 0x84fd5c: fn_0084fd5c(c); return true;
    case 0x84fd60: fn_0084fd60(c); return true;
    case 0x84fd72: fn_0084fd72(c); return true;
    case 0x84fd79: fn_0084fd79(c); return true;
    case 0x84fd91: fn_0084fd91(c); return true;
    case 0x84fda0: fn_0084fda0(c); return true;
    case 0x84fda4: fn_0084fda4(c); return true;
    case 0x84fda6: fn_0084fda6(c); return true;
    case 0x84fdb4: fn_0084fdb4(c); return true;
    case 0x84fdcc: fn_0084fdcc(c); return true;
    case 0x84fddb: fn_0084fddb(c); return true;
    case 0x84fddf: fn_0084fddf(c); return true;
    case 0x84fde1: fn_0084fde1(c); return true;
    case 0x84fe21: fn_0084fe21(c); return true;
    case 0x84fe2d: fn_0084fe2d(c); return true;
    case 0x84fe35: fn_0084fe35(c); return true;
    case 0x84fe58: fn_0084fe58(c); return true;
    case 0x84fe70: fn_0084fe70(c); return true;
    case 0x84fe7e: fn_0084fe7e(c); return true;
    case 0x84fe80: fn_0084fe80(c); return true;
    case 0x84fe82: fn_0084fe82(c); return true;
    case 0x84fe9a: fn_0084fe9a(c); return true;
    case 0x84feb2: fn_0084feb2(c); return true;
    case 0x84fec0: fn_0084fec0(c); return true;
    case 0x84fec2: fn_0084fec2(c); return true;
    case 0x84fec4: fn_0084fec4(c); return true;
    case 0x84ff12: fn_0084ff12(c); return true;
    case 0x84ff19: fn_0084ff19(c); return true;
    case 0x84ff20: fn_0084ff20(c); return true;
    case 0x84ff2d: fn_0084ff2d(c); return true;
    case 0x84ff34: fn_0084ff34(c); return true;
    case 0x84ff42: fn_0084ff42(c); return true;
    case 0x84ff47: fn_0084ff47(c); return true;
    case 0x84ff4c: fn_0084ff4c(c); return true;
    case 0x84ff56: fn_0084ff56(c); return true;
    case 0x84ff64: fn_0084ff64(c); return true;
    case 0x84ff69: fn_0084ff69(c); return true;
    case 0x84ff73: fn_0084ff73(c); return true;
    case 0x84ff76: fn_0084ff76(c); return true;
    case 0x84ff7e: fn_0084ff7e(c); return true;
    case 0x84ff82: fn_0084ff82(c); return true;
    case 0x84ff8c: fn_0084ff8c(c); return true;
    case 0x84ff96: fn_0084ff96(c); return true;
    case 0x84ff9e: fn_0084ff9e(c); return true;
    case 0x84ffd2: fn_0084ffd2(c); return true;
    case 0x84ffe5: fn_0084ffe5(c); return true;
    case 0x84fff2: fn_0084fff2(c); return true;
    case 0x84fffa: fn_0084fffa(c); return true;
    default: return false;
    }
}
