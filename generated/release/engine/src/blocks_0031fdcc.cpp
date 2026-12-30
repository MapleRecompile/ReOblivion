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
__attribute__((noinline)) void fn_0071fdcc(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x2u);  /* 0071fdcc SHR EAX,0x2 */
    {   /* 0071fdcf TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71fdd1u; recomp_jump(c, 0x71fdecu); return; }  /* 0071fdd1 JNE 0x71fdec */
    c->eip = 0x71fdd1u; recomp_jump(c, 0x71fdd3u); return;
}
__attribute__((noinline)) void fn_0071fdd3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0071fdd3 MOV ECX,EBX */
    {   /* 0071fdd5 CALL 0x476380 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fddau);
        recomp_call(c, 0x476380u);
    }
    c->eip = 0x71fdd5u; recomp_jump(c, 0x71fddau); return;
}
__attribute__((noinline)) void fn_0071fdda(X86 *RECOMP_CTX c) {
    {   /* 0071fdda FCOMP float ptr [0xad0b50] */
        fcom(c, ST(c, 0), (double)rdf32(0xad0b50u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0071fde0 FNSTSW AX */
    {   /* 0071fde2 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x71fde5u; recomp_jump(c, 0x71fdecu); return; }  /* 0071fde5 JP 0x71fdec */
    c->eip = 0x71fde5u; recomp_jump(c, 0x71fde7u); return;
}
__attribute__((noinline)) void fn_0071fde7(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x1au), (uint8_t)(0x1u));  /* 0071fde7 MOV byte ptr [ESP + 0x1a],0x1 */
    c->eip = 0x71fde7u; recomp_jump(c, 0x71fdecu); return;
}
__attribute__((noinline)) void fn_0071fdec(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1bu))) & 0xffu);  /* 0071fdec MOV AL,byte ptr [ESP + 0x1b] */
    {   /* 0071fdf0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71fdf2u; recomp_jump(c, 0x71fe1cu); return; }  /* 0071fdf2 JNE 0x71fe1c */
    c->eip = 0x71fdf2u; recomp_jump(c, 0x71fdf4u); return;
}
__attribute__((noinline)) void fn_0071fdf4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x360u));  /* 0071fdf4 MOV ECX,dword ptr [ESI + 0x360] */
    {   /* 0071fdfa XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071fdfc CMP ECX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x71fdfeu; recomp_jump(c, 0x71fe10u); return; }  /* 0071fdfe JE 0x71fe10 */
    c->eip = 0x71fdfeu; recomp_jump(c, 0x71fe00u); return;
}
__attribute__((noinline)) void fn_0071fe00(X86 *RECOMP_CTX c) {
    {   /* 0071fe00 XORPS XMM0,XMM0 */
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
    {   /* 0071fe03 MOVAPS xmmword ptr [ESI + 0x350],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x350u) + 0u, s0_);
        wr32((c->r[6] + 0x350u) + 4u, s1_);
        wr32((c->r[6] + 0x350u) + 8u, s2_);
        wr32((c->r[6] + 0x350u) + 12u, s3_);
    }
    wr32((c->r[6] + 0x360u), (uint32_t)(c->r[0]));  /* 0071fe0a MOV dword ptr [ESI + 0x360],EAX */
    c->eip = 0x71fe0au; recomp_jump(c, 0x71fe10u); return;
}
__attribute__((noinline)) void fn_0071fe10(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x304u), (uint32_t)(c->r[0]));  /* 0071fe10 MOV dword ptr [ESI + 0x304],EAX */
    wr32((c->r[6] + 0x308u), (uint32_t)(c->r[0]));  /* 0071fe16 MOV dword ptr [ESI + 0x308],EAX */
    c->eip = 0x71fe16u; recomp_jump(c, 0x71fe1cu); return;
}
__attribute__((noinline)) void fn_0071fe1c(X86 *RECOMP_CTX c) {
    {   /* 0071fe1c MOVAPS XMM2,xmmword ptr [0xb48740] */
        uint32_t s0_ = rd32(0xb48740u + 0u);
        uint32_t s1_ = rd32(0xb48740u + 4u);
        uint32_t s2_ = rd32(0xb48740u + 8u);
        uint32_t s3_ = rd32(0xb48740u + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0071fe23 MOVAPS XMM3,xmmword ptr [ESI + 0x2f0] */
        uint32_t s0_ = rd32((c->r[6] + 0x2f0u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x2f0u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x2f0u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x2f0u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0071fe2a MOVAPS XMM1,xmmword ptr [0x9f2e80] */
        uint32_t s0_ = rd32(0x9f2e80u + 0u);
        uint32_t s1_ = rd32(0x9f2e80u + 4u);
        uint32_t s2_ = rd32(0x9f2e80u + 8u);
        uint32_t s3_ = rd32(0x9f2e80u + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1bu))) & 0xffu);  /* 0071fe31 MOV AL,byte ptr [ESP + 0x1b] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3a83126fu));  /* 0071fe35 MOV dword ptr [ESP + 0x1c],0x3a83126f */
    {   /* 0071fe3d MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0071fe43 SHUFPS XMM0,XMM0,0x0 */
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
    {   /* 0071fe47 SUBPS XMM3,XMM2 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0071fe4a MOVAPS xmmword ptr [ESP + 0xd0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xd0u) + 0u, s0_);
        wr32((c->r[4] + 0xd0u) + 4u, s1_);
        wr32((c->r[4] + 0xd0u) + 8u, s2_);
        wr32((c->r[4] + 0xd0u) + 12u, s3_);
    }
    {   /* 0071fe52 ANDPS XMM3,XMM1 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = d0_ & s0_;
        c->xmm[3][1] = d1_ & s1_;
        c->xmm[3][2] = d2_ & s2_;
        c->xmm[3][3] = d3_ & s3_;
    }
    {   /* 0071fe55 CMPLTPS XMM0,XMM3 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        uint32_t mask0_ = sse_compare(a0_, b0_, 1u);
        c->xmm[0][0] = mask0_;
        uint32_t mask1_ = sse_compare(a1_, b1_, 1u);
        c->xmm[0][1] = mask1_;
        uint32_t mask2_ = sse_compare(a2_, b2_, 1u);
        c->xmm[0][2] = mask2_;
        uint32_t mask3_ = sse_compare(a3_, b3_, 1u);
        c->xmm[0][3] = mask3_;
    }
    c->r[2] = ((c->xmm[0][0] >> 31) << 0) | ((c->xmm[0][1] >> 31) << 1) | ((c->xmm[0][2] >> 31) << 2) | ((c->xmm[0][3] >> 31) << 3);  /* 0071fe59 MOVMSKPS EDX,XMM0 */
    {   /* 0071fe5c AND DL,0x7 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x7u) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071fe5f NEG DL */
        uint32_t b_ = (uint8_t)c->r[2], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071fe61 SBB DL,DL */
        uint32_t a_ = (uint8_t)c->r[2], b_ = (uint8_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071fe63 INC DL */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0071fe65 AND AL,DL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[2]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1bu), (uint8_t)((uint8_t)c->r[0]));  /* 0071fe67 MOV byte ptr [ESP + 0x1b],AL */
    c->r[0] = rd32((c->r[6] + 0x1f4u));  /* 0071fe6b MOV EAX,dword ptr [ESI + 0x1f4] */
    if (!c->eflags_zf) { c->eip = 0x71fe71u; recomp_jump(c, 0x71fe78u); return; }  /* 0071fe71 JNE 0x71fe78 */
    c->eip = 0x71fe71u; recomp_jump(c, 0x71fe73u); return;
}
__attribute__((noinline)) void fn_0071fe73(X86 *RECOMP_CTX c) {
    {   /* 0071fe73 OR EAX,0x8 */
        uint32_t r_ = (c->r[0] | 0x8u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71fe76u; recomp_jump(c, 0x71fe7bu); return;  /* 0071fe76 JMP 0x71fe7b */
}
__attribute__((noinline)) void fn_0071fe78(X86 *RECOMP_CTX c) {
    {   /* 0071fe78 AND EAX,0xfffffff7 */
        uint32_t r_ = (c->r[0] & 0xfffffff7u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x71fe78u; recomp_jump(c, 0x71fe7bu); return;
}
__attribute__((noinline)) void fn_0071fe7b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 0071fe7b MOV ECX,dword ptr FS:[0x2c] */
    wr32((c->r[6] + 0x1f4u), (uint32_t)(c->r[0]));  /* 0071fe82 MOV dword ptr [ESI + 0x1f4],EAX */
    c->r[0] = rd32(0xb54440u);  /* 0071fe88 MOV EAX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0071fe8d MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 0071fe90 MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 0071fe96 CMP EDX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x71fe9cu; recomp_jump(c, 0x71fed0u); return; }  /* 0071fe9c JAE 0x71fed0 */
    c->eip = 0x71fe9cu; recomp_jump(c, 0x71fe9eu); return;
}
__attribute__((noinline)) void fn_0071fe9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb54440u);  /* 0071fe9e MOV EAX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0071fea3 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 0071fea6 MOV ECX,dword ptr [EAX + 0x1a4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0071feac MOV dword ptr [ESP + 0x38],EAX */
    wr32(c->r[1], (uint32_t)(0xa3d1f4u));  /* 0071feb0 MOV dword ptr [ECX],0xa3d1f4 */
    reob_stop(c,6u,0x71feb6u); return;  /* 0071feb6 RDTSC */
    c->eip = 0x71feb6u; recomp_jump(c, 0x71feb8u); return;
}
__attribute__((noinline)) void fn_0071feb8(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0071feb8 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0071febc MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0071fec0 MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0071fec4 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 0071fec7 ADD ECX,0xc */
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
    wr32((c->r[0] + 0x1a4u), (uint32_t)(c->r[1]));  /* 0071feca MOV dword ptr [EAX + 0x1a4],ECX */
    c->eip = 0x71fecau; recomp_jump(c, 0x71fed0u); return;
}
__attribute__((noinline)) void fn_0071fed0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0071fed0 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0071fed2 MOV ECX,ESI */
    {   /* 0071fed4 CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x71fed7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x71fed4u; recomp_jump(c, 0x71fed7u); return;
}
__attribute__((noinline)) void fn_0071fed7(X86 *RECOMP_CTX c) {
    {   /* 0071fed7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71fed9u; recomp_jump(c, 0x71ff5fu); return; }  /* 0071fed9 JNE 0x71ff5f */
    c->eip = 0x71fed9u; recomp_jump(c, 0x71fedfu); return;
}
__attribute__((noinline)) void fn_0071fedf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1bu))) & 0xffu);  /* 0071fedf MOV AL,byte ptr [ESP + 0x1b] */
    {   /* 0071fee3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71fee5u; recomp_jump(c, 0x720d81u); return; }  /* 0071fee5 JNE 0x720d81 */
    c->eip = 0x71fee5u; recomp_jump(c, 0x71feebu); return;
}
__attribute__((noinline)) void fn_0071feeb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0071feeb MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0071feee MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0071fef1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x124u);  /* 0071fef2 LEA ECX,dword ptr [ESP + 0x124] */
    {   /* 0071fef9 CALL 0x716c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x71fefeu);
        recomp_call(c, 0x716c30u);
    }
    c->eip = 0x71fef9u; recomp_jump(c, 0x71fefeu); return;
}
__attribute__((noinline)) void fn_0071fefe(X86 *RECOMP_CTX c) {
    {   /* 0071fefe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0071feff LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0071ff03 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x128u);  /* 0071ff04 LEA ECX,dword ptr [ESP + 0x128] */
    {   /* 0071ff0b CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ff10u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x71ff0bu; recomp_jump(c, 0x71ff10u); return;
}
__attribute__((noinline)) void fn_0071ff10(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0071ff10 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[3];  /* 0071ff12 MOV ECX,EBX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0071ff14 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0071ff16 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0071ff19 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0071ff1c MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0071ff1f MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = (c->r[4] + 0x20u);  /* 0071ff22 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0071ff26 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071ff27 MOV ECX,ESI */
    {   /* 0071ff29 CALL 0x5d1cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ff2eu);
        recomp_call(c, 0x5d1cb0u);
    }
    c->eip = 0x71ff29u; recomp_jump(c, 0x71ff2eu); return;
}
__attribute__((noinline)) void fn_0071ff2e(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[3]);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0071ff34 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0071ff38 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071ff39 MOV ECX,ESI */
    {   /* 0071ff3b FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[3] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0071ff46 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[3] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0071ff51 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0071ff55 CALL 0x44cd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ff5au);
        recomp_call(c, 0x44cd30u);
    }
    c->eip = 0x71ff55u; recomp_jump(c, 0x71ff5au); return;
}
__attribute__((noinline)) void fn_0071ff5a(X86 *RECOMP_CTX c) {
    c->eip = 0x71ff5au; recomp_jump(c, 0x720d81u); return;  /* 0071ff5a JMP 0x720d81 */
}
__attribute__((noinline)) void fn_0071ff5f(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(c->r[7]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa3d1f0u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071ff67 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ff6cu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x71ff67u; recomp_jump(c, 0x71ff6cu); return;
}
__attribute__((noinline)) void fn_0071ff6c(X86 *RECOMP_CTX c) {
    c->r[1] = 0x1u;  /* 0071ff6c MOV ECX,0x1 */
    {   /* 0071ff71 SUB ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1bu))) & 0xffu);  /* 0071ff73 MOV AL,byte ptr [ESP + 0x1b] */
    {   /* 0071ff77 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 0071ff79 MOV dword ptr [ESP + 0x34],ECX */
    if (!c->eflags_zf) { c->eip = 0x71ff7du; recomp_jump(c, 0x71ffbfu); return; }  /* 0071ff7d JNE 0x71ffbf */
    c->eip = 0x71ff7du; recomp_jump(c, 0x71ff7fu); return;
}
__attribute__((noinline)) void fn_0071ff7f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0071ff7f MOV EAX,ECX */
    {   /* 0071ff81 CMP EAX,0x1 */
        uint32_t a_ = c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x71ff84u; recomp_jump(c, 0x71ffbfu); return; }  /* 0071ff84 JLE 0x71ffbf */
    c->eip = 0x71ff84u; recomp_jump(c, 0x71ff86u); return;
}
__attribute__((noinline)) void fn_0071ff86(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x1au))) & 0xffu);  /* 0071ff86 MOV CL,byte ptr [ESP + 0x1a] */
    {   /* 0071ff8a TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x71ff8cu; recomp_jump(c, 0x71ffbfu); return; }  /* 0071ff8c JNE 0x71ffbf */
    c->eip = 0x71ff8cu; recomp_jump(c, 0x71ff8eu); return;
}
__attribute__((noinline)) void fn_0071ff8e(X86 *RECOMP_CTX c) {
    {   /* 0071ff8e CMP EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x71ff91u; recomp_jump(c, 0x71ff9bu); return; }  /* 0071ff91 JLE 0x71ff9b */
    c->eip = 0x71ff91u; recomp_jump(c, 0x71ff93u); return;
}
__attribute__((noinline)) void fn_0071ff93(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x2u));  /* 0071ff93 MOV dword ptr [ESP + 0x34],0x2 */
    c->eip = 0x71ff93u; recomp_jump(c, 0x71ff9bu); return;
}
__attribute__((noinline)) void fn_0071ff9b(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x34u)));  /* 0071ff9b FILD dword ptr [ESP + 0x34] */
    c->r[1] = c->r[3];  /* 0071ff9f MOV ECX,EBX */
    {   /* 0071ffa1 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 0071ffa7 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0071ffab MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 0071ffaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0071ffb0 CALL 0x686680 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ffb5u);
        recomp_call(c, 0x686680u);
    }
    c->eip = 0x71ffb0u; recomp_jump(c, 0x71ffb5u); return;
}
__attribute__((noinline)) void fn_0071ffb5(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[7]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0071ffbb FSTP float ptr [EDI] */
        wrf32(c->r[7], reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x71ffbdu; recomp_jump(c, 0x71ffc7u); return;  /* 0071ffbd JMP 0x71ffc7 */
}
__attribute__((noinline)) void fn_0071ffbf(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x1u));  /* 0071ffbf MOV dword ptr [ESP + 0x34],0x1 */
    c->eip = 0x71ffbfu; recomp_jump(c, 0x71ffc7u); return;
}
__attribute__((noinline)) void fn_0071ffc7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x48u));  /* 0071ffc7 MOV ECX,dword ptr [ESP + 0x48] */
    {   /* 0071ffcb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0071ffcc MOV ECX,ESI */
    {   /* 0071ffce CALL 0x71ebf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x71ffd3u);
        recomp_call(c, 0x71ebf0u);
    }
    c->eip = 0x71ffceu; recomp_jump(c, 0x71ffd3u); return;
}
__attribute__((noinline)) void fn_0071ffd3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x214u), (uint32_t)(0x1fu));  /* 0071ffd3 MOV dword ptr [ESI + 0x214],0x1f */
    wr32((c->r[6] + 0x218u), (uint32_t)(0x0u));  /* 0071ffdd MOV dword ptr [ESI + 0x218],0x0 */
    {   /* 0071ffe7 TEST byte ptr [ESI + 0x1f4],0x1 */
        uint32_t r_ = (rd8((c->r[6] + 0x1f4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[6] + 0x364u));  /* 0071ffee MOV EDX,dword ptr [ESI + 0x364] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 0071fff4 MOV dword ptr [ESP + 0x38],EDX */
    if (c->eflags_zf) { c->eip = 0x71fff8u; recomp_jump(c, 0x72000bu); return; }  /* 0071fff8 JE 0x72000b */
    c->eip = 0x71fff8u; recomp_jump(c, 0x71fffau); return;
}
__attribute__((noinline)) void fn_0071fffa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0071fffa MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0071fffc MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 0071ffff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00720000 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00720001 MOV ECX,ESI */
    {   /* 00720003 CALL 0x71a820 */
        c->r[4] -= 4; wr32(c->r[4], 0x720008u);
        recomp_call(c, 0x71a820u);
    }
    c->eip = 0x720003u; recomp_jump(c, 0x720008u); return;
}
bool unit_0071fdcc(X86* c, uint32_t va) {
    switch (va) {
    case 0x71fdcc: fn_0071fdcc(c); return true;
    case 0x71fdd3: fn_0071fdd3(c); return true;
    case 0x71fdda: fn_0071fdda(c); return true;
    case 0x71fde7: fn_0071fde7(c); return true;
    case 0x71fdec: fn_0071fdec(c); return true;
    case 0x71fdf4: fn_0071fdf4(c); return true;
    case 0x71fe00: fn_0071fe00(c); return true;
    case 0x71fe10: fn_0071fe10(c); return true;
    case 0x71fe1c: fn_0071fe1c(c); return true;
    case 0x71fe73: fn_0071fe73(c); return true;
    case 0x71fe78: fn_0071fe78(c); return true;
    case 0x71fe7b: fn_0071fe7b(c); return true;
    case 0x71fe9e: fn_0071fe9e(c); return true;
    case 0x71feb8: fn_0071feb8(c); return true;
    case 0x71fed0: fn_0071fed0(c); return true;
    case 0x71fed7: fn_0071fed7(c); return true;
    case 0x71fedf: fn_0071fedf(c); return true;
    case 0x71feeb: fn_0071feeb(c); return true;
    case 0x71fefe: fn_0071fefe(c); return true;
    case 0x71ff10: fn_0071ff10(c); return true;
    case 0x71ff2e: fn_0071ff2e(c); return true;
    case 0x71ff5a: fn_0071ff5a(c); return true;
    case 0x71ff5f: fn_0071ff5f(c); return true;
    case 0x71ff6c: fn_0071ff6c(c); return true;
    case 0x71ff7f: fn_0071ff7f(c); return true;
    case 0x71ff86: fn_0071ff86(c); return true;
    case 0x71ff8e: fn_0071ff8e(c); return true;
    case 0x71ff93: fn_0071ff93(c); return true;
    case 0x71ff9b: fn_0071ff9b(c); return true;
    case 0x71ffb5: fn_0071ffb5(c); return true;
    case 0x71ffbf: fn_0071ffbf(c); return true;
    case 0x71ffc7: fn_0071ffc7(c); return true;
    case 0x71ffd3: fn_0071ffd3(c); return true;
    case 0x71fffa: fn_0071fffa(c); return true;
    default: return false;
    }
}
