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
__attribute__((noinline)) void fn_007d0012(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007d0012 FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 007d0014 FLD float ptr [0xa60f94] */
    c->eip = 0x7d0014u; recomp_jump(c, 0x7d001au); return;
}
__attribute__((noinline)) void fn_007d001a(X86 *RECOMP_CTX c) {
    {   /* 007d001a MOVAPS XMM1,xmmword ptr [ECX + 0xe0] */
        uint32_t s0_ = rd32((c->r[1] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xe0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0021 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007d0025 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 007d0028 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d002e MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0031 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d0035 MULPS XMM2,XMM1 */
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
    {   /* 007d0038 MOVAPS xmmword ptr [ECX + 0xe0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[1] + 0xe0u) + 0u, s0_);
        wr32((c->r[1] + 0xe0u) + 4u, s1_);
        wr32((c->r[1] + 0xe0u) + 8u, s2_);
        wr32((c->r[1] + 0xe0u) + 12u, s3_);
    }
    wr8(c->r[0], (uint8_t)(0x0u));  /* 007d003f MOV byte ptr [EAX],0x0 */
    c->r[6] = rd32((c->r[1] + 0xc4u));  /* 007d0042 MOV ESI,dword ptr [ECX + 0xc4] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 007d0048 MOV dword ptr [ESP + 0xc],ESI */
    {   /* 007d004c MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d0052 SHUFPS XMM0,XMM0,0x0 */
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
    {   /* 007d0056 MOVAPS xmmword ptr [EAX + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x30u) + 0u, s0_);
        wr32((c->r[0] + 0x30u) + 4u, s1_);
        wr32((c->r[0] + 0x30u) + 8u, s2_);
        wr32((c->r[0] + 0x30u) + 12u, s3_);
    }
    c->r[6] = rd32((c->r[1] + 0xc0u));  /* 007d005a MOV ESI,dword ptr [ECX + 0xc0] */
    wr32((c->r[0] + 0x3cu), (uint32_t)(c->r[6]));  /* 007d0060 MOV dword ptr [EAX + 0x3c],ESI */
    fpush(c, (double)rdf32(c->r[2]));  /* 007d0063 FLD float ptr [EDX] */
    {   /* 007d0065 FSUB float ptr [ECX + 0x5c] */
        double v_ = (double)rdf32((c->r[1] + 0x5cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007d0068 MOVAPS XMM1,xmmword ptr [ECX + 0x60] */
        uint32_t s0_ = rd32((c->r[1] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x60u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d006c MOVAPS XMM3,xmmword ptr [0xa2a7d0] */
        uint32_t s0_ = rd32(0xa2a7d0u + 0u);
        uint32_t s1_ = rd32(0xa2a7d0u + 4u);
        uint32_t s2_ = rd32(0xa2a7d0u + 8u);
        uint32_t s3_ = rd32(0xa2a7d0u + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[2] = 0x3f800000u;  /* 007d0073 MOV EDX,0x3f800000 */
    {   /* 007d0078 FMUL float ptr [ECX + 0x6c] */
        double v_ = (double)rdf32((c->r[1] + 0x6cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d007b ADD EAX,0x80 */
        uint32_t a_ = c->r[0], b_ = 0x80u;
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
    {   /* 007d0080 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007d0081 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d0085 MOVSS XMM0,dword ptr [ESP + 0x8] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x8u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d008b SHUFPS XMM0,XMM0,0x0 */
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
    {   /* 007d008f MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0092 SUBPS XMM3,XMM0 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 007d0095 MULPS XMM2,XMM1 */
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
    {   /* 007d0098 MOVAPS XMM1,xmmword ptr [ECX + 0x50] */
        uint32_t s0_ = rd32((c->r[1] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d009c MULPS XMM3,XMM1 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007d009f ADDPS XMM3,XMM2 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007d00a2 MOVAPS xmmword ptr [EAX + -0x40],XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        wr32((c->r[0] + 0xffffffc0u) + 0u, s0_);
        wr32((c->r[0] + 0xffffffc0u) + 4u, s1_);
        wr32((c->r[0] + 0xffffffc0u) + 8u, s2_);
        wr32((c->r[0] + 0xffffffc0u) + 12u, s3_);
    }
    {   /* 007d00a6 MOVAPS XMM0,xmmword ptr [ECX + 0xe0] */
        uint32_t s0_ = rd32((c->r[1] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xe0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d00ad MOVAPS xmmword ptr [EAX + -0x60],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0xffffffa0u) + 0u, s0_);
        wr32((c->r[0] + 0xffffffa0u) + 4u, s1_);
        wr32((c->r[0] + 0xffffffa0u) + 8u, s2_);
        wr32((c->r[0] + 0xffffffa0u) + 12u, s3_);
    }
    {   /* 007d00b1 MOVAPS XMM0,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d00b8 MOVAPS xmmword ptr [EAX + -0x70],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0xffffff90u) + 0u, s0_);
        wr32((c->r[0] + 0xffffff90u) + 4u, s1_);
        wr32((c->r[0] + 0xffffff90u) + 8u, s2_);
        wr32((c->r[0] + 0xffffff90u) + 12u, s3_);
    }
    {   /* 007d00bc XORPS XMM0,XMM0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d0_ ^ s0_;
        c->xmm[0][1] = d1_ ^ s1_;
        c->xmm[0][2] = d2_ ^ s2_;
        c->xmm[0][3] = d3_ ^ s3_;
    }
    {   /* 007d00bf MOVAPS xmmword ptr [EAX + -0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0xffffffd0u) + 0u, s0_);
        wr32((c->r[0] + 0xffffffd0u) + 4u, s1_);
        wr32((c->r[0] + 0xffffffd0u) + 8u, s2_);
        wr32((c->r[0] + 0xffffffd0u) + 12u, s3_);
    }
    {   /* 007d00c3 MOVAPS xmmword ptr [EAX + -0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0xffffffe0u) + 0u, s0_);
        wr32((c->r[0] + 0xffffffe0u) + 4u, s1_);
        wr32((c->r[0] + 0xffffffe0u) + 8u, s2_);
        wr32((c->r[0] + 0xffffffe0u) + 12u, s3_);
    }
    {   /* 007d00c7 MOVAPS xmmword ptr [EAX + -0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0xfffffff0u) + 0u, s0_);
        wr32((c->r[0] + 0xfffffff0u) + 4u, s1_);
        wr32((c->r[0] + 0xfffffff0u) + 8u, s2_);
        wr32((c->r[0] + 0xfffffff0u) + 12u, s3_);
    }
    wr32((c->r[0] + 0xffffffd0u), (uint32_t)(c->r[2]));  /* 007d00cb MOV dword ptr [EAX + -0x30],EDX */
    wr32((c->r[0] + 0xffffffe4u), (uint32_t)(c->r[2]));  /* 007d00ce MOV dword ptr [EAX + -0x1c],EDX */
    wr32((c->r[0] + 0xfffffff8u), (uint32_t)(c->r[2]));  /* 007d00d1 MOV dword ptr [EAX + -0x8],EDX */
    wr8((c->r[0] + 0xffffff8cu), (uint8_t)(0x1u));  /* 007d00d4 MOV byte ptr [EAX + -0x74],0x1 */
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0xbcu)));  /* 007d00d8 MOVZX EDX,word ptr [ECX + 0xbc] */
    wr32((c->r[0] + 0xffffff88u), (uint32_t)(c->r[2]));  /* 007d00df MOV dword ptr [EAX + -0x78],EDX */
    c->r[1] = (uint32_t)(rd16((c->r[1] + 0xbeu)));  /* 007d00e2 MOVZX ECX,word ptr [ECX + 0xbe] */
    wr32((c->r[0] + 0xffffff84u), (uint32_t)(c->r[1]));  /* 007d00e9 MOV dword ptr [EAX + -0x7c],ECX */
    c->r[4] = c->r[5];  /* 007d00ec MOV ESP,EBP */
    {   /* 007d00ee POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007d00ef RET 0x8 */
}
__attribute__((noinline)) void fn_007d0120(X86 *RECOMP_CTX c) {
    {   /* 007d0120 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007d0121 MOV EBP,ESP */
    {   /* 007d0123 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007d0126 SUB ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007d0129 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 007d012c MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d012f MOVAPS XMM1,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 007d0136 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 007d0139 ADDPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007d013c MOVAPS xmmword ptr [ECX + 0xd0],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[1] + 0xd0u) + 0u, s0_);
        wr32((c->r[1] + 0xd0u) + 4u, s1_);
        wr32((c->r[1] + 0xd0u) + 8u, s2_);
        wr32((c->r[1] + 0xd0u) + 12u, s3_);
    }
    fpush(c, (double)rdf32((c->r[2] + 0x8u)));  /* 007d0143 FLD float ptr [EDX + 0x8] */
    fpush_st(c, 0);  /* 007d0146 FLD ST0 */
    {   /* 007d0148 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d0149 FMUL float ptr [ECX + 0xc8] */
        double v_ = (double)rdf32((c->r[1] + 0xc8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d014f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d0150 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d0151 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 007d0157 FLD float ptr [0xa60f94] */
    {   /* 007d015d FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d015f FNSTSW AX */
    {   /* 007d0161 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7d0164u; recomp_jump(c, 0x7d016eu); return; }  /* 007d0164 JNE 0x7d016e */
    c->eip = 0x7d0164u; recomp_jump(c, 0x7d0166u); return;
}
__attribute__((noinline)) void fn_007d0166(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007d0166 FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 007d0168 FLD float ptr [0xa60f94] */
    c->eip = 0x7d0168u; recomp_jump(c, 0x7d016eu); return;
}
__attribute__((noinline)) void fn_007d016e(X86 *RECOMP_CTX c) {
    {   /* 007d016e MOVAPS XMM1,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0175 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d0179 MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d017f MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0182 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d0186 MULPS XMM2,XMM1 */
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
    {   /* 007d0189 MOVAPS xmmword ptr [ECX + 0xd0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[1] + 0xd0u) + 0u, s0_);
        wr32((c->r[1] + 0xd0u) + 4u, s1_);
        wr32((c->r[1] + 0xd0u) + 8u, s2_);
        wr32((c->r[1] + 0xd0u) + 12u, s3_);
    }
    {   /* 007d0190 FMUL float ptr [ECX + 0xcc] */
        double v_ = (double)rdf32((c->r[1] + 0xccu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d0196 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 007d019c FLD float ptr [0xa60f94] */
    {   /* 007d01a2 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d01a4 FNSTSW AX */
    {   /* 007d01a6 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7d01a9u; recomp_jump(c, 0x7d01b3u); return; }  /* 007d01a9 JNE 0x7d01b3 */
    c->eip = 0x7d01a9u; recomp_jump(c, 0x7d01abu); return;
}
__attribute__((noinline)) void fn_007d01ab(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007d01ab FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 007d01ad FLD float ptr [0xa60f94] */
    c->eip = 0x7d01adu; recomp_jump(c, 0x7d01b3u); return;
}
__attribute__((noinline)) void fn_007d01b3(X86 *RECOMP_CTX c) {
    {   /* 007d01b3 MOVAPS XMM1,xmmword ptr [ECX + 0xe0] */
        uint32_t s0_ = rd32((c->r[1] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xe0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d01ba FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d01be MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d01c4 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d01c7 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d01cb MULPS XMM2,XMM1 */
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
    {   /* 007d01ce MOVAPS xmmword ptr [ECX + 0xe0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[1] + 0xe0u) + 0u, s0_);
        wr32((c->r[1] + 0xe0u) + 4u, s1_);
        wr32((c->r[1] + 0xe0u) + 8u, s2_);
        wr32((c->r[1] + 0xe0u) + 12u, s3_);
    }
    {   /* 007d01d5 MOVAPS XMM0,xmmword ptr [ECX + 0x60] */
        uint32_t s0_ = rd32((c->r[1] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[6] = (c->r[1] + 0x10u);  /* 007d01d9 LEA ESI,dword ptr [ECX + 0x10] */
    {   /* 007d01dc MOVAPS xmmword ptr [ESI + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x40u) + 0u, s0_);
        wr32((c->r[6] + 0x40u) + 4u, s1_);
        wr32((c->r[6] + 0x40u) + 8u, s2_);
        wr32((c->r[6] + 0x40u) + 12u, s3_);
    }
    c->r[0] = rd32(c->r[2]);  /* 007d01e0 MOV EAX,dword ptr [EDX] */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 007d01e2 MOV dword ptr [ESI + 0x4c],EAX */
    fpush(c, (double)rdf32((c->r[6] + 0xa4u)));  /* 007d01e5 FLD float ptr [ESI + 0xa4] */
    {   /* 007d01eb MOVAPS XMM1,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    fpush_st(c, 0);  /* 007d01f2 FLD ST0 */
    {   /* 007d01f4 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007d01f7 FMUL ST1 */
    {   /* 007d01f9 MULPS XMM0,XMM1 */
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
    {   /* 007d01fc MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d01ff SHUFPS XMM2,XMM0,0x55 */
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
    {   /* 007d0203 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 007d0206 LEA EAX,dword ptr [ESP + 0x14] */
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 007d020a ADDSS XMM2,XMM0 */
    {   /* 007d020e SHUFPS XMM3,XMM0,0xaa */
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
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 2));  /* 007d0212 ADDSS XMM3,XMM2 */
    wrf32(c->r[0], xmm_f32(c, 3));  /* 007d0216 MOVSS dword ptr [EAX],XMM3 */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d021a FLD float ptr [ESP + 0x14] */
    {   /* 007d021e FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d0220 FNSTSW AX */
    fdrop(c);  /* 007d0222 FSTP ST0 */
    {   /* 007d0224 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7d0227u; recomp_jump(c, 0x7d0250u); return; }  /* 007d0227 JNE 0x7d0250 */
    c->eip = 0x7d0227u; recomp_jump(c, 0x7d0229u); return;
}
__attribute__((noinline)) void fn_007d0229(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d0229 FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007d022d FSQRT */
    {   /* 007d022f FDIVR float ptr [ESI + 0xa4] */
        double v_ = (double)rdf32((c->r[6] + 0xa4u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 007d0235 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d0239 MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d023f MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0242 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d0246 MULPS XMM2,XMM1 */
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
    {   /* 007d0249 MOVAPS xmmword ptr [ECX + 0xd0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[1] + 0xd0u) + 0u, s0_);
        wr32((c->r[1] + 0xd0u) + 4u, s1_);
        wr32((c->r[1] + 0xd0u) + 8u, s2_);
        wr32((c->r[1] + 0xd0u) + 12u, s3_);
    }
    c->eip = 0x7d0249u; recomp_jump(c, 0x7d0250u); return;
}
__attribute__((noinline)) void fn_007d0250(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 007d0250 MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 007d0253 MOVAPS XMM1,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007d025a MOV dword ptr [ESP + 0x18],EAX */
    {   /* 007d025e MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d0264 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0267 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d026b MOVAPS XMM0,xmmword ptr [ESI + 0x50] */
        uint32_t s0_ = rd32((c->r[6] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x50u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d026f MULPS XMM2,XMM1 */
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
    {   /* 007d0272 ADDPS XMM0,XMM2 */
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
    {   /* 007d0275 MOVAPS xmmword ptr [ESI + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x50u) + 0u, s0_);
        wr32((c->r[6] + 0x50u) + 4u, s1_);
        wr32((c->r[6] + 0x50u) + 8u, s2_);
        wr32((c->r[6] + 0x50u) + 12u, s3_);
    }
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 007d0279 MOV EAX,dword ptr [EDX + 0xc] */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 007d027c MOV dword ptr [ESI + 0x5c],EAX */
    c->r[7] = (c->r[6] + 0x70u);  /* 007d027f LEA EDI,dword ptr [ESI + 0x70] */
    c->r[0] = c->r[7];  /* 007d0282 MOV EAX,EDI */
    c->r[3] = rd32(c->r[0]);  /* 007d0284 MOV EBX,dword ptr [EAX] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 007d0286 MOV dword ptr [ESP + 0x20],EBX */
    c->r[3] = rd32((c->r[0] + 0x4u));  /* 007d028a MOV EBX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 007d028d MOV dword ptr [ESP + 0x24],EBX */
    c->r[3] = rd32((c->r[0] + 0x8u));  /* 007d0291 MOV EBX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 007d0294 MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 007d0297 MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 007d029b MOV dword ptr [ESP + 0x28],EBX */
    {   /* 007d029f MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d02a4 MOVAPS xmmword ptr [ESI + 0x60],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x60u) + 0u, s0_);
        wr32((c->r[6] + 0x60u) + 4u, s1_);
        wr32((c->r[6] + 0x60u) + 8u, s2_);
        wr32((c->r[6] + 0x60u) + 12u, s3_);
    }
    { const uint32_t left_ = rd32((c->r[2] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007d02b1 MOVAPS XMM2,xmmword ptr [ECX + 0xe0] */
        uint32_t s0_ = rd32((c->r[1] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xe0u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 007d02b8 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 007d02bc FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d02c0 MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d02c6 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d02c9 SHUFPS XMM1,XMM0,0x0 */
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
    {   /* 007d02cd MULPS XMM1,XMM2 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007d02d0 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d02d3 MULPS XMM0,XMM1 */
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
    {   /* 007d02d6 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007d02d9 SHUFPS XMM3,XMM0,0x55 */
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
    {   /* 007d02dd MOVAPS XMM4,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 0));  /* 007d02e0 ADDSS XMM3,XMM0 */
    {   /* 007d02e4 SHUFPS XMM4,XMM0,0xaa */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = d2_;
        c->xmm[4][1] = d2_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s2_;
    }
    xmm_set_f32(c, 4, xmm_f32(c, 4) + xmm_f32(c, 3));  /* 007d02e8 ADDSS XMM4,XMM3 */
    wrf32(c->r[0], xmm_f32(c, 4));  /* 007d02ec MOVSS dword ptr [EAX],XMM4 */
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa3e01cu);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007d02fa MOVAPS xmmword ptr [ESP + 0x30],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 007d02ff FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[6] + 0xa8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush(c, (double)rdf32(0xa2ae68u));  /* 007d030c FLD float ptr [0xa2ae68] */
    {   /* 007d0312 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d0314 FNSTSW AX */
    {   /* 007d0316 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7d0319u; recomp_jump(c, 0x7d0323u); return; }  /* 007d0319 JP 0x7d0323 */
    c->eip = 0x7d0319u; recomp_jump(c, 0x7d031bu); return;
}
__attribute__((noinline)) void fn_007d031b(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007d031b FSTP ST0 */
    fpush(c, (double)rdf32(0xa2ae68u));  /* 007d031d FLD float ptr [0xa2ae68] */
    c->eip = 0x7d031du; recomp_jump(c, 0x7d0323u); return;
}
__attribute__((noinline)) void fn_007d0323(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 007d0323 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007d0325 FMUL ST1 */
    {   /* 007d0327 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d032b FLD float ptr [ESP + 0x14] */
    {   /* 007d032f FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d0333 FNSTSW AX */
    {   /* 007d0335 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7d0338u; recomp_jump(c, 0x7d033eu); return; }  /* 007d0338 JP 0x7d033e */
    c->eip = 0x7d0338u; recomp_jump(c, 0x7d033au); return;
}
__attribute__((noinline)) void fn_007d033a(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007d033a FSTP ST0 */
    c->eip = 0x7d033cu; recomp_jump(c, 0x7d0378u); return;  /* 007d033c JMP 0x7d0378 */
}
__attribute__((noinline)) void fn_007d033e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d033e FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007d0342 FSQRT */
    {   /* 007d0344 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 007d0346 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d034a MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d0350 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007d0353 SHUFPS XMM3,XMM0,0x0 */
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
    {   /* 007d0357 MULPS XMM3,XMM2 */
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
    {   /* 007d035a MOVAPS xmmword ptr [ECX + 0xe0],XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        wr32((c->r[1] + 0xe0u) + 0u, s0_);
        wr32((c->r[1] + 0xe0u) + 4u, s1_);
        wr32((c->r[1] + 0xe0u) + 8u, s2_);
        wr32((c->r[1] + 0xe0u) + 12u, s3_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007d0361 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 007d0365 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0368 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d036c MULPS XMM2,XMM1 */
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
    {   /* 007d036f MOVAPS xmmword ptr [ESP + 0x30],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 007d0374 MOV dword ptr [ESP + 0x14],ECX */
    c->eip = 0x7d0374u; recomp_jump(c, 0x7d0378u); return;
}
__attribute__((noinline)) void fn_007d0378(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d0378 FLD float ptr [ESP + 0x14] */
    c->r[2] = (c->r[4] + 0x20u);  /* 007d037c LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 007d0380 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d0384 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007d0385 FLD float ptr [ESP + 0x18] */
    c->r[0] = (c->r[4] + 0x34u);  /* 007d0389 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 007d038d FMUL float ptr [0xa3e018] */
        double v_ = (double)rdf32(0xa3e018u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d0393 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 007d0394 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 007d0398 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush_st(c, 1);  /* 007d039e FLD ST1 */
    {   /* 007d03a0 FMUL float ptr [0xa3e014] */
        double v_ = (double)rdf32(0xa3e014u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d03a6 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 007d03a8 FXCH ST0,ST1 */
    {   /* 007d03aa FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d03ae FMUL float ptr [0xa3e010] */
        double v_ = (double)rdf32(0xa3e010u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d03b4 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d03b6 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d03ba CALL 0x6f4410 */
        c->r[4] -= 4; wr32(c->r[4], 0x7d03bfu);
        recomp_call(c, 0x6f4410u);
    }
    c->eip = 0x7d03bau; recomp_jump(c, 0x7d03bfu); return;
}
__attribute__((noinline)) void fn_007d03bf(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 007d03bf LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 007d03c3 CALL 0x4cd1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7d03c8u);
        recomp_call(c, 0x4cd1a0u);
    }
    c->eip = 0x7d03c3u; recomp_jump(c, 0x7d03c8u); return;
}
__attribute__((noinline)) void fn_007d03c8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d03c8 FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007d03cc FSQRT */
    {   /* 007d03ce MOVAPS XMM0,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d03d3 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d03d6 ADDPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007d03d9 MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = (c->r[6] + 0x70u);  /* 007d03de LEA ECX,dword ptr [ESI + 0x70] */
    {   /* 007d03e1 MOVAPS xmmword ptr [ESI + 0x90],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[6] + 0x90u) + 0u, s0_);
        wr32((c->r[6] + 0x90u) + 4u, s1_);
        wr32((c->r[6] + 0x90u) + 8u, s2_);
        wr32((c->r[6] + 0x90u) + 12u, s3_);
    }
    {   /* 007d03e8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007d03e9 MOV ECX,ESI */
    {   /* 007d03eb FMUL float ptr [0xa4bb1c] */
        double v_ = (double)rdf32(0xa4bb1cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d03f1 FSTP float ptr [ESI + 0x9c] */
        wrf32((c->r[6] + 0x9cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d03f7 MOVAPS xmmword ptr [EDI],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[7] + 0u, s0_);
        wr32(c->r[7] + 4u, s1_);
        wr32(c->r[7] + 8u, s2_);
        wr32(c->r[7] + 12u, s3_);
    }
    {   /* 007d03fa CALL 0x7595c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7d03ffu);
        recomp_call(c, 0x7595c0u);
    }
    c->eip = 0x7d03fau; recomp_jump(c, 0x7d03ffu); return;
}
__attribute__((noinline)) void fn_007d03ff(X86 *RECOMP_CTX c) {
    {   /* 007d03ff MOVAPS XMM0,xmmword ptr [ESI + 0x80] */
        uint32_t s0_ = rd32((c->r[6] + 0x80u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x80u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x80u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x80u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d0406 MOVAPS XMM2,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d040a MOVAPS XMM3,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007d040e MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0411 SHUFPS XMM1,XMM0,0xaa */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d2_;
        c->xmm[1][1] = d2_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s2_;
    }
    {   /* 007d0415 MULPS XMM2,XMM1 */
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
    {   /* 007d0418 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d041b SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 007d041f MULPS XMM3,XMM1 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007d0422 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0425 SHUFPS XMM1,XMM0,0x0 */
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
    {   /* 007d0429 MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d042c MULPS XMM0,XMM1 */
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
    {   /* 007d042f MOVAPS XMM1,xmmword ptr [ESI + 0x50] */
        uint32_t s0_ = rd32((c->r[6] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0433 ADDPS XMM0,XMM3 */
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
    {   /* 007d0436 ADDPS XMM0,XMM2 */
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
    {   /* 007d0439 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007d043a SUBPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 007d043d MOVAPS xmmword ptr [ESI + 0x30],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[6] + 0x30u) + 0u, s0_);
        wr32((c->r[6] + 0x30u) + 4u, s1_);
        wr32((c->r[6] + 0x30u) + 8u, s2_);
        wr32((c->r[6] + 0x30u) + 12u, s3_);
    }
    {   /* 007d0441 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007d0442 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007d0443 MOV ESP,EBP */
    {   /* 007d0445 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007d0446 RET 0x8 */
}
__attribute__((noinline)) void fn_007d0450(X86 *RECOMP_CTX c) {
    {   /* 007d0450 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007d0451 MOV EBP,ESP */
    {   /* 007d0453 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007d0456 SUB ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007d0459 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 007d045c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 007d045d MOV EBX,dword ptr [EBP + 0x10] */
    {   /* 007d0460 MOVAPS XMM1,xmmword ptr [EBX + 0x40] */
        uint32_t s0_ = rd32((c->r[3] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x40u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007d0464 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 007d0468 MOVSS XMM0,dword ptr [ESP + 0x10] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x10u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d046e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d046f MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0472 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d0476 MULPS XMM2,XMM1 */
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
    {   /* 007d0479 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007d047a MOV EDI,ECX */
    {   /* 007d047c MOVAPS xmmword ptr [EDI + 0xd0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[7] + 0xd0u) + 0u, s0_);
        wr32((c->r[7] + 0xd0u) + 4u, s1_);
        wr32((c->r[7] + 0xd0u) + 8u, s2_);
        wr32((c->r[7] + 0xd0u) + 12u, s3_);
    }
    {   /* 007d0483 MOVAPS XMM1,xmmword ptr [EBX + 0x50] */
        uint32_t s0_ = rd32((c->r[3] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0487 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d048a SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d048e MULPS XMM2,XMM1 */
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
    {   /* 007d0491 MOVAPS xmmword ptr [EDI + 0xe0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[7] + 0xe0u) + 0u, s0_);
        wr32((c->r[7] + 0xe0u) + 4u, s1_);
        wr32((c->r[7] + 0xe0u) + 8u, s2_);
        wr32((c->r[7] + 0xe0u) + 12u, s3_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[3] + 0x4u))) & 0xffffu);  /* 007d0498 MOV CX,word ptr [EBX + 0x4] */
    wr16((c->r[7] + 0xbeu), (uint16_t)((uint16_t)c->r[1]));  /* 007d049c MOV word ptr [EDI + 0xbe],CX */
    {   /* 007d04a3 MOVAPS XMM0,xmmword ptr [EDI + 0x60] */
        uint32_t s0_ = rd32((c->r[7] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 007d04a7 MOV ECX,dword ptr [EBP + 0x8] */
    c->r[6] = (c->r[7] + 0x10u);  /* 007d04aa LEA ESI,dword ptr [EDI + 0x10] */
    {   /* 007d04ad MOVAPS xmmword ptr [ESI + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x40u) + 0u, s0_);
        wr32((c->r[6] + 0x40u) + 4u, s1_);
        wr32((c->r[6] + 0x40u) + 8u, s2_);
        wr32((c->r[6] + 0x40u) + 12u, s3_);
    }
    c->r[2] = rd32(c->r[1]);  /* 007d04b1 MOV EDX,dword ptr [ECX] */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[2]));  /* 007d04b3 MOV dword ptr [ESI + 0x4c],EDX */
    fpush(c, (double)rdf32((c->r[6] + 0xa4u)));  /* 007d04b6 FLD float ptr [ESI + 0xa4] */
    {   /* 007d04bc MOVAPS XMM1,xmmword ptr [EDI + 0xd0] */
        uint32_t s0_ = rd32((c->r[7] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0xd0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    fpush_st(c, 0);  /* 007d04c3 FLD ST0 */
    {   /* 007d04c5 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007d04c8 FMUL ST1 */
    {   /* 007d04ca MULPS XMM0,XMM1 */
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
    {   /* 007d04cd MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d04d0 SHUFPS XMM2,XMM0,0x55 */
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
    {   /* 007d04d4 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 007d04d7 LEA EAX,dword ptr [ESP + 0x14] */
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 007d04db ADDSS XMM2,XMM0 */
    {   /* 007d04df SHUFPS XMM3,XMM0,0xaa */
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
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 2));  /* 007d04e3 ADDSS XMM3,XMM2 */
    wrf32(c->r[0], xmm_f32(c, 3));  /* 007d04e7 MOVSS dword ptr [EAX],XMM3 */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d04eb FLD float ptr [ESP + 0x14] */
    {   /* 007d04ef FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d04f1 FNSTSW AX */
    fdrop(c);  /* 007d04f3 FSTP ST0 */
    {   /* 007d04f5 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7d04f8u; recomp_jump(c, 0x7d0521u); return; }  /* 007d04f8 JNE 0x7d0521 */
    c->eip = 0x7d04f8u; recomp_jump(c, 0x7d04fau); return;
}
__attribute__((noinline)) void fn_007d04fa(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d04fa FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007d04fe FSQRT */
    {   /* 007d0500 FDIVR float ptr [ESI + 0xa4] */
        double v_ = (double)rdf32((c->r[6] + 0xa4u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 007d0506 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d050a MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d0510 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0513 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d0517 MULPS XMM2,XMM1 */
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
    {   /* 007d051a MOVAPS xmmword ptr [EDI + 0xd0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[7] + 0xd0u) + 0u, s0_);
        wr32((c->r[7] + 0xd0u) + 4u, s1_);
        wr32((c->r[7] + 0xd0u) + 8u, s2_);
        wr32((c->r[7] + 0xd0u) + 12u, s3_);
    }
    c->eip = 0x7d051au; recomp_jump(c, 0x7d0521u); return;
}
__attribute__((noinline)) void fn_007d0521(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 007d0521 MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 007d0524 MOVAPS XMM1,xmmword ptr [EDI + 0xd0] */
        uint32_t s0_ = rd32((c->r[7] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0xd0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 007d052b MOV dword ptr [ESP + 0x18],EDX */
    {   /* 007d052f MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d0535 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0538 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d053c MOVAPS XMM0,xmmword ptr [ESI + 0x50] */
        uint32_t s0_ = rd32((c->r[6] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x50u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d0540 MULPS XMM2,XMM1 */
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
    {   /* 007d0543 ADDPS XMM0,XMM2 */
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
    {   /* 007d0546 MOVAPS xmmword ptr [ESI + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x50u) + 0u, s0_);
        wr32((c->r[6] + 0x50u) + 4u, s1_);
        wr32((c->r[6] + 0x50u) + 8u, s2_);
        wr32((c->r[6] + 0x50u) + 12u, s3_);
    }
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 007d054a MOV EAX,dword ptr [ECX + 0xc] */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 007d054d MOV dword ptr [ESI + 0x5c],EAX */
    c->r[0] = (c->r[6] + 0x70u);  /* 007d0550 LEA EAX,dword ptr [ESI + 0x70] */
    c->r[2] = rd32(c->r[0]);  /* 007d0553 MOV EDX,dword ptr [EAX] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 007d0555 MOV dword ptr [ESP + 0x20],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 007d0559 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 007d055c MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 007d0560 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 007d0563 MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 007d0566 MOV dword ptr [ESP + 0x28],EDX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 007d056a MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 007d056e MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d0573 MOVAPS xmmword ptr [ESI + 0x60],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x60u) + 0u, s0_);
        wr32((c->r[6] + 0x60u) + 4u, s1_);
        wr32((c->r[6] + 0x60u) + 8u, s2_);
        wr32((c->r[6] + 0x60u) + 12u, s3_);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007d0580 MOVAPS XMM2,xmmword ptr [EDI + 0xe0] */
        uint32_t s0_ = rd32((c->r[7] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0xe0u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 007d0587 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007d058b FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d058f MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d0595 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0598 SHUFPS XMM1,XMM0,0x0 */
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
    {   /* 007d059c MULPS XMM1,XMM2 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007d059f MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d05a2 MULPS XMM0,XMM1 */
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
    {   /* 007d05a5 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007d05a8 SHUFPS XMM3,XMM0,0x55 */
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
    {   /* 007d05ac MOVAPS XMM4,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 0));  /* 007d05af ADDSS XMM3,XMM0 */
    {   /* 007d05b3 SHUFPS XMM4,XMM0,0xaa */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = d2_;
        c->xmm[4][1] = d2_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s2_;
    }
    xmm_set_f32(c, 4, xmm_f32(c, 4) + xmm_f32(c, 3));  /* 007d05b7 ADDSS XMM4,XMM3 */
    wrf32(c->r[2], xmm_f32(c, 4));  /* 007d05bb MOVSS dword ptr [EDX],XMM4 */
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa3e01cu);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007d05c9 MOVAPS xmmword ptr [ESP + 0x30],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 007d05ce FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[6] + 0xa8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush(c, (double)rdf32(0xa2ae68u));  /* 007d05db FLD float ptr [0xa2ae68] */
    {   /* 007d05e1 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d05e3 FNSTSW AX */
    {   /* 007d05e5 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7d05e8u; recomp_jump(c, 0x7d05f2u); return; }  /* 007d05e8 JP 0x7d05f2 */
    c->eip = 0x7d05e8u; recomp_jump(c, 0x7d05eau); return;
}
__attribute__((noinline)) void fn_007d05ea(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007d05ea FSTP ST0 */
    fpush(c, (double)rdf32(0xa2ae68u));  /* 007d05ec FLD float ptr [0xa2ae68] */
    c->eip = 0x7d05ecu; recomp_jump(c, 0x7d05f2u); return;
}
__attribute__((noinline)) void fn_007d05f2(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 007d05f2 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007d05f4 FMUL ST1 */
    {   /* 007d05f6 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d05fa FLD float ptr [ESP + 0x14] */
    {   /* 007d05fe FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d0602 FNSTSW AX */
    {   /* 007d0604 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7d0607u; recomp_jump(c, 0x7d060du); return; }  /* 007d0607 JP 0x7d060d */
    c->eip = 0x7d0607u; recomp_jump(c, 0x7d0609u); return;
}
__attribute__((noinline)) void fn_007d0609(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007d0609 FSTP ST0 */
    c->eip = 0x7d060bu; recomp_jump(c, 0x7d0647u); return;  /* 007d060b JMP 0x7d0647 */
}
__attribute__((noinline)) void fn_007d060d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d060d FLD float ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007d0611 MOV EAX,dword ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007d0615 FSQRT */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 007d0617 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 007d061b FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 007d061d FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d0621 MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d0627 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007d062a SHUFPS XMM3,XMM0,0x0 */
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
    {   /* 007d062e MULPS XMM3,XMM2 */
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
    {   /* 007d0631 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0634 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d0638 MULPS XMM2,XMM1 */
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
    {   /* 007d063b MOVAPS xmmword ptr [EDI + 0xe0],XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        wr32((c->r[7] + 0xe0u) + 0u, s0_);
        wr32((c->r[7] + 0xe0u) + 4u, s1_);
        wr32((c->r[7] + 0xe0u) + 8u, s2_);
        wr32((c->r[7] + 0xe0u) + 12u, s3_);
    }
    {   /* 007d0642 MOVAPS xmmword ptr [ESP + 0x30],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    c->eip = 0x7d0642u; recomp_jump(c, 0x7d0647u); return;
}
__attribute__((noinline)) void fn_007d0647(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d0647 FLD float ptr [ESP + 0x14] */
    c->r[1] = (c->r[4] + 0x20u);  /* 007d064b LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 007d064f FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d0653 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007d0654 FLD float ptr [ESP + 0x18] */
    c->r[2] = (c->r[4] + 0x34u);  /* 007d0658 LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 007d065c FMUL float ptr [0xa3e018] */
        double v_ = (double)rdf32(0xa3e018u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d0662 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 007d0663 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 007d0667 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush_st(c, 1);  /* 007d066d FLD ST1 */
    {   /* 007d066f FMUL float ptr [0xa3e014] */
        double v_ = (double)rdf32(0xa3e014u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d0675 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 007d0677 FXCH ST0,ST1 */
    {   /* 007d0679 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d067d FMUL float ptr [0xa3e010] */
        double v_ = (double)rdf32(0xa3e010u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d0683 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d0685 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d0689 CALL 0x6f4410 */
        c->r[4] -= 4; wr32(c->r[4], 0x7d068eu);
        recomp_call(c, 0x6f4410u);
    }
    c->eip = 0x7d0689u; recomp_jump(c, 0x7d068eu); return;
}
__attribute__((noinline)) void fn_007d068e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 007d068e LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 007d0692 CALL 0x4cd1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7d0697u);
        recomp_call(c, 0x4cd1a0u);
    }
    c->eip = 0x7d0692u; recomp_jump(c, 0x7d0697u); return;
}
__attribute__((noinline)) void fn_007d0697(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d0697 FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007d069b FSQRT */
    {   /* 007d069d MOVAPS XMM0,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d06a2 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d06a5 ADDPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007d06a8 MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[0] = (c->r[6] + 0x70u);  /* 007d06ad LEA EAX,dword ptr [ESI + 0x70] */
    {   /* 007d06b0 MOVAPS xmmword ptr [ESI + 0x90],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[6] + 0x90u) + 0u, s0_);
        wr32((c->r[6] + 0x90u) + 4u, s1_);
        wr32((c->r[6] + 0x90u) + 8u, s2_);
        wr32((c->r[6] + 0x90u) + 12u, s3_);
    }
    {   /* 007d06b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007d06b8 MOV ECX,ESI */
    {   /* 007d06ba FMUL float ptr [0xa4bb1c] */
        double v_ = (double)rdf32(0xa4bb1cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d06c0 FSTP float ptr [ESI + 0x9c] */
        wrf32((c->r[6] + 0x9cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d06c6 MOVAPS xmmword ptr [ESI + 0x70],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x70u) + 0u, s0_);
        wr32((c->r[6] + 0x70u) + 4u, s1_);
        wr32((c->r[6] + 0x70u) + 8u, s2_);
        wr32((c->r[6] + 0x70u) + 12u, s3_);
    }
    {   /* 007d06ca CALL 0x7595c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7d06cfu);
        recomp_call(c, 0x7595c0u);
    }
    c->eip = 0x7d06cau; recomp_jump(c, 0x7d06cfu); return;
}
__attribute__((noinline)) void fn_007d06cf(X86 *RECOMP_CTX c) {
    {   /* 007d06cf MOVAPS XMM0,xmmword ptr [ESI + 0x80] */
        uint32_t s0_ = rd32((c->r[6] + 0x80u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x80u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x80u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x80u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d06d6 MOVAPS XMM2,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d06da MOVAPS XMM3,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007d06de MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d06e1 SHUFPS XMM1,XMM0,0xaa */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d2_;
        c->xmm[1][1] = d2_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s2_;
    }
    {   /* 007d06e5 MULPS XMM2,XMM1 */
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
    {   /* 007d06e8 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d06eb SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 007d06ef MULPS XMM3,XMM1 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007d06f2 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d06f5 SHUFPS XMM1,XMM0,0x0 */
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
    {   /* 007d06f9 MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d06fc MULPS XMM0,XMM1 */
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
    {   /* 007d06ff MOVAPS XMM1,xmmword ptr [ESI + 0x50] */
        uint32_t s0_ = rd32((c->r[6] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0703 ADDPS XMM0,XMM3 */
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
    {   /* 007d0706 ADDPS XMM0,XMM2 */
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
    {   /* 007d0709 SUBPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 007d070c MOVAPS xmmword ptr [ESI + 0x30],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[6] + 0x30u) + 0u, s0_);
        wr32((c->r[6] + 0x30u) + 4u, s1_);
        wr32((c->r[6] + 0x30u) + 8u, s2_);
        wr32((c->r[6] + 0x30u) + 12u, s3_);
    }
    {   /* 007d0710 MOVAPS XMM0,xmmword ptr [EBX + 0x10] */
        uint32_t s0_ = rd32((c->r[3] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d0714 MOVAPS xmmword ptr [EDI + 0xd0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[7] + 0xd0u) + 0u, s0_);
        wr32((c->r[7] + 0xd0u) + 4u, s1_);
        wr32((c->r[7] + 0xd0u) + 8u, s2_);
        wr32((c->r[7] + 0xd0u) + 12u, s3_);
    }
    {   /* 007d071b MOVAPS XMM0,xmmword ptr [EBX + 0x20] */
        uint32_t s0_ = rd32((c->r[3] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d071f MOVAPS xmmword ptr [EDI + 0xe0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[7] + 0xe0u) + 0u, s0_);
        wr32((c->r[7] + 0xe0u) + 4u, s1_);
        wr32((c->r[7] + 0xe0u) + 8u, s2_);
        wr32((c->r[7] + 0xe0u) + 12u, s3_);
    }
    {   /* 007d0726 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007d0727 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[3] + 0x80u);  /* 007d0728 LEA EAX,dword ptr [EBX + 0x80] */
    {   /* 007d072e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007d072f MOV ESP,EBP */
    {   /* 007d0731 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 007d0732 RET 0xc */
}
__attribute__((noinline)) void fn_007d0760(X86 *RECOMP_CTX c) {
    {   /* 007d0760 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007d0761 MOV EBP,ESP */
    {   /* 007d0763 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007d0766 SUB ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007d0769 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 007d076c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d076d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 007d076e MOV dword ptr [ESP + 0x14],EAX */
    {   /* 007d0772 MOVSS XMM0,dword ptr [ESP + 0x14] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x14u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d0778 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d077b SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d077f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 007d0780 MOV EDI,dword ptr [EBP + 0x10] */
    {   /* 007d0783 MOVAPS XMM1,xmmword ptr [EDI + 0x40] */
        uint32_t s0_ = rd32((c->r[7] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x40u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0787 MULPS XMM2,XMM1 */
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
    {   /* 007d078a MOVAPS xmmword ptr [ECX + 0xd0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[1] + 0xd0u) + 0u, s0_);
        wr32((c->r[1] + 0xd0u) + 4u, s1_);
        wr32((c->r[1] + 0xd0u) + 8u, s2_);
        wr32((c->r[1] + 0xd0u) + 12u, s3_);
    }
    {   /* 007d0791 MOVAPS XMM1,xmmword ptr [EDI + 0x50] */
        uint32_t s0_ = rd32((c->r[7] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0795 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0798 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d079c MULPS XMM2,XMM1 */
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
    {   /* 007d079f MOVAPS xmmword ptr [ECX + 0xe0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[1] + 0xe0u) + 0u, s0_);
        wr32((c->r[1] + 0xe0u) + 4u, s1_);
        wr32((c->r[1] + 0xe0u) + 8u, s2_);
        wr32((c->r[1] + 0xe0u) + 12u, s3_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[7] + 0x4u))) & 0xffffu);  /* 007d07a6 MOV DX,word ptr [EDI + 0x4] */
    wr16((c->r[1] + 0xbeu), (uint16_t)((uint16_t)c->r[2]));  /* 007d07aa MOV word ptr [ECX + 0xbe],DX */
    {   /* 007d07b1 MOVAPS XMM0,xmmword ptr [ECX + 0x60] */
        uint32_t s0_ = rd32((c->r[1] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 007d07b5 MOV EDX,dword ptr [EBP + 0x8] */
    c->r[6] = (c->r[1] + 0x10u);  /* 007d07b8 LEA ESI,dword ptr [ECX + 0x10] */
    {   /* 007d07bb MOVAPS xmmword ptr [ESI + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x40u) + 0u, s0_);
        wr32((c->r[6] + 0x40u) + 4u, s1_);
        wr32((c->r[6] + 0x40u) + 8u, s2_);
        wr32((c->r[6] + 0x40u) + 12u, s3_);
    }
    c->r[0] = rd32(c->r[2]);  /* 007d07bf MOV EAX,dword ptr [EDX] */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 007d07c1 MOV dword ptr [ESI + 0x4c],EAX */
    fpush(c, (double)rdf32((c->r[6] + 0xa4u)));  /* 007d07c4 FLD float ptr [ESI + 0xa4] */
    {   /* 007d07ca MOVAPS XMM1,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    fpush_st(c, 0);  /* 007d07d1 FLD ST0 */
    {   /* 007d07d3 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007d07d6 FMUL ST1 */
    {   /* 007d07d8 MULPS XMM0,XMM1 */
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
    {   /* 007d07db MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d07de SHUFPS XMM2,XMM0,0x55 */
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
    {   /* 007d07e2 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 007d07e5 LEA EAX,dword ptr [ESP + 0x14] */
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 007d07e9 ADDSS XMM2,XMM0 */
    {   /* 007d07ed SHUFPS XMM3,XMM0,0xaa */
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
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 2));  /* 007d07f1 ADDSS XMM3,XMM2 */
    wrf32(c->r[0], xmm_f32(c, 3));  /* 007d07f5 MOVSS dword ptr [EAX],XMM3 */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d07f9 FLD float ptr [ESP + 0x14] */
    {   /* 007d07fd FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d07ff FNSTSW AX */
    fdrop(c);  /* 007d0801 FSTP ST0 */
    {   /* 007d0803 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7d0806u; recomp_jump(c, 0x7d082fu); return; }  /* 007d0806 JNE 0x7d082f */
    c->eip = 0x7d0806u; recomp_jump(c, 0x7d0808u); return;
}
__attribute__((noinline)) void fn_007d0808(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d0808 FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007d080c FSQRT */
    {   /* 007d080e FDIVR float ptr [ESI + 0xa4] */
        double v_ = (double)rdf32((c->r[6] + 0xa4u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 007d0814 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d0818 MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d081e MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0821 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d0825 MULPS XMM2,XMM1 */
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
    {   /* 007d0828 MOVAPS xmmword ptr [ECX + 0xd0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[1] + 0xd0u) + 0u, s0_);
        wr32((c->r[1] + 0xd0u) + 4u, s1_);
        wr32((c->r[1] + 0xd0u) + 8u, s2_);
        wr32((c->r[1] + 0xd0u) + 12u, s3_);
    }
    c->eip = 0x7d0828u; recomp_jump(c, 0x7d082fu); return;
}
__attribute__((noinline)) void fn_007d082f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 007d082f MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 007d0832 MOVAPS XMM1,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007d0839 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 007d083d MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d0843 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0846 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d084a MOVAPS XMM0,xmmword ptr [ESI + 0x50] */
        uint32_t s0_ = rd32((c->r[6] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x50u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d084e MULPS XMM2,XMM1 */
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
    {   /* 007d0851 ADDPS XMM0,XMM2 */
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
    {   /* 007d0854 MOVAPS xmmword ptr [ESI + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x50u) + 0u, s0_);
        wr32((c->r[6] + 0x50u) + 4u, s1_);
        wr32((c->r[6] + 0x50u) + 8u, s2_);
        wr32((c->r[6] + 0x50u) + 12u, s3_);
    }
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 007d0858 MOV EAX,dword ptr [EDX + 0xc] */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 007d085b MOV dword ptr [ESI + 0x5c],EAX */
    c->r[0] = (c->r[6] + 0x70u);  /* 007d085e LEA EAX,dword ptr [ESI + 0x70] */
    c->r[3] = rd32(c->r[0]);  /* 007d0861 MOV EBX,dword ptr [EAX] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 007d0863 MOV dword ptr [ESP + 0x20],EBX */
    c->r[3] = rd32((c->r[0] + 0x4u));  /* 007d0867 MOV EBX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 007d086a MOV dword ptr [ESP + 0x24],EBX */
    c->r[3] = rd32((c->r[0] + 0x8u));  /* 007d086e MOV EBX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 007d0871 MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 007d0874 MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 007d0878 MOV dword ptr [ESP + 0x28],EBX */
    {   /* 007d087c MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d0881 MOVAPS xmmword ptr [ESI + 0x60],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x60u) + 0u, s0_);
        wr32((c->r[6] + 0x60u) + 4u, s1_);
        wr32((c->r[6] + 0x60u) + 8u, s2_);
        wr32((c->r[6] + 0x60u) + 12u, s3_);
    }
    { const uint32_t left_ = rd32((c->r[2] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007d088e MOVAPS XMM2,xmmword ptr [ECX + 0xe0] */
        uint32_t s0_ = rd32((c->r[1] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xe0u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 007d0895 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 007d0899 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d089d MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d08a3 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d08a6 SHUFPS XMM1,XMM0,0x0 */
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
    {   /* 007d08aa MULPS XMM1,XMM2 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007d08ad MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d08b0 MULPS XMM0,XMM1 */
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
    {   /* 007d08b3 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007d08b6 SHUFPS XMM3,XMM0,0x55 */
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
    {   /* 007d08ba MOVAPS XMM4,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 0));  /* 007d08bd ADDSS XMM3,XMM0 */
    {   /* 007d08c1 SHUFPS XMM4,XMM0,0xaa */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = d2_;
        c->xmm[4][1] = d2_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s2_;
    }
    xmm_set_f32(c, 4, xmm_f32(c, 4) + xmm_f32(c, 3));  /* 007d08c5 ADDSS XMM4,XMM3 */
    wrf32(c->r[0], xmm_f32(c, 4));  /* 007d08c9 MOVSS dword ptr [EAX],XMM4 */
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa3e01cu);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007d08d7 MOVAPS xmmword ptr [ESP + 0x30],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 007d08dc FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[6] + 0xa8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush(c, (double)rdf32(0xa2ae68u));  /* 007d08e9 FLD float ptr [0xa2ae68] */
    {   /* 007d08ef FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d08f1 FNSTSW AX */
    {   /* 007d08f3 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7d08f6u; recomp_jump(c, 0x7d0900u); return; }  /* 007d08f6 JP 0x7d0900 */
    c->eip = 0x7d08f6u; recomp_jump(c, 0x7d08f8u); return;
}
__attribute__((noinline)) void fn_007d08f8(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007d08f8 FSTP ST0 */
    fpush(c, (double)rdf32(0xa2ae68u));  /* 007d08fa FLD float ptr [0xa2ae68] */
    c->eip = 0x7d08fau; recomp_jump(c, 0x7d0900u); return;
}
__attribute__((noinline)) void fn_007d0900(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 007d0900 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007d0902 FMUL ST1 */
    {   /* 007d0904 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d0908 FLD float ptr [ESP + 0x14] */
    {   /* 007d090c FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007d0910 FNSTSW AX */
    {   /* 007d0912 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7d0915u; recomp_jump(c, 0x7d091bu); return; }  /* 007d0915 JP 0x7d091b */
    c->eip = 0x7d0915u; recomp_jump(c, 0x7d0917u); return;
}
__attribute__((noinline)) void fn_007d0917(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007d0917 FSTP ST0 */
    c->eip = 0x7d0919u; recomp_jump(c, 0x7d0955u); return;  /* 007d0919 JMP 0x7d0955 */
}
__attribute__((noinline)) void fn_007d091b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d091b FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007d091f FSQRT */
    {   /* 007d0921 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 007d0923 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d0927 MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007d092d MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007d0930 SHUFPS XMM3,XMM0,0x0 */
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
    {   /* 007d0934 MULPS XMM3,XMM2 */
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
    {   /* 007d0937 MOVAPS xmmword ptr [ECX + 0xe0],XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        wr32((c->r[1] + 0xe0u) + 0u, s0_);
        wr32((c->r[1] + 0xe0u) + 4u, s1_);
        wr32((c->r[1] + 0xe0u) + 8u, s2_);
        wr32((c->r[1] + 0xe0u) + 12u, s3_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007d093e MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 007d0942 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d0945 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007d0949 MULPS XMM2,XMM1 */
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
    {   /* 007d094c MOVAPS xmmword ptr [ESP + 0x30],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 007d0951 MOV dword ptr [ESP + 0x14],ECX */
    c->eip = 0x7d0951u; recomp_jump(c, 0x7d0955u); return;
}
__attribute__((noinline)) void fn_007d0955(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d0955 FLD float ptr [ESP + 0x14] */
    c->r[2] = (c->r[4] + 0x20u);  /* 007d0959 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 007d095d FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d0961 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007d0962 FLD float ptr [ESP + 0x18] */
    c->r[0] = (c->r[4] + 0x34u);  /* 007d0966 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 007d096a FMUL float ptr [0xa3e018] */
        double v_ = (double)rdf32(0xa3e018u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d0970 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 007d0971 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 007d0975 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush_st(c, 1);  /* 007d097b FLD ST1 */
    {   /* 007d097d FMUL float ptr [0xa3e014] */
        double v_ = (double)rdf32(0xa3e014u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d0983 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 007d0985 FXCH ST0,ST1 */
    {   /* 007d0987 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d098b FMUL float ptr [0xa3e010] */
        double v_ = (double)rdf32(0xa3e010u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d0991 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d0993 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d0997 CALL 0x6f4410 */
        c->r[4] -= 4; wr32(c->r[4], 0x7d099cu);
        recomp_call(c, 0x6f4410u);
    }
    c->eip = 0x7d0997u; recomp_jump(c, 0x7d099cu); return;
}
__attribute__((noinline)) void fn_007d099c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 007d099c LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 007d09a0 CALL 0x4cd1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7d09a5u);
        recomp_call(c, 0x4cd1a0u);
    }
    c->eip = 0x7d09a0u; recomp_jump(c, 0x7d09a5u); return;
}
__attribute__((noinline)) void fn_007d09a5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007d09a5 FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007d09a9 FSQRT */
    {   /* 007d09ab MOVAPS XMM0,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d09b0 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d09b3 ADDPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007d09b6 MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = (c->r[6] + 0x70u);  /* 007d09bb LEA ECX,dword ptr [ESI + 0x70] */
    {   /* 007d09be MOVAPS xmmword ptr [ESI + 0x90],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[6] + 0x90u) + 0u, s0_);
        wr32((c->r[6] + 0x90u) + 4u, s1_);
        wr32((c->r[6] + 0x90u) + 8u, s2_);
        wr32((c->r[6] + 0x90u) + 12u, s3_);
    }
    {   /* 007d09c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007d09c6 MOV ECX,ESI */
    {   /* 007d09c8 FMUL float ptr [0xa4bb30] */
        double v_ = (double)rdf32(0xa4bb30u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007d09ce FSTP float ptr [ESI + 0x9c] */
        wrf32((c->r[6] + 0x9cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007d09d4 MOVAPS xmmword ptr [ESI + 0x70],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x70u) + 0u, s0_);
        wr32((c->r[6] + 0x70u) + 4u, s1_);
        wr32((c->r[6] + 0x70u) + 8u, s2_);
        wr32((c->r[6] + 0x70u) + 12u, s3_);
    }
    {   /* 007d09d8 CALL 0x7595c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7d09ddu);
        recomp_call(c, 0x7595c0u);
    }
    c->eip = 0x7d09d8u; recomp_jump(c, 0x7d09ddu); return;
}
__attribute__((noinline)) void fn_007d09dd(X86 *RECOMP_CTX c) {
    {   /* 007d09dd MOVAPS XMM0,xmmword ptr [ESI + 0x80] */
        uint32_t s0_ = rd32((c->r[6] + 0x80u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x80u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x80u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x80u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d09e4 MOVAPS XMM2,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007d09e8 MOVAPS XMM3,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007d09ec MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d09ef SHUFPS XMM1,XMM0,0xaa */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = d2_;
        c->xmm[1][1] = d2_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s2_;
    }
    {   /* 007d09f3 MULPS XMM2,XMM1 */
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
    {   /* 007d09f6 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d09f9 SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 007d09fd MULPS XMM3,XMM1 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007d0a00 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0a03 SHUFPS XMM1,XMM0,0x0 */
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
    {   /* 007d0a07 MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007d0a0a MULPS XMM0,XMM1 */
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
    {   /* 007d0a0d MOVAPS XMM1,xmmword ptr [ESI + 0x50] */
        uint32_t s0_ = rd32((c->r[6] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007d0a11 ADDPS XMM0,XMM3 */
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
    {   /* 007d0a14 ADDPS XMM0,XMM2 */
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
    c->r[0] = (c->r[7] + 0x80u);  /* 007d0a17 LEA EAX,dword ptr [EDI + 0x80] */
    {   /* 007d0a1d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007d0a1e SUBPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 007d0a21 MOVAPS xmmword ptr [ESI + 0x30],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[6] + 0x30u) + 0u, s0_);
        wr32((c->r[6] + 0x30u) + 4u, s1_);
        wr32((c->r[6] + 0x30u) + 8u, s2_);
        wr32((c->r[6] + 0x30u) + 12u, s3_);
    }
    {   /* 007d0a25 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007d0a26 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007d0a27 MOV ESP,EBP */
    {   /* 007d0a29 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 007d0a2a RET 0xc */
}
__attribute__((noinline)) void fn_007d0a40(X86 *RECOMP_CTX c) {
    {   /* 007d0a40 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007d0a45 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007d0a46 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa01ce4u));  /* 007d0a48 MOV dword ptr [ESI],0xa01ce4 */
    if (c->eflags_zf) { c->eip = 0x7d0a4eu; recomp_jump(c, 0x7d0a63u); return; }  /* 007d0a4e JE 0x7d0a63 */
    c->eip = 0x7d0a4eu; recomp_jump(c, 0x7d0a50u); return;
}
__attribute__((noinline)) void fn_007d0a50(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x4u)));  /* 007d0a50 MOVZX EDX,word ptr [ESI + 0x4] */
    c->r[1] = rd32(0xb49468u);  /* 007d0a54 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 007d0a5a MOV EAX,dword ptr [ECX] */
    {   /* 007d0a5c PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d0a5e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d0a5f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d0a60 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x7d0a63u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7d0a60u; recomp_jump(c, 0x7d0a63u); return;
}
__attribute__((noinline)) void fn_007d0a63(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007d0a63 MOV EAX,ESI */
    {   /* 007d0a65 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007d0a66 RET 0x4 */
}
bool unit_007d0012(X86* c, uint32_t va) {
    switch (va) {
    case 0x7d0012: fn_007d0012(c); return true;
    case 0x7d001a: fn_007d001a(c); return true;
    case 0x7d0120: fn_007d0120(c); return true;
    case 0x7d0166: fn_007d0166(c); return true;
    case 0x7d016e: fn_007d016e(c); return true;
    case 0x7d01ab: fn_007d01ab(c); return true;
    case 0x7d01b3: fn_007d01b3(c); return true;
    case 0x7d0229: fn_007d0229(c); return true;
    case 0x7d0250: fn_007d0250(c); return true;
    case 0x7d031b: fn_007d031b(c); return true;
    case 0x7d0323: fn_007d0323(c); return true;
    case 0x7d033a: fn_007d033a(c); return true;
    case 0x7d033e: fn_007d033e(c); return true;
    case 0x7d0378: fn_007d0378(c); return true;
    case 0x7d03bf: fn_007d03bf(c); return true;
    case 0x7d03c8: fn_007d03c8(c); return true;
    case 0x7d03ff: fn_007d03ff(c); return true;
    case 0x7d0450: fn_007d0450(c); return true;
    case 0x7d04fa: fn_007d04fa(c); return true;
    case 0x7d0521: fn_007d0521(c); return true;
    case 0x7d05ea: fn_007d05ea(c); return true;
    case 0x7d05f2: fn_007d05f2(c); return true;
    case 0x7d0609: fn_007d0609(c); return true;
    case 0x7d060d: fn_007d060d(c); return true;
    case 0x7d0647: fn_007d0647(c); return true;
    case 0x7d068e: fn_007d068e(c); return true;
    case 0x7d0697: fn_007d0697(c); return true;
    case 0x7d06cf: fn_007d06cf(c); return true;
    case 0x7d0760: fn_007d0760(c); return true;
    case 0x7d0808: fn_007d0808(c); return true;
    case 0x7d082f: fn_007d082f(c); return true;
    case 0x7d08f8: fn_007d08f8(c); return true;
    case 0x7d0900: fn_007d0900(c); return true;
    case 0x7d0917: fn_007d0917(c); return true;
    case 0x7d091b: fn_007d091b(c); return true;
    case 0x7d0955: fn_007d0955(c); return true;
    case 0x7d099c: fn_007d099c(c); return true;
    case 0x7d09a5: fn_007d09a5(c); return true;
    case 0x7d09dd: fn_007d09dd(c); return true;
    case 0x7d0a40: fn_007d0a40(c); return true;
    case 0x7d0a50: fn_007d0a50(c); return true;
    case 0x7d0a63: fn_007d0a63(c); return true;
    default: return false;
    }
}
