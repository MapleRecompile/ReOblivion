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
__attribute__((noinline)) void fn_007ecd65(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ecd65 MOV ECX,dword ptr [EBP + 0x14] */
    fpush_st(c, 0);  /* 007ecd68 FLD ST0 */
    c->r[0] = rd32(c->r[1]);  /* 007ecd6a MOV EAX,dword ptr [ECX] */
    fset(c, 0, -(ST(c, 0)));  /* 007ecd6c FCHS */
    {   /* 007ecd6e FSUB float ptr [EDI + 0xc] */
        double v_ = (double)rdf32((c->r[7] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = (c->r[4] + 0x40u);  /* 007ecd71 LEA EDX,dword ptr [ESP + 0x40] */
    {   /* 007ecd75 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ecd76 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ecd7a MOVSS XMM1,dword ptr [ESP + 0x20] */
        xmm_set_f32(c, 1, rdf32((c->r[4] + 0x20u)));
        c->xmm[1][1] = 0u;
        c->xmm[1][2] = 0u;
        c->xmm[1][3] = 0u;
    }
    {   /* 007ecd80 MOVAPS XMM2,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ecd83 SHUFPS XMM2,XMM1,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007ecd87 MULPS XMM2,XMM0 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007ecd8a MOVAPS XMM0,xmmword ptr [EBX] */
        uint32_t s0_ = rd32(c->r[3] + 0u);
        uint32_t s1_ = rd32(c->r[3] + 4u);
        uint32_t s2_ = rd32(c->r[3] + 8u);
        uint32_t s3_ = rd32(c->r[3] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ecd8d FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ecd91 ADDPS XMM0,XMM2 */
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
    {   /* 007ecd94 MOVAPS xmmword ptr [ESP + 0x44],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x44u) + 0u, s0_);
        wr32((c->r[4] + 0x44u) + 4u, s1_);
        wr32((c->r[4] + 0x44u) + 8u, s2_);
        wr32((c->r[4] + 0x44u) + 12u, s3_);
    }
    {   /* 007ecd99 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ecd9cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ecd99u; recomp_jump(c, 0x7ecd9cu); return;
}
__attribute__((noinline)) void fn_007ecd9c(X86 *RECOMP_CTX c) {
    c->eip = 0x7ecd9cu; recomp_jump(c, 0x7ecda0u); return;  /* 007ecd9c JMP 0x7ecda0 */
}
__attribute__((noinline)) void fn_007ecd9e(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007ecd9e FSTP ST0 */
    c->eip = 0x7ecd9eu; recomp_jump(c, 0x7ecda0u); return;
}
__attribute__((noinline)) void fn_007ecda0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ecda0 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ecda7 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ecdad MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ecdb0 MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ecdb6 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ecdbcu; recomp_jump(c, 0x7ecde2u); return; }  /* 007ecdbc JAE 0x7ecde2 */
    c->eip = 0x7ecdbcu; recomp_jump(c, 0x7ecdbeu); return;
}
__attribute__((noinline)) void fn_007ecdbe(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ecdbe MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ecdc0 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ecdc6 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ecdccu); return;  /* 007ecdcc RDTSC */
    c->eip = 0x7ecdccu; recomp_jump(c, 0x7ecdceu); return;
}
__attribute__((noinline)) void fn_007ecdce(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007ecdce MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ecdd2 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ecdd6 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ecdd9 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ecddc MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ecddcu; recomp_jump(c, 0x7ecde2u); return;
}
__attribute__((noinline)) void fn_007ecde2(X86 *RECOMP_CTX c) {
    {   /* 007ecde2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ecde3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ecde4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ecde5 MOV ESP,EBP */
    {   /* 007ecde7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ecde8 RET 0x10 */
}
__attribute__((noinline)) void fn_007ecdf0(X86 *RECOMP_CTX c) {
    {   /* 007ecdf0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ecdf1 MOV EBP,ESP */
    {   /* 007ecdf3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ecdf6 SUB ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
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
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ecdf9 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ece00 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ece06 MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 007ece09 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ece0a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ece0b MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ece11 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ece12 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ece18u; recomp_jump(c, 0x7ece3eu); return; }  /* 007ece18 JAE 0x7ece3e */
    c->eip = 0x7ece18u; recomp_jump(c, 0x7ece1au); return;
}
__attribute__((noinline)) void fn_007ece1a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ece1a MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ece1c MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4d90cu));  /* 007ece22 MOV dword ptr [ECX],0xa4d90c */
    reob_stop(c,6u,0x7ece28u); return;  /* 007ece28 RDTSC */
    c->eip = 0x7ece28u; recomp_jump(c, 0x7ece2au); return;
}
__attribute__((noinline)) void fn_007ece2a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007ece2a MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ece2e MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ece32 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ece35 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ece38 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ece38u; recomp_jump(c, 0x7ece3eu); return;
}
__attribute__((noinline)) void fn_007ece3e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 007ece3e MOV EDI,dword ptr [EBP + 0x8] */
    c->r[3] = rd32((c->r[7] + 0x8u));  /* 007ece41 MOV EBX,dword ptr [EDI + 0x8] */
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 007ece44 MOV ESI,dword ptr [EBP + 0xc] */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007ece47 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 007ece4a ADD EBX,0x30 */
        uint32_t a_ = c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ece4d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ece4e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 007ece4f LEA ECX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[7]));  /* 007ece53 MOV dword ptr [ESP + 0x68],EDI */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[6]));  /* 007ece57 MOV dword ptr [ESP + 0x6c],ESI */
    {   /* 007ece5b CALL 0x718d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ece60u);
        recomp_call(c, 0x718d70u);
    }
    c->eip = 0x7ece5bu; recomp_jump(c, 0x7ece60u); return;
}
__attribute__((noinline)) void fn_007ece60(X86 *RECOMP_CTX c) {
    {   /* 007ece60 MOVAPS XMM1,xmmword ptr [0x9f2e80] */
        uint32_t s0_ = rd32(0x9f2e80u + 0u);
        uint32_t s1_ = rd32(0x9f2e80u + 4u);
        uint32_t s2_ = rd32(0x9f2e80u + 8u);
        uint32_t s3_ = rd32(0x9f2e80u + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ece67 MOVAPS XMM3,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[1] = rd32(c->r[6]);  /* 007ece6c MOV ECX,dword ptr [ESI] */
    c->r[7] = rd32(c->r[7]);  /* 007ece6e MOV EDI,dword ptr [EDI] */
    {   /* 007ece70 MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ece73 ANDPS XMM0,XMM1 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = d0_ & s0_;
        c->xmm[0][1] = d1_ & s1_;
        c->xmm[0][2] = d2_ & s2_;
        c->xmm[0][3] = d3_ & s3_;
    }
    {   /* 007ece76 MOVAPS XMM1,xmmword ptr [ECX + 0x10] */
        uint32_t s0_ = rd32((c->r[1] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ece7a MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ece7d MINPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_float_bits(a0_ < b0_ ? a0_ : b0_);
        c->xmm[2][1] = sse_float_bits(a1_ < b1_ ? a1_ : b1_);
        c->xmm[2][2] = sse_float_bits(a2_ < b2_ ? a2_ : b2_);
        c->xmm[2][3] = sse_float_bits(a3_ < b3_ ? a3_ : b3_);
    }
    {   /* 007ece80 SUBPS XMM2,XMM0 */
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
    c->r[2] = ((c->xmm[2][0] >> 31) << 0) | ((c->xmm[2][1] >> 31) << 1) | ((c->xmm[2][2] >> 31) << 2) | ((c->xmm[2][3] >> 31) << 3);  /* 007ece83 MOVMSKPS EDX,XMM2 */
    {   /* 007ece86 TEST DL,0x7 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x7u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ece89 MOVAPS xmmword ptr [ESP + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    if (c->eflags_zf) { c->eip = 0x7ece8eu; recomp_jump(c, 0x7ecf83u); return; }  /* 007ece8e JE 0x7ecf83 */
    c->eip = 0x7ece8eu; recomp_jump(c, 0x7ece94u); return;
}
__attribute__((noinline)) void fn_007ece94(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 007ece94 FLD float ptr [ECX + 0xc] */
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 007ece97 MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 007ece9a FADD float ptr [EDI + 0xc] */
        double v_ = (double)rdf32((c->r[7] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007ece9d MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ecea0 MULPS XMM0,XMM2 */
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
    {   /* 007ecea3 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ecea6 SHUFPS XMM1,XMM0,0x55 */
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
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 007eceaa ADDSS XMM1,XMM0 */
    {   /* 007eceae MOVAPS XMM4,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 007eceb1 SHUFPS XMM4,XMM0,0xaa */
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
    {   /* 007eceb5 MOVAPS XMM0,XMM4 */
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 1));  /* 007eceb8 ADDSS XMM0,XMM1 */
    {   /* 007ecebc MOVAPS xmmword ptr [ESP + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 007ecec1 RSQRTSS XMM1,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[1][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0x20u), xmm_f32(c, 1));  /* 007ecec5 MOVSS dword ptr [ESP + 0x20],XMM1 */
    {   /* 007ececb MOVAPS XMM1,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007eced0 MOVAPS XMM4,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    xmm_set_f32(c, 4, xmm_f32(c, 4) * xmm_f32(c, 1));  /* 007eced3 MULSS XMM4,XMM1 */
    xmm_set_f32(c, 4, xmm_f32(c, 4) * xmm_f32(c, 1));  /* 007eced7 MULSS XMM4,XMM1 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x40400000u));  /* 007ecedb MOV dword ptr [ESP + 0x1c],0x40400000 */
    {   /* 007ecee3 MOVSS XMM5,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 5, rdf32((c->r[4] + 0x1cu)));
        c->xmm[5][1] = 0u;
        c->xmm[5][2] = 0u;
        c->xmm[5][3] = 0u;
    }
    xmm_set_f32(c, 5, xmm_f32(c, 5) - xmm_f32(c, 4));  /* 007ecee9 SUBSS XMM5,XMM4 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3f000000u));  /* 007eceed MOV dword ptr [ESP + 0x1c],0x3f000000 */
    {   /* 007ecef5 MOVSS XMM4,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 4, rdf32((c->r[4] + 0x1cu)));
        c->xmm[4][1] = 0u;
        c->xmm[4][2] = 0u;
        c->xmm[4][3] = 0u;
    }
    xmm_set_f32(c, 4, xmm_f32(c, 4) * xmm_f32(c, 1));  /* 007ecefb MULSS XMM4,XMM1 */
    {   /* 007eceff MOVAPS XMM1,XMM4 */
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) * xmm_f32(c, 5));  /* 007ecf02 MULSS XMM1,XMM5 */
    c->r[0] = (c->r[4] + 0x1cu);  /* 007ecf06 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 007ecf0a SHUFPS XMM1,XMM1,0x0 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[1][0] = d0_;
        c->xmm[1][1] = d0_;
        c->xmm[1][2] = s0_;
        c->xmm[1][3] = s0_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 007ecf0e MULSS XMM0,XMM1 */
    wrf32(c->r[0], xmm_f32(c, 0));  /* 007ecf12 MOVSS dword ptr [EAX],XMM0 */
    {   /* 007ecf16 FSUBR float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush_st(c, 0);  /* 007ecf1a FLD ST0 */
    {   /* 007ecf1c FCOMP float ptr [ECX + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[1] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ecf1f FNSTSW AX */
    {   /* 007ecf21 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ecf24u; recomp_jump(c, 0x7ed07eu); return; }  /* 007ecf24 JE 0x7ed07e */
    c->eip = 0x7ecf24u; recomp_jump(c, 0x7ecf2au); return;
}
__attribute__((noinline)) void fn_007ecf2a(X86 *RECOMP_CTX c) {
    {   /* 007ecf2a MOVAPS XMM0,xmmword ptr [0xa3cf00] */
        uint32_t s0_ = rd32(0xa3cf00u + 0u);
        uint32_t s1_ = rd32(0xa3cf00u + 4u);
        uint32_t s2_ = rd32(0xa3cf00u + 8u);
        uint32_t s3_ = rd32(0xa3cf00u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 007ecf31 MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 007ecf34 MOVAPS XMM4,xmmword ptr [0xa3cf00] */
        uint32_t s0_ = rd32(0xa3cf00u + 0u);
        uint32_t s1_ = rd32(0xa3cf00u + 4u);
        uint32_t s2_ = rd32(0xa3cf00u + 8u);
        uint32_t s3_ = rd32(0xa3cf00u + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 007ecf3b ANDPS XMM3,XMM0 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = d0_ & s0_;
        c->xmm[3][1] = d1_ & s1_;
        c->xmm[3][2] = d2_ & s2_;
        c->xmm[3][3] = d3_ & s3_;
    }
    {   /* 007ecf3e MULPS XMM1,XMM2 */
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
    {   /* 007ecf41 MOVAPS XMM2,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ecf45 XORPS XMM1,XMM3 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[1][0] = d0_ ^ s0_;
        c->xmm[1][1] = d1_ ^ s1_;
        c->xmm[1][2] = d2_ ^ s2_;
        c->xmm[1][3] = d3_ ^ s3_;
    }
    {   /* 007ecf48 MOVAPS XMM3,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ecf4c MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ecf4f XORPS XMM0,XMM4 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[0][0] = d0_ ^ s0_;
        c->xmm[0][1] = d1_ ^ s1_;
        c->xmm[0][2] = d2_ ^ s2_;
        c->xmm[0][3] = d3_ ^ s3_;
    }
    {   /* 007ecf52 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ecf55 SHUFPS XMM1,XMM0,0xaa */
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
    {   /* 007ecf59 MULPS XMM2,XMM1 */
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
    {   /* 007ecf5c MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ecf5f SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 007ecf63 MULPS XMM3,XMM1 */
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
    {   /* 007ecf66 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ecf69 SHUFPS XMM1,XMM0,0x0 */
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
    {   /* 007ecf6d MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ecf70 MULPS XMM0,XMM1 */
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
    {   /* 007ecf73 ADDPS XMM0,XMM3 */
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
    {   /* 007ecf76 ADDPS XMM0,XMM2 */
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
    {   /* 007ecf79 MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    c->eip = 0x7ecf7eu; recomp_jump(c, 0x7ed045u); return;  /* 007ecf7e JMP 0x7ed045 */
}
__attribute__((noinline)) void fn_007ecf83(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 007ecf83 FLD float ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 007ecf87 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 007ecf8a FSUB float ptr [ECX + 0x10] */
        double v_ = (double)rdf32((c->r[1] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007ecf8d FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 007ecf91 FLD float ptr [ESP + 0x24] */
    {   /* 007ecf95 FSUB float ptr [ECX + 0x14] */
        double v_ = (double)rdf32((c->r[1] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007ecf98 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 007ecf9c FLD float ptr [ESP + 0x28] */
    {   /* 007ecfa0 FSUB float ptr [ECX + 0x18] */
        double v_ = (double)rdf32((c->r[1] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ecfa3 FLD float ptr [ESP + 0x18] */
    {   /* 007ecfa7 FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ecfab FNSTSW AX */
    {   /* 007ecfad TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ecfb0u; recomp_jump(c, 0x7ecfd9u); return; }  /* 007ecfb0 JNE 0x7ecfd9 */
    c->eip = 0x7ecfb0u; recomp_jump(c, 0x7ecfb2u); return;
}
__attribute__((noinline)) void fn_007ecfb2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ecfb2 FLD float ptr [ESP + 0x18] */
    {   /* 007ecfb6 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ecfb8 FNSTSW AX */
    {   /* 007ecfba TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ecfbdu; recomp_jump(c, 0x7ed004u); return; }  /* 007ecfbd JNE 0x7ed004 */
    c->eip = 0x7ecfbdu; recomp_jump(c, 0x7ecfbfu); return;
}
__attribute__((noinline)) void fn_007ecfbf(X86 *RECOMP_CTX c) {
    {   /* 007ecfbf MOVAPS XMM0,xmmword ptr [EDX] */
        uint32_t s0_ = rd32(c->r[2] + 0u);
        uint32_t s1_ = rd32(c->r[2] + 4u);
        uint32_t s2_ = rd32(c->r[2] + 8u);
        uint32_t s3_ = rd32(c->r[2] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fdrop(c);  /* 007ecfc2 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 007ecfc4 FLD float ptr [ESP + 0x5c] */
    {   /* 007ecfc8 MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    {   /* 007ecfcd FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ecfd1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ecfd3 FLD float ptr [ESP + 0x18] */
    c->eip = 0x7ecfd7u; recomp_jump(c, 0x7ed01au); return;  /* 007ecfd7 JMP 0x7ed01a */
}
__attribute__((noinline)) void fn_007ecfd9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 007ecfd9 FLD float ptr [ESP + 0x1c] */
    {   /* 007ecfdd FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ecfdf FNSTSW AX */
    {   /* 007ecfe1 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ecfe4u; recomp_jump(c, 0x7ed004u); return; }  /* 007ecfe4 JNE 0x7ed004 */
    c->eip = 0x7ecfe4u; recomp_jump(c, 0x7ecfe6u); return;
}
__attribute__((noinline)) void fn_007ecfe6(X86 *RECOMP_CTX c) {
    {   /* 007ecfe6 MOVAPS XMM0,xmmword ptr [EDX + 0x10] */
        uint32_t s0_ = rd32((c->r[2] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[2] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[2] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[2] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fdrop(c);  /* 007ecfea FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 007ecfec FLD float ptr [ESP + 0x5c] */
    {   /* 007ecff0 MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    {   /* 007ecff5 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = 0x1u;  /* 007ecff9 MOV EAX,0x1 */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 007ecffe FLD float ptr [ESP + 0x1c] */
    c->eip = 0x7ed002u; recomp_jump(c, 0x7ed01au); return;  /* 007ed002 JMP 0x7ed01a */
}
__attribute__((noinline)) void fn_007ed004(X86 *RECOMP_CTX c) {
    {   /* 007ed004 MOVAPS XMM0,xmmword ptr [EDX + 0x20] */
        uint32_t s0_ = rd32((c->r[2] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[2] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[2] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[2] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 007ed008 FLD float ptr [ESP + 0x5c] */
    {   /* 007ed00c MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    {   /* 007ed011 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = 0x2u;  /* 007ed015 MOV EAX,0x2 */
    c->eip = 0x7ed015u; recomp_jump(c, 0x7ed01au); return;
}
__attribute__((noinline)) void fn_007ed01a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + c->r[0] * 4u + 0x30u)));  /* 007ed01a FLD float ptr [ESP + EAX*0x4 + 0x30] */
    {   /* 007ed01e MOVAPS XMM0,xmmword ptr [ESP + 0x50] */
        uint32_t s0_ = rd32((c->r[4] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x50u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed023 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ed029 FNSTSW AX */
    {   /* 007ed02b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7ed02eu; recomp_jump(c, 0x7ed03fu); return; }  /* 007ed02e JP 0x7ed03f */
    c->eip = 0x7ed02eu; recomp_jump(c, 0x7ed030u); return;
}
__attribute__((noinline)) void fn_007ed030(X86 *RECOMP_CTX c) {
    {   /* 007ed030 MOVAPS XMM1,xmmword ptr [0xa3cf00] */
        uint32_t s0_ = rd32(0xa3cf00u + 0u);
        uint32_t s1_ = rd32(0xa3cf00u + 4u);
        uint32_t s2_ = rd32(0xa3cf00u + 8u);
        uint32_t s3_ = rd32(0xa3cf00u + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed037 XORPS XMM0,XMM1 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = d0_ ^ s0_;
        c->xmm[0][1] = d1_ ^ s1_;
        c->xmm[0][2] = d2_ ^ s2_;
        c->xmm[0][3] = d3_ ^ s3_;
    }
    {   /* 007ed03a MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    c->eip = 0x7ed03au; recomp_jump(c, 0x7ed03fu); return;
}
__attribute__((noinline)) void fn_007ed03f(X86 *RECOMP_CTX c) {
    {   /* 007ed03f FSUB float ptr [ECX + 0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007ed042 FSUB float ptr [EDI + 0xc] */
        double v_ = (double)rdf32((c->r[7] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->eip = 0x7ed042u; recomp_jump(c, 0x7ed045u); return;
}
__attribute__((noinline)) void fn_007ed045(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ed045 MOV ECX,dword ptr [EBP + 0x14] */
    fpush_st(c, 0);  /* 007ed048 FLD ST0 */
    c->r[0] = rd32(c->r[1]);  /* 007ed04a MOV EAX,dword ptr [ECX] */
    fset(c, 0, -(ST(c, 0)));  /* 007ed04c FCHS */
    {   /* 007ed04e FSUB float ptr [EDI + 0xc] */
        double v_ = (double)rdf32((c->r[7] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = (c->r[4] + 0x40u);  /* 007ed051 LEA EDX,dword ptr [ESP + 0x40] */
    {   /* 007ed055 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed056 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ed05a MOVSS XMM1,dword ptr [ESP + 0x20] */
        xmm_set_f32(c, 1, rdf32((c->r[4] + 0x20u)));
        c->xmm[1][1] = 0u;
        c->xmm[1][2] = 0u;
        c->xmm[1][3] = 0u;
    }
    {   /* 007ed060 MOVAPS XMM2,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ed063 SHUFPS XMM2,XMM1,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007ed067 MULPS XMM2,XMM0 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007ed06a MOVAPS XMM0,xmmword ptr [EBX] */
        uint32_t s0_ = rd32(c->r[3] + 0u);
        uint32_t s1_ = rd32(c->r[3] + 4u);
        uint32_t s2_ = rd32(c->r[3] + 8u);
        uint32_t s3_ = rd32(c->r[3] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed06d FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ed071 ADDPS XMM0,XMM2 */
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
    {   /* 007ed074 MOVAPS xmmword ptr [ESP + 0x44],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x44u) + 0u, s0_);
        wr32((c->r[4] + 0x44u) + 4u, s1_);
        wr32((c->r[4] + 0x44u) + 8u, s2_);
        wr32((c->r[4] + 0x44u) + 12u, s3_);
    }
    {   /* 007ed079 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ed07cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ed079u; recomp_jump(c, 0x7ed07cu); return;
}
__attribute__((noinline)) void fn_007ed07c(X86 *RECOMP_CTX c) {
    c->eip = 0x7ed07cu; recomp_jump(c, 0x7ed080u); return;  /* 007ed07c JMP 0x7ed080 */
}
__attribute__((noinline)) void fn_007ed07e(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007ed07e FSTP ST0 */
    c->eip = 0x7ed07eu; recomp_jump(c, 0x7ed080u); return;
}
__attribute__((noinline)) void fn_007ed080(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ed080 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ed087 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ed08d MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ed090 MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ed096 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ed09cu; recomp_jump(c, 0x7ed0c2u); return; }  /* 007ed09c JAE 0x7ed0c2 */
    c->eip = 0x7ed09cu; recomp_jump(c, 0x7ed09eu); return;
}
__attribute__((noinline)) void fn_007ed09e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ed09e MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ed0a0 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ed0a6 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ed0acu); return;  /* 007ed0ac RDTSC */
    c->eip = 0x7ed0acu; recomp_jump(c, 0x7ed0aeu); return;
}
__attribute__((noinline)) void fn_007ed0ae(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007ed0ae MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ed0b2 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ed0b6 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ed0b9 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ed0bc MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ed0bcu; recomp_jump(c, 0x7ed0c2u); return;
}
__attribute__((noinline)) void fn_007ed0c2(X86 *RECOMP_CTX c) {
    {   /* 007ed0c2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ed0c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ed0c4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ed0c5 MOV ESP,EBP */
    {   /* 007ed0c7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ed0c8 RET */
}
__attribute__((noinline)) void fn_007ed0d0(X86 *RECOMP_CTX c) {
    {   /* 007ed0d0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ed0d1 MOV EBP,ESP */
    {   /* 007ed0d3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ed0d6 SUB ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ed0d9 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ed0e0 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ed0e6 MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 007ed0e9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed0ea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ed0eb MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ed0f1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed0f2 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ed0f8u; recomp_jump(c, 0x7ed11eu); return; }  /* 007ed0f8 JAE 0x7ed11e */
    c->eip = 0x7ed0f8u; recomp_jump(c, 0x7ed0fau); return;
}
__attribute__((noinline)) void fn_007ed0fa(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ed0fa MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ed0fc MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4d90cu));  /* 007ed102 MOV dword ptr [ECX],0xa4d90c */
    reob_stop(c,6u,0x7ed108u); return;  /* 007ed108 RDTSC */
    c->eip = 0x7ed108u; recomp_jump(c, 0x7ed10au); return;
}
__attribute__((noinline)) void fn_007ed10a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007ed10a MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007ed10e MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ed112 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ed115 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ed118 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ed118u; recomp_jump(c, 0x7ed11eu); return;
}
__attribute__((noinline)) void fn_007ed11e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ed11e MOV EAX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 007ed121 MOV ESI,dword ptr [EAX + 0x8] */
    c->r[1] = rd32(c->r[0]);  /* 007ed124 MOV ECX,dword ptr [EAX] */
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 007ed126 MOV EDI,dword ptr [EBP + 0xc] */
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 007ed129 MOV EDX,dword ptr [EDI + 0x8] */
    c->r[3] = rd32(c->r[7]);  /* 007ed12c MOV EBX,dword ptr [EDI] */
    {   /* 007ed12e ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 007ed131 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 007ed132 MOV dword ptr [ESP + 0x1c],ECX */
    {   /* 007ed136 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 007ed137 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 007ed13b CALL 0x718d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed140u);
        recomp_call(c, 0x718d70u);
    }
    c->eip = 0x7ed13bu; recomp_jump(c, 0x7ed140u); return;
}
__attribute__((noinline)) void fn_007ed140(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0xcu)));  /* 007ed140 FLD float ptr [EBX + 0xc] */
    {   /* 007ed143 MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed148 MOVAPS XMM1,xmmword ptr [0xa3cf00] */
        uint32_t s0_ = rd32(0xa3cf00u + 0u);
        uint32_t s1_ = rd32(0xa3cf00u + 4u);
        uint32_t s2_ = rd32(0xa3cf00u + 8u);
        uint32_t s3_ = rd32(0xa3cf00u + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed14f MOVAPS XMM3,xmmword ptr [0x9f2e80] */
        uint32_t s0_ = rd32(0x9f2e80u + 0u);
        uint32_t s1_ = rd32(0x9f2e80u + 4u);
        uint32_t s2_ = rd32(0x9f2e80u + 8u);
        uint32_t s3_ = rd32(0x9f2e80u + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 007ed156 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 007ed159 MOVAPS XMM4,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007ed15d MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 007ed161 FADD float ptr [ECX + 0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007ed164 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ed167 ANDPS XMM2,XMM1 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = d0_ & s0_;
        c->xmm[2][1] = d1_ & s1_;
        c->xmm[2][2] = d2_ & s2_;
        c->xmm[2][3] = d3_ & s3_;
    }
    {   /* 007ed16a MOVAPS XMM1,xmmword ptr [EBX + 0x10] */
        uint32_t s0_ = rd32((c->r[3] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[3] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[3] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[3] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed16e ANDPS XMM0,XMM3 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = d0_ & s0_;
        c->xmm[0][1] = d1_ & s1_;
        c->xmm[0][2] = d2_ & s2_;
        c->xmm[0][3] = d3_ & s3_;
    }
    fpush_st(c, 0);  /* 007ed171 FLD ST0 */
    {   /* 007ed173 MINPS XMM0,XMM1 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[0][0] = sse_float_bits(a0_ < b0_ ? a0_ : b0_);
        c->xmm[0][1] = sse_float_bits(a1_ < b1_ ? a1_ : b1_);
        c->xmm[0][2] = sse_float_bits(a2_ < b2_ ? a2_ : b2_);
        c->xmm[0][3] = sse_float_bits(a3_ < b3_ ? a3_ : b3_);
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007ed176 FMUL ST1 */
    {   /* 007ed178 MOVAPS XMM1,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed17b XORPS XMM0,XMM2 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = d0_ ^ s0_;
        c->xmm[0][1] = d1_ ^ s1_;
        c->xmm[0][2] = d2_ ^ s2_;
        c->xmm[0][3] = d3_ ^ s3_;
    }
    {   /* 007ed17e MOVAPS XMM2,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ed182 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ed185 SHUFPS XMM3,XMM0,0xaa */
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
    {   /* 007ed189 MULPS XMM4,XMM3 */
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
    {   /* 007ed18c MOVAPS XMM3,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ed190 ADDPS XMM4,XMM2 */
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
    {   /* 007ed193 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ed196 SHUFPS XMM2,XMM0,0x55 */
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
    {   /* 007ed19a MULPS XMM3,XMM2 */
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
    {   /* 007ed19d MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ed1a0 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007ed1a4 MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed1a7 MULPS XMM0,XMM2 */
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
    {   /* 007ed1aa ADDPS XMM0,XMM3 */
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
    {   /* 007ed1ad ADDPS XMM0,XMM4 */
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
    {   /* 007ed1b0 SUBPS XMM0,XMM1 */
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
    {   /* 007ed1b3 MULPS XMM0,XMM0 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007ed1b6 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed1b9 SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 007ed1bd MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 007ed1c0 LEA EAX,dword ptr [ESP + 0x1c] */
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 007ed1c4 ADDSS XMM1,XMM0 */
    {   /* 007ed1c8 SHUFPS XMM2,XMM0,0xaa */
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
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 1));  /* 007ed1cc ADDSS XMM2,XMM1 */
    wrf32(c->r[0], xmm_f32(c, 2));  /* 007ed1d0 MOVSS dword ptr [EAX],XMM2 */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 007ed1d4 FLD float ptr [ESP + 0x1c] */
    {   /* 007ed1d8 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ed1da FNSTSW AX */
    fdrop(c);  /* 007ed1dc FSTP ST0 */
    {   /* 007ed1de TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7ed1e1u; recomp_jump(c, 0x7ed1f0u); return; }  /* 007ed1e1 JP 0x7ed1f0 */
    c->eip = 0x7ed1e1u; recomp_jump(c, 0x7ed1e3u); return;
}
__attribute__((noinline)) void fn_007ed1e3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ed1e3 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ed1e6 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 007ed1e9 MOV EDX,dword ptr [ECX] */
    {   /* 007ed1eb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed1ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed1ed CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ed1f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ed1edu; recomp_jump(c, 0x7ed1f0u); return;
}
__attribute__((noinline)) void fn_007ed1f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ed1f0 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ed1f7 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ed1fd MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ed200 MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ed206 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ed20cu; recomp_jump(c, 0x7ed232u); return; }  /* 007ed20c JAE 0x7ed232 */
    c->eip = 0x7ed20cu; recomp_jump(c, 0x7ed20eu); return;
}
__attribute__((noinline)) void fn_007ed20e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ed20e MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ed210 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ed216 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ed21cu); return;  /* 007ed21c RDTSC */
    c->eip = 0x7ed21cu; recomp_jump(c, 0x7ed21eu); return;
}
__attribute__((noinline)) void fn_007ed21e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007ed21e MOV dword ptr [ESP + 0x1c],EAX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 007ed222 MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ed226 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ed229 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ed22c MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ed22cu; recomp_jump(c, 0x7ed232u); return;
}
__attribute__((noinline)) void fn_007ed232(X86 *RECOMP_CTX c) {
    {   /* 007ed232 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ed233 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ed234 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ed235 MOV ESP,EBP */
    {   /* 007ed237 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ed238 RET */
}
__attribute__((noinline)) void fn_007ed240(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007ed240 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007ed244 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 007ed248 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 007ed24c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 007ed24d MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 007ed251 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed252 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed253 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed254 CALL 0x7ed0d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed259u);
        recomp_call(c, 0x7ed0d0u);
    }
    c->eip = 0x7ed254u; recomp_jump(c, 0x7ed259u); return;
}
__attribute__((noinline)) void fn_007ed259(X86 *RECOMP_CTX c) {
    {   /* 007ed259 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ed25c RET 0x10 */
}
__attribute__((noinline)) void fn_007ed260(X86 *RECOMP_CTX c) {
    {   /* 007ed260 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ed263 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007ed267 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[4];  /* 007ed26b LEA ECX,dword ptr [ESP] */
    {   /* 007ed26e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007ed26f MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007ed273 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007ed277 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007ed27b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed27c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed27d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 007ed27e MOV byte ptr [ESP + 0x14],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5d0u));  /* 007ed283 MOV dword ptr [ESP + 0x10],0xa4d5d0 */
    {   /* 007ed28b CALL 0x7ed0d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed290u);
        recomp_call(c, 0x7ed0d0u);
    }
    c->eip = 0x7ed28bu; recomp_jump(c, 0x7ed290u); return;
}
__attribute__((noinline)) void fn_007ed290(X86 *RECOMP_CTX c) {
    {   /* 007ed290 ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ed293 RET 0x10 */
}
__attribute__((noinline)) void fn_007ed2a0(X86 *RECOMP_CTX c) {
    {   /* 007ed2a0 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ed2a3 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007ed2a7 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[4];  /* 007ed2ab LEA ECX,dword ptr [ESP] */
    {   /* 007ed2ae PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007ed2af MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007ed2b3 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007ed2b7 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007ed2bb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed2bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed2bd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 007ed2be MOV byte ptr [ESP + 0x14],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5d0u));  /* 007ed2c3 MOV dword ptr [ESP + 0x10],0xa4d5d0 */
    {   /* 007ed2cb CALL 0x7ed0d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed2d0u);
        recomp_call(c, 0x7ed0d0u);
    }
    c->eip = 0x7ed2cbu; recomp_jump(c, 0x7ed2d0u); return;
}
__attribute__((noinline)) void fn_007ed2d0(X86 *RECOMP_CTX c) {
    {   /* 007ed2d0 ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ed2d3 RET */
}
__attribute__((noinline)) void fn_007ed2e0(X86 *RECOMP_CTX c) {
    {   /* 007ed2e0 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ed2e3 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007ed2e7 MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007ed2eb MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = c->r[4];  /* 007ed2ef LEA EDX,dword ptr [ESP] */
    {   /* 007ed2f2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 007ed2f3 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 007ed2f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ed2f8 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 007ed2fc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed2fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7f7fffffu));  /* 007ed2fe MOV dword ptr [ESP + 0x14],0x7f7fffff */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5c0u));  /* 007ed306 MOV dword ptr [ESP + 0x10],0xa4d5c0 */
    {   /* 007ed30e CALL 0x7ecb10 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed313u);
        recomp_call(c, 0x7ecb10u);
    }
    c->eip = 0x7ed30eu; recomp_jump(c, 0x7ed313u); return;
}
__attribute__((noinline)) void fn_007ed313(X86 *RECOMP_CTX c) {
    {   /* 007ed313 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ed316 RET 0x10 */
}
__attribute__((noinline)) void fn_007ed320(X86 *RECOMP_CTX c) {
    {   /* 007ed320 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ed323 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007ed327 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[4];  /* 007ed32b LEA ECX,dword ptr [ESP] */
    {   /* 007ed32e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007ed32f MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007ed333 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007ed337 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007ed33b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed33c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed33d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7f7fffffu));  /* 007ed33e MOV dword ptr [ESP + 0x14],0x7f7fffff */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5c0u));  /* 007ed346 MOV dword ptr [ESP + 0x10],0xa4d5c0 */
    {   /* 007ed34e CALL 0x7ecdf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed353u);
        recomp_call(c, 0x7ecdf0u);
    }
    c->eip = 0x7ed34eu; recomp_jump(c, 0x7ed353u); return;
}
__attribute__((noinline)) void fn_007ed353(X86 *RECOMP_CTX c) {
    {   /* 007ed353 ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ed356 RET */
}
__attribute__((noinline)) void fn_007ed360(X86 *RECOMP_CTX c) {
    {   /* 007ed360 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ed361 MOV EBP,ESP */
    {   /* 007ed363 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ed366 SUB ESP,0x18 */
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
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 007ed369 MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 007ed36c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed36d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x14u));  /* 007ed36e MOV EDI,dword ptr [EBP + 0x14] */
    c->r[0] = rd32((c->r[7] + 0x3034u));  /* 007ed371 MOV EAX,dword ptr [EDI + 0x3034] */
    c->r[6] = rd32(c->r[7]);  /* 007ed377 MOV ESI,dword ptr [EDI] */
    {   /* 007ed379 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed37a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 007ed37b MOV EDX,dword ptr [EBP + 0xc] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 007ed37e MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ed382 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007ed385 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed386 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed387 CALL 0x7ec7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed38cu);
        recomp_call(c, 0x7ec7e0u);
    }
    c->eip = 0x7ed387u; recomp_jump(c, 0x7ed38cu); return;
}
__attribute__((noinline)) void fn_007ed38c(X86 *RECOMP_CTX c) {
    {   /* 007ed38c CMP ESI,dword ptr [EDI] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ed38eu; recomp_jump(c, 0x7ed3d1u); return; }  /* 007ed38e JAE 0x7ed3d1 */
    c->eip = 0x7ed38eu; recomp_jump(c, 0x7ed390u); return;
}
__attribute__((noinline)) void fn_007ed390(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 007ed390 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007ed394 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007ed395 MOV ECX,ESI */
    {   /* 007ed397 CALL 0x7e8df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed39cu);
        recomp_call(c, 0x7e8df0u);
    }
    c->eip = 0x7ed397u; recomp_jump(c, 0x7ed39cu); return;
}
__attribute__((noinline)) void fn_007ed39c(X86 *RECOMP_CTX c) {
    {   /* 007ed39c MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed39f MOVAPS XMM1,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed3a3 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ed3a6 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007ed3aa MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed3ad MULPS XMM2,XMM1 */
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
    {   /* 007ed3b0 ADDPS XMM0,XMM2 */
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
    {   /* 007ed3b3 MOVAPS xmmword ptr [ESI],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[6] + 0u, s0_);
        wr32(c->r[6] + 4u, s1_);
        wr32(c->r[6] + 8u, s2_);
        wr32(c->r[6] + 12u, s3_);
    }
    {   /* 007ed3b6 MOVAPS XMM1,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed3ba MOVAPS XMM0,xmmword ptr [0xa4d650] */
        uint32_t s0_ = rd32(0xa4d650u + 0u);
        uint32_t s1_ = rd32(0xa4d650u + 4u);
        uint32_t s2_ = rd32(0xa4d650u + 8u);
        uint32_t s3_ = rd32(0xa4d650u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed3c1 XORPS XMM1,XMM0 */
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
    {   /* 007ed3c4 MOVAPS xmmword ptr [ESI + 0x10],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[6] + 0x10u) + 0u, s0_);
        wr32((c->r[6] + 0x10u) + 4u, s1_);
        wr32((c->r[6] + 0x10u) + 8u, s2_);
        wr32((c->r[6] + 0x10u) + 12u, s3_);
    }
    c->r[0] = rd32(c->r[7]);  /* 007ed3c8 MOV EAX,dword ptr [EDI] */
    {   /* 007ed3ca ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 007ed3cd CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7ed3cfu; recomp_jump(c, 0x7ed390u); return; }  /* 007ed3cf JB 0x7ed390 */
    c->eip = 0x7ed3cfu; recomp_jump(c, 0x7ed3d1u); return;
}
__attribute__((noinline)) void fn_007ed3d1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x3034u)));  /* 007ed3d1 FLD float ptr [EDI + 0x3034] */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 007ed3d7 FLD float ptr [ESP + 0xc] */
    {   /* 007ed3db FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ed3dd FNSTSW AX */
    {   /* 007ed3df TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x7ed3e2u; recomp_jump(c, 0x7ed3f6u); return; }  /* 007ed3e2 JNP 0x7ed3f6 */
    c->eip = 0x7ed3e2u; recomp_jump(c, 0x7ed3e4u); return;
}
__attribute__((noinline)) void fn_007ed3e4(X86 *RECOMP_CTX c) {
    {   /* 007ed3e4 MOVAPS XMM0,xmmword ptr [0xa4d650] */
        uint32_t s0_ = rd32(0xa4d650u + 0u);
        uint32_t s1_ = rd32(0xa4d650u + 4u);
        uint32_t s2_ = rd32(0xa4d650u + 8u);
        uint32_t s3_ = rd32(0xa4d650u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed3eb MOVAPS XMM1,xmmword ptr [EDI + 0x20] */
        uint32_t s0_ = rd32((c->r[7] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed3ef XORPS XMM1,XMM0 */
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
    {   /* 007ed3f2 MOVAPS xmmword ptr [EDI + 0x20],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[7] + 0x20u) + 0u, s0_);
        wr32((c->r[7] + 0x20u) + 4u, s1_);
        wr32((c->r[7] + 0x20u) + 8u, s2_);
        wr32((c->r[7] + 0x20u) + 12u, s3_);
    }
    c->eip = 0x7ed3f2u; recomp_jump(c, 0x7ed3f6u); return;
}
__attribute__((noinline)) void fn_007ed3f6(X86 *RECOMP_CTX c) {
    {   /* 007ed3f6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ed3f7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 007ed3f8 MOV ESP,EBP */
    {   /* 007ed3fa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ed3fb RET 0x10 */
}
__attribute__((noinline)) void fn_007ed400(X86 *RECOMP_CTX c) {
    {   /* 007ed400 SUB ESP,0x18 */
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
    {   /* 007ed403 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 007ed404 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 007ed408 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed40a PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 007ed40c LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 007ed410 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007ed411 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x7ec7b0u));  /* 007ed413 MOV dword ptr [ESP + 0x10],0x7ec7b0 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7ed2a0u));  /* 007ed41b MOV dword ptr [ESP + 0x14],0x7ed2a0 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x7ed320u));  /* 007ed423 MOV dword ptr [ESP + 0x18],0x7ed320 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x7eb100u));  /* 007ed42b MOV dword ptr [ESP + 0x1c],0x7eb100 */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 007ed433 MOV byte ptr [ESP + 0x20],0x1 */
    wr8((c->r[4] + 0x21u), (uint8_t)(0x0u));  /* 007ed438 MOV byte ptr [ESP + 0x21],0x0 */
    {   /* 007ed43d CALL 0x7c4050 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed442u);
        recomp_call(c, 0x7c4050u);
    }
    c->eip = 0x7ed43du; recomp_jump(c, 0x7ed442u); return;
}
__attribute__((noinline)) void fn_007ed442(X86 *RECOMP_CTX c) {
    {   /* 007ed442 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed444 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 007ed446 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 007ed44a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007ed44b MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x7ec780u));  /* 007ed44d MOV dword ptr [ESP + 0x10],0x7ec780 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7ed0d0u));  /* 007ed455 MOV dword ptr [ESP + 0x14],0x7ed0d0 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x7ecdf0u));  /* 007ed45d MOV dword ptr [ESP + 0x18],0x7ecdf0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x828b70u));  /* 007ed465 MOV dword ptr [ESP + 0x1c],0x828b70 */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x0u));  /* 007ed46d MOV byte ptr [ESP + 0x20],0x0 */
    wr8((c->r[4] + 0x21u), (uint8_t)(0x0u));  /* 007ed472 MOV byte ptr [ESP + 0x21],0x0 */
    {   /* 007ed477 CALL 0x7c4050 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed47cu);
        recomp_call(c, 0x7c4050u);
    }
    c->eip = 0x7ed477u; recomp_jump(c, 0x7ed47cu); return;
}
__attribute__((noinline)) void fn_007ed47c(X86 *RECOMP_CTX c) {
    {   /* 007ed47c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ed47d ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ed480 RET */
}
__attribute__((noinline)) void fn_007ed490(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 007ed490 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 007ed496 MOV EAX,dword ptr [ECX] */
    {   /* 007ed498 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed499 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed49b PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed49d CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ed4a0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ed49du; recomp_jump(c, 0x7ed4a0u); return;
}
__attribute__((noinline)) void fn_007ed4a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007ed4a0 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[6] = c->r[0];  /* 007ed4a4 MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007ed4a6 MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 007ed4aa MOV dword ptr [ESI + 0x8],ECX */
    wr16((c->r[6] + 0x4u), (uint16_t)(0x20u));  /* 007ed4ad MOV word ptr [ESI + 0x4],0x20 */
    wr16((c->r[6] + 0x6u), (uint16_t)(0x1u));  /* 007ed4b3 MOV word ptr [ESI + 0x6],0x1 */
    wr32(c->r[6], (uint32_t)(0xa4d920u));  /* 007ed4b9 MOV dword ptr [ESI],0xa4d920 */
    wr16((c->r[6] + 0xcu), (uint16_t)(0xffffu));  /* 007ed4bf MOV word ptr [ESI + 0xc],0xffff */
    c->r[1] = rd32(c->r[0]);  /* 007ed4c5 MOV ECX,dword ptr [EAX] */
    c->r[2] = (c->r[6] + 0x10u);  /* 007ed4c7 LEA EDX,dword ptr [ESI + 0x10] */
    {   /* 007ed4ca PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed4cb ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 007ed4ce PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed4cf CALL 0x7a5d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed4d4u);
        recomp_call(c, 0x7a5d60u);
    }
    c->eip = 0x7ed4cfu; recomp_jump(c, 0x7ed4d4u); return;
}
__attribute__((noinline)) void fn_007ed4d4(X86 *RECOMP_CTX c) {
    {   /* 007ed4d4 ADD ESP,0x8 */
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
    c->r[0] = c->r[6];  /* 007ed4d7 MOV EAX,ESI */
    {   /* 007ed4d9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ed4da RET */
}
__attribute__((noinline)) void fn_007ed4e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 007ed4e0 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 007ed4e6 MOV EAX,dword ptr [ECX] */
    {   /* 007ed4e8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed4e9 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed4eb PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed4ed CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ed4f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ed4edu; recomp_jump(c, 0x7ed4f0u); return;
}
__attribute__((noinline)) void fn_007ed4f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007ed4f0 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[6] = c->r[0];  /* 007ed4f4 MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 007ed4f6 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 007ed4fa MOV dword ptr [ESI + 0x8],ECX */
    wr16((c->r[6] + 0x4u), (uint16_t)(0x20u));  /* 007ed4fd MOV word ptr [ESI + 0x4],0x20 */
    wr16((c->r[6] + 0x6u), (uint16_t)(0x1u));  /* 007ed503 MOV word ptr [ESI + 0x6],0x1 */
    wr32(c->r[6], (uint32_t)(0xa4d920u));  /* 007ed509 MOV dword ptr [ESI],0xa4d920 */
    wr16((c->r[6] + 0xcu), (uint16_t)(0xffffu));  /* 007ed50f MOV word ptr [ESI + 0xc],0xffff */
    c->r[1] = rd32(c->r[0]);  /* 007ed515 MOV ECX,dword ptr [EAX] */
    c->r[2] = (c->r[6] + 0x10u);  /* 007ed517 LEA EDX,dword ptr [ESI + 0x10] */
    {   /* 007ed51a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed51b ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 007ed51e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed51f CALL 0x7a5d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed524u);
        recomp_call(c, 0x7a5d60u);
    }
    c->eip = 0x7ed51fu; recomp_jump(c, 0x7ed524u); return;
}
__attribute__((noinline)) void fn_007ed524(X86 *RECOMP_CTX c) {
    {   /* 007ed524 ADD ESP,0x8 */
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
    wr32(c->r[6], (uint32_t)(0xa4d954u));  /* 007ed527 MOV dword ptr [ESI],0xa4d954 */
    c->r[0] = c->r[6];  /* 007ed52d MOV EAX,ESI */
    {   /* 007ed52f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ed530 RET */
}
__attribute__((noinline)) void fn_007ed540(X86 *RECOMP_CTX c) {
    {   /* 007ed540 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ed541 MOV EBP,ESP */
    {   /* 007ed543 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ed546 SUB ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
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
    c->r[2] = rd32(0xb54440u);  /* 007ed549 MOV EDX,dword ptr [0xb54440] */
    {   /* 007ed54f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 007ed550 MOV dword ptr [ESP + 0xc],ECX */
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ed554 MOV ECX,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ed55b MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 007ed55e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ed55f MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ed565 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed566 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ed56cu; recomp_jump(c, 0x7ed592u); return; }  /* 007ed56c JAE 0x7ed592 */
    c->eip = 0x7ed56cu; recomp_jump(c, 0x7ed56eu); return;
}
__attribute__((noinline)) void fn_007ed56e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ed56e MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ed570 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4d988u));  /* 007ed576 MOV dword ptr [ECX],0xa4d988 */
    reob_stop(c,6u,0x7ed57cu); return;  /* 007ed57c RDTSC */
    c->eip = 0x7ed57cu; recomp_jump(c, 0x7ed57eu); return;
}
__attribute__((noinline)) void fn_007ed57e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007ed57e MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007ed582 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ed586 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ed589 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ed58c MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ed58cu; recomp_jump(c, 0x7ed592u); return;
}
__attribute__((noinline)) void fn_007ed592(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ed592 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ed595 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32(c->r[0]);  /* 007ed598 MOV EDX,dword ptr [EAX] */
    c->r[3] = rd32(c->r[1]);  /* 007ed59a MOV EBX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 007ed59c MOV ECX,dword ptr [EBP + 0xc] */
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 007ed59f MOV ESI,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 007ed5a2 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[7] = rd32(c->r[1]);  /* 007ed5a5 MOV EDI,dword ptr [ECX] */
    {   /* 007ed5a7 MOVAPS XMM1,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed5aa MOVAPS XMM2,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ed5ae MOVAPS XMM3,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ed5b2 MOVAPS XMM4,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    c->r[1] = (c->r[7] + 0x10u);  /* 007ed5b6 LEA ECX,dword ptr [EDI + 0x10] */
    c->r[0] = (c->r[4] + 0x40u);  /* 007ed5b9 LEA EAX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 007ed5bd MOV dword ptr [ESP + 0x18],EDX */
    {   /* 007ed5c1 ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 007ed5c4 SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[2] = 0x3u;  /* 007ed5c6 MOV EDX,0x3 */
    c->eip = 0x7ed5cbu; recomp_jump(c, 0x7ed5d0u); return;  /* 007ed5cb JMP 0x7ed5d0 */
}
__attribute__((noinline)) void fn_007ed5d0(X86 *RECOMP_CTX c) {
L_007ed5d0: ;
    {   /* 007ed5d0 MOVAPS XMM0,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed5d3 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ed5d6 SHUFPS XMM5,XMM0,0xaa */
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
    {   /* 007ed5da MOVAPS XMM6,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007ed5dd MULPS XMM6,XMM5 */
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
    {   /* 007ed5e0 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ed5e3 SHUFPS XMM5,XMM0,0x55 */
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
    {   /* 007ed5e7 MOVAPS XMM7,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 007ed5ea MULPS XMM7,XMM5 */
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
    {   /* 007ed5ed MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ed5f0 SHUFPS XMM5,XMM0,0x0 */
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
    {   /* 007ed5f4 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed5f7 MULPS XMM0,XMM5 */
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
    {   /* 007ed5fa ADDPS XMM6,XMM4 */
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
    {   /* 007ed5fd ADDPS XMM0,XMM7 */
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
    {   /* 007ed600 ADDPS XMM0,XMM6 */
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
    {   /* 007ed603 MOVAPS xmmword ptr [EAX + ECX*0x1],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + c->r[1]) + 0u, s0_);
        wr32((c->r[0] + c->r[1]) + 4u, s1_);
        wr32((c->r[0] + c->r[1]) + 8u, s2_);
        wr32((c->r[0] + c->r[1]) + 12u, s3_);
    }
    {   /* 007ed607 ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 007ed60a DEC EDX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x007ed5d0u); }  /* 007ed60b JNE 0x7ed5d0 */
    c->eip = 0x7ed60bu; recomp_jump(c, 0x7ed60du); return;
}
__attribute__((noinline)) void fn_007ed60d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007ed60d MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x20u);  /* 007ed611 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 007ed615 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed616 ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 007ed619 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x48u);  /* 007ed61a LEA EDX,dword ptr [ESP + 0x48] */
    {   /* 007ed61e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed61f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed620 CALL 0x7a6070 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed625u);
        recomp_call(c, 0x7a6070u);
    }
    c->eip = 0x7ed620u; recomp_jump(c, 0x7ed625u); return;
}
__attribute__((noinline)) void fn_007ed625(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 007ed625 MOV EDX,dword ptr [EBP + 0x10] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 007ed628 MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 007ed62c MOV EAX,dword ptr [ESP + 0x28] */
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 007ed630 FLD float ptr [EAX + 0xc] */
    {   /* 007ed633 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ed636 FADD float ptr [EDI + 0xc] */
        double v_ = (double)rdf32((c->r[7] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush_st(c, 0);  /* 007ed639 FLD ST0 */
    {   /* 007ed63b FADD float ptr [EDX + 0x8] */
        double v_ = (double)rdf32((c->r[2] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007ed63e FCOMP float ptr [ESP + 0x30] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x30u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ed642 FNSTSW AX */
    {   /* 007ed644 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ed647u; recomp_jump(c, 0x7ed6bau); return; }  /* 007ed647 JNE 0x7ed6ba */
    c->eip = 0x7ed647u; recomp_jump(c, 0x7ed649u); return;
}
__attribute__((noinline)) void fn_007ed649(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0xcu)));  /* 007ed649 FLD float ptr [EDI + 0xc] */
    {   /* 007ed64c MOVAPS XMM1,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed651 FSUB float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007ed655 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ed659 MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 007ed65f FLD float ptr [ESP + 0x30] */
    {   /* 007ed663 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ed666 SHUFPS XMM2,XMM0,0x0 */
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
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007ed66a FSUB ST1 */
    {   /* 007ed66c MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 007ed66f MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 007ed673 MULPS XMM2,XMM1 */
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
    {   /* 007ed676 ADDPS XMM0,XMM2 */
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
    {   /* 007ed679 MOVAPS xmmword ptr [EBX],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[3] + 0u, s0_);
        wr32(c->r[3] + 4u, s1_);
        wr32(c->r[3] + 8u, s2_);
        wr32(c->r[3] + 12u, s3_);
    }
    {   /* 007ed67c MOVAPS xmmword ptr [EBX + 0x10],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[3] + 0x10u) + 0u, s0_);
        wr32((c->r[3] + 0x10u) + 4u, s1_);
        wr32((c->r[3] + 0x10u) + 8u, s2_);
        wr32((c->r[3] + 0x10u) + 12u, s3_);
    }
    {   /* 007ed680 FSTP float ptr [EBX + 0x1c] */
        wrf32((c->r[3] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ed683 CMP word ptr [ESI + 0xc],0xffff */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t a_ = rd16(ad_), b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fdrop(c);  /* 007ed689 FSTP ST0 */
    if (!c->eflags_zf) { c->eip = 0x7ed68bu; recomp_jump(c, 0x7ed6a3u); return; }  /* 007ed68b JNE 0x7ed6a3 */
    c->eip = 0x7ed68bu; recomp_jump(c, 0x7ed68du); return;
}
__attribute__((noinline)) void fn_007ed68d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007ed68d MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 007ed690 MOV EAX,dword ptr [ECX] */
    {   /* 007ed692 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed693 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 007ed694 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 007ed697 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 007ed698 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 007ed69b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed69c CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ed69fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ed69cu; recomp_jump(c, 0x7ed69fu); return;
}
__attribute__((noinline)) void fn_007ed69f(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0xcu), (uint16_t)((uint16_t)c->r[0]));  /* 007ed69f MOV word ptr [ESI + 0xc],AX */
    c->eip = 0x7ed69fu; recomp_jump(c, 0x7ed6a3u); return;
}
__attribute__((noinline)) void fn_007ed6a3(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 007ed6a3 MOV SI,word ptr [ESI + 0xc] */
    {   /* 007ed6a7 CMP SI,0xffff */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ed6acu; recomp_jump(c, 0x7ed6dbu); return; }  /* 007ed6ac JE 0x7ed6db */
    c->eip = 0x7ed6acu; recomp_jump(c, 0x7ed6aeu); return;
}
__attribute__((noinline)) void fn_007ed6ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 007ed6ae MOV EAX,dword ptr [EBP + 0x14] */
    wr16((c->r[3] + 0x20u), (uint16_t)((uint16_t)c->r[6]));  /* 007ed6b1 MOV word ptr [EBX + 0x20],SI */
    {   /* 007ed6b5 ADD dword ptr [EAX],0x30 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd32(ad_), b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7ed6b8u; recomp_jump(c, 0x7ed6dbu); return;  /* 007ed6b8 JMP 0x7ed6db */
}
__attribute__((noinline)) void fn_007ed6ba(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 007ed6ba MOV ESI,dword ptr [ESP + 0x14] */
    fdrop(c);  /* 007ed6be FSTP ST0 */
    {   /* 007ed6c0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 007ed6c2 MOV AX,word ptr [ESI + 0xc] */
    {   /* 007ed6c6 CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ed6cau; recomp_jump(c, 0x7ed6dbu); return; }  /* 007ed6ca JE 0x7ed6db */
    c->eip = 0x7ed6cau; recomp_jump(c, 0x7ed6ccu); return;
}
__attribute__((noinline)) void fn_007ed6cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007ed6cc MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 007ed6cf MOV EDX,dword ptr [ECX] */
    {   /* 007ed6d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed6d2 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ed6d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ed6d2u; recomp_jump(c, 0x7ed6d5u); return;
}
__attribute__((noinline)) void fn_007ed6d5(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0xcu), (uint16_t)(0xffffu));  /* 007ed6d5 MOV word ptr [ESI + 0xc],0xffff */
    c->eip = 0x7ed6d5u; recomp_jump(c, 0x7ed6dbu); return;
}
__attribute__((noinline)) void fn_007ed6db(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ed6db MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ed6e2 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ed6e8 MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ed6eb MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ed6f1 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ed6f7u; recomp_jump(c, 0x7ed71du); return; }  /* 007ed6f7 JAE 0x7ed71d */
    c->eip = 0x7ed6f7u; recomp_jump(c, 0x7ed6f9u); return;
}
__attribute__((noinline)) void fn_007ed6f9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ed6f9 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ed6fb MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ed701 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ed707u); return;  /* 007ed707 RDTSC */
    c->eip = 0x7ed707u; recomp_jump(c, 0x7ed709u); return;
}
__attribute__((noinline)) void fn_007ed709(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007ed709 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007ed70d MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ed711 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ed714 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ed717 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ed717u; recomp_jump(c, 0x7ed71du); return;
}
__attribute__((noinline)) void fn_007ed71d(X86 *RECOMP_CTX c) {
    {   /* 007ed71d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ed71e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ed71f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ed720 MOV ESP,EBP */
    {   /* 007ed722 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ed723 RET 0x10 */
}
__attribute__((noinline)) void fn_007ed730(X86 *RECOMP_CTX c) {
    {   /* 007ed730 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ed731 MOV EBP,ESP */
    {   /* 007ed733 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ed736 SUB ESP,0x94 */
        uint32_t a_ = c->r[4], b_ = 0x94u;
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
    c->r[2] = rd32(0xb54440u);  /* 007ed73c MOV EDX,dword ptr [0xb54440] */
    {   /* 007ed742 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 007ed743 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ed747 MOV ECX,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ed74e MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 007ed751 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ed752 MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ed758 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed759 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ed75fu; recomp_jump(c, 0x7ed785u); return; }  /* 007ed75f JAE 0x7ed785 */
    c->eip = 0x7ed75fu; recomp_jump(c, 0x7ed761u); return;
}
__attribute__((noinline)) void fn_007ed761(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ed761 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ed763 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4d988u));  /* 007ed769 MOV dword ptr [ECX],0xa4d988 */
    reob_stop(c,6u,0x7ed76fu); return;  /* 007ed76f RDTSC */
    c->eip = 0x7ed76fu; recomp_jump(c, 0x7ed771u); return;
}
__attribute__((noinline)) void fn_007ed771(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007ed771 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ed775 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ed779 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ed77c ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ed77f MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ed77fu; recomp_jump(c, 0x7ed785u); return;
}
__attribute__((noinline)) void fn_007ed785(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ed785 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 007ed788 MOV EDX,dword ptr [EBP + 0xc] */
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 007ed78b MOV ESI,dword ptr [EAX + 0x8] */
    c->r[3] = rd32(c->r[0]);  /* 007ed78e MOV EBX,dword ptr [EAX] */
    c->r[7] = rd32(c->r[2]);  /* 007ed790 MOV EDI,dword ptr [EDX] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 007ed792 MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 007ed796 MOV EAX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 007ed799 MOV dword ptr [ESP + 0x44],EDX */
    {   /* 007ed79d MOVAPS XMM1,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed7a0 MOVAPS XMM2,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ed7a4 MOVAPS XMM3,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ed7a8 MOVAPS XMM4,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    c->r[2] = (c->r[7] + 0x10u);  /* 007ed7ac LEA EDX,dword ptr [EDI + 0x10] */
    c->r[0] = (c->r[4] + 0x70u);  /* 007ed7af LEA EAX,dword ptr [ESP + 0x70] */
    {   /* 007ed7b3 ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 007ed7b6 SUB EAX,EDX */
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
    c->r[1] = 0x3u;  /* 007ed7b8 MOV ECX,0x3 */
    c->r[1] = c->r[1];  /* 007ed7bd LEA ECX,dword ptr [ECX] */
    c->eip = 0x7ed7bdu; recomp_jump(c, 0x7ed7c0u); return;
}
__attribute__((noinline)) void fn_007ed7c0(X86 *RECOMP_CTX c) {
L_007ed7c0: ;
    {   /* 007ed7c0 MOVAPS XMM0,xmmword ptr [EDX] */
        uint32_t s0_ = rd32(c->r[2] + 0u);
        uint32_t s1_ = rd32(c->r[2] + 4u);
        uint32_t s2_ = rd32(c->r[2] + 8u);
        uint32_t s3_ = rd32(c->r[2] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed7c3 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ed7c6 SHUFPS XMM5,XMM0,0xaa */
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
    {   /* 007ed7ca MOVAPS XMM6,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007ed7cd MULPS XMM6,XMM5 */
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
    {   /* 007ed7d0 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ed7d3 SHUFPS XMM5,XMM0,0x55 */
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
    {   /* 007ed7d7 MOVAPS XMM7,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 007ed7da MULPS XMM7,XMM5 */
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
    {   /* 007ed7dd MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ed7e0 SHUFPS XMM5,XMM0,0x0 */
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
    {   /* 007ed7e4 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed7e7 MULPS XMM0,XMM5 */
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
    {   /* 007ed7ea ADDPS XMM6,XMM4 */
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
    {   /* 007ed7ed ADDPS XMM0,XMM7 */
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
    {   /* 007ed7f0 ADDPS XMM0,XMM6 */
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
    {   /* 007ed7f3 MOVAPS xmmword ptr [EAX + EDX*0x1],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + c->r[2]) + 0u, s0_);
        wr32((c->r[0] + c->r[2]) + 4u, s1_);
        wr32((c->r[0] + c->r[2]) + 8u, s2_);
        wr32((c->r[0] + c->r[2]) + 12u, s3_);
    }
    {   /* 007ed7f7 ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ed7fa DEC ECX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x007ed7c0u); }  /* 007ed7fb JNE 0x7ed7c0 */
    c->eip = 0x7ed7fbu; recomp_jump(c, 0x7ed7fdu); return;
}
__attribute__((noinline)) void fn_007ed7fd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007ed7fd MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = (c->r[4] + 0x50u);  /* 007ed801 LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 007ed805 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed806 ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ed809 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x78u);  /* 007ed80a LEA EAX,dword ptr [ESP + 0x78] */
    {   /* 007ed80e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed80f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed810 CALL 0x7a6070 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed815u);
        recomp_call(c, 0x7a6070u);
    }
    c->eip = 0x7ed810u; recomp_jump(c, 0x7ed815u); return;
}
__attribute__((noinline)) void fn_007ed815(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[3] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[7] + 0xcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 007ed81b MOV ECX,dword ptr [EBP + 0x10] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 007ed81e MOV dword ptr [ESP + 0x28],EAX */
    {   /* 007ed822 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush_st(c, 0);  /* 007ed825 FLD ST0 */
    {   /* 007ed827 FADD float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007ed82a FCOMP float ptr [ESP + 0x60] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x60u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ed82e FNSTSW AX */
    {   /* 007ed830 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ed833u; recomp_jump(c, 0x7ed880u); return; }  /* 007ed833 JNE 0x7ed880 */
    c->eip = 0x7ed833u; recomp_jump(c, 0x7ed835u); return;
}
__attribute__((noinline)) void fn_007ed835(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0xcu)));  /* 007ed835 FLD float ptr [EDI + 0xc] */
    {   /* 007ed838 MOVAPS XMM1,xmmword ptr [ESP + 0x50] */
        uint32_t s0_ = rd32((c->r[4] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed83d FSUB float ptr [ESP + 0x60] */
        double v_ = (double)rdf32((c->r[4] + 0x60u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ed841 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[2] = rd32(c->r[1]);  /* 007ed844 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x20u);  /* 007ed846 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 007ed84a FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ed84e MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    fpush(c, (double)rdf32((c->r[4] + 0x60u)));  /* 007ed854 FLD float ptr [ESP + 0x60] */
    {   /* 007ed858 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ed85b SHUFPS XMM2,XMM0,0x0 */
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
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007ed85f FSUB ST1 */
    {   /* 007ed861 MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed864 MOVAPS xmmword ptr [ESP + 0x30],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 007ed869 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ed86d MULPS XMM2,XMM1 */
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
    {   /* 007ed870 ADDPS XMM0,XMM2 */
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
    {   /* 007ed873 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 007ed874 FSTP ST0 */
    {   /* 007ed876 MOVAPS xmmword ptr [ESP + 0x24],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x24u) + 0u, s0_);
        wr32((c->r[4] + 0x24u) + 4u, s1_);
        wr32((c->r[4] + 0x24u) + 8u, s2_);
        wr32((c->r[4] + 0x24u) + 12u, s3_);
    }
    {   /* 007ed87b CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ed87eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ed87bu; recomp_jump(c, 0x7ed87eu); return;
}
__attribute__((noinline)) void fn_007ed87e(X86 *RECOMP_CTX c) {
    c->eip = 0x7ed87eu; recomp_jump(c, 0x7ed882u); return;  /* 007ed87e JMP 0x7ed882 */
}
__attribute__((noinline)) void fn_007ed880(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007ed880 FSTP ST0 */
    c->eip = 0x7ed880u; recomp_jump(c, 0x7ed882u); return;
}
__attribute__((noinline)) void fn_007ed882(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ed882 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ed889 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ed88f MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ed892 MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ed898 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ed89eu; recomp_jump(c, 0x7ed8c4u); return; }  /* 007ed89e JAE 0x7ed8c4 */
    c->eip = 0x7ed89eu; recomp_jump(c, 0x7ed8a0u); return;
}
__attribute__((noinline)) void fn_007ed8a0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ed8a0 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ed8a2 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ed8a8 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ed8aeu); return;  /* 007ed8ae RDTSC */
    c->eip = 0x7ed8aeu; recomp_jump(c, 0x7ed8b0u); return;
}
__attribute__((noinline)) void fn_007ed8b0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007ed8b0 MOV dword ptr [ESP + 0x18],EAX */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007ed8b4 MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ed8b8 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ed8bb ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ed8be MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ed8beu; recomp_jump(c, 0x7ed8c4u); return;
}
__attribute__((noinline)) void fn_007ed8c4(X86 *RECOMP_CTX c) {
    {   /* 007ed8c4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ed8c5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ed8c6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ed8c7 MOV ESP,EBP */
    {   /* 007ed8c9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ed8ca RET 0x10 */
}
__attribute__((noinline)) void fn_007ed8d0(X86 *RECOMP_CTX c) {
    {   /* 007ed8d0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ed8d1 MOV EBP,ESP */
    {   /* 007ed8d3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ed8d6 SUB ESP,0xa4 */
        uint32_t a_ = c->r[4], b_ = 0xa4u;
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
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ed8dc MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ed8e3 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ed8e9 MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 007ed8ec PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed8ed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ed8ee MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ed8f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed8f5 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ed8fbu; recomp_jump(c, 0x7ed921u); return; }  /* 007ed8fb JAE 0x7ed921 */
    c->eip = 0x7ed8fbu; recomp_jump(c, 0x7ed8fdu); return;
}
__attribute__((noinline)) void fn_007ed8fd(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ed8fd MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ed8ff MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4d988u));  /* 007ed905 MOV dword ptr [ECX],0xa4d988 */
    reob_stop(c,6u,0x7ed90bu); return;  /* 007ed90b RDTSC */
    c->eip = 0x7ed90bu; recomp_jump(c, 0x7ed90du); return;
}
__attribute__((noinline)) void fn_007ed90d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007ed90d MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007ed911 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ed915 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ed918 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ed91b MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ed91bu; recomp_jump(c, 0x7ed921u); return;
}
__attribute__((noinline)) void fn_007ed921(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 007ed921 MOV ESI,dword ptr [EBP + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 007ed924 MOV EDX,dword ptr [ESI] */
    c->r[1] = (c->r[4] + 0x1cu);  /* 007ed926 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 007ed92a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed92b ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ed92e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed92f CALL 0x7a5d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed934u);
        recomp_call(c, 0x7a5d60u);
    }
    c->eip = 0x7ed92fu; recomp_jump(c, 0x7ed934u); return;
}
__attribute__((noinline)) void fn_007ed934(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ed934 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32(c->r[0]);  /* 007ed937 MOV ECX,dword ptr [EAX] */
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 007ed939 MOV EDI,dword ptr [EAX + 0x8] */
    c->r[3] = rd32(c->r[6]);  /* 007ed93c MOV EBX,dword ptr [ESI] */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[0]));  /* 007ed93e MOV dword ptr [ESP + 0x58],EAX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 007ed942 MOV EAX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[6]));  /* 007ed945 MOV dword ptr [ESP + 0x5c],ESI */
    {   /* 007ed949 MOVAPS XMM1,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed94c MOVAPS XMM2,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ed950 MOVAPS XMM3,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ed954 MOVAPS XMM4,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 007ed958 MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = (c->r[3] + 0x10u);  /* 007ed95c LEA ECX,dword ptr [EBX + 0x10] */
    c->r[0] = (c->r[4] + 0x88u);  /* 007ed95f LEA EAX,dword ptr [ESP + 0x88] */
    {   /* 007ed966 ADD ESP,0x8 */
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
    {   /* 007ed969 ADD EDI,0x30 */
        uint32_t a_ = c->r[7], b_ = 0x30u;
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
    {   /* 007ed96c SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[2] = 0x3u;  /* 007ed96e MOV EDX,0x3 */
    c->eip = 0x7ed96eu; recomp_jump(c, 0x7ed973u); return;
}
__attribute__((noinline)) void fn_007ed973(X86 *RECOMP_CTX c) {
L_007ed973: ;
    {   /* 007ed973 MOVAPS XMM0,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed976 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ed979 SHUFPS XMM5,XMM0,0xaa */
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
    {   /* 007ed97d MOVAPS XMM6,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007ed980 MULPS XMM6,XMM5 */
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
    {   /* 007ed983 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ed986 SHUFPS XMM5,XMM0,0x55 */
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
    {   /* 007ed98a MOVAPS XMM7,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 007ed98d MULPS XMM7,XMM5 */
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
    {   /* 007ed990 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ed993 SHUFPS XMM5,XMM0,0x0 */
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
    {   /* 007ed997 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ed99a MULPS XMM0,XMM5 */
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
    {   /* 007ed99d ADDPS XMM6,XMM4 */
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
    {   /* 007ed9a0 ADDPS XMM0,XMM7 */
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
    {   /* 007ed9a3 ADDPS XMM0,XMM6 */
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
    {   /* 007ed9a6 MOVAPS xmmword ptr [EAX + ECX*0x1],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + c->r[1]) + 0u, s0_);
        wr32((c->r[0] + c->r[1]) + 4u, s1_);
        wr32((c->r[0] + c->r[1]) + 8u, s2_);
        wr32((c->r[0] + c->r[1]) + 12u, s3_);
    }
    {   /* 007ed9aa ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 007ed9ad DEC EDX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x007ed973u); }  /* 007ed9ae JNE 0x7ed973 */
    c->eip = 0x7ed9aeu; recomp_jump(c, 0x7ed9b0u); return;
}
__attribute__((noinline)) void fn_007ed9b0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x60u);  /* 007ed9b0 LEA EDX,dword ptr [ESP + 0x60] */
    {   /* 007ed9b4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 007ed9b5 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 007ed9b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x88u);  /* 007ed9ba LEA ECX,dword ptr [ESP + 0x88] */
    {   /* 007ed9c1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed9c2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ed9c3 CALL 0x7a6070 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ed9c8u);
        recomp_call(c, 0x7a6070u);
    }
    c->eip = 0x7ed9c3u; recomp_jump(c, 0x7ed9c8u); return;
}
__attribute__((noinline)) void fn_007ed9c8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 007ed9c8 MOV EDX,dword ptr [ESP + 0x28] */
    fpush(c, (double)rdf32((c->r[2] + 0xcu)));  /* 007ed9cc FLD float ptr [EDX + 0xc] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 007ed9cf MOV dword ptr [ESP + 0x3c],EAX */
    {   /* 007ed9d3 FADD float ptr [EBX + 0xc] */
        double v_ = (double)rdf32((c->r[3] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 007ed9d6 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 007ed9d9 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush_st(c, 0);  /* 007ed9dc FLD ST0 */
    {   /* 007ed9de FADD float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007ed9e1 FCOMP float ptr [ESP + 0x70] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x70u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ed9e5 FNSTSW AX */
    {   /* 007ed9e7 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ed9eau; recomp_jump(c, 0x7eda37u); return; }  /* 007ed9ea JNE 0x7eda37 */
    c->eip = 0x7ed9eau; recomp_jump(c, 0x7ed9ecu); return;
}
__attribute__((noinline)) void fn_007ed9ec(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0xcu)));  /* 007ed9ec FLD float ptr [EBX + 0xc] */
    {   /* 007ed9ef MOVAPS XMM1,xmmword ptr [ESP + 0x60] */
        uint32_t s0_ = rd32((c->r[4] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x60u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ed9f4 FSUB float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ed9f8 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[2] = rd32(c->r[1]);  /* 007ed9fb MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x30u);  /* 007ed9fd LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 007eda01 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007eda05 MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    fpush(c, (double)rdf32((c->r[4] + 0x70u)));  /* 007eda0b FLD float ptr [ESP + 0x70] */
    {   /* 007eda0f MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007eda12 SHUFPS XMM2,XMM0,0x0 */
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
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007eda16 FSUB ST1 */
    {   /* 007eda18 MOVAPS XMM0,xmmword ptr [EDI] */
        uint32_t s0_ = rd32(c->r[7] + 0u);
        uint32_t s1_ = rd32(c->r[7] + 4u);
        uint32_t s2_ = rd32(c->r[7] + 8u);
        uint32_t s3_ = rd32(c->r[7] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eda1b MOVAPS xmmword ptr [ESP + 0x40],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    {   /* 007eda20 FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007eda24 MULPS XMM2,XMM1 */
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
    {   /* 007eda27 ADDPS XMM0,XMM2 */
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
    {   /* 007eda2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 007eda2b FSTP ST0 */
    {   /* 007eda2d MOVAPS xmmword ptr [ESP + 0x34],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x34u) + 0u, s0_);
        wr32((c->r[4] + 0x34u) + 4u, s1_);
        wr32((c->r[4] + 0x34u) + 8u, s2_);
        wr32((c->r[4] + 0x34u) + 12u, s3_);
    }
    {   /* 007eda32 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7eda35u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7eda32u; recomp_jump(c, 0x7eda35u); return;
}
__attribute__((noinline)) void fn_007eda35(X86 *RECOMP_CTX c) {
    c->eip = 0x7eda35u; recomp_jump(c, 0x7eda39u); return;  /* 007eda35 JMP 0x7eda39 */
}
__attribute__((noinline)) void fn_007eda37(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007eda37 FSTP ST0 */
    c->eip = 0x7eda37u; recomp_jump(c, 0x7eda39u); return;
}
__attribute__((noinline)) void fn_007eda39(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007eda39 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007eda40 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007eda46 MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007eda49 MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007eda4f CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7eda55u; recomp_jump(c, 0x7eda7bu); return; }  /* 007eda55 JAE 0x7eda7b */
    c->eip = 0x7eda55u; recomp_jump(c, 0x7eda57u); return;
}
__attribute__((noinline)) void fn_007eda57(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007eda57 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007eda59 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007eda5f MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7eda65u); return;  /* 007eda65 RDTSC */
    c->eip = 0x7eda65u; recomp_jump(c, 0x7eda67u); return;
}
__attribute__((noinline)) void fn_007eda67(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007eda67 MOV dword ptr [ESP + 0x18],EAX */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007eda6b MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007eda6f MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007eda72 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007eda75 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7eda75u; recomp_jump(c, 0x7eda7bu); return;
}
__attribute__((noinline)) void fn_007eda7b(X86 *RECOMP_CTX c) {
    {   /* 007eda7b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007eda7c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007eda7d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007eda7e MOV ESP,EBP */
    {   /* 007eda80 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007eda81 RET */
}
__attribute__((noinline)) void fn_007eda90(X86 *RECOMP_CTX c) {
    {   /* 007eda90 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007eda91 MOV EBP,ESP */
    {   /* 007eda93 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007eda96 SUB ESP,0x34 */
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
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 007eda99 MOV EDX,dword ptr FS:[0x2c] */
    {   /* 007edaa0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edaa1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb54440u);  /* 007edaa2 MOV ESI,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[2] + c->r[6] * 4u));  /* 007edaa8 MOV EAX,dword ptr [EDX + ESI*0x4] */
    c->r[3] = rd32((c->r[0] + 0x1a8u));  /* 007edaab MOV EBX,dword ptr [EAX + 0x1a8] */
    {   /* 007edab1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x1a4u));  /* 007edab2 MOV EDI,dword ptr [EAX + 0x1a4] */
    {   /* 007edab8 CMP EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7edabau; recomp_jump(c, 0x7edae0u); return; }  /* 007edaba JAE 0x7edae0 */
    c->eip = 0x7edabau; recomp_jump(c, 0x7edabcu); return;
}
__attribute__((noinline)) void fn_007edabc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 007edabc MOV EDI,EAX */
    c->r[6] = rd32((c->r[7] + 0x1a4u));  /* 007edabe MOV ESI,dword ptr [EDI + 0x1a4] */
    wr32(c->r[6], (uint32_t)(0xa4d988u));  /* 007edac4 MOV dword ptr [ESI],0xa4d988 */
    reob_stop(c,6u,0x7edacau); return;  /* 007edaca RDTSC */
    c->eip = 0x7edacau; recomp_jump(c, 0x7edaccu); return;
}
__attribute__((noinline)) void fn_007edacc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007edacc MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007edad0 MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 007edad4 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 007edad7 ADD ESI,0xc */
        uint32_t a_ = c->r[6], b_ = 0xcu;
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
    wr32((c->r[7] + 0x1a4u), (uint32_t)(c->r[6]));  /* 007edada MOV dword ptr [EDI + 0x1a4],ESI */
    c->eip = 0x7edadau; recomp_jump(c, 0x7edae0u); return;
}
__attribute__((noinline)) void fn_007edae0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 007edae0 MOV EDI,dword ptr [EBP + 0x8] */
    c->r[2] = rd32(c->r[7]);  /* 007edae3 MOV EDX,dword ptr [EDI] */
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 007edae5 MOV EBX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 007edae8 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 007edaeb MOVAPS XMM3,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007edaef MOVAPS XMM1,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007edaf3 MOVAPS XMM5,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007edaf7 MOVAPS XMM2,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[6] = rd32(c->r[3]);  /* 007edafa MOV ESI,dword ptr [EBX] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 007edafc MOV dword ptr [ESP + 0xc],EDX */
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 007edb00 MOV EDX,dword ptr [EDI + 0x8] */
    {   /* 007edb03 MOVAPS XMM0,xmmword ptr [EDX + 0x30] */
        uint32_t s0_ = rd32((c->r[2] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[2] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[2] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[2] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007edb07 SUBPS XMM0,XMM1 */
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
    {   /* 007edb0a MOVAPS XMM4,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 007edb0d SHUFPS XMM4,XMM3,0x44 */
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
    {   /* 007edb11 MOVAPS XMM7,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 007edb14 MOVAPS XMM1,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007edb17 SHUFPS XMM1,XMM5,0x44 */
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
    {   /* 007edb1b SHUFPS XMM7,XMM3,0xee */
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
    {   /* 007edb1f SHUFPS XMM2,XMM5,0xee */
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
    {   /* 007edb23 MOVAPS XMM5,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 007edb26 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 007edb2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edb2b ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 007edb2e MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007edb31 SHUFPS XMM3,XMM0,0x55 */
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
    {   /* 007edb35 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edb36 SHUFPS XMM5,XMM4,0xdd */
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
    {   /* 007edb3a MULPS XMM5,XMM3 */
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
    {   /* 007edb3d SHUFPS XMM1,XMM4,0x88 */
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
    {   /* 007edb41 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[1] = (c->r[6] + 0x10u);  /* 007edb44 LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 007edb47 MOVAPS XMM6,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007edb4a SHUFPS XMM3,XMM0,0x0 */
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
    {   /* 007edb4e MULPS XMM1,XMM3 */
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
    {   /* 007edb51 SHUFPS XMM6,XMM0,0xaa */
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
    {   /* 007edb55 SHUFPS XMM2,XMM7,0x88 */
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
    {   /* 007edb59 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 007edb5a LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 007edb5e MULPS XMM2,XMM6 */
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
    {   /* 007edb61 ADDPS XMM1,XMM5 */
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
    {   /* 007edb64 ADDPS XMM1,XMM2 */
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
    {   /* 007edb67 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edb68 MOVAPS xmmword ptr [ESP + 0x20],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 007edb6d CALL 0x7a6070 */
        c->r[4] -= 4; wr32(c->r[4], 0x7edb72u);
        recomp_call(c, 0x7a6070u);
    }
    c->eip = 0x7edb6du; recomp_jump(c, 0x7edb72u); return;
}
__attribute__((noinline)) void fn_007edb72(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xcu)));  /* 007edb72 FLD float ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007edb75 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 007edb79 FADD float ptr [EAX + 0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007edb7c ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007edb7f FCOMP float ptr [ESP + 0x30] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x30u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007edb83 FNSTSW AX */
    {   /* 007edb85 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7edb88u; recomp_jump(c, 0x7edb94u); return; }  /* 007edb88 JNE 0x7edb94 */
    c->eip = 0x7edb88u; recomp_jump(c, 0x7edb8au); return;
}
__attribute__((noinline)) void fn_007edb8a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007edb8a MOV ECX,dword ptr [EBP + 0x14] */
    c->r[2] = rd32(c->r[1]);  /* 007edb8d MOV EDX,dword ptr [ECX] */
    {   /* 007edb8f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edb90 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edb91 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7edb94u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7edb91u; recomp_jump(c, 0x7edb94u); return;
}
__attribute__((noinline)) void fn_007edb94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007edb94 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007edb9b MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007edba1 MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007edba4 MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007edbaa CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7edbb0u; recomp_jump(c, 0x7edbd6u); return; }  /* 007edbb0 JAE 0x7edbd6 */
    c->eip = 0x7edbb0u; recomp_jump(c, 0x7edbb2u); return;
}
__attribute__((noinline)) void fn_007edbb2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007edbb2 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007edbb4 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007edbba MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7edbc0u); return;  /* 007edbc0 RDTSC */
    c->eip = 0x7edbc0u; recomp_jump(c, 0x7edbc2u); return;
}
__attribute__((noinline)) void fn_007edbc2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007edbc2 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007edbc6 MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007edbca MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007edbcd ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007edbd0 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7edbd0u; recomp_jump(c, 0x7edbd6u); return;
}
__attribute__((noinline)) void fn_007edbd6(X86 *RECOMP_CTX c) {
    {   /* 007edbd6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007edbd7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007edbd8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007edbd9 MOV ESP,EBP */
    {   /* 007edbdb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007edbdc RET 0x10 */
}
__attribute__((noinline)) void fn_007edbe0(X86 *RECOMP_CTX c) {
    {   /* 007edbe0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007edbe1 MOV EBP,ESP */
    {   /* 007edbe3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007edbe6 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007edbe9 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007edbf0 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007edbf6 MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 007edbf9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edbfa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007edbfb MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007edc01 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edc02 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7edc08u; recomp_jump(c, 0x7edc2eu); return; }  /* 007edc08 JAE 0x7edc2e */
    c->eip = 0x7edc08u; recomp_jump(c, 0x7edc0au); return;
}
__attribute__((noinline)) void fn_007edc0a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007edc0a MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007edc0c MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4d988u));  /* 007edc12 MOV dword ptr [ECX],0xa4d988 */
    reob_stop(c,6u,0x7edc18u); return;  /* 007edc18 RDTSC */
    c->eip = 0x7edc18u; recomp_jump(c, 0x7edc1au); return;
}
__attribute__((noinline)) void fn_007edc1a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007edc1a MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007edc1e MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007edc22 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007edc25 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007edc28 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7edc28u; recomp_jump(c, 0x7edc2eu); return;
}
__attribute__((noinline)) void fn_007edc2e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 007edc2e MOV EDX,dword ptr [EBP + 0xc] */
    c->r[6] = rd32(c->r[2]);  /* 007edc31 MOV ESI,dword ptr [EDX] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 007edc33 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32(c->r[3]);  /* 007edc36 MOV ECX,dword ptr [EBX] */
    c->r[0] = (c->r[4] + 0x10u);  /* 007edc38 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007edc3c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x10u);  /* 007edc3d LEA EDI,dword ptr [ESI + 0x10] */
    {   /* 007edc40 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 007edc41 MOV dword ptr [ESP + 0x14],ECX */
    {   /* 007edc45 CALL 0x7a5d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7edc4au);
        recomp_call(c, 0x7a5d60u);
    }
    c->eip = 0x7edc45u; recomp_jump(c, 0x7edc4au); return;
}
__attribute__((noinline)) void fn_007edc4a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 007edc4a MOV ECX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 007edc4d MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 007edc50 MOVAPS XMM3,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007edc54 MOVAPS XMM1,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[2] = rd32((c->r[3] + 0x8u));  /* 007edc58 MOV EDX,dword ptr [EBX + 0x8] */
    {   /* 007edc5b MOVAPS XMM0,xmmword ptr [EDX + 0x30] */
        uint32_t s0_ = rd32((c->r[2] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[2] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[2] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[2] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007edc5f MOVAPS XMM2,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007edc62 MOVAPS XMM5,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007edc66 SUBPS XMM0,XMM1 */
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
    {   /* 007edc69 MOVAPS XMM4,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 007edc6c SHUFPS XMM4,XMM3,0x44 */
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
    {   /* 007edc70 MOVAPS XMM7,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 007edc73 MOVAPS XMM1,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007edc76 SHUFPS XMM1,XMM5,0x44 */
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
    {   /* 007edc7a SHUFPS XMM7,XMM3,0xee */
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
    {   /* 007edc7e SHUFPS XMM2,XMM5,0xee */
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
    {   /* 007edc82 MOVAPS XMM5,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x38u);  /* 007edc85 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 007edc89 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edc8a MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007edc8d SHUFPS XMM3,XMM0,0x55 */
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
    {   /* 007edc91 SHUFPS XMM5,XMM4,0xdd */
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
    {   /* 007edc95 MULPS XMM5,XMM3 */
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
    c->r[1] = (c->r[4] + 0x1cu);  /* 007edc98 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 007edc9c SHUFPS XMM1,XMM4,0x88 */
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
    {   /* 007edca0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edca1 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007edca4 MOVAPS XMM6,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007edca7 SHUFPS XMM3,XMM0,0x0 */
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
    {   /* 007edcab MULPS XMM1,XMM3 */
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
    {   /* 007edcae SHUFPS XMM6,XMM0,0xaa */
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
    {   /* 007edcb2 SHUFPS XMM2,XMM7,0x88 */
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
    c->r[2] = (c->r[4] + 0x30u);  /* 007edcb6 LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 007edcba MULPS XMM2,XMM6 */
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
    {   /* 007edcbd ADDPS XMM1,XMM5 */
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
    {   /* 007edcc0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edcc1 ADDPS XMM1,XMM2 */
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
    {   /* 007edcc4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edcc5 MOVAPS xmmword ptr [ESP + 0x38],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x38u) + 0u, s0_);
        wr32((c->r[4] + 0x38u) + 4u, s1_);
        wr32((c->r[4] + 0x38u) + 8u, s2_);
        wr32((c->r[4] + 0x38u) + 12u, s3_);
    }
    {   /* 007edcca CALL 0x7a6070 */
        c->r[4] -= 4; wr32(c->r[4], 0x7edccfu);
        recomp_call(c, 0x7a6070u);
    }
    c->eip = 0x7edccau; recomp_jump(c, 0x7edccfu); return;
}
__attribute__((noinline)) void fn_007edccf(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xcu)));  /* 007edccf FLD float ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 007edcd2 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 007edcd6 FADD float ptr [EAX + 0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007edcd9 ADD ESP,0x18 */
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
    {   /* 007edcdc FCOMP float ptr [ESP + 0x40] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x40u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007edce0 FNSTSW AX */
    {   /* 007edce2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7edce5u; recomp_jump(c, 0x7edcf4u); return; }  /* 007edce5 JNE 0x7edcf4 */
    c->eip = 0x7edce5u; recomp_jump(c, 0x7edce7u); return;
}
__attribute__((noinline)) void fn_007edce7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007edce7 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007edcea MOV ECX,dword ptr [EBP + 0x14] */
    c->r[2] = rd32(c->r[1]);  /* 007edced MOV EDX,dword ptr [ECX] */
    {   /* 007edcef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edcf0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edcf1 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7edcf4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7edcf1u; recomp_jump(c, 0x7edcf4u); return;
}
__attribute__((noinline)) void fn_007edcf4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007edcf4 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007edcfb MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007edd01 MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007edd04 MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007edd0a CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7edd10u; recomp_jump(c, 0x7edd36u); return; }  /* 007edd10 JAE 0x7edd36 */
    c->eip = 0x7edd10u; recomp_jump(c, 0x7edd12u); return;
}
__attribute__((noinline)) void fn_007edd12(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007edd12 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007edd14 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007edd1a MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7edd20u); return;  /* 007edd20 RDTSC */
    c->eip = 0x7edd20u; recomp_jump(c, 0x7edd22u); return;
}
__attribute__((noinline)) void fn_007edd22(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007edd22 MOV dword ptr [ESP + 0xc],EAX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 007edd26 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007edd2a MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007edd2d ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007edd30 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7edd30u; recomp_jump(c, 0x7edd36u); return;
}
__attribute__((noinline)) void fn_007edd36(X86 *RECOMP_CTX c) {
    {   /* 007edd36 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007edd37 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007edd38 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007edd39 MOV ESP,EBP */
    {   /* 007edd3b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007edd3c RET */
}
__attribute__((noinline)) void fn_007edd40(X86 *RECOMP_CTX c) {
    {   /* 007edd40 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007edd43 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007edd47 MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007edd4b MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = c->r[4];  /* 007edd4f LEA EDX,dword ptr [ESP] */
    {   /* 007edd52 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 007edd53 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 007edd57 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007edd58 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 007edd5c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edd5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 007edd5e MOV byte ptr [ESP + 0x14],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5d0u));  /* 007edd63 MOV dword ptr [ESP + 0x10],0xa4d5d0 */
    {   /* 007edd6b CALL 0x7eda90 */
        c->r[4] -= 4; wr32(c->r[4], 0x7edd70u);
        recomp_call(c, 0x7eda90u);
    }
    c->eip = 0x7edd6bu; recomp_jump(c, 0x7edd70u); return;
}
__attribute__((noinline)) void fn_007edd70(X86 *RECOMP_CTX c) {
    {   /* 007edd70 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007edd73 RET 0x10 */
}
__attribute__((noinline)) void fn_007edd80(X86 *RECOMP_CTX c) {
    {   /* 007edd80 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007edd83 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007edd87 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[4];  /* 007edd8b LEA ECX,dword ptr [ESP] */
    {   /* 007edd8e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007edd8f MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007edd93 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007edd97 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007edd9b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edd9c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edd9d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 007edd9e MOV byte ptr [ESP + 0x14],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5d0u));  /* 007edda3 MOV dword ptr [ESP + 0x10],0xa4d5d0 */
    {   /* 007eddab CALL 0x7edbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eddb0u);
        recomp_call(c, 0x7edbe0u);
    }
    c->eip = 0x7eddabu; recomp_jump(c, 0x7eddb0u); return;
}
__attribute__((noinline)) void fn_007eddb0(X86 *RECOMP_CTX c) {
    {   /* 007eddb0 ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007eddb3 RET */
}
__attribute__((noinline)) void fn_007eddc0(X86 *RECOMP_CTX c) {
    {   /* 007eddc0 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007eddc3 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007eddc7 MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007eddcb MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = c->r[4];  /* 007eddcf LEA EDX,dword ptr [ESP] */
    {   /* 007eddd2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 007eddd3 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 007eddd7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007eddd8 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 007edddc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edddd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7f7fffffu));  /* 007eddde MOV dword ptr [ESP + 0x14],0x7f7fffff */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5c0u));  /* 007edde6 MOV dword ptr [ESP + 0x10],0xa4d5c0 */
    {   /* 007eddee CALL 0x7ed730 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eddf3u);
        recomp_call(c, 0x7ed730u);
    }
    c->eip = 0x7eddeeu; recomp_jump(c, 0x7eddf3u); return;
}
__attribute__((noinline)) void fn_007eddf3(X86 *RECOMP_CTX c) {
    {   /* 007eddf3 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007eddf6 RET 0x10 */
}
__attribute__((noinline)) void fn_007ede00(X86 *RECOMP_CTX c) {
    {   /* 007ede00 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ede03 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007ede07 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[4];  /* 007ede0b LEA ECX,dword ptr [ESP] */
    {   /* 007ede0e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007ede0f MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007ede13 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007ede17 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007ede1b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ede1c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ede1d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7f7fffffu));  /* 007ede1e MOV dword ptr [ESP + 0x14],0x7f7fffff */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5c0u));  /* 007ede26 MOV dword ptr [ESP + 0x10],0xa4d5c0 */
    {   /* 007ede2e CALL 0x7ed8d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ede33u);
        recomp_call(c, 0x7ed8d0u);
    }
    c->eip = 0x7ede2eu; recomp_jump(c, 0x7ede33u); return;
}
__attribute__((noinline)) void fn_007ede33(X86 *RECOMP_CTX c) {
    {   /* 007ede33 ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ede36 RET */
}
__attribute__((noinline)) void fn_007ede40(X86 *RECOMP_CTX c) {
    {   /* 007ede40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ede41 MOV EBP,ESP */
    {   /* 007ede43 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ede46 SUB ESP,0x18 */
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
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 007ede49 MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 007ede4c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ede4d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x14u));  /* 007ede4e MOV EDI,dword ptr [EBP + 0x14] */
    c->r[0] = rd32((c->r[7] + 0x3034u));  /* 007ede51 MOV EAX,dword ptr [EDI + 0x3034] */
    c->r[6] = rd32(c->r[7]);  /* 007ede57 MOV ESI,dword ptr [EDI] */
    {   /* 007ede59 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ede5a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 007ede5b MOV EDX,dword ptr [EBP + 0xc] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 007ede5e MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ede62 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007ede65 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ede66 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ede67 CALL 0x7ed540 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ede6cu);
        recomp_call(c, 0x7ed540u);
    }
    c->eip = 0x7ede67u; recomp_jump(c, 0x7ede6cu); return;
}
__attribute__((noinline)) void fn_007ede6c(X86 *RECOMP_CTX c) {
    {   /* 007ede6c CMP ESI,dword ptr [EDI] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ede6eu; recomp_jump(c, 0x7edeb1u); return; }  /* 007ede6e JAE 0x7edeb1 */
    c->eip = 0x7ede6eu; recomp_jump(c, 0x7ede70u); return;
}
__attribute__((noinline)) void fn_007ede70(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 007ede70 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007ede74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007ede75 MOV ECX,ESI */
    {   /* 007ede77 CALL 0x7e8df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ede7cu);
        recomp_call(c, 0x7e8df0u);
    }
    c->eip = 0x7ede77u; recomp_jump(c, 0x7ede7cu); return;
}
__attribute__((noinline)) void fn_007ede7c(X86 *RECOMP_CTX c) {
    {   /* 007ede7c MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ede7f MOVAPS XMM1,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ede83 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ede86 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007ede8a MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ede8d MULPS XMM2,XMM1 */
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
    {   /* 007ede90 ADDPS XMM0,XMM2 */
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
    {   /* 007ede93 MOVAPS xmmword ptr [ESI],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[6] + 0u, s0_);
        wr32(c->r[6] + 4u, s1_);
        wr32(c->r[6] + 8u, s2_);
        wr32(c->r[6] + 12u, s3_);
    }
    {   /* 007ede96 MOVAPS XMM1,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ede9a MOVAPS XMM0,xmmword ptr [0xa4d650] */
        uint32_t s0_ = rd32(0xa4d650u + 0u);
        uint32_t s1_ = rd32(0xa4d650u + 4u);
        uint32_t s2_ = rd32(0xa4d650u + 8u);
        uint32_t s3_ = rd32(0xa4d650u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007edea1 XORPS XMM1,XMM0 */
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
    {   /* 007edea4 MOVAPS xmmword ptr [ESI + 0x10],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[6] + 0x10u) + 0u, s0_);
        wr32((c->r[6] + 0x10u) + 4u, s1_);
        wr32((c->r[6] + 0x10u) + 8u, s2_);
        wr32((c->r[6] + 0x10u) + 12u, s3_);
    }
    c->r[0] = rd32(c->r[7]);  /* 007edea8 MOV EAX,dword ptr [EDI] */
    {   /* 007edeaa ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 007edead CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7edeafu; recomp_jump(c, 0x7ede70u); return; }  /* 007edeaf JB 0x7ede70 */
    c->eip = 0x7edeafu; recomp_jump(c, 0x7edeb1u); return;
}
__attribute__((noinline)) void fn_007edeb1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x3034u)));  /* 007edeb1 FLD float ptr [EDI + 0x3034] */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 007edeb7 FLD float ptr [ESP + 0xc] */
    {   /* 007edebb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007edebd FNSTSW AX */
    {   /* 007edebf TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x7edec2u; recomp_jump(c, 0x7eded6u); return; }  /* 007edec2 JNP 0x7eded6 */
    c->eip = 0x7edec2u; recomp_jump(c, 0x7edec4u); return;
}
__attribute__((noinline)) void fn_007edec4(X86 *RECOMP_CTX c) {
    {   /* 007edec4 MOVAPS XMM0,xmmword ptr [0xa4d650] */
        uint32_t s0_ = rd32(0xa4d650u + 0u);
        uint32_t s1_ = rd32(0xa4d650u + 4u);
        uint32_t s2_ = rd32(0xa4d650u + 8u);
        uint32_t s3_ = rd32(0xa4d650u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007edecb MOVAPS XMM1,xmmword ptr [EDI + 0x20] */
        uint32_t s0_ = rd32((c->r[7] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007edecf XORPS XMM1,XMM0 */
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
    {   /* 007eded2 MOVAPS xmmword ptr [EDI + 0x20],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[7] + 0x20u) + 0u, s0_);
        wr32((c->r[7] + 0x20u) + 4u, s1_);
        wr32((c->r[7] + 0x20u) + 8u, s2_);
        wr32((c->r[7] + 0x20u) + 12u, s3_);
    }
    c->eip = 0x7eded2u; recomp_jump(c, 0x7eded6u); return;
}
__attribute__((noinline)) void fn_007eded6(X86 *RECOMP_CTX c) {
    {   /* 007eded6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007eded7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 007eded8 MOV ESP,EBP */
    {   /* 007ededa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ededb RET 0x10 */
}
__attribute__((noinline)) void fn_007edee0(X86 *RECOMP_CTX c) {
    {   /* 007edee0 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007edee5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007edee6 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa01ce4u));  /* 007edee8 MOV dword ptr [ESI],0xa01ce4 */
    if (c->eflags_zf) { c->eip = 0x7edeeeu; recomp_jump(c, 0x7edf03u); return; }  /* 007edeee JE 0x7edf03 */
    c->eip = 0x7edeeeu; recomp_jump(c, 0x7edef0u); return;
}
__attribute__((noinline)) void fn_007edef0(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x4u)));  /* 007edef0 MOVZX EDX,word ptr [ESI + 0x4] */
    c->r[1] = rd32(0xb49468u);  /* 007edef4 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 007edefa MOV EAX,dword ptr [ECX] */
    {   /* 007edefc PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edefe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edeff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edf00 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x7edf03u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7edf00u; recomp_jump(c, 0x7edf03u); return;
}
__attribute__((noinline)) void fn_007edf03(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007edf03 MOV EAX,ESI */
    {   /* 007edf05 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007edf06 RET 0x4 */
}
__attribute__((noinline)) void fn_007edf10(X86 *RECOMP_CTX c) {
    {   /* 007edf10 SUB ESP,0x18 */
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
    {   /* 007edf13 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 007edf14 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 007edf18 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edf1a PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 007edf1c LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 007edf20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007edf21 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x7ed4e0u));  /* 007edf23 MOV dword ptr [ESP + 0x10],0x7ed4e0 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7edd80u));  /* 007edf2b MOV dword ptr [ESP + 0x14],0x7edd80 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x7ede00u));  /* 007edf33 MOV dword ptr [ESP + 0x18],0x7ede00 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x7eb100u));  /* 007edf3b MOV dword ptr [ESP + 0x1c],0x7eb100 */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 007edf43 MOV byte ptr [ESP + 0x20],0x1 */
    wr8((c->r[4] + 0x21u), (uint8_t)(0x0u));  /* 007edf48 MOV byte ptr [ESP + 0x21],0x0 */
    {   /* 007edf4d CALL 0x7c4050 */
        c->r[4] -= 4; wr32(c->r[4], 0x7edf52u);
        recomp_call(c, 0x7c4050u);
    }
    c->eip = 0x7edf4du; recomp_jump(c, 0x7edf52u); return;
}
__attribute__((noinline)) void fn_007edf52(X86 *RECOMP_CTX c) {
    {   /* 007edf52 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edf54 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 007edf56 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 007edf5a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007edf5b MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x7ed490u));  /* 007edf5d MOV dword ptr [ESP + 0x10],0x7ed490 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7edbe0u));  /* 007edf65 MOV dword ptr [ESP + 0x14],0x7edbe0 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x7ed8d0u));  /* 007edf6d MOV dword ptr [ESP + 0x18],0x7ed8d0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x828b70u));  /* 007edf75 MOV dword ptr [ESP + 0x1c],0x828b70 */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x0u));  /* 007edf7d MOV byte ptr [ESP + 0x20],0x0 */
    wr8((c->r[4] + 0x21u), (uint8_t)(0x0u));  /* 007edf82 MOV byte ptr [ESP + 0x21],0x0 */
    {   /* 007edf87 CALL 0x7c4050 */
        c->r[4] -= 4; wr32(c->r[4], 0x7edf8cu);
        recomp_call(c, 0x7c4050u);
    }
    c->eip = 0x7edf87u; recomp_jump(c, 0x7edf8cu); return;
}
__attribute__((noinline)) void fn_007edf8c(X86 *RECOMP_CTX c) {
    {   /* 007edf8c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007edf8d ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007edf90 RET */
}
__attribute__((noinline)) void fn_007edfa0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 007edfa0 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 007edfa6 MOV EAX,dword ptr [ECX] */
    {   /* 007edfa8 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edfaa PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edfac CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7edfafu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7edfacu; recomp_jump(c, 0x7edfafu); return;
}
__attribute__((noinline)) void fn_007edfaf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007edfaf MOV ECX,dword ptr [ESP + 0x10] */
    wr16((c->r[0] + 0x4u), (uint16_t)(0x10u));  /* 007edfb3 MOV word ptr [EAX + 0x4],0x10 */
    wr16((c->r[0] + 0x6u), (uint16_t)(0x1u));  /* 007edfb9 MOV word ptr [EAX + 0x6],0x1 */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 007edfbf MOV dword ptr [EAX + 0x8],ECX */
    wr32(c->r[0], (uint32_t)(0xa4d99cu));  /* 007edfc2 MOV dword ptr [EAX],0xa4d99c */
    wr16((c->r[0] + 0xcu), (uint16_t)(0xffffu));  /* 007edfc8 MOV word ptr [EAX + 0xc],0xffff */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007edfce RET */
}
__attribute__((noinline)) void fn_007edfd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 007edfd0 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 007edfd6 MOV EAX,dword ptr [ECX] */
    {   /* 007edfd8 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edfda PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007edfdc CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7edfdfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7edfdcu; recomp_jump(c, 0x7edfdfu); return;
}
__attribute__((noinline)) void fn_007edfdf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007edfdf MOV ECX,dword ptr [ESP + 0x10] */
    wr16((c->r[0] + 0x4u), (uint16_t)(0x10u));  /* 007edfe3 MOV word ptr [EAX + 0x4],0x10 */
    wr16((c->r[0] + 0x6u), (uint16_t)(0x1u));  /* 007edfe9 MOV word ptr [EAX + 0x6],0x1 */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 007edfef MOV dword ptr [EAX + 0x8],ECX */
    wr16((c->r[0] + 0xcu), (uint16_t)(0xffffu));  /* 007edff2 MOV word ptr [EAX + 0xc],0xffff */
    wr32(c->r[0], (uint32_t)(0xa4d9d0u));  /* 007edff8 MOV dword ptr [EAX],0xa4d9d0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007edffe RET */
}
__attribute__((noinline)) void fn_007ee000(X86 *RECOMP_CTX c) {
    {   /* 007ee000 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ee001 MOV EBP,ESP */
    {   /* 007ee003 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ee006 SUB ESP,0x54 */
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
    c->r[2] = rd32(0xb54440u);  /* 007ee009 MOV EDX,dword ptr [0xb54440] */
    {   /* 007ee00f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 007ee010 MOV dword ptr [ESP + 0xc],ECX */
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ee014 MOV ECX,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ee01b MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 007ee01e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ee01f MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ee025 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee026 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ee02cu; recomp_jump(c, 0x7ee052u); return; }  /* 007ee02c JAE 0x7ee052 */
    c->eip = 0x7ee02cu; recomp_jump(c, 0x7ee02eu); return;
}
__attribute__((noinline)) void fn_007ee02e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ee02e MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ee030 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4da04u));  /* 007ee036 MOV dword ptr [ECX],0xa4da04 */
    reob_stop(c,6u,0x7ee03cu); return;  /* 007ee03c RDTSC */
    c->eip = 0x7ee03cu; recomp_jump(c, 0x7ee03eu); return;
}
__attribute__((noinline)) void fn_007ee03e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007ee03e MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007ee042 MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ee046 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ee049 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ee04c MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ee04cu; recomp_jump(c, 0x7ee052u); return;
}
__attribute__((noinline)) void fn_007ee052(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ee052 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ee055 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32(c->r[0]);  /* 007ee058 MOV EDX,dword ptr [EAX] */
    c->r[6] = rd32(c->r[1]);  /* 007ee05a MOV ESI,dword ptr [ECX] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 007ee05c MOV ECX,dword ptr [EBP + 0xc] */
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 007ee05f MOV EDI,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 007ee062 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[3] = rd32(c->r[1]);  /* 007ee065 MOV EBX,dword ptr [ECX] */
    {   /* 007ee067 MOVAPS XMM1,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee06a MOVAPS XMM2,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ee06e MOVAPS XMM3,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ee072 MOVAPS XMM4,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    c->r[1] = (c->r[3] + 0x10u);  /* 007ee076 LEA ECX,dword ptr [EBX + 0x10] */
    c->r[0] = (c->r[4] + 0x40u);  /* 007ee079 LEA EAX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 007ee07d MOV dword ptr [ESP + 0x10],EDX */
    {   /* 007ee081 ADD EDI,0x30 */
        uint32_t a_ = c->r[7], b_ = 0x30u;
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
    {   /* 007ee084 SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[2] = 0x2u;  /* 007ee086 MOV EDX,0x2 */
    c->eip = 0x7ee08bu; recomp_jump(c, 0x7ee090u); return;  /* 007ee08b JMP 0x7ee090 */
}
__attribute__((noinline)) void fn_007ee090(X86 *RECOMP_CTX c) {
L_007ee090: ;
    {   /* 007ee090 MOVAPS XMM0,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee093 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee096 SHUFPS XMM5,XMM0,0xaa */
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
    {   /* 007ee09a MOVAPS XMM6,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007ee09d MULPS XMM6,XMM5 */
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
    {   /* 007ee0a0 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee0a3 SHUFPS XMM5,XMM0,0x55 */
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
    {   /* 007ee0a7 MOVAPS XMM7,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 007ee0aa MULPS XMM7,XMM5 */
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
    {   /* 007ee0ad MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee0b0 SHUFPS XMM5,XMM0,0x0 */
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
    {   /* 007ee0b4 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee0b7 MULPS XMM0,XMM5 */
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
    {   /* 007ee0ba ADDPS XMM6,XMM4 */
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
    {   /* 007ee0bd ADDPS XMM0,XMM7 */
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
    {   /* 007ee0c0 ADDPS XMM0,XMM6 */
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
    {   /* 007ee0c3 MOVAPS xmmword ptr [EAX + ECX*0x1],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + c->r[1]) + 0u, s0_);
        wr32((c->r[0] + c->r[1]) + 4u, s1_);
        wr32((c->r[0] + c->r[1]) + 8u, s2_);
        wr32((c->r[0] + c->r[1]) + 12u, s3_);
    }
    {   /* 007ee0c7 ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 007ee0ca DEC EDX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x007ee090u); }  /* 007ee0cb JNE 0x7ee090 */
    c->eip = 0x7ee0cbu; recomp_jump(c, 0x7ee0cdu); return;
}
__attribute__((noinline)) void fn_007ee0cd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x30u);  /* 007ee0cd LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 007ee0d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 007ee0d2 LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 007ee0d6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x48u);  /* 007ee0d7 LEA EDX,dword ptr [ESP + 0x48] */
    {   /* 007ee0db PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee0dc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee0dd CALL 0x7a5c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ee0e2u);
        recomp_call(c, 0x7a5c80u);
    }
    c->eip = 0x7ee0ddu; recomp_jump(c, 0x7ee0e2u); return;
}
__attribute__((noinline)) void fn_007ee0e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 007ee0e2 MOV EAX,dword ptr [ESP + 0x20] */
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 007ee0e6 FLD float ptr [EAX + 0xc] */
    {   /* 007ee0e9 MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee0ee FADD float ptr [EBX + 0xc] */
        double v_ = (double)rdf32((c->r[3] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 007ee0f1 MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 007ee0f4 MOVAPS XMM1,xmmword ptr [EDI] */
        uint32_t s0_ = rd32(c->r[7] + 0u);
        uint32_t s1_ = rd32(c->r[7] + 4u);
        uint32_t s2_ = rd32(c->r[7] + 8u);
        uint32_t s3_ = rd32(c->r[7] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee0f7 SUBPS XMM1,XMM0 */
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
    fpush_st(c, 0);  /* 007ee0fa FLD ST0 */
    {   /* 007ee0fc MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee0ff FADD float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007ee102 MULPS XMM0,XMM1 */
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
    {   /* 007ee105 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ee108 SHUFPS XMM2,XMM0,0x55 */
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
    fpush_st(c, 0);  /* 007ee10c FLD ST0 */
    {   /* 007ee10e MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007ee111 FMUL ST1 */
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 007ee113 ADDSS XMM2,XMM0 */
    {   /* 007ee117 SHUFPS XMM3,XMM0,0xaa */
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
    c->r[2] = (c->r[4] + 0x20u);  /* 007ee11b LEA EDX,dword ptr [ESP + 0x20] */
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 2));  /* 007ee11f ADDSS XMM3,XMM2 */
    wrf32(c->r[2], xmm_f32(c, 3));  /* 007ee123 MOVSS dword ptr [EDX],XMM3 */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 007ee127 FLD float ptr [ESP + 0x20] */
    {   /* 007ee12b FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 007ee12d ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee130 FNSTSW AX */
    fdrop(c);  /* 007ee132 FSTP ST0 */
    {   /* 007ee134 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ee137u; recomp_jump(c, 0x7ee2d9u); return; }  /* 007ee137 JE 0x7ee2d9 */
    c->eip = 0x7ee137u; recomp_jump(c, 0x7ee13du); return;
}
__attribute__((noinline)) void fn_007ee13d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 007ee13d FLD float ptr [ESP + 0x10] */
    {   /* 007ee141 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee147 FNSTSW AX */
    {   /* 007ee149 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ee14cu; recomp_jump(c, 0x7ee15du); return; }  /* 007ee14c JNE 0x7ee15d */
    c->eip = 0x7ee14cu; recomp_jump(c, 0x7ee14eu); return;
}
__attribute__((noinline)) void fn_007ee14e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 007ee14e FLD float ptr [ESP + 0x10] */
    {   /* 007ee152 MOVAPS xmmword ptr [ESI + 0x10],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[6] + 0x10u) + 0u, s0_);
        wr32((c->r[6] + 0x10u) + 4u, s1_);
        wr32((c->r[6] + 0x10u) + 8u, s2_);
        wr32((c->r[6] + 0x10u) + 12u, s3_);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007ee156 FSQRT */
    c->eip = 0x7ee158u; recomp_jump(c, 0x7ee1fbu); return;  /* 007ee158 JMP 0x7ee1fb */
}
__attribute__((noinline)) void fn_007ee15d(X86 *RECOMP_CTX c) {
    {   /* 007ee15d MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 007ee162 FLD float ptr [0xa60f94] */
    {   /* 007ee168 MOVAPS XMM1,xmmword ptr [ESP + 0x50] */
        uint32_t s0_ = rd32((c->r[4] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee16d SUBPS XMM1,XMM0 */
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
    {   /* 007ee170 MOVAPS xmmword ptr [ESP + 0x20],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 007ee175 FLD float ptr [ESP + 0x20] */
    fset(c, 0, fabs(ST(c, 0)));  /* 007ee179 FABS */
    {   /* 007ee17b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 007ee17d FLD float ptr [ESP + 0x24] */
    fset(c, 0, fabs(ST(c, 0)));  /* 007ee181 FABS */
    c->r[2] = 0x1u;  /* 007ee183 MOV EDX,0x1 */
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 007ee188 FST float ptr [ESP + 0x10] */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 007ee18c FLD float ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x2u));  /* 007ee190 MOV dword ptr [ESP + 0x1c],0x2 */
    fset(c, 0, fabs(ST(c, 0)));  /* 007ee198 FABS */
    {   /* 007ee19a FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ee19e FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee1a0 FNSTSW AX */
    {   /* 007ee1a2 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7ee1a5u; recomp_jump(c, 0x7ee1b4u); return; }  /* 007ee1a5 JP 0x7ee1b4 */
    c->eip = 0x7ee1a5u; recomp_jump(c, 0x7ee1a7u); return;
}
__attribute__((noinline)) void fn_007ee1a7(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007ee1a7 FSTP ST0 */
    {   /* 007ee1a9 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 007ee1ab FLD float ptr [ESP + 0x10] */
    c->r[1] = 0x1u;  /* 007ee1af MOV ECX,0x1 */
    c->eip = 0x7ee1afu; recomp_jump(c, 0x7ee1b4u); return;
}
__attribute__((noinline)) void fn_007ee1b4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ee1b4 FLD float ptr [ESP + 0x18] */
    {   /* 007ee1b8 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee1ba FNSTSW AX */
    fdrop(c);  /* 007ee1bc FSTP ST0 */
    {   /* 007ee1be TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7ee1c1u; recomp_jump(c, 0x7ee1ccu); return; }  /* 007ee1c1 JP 0x7ee1cc */
    c->eip = 0x7ee1c1u; recomp_jump(c, 0x7ee1c3u); return;
}
__attribute__((noinline)) void fn_007ee1c3(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 007ee1c3 MOV EAX,ECX */
    c->r[1] = 0x2u;  /* 007ee1c5 MOV ECX,0x2 */
    c->eip = 0x7ee1cau; recomp_jump(c, 0x7ee1d0u); return;  /* 007ee1ca JMP 0x7ee1d0 */
}
__attribute__((noinline)) void fn_007ee1cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ee1cc MOV EAX,dword ptr [ESP + 0x1c] */
    c->eip = 0x7ee1ccu; recomp_jump(c, 0x7ee1d0u); return;
}
__attribute__((noinline)) void fn_007ee1d0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + c->r[1] * 4u + 0x10u), (uint32_t)(0x0u));  /* 007ee1d0 MOV dword ptr [ESI + ECX*0x4 + 0x10],0x0 */
    c->r[1] = c->r[2] * 4u;  /* 007ee1d8 LEA ECX,dword ptr [EDX*0x4] */
    fpush(c, (double)rdf32((c->r[4] + c->r[1] + 0x20u)));  /* 007ee1df FLD float ptr [ESP + ECX*0x1 + 0x20] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 007ee1e3 SHL EAX,0x2 */
    c->r[2] = rd32((c->r[4] + c->r[0] + 0x20u));  /* 007ee1e6 MOV EDX,dword ptr [ESP + EAX*0x1 + 0x20] */
    fset(c, 0, -(ST(c, 0)));  /* 007ee1ea FCHS */
    wr32((c->r[6] + 0x1cu), (uint32_t)(0x0u));  /* 007ee1ec MOV dword ptr [ESI + 0x1c],0x0 */
    wr32((c->r[1] + c->r[6] + 0x10u), (uint32_t)(c->r[2]));  /* 007ee1f3 MOV dword ptr [ECX + ESI*0x1 + 0x10],EDX */
    {   /* 007ee1f7 FSTP float ptr [EAX + ESI*0x1 + 0x10] */
        wrf32((c->r[0] + c->r[6] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x7ee1f7u; recomp_jump(c, 0x7ee1fbu); return;
}
__attribute__((noinline)) void fn_007ee1fb(X86 *RECOMP_CTX c) {
    {   /* 007ee1fb MOVAPS XMM1,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee1ff MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee202 MULPS XMM0,XMM1 */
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
    {   /* 007ee205 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ee208 SHUFPS XMM2,XMM0,0x55 */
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
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 007ee20c ADDSS XMM2,XMM0 */
    {   /* 007ee210 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ee213 SHUFPS XMM3,XMM0,0xaa */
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
    {   /* 007ee217 MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 2));  /* 007ee21a ADDSS XMM0,XMM2 */
    {   /* 007ee21e MOVAPS xmmword ptr [ESP + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 007ee223 RSQRTSS XMM2,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[2][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0x20u), xmm_f32(c, 2));  /* 007ee227 MOVSS dword ptr [ESP + 0x20],XMM2 */
    {   /* 007ee22d MOVAPS XMM2,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 007ee232 MULSS XMM0,XMM2 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 007ee236 MULSS XMM0,XMM2 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x40400000u));  /* 007ee23a MOV dword ptr [ESP + 0x1c],0x40400000 */
    {   /* 007ee242 MOVSS XMM3,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 3, rdf32((c->r[4] + 0x1cu)));
        c->xmm[3][1] = 0u;
        c->xmm[3][2] = 0u;
        c->xmm[3][3] = 0u;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) - xmm_f32(c, 0));  /* 007ee248 SUBSS XMM3,XMM0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3f000000u));  /* 007ee24c MOV dword ptr [ESP + 0x1c],0x3f000000 */
    {   /* 007ee254 MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 007ee25a MULSS XMM0,XMM2 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 3));  /* 007ee25e MULSS XMM0,XMM3 */
    {   /* 007ee262 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ee265 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007ee269 MULPS XMM2,XMM1 */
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
    {   /* 007ee26c MOVAPS xmmword ptr [ESI + 0x10],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[6] + 0x10u) + 0u, s0_);
        wr32((c->r[6] + 0x10u) + 4u, s1_);
        wr32((c->r[6] + 0x10u) + 8u, s2_);
        wr32((c->r[6] + 0x10u) + 12u, s3_);
    }
    fpush(c, (double)rdf32((c->r[3] + 0xcu)));  /* 007ee270 FLD float ptr [EBX + 0xc] */
    {   /* 007ee273 MOVAPS XMM1,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007ee277 FSUB ST1 */
    {   /* 007ee279 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ee27d MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007ee283 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ee286 SHUFPS XMM2,XMM0,0x0 */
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
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007ee28a FSUB ST1 */
    {   /* 007ee28c MOVAPS XMM0,xmmword ptr [EDI] */
        uint32_t s0_ = rd32(c->r[7] + 0u);
        uint32_t s1_ = rd32(c->r[7] + 4u);
        uint32_t s2_ = rd32(c->r[7] + 8u);
        uint32_t s3_ = rd32(c->r[7] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 007ee28f MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 007ee293 MULPS XMM2,XMM1 */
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
    {   /* 007ee296 ADDPS XMM0,XMM2 */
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
    {   /* 007ee299 MOVAPS xmmword ptr [ESI],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[6] + 0u, s0_);
        wr32(c->r[6] + 4u, s1_);
        wr32(c->r[6] + 8u, s2_);
        wr32(c->r[6] + 12u, s3_);
    }
    {   /* 007ee29c FSTP float ptr [ESI + 0x1c] */
        wrf32((c->r[6] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ee29f CMP word ptr [EDI + 0xc],0xffff */
        uint32_t ad_ = (c->r[7] + 0xcu);
        uint32_t a_ = rd16(ad_), b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fdrop(c);  /* 007ee2a5 FSTP ST0 */
    if (!c->eflags_zf) { c->eip = 0x7ee2a7u; recomp_jump(c, 0x7ee2c2u); return; }  /* 007ee2a7 JNE 0x7ee2c2 */
    c->eip = 0x7ee2a7u; recomp_jump(c, 0x7ee2a9u); return;
}
__attribute__((noinline)) void fn_007ee2a9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 007ee2a9 MOV EDX,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 007ee2ac MOV ECX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 007ee2af MOV EAX,dword ptr [ECX] */
    {   /* 007ee2b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee2b2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 007ee2b3 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 007ee2b6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 007ee2b7 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 007ee2ba PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee2bb CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ee2beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ee2bbu; recomp_jump(c, 0x7ee2beu); return;
}
__attribute__((noinline)) void fn_007ee2be(X86 *RECOMP_CTX c) {
    wr16((c->r[7] + 0xcu), (uint16_t)((uint16_t)c->r[0]));  /* 007ee2be MOV word ptr [EDI + 0xc],AX */
    c->eip = 0x7ee2beu; recomp_jump(c, 0x7ee2c2u); return;
}
__attribute__((noinline)) void fn_007ee2c2(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[7] + 0xcu))) & 0xffffu);  /* 007ee2c2 MOV DI,word ptr [EDI + 0xc] */
    {   /* 007ee2c6 CMP DI,0xffff */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ee2cbu; recomp_jump(c, 0x7ee2fau); return; }  /* 007ee2cb JE 0x7ee2fa */
    c->eip = 0x7ee2cbu; recomp_jump(c, 0x7ee2cdu); return;
}
__attribute__((noinline)) void fn_007ee2cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 007ee2cd MOV EAX,dword ptr [EBP + 0x14] */
    wr16((c->r[6] + 0x20u), (uint16_t)((uint16_t)c->r[7]));  /* 007ee2d0 MOV word ptr [ESI + 0x20],DI */
    {   /* 007ee2d4 ADD dword ptr [EAX],0x30 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd32(ad_), b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7ee2d7u; recomp_jump(c, 0x7ee2fau); return;  /* 007ee2d7 JMP 0x7ee2fa */
}
__attribute__((noinline)) void fn_007ee2d9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 007ee2d9 MOV ESI,dword ptr [ESP + 0x14] */
    fdrop(c);  /* 007ee2dd FSTP ST0 */
    {   /* 007ee2df XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 007ee2e1 MOV AX,word ptr [ESI + 0xc] */
    {   /* 007ee2e5 CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ee2e9u; recomp_jump(c, 0x7ee2fau); return; }  /* 007ee2e9 JE 0x7ee2fa */
    c->eip = 0x7ee2e9u; recomp_jump(c, 0x7ee2ebu); return;
}
__attribute__((noinline)) void fn_007ee2eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007ee2eb MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 007ee2ee MOV EDX,dword ptr [ECX] */
    {   /* 007ee2f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee2f1 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ee2f4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ee2f1u; recomp_jump(c, 0x7ee2f4u); return;
}
__attribute__((noinline)) void fn_007ee2f4(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0xcu), (uint16_t)(0xffffu));  /* 007ee2f4 MOV word ptr [ESI + 0xc],0xffff */
    c->eip = 0x7ee2f4u; recomp_jump(c, 0x7ee2fau); return;
}
__attribute__((noinline)) void fn_007ee2fa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ee2fa MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ee301 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ee307 MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ee30a MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ee310 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ee316u; recomp_jump(c, 0x7ee33cu); return; }  /* 007ee316 JAE 0x7ee33c */
    c->eip = 0x7ee316u; recomp_jump(c, 0x7ee318u); return;
}
__attribute__((noinline)) void fn_007ee318(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ee318 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ee31a MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ee320 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ee326u); return;  /* 007ee326 RDTSC */
    c->eip = 0x7ee326u; recomp_jump(c, 0x7ee328u); return;
}
__attribute__((noinline)) void fn_007ee328(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007ee328 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ee32c MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ee330 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ee333 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ee336 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ee336u; recomp_jump(c, 0x7ee33cu); return;
}
__attribute__((noinline)) void fn_007ee33c(X86 *RECOMP_CTX c) {
    {   /* 007ee33c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ee33d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ee33e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ee33f MOV ESP,EBP */
    {   /* 007ee341 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ee342 RET 0x10 */
}
__attribute__((noinline)) void fn_007ee350(X86 *RECOMP_CTX c) {
    {   /* 007ee350 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ee351 MOV EBP,ESP */
    {   /* 007ee353 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ee356 SUB ESP,0x84 */
        uint32_t a_ = c->r[4], b_ = 0x84u;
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
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ee35c MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ee363 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ee369 MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 007ee36c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee36d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ee36e MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ee374 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee375 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ee37bu; recomp_jump(c, 0x7ee3a1u); return; }  /* 007ee37b JAE 0x7ee3a1 */
    c->eip = 0x7ee37bu; recomp_jump(c, 0x7ee37du); return;
}
__attribute__((noinline)) void fn_007ee37d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ee37d MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ee37f MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4da04u));  /* 007ee385 MOV dword ptr [ECX],0xa4da04 */
    reob_stop(c,6u,0x7ee38bu); return;  /* 007ee38b RDTSC */
    c->eip = 0x7ee38bu; recomp_jump(c, 0x7ee38du); return;
}
__attribute__((noinline)) void fn_007ee38d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007ee38d MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007ee391 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ee395 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ee398 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ee39b MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ee39bu; recomp_jump(c, 0x7ee3a1u); return;
}
__attribute__((noinline)) void fn_007ee3a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ee3a1 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 007ee3a4 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 007ee3a7 MOV ESI,dword ptr [EAX + 0x8] */
    c->r[7] = rd32(c->r[0]);  /* 007ee3aa MOV EDI,dword ptr [EAX] */
    c->r[3] = rd32(c->r[1]);  /* 007ee3ac MOV EBX,dword ptr [ECX] */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[0]));  /* 007ee3ae MOV dword ptr [ESP + 0x80],EAX */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 007ee3b5 MOV EAX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[1]));  /* 007ee3b8 MOV dword ptr [ESP + 0x84],ECX */
    {   /* 007ee3bf MOVAPS XMM1,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee3c2 MOVAPS XMM2,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ee3c6 MOVAPS XMM3,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ee3ca MOVAPS XMM4,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    c->r[1] = (c->r[3] + 0x10u);  /* 007ee3ce LEA ECX,dword ptr [EBX + 0x10] */
    c->r[0] = (c->r[4] + 0x40u);  /* 007ee3d1 LEA EAX,dword ptr [ESP + 0x40] */
    {   /* 007ee3d5 ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 007ee3d8 SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[2] = 0x2u;  /* 007ee3da MOV EDX,0x2 */
    ;  /* 007ee3df NOP */
    c->eip = 0x7ee3dfu; recomp_jump(c, 0x7ee3e0u); return;
}
__attribute__((noinline)) void fn_007ee3e0(X86 *RECOMP_CTX c) {
L_007ee3e0: ;
    {   /* 007ee3e0 MOVAPS XMM0,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee3e3 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee3e6 SHUFPS XMM5,XMM0,0xaa */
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
    {   /* 007ee3ea MOVAPS XMM6,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007ee3ed MULPS XMM6,XMM5 */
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
    {   /* 007ee3f0 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee3f3 SHUFPS XMM5,XMM0,0x55 */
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
    {   /* 007ee3f7 MOVAPS XMM7,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 007ee3fa MULPS XMM7,XMM5 */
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
    {   /* 007ee3fd MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee400 SHUFPS XMM5,XMM0,0x0 */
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
    {   /* 007ee404 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee407 MULPS XMM0,XMM5 */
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
    {   /* 007ee40a ADDPS XMM6,XMM4 */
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
    {   /* 007ee40d ADDPS XMM0,XMM7 */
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
    {   /* 007ee410 ADDPS XMM0,XMM6 */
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
    {   /* 007ee413 MOVAPS xmmword ptr [EAX + ECX*0x1],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + c->r[1]) + 0u, s0_);
        wr32((c->r[0] + c->r[1]) + 4u, s1_);
        wr32((c->r[0] + c->r[1]) + 8u, s2_);
        wr32((c->r[0] + c->r[1]) + 12u, s3_);
    }
    {   /* 007ee417 ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 007ee41a DEC EDX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x007ee3e0u); }  /* 007ee41b JNE 0x7ee3e0 */
    c->eip = 0x7ee41bu; recomp_jump(c, 0x7ee41du); return;
}
__attribute__((noinline)) void fn_007ee41d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x30u);  /* 007ee41d LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 007ee421 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x54u);  /* 007ee422 LEA EDX,dword ptr [ESP + 0x54] */
    {   /* 007ee426 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x48u);  /* 007ee427 LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 007ee42b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee42c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee42d CALL 0x7a5c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ee432u);
        recomp_call(c, 0x7a5c80u);
    }
    c->eip = 0x7ee42du; recomp_jump(c, 0x7ee432u); return;
}
__attribute__((noinline)) void fn_007ee432(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[7] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[3] + 0xcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007ee438 MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 007ee43d MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 007ee440 MOVAPS XMM2,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    fpush_st(c, 0);  /* 007ee443 FLD ST0 */
    {   /* 007ee445 SUBPS XMM2,XMM0 */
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
    {   /* 007ee448 FADD float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007ee44b MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee44e MULPS XMM0,XMM2 */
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
    {   /* 007ee451 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    fpush_st(c, 0);  /* 007ee454 FLD ST0 */
    {   /* 007ee456 SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 007ee45a MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007ee45d FMUL ST1 */
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 007ee45f ADDSS XMM1,XMM0 */
    {   /* 007ee463 SHUFPS XMM3,XMM0,0xaa */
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
    c->r[2] = (c->r[4] + 0x28u);  /* 007ee467 LEA EDX,dword ptr [ESP + 0x28] */
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 1));  /* 007ee46b ADDSS XMM3,XMM1 */
    wrf32(c->r[2], xmm_f32(c, 3));  /* 007ee46f MOVSS dword ptr [EDX],XMM3 */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 007ee473 FLD float ptr [ESP + 0x28] */
    {   /* 007ee477 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 007ee479 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee47c FNSTSW AX */
    fdrop(c);  /* 007ee47e FSTP ST0 */
    {   /* 007ee480 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ee483u; recomp_jump(c, 0x7ee5e9u); return; }  /* 007ee483 JE 0x7ee5e9 */
    c->eip = 0x7ee483u; recomp_jump(c, 0x7ee489u); return;
}
__attribute__((noinline)) void fn_007ee489(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ee489 FLD float ptr [ESP + 0x18] */
    {   /* 007ee48d FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee493 FNSTSW AX */
    {   /* 007ee495 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ee498u; recomp_jump(c, 0x7ee4a5u); return; }  /* 007ee498 JNE 0x7ee4a5 */
    c->eip = 0x7ee498u; recomp_jump(c, 0x7ee49au); return;
}
__attribute__((noinline)) void fn_007ee49a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ee49a FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007ee49e FSQRT */
    c->eip = 0x7ee4a0u; recomp_jump(c, 0x7ee536u); return;  /* 007ee4a0 JMP 0x7ee536 */
}
__attribute__((noinline)) void fn_007ee4a5(X86 *RECOMP_CTX c) {
    {   /* 007ee4a5 MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 007ee4aa FLD float ptr [0xa60f94] */
    {   /* 007ee4b0 MOVAPS XMM1,xmmword ptr [ESP + 0x50] */
        uint32_t s0_ = rd32((c->r[4] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee4b5 SUBPS XMM1,XMM0 */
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
    {   /* 007ee4b8 MOVAPS xmmword ptr [ESP + 0x20],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 007ee4bd FLD float ptr [ESP + 0x20] */
    fset(c, 0, fabs(ST(c, 0)));  /* 007ee4c1 FABS */
    {   /* 007ee4c3 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 007ee4c5 FLD float ptr [ESP + 0x24] */
    fset(c, 0, fabs(ST(c, 0)));  /* 007ee4c9 FABS */
    c->r[2] = 0x1u;  /* 007ee4cb MOV EDX,0x1 */
    wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));  /* 007ee4d0 FST float ptr [ESP + 0x18] */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 007ee4d4 FLD float ptr [ESP + 0x28] */
    c->r[7] = 0x2u;  /* 007ee4d8 MOV EDI,0x2 */
    fset(c, 0, fabs(ST(c, 0)));  /* 007ee4dd FABS */
    {   /* 007ee4df FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ee4e3 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee4e5 FNSTSW AX */
    {   /* 007ee4e7 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7ee4eau; recomp_jump(c, 0x7ee4f9u); return; }  /* 007ee4ea JP 0x7ee4f9 */
    c->eip = 0x7ee4eau; recomp_jump(c, 0x7ee4ecu); return;
}
__attribute__((noinline)) void fn_007ee4ec(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007ee4ec FSTP ST0 */
    {   /* 007ee4ee XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ee4f0 FLD float ptr [ESP + 0x18] */
    c->r[1] = 0x1u;  /* 007ee4f4 MOV ECX,0x1 */
    c->eip = 0x7ee4f4u; recomp_jump(c, 0x7ee4f9u); return;
}
__attribute__((noinline)) void fn_007ee4f9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 007ee4f9 FLD float ptr [ESP + 0x1c] */
    {   /* 007ee4fd FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee4ff FNSTSW AX */
    fdrop(c);  /* 007ee501 FSTP ST0 */
    {   /* 007ee503 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7ee506u; recomp_jump(c, 0x7ee50fu); return; }  /* 007ee506 JP 0x7ee50f */
    c->eip = 0x7ee506u; recomp_jump(c, 0x7ee508u); return;
}
__attribute__((noinline)) void fn_007ee508(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[1];  /* 007ee508 MOV EDI,ECX */
    c->r[1] = 0x2u;  /* 007ee50a MOV ECX,0x2 */
    c->eip = 0x7ee50au; recomp_jump(c, 0x7ee50fu); return;
}
__attribute__((noinline)) void fn_007ee50f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + c->r[2] * 4u + 0x20u)));  /* 007ee50f FLD float ptr [ESP + EDX*0x4 + 0x20] */
    c->r[0] = rd32((c->r[4] + c->r[7] * 4u + 0x20u));  /* 007ee513 MOV EAX,dword ptr [ESP + EDI*0x4 + 0x20] */
    wr32((c->r[4] + c->r[1] * 4u + 0x70u), (uint32_t)(0x0u));  /* 007ee517 MOV dword ptr [ESP + ECX*0x4 + 0x70],0x0 */
    fset(c, 0, -(ST(c, 0)));  /* 007ee51f FCHS */
    wr32((c->r[4] + 0x7cu), (uint32_t)(0x0u));  /* 007ee521 MOV dword ptr [ESP + 0x7c],0x0 */
    wr32((c->r[4] + c->r[2] * 4u + 0x70u), (uint32_t)(c->r[0]));  /* 007ee529 MOV dword ptr [ESP + EDX*0x4 + 0x70],EAX */
    {   /* 007ee52d FSTP float ptr [ESP + EDI*0x4 + 0x70] */
        wrf32((c->r[4] + c->r[7] * 4u + 0x70u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ee531 MOVAPS XMM2,xmmword ptr [ESP + 0x70] */
        uint32_t s0_ = rd32((c->r[4] + 0x70u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x70u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x70u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x70u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->eip = 0x7ee531u; recomp_jump(c, 0x7ee536u); return;
}
__attribute__((noinline)) void fn_007ee536(X86 *RECOMP_CTX c) {
    {   /* 007ee536 MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee539 MULPS XMM0,XMM2 */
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
    {   /* 007ee53c MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee53f SHUFPS XMM1,XMM0,0x55 */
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
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 007ee543 ADDSS XMM1,XMM0 */
    {   /* 007ee547 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ee54a SHUFPS XMM3,XMM0,0xaa */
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
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ee54e MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 007ee551 MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 1));  /* 007ee554 ADDSS XMM0,XMM1 */
    {   /* 007ee558 MOVAPS xmmword ptr [ESP + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 007ee55d RSQRTSS XMM1,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[1][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0x20u), xmm_f32(c, 1));  /* 007ee561 MOVSS dword ptr [ESP + 0x20],XMM1 */
    {   /* 007ee567 MOVAPS XMM1,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 007ee56c MULSS XMM0,XMM1 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 007ee570 MULSS XMM0,XMM1 */
    c->r[2] = rd32(c->r[1]);  /* 007ee574 MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x40400000u));  /* 007ee576 MOV dword ptr [ESP + 0x1c],0x40400000 */
    {   /* 007ee57e MOVSS XMM3,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 3, rdf32((c->r[4] + 0x1cu)));
        c->xmm[3][1] = 0u;
        c->xmm[3][2] = 0u;
        c->xmm[3][3] = 0u;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) - xmm_f32(c, 0));  /* 007ee584 SUBSS XMM3,XMM0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3f000000u));  /* 007ee588 MOV dword ptr [ESP + 0x1c],0x3f000000 */
    {   /* 007ee590 MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 007ee596 MULSS XMM0,XMM1 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 3));  /* 007ee59a MULSS XMM0,XMM3 */
    {   /* 007ee59e MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee5a1 SHUFPS XMM1,XMM0,0x0 */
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
    {   /* 007ee5a5 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee5a8 MULPS XMM0,XMM2 */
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
    {   /* 007ee5ab MOVAPS xmmword ptr [ESP + 0x70],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x70u) + 0u, s0_);
        wr32((c->r[4] + 0x70u) + 4u, s1_);
        wr32((c->r[4] + 0x70u) + 8u, s2_);
        wr32((c->r[4] + 0x70u) + 12u, s3_);
    }
    fpush(c, (double)rdf32((c->r[3] + 0xcu)));  /* 007ee5b0 FLD float ptr [EBX + 0xc] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007ee5b3 FSUB ST1 */
    c->r[0] = (c->r[4] + 0x60u);  /* 007ee5b5 LEA EAX,dword ptr [ESP + 0x60] */
    {   /* 007ee5b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee5ba FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ee5be MOVSS XMM1,dword ptr [ESP + 0x20] */
        xmm_set_f32(c, 1, rdf32((c->r[4] + 0x20u)));
        c->xmm[1][1] = 0u;
        c->xmm[1][2] = 0u;
        c->xmm[1][3] = 0u;
    }
    {   /* 007ee5c4 MOVAPS XMM2,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007ee5c7 FSUB ST1 */
    {   /* 007ee5c9 SHUFPS XMM2,XMM1,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007ee5cd MULPS XMM2,XMM0 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007ee5d0 MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee5d3 FSTP float ptr [ESP + 0x80] */
        wrf32((c->r[4] + 0x80u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ee5da ADDPS XMM0,XMM2 */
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
    {   /* 007ee5dd MOVAPS xmmword ptr [ESP + 0x64],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x64u) + 0u, s0_);
        wr32((c->r[4] + 0x64u) + 4u, s1_);
        wr32((c->r[4] + 0x64u) + 8u, s2_);
        wr32((c->r[4] + 0x64u) + 12u, s3_);
    }
    fdrop(c);  /* 007ee5e2 FSTP ST0 */
    {   /* 007ee5e4 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ee5e7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ee5e4u; recomp_jump(c, 0x7ee5e7u); return;
}
__attribute__((noinline)) void fn_007ee5e7(X86 *RECOMP_CTX c) {
    c->eip = 0x7ee5e7u; recomp_jump(c, 0x7ee5ebu); return;  /* 007ee5e7 JMP 0x7ee5eb */
}
__attribute__((noinline)) void fn_007ee5e9(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007ee5e9 FSTP ST0 */
    c->eip = 0x7ee5e9u; recomp_jump(c, 0x7ee5ebu); return;
}
__attribute__((noinline)) void fn_007ee5eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ee5eb MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ee5f2 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ee5f8 MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ee5fb MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ee601 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ee607u; recomp_jump(c, 0x7ee62du); return; }  /* 007ee607 JAE 0x7ee62d */
    c->eip = 0x7ee607u; recomp_jump(c, 0x7ee609u); return;
}
__attribute__((noinline)) void fn_007ee609(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ee609 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ee60b MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ee611 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ee617u); return;  /* 007ee617 RDTSC */
    c->eip = 0x7ee617u; recomp_jump(c, 0x7ee619u); return;
}
__attribute__((noinline)) void fn_007ee619(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007ee619 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 007ee61d MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ee621 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ee624 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ee627 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ee627u; recomp_jump(c, 0x7ee62du); return;
}
__attribute__((noinline)) void fn_007ee62d(X86 *RECOMP_CTX c) {
    {   /* 007ee62d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ee62e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ee62f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ee630 MOV ESP,EBP */
    {   /* 007ee632 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ee633 RET 0x10 */
}
__attribute__((noinline)) void fn_007ee640(X86 *RECOMP_CTX c) {
    {   /* 007ee640 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ee641 MOV EBP,ESP */
    {   /* 007ee643 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ee646 SUB ESP,0x84 */
        uint32_t a_ = c->r[4], b_ = 0x84u;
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
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ee64c MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ee653 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ee659 MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 007ee65c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee65d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ee65e MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ee664 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee665 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ee66bu; recomp_jump(c, 0x7ee691u); return; }  /* 007ee66b JAE 0x7ee691 */
    c->eip = 0x7ee66bu; recomp_jump(c, 0x7ee66du); return;
}
__attribute__((noinline)) void fn_007ee66d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ee66d MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ee66f MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4da04u));  /* 007ee675 MOV dword ptr [ECX],0xa4da04 */
    reob_stop(c,6u,0x7ee67bu); return;  /* 007ee67b RDTSC */
    c->eip = 0x7ee67bu; recomp_jump(c, 0x7ee67du); return;
}
__attribute__((noinline)) void fn_007ee67d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007ee67d MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007ee681 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ee685 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ee688 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ee68b MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ee68bu; recomp_jump(c, 0x7ee691u); return;
}
__attribute__((noinline)) void fn_007ee691(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ee691 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 007ee694 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 007ee697 MOV ESI,dword ptr [EAX + 0x8] */
    c->r[7] = rd32(c->r[0]);  /* 007ee69a MOV EDI,dword ptr [EAX] */
    c->r[3] = rd32(c->r[1]);  /* 007ee69c MOV EBX,dword ptr [ECX] */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[0]));  /* 007ee69e MOV dword ptr [ESP + 0x80],EAX */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 007ee6a5 MOV EAX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[1]));  /* 007ee6a8 MOV dword ptr [ESP + 0x84],ECX */
    {   /* 007ee6af MOVAPS XMM1,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee6b2 MOVAPS XMM2,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ee6b6 MOVAPS XMM3,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ee6ba MOVAPS XMM4,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    c->r[1] = (c->r[3] + 0x10u);  /* 007ee6be LEA ECX,dword ptr [EBX + 0x10] */
    c->r[0] = (c->r[4] + 0x40u);  /* 007ee6c1 LEA EAX,dword ptr [ESP + 0x40] */
    {   /* 007ee6c5 ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 007ee6c8 SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[2] = 0x2u;  /* 007ee6ca MOV EDX,0x2 */
    ;  /* 007ee6cf NOP */
    c->eip = 0x7ee6cfu; recomp_jump(c, 0x7ee6d0u); return;
}
__attribute__((noinline)) void fn_007ee6d0(X86 *RECOMP_CTX c) {
L_007ee6d0: ;
    {   /* 007ee6d0 MOVAPS XMM0,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee6d3 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee6d6 SHUFPS XMM5,XMM0,0xaa */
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
    {   /* 007ee6da MOVAPS XMM6,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007ee6dd MULPS XMM6,XMM5 */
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
    {   /* 007ee6e0 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee6e3 SHUFPS XMM5,XMM0,0x55 */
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
    {   /* 007ee6e7 MOVAPS XMM7,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 007ee6ea MULPS XMM7,XMM5 */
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
    {   /* 007ee6ed MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee6f0 SHUFPS XMM5,XMM0,0x0 */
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
    {   /* 007ee6f4 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee6f7 MULPS XMM0,XMM5 */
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
    {   /* 007ee6fa ADDPS XMM6,XMM4 */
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
    {   /* 007ee6fd ADDPS XMM0,XMM7 */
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
    {   /* 007ee700 ADDPS XMM0,XMM6 */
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
    {   /* 007ee703 MOVAPS xmmword ptr [EAX + ECX*0x1],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + c->r[1]) + 0u, s0_);
        wr32((c->r[0] + c->r[1]) + 4u, s1_);
        wr32((c->r[0] + c->r[1]) + 8u, s2_);
        wr32((c->r[0] + c->r[1]) + 12u, s3_);
    }
    {   /* 007ee707 ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 007ee70a DEC EDX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x007ee6d0u); }  /* 007ee70b JNE 0x7ee6d0 */
    c->eip = 0x7ee70bu; recomp_jump(c, 0x7ee70du); return;
}
__attribute__((noinline)) void fn_007ee70d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x30u);  /* 007ee70d LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 007ee711 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x54u);  /* 007ee712 LEA EDX,dword ptr [ESP + 0x54] */
    {   /* 007ee716 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x48u);  /* 007ee717 LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 007ee71b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee71c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee71d CALL 0x7a5c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ee722u);
        recomp_call(c, 0x7a5c80u);
    }
    c->eip = 0x7ee71du; recomp_jump(c, 0x7ee722u); return;
}
__attribute__((noinline)) void fn_007ee722(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[7] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[3] + 0xcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007ee728 MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 007ee72d MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 007ee730 MOVAPS XMM2,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    fpush_st(c, 0);  /* 007ee733 FLD ST0 */
    {   /* 007ee735 SUBPS XMM2,XMM0 */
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
    {   /* 007ee738 FADD float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007ee73b MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee73e MULPS XMM0,XMM2 */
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
    {   /* 007ee741 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    fpush_st(c, 0);  /* 007ee744 FLD ST0 */
    {   /* 007ee746 SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 007ee74a MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007ee74d FMUL ST1 */
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 007ee74f ADDSS XMM1,XMM0 */
    {   /* 007ee753 SHUFPS XMM3,XMM0,0xaa */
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
    c->r[2] = (c->r[4] + 0x28u);  /* 007ee757 LEA EDX,dword ptr [ESP + 0x28] */
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 1));  /* 007ee75b ADDSS XMM3,XMM1 */
    wrf32(c->r[2], xmm_f32(c, 3));  /* 007ee75f MOVSS dword ptr [EDX],XMM3 */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 007ee763 FLD float ptr [ESP + 0x28] */
    {   /* 007ee767 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 007ee769 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee76c FNSTSW AX */
    fdrop(c);  /* 007ee76e FSTP ST0 */
    {   /* 007ee770 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ee773u; recomp_jump(c, 0x7ee8d9u); return; }  /* 007ee773 JE 0x7ee8d9 */
    c->eip = 0x7ee773u; recomp_jump(c, 0x7ee779u); return;
}
__attribute__((noinline)) void fn_007ee779(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ee779 FLD float ptr [ESP + 0x18] */
    {   /* 007ee77d FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee783 FNSTSW AX */
    {   /* 007ee785 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ee788u; recomp_jump(c, 0x7ee795u); return; }  /* 007ee788 JNE 0x7ee795 */
    c->eip = 0x7ee788u; recomp_jump(c, 0x7ee78au); return;
}
__attribute__((noinline)) void fn_007ee78a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ee78a FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007ee78e FSQRT */
    c->eip = 0x7ee790u; recomp_jump(c, 0x7ee826u); return;  /* 007ee790 JMP 0x7ee826 */
}
__attribute__((noinline)) void fn_007ee795(X86 *RECOMP_CTX c) {
    {   /* 007ee795 MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 007ee79a FLD float ptr [0xa60f94] */
    {   /* 007ee7a0 MOVAPS XMM1,xmmword ptr [ESP + 0x50] */
        uint32_t s0_ = rd32((c->r[4] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x50u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee7a5 SUBPS XMM1,XMM0 */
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
    {   /* 007ee7a8 MOVAPS xmmword ptr [ESP + 0x20],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 007ee7ad FLD float ptr [ESP + 0x20] */
    fset(c, 0, fabs(ST(c, 0)));  /* 007ee7b1 FABS */
    {   /* 007ee7b3 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 007ee7b5 FLD float ptr [ESP + 0x24] */
    fset(c, 0, fabs(ST(c, 0)));  /* 007ee7b9 FABS */
    c->r[2] = 0x1u;  /* 007ee7bb MOV EDX,0x1 */
    wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));  /* 007ee7c0 FST float ptr [ESP + 0x18] */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 007ee7c4 FLD float ptr [ESP + 0x28] */
    c->r[7] = 0x2u;  /* 007ee7c8 MOV EDI,0x2 */
    fset(c, 0, fabs(ST(c, 0)));  /* 007ee7cd FABS */
    {   /* 007ee7cf FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ee7d3 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee7d5 FNSTSW AX */
    {   /* 007ee7d7 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7ee7dau; recomp_jump(c, 0x7ee7e9u); return; }  /* 007ee7da JP 0x7ee7e9 */
    c->eip = 0x7ee7dau; recomp_jump(c, 0x7ee7dcu); return;
}
__attribute__((noinline)) void fn_007ee7dc(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007ee7dc FSTP ST0 */
    {   /* 007ee7de XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ee7e0 FLD float ptr [ESP + 0x18] */
    c->r[1] = 0x1u;  /* 007ee7e4 MOV ECX,0x1 */
    c->eip = 0x7ee7e4u; recomp_jump(c, 0x7ee7e9u); return;
}
__attribute__((noinline)) void fn_007ee7e9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 007ee7e9 FLD float ptr [ESP + 0x1c] */
    {   /* 007ee7ed FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ee7ef FNSTSW AX */
    fdrop(c);  /* 007ee7f1 FSTP ST0 */
    {   /* 007ee7f3 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7ee7f6u; recomp_jump(c, 0x7ee7ffu); return; }  /* 007ee7f6 JP 0x7ee7ff */
    c->eip = 0x7ee7f6u; recomp_jump(c, 0x7ee7f8u); return;
}
__attribute__((noinline)) void fn_007ee7f8(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[1];  /* 007ee7f8 MOV EDI,ECX */
    c->r[1] = 0x2u;  /* 007ee7fa MOV ECX,0x2 */
    c->eip = 0x7ee7fau; recomp_jump(c, 0x7ee7ffu); return;
}
__attribute__((noinline)) void fn_007ee7ff(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + c->r[2] * 4u + 0x20u)));  /* 007ee7ff FLD float ptr [ESP + EDX*0x4 + 0x20] */
    c->r[0] = rd32((c->r[4] + c->r[7] * 4u + 0x20u));  /* 007ee803 MOV EAX,dword ptr [ESP + EDI*0x4 + 0x20] */
    wr32((c->r[4] + c->r[1] * 4u + 0x70u), (uint32_t)(0x0u));  /* 007ee807 MOV dword ptr [ESP + ECX*0x4 + 0x70],0x0 */
    fset(c, 0, -(ST(c, 0)));  /* 007ee80f FCHS */
    wr32((c->r[4] + 0x7cu), (uint32_t)(0x0u));  /* 007ee811 MOV dword ptr [ESP + 0x7c],0x0 */
    wr32((c->r[4] + c->r[2] * 4u + 0x70u), (uint32_t)(c->r[0]));  /* 007ee819 MOV dword ptr [ESP + EDX*0x4 + 0x70],EAX */
    {   /* 007ee81d FSTP float ptr [ESP + EDI*0x4 + 0x70] */
        wrf32((c->r[4] + c->r[7] * 4u + 0x70u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ee821 MOVAPS XMM2,xmmword ptr [ESP + 0x70] */
        uint32_t s0_ = rd32((c->r[4] + 0x70u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x70u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x70u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x70u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->eip = 0x7ee821u; recomp_jump(c, 0x7ee826u); return;
}
__attribute__((noinline)) void fn_007ee826(X86 *RECOMP_CTX c) {
    {   /* 007ee826 MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee829 MULPS XMM0,XMM2 */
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
    {   /* 007ee82c MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee82f SHUFPS XMM1,XMM0,0x55 */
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
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 007ee833 ADDSS XMM1,XMM0 */
    {   /* 007ee837 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ee83a SHUFPS XMM3,XMM0,0xaa */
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
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ee83e MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 007ee841 MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 1));  /* 007ee844 ADDSS XMM0,XMM1 */
    {   /* 007ee848 MOVAPS xmmword ptr [ESP + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 007ee84d RSQRTSS XMM1,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[1][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0x20u), xmm_f32(c, 1));  /* 007ee851 MOVSS dword ptr [ESP + 0x20],XMM1 */
    {   /* 007ee857 MOVAPS XMM1,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 007ee85c MULSS XMM0,XMM1 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 007ee860 MULSS XMM0,XMM1 */
    c->r[2] = rd32(c->r[1]);  /* 007ee864 MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x40400000u));  /* 007ee866 MOV dword ptr [ESP + 0x1c],0x40400000 */
    {   /* 007ee86e MOVSS XMM3,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 3, rdf32((c->r[4] + 0x1cu)));
        c->xmm[3][1] = 0u;
        c->xmm[3][2] = 0u;
        c->xmm[3][3] = 0u;
    }
    xmm_set_f32(c, 3, xmm_f32(c, 3) - xmm_f32(c, 0));  /* 007ee874 SUBSS XMM3,XMM0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3f000000u));  /* 007ee878 MOV dword ptr [ESP + 0x1c],0x3f000000 */
    {   /* 007ee880 MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 1));  /* 007ee886 MULSS XMM0,XMM1 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 3));  /* 007ee88a MULSS XMM0,XMM3 */
    {   /* 007ee88e MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee891 SHUFPS XMM1,XMM0,0x0 */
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
    {   /* 007ee895 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee898 MULPS XMM0,XMM2 */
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
    {   /* 007ee89b MOVAPS xmmword ptr [ESP + 0x70],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x70u) + 0u, s0_);
        wr32((c->r[4] + 0x70u) + 4u, s1_);
        wr32((c->r[4] + 0x70u) + 8u, s2_);
        wr32((c->r[4] + 0x70u) + 12u, s3_);
    }
    fpush(c, (double)rdf32((c->r[3] + 0xcu)));  /* 007ee8a0 FLD float ptr [EBX + 0xc] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007ee8a3 FSUB ST1 */
    c->r[0] = (c->r[4] + 0x60u);  /* 007ee8a5 LEA EAX,dword ptr [ESP + 0x60] */
    {   /* 007ee8a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee8aa FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ee8ae MOVSS XMM1,dword ptr [ESP + 0x20] */
        xmm_set_f32(c, 1, rdf32((c->r[4] + 0x20u)));
        c->xmm[1][1] = 0u;
        c->xmm[1][2] = 0u;
        c->xmm[1][3] = 0u;
    }
    {   /* 007ee8b4 MOVAPS XMM2,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007ee8b7 FSUB ST1 */
    {   /* 007ee8b9 SHUFPS XMM2,XMM1,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007ee8bd MULPS XMM2,XMM0 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007ee8c0 MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee8c3 FSTP float ptr [ESP + 0x80] */
        wrf32((c->r[4] + 0x80u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ee8ca ADDPS XMM0,XMM2 */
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
    {   /* 007ee8cd MOVAPS xmmword ptr [ESP + 0x64],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x64u) + 0u, s0_);
        wr32((c->r[4] + 0x64u) + 4u, s1_);
        wr32((c->r[4] + 0x64u) + 8u, s2_);
        wr32((c->r[4] + 0x64u) + 12u, s3_);
    }
    fdrop(c);  /* 007ee8d2 FSTP ST0 */
    {   /* 007ee8d4 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ee8d7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ee8d4u; recomp_jump(c, 0x7ee8d7u); return;
}
__attribute__((noinline)) void fn_007ee8d7(X86 *RECOMP_CTX c) {
    c->eip = 0x7ee8d7u; recomp_jump(c, 0x7ee8dbu); return;  /* 007ee8d7 JMP 0x7ee8db */
}
__attribute__((noinline)) void fn_007ee8d9(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007ee8d9 FSTP ST0 */
    c->eip = 0x7ee8d9u; recomp_jump(c, 0x7ee8dbu); return;
}
__attribute__((noinline)) void fn_007ee8db(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ee8db MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ee8e2 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ee8e8 MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ee8eb MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ee8f1 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ee8f7u; recomp_jump(c, 0x7ee91du); return; }  /* 007ee8f7 JAE 0x7ee91d */
    c->eip = 0x7ee8f7u; recomp_jump(c, 0x7ee8f9u); return;
}
__attribute__((noinline)) void fn_007ee8f9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ee8f9 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ee8fb MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ee901 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ee907u); return;  /* 007ee907 RDTSC */
    c->eip = 0x7ee907u; recomp_jump(c, 0x7ee909u); return;
}
__attribute__((noinline)) void fn_007ee909(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007ee909 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 007ee90d MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ee911 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ee914 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ee917 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ee917u; recomp_jump(c, 0x7ee91du); return;
}
__attribute__((noinline)) void fn_007ee91d(X86 *RECOMP_CTX c) {
    {   /* 007ee91d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ee91e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ee91f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ee920 MOV ESP,EBP */
    {   /* 007ee922 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ee923 RET */
}
__attribute__((noinline)) void fn_007ee930(X86 *RECOMP_CTX c) {
    {   /* 007ee930 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ee931 MOV EBP,ESP */
    {   /* 007ee933 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ee936 SUB ESP,0x34 */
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
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ee939 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ee940 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ee946 MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 007ee949 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee94a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ee94b MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ee951 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee952 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ee958u; recomp_jump(c, 0x7ee97eu); return; }  /* 007ee958 JAE 0x7ee97e */
    c->eip = 0x7ee958u; recomp_jump(c, 0x7ee95au); return;
}
__attribute__((noinline)) void fn_007ee95a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ee95a MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ee95c MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4da04u));  /* 007ee962 MOV dword ptr [ECX],0xa4da04 */
    reob_stop(c,6u,0x7ee968u); return;  /* 007ee968 RDTSC */
    c->eip = 0x7ee968u; recomp_jump(c, 0x7ee96au); return;
}
__attribute__((noinline)) void fn_007ee96a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007ee96a MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007ee96e MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ee972 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ee975 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ee978 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ee978u; recomp_jump(c, 0x7ee97eu); return;
}
__attribute__((noinline)) void fn_007ee97e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007ee97e MOV EAX,dword ptr [EBP + 0xc] */
    c->r[7] = rd32(c->r[0]);  /* 007ee981 MOV EDI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 007ee983 MOV EAX,dword ptr [EAX + 0x8] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 007ee986 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32(c->r[3]);  /* 007ee989 MOV ECX,dword ptr [EBX] */
    {   /* 007ee98b MOVAPS XMM1,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ee98e MOVAPS XMM2,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ee992 MOVAPS XMM3,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ee996 MOVAPS XMM4,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    c->r[6] = rd32((c->r[3] + 0x8u));  /* 007ee99a MOV ESI,dword ptr [EBX + 0x8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 007ee99d MOV dword ptr [ESP + 0xc],ECX */
    c->r[1] = (c->r[7] + 0x10u);  /* 007ee9a1 LEA ECX,dword ptr [EDI + 0x10] */
    c->r[0] = (c->r[4] + 0x20u);  /* 007ee9a4 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 007ee9a8 ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 007ee9ab SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[2] = 0x2u;  /* 007ee9ad MOV EDX,0x2 */
    c->eip = 0x7ee9adu; recomp_jump(c, 0x7ee9b2u); return;
}
__attribute__((noinline)) void fn_007ee9b2(X86 *RECOMP_CTX c) {
L_007ee9b2: ;
    {   /* 007ee9b2 MOVAPS XMM0,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee9b5 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee9b8 SHUFPS XMM5,XMM0,0xaa */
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
    {   /* 007ee9bc MOVAPS XMM6,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007ee9bf MULPS XMM6,XMM5 */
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
    {   /* 007ee9c2 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee9c5 SHUFPS XMM5,XMM0,0x55 */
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
    {   /* 007ee9c9 MOVAPS XMM7,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 007ee9cc MULPS XMM7,XMM5 */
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
    {   /* 007ee9cf MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ee9d2 SHUFPS XMM5,XMM0,0x0 */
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
    {   /* 007ee9d6 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ee9d9 MULPS XMM0,XMM5 */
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
    {   /* 007ee9dc ADDPS XMM6,XMM4 */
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
    {   /* 007ee9df ADDPS XMM0,XMM7 */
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
    {   /* 007ee9e2 ADDPS XMM0,XMM6 */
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
    {   /* 007ee9e5 MOVAPS xmmword ptr [EAX + ECX*0x1],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + c->r[1]) + 0u, s0_);
        wr32((c->r[0] + c->r[1]) + 4u, s1_);
        wr32((c->r[0] + c->r[1]) + 8u, s2_);
        wr32((c->r[0] + c->r[1]) + 12u, s3_);
    }
    {   /* 007ee9e9 ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 007ee9ec DEC EDX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x007ee9b2u); }  /* 007ee9ed JNE 0x7ee9b2 */
    c->eip = 0x7ee9edu; recomp_jump(c, 0x7ee9efu); return;
}
__attribute__((noinline)) void fn_007ee9ef(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 007ee9ef LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 007ee9f3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x34u);  /* 007ee9f4 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 007ee9f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 007ee9f9 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 007ee9fd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee9fe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ee9ff CALL 0x7a5c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eea04u);
        recomp_call(c, 0x7a5c80u);
    }
    c->eip = 0x7ee9ffu; recomp_jump(c, 0x7eea04u); return;
}
__attribute__((noinline)) void fn_007eea04(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0xcu)));  /* 007eea04 FLD float ptr [EDI + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 007eea07 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 007eea0b FADD float ptr [EDX + 0xc] */
        double v_ = (double)rdf32((c->r[2] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007eea0e MOVAPS XMM1,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007eea11 MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eea16 SUBPS XMM0,XMM1 */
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
    {   /* 007eea19 MULPS XMM0,XMM0 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    fpush_st(c, 0);  /* 007eea1c FLD ST0 */
    {   /* 007eea1e MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007eea21 FMUL ST1 */
    {   /* 007eea23 SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 007eea27 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 007eea2a LEA EAX,dword ptr [ESP + 0x1c] */
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 007eea2e ADDSS XMM1,XMM0 */
    {   /* 007eea32 SHUFPS XMM2,XMM0,0xaa */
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
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 1));  /* 007eea36 ADDSS XMM2,XMM1 */
    wrf32(c->r[0], xmm_f32(c, 2));  /* 007eea3a MOVSS dword ptr [EAX],XMM2 */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 007eea3e FLD float ptr [ESP + 0x1c] */
    {   /* 007eea42 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 007eea44 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007eea47 FNSTSW AX */
    fdrop(c);  /* 007eea49 FSTP ST0 */
    {   /* 007eea4b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7eea4eu; recomp_jump(c, 0x7eea5du); return; }  /* 007eea4e JP 0x7eea5d */
    c->eip = 0x7eea4eu; recomp_jump(c, 0x7eea50u); return;
}
__attribute__((noinline)) void fn_007eea50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007eea50 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007eea53 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[2] = rd32(c->r[1]);  /* 007eea56 MOV EDX,dword ptr [ECX] */
    {   /* 007eea58 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eea59 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eea5a CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7eea5du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7eea5au; recomp_jump(c, 0x7eea5du); return;
}
__attribute__((noinline)) void fn_007eea5d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007eea5d MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007eea64 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007eea6a MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007eea6d MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007eea73 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7eea79u; recomp_jump(c, 0x7eea9fu); return; }  /* 007eea79 JAE 0x7eea9f */
    c->eip = 0x7eea79u; recomp_jump(c, 0x7eea7bu); return;
}
__attribute__((noinline)) void fn_007eea7b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007eea7b MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007eea7d MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007eea83 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7eea89u); return;  /* 007eea89 RDTSC */
    c->eip = 0x7eea89u; recomp_jump(c, 0x7eea8bu); return;
}
__attribute__((noinline)) void fn_007eea8b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007eea8b MOV dword ptr [ESP + 0xc],EAX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 007eea8f MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007eea93 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007eea96 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007eea99 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7eea99u; recomp_jump(c, 0x7eea9fu); return;
}
__attribute__((noinline)) void fn_007eea9f(X86 *RECOMP_CTX c) {
    {   /* 007eea9f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007eeaa0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007eeaa1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007eeaa2 MOV ESP,EBP */
    {   /* 007eeaa4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007eeaa5 RET */
}
__attribute__((noinline)) void fn_007eeab0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007eeab0 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007eeab4 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 007eeab8 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 007eeabc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 007eeabd MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 007eeac1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eeac2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eeac3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eeac4 CALL 0x7ee930 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eeac9u);
        recomp_call(c, 0x7ee930u);
    }
    c->eip = 0x7eeac4u; recomp_jump(c, 0x7eeac9u); return;
}
__attribute__((noinline)) void fn_007eeac9(X86 *RECOMP_CTX c) {
    {   /* 007eeac9 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007eeacc RET 0x10 */
}
__attribute__((noinline)) void fn_007eead0(X86 *RECOMP_CTX c) {
    {   /* 007eead0 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007eead3 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007eead7 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[4];  /* 007eeadb LEA ECX,dword ptr [ESP] */
    {   /* 007eeade PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007eeadf MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007eeae3 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007eeae7 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007eeaeb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eeaec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eeaed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 007eeaee MOV byte ptr [ESP + 0x14],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5d0u));  /* 007eeaf3 MOV dword ptr [ESP + 0x10],0xa4d5d0 */
    {   /* 007eeafb CALL 0x7ee930 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eeb00u);
        recomp_call(c, 0x7ee930u);
    }
    c->eip = 0x7eeafbu; recomp_jump(c, 0x7eeb00u); return;
}
__attribute__((noinline)) void fn_007eeb00(X86 *RECOMP_CTX c) {
    {   /* 007eeb00 ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007eeb03 RET 0x10 */
}
__attribute__((noinline)) void fn_007eeb10(X86 *RECOMP_CTX c) {
    {   /* 007eeb10 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007eeb13 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007eeb17 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[4];  /* 007eeb1b LEA ECX,dword ptr [ESP] */
    {   /* 007eeb1e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007eeb1f MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007eeb23 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007eeb27 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007eeb2b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eeb2c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eeb2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 007eeb2e MOV byte ptr [ESP + 0x14],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5d0u));  /* 007eeb33 MOV dword ptr [ESP + 0x10],0xa4d5d0 */
    {   /* 007eeb3b CALL 0x7ee930 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eeb40u);
        recomp_call(c, 0x7ee930u);
    }
    c->eip = 0x7eeb3bu; recomp_jump(c, 0x7eeb40u); return;
}
__attribute__((noinline)) void fn_007eeb40(X86 *RECOMP_CTX c) {
    {   /* 007eeb40 ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007eeb43 RET */
}
__attribute__((noinline)) void fn_007eeb50(X86 *RECOMP_CTX c) {
    {   /* 007eeb50 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007eeb53 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007eeb57 MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007eeb5b MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = c->r[4];  /* 007eeb5f LEA EDX,dword ptr [ESP] */
    {   /* 007eeb62 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 007eeb63 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 007eeb67 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007eeb68 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 007eeb6c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eeb6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7f7fffffu));  /* 007eeb6e MOV dword ptr [ESP + 0x14],0x7f7fffff */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5c0u));  /* 007eeb76 MOV dword ptr [ESP + 0x10],0xa4d5c0 */
    {   /* 007eeb7e CALL 0x7ee350 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eeb83u);
        recomp_call(c, 0x7ee350u);
    }
    c->eip = 0x7eeb7eu; recomp_jump(c, 0x7eeb83u); return;
}
__attribute__((noinline)) void fn_007eeb83(X86 *RECOMP_CTX c) {
    {   /* 007eeb83 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007eeb86 RET 0x10 */
}
__attribute__((noinline)) void fn_007eeb90(X86 *RECOMP_CTX c) {
    {   /* 007eeb90 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007eeb93 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007eeb97 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[4];  /* 007eeb9b LEA ECX,dword ptr [ESP] */
    {   /* 007eeb9e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007eeb9f MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007eeba3 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007eeba7 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007eebab PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eebac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eebad PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7f7fffffu));  /* 007eebae MOV dword ptr [ESP + 0x14],0x7f7fffff */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xa4d5c0u));  /* 007eebb6 MOV dword ptr [ESP + 0x10],0xa4d5c0 */
    {   /* 007eebbe CALL 0x7ee640 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eebc3u);
        recomp_call(c, 0x7ee640u);
    }
    c->eip = 0x7eebbeu; recomp_jump(c, 0x7eebc3u); return;
}
__attribute__((noinline)) void fn_007eebc3(X86 *RECOMP_CTX c) {
    {   /* 007eebc3 ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007eebc6 RET */
}
__attribute__((noinline)) void fn_007eebd0(X86 *RECOMP_CTX c) {
    {   /* 007eebd0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007eebd1 MOV EBP,ESP */
    {   /* 007eebd3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007eebd6 SUB ESP,0x18 */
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
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 007eebd9 MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 007eebdc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eebdd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x14u));  /* 007eebde MOV EDI,dword ptr [EBP + 0x14] */
    c->r[0] = rd32((c->r[7] + 0x3034u));  /* 007eebe1 MOV EAX,dword ptr [EDI + 0x3034] */
    c->r[6] = rd32(c->r[7]);  /* 007eebe7 MOV ESI,dword ptr [EDI] */
    {   /* 007eebe9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eebea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 007eebeb MOV EDX,dword ptr [EBP + 0xc] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 007eebee MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007eebf2 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007eebf5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eebf6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eebf7 CALL 0x7ee000 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eebfcu);
        recomp_call(c, 0x7ee000u);
    }
    c->eip = 0x7eebf7u; recomp_jump(c, 0x7eebfcu); return;
}
__attribute__((noinline)) void fn_007eebfc(X86 *RECOMP_CTX c) {
    {   /* 007eebfc CMP ESI,dword ptr [EDI] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7eebfeu; recomp_jump(c, 0x7eec41u); return; }  /* 007eebfe JAE 0x7eec41 */
    c->eip = 0x7eebfeu; recomp_jump(c, 0x7eec00u); return;
}
__attribute__((noinline)) void fn_007eec00(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 007eec00 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007eec04 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007eec05 MOV ECX,ESI */
    {   /* 007eec07 CALL 0x7e8df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eec0cu);
        recomp_call(c, 0x7e8df0u);
    }
    c->eip = 0x7eec07u; recomp_jump(c, 0x7eec0cu); return;
}
__attribute__((noinline)) void fn_007eec0c(X86 *RECOMP_CTX c) {
    {   /* 007eec0c MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eec0f MOVAPS XMM1,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007eec13 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007eec16 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007eec1a MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eec1d MULPS XMM2,XMM1 */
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
    {   /* 007eec20 ADDPS XMM0,XMM2 */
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
    {   /* 007eec23 MOVAPS xmmword ptr [ESI],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[6] + 0u, s0_);
        wr32(c->r[6] + 4u, s1_);
        wr32(c->r[6] + 8u, s2_);
        wr32(c->r[6] + 12u, s3_);
    }
    {   /* 007eec26 MOVAPS XMM1,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007eec2a MOVAPS XMM0,xmmword ptr [0xa4d650] */
        uint32_t s0_ = rd32(0xa4d650u + 0u);
        uint32_t s1_ = rd32(0xa4d650u + 4u);
        uint32_t s2_ = rd32(0xa4d650u + 8u);
        uint32_t s3_ = rd32(0xa4d650u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eec31 XORPS XMM1,XMM0 */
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
    {   /* 007eec34 MOVAPS xmmword ptr [ESI + 0x10],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[6] + 0x10u) + 0u, s0_);
        wr32((c->r[6] + 0x10u) + 4u, s1_);
        wr32((c->r[6] + 0x10u) + 8u, s2_);
        wr32((c->r[6] + 0x10u) + 12u, s3_);
    }
    c->r[0] = rd32(c->r[7]);  /* 007eec38 MOV EAX,dword ptr [EDI] */
    {   /* 007eec3a ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 007eec3d CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7eec3fu; recomp_jump(c, 0x7eec00u); return; }  /* 007eec3f JB 0x7eec00 */
    c->eip = 0x7eec3fu; recomp_jump(c, 0x7eec41u); return;
}
__attribute__((noinline)) void fn_007eec41(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x3034u)));  /* 007eec41 FLD float ptr [EDI + 0x3034] */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 007eec47 FLD float ptr [ESP + 0xc] */
    {   /* 007eec4b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007eec4d FNSTSW AX */
    {   /* 007eec4f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x7eec52u; recomp_jump(c, 0x7eec66u); return; }  /* 007eec52 JNP 0x7eec66 */
    c->eip = 0x7eec52u; recomp_jump(c, 0x7eec54u); return;
}
__attribute__((noinline)) void fn_007eec54(X86 *RECOMP_CTX c) {
    {   /* 007eec54 MOVAPS XMM0,xmmword ptr [0xa4d650] */
        uint32_t s0_ = rd32(0xa4d650u + 0u);
        uint32_t s1_ = rd32(0xa4d650u + 4u);
        uint32_t s2_ = rd32(0xa4d650u + 8u);
        uint32_t s3_ = rd32(0xa4d650u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eec5b MOVAPS XMM1,xmmword ptr [EDI + 0x20] */
        uint32_t s0_ = rd32((c->r[7] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007eec5f XORPS XMM1,XMM0 */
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
    {   /* 007eec62 MOVAPS xmmword ptr [EDI + 0x20],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[7] + 0x20u) + 0u, s0_);
        wr32((c->r[7] + 0x20u) + 4u, s1_);
        wr32((c->r[7] + 0x20u) + 8u, s2_);
        wr32((c->r[7] + 0x20u) + 12u, s3_);
    }
    c->eip = 0x7eec62u; recomp_jump(c, 0x7eec66u); return;
}
__attribute__((noinline)) void fn_007eec66(X86 *RECOMP_CTX c) {
    {   /* 007eec66 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007eec67 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 007eec68 MOV ESP,EBP */
    {   /* 007eec6a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007eec6b RET 0x10 */
}
__attribute__((noinline)) void fn_007eec70(X86 *RECOMP_CTX c) {
    {   /* 007eec70 SUB ESP,0x18 */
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
    {   /* 007eec73 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 007eec74 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 007eec78 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eec7a PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 007eec7c LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 007eec80 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007eec81 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x7edfd0u));  /* 007eec83 MOV dword ptr [ESP + 0x10],0x7edfd0 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7eeb10u));  /* 007eec8b MOV dword ptr [ESP + 0x14],0x7eeb10 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x7eeb90u));  /* 007eec93 MOV dword ptr [ESP + 0x18],0x7eeb90 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x7eb100u));  /* 007eec9b MOV dword ptr [ESP + 0x1c],0x7eb100 */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 007eeca3 MOV byte ptr [ESP + 0x20],0x1 */
    wr8((c->r[4] + 0x21u), (uint8_t)(0x0u));  /* 007eeca8 MOV byte ptr [ESP + 0x21],0x0 */
    {   /* 007eecad CALL 0x7c4050 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eecb2u);
        recomp_call(c, 0x7c4050u);
    }
    c->eip = 0x7eecadu; recomp_jump(c, 0x7eecb2u); return;
}
__attribute__((noinline)) void fn_007eecb2(X86 *RECOMP_CTX c) {
    {   /* 007eecb2 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eecb4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 007eecb6 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 007eecba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007eecbb MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x7edfa0u));  /* 007eecbd MOV dword ptr [ESP + 0x10],0x7edfa0 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7ee930u));  /* 007eecc5 MOV dword ptr [ESP + 0x14],0x7ee930 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x7ee640u));  /* 007eeccd MOV dword ptr [ESP + 0x18],0x7ee640 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x828b70u));  /* 007eecd5 MOV dword ptr [ESP + 0x1c],0x828b70 */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x0u));  /* 007eecdd MOV byte ptr [ESP + 0x20],0x0 */
    wr8((c->r[4] + 0x21u), (uint8_t)(0x0u));  /* 007eece2 MOV byte ptr [ESP + 0x21],0x0 */
    {   /* 007eece7 CALL 0x7c4050 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eececu);
        recomp_call(c, 0x7c4050u);
    }
    c->eip = 0x7eece7u; recomp_jump(c, 0x7eececu); return;
}
__attribute__((noinline)) void fn_007eecec(X86 *RECOMP_CTX c) {
    {   /* 007eecec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007eeced ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007eecf0 RET */
}
__attribute__((noinline)) void fn_007eed00(X86 *RECOMP_CTX c) {
    {   /* 007eed00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007eed01 MOV ESI,ECX */
    {   /* 007eed03 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 007eed05 MOV AX,word ptr [ESI + 0xc] */
    {   /* 007eed09 CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7eed0du; recomp_jump(c, 0x7eed1eu); return; }  /* 007eed0d JE 0x7eed1e */
    c->eip = 0x7eed0du; recomp_jump(c, 0x7eed0fu); return;
}
__attribute__((noinline)) void fn_007eed0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007eed0f MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 007eed12 MOV EDX,dword ptr [ECX] */
    {   /* 007eed14 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eed15 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7eed18u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7eed15u; recomp_jump(c, 0x7eed18u); return;
}
__attribute__((noinline)) void fn_007eed18(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0xcu), (uint16_t)(0xffffu));  /* 007eed18 MOV word ptr [ESI + 0xc],0xffff */
    c->eip = 0x7eed18u; recomp_jump(c, 0x7eed1eu); return;
}
__attribute__((noinline)) void fn_007eed1e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007eed1e MOV EAX,dword ptr [ESI] */
    {   /* 007eed20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007eed22 MOV ECX,ESI */
    {   /* 007eed24 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x7eed26u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7eed24u; recomp_jump(c, 0x7eed26u); return;
}
__attribute__((noinline)) void fn_007eed26(X86 *RECOMP_CTX c) {
    {   /* 007eed26 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007eed27 RET */
}
__attribute__((noinline)) void fn_007eed30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 007eed30 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 007eed36 MOV EAX,dword ptr [ECX] */
    {   /* 007eed38 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eed3a PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eed3c CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7eed3fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7eed3cu; recomp_jump(c, 0x7eed3fu); return;
}
__attribute__((noinline)) void fn_007eed3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007eed3f MOV ECX,dword ptr [ESP + 0x10] */
    wr16((c->r[0] + 0x4u), (uint16_t)(0x10u));  /* 007eed43 MOV word ptr [EAX + 0x4],0x10 */
    wr16((c->r[0] + 0x6u), (uint16_t)(0x1u));  /* 007eed49 MOV word ptr [EAX + 0x6],0x1 */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 007eed4f MOV dword ptr [EAX + 0x8],ECX */
    wr32(c->r[0], (uint32_t)(0xa4da14u));  /* 007eed52 MOV dword ptr [EAX],0xa4da14 */
    wr16((c->r[0] + 0xcu), (uint16_t)(0xffffu));  /* 007eed58 MOV word ptr [EAX + 0xc],0xffff */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007eed5e RET */
}
__attribute__((noinline)) void fn_007eed60(X86 *RECOMP_CTX c) {
    {   /* 007eed60 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007eed61 MOV EBP,ESP */
    {   /* 007eed63 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007eed66 SUB ESP,0x14 */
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
    {   /* 007eed69 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eed6a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->fs_base + 0x2cu));  /* 007eed6b MOV ESI,dword ptr FS:[0x2c] */
    {   /* 007eed72 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007eed73 MOV EDI,ECX */
    c->r[1] = rd32(0xb54440u);  /* 007eed75 MOV ECX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[6] + c->r[1] * 4u));  /* 007eed7b MOV EAX,dword ptr [ESI + ECX*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007eed7e MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 007eed84 CMP EDX,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7eed8au; recomp_jump(c, 0x7eedb0u); return; }  /* 007eed8a JAE 0x7eedb0 */
    c->eip = 0x7eed8au; recomp_jump(c, 0x7eed8cu); return;
}
__attribute__((noinline)) void fn_007eed8c(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 007eed8c MOV EBX,EAX */
    c->r[1] = rd32((c->r[3] + 0x1a4u));  /* 007eed8e MOV ECX,dword ptr [EBX + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4da48u));  /* 007eed94 MOV dword ptr [ECX],0xa4da48 */
    reob_stop(c,6u,0x7eed9au); return;  /* 007eed9a RDTSC */
    c->eip = 0x7eed9au; recomp_jump(c, 0x7eed9cu); return;
}
__attribute__((noinline)) void fn_007eed9c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007eed9c MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007eeda0 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007eeda4 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007eeda7 ADD ECX,0xc */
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
    wr32((c->r[3] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007eedaa MOV dword ptr [EBX + 0x1a4],ECX */
    c->eip = 0x7eedaau; recomp_jump(c, 0x7eedb0u); return;
}
__attribute__((noinline)) void fn_007eedb0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 007eedb0 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 007eedb3 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007eedb5 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[3] = rd32(c->r[0]);  /* 007eedb8 MOV EBX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 007eedba MOV EAX,dword ptr [EAX + 0x8] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 007eedbd MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 007eedc0 MOVAPS XMM1,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007eedc4 MOVAPS XMM0,xmmword ptr [ECX + 0x30] */
        uint32_t s0_ = rd32((c->r[1] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eedc8 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 007eedcb SUBPS XMM1,XMM0 */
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
    {   /* 007eedce MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eedd1 MULPS XMM0,XMM1 */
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
    {   /* 007eedd4 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007eedd7 SHUFPS XMM2,XMM0,0x55 */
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
    {   /* 007eeddb MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 007eedde LEA EAX,dword ptr [ESP + 0x18] */
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 007eede2 ADDSS XMM2,XMM0 */
    {   /* 007eede6 SHUFPS XMM3,XMM0,0xaa */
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
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 2));  /* 007eedea ADDSS XMM3,XMM2 */
    wrf32(c->r[0], xmm_f32(c, 3));  /* 007eedee MOVSS dword ptr [EAX],XMM3 */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 007eedf2 MOV EAX,dword ptr [EBP + 0x10] */
    { const uint32_t left_ = rd32((c->r[0] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0xcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007eedfb FADD float ptr [EBX + 0xc] */
        double v_ = (double)rdf32((c->r[3] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush_st(c, 0);  /* 007eedfe FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007eee00 FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007eee02 FLD float ptr [ESP + 0x18] */
    {   /* 007eee06 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007eee08 FNSTSW AX */
    fdrop(c);  /* 007eee0a FSTP ST0 */
    {   /* 007eee0c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7eee0fu; recomp_jump(c, 0x7eef18u); return; }  /* 007eee0f JP 0x7eef18 */
    c->eip = 0x7eee0fu; recomp_jump(c, 0x7eee15u); return;
}
__attribute__((noinline)) void fn_007eee15(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007eee15 FLD float ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 007eee19 MOV EAX,dword ptr [EBP + 0x14] */
    {   /* 007eee1c FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[6] = rd32(c->r[0]);  /* 007eee22 MOV ESI,dword ptr [EAX] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007eee24 FNSTSW AX */
    {   /* 007eee26 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7eee29u; recomp_jump(c, 0x7eee5du); return; }  /* 007eee29 JNE 0x7eee5d */
    c->eip = 0x7eee29u; recomp_jump(c, 0x7eee2bu); return;
}
__attribute__((noinline)) void fn_007eee2b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007eee2b FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007eee2f FSQRT */
    {   /* 007eee31 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));  /* 007eee37 FST float ptr [ESP + 0x1c] */
    {   /* 007eee3b FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007eee3f MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007eee45 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007eee48 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007eee4c MULPS XMM2,XMM1 */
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
    {   /* 007eee4f MOVAPS xmmword ptr [ESI + 0x10],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[6] + 0x10u) + 0u, s0_);
        wr32((c->r[6] + 0x10u) + 4u, s1_);
        wr32((c->r[6] + 0x10u) + 8u, s2_);
        wr32((c->r[6] + 0x10u) + 12u, s3_);
    }
    { const uint32_t left_ = rd32((c->r[2] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[3] + 0xcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007eee59 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x7eee5bu; recomp_jump(c, 0x7eee70u); return;  /* 007eee5b JMP 0x7eee70 */
}
__attribute__((noinline)) void fn_007eee5d(X86 *RECOMP_CTX c) {
    {   /* 007eee5d MOVAPS XMM0,xmmword ptr [0xad12e0] */
        uint32_t s0_ = rd32(0xad12e0u + 0u);
        uint32_t s1_ = rd32(0xad12e0u + 4u);
        uint32_t s2_ = rd32(0xad12e0u + 8u);
        uint32_t s3_ = rd32(0xad12e0u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eee64 MOVAPS xmmword ptr [ESI + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x10u) + 0u, s0_);
        wr32((c->r[6] + 0x10u) + 4u, s1_);
        wr32((c->r[6] + 0x10u) + 8u, s2_);
        wr32((c->r[6] + 0x10u) + 12u, s3_);
    }
    { const uint32_t left_ = rd32((c->r[2] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[3] + 0xcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    fset(c, 0, -(ST(c, 0)));  /* 007eee6e FCHS */
    c->eip = 0x7eee6eu; recomp_jump(c, 0x7eee70u); return;
}
__attribute__((noinline)) void fn_007eee70(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[2] + 0xcu));  /* 007eee70 MOV EDX,dword ptr [EDX + 0xc] */
    {   /* 007eee73 MOVAPS XMM1,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 007eee77 MOV dword ptr [ESP + 0x1c],EDX */
    {   /* 007eee7b MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007eee81 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007eee84 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007eee88 MOVAPS XMM0,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eee8b MULPS XMM2,XMM1 */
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
    {   /* 007eee8e ADDPS XMM0,XMM2 */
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
    {   /* 007eee91 MOVAPS xmmword ptr [ESI],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[6] + 0u, s0_);
        wr32(c->r[6] + 4u, s1_);
        wr32(c->r[6] + 8u, s2_);
        wr32(c->r[6] + 12u, s3_);
    }
    {   /* 007eee94 FSTP float ptr [ESI + 0x1c] */
        wrf32((c->r[6] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007eee97 CMP word ptr [EDI + 0xc],0xffff */
        uint32_t ad_ = (c->r[7] + 0xcu);
        uint32_t a_ = rd16(ad_), b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7eee9du; recomp_jump(c, 0x7eeeb8u); return; }  /* 007eee9d JNE 0x7eeeb8 */
    c->eip = 0x7eee9du; recomp_jump(c, 0x7eee9fu); return;
}
__attribute__((noinline)) void fn_007eee9f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 007eee9f MOV EDX,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 007eeea2 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 007eeea5 MOV EAX,dword ptr [ECX] */
    {   /* 007eeea7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eeea8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 007eeea9 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 007eeeac PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 007eeead MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 007eeeb0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eeeb1 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7eeeb4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7eeeb1u; recomp_jump(c, 0x7eeeb4u); return;
}
__attribute__((noinline)) void fn_007eeeb4(X86 *RECOMP_CTX c) {
    wr16((c->r[7] + 0xcu), (uint16_t)((uint16_t)c->r[0]));  /* 007eeeb4 MOV word ptr [EDI + 0xc],AX */
    c->eip = 0x7eeeb4u; recomp_jump(c, 0x7eeeb8u); return;
}
__attribute__((noinline)) void fn_007eeeb8(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[7] + 0xcu))) & 0xffffu);  /* 007eeeb8 MOV DI,word ptr [EDI + 0xc] */
    {   /* 007eeebc CMP DI,0xffff */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7eeec1u; recomp_jump(c, 0x7eeecdu); return; }  /* 007eeec1 JE 0x7eeecd */
    c->eip = 0x7eeec1u; recomp_jump(c, 0x7eeec3u); return;
}
__attribute__((noinline)) void fn_007eeec3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 007eeec3 MOV EAX,dword ptr [EBP + 0x14] */
    wr16((c->r[6] + 0x20u), (uint16_t)((uint16_t)c->r[7]));  /* 007eeec6 MOV word ptr [ESI + 0x20],DI */
    {   /* 007eeeca ADD dword ptr [EAX],0x30 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd32(ad_), b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7eeecau; recomp_jump(c, 0x7eeecdu); return;
}
__attribute__((noinline)) void fn_007eeecd(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->fs_base + 0x2cu));  /* 007eeecd MOV ESI,dword ptr FS:[0x2c] */
    c->eip = 0x7eeecdu; recomp_jump(c, 0x7eeed4u); return;
}
__attribute__((noinline)) void fn_007eeed4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 007eeed4 MOV ECX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[6] + c->r[1] * 4u));  /* 007eeeda MOV EAX,dword ptr [ESI + ECX*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007eeedd MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 007eeee3 CMP EDX,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7eeee9u; recomp_jump(c, 0x7eef0fu); return; }  /* 007eeee9 JAE 0x7eef0f */
    c->eip = 0x7eeee9u; recomp_jump(c, 0x7eeeebu); return;
}
__attribute__((noinline)) void fn_007eeeeb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007eeeeb MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007eeeed MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007eeef3 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7eeef9u); return;  /* 007eeef9 RDTSC */
    c->eip = 0x7eeef9u; recomp_jump(c, 0x7eeefbu); return;
}
__attribute__((noinline)) void fn_007eeefb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007eeefb MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007eeeff MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007eef03 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007eef06 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007eef09 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7eef09u; recomp_jump(c, 0x7eef0fu); return;
}
__attribute__((noinline)) void fn_007eef0f(X86 *RECOMP_CTX c) {
    {   /* 007eef0f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007eef10 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007eef11 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007eef12 MOV ESP,EBP */
    {   /* 007eef14 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007eef15 RET 0x10 */
}
__attribute__((noinline)) void fn_007eef18(X86 *RECOMP_CTX c) {
    {   /* 007eef18 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[7] + 0xcu))) & 0xffffu);  /* 007eef1a MOV AX,word ptr [EDI + 0xc] */
    {   /* 007eef1e CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7eef22u; recomp_jump(c, 0x7eeed4u); return; }  /* 007eef22 JE 0x7eeed4 */
    c->eip = 0x7eef22u; recomp_jump(c, 0x7eef24u); return;
}
__attribute__((noinline)) void fn_007eef24(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 007eef24 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 007eef27 MOV EDX,dword ptr [ECX] */
    {   /* 007eef29 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eef2a CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7eef2du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7eef2au; recomp_jump(c, 0x7eef2du); return;
}
__attribute__((noinline)) void fn_007eef2d(X86 *RECOMP_CTX c) {
    wr16((c->r[7] + 0xcu), (uint16_t)(0xffffu));  /* 007eef2d MOV word ptr [EDI + 0xc],0xffff */
    c->eip = 0x7eef33u; recomp_jump(c, 0x7eeed4u); return;  /* 007eef33 JMP 0x7eeed4 */
}
__attribute__((noinline)) void fn_007eef40(X86 *RECOMP_CTX c) {
    {   /* 007eef40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007eef41 MOV EBP,ESP */
    {   /* 007eef43 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007eef46 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    {   /* 007eef49 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb54440u);  /* 007eef4a MOV EBX,dword ptr [0xb54440] */
    {   /* 007eef50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eef51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->fs_base + 0x2cu));  /* 007eef52 MOV EDI,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[7] + c->r[3] * 4u));  /* 007eef59 MOV EAX,dword ptr [EDI + EBX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007eef5c MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007eef62 CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7eef68u; recomp_jump(c, 0x7eef8eu); return; }  /* 007eef68 JAE 0x7eef8e */
    c->eip = 0x7eef68u; recomp_jump(c, 0x7eef6au); return;
}
__attribute__((noinline)) void fn_007eef6a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007eef6a MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007eef6c MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4da48u));  /* 007eef72 MOV dword ptr [ECX],0xa4da48 */
    reob_stop(c,6u,0x7eef78u); return;  /* 007eef78 RDTSC */
    c->eip = 0x7eef78u; recomp_jump(c, 0x7eef7au); return;
}
__attribute__((noinline)) void fn_007eef7a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007eef7a MOV dword ptr [ESP + 0x18],EAX */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007eef7e MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007eef82 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007eef85 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007eef88 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7eef88u; recomp_jump(c, 0x7eef8eu); return;
}
__attribute__((noinline)) void fn_007eef8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 007eef8e MOV ECX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007eef91 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32(c->r[0]);  /* 007eef94 MOV ESI,dword ptr [EAX] */
    c->r[2] = rd32(c->r[1]);  /* 007eef96 MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 007eef98 MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 007eef9c MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[1]));  /* 007eef9f MOV dword ptr [ESP + 0x44],ECX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 007eefa3 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 007eefa6 MOVAPS XMM1,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007eefaa MOVAPS XMM0,xmmword ptr [ECX + 0x30] */
        uint32_t s0_ = rd32((c->r[1] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eefae ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 007eefb1 SUBPS XMM1,XMM0 */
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
    {   /* 007eefb4 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007eefb7 MULPS XMM0,XMM1 */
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
    {   /* 007eefba MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007eefbd SHUFPS XMM2,XMM0,0x55 */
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
    {   /* 007eefc1 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 007eefc4 LEA EAX,dword ptr [ESP + 0x18] */
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 007eefc8 ADDSS XMM2,XMM0 */
    {   /* 007eefcc SHUFPS XMM3,XMM0,0xaa */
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
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 2));  /* 007eefd0 ADDSS XMM3,XMM2 */
    wrf32(c->r[0], xmm_f32(c, 3));  /* 007eefd4 MOVSS dword ptr [EAX],XMM3 */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 007eefd8 MOV EAX,dword ptr [EBP + 0x10] */
    { const uint32_t left_ = rd32((c->r[0] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0xcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007eefe1 FADD float ptr [ESI + 0xc] */
        double v_ = (double)rdf32((c->r[6] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush_st(c, 0);  /* 007eefe4 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007eefe6 FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007eefe8 FLD float ptr [ESP + 0x18] */
    {   /* 007eefec FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007eefee FNSTSW AX */
    fdrop(c);  /* 007eeff0 FSTP ST0 */
    {   /* 007eeff2 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7eeff5u; recomp_jump(c, 0x7ef09au); return; }  /* 007eeff5 JP 0x7ef09a */
    c->eip = 0x7eeff5u; recomp_jump(c, 0x7eeffbu); return;
}
__attribute__((noinline)) void fn_007eeffb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007eeffb FLD float ptr [ESP + 0x18] */
    {   /* 007eefff FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ef005 FNSTSW AX */
    {   /* 007ef007 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ef00au; recomp_jump(c, 0x7ef03au); return; }  /* 007ef00a JNE 0x7ef03a */
    c->eip = 0x7ef00au; recomp_jump(c, 0x7ef00cu); return;
}
__attribute__((noinline)) void fn_007ef00c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ef00c FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007ef010 FSQRT */
    {   /* 007ef012 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));  /* 007ef018 FST float ptr [ESP + 0x1c] */
    {   /* 007ef01c FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007ef020 MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007ef026 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ef029 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007ef02d MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ef030 MULPS XMM0,XMM1 */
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
    {   /* 007ef033 MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    c->eip = 0x7ef038u; recomp_jump(c, 0x7ef059u); return;  /* 007ef038 JMP 0x7ef059 */
}
__attribute__((noinline)) void fn_007ef03a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 007ef03a FLD float ptr [0xa60f94] */
    {   /* 007ef040 MOVAPS XMM0,xmmword ptr [0xad12e0] */
        uint32_t s0_ = rd32(0xad12e0u + 0u);
        uint32_t s1_ = rd32(0xad12e0u + 4u);
        uint32_t s2_ = rd32(0xad12e0u + 8u);
        uint32_t s3_ = rd32(0xad12e0u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 007ef047 FLD float ptr [ESP + 0x3c] */
    {   /* 007ef04b MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 007ef050 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ef054 MOVAPS XMM0,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->eip = 0x7ef054u; recomp_jump(c, 0x7ef059u); return;
}
__attribute__((noinline)) void fn_007ef059(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xcu)));  /* 007ef059 FLD float ptr [ESI + 0xc] */
    fpush(c, (double)rdf32((c->r[2] + 0xcu)));  /* 007ef05c FLD float ptr [EDX + 0xc] */
    c->r[2] = rd32((c->r[2] + 0xcu));  /* 007ef05f MOV EDX,dword ptr [EDX + 0xc] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 007ef062 FADD ST1 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 007ef064 MOV dword ptr [ESP + 0x1c],EDX */
    {   /* 007ef068 MOVSS XMM1,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 1, rdf32((c->r[4] + 0x1cu)));
        c->xmm[1][1] = 0u;
        c->xmm[1][2] = 0u;
        c->xmm[1][3] = 0u;
    }
    {   /* 007ef06e MOVAPS XMM2,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 2) - ST(c, 0)));  /* 007ef071 FSUBR ST2 */
    {   /* 007ef073 SHUFPS XMM2,XMM1,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007ef077 MULPS XMM2,XMM0 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007ef07a MOVAPS XMM0,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ef07d MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 007ef080 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[1]);  /* 007ef084 MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[4] + 0x20u);  /* 007ef086 LEA EDX,dword ptr [ESP + 0x20] */
    fdrop(c);  /* 007ef08a FSTP ST0 */
    {   /* 007ef08c ADDPS XMM0,XMM2 */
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
    fdrop(c);  /* 007ef08f FSTP ST0 */
    {   /* 007ef091 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef092 MOVAPS xmmword ptr [ESP + 0x24],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x24u) + 0u, s0_);
        wr32((c->r[4] + 0x24u) + 4u, s1_);
        wr32((c->r[4] + 0x24u) + 8u, s2_);
        wr32((c->r[4] + 0x24u) + 12u, s3_);
    }
    {   /* 007ef097 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ef09au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ef097u; recomp_jump(c, 0x7ef09au); return;
}
__attribute__((noinline)) void fn_007ef09a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + c->r[3] * 4u));  /* 007ef09a MOV EAX,dword ptr [EDI + EBX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007ef09d MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007ef0a3 CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ef0a9u; recomp_jump(c, 0x7ef0cfu); return; }  /* 007ef0a9 JAE 0x7ef0cf */
    c->eip = 0x7ef0a9u; recomp_jump(c, 0x7ef0abu); return;
}
__attribute__((noinline)) void fn_007ef0ab(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ef0ab MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ef0ad MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ef0b3 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ef0b9u); return;  /* 007ef0b9 RDTSC */
    c->eip = 0x7ef0b9u; recomp_jump(c, 0x7ef0bbu); return;
}
__attribute__((noinline)) void fn_007ef0bb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007ef0bb MOV dword ptr [ESP + 0x1c],EAX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 007ef0bf MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ef0c3 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ef0c6 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ef0c9 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ef0c9u; recomp_jump(c, 0x7ef0cfu); return;
}
__attribute__((noinline)) void fn_007ef0cf(X86 *RECOMP_CTX c) {
    {   /* 007ef0cf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ef0d0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ef0d1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ef0d2 MOV ESP,EBP */
    {   /* 007ef0d4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ef0d5 RET 0x10 */
}
__attribute__((noinline)) void fn_007ef0e0(X86 *RECOMP_CTX c) {
    {   /* 007ef0e0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ef0e1 MOV EBP,ESP */
    {   /* 007ef0e3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef0e6 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    {   /* 007ef0e9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb54440u);  /* 007ef0ea MOV EBX,dword ptr [0xb54440] */
    {   /* 007ef0f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef0f1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->fs_base + 0x2cu));  /* 007ef0f2 MOV EDI,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[7] + c->r[3] * 4u));  /* 007ef0f9 MOV EAX,dword ptr [EDI + EBX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007ef0fc MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007ef102 CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ef108u; recomp_jump(c, 0x7ef12eu); return; }  /* 007ef108 JAE 0x7ef12e */
    c->eip = 0x7ef108u; recomp_jump(c, 0x7ef10au); return;
}
__attribute__((noinline)) void fn_007ef10a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ef10a MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ef10c MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4da48u));  /* 007ef112 MOV dword ptr [ECX],0xa4da48 */
    reob_stop(c,6u,0x7ef118u); return;  /* 007ef118 RDTSC */
    c->eip = 0x7ef118u; recomp_jump(c, 0x7ef11au); return;
}
__attribute__((noinline)) void fn_007ef11a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007ef11a MOV dword ptr [ESP + 0x18],EAX */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007ef11e MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ef122 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ef125 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ef128 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ef128u; recomp_jump(c, 0x7ef12eu); return;
}
__attribute__((noinline)) void fn_007ef12e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 007ef12e MOV ECX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ef131 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32(c->r[0]);  /* 007ef134 MOV ESI,dword ptr [EAX] */
    c->r[2] = rd32(c->r[1]);  /* 007ef136 MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 007ef138 MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 007ef13c MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[1]));  /* 007ef13f MOV dword ptr [ESP + 0x44],ECX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 007ef143 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 007ef146 MOVAPS XMM1,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ef14a MOVAPS XMM0,xmmword ptr [ECX + 0x30] */
        uint32_t s0_ = rd32((c->r[1] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ef14e ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 007ef151 SUBPS XMM1,XMM0 */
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
    {   /* 007ef154 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ef157 MULPS XMM0,XMM1 */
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
    {   /* 007ef15a MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ef15d SHUFPS XMM2,XMM0,0x55 */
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
    {   /* 007ef161 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 007ef164 LEA EAX,dword ptr [ESP + 0x18] */
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 007ef168 ADDSS XMM2,XMM0 */
    {   /* 007ef16c SHUFPS XMM3,XMM0,0xaa */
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
    xmm_set_f32(c, 3, xmm_f32(c, 3) + xmm_f32(c, 2));  /* 007ef170 ADDSS XMM3,XMM2 */
    wrf32(c->r[0], xmm_f32(c, 3));  /* 007ef174 MOVSS dword ptr [EAX],XMM3 */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 007ef178 MOV EAX,dword ptr [EBP + 0x10] */
    { const uint32_t left_ = rd32((c->r[0] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0xcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007ef181 FADD float ptr [ESI + 0xc] */
        double v_ = (double)rdf32((c->r[6] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush_st(c, 0);  /* 007ef184 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007ef186 FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ef188 FLD float ptr [ESP + 0x18] */
    {   /* 007ef18c FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ef18e FNSTSW AX */
    fdrop(c);  /* 007ef190 FSTP ST0 */
    {   /* 007ef192 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7ef195u; recomp_jump(c, 0x7ef23au); return; }  /* 007ef195 JP 0x7ef23a */
    c->eip = 0x7ef195u; recomp_jump(c, 0x7ef19bu); return;
}
__attribute__((noinline)) void fn_007ef19b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ef19b FLD float ptr [ESP + 0x18] */
    {   /* 007ef19f FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ef1a5 FNSTSW AX */
    {   /* 007ef1a7 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ef1aau; recomp_jump(c, 0x7ef1dau); return; }  /* 007ef1aa JNE 0x7ef1da */
    c->eip = 0x7ef1aau; recomp_jump(c, 0x7ef1acu); return;
}
__attribute__((noinline)) void fn_007ef1ac(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007ef1ac FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007ef1b0 FSQRT */
    {   /* 007ef1b2 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));  /* 007ef1b8 FST float ptr [ESP + 0x1c] */
    {   /* 007ef1bc FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007ef1c0 MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007ef1c6 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ef1c9 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 007ef1cd MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ef1d0 MULPS XMM0,XMM1 */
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
    {   /* 007ef1d3 MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    c->eip = 0x7ef1d8u; recomp_jump(c, 0x7ef1f9u); return;  /* 007ef1d8 JMP 0x7ef1f9 */
}
__attribute__((noinline)) void fn_007ef1da(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 007ef1da FLD float ptr [0xa60f94] */
    {   /* 007ef1e0 MOVAPS XMM0,xmmword ptr [0xad12e0] */
        uint32_t s0_ = rd32(0xad12e0u + 0u);
        uint32_t s1_ = rd32(0xad12e0u + 4u);
        uint32_t s2_ = rd32(0xad12e0u + 8u);
        uint32_t s3_ = rd32(0xad12e0u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 007ef1e7 FLD float ptr [ESP + 0x3c] */
    {   /* 007ef1eb MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 007ef1f0 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ef1f4 MOVAPS XMM0,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->eip = 0x7ef1f4u; recomp_jump(c, 0x7ef1f9u); return;
}
__attribute__((noinline)) void fn_007ef1f9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xcu)));  /* 007ef1f9 FLD float ptr [ESI + 0xc] */
    fpush(c, (double)rdf32((c->r[2] + 0xcu)));  /* 007ef1fc FLD float ptr [EDX + 0xc] */
    c->r[2] = rd32((c->r[2] + 0xcu));  /* 007ef1ff MOV EDX,dword ptr [EDX + 0xc] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 007ef202 FADD ST1 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 007ef204 MOV dword ptr [ESP + 0x1c],EDX */
    {   /* 007ef208 MOVSS XMM1,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 1, rdf32((c->r[4] + 0x1cu)));
        c->xmm[1][1] = 0u;
        c->xmm[1][2] = 0u;
        c->xmm[1][3] = 0u;
    }
    {   /* 007ef20e MOVAPS XMM2,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    fset(c, 0, fx87(c, ST(c, 2) - ST(c, 0)));  /* 007ef211 FSUBR ST2 */
    {   /* 007ef213 SHUFPS XMM2,XMM1,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007ef217 MULPS XMM2,XMM0 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007ef21a MOVAPS XMM0,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ef21d MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 007ef220 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[1]);  /* 007ef224 MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[4] + 0x20u);  /* 007ef226 LEA EDX,dword ptr [ESP + 0x20] */
    fdrop(c);  /* 007ef22a FSTP ST0 */
    {   /* 007ef22c ADDPS XMM0,XMM2 */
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
    fdrop(c);  /* 007ef22f FSTP ST0 */
    {   /* 007ef231 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef232 MOVAPS xmmword ptr [ESP + 0x24],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x24u) + 0u, s0_);
        wr32((c->r[4] + 0x24u) + 4u, s1_);
        wr32((c->r[4] + 0x24u) + 8u, s2_);
        wr32((c->r[4] + 0x24u) + 12u, s3_);
    }
    {   /* 007ef237 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ef23au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ef237u; recomp_jump(c, 0x7ef23au); return;
}
__attribute__((noinline)) void fn_007ef23a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + c->r[3] * 4u));  /* 007ef23a MOV EAX,dword ptr [EDI + EBX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007ef23d MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007ef243 CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ef249u; recomp_jump(c, 0x7ef26fu); return; }  /* 007ef249 JAE 0x7ef26f */
    c->eip = 0x7ef249u; recomp_jump(c, 0x7ef24bu); return;
}
__attribute__((noinline)) void fn_007ef24b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ef24b MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ef24d MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ef253 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ef259u); return;  /* 007ef259 RDTSC */
    c->eip = 0x7ef259u; recomp_jump(c, 0x7ef25bu); return;
}
__attribute__((noinline)) void fn_007ef25b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007ef25b MOV dword ptr [ESP + 0x1c],EAX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 007ef25f MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ef263 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ef266 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ef269 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ef269u; recomp_jump(c, 0x7ef26fu); return;
}
__attribute__((noinline)) void fn_007ef26f(X86 *RECOMP_CTX c) {
    {   /* 007ef26f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ef270 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ef271 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ef272 MOV ESP,EBP */
    {   /* 007ef274 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef275 RET */
}
__attribute__((noinline)) void fn_007ef280(X86 *RECOMP_CTX c) {
    {   /* 007ef280 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ef281 MOV EBP,ESP */
    {   /* 007ef283 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef286 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef287 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb54440u);  /* 007ef288 MOV EBX,dword ptr [0xb54440] */
    {   /* 007ef28e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef28f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->fs_base + 0x2cu));  /* 007ef290 MOV EDI,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[7] + c->r[3] * 4u));  /* 007ef297 MOV EAX,dword ptr [EDI + EBX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007ef29a MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007ef2a0 CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ef2a6u; recomp_jump(c, 0x7ef2ccu); return; }  /* 007ef2a6 JAE 0x7ef2cc */
    c->eip = 0x7ef2a6u; recomp_jump(c, 0x7ef2a8u); return;
}
__attribute__((noinline)) void fn_007ef2a8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ef2a8 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ef2aa MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4da48u));  /* 007ef2b0 MOV dword ptr [ECX],0xa4da48 */
    reob_stop(c,6u,0x7ef2b6u); return;  /* 007ef2b6 RDTSC */
    c->eip = 0x7ef2b6u; recomp_jump(c, 0x7ef2b8u); return;
}
__attribute__((noinline)) void fn_007ef2b8(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007ef2b8 MOV dword ptr [ESP + 0xc],EAX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 007ef2bc MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ef2c0 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ef2c3 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ef2c6 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ef2c6u; recomp_jump(c, 0x7ef2ccu); return;
}
__attribute__((noinline)) void fn_007ef2cc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 007ef2cc MOV EDX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 007ef2cf MOV ESI,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 007ef2d2 MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 007ef2d5 MOVAPS XMM1,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007ef2d9 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 007ef2dc MOVAPS XMM0,xmmword ptr [ECX + 0x30] */
        uint32_t s0_ = rd32((c->r[1] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = rd32(c->r[2]);  /* 007ef2e0 MOV ECX,dword ptr [EDX] */
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 007ef2e2 FLD float ptr [ECX + 0xc] */
    {   /* 007ef2e5 SUBPS XMM0,XMM1 */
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
    {   /* 007ef2e8 MULPS XMM0,XMM0 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007ef2eb MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ef2ee SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 007ef2f2 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 007ef2f5 LEA EAX,dword ptr [ESP + 0xc] */
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 007ef2f9 ADDSS XMM1,XMM0 */
    {   /* 007ef2fd SHUFPS XMM2,XMM0,0xaa */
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
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 1));  /* 007ef301 ADDSS XMM2,XMM1 */
    wrf32(c->r[0], xmm_f32(c, 2));  /* 007ef305 MOVSS dword ptr [EAX],XMM2 */
    c->r[0] = rd32(c->r[6]);  /* 007ef309 MOV EAX,dword ptr [ESI] */
    {   /* 007ef30b FADD float ptr [EAX + 0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush_st(c, 0);  /* 007ef30e FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007ef310 FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 007ef312 FLD float ptr [ESP + 0xc] */
    {   /* 007ef316 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ef318 FNSTSW AX */
    fdrop(c);  /* 007ef31a FSTP ST0 */
    {   /* 007ef31c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7ef31fu; recomp_jump(c, 0x7ef32bu); return; }  /* 007ef31f JP 0x7ef32b */
    c->eip = 0x7ef31fu; recomp_jump(c, 0x7ef321u); return;
}
__attribute__((noinline)) void fn_007ef321(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ef321 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 007ef324 MOV EAX,dword ptr [ECX] */
    {   /* 007ef326 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef327 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef328 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ef32bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ef328u; recomp_jump(c, 0x7ef32bu); return;
}
__attribute__((noinline)) void fn_007ef32b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + c->r[3] * 4u));  /* 007ef32b MOV EAX,dword ptr [EDI + EBX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007ef32e MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007ef334 CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ef33au; recomp_jump(c, 0x7ef360u); return; }  /* 007ef33a JAE 0x7ef360 */
    c->eip = 0x7ef33au; recomp_jump(c, 0x7ef33cu); return;
}
__attribute__((noinline)) void fn_007ef33c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ef33c MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ef33e MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ef344 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ef34au); return;  /* 007ef34a RDTSC */
    c->eip = 0x7ef34au; recomp_jump(c, 0x7ef34cu); return;
}
__attribute__((noinline)) void fn_007ef34c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007ef34c MOV dword ptr [ESP + 0xc],EAX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 007ef350 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ef354 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ef357 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ef35a MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ef35au; recomp_jump(c, 0x7ef360u); return;
}
__attribute__((noinline)) void fn_007ef360(X86 *RECOMP_CTX c) {
    {   /* 007ef360 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ef361 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ef362 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ef363 MOV ESP,EBP */
    {   /* 007ef365 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007ef366 RET 0x10 */
}
__attribute__((noinline)) void fn_007ef370(X86 *RECOMP_CTX c) {
    {   /* 007ef370 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ef371 MOV EBP,ESP */
    {   /* 007ef373 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef376 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef377 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb54440u);  /* 007ef378 MOV EBX,dword ptr [0xb54440] */
    {   /* 007ef37e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef37f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->fs_base + 0x2cu));  /* 007ef380 MOV EDI,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[7] + c->r[3] * 4u));  /* 007ef387 MOV EAX,dword ptr [EDI + EBX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007ef38a MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007ef390 CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ef396u; recomp_jump(c, 0x7ef3bcu); return; }  /* 007ef396 JAE 0x7ef3bc */
    c->eip = 0x7ef396u; recomp_jump(c, 0x7ef398u); return;
}
__attribute__((noinline)) void fn_007ef398(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ef398 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ef39a MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4da48u));  /* 007ef3a0 MOV dword ptr [ECX],0xa4da48 */
    reob_stop(c,6u,0x7ef3a6u); return;  /* 007ef3a6 RDTSC */
    c->eip = 0x7ef3a6u; recomp_jump(c, 0x7ef3a8u); return;
}
__attribute__((noinline)) void fn_007ef3a8(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007ef3a8 MOV dword ptr [ESP + 0xc],EAX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 007ef3ac MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ef3b0 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ef3b3 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ef3b6 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ef3b6u; recomp_jump(c, 0x7ef3bcu); return;
}
__attribute__((noinline)) void fn_007ef3bc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 007ef3bc MOV EDX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 007ef3bf MOV ESI,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 007ef3c2 MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 007ef3c5 MOVAPS XMM1,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007ef3c9 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 007ef3cc MOVAPS XMM0,xmmword ptr [ECX + 0x30] */
        uint32_t s0_ = rd32((c->r[1] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = rd32(c->r[2]);  /* 007ef3d0 MOV ECX,dword ptr [EDX] */
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 007ef3d2 FLD float ptr [ECX + 0xc] */
    {   /* 007ef3d5 SUBPS XMM0,XMM1 */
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
    {   /* 007ef3d8 MULPS XMM0,XMM0 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007ef3db MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ef3de SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 007ef3e2 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 007ef3e5 LEA EAX,dword ptr [ESP + 0xc] */
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 007ef3e9 ADDSS XMM1,XMM0 */
    {   /* 007ef3ed SHUFPS XMM2,XMM0,0xaa */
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
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 1));  /* 007ef3f1 ADDSS XMM2,XMM1 */
    wrf32(c->r[0], xmm_f32(c, 2));  /* 007ef3f5 MOVSS dword ptr [EAX],XMM2 */
    c->r[0] = rd32(c->r[6]);  /* 007ef3f9 MOV EAX,dword ptr [ESI] */
    {   /* 007ef3fb FADD float ptr [EAX + 0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush_st(c, 0);  /* 007ef3fe FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007ef400 FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 007ef402 FLD float ptr [ESP + 0xc] */
    {   /* 007ef406 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ef408 FNSTSW AX */
    fdrop(c);  /* 007ef40a FSTP ST0 */
    {   /* 007ef40c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7ef40fu; recomp_jump(c, 0x7ef41bu); return; }  /* 007ef40f JP 0x7ef41b */
    c->eip = 0x7ef40fu; recomp_jump(c, 0x7ef411u); return;
}
__attribute__((noinline)) void fn_007ef411(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007ef411 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 007ef414 MOV EAX,dword ptr [ECX] */
    {   /* 007ef416 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef417 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef418 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ef41bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ef418u; recomp_jump(c, 0x7ef41bu); return;
}
__attribute__((noinline)) void fn_007ef41b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + c->r[3] * 4u));  /* 007ef41b MOV EAX,dword ptr [EDI + EBX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007ef41e MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007ef424 CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ef42au; recomp_jump(c, 0x7ef450u); return; }  /* 007ef42a JAE 0x7ef450 */
    c->eip = 0x7ef42au; recomp_jump(c, 0x7ef42cu); return;
}
__attribute__((noinline)) void fn_007ef42c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ef42c MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ef42e MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ef434 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ef43au); return;  /* 007ef43a RDTSC */
    c->eip = 0x7ef43au; recomp_jump(c, 0x7ef43cu); return;
}
__attribute__((noinline)) void fn_007ef43c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007ef43c MOV dword ptr [ESP + 0xc],EAX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 007ef440 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ef444 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ef447 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ef44a MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ef44au; recomp_jump(c, 0x7ef450u); return;
}
__attribute__((noinline)) void fn_007ef450(X86 *RECOMP_CTX c) {
    {   /* 007ef450 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ef451 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ef452 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ef453 MOV ESP,EBP */
    {   /* 007ef455 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef456 RET */
}
__attribute__((noinline)) void fn_007ef460(X86 *RECOMP_CTX c) {
    {   /* 007ef460 SUB ESP,0x14 */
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
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007ef463 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 007ef467 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef469 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)((uint8_t)c->r[0]));  /* 007ef46b MOV byte ptr [ESP + 0x14],AL */
    wr8((c->r[4] + 0x15u), (uint8_t)((uint8_t)c->r[0]));  /* 007ef46f MOV byte ptr [ESP + 0x15],AL */
    {   /* 007ef473 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 007ef475 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 007ef479 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x7eed30u));  /* 007ef47a MOV dword ptr [ESP + 0xc],0x7eed30 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x7ef370u));  /* 007ef482 MOV dword ptr [ESP + 0x10],0x7ef370 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7ef0e0u));  /* 007ef48a MOV dword ptr [ESP + 0x14],0x7ef0e0 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x828b70u));  /* 007ef492 MOV dword ptr [ESP + 0x18],0x828b70 */
    {   /* 007ef49a CALL 0x7c4050 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ef49fu);
        recomp_call(c, 0x7c4050u);
    }
    c->eip = 0x7ef49au; recomp_jump(c, 0x7ef49fu); return;
}
__attribute__((noinline)) void fn_007ef49f(X86 *RECOMP_CTX c) {
    {   /* 007ef49f ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef4a2 RET */
}
__attribute__((noinline)) void fn_007ef4b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 007ef4b0 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 007ef4b4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd8((c->r[1] + 0x21u)));  /* 007ef4b5 MOVZX ESI,byte ptr [ECX + 0x21] */
    {   /* 007ef4b9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef4bb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7ef4bdu; recomp_jump(c, 0x7ef4e6u); return; }  /* 007ef4bd JLE 0x7ef4e6 */
    c->eip = 0x7ef4bdu; recomp_jump(c, 0x7ef4bfu); return;
}
__attribute__((noinline)) void fn_007ef4bf(X86 *RECOMP_CTX c) {
    {   /* 007ef4bf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[4] + 0x14u))) & 0xffffu);  /* 007ef4c0 MOV DI,word ptr [ESP + 0x14] */
    c->r[2] = (c->r[1] + 0x2u);  /* 007ef4c5 LEA EDX,dword ptr [ECX + 0x2] */
    c->eip = 0x7ef4c5u; recomp_jump(c, 0x7ef4c8u); return;
}
__attribute__((noinline)) void fn_007ef4c8(X86 *RECOMP_CTX c) {
    {   /* 007ef4c8 CMP word ptr [EDX],DI */
        uint32_t ad_ = c->r[2];
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ef4cbu; recomp_jump(c, 0x7ef4d8u); return; }  /* 007ef4cb JE 0x7ef4d8 */
    c->eip = 0x7ef4cbu; recomp_jump(c, 0x7ef4cdu); return;
}
__attribute__((noinline)) void fn_007ef4cd(X86 *RECOMP_CTX c) {
    {   /* 007ef4cd INC EAX */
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
    {   /* 007ef4ce ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef4d1 CMP EAX,ESI */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7ef4d3u; recomp_jump(c, 0x7ef4c8u); return; }  /* 007ef4d3 JL 0x7ef4c8 */
    c->eip = 0x7ef4d3u; recomp_jump(c, 0x7ef4d5u); return;
}
__attribute__((noinline)) void fn_007ef4d5(X86 *RECOMP_CTX c) {
    {   /* 007ef4d5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ef4d6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef4d7 RET */
}
__attribute__((noinline)) void fn_007ef4d8(X86 *RECOMP_CTX c) {
    {   /* 007ef4d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef4d9 CALL 0x829270 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ef4deu);
        recomp_call(c, 0x829270u);
    }
    c->eip = 0x7ef4d9u; recomp_jump(c, 0x7ef4deu); return;
}
__attribute__((noinline)) void fn_007ef4de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007ef4de MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 007ef4e2 DEC byte ptr [EAX + 0x2] */
        uint32_t ad_ = (c->r[0] + 0x2u);
        uint32_t a_ = rd8(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef4e5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x7ef4e5u; recomp_jump(c, 0x7ef4e6u); return;
}
__attribute__((noinline)) void fn_007ef4e6(X86 *RECOMP_CTX c) {
    {   /* 007ef4e6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef4e7 RET */
}
__attribute__((noinline)) void fn_007ef4f0(X86 *RECOMP_CTX c) {
    {   /* 007ef4f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 007ef4f1 MOV ESI,dword ptr [ESP + 0xc] */
    c->r[2] = (uint32_t)(rd8((c->r[6] + 0x21u)));  /* 007ef4f5 MOVZX EDX,byte ptr [ESI + 0x21] */
    {   /* 007ef4f9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef4fb TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7ef4fdu; recomp_jump(c, 0x7ef51du); return; }  /* 007ef4fd JLE 0x7ef51d */
    c->eip = 0x7ef4fdu; recomp_jump(c, 0x7ef4ffu); return;
}
__attribute__((noinline)) void fn_007ef4ff(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x2u);  /* 007ef4ff LEA ECX,dword ptr [ESI + 0x2] */
    c->eip = 0x7ef4ffu; recomp_jump(c, 0x7ef502u); return;
}
__attribute__((noinline)) void fn_007ef502(X86 *RECOMP_CTX c) {
    {   /* 007ef502 CMP word ptr [ECX],0xffff */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd16(ad_), b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ef507u; recomp_jump(c, 0x7ef513u); return; }  /* 007ef507 JE 0x7ef513 */
    c->eip = 0x7ef507u; recomp_jump(c, 0x7ef509u); return;
}
__attribute__((noinline)) void fn_007ef509(X86 *RECOMP_CTX c) {
    {   /* 007ef509 INC EAX */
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
    {   /* 007ef50a ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    {   /* 007ef50d CMP EAX,EDX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7ef50fu; recomp_jump(c, 0x7ef502u); return; }  /* 007ef50f JL 0x7ef502 */
    c->eip = 0x7ef50fu; recomp_jump(c, 0x7ef511u); return;
}
__attribute__((noinline)) void fn_007ef511(X86 *RECOMP_CTX c) {
    {   /* 007ef511 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef512 RET */
}
__attribute__((noinline)) void fn_007ef513(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[4] + 0x10u))) & 0xffffu);  /* 007ef513 MOV CX,word ptr [ESP + 0x10] */
    wr16((c->r[6] + c->r[0] * 4u + 0x2u), (uint16_t)((uint16_t)c->r[1]));  /* 007ef518 MOV word ptr [ESI + EAX*0x4 + 0x2],CX */
    c->eip = 0x7ef518u; recomp_jump(c, 0x7ef51du); return;
}
__attribute__((noinline)) void fn_007ef51d(X86 *RECOMP_CTX c) {
    {   /* 007ef51d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef51e RET */
}
__attribute__((noinline)) void fn_007ef520(X86 *RECOMP_CTX c) {
    {   /* 007ef520 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 007ef521 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 007ef525 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ef527u; recomp_jump(c, 0x7ef530u); return; }  /* 007ef527 JE 0x7ef530 */
    c->eip = 0x7ef527u; recomp_jump(c, 0x7ef529u); return;
}
__attribute__((noinline)) void fn_007ef529(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 007ef529 MOV ECX,ESI */
    {   /* 007ef52b CALL 0x8292d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ef530u);
        recomp_call(c, 0x8292d0u);
    }
    c->eip = 0x7ef52bu; recomp_jump(c, 0x7ef530u); return;
}
__attribute__((noinline)) void fn_007ef530(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x50u);  /* 007ef530 LEA EAX,dword ptr [ESI + 0x50] */
    {   /* 007ef533 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef534 RET */
}
__attribute__((noinline)) void fn_007ef540(X86 *RECOMP_CTX c) {
    {   /* 007ef540 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 007ef541 MOV EBP,dword ptr [ESP + 0xc] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x21u))) & 0xffu);  /* 007ef545 MOV AL,byte ptr [EBP + 0x21] */
    {   /* 007ef548 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef549 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef54b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7ef54du; recomp_jump(c, 0x7ef581u); return; }  /* 007ef54d JBE 0x7ef581 */
    c->eip = 0x7ef54du; recomp_jump(c, 0x7ef54fu); return;
}
__attribute__((noinline)) void fn_007ef54f(X86 *RECOMP_CTX c) {
    {   /* 007ef54f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 007ef550 MOV EBX,dword ptr [ESP + 0x18] */
    {   /* 007ef554 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[5] + 0x2u);  /* 007ef555 LEA ESI,dword ptr [EBP + 0x2] */
    c->eip = 0x7ef558u; recomp_jump(c, 0x7ef560u); return;  /* 007ef558 JMP 0x7ef560 */
}
__attribute__((noinline)) void fn_007ef560(X86 *RECOMP_CTX c) {
    {   /* 007ef560 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(c->r[6])) & 0xffffu);  /* 007ef562 MOV AX,word ptr [ESI] */
    {   /* 007ef565 CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ef569u; recomp_jump(c, 0x7ef573u); return; }  /* 007ef569 JE 0x7ef573 */
    c->eip = 0x7ef569u; recomp_jump(c, 0x7ef56bu); return;
}
__attribute__((noinline)) void fn_007ef56b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 007ef56b MOV EDX,dword ptr [EBX] */
    {   /* 007ef56d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 007ef56e MOV ECX,EBX */
    {   /* 007ef570 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ef573u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ef570u; recomp_jump(c, 0x7ef573u); return;
}
__attribute__((noinline)) void fn_007ef573(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[5] + 0x21u)));  /* 007ef573 MOVZX EAX,byte ptr [EBP + 0x21] */
    {   /* 007ef577 INC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef578 ADD ESI,0x4 */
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
    {   /* 007ef57b CMP EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7ef57du; recomp_jump(c, 0x7ef560u); return; }  /* 007ef57d JL 0x7ef560 */
    c->eip = 0x7ef57du; recomp_jump(c, 0x7ef57fu); return;
}
__attribute__((noinline)) void fn_007ef57f(X86 *RECOMP_CTX c) {
    {   /* 007ef57f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ef580 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x7ef580u; recomp_jump(c, 0x7ef581u); return;
}
__attribute__((noinline)) void fn_007ef581(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007ef581 MOV ECX,dword ptr [ESP + 0xc] */
    wr8((c->r[5] + 0x21u), (uint8_t)(0x0u));  /* 007ef585 MOV byte ptr [EBP + 0x21],0x0 */
    {   /* 007ef589 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[5] + 0x50u);  /* 007ef58a LEA EAX,dword ptr [EBP + 0x50] */
    wr8((c->r[1] + 0x2u), (uint8_t)(0x0u));  /* 007ef58d MOV byte ptr [ECX + 0x2],0x0 */
    {   /* 007ef591 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef592 RET */
}
__attribute__((noinline)) void fn_007ef5a0(X86 *RECOMP_CTX c) {
    c->eip = 0x7ef5a0u; recomp_jump(c, 0x7ef540u); return;  /* 007ef5a0 JMP 0x7ef540 */
}
__attribute__((noinline)) void fn_007ef5b0(X86 *RECOMP_CTX c) {
    {   /* 007ef5b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ef5b1 MOV EBP,ESP */
    {   /* 007ef5b3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef5b6 SUB ESP,0x154 */
        uint32_t a_ = c->r[4], b_ = 0x154u;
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
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ef5bc MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007ef5c3 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ef5c9 MOV EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 007ef5cc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef5cd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x1a4u));  /* 007ef5ce MOV ESI,dword ptr [EAX + 0x1a4] */
    {   /* 007ef5d4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef5d5 CMP ESI,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7ef5dbu; recomp_jump(c, 0x7ef601u); return; }  /* 007ef5db JAE 0x7ef601 */
    c->eip = 0x7ef5dbu; recomp_jump(c, 0x7ef5ddu); return;
}
__attribute__((noinline)) void fn_007ef5dd(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ef5dd MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ef5df MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4da5cu));  /* 007ef5e5 MOV dword ptr [ECX],0xa4da5c */
    reob_stop(c,6u,0x7ef5ebu); return;  /* 007ef5eb RDTSC */
    c->eip = 0x7ef5ebu; recomp_jump(c, 0x7ef5edu); return;
}
__attribute__((noinline)) void fn_007ef5ed(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007ef5ed MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007ef5f1 MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ef5f5 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ef5f8 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ef5fb MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ef5fbu; recomp_jump(c, 0x7ef601u); return;
}
__attribute__((noinline)) void fn_007ef601(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ef601 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32(c->r[0]);  /* 007ef604 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32(c->r[1]);  /* 007ef606 MOV EDX,dword ptr [ECX] */
    c->r[7] = rd32((c->r[2] + 0xcu));  /* 007ef608 MOV EDI,dword ptr [EDX + 0xc] */
    {   /* 007ef60b MOVAPS XMM1,xmmword ptr [EDX + 0x10] */
        uint32_t s0_ = rd32((c->r[2] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[2] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[2] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[2] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[3] = rd32((c->r[1] + 0x8u));  /* 007ef60f MOV EBX,dword ptr [ECX + 0x8] */
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 007ef612 MOV ESI,dword ptr [EAX + 0x4] */
    c->r[6] = rd32(c->r[6]);  /* 007ef615 MOV ESI,dword ptr [ESI] */
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 007ef617 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 007ef61a MOVAPS XMM2,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 007ef61e MOV ESI,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 007ef621 MOV dword ptr [ESP + 0xc],EDI */
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 007ef625 MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 007ef628 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007ef62e SHUFPS XMM0,XMM0,0x0 */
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
    {   /* 007ef632 ADDPS XMM1,XMM0 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 007ef635 MOV dword ptr [ESP + 0xc],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 007ef639 MOV EDX,dword ptr [EAX + 0x8] */
    fpush(c, (double)rdf32((c->r[2] + 0x8u)));  /* 007ef63c FLD float ptr [EDX + 0x8] */
    {   /* 007ef63f MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007ef645 SHUFPS XMM0,XMM0,0x0 */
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
    wrf32((c->r[4] + 0xe0u), fto_float(c, ST(c, 0)));  /* 007ef649 FST float ptr [ESP + 0xe0] */
    {   /* 007ef650 ADDPS XMM2,XMM0 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007ef653 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007ef657 MOVAPS XMM0,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ef65b MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    {   /* 007ef660 MOVAPS XMM0,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 007ef664 MOV dword ptr [ESP + 0x30],ECX */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 007ef668 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 007ef66b MOVAPS xmmword ptr [ESP + 0x60],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x60u) + 0u, s0_);
        wr32((c->r[4] + 0x60u) + 4u, s1_);
        wr32((c->r[4] + 0x60u) + 8u, s2_);
        wr32((c->r[4] + 0x60u) + 12u, s3_);
    }
    {   /* 007ef670 MOVAPS XMM0,xmmword ptr [EAX + 0x30] */
        uint32_t s0_ = rd32((c->r[0] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ef674 MOVAPS xmmword ptr [ESP + 0x10],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x10u) + 0u, s0_);
        wr32((c->r[4] + 0x10u) + 4u, s1_);
        wr32((c->r[4] + 0x10u) + 8u, s2_);
        wr32((c->r[4] + 0x10u) + 12u, s3_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 007ef679 MOV dword ptr [ESP + 0x3c],ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007ef67d MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 007ef681 MOVAPS xmmword ptr [ESP + 0x70],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x70u) + 0u, s0_);
        wr32((c->r[4] + 0x70u) + 4u, s1_);
        wr32((c->r[4] + 0x70u) + 8u, s2_);
        wr32((c->r[4] + 0x70u) + 12u, s3_);
    }
    {   /* 007ef686 MOVAPS XMM0,xmmword ptr [EAX + 0x40] */
        uint32_t s0_ = rd32((c->r[0] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007ef68a MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 007ef68e MOVAPS xmmword ptr [ESP + 0x20],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 007ef693 MOV dword ptr [ESP + 0x38],EDX */
    c->r[2] = rd32((c->r[5] + 0x18u));  /* 007ef697 MOV EDX,dword ptr [EBP + 0x18] */
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[1]));  /* 007ef69a MOV dword ptr [ESP + 0x94],ECX */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 007ef6a1 MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 007ef6a5 MOV dword ptr [ESP + 0x40],EDX */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007ef6a9 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 007ef6ad MOVAPS xmmword ptr [ESP + 0x80],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x80u) + 0u, s0_);
        wr32((c->r[4] + 0x80u) + 4u, s1_);
        wr32((c->r[4] + 0x80u) + 8u, s2_);
        wr32((c->r[4] + 0x80u) + 12u, s3_);
    }
    {   /* 007ef6b5 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[0]));  /* 007ef6bb MOV dword ptr [ESP + 0x90],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007ef6c2 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[1]));  /* 007ef6c6 MOV dword ptr [ESP + 0xa0],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 007ef6cd MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 007ef6d1 SHUFPS XMM0,XMM0,0x0 */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 007ef6d5 MOV dword ptr [ESP + 0x34],ESI */
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 007ef6d9 MOV ESI,dword ptr [EBP + 0x10] */
    wr32((c->r[4] + 0x98u), (uint32_t)(c->r[2]));  /* 007ef6dc MOV dword ptr [ESP + 0x98],EDX */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 007ef6e3 MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x9cu), (uint32_t)(c->r[0]));  /* 007ef6e7 MOV dword ptr [ESP + 0x9c],EAX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 007ef6ee MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 007ef6f2 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    wr32((c->r[4] + 0xacu), (uint32_t)(c->r[1]));  /* 007ef6f5 MOV dword ptr [ESP + 0xac],ECX */
    {   /* 007ef6fc MOVAPS xmmword ptr [ESP + 0xb0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xb0u) + 0u, s0_);
        wr32((c->r[4] + 0xb0u) + 4u, s1_);
        wr32((c->r[4] + 0xb0u) + 8u, s2_);
        wr32((c->r[4] + 0xb0u) + 12u, s3_);
    }
    {   /* 007ef704 ADDPS XMM3,XMM1 */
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
    {   /* 007ef707 ADDPS XMM0,XMM2 */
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
    {   /* 007ef70a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 007ef70b LEA ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 007ef70f MOV dword ptr [ESP + 0x48],EBX */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[7]));  /* 007ef713 MOV dword ptr [ESP + 0x4c],EDI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[2]));  /* 007ef717 MOV dword ptr [ESP + 0xa8],EDX */
    wr32((c->r[4] + 0xacu), (uint32_t)(c->r[0]));  /* 007ef71e MOV dword ptr [ESP + 0xac],EAX */
    wr32((c->r[4] + 0xe8u), (uint32_t)(0x3c23d70au));  /* 007ef725 MOV dword ptr [ESP + 0xe8],0x3c23d70a */
    {   /* 007ef730 MOVAPS xmmword ptr [ESP + 0xc4],XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        wr32((c->r[4] + 0xc4u) + 0u, s0_);
        wr32((c->r[4] + 0xc4u) + 4u, s1_);
        wr32((c->r[4] + 0xc4u) + 8u, s2_);
        wr32((c->r[4] + 0xc4u) + 12u, s3_);
    }
    {   /* 007ef738 MOVAPS xmmword ptr [ESP + 0xd4],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xd4u) + 0u, s0_);
        wr32((c->r[4] + 0xd4u) + 4u, s1_);
        wr32((c->r[4] + 0xd4u) + 8u, s2_);
        wr32((c->r[4] + 0xd4u) + 12u, s3_);
    }
    {   /* 007ef740 CALL 0x82b570 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ef745u);
        recomp_call(c, 0x82b570u);
    }
    c->eip = 0x7ef740u; recomp_jump(c, 0x7ef745u); return;
}
__attribute__((noinline)) void fn_007ef745(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0x21u))) & 0xffu);  /* 007ef745 MOV DL,byte ptr [ESI + 0x21] */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007ef748 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007ef74b MOV ECX,dword ptr FS:[0x2c] */
    wr8((c->r[0] + 0x2u), (uint8_t)((uint8_t)c->r[2]));  /* 007ef752 MOV byte ptr [EAX + 0x2],DL */
    c->r[2] = rd32(0xb54440u);  /* 007ef755 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007ef75b MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[7] = rd32((c->r[0] + 0x1a4u));  /* 007ef75e MOV EDI,dword ptr [EAX + 0x1a4] */
    {   /* 007ef764 CMP EDI,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ef76au; recomp_jump(c, 0x7ef790u); return; }  /* 007ef76a JAE 0x7ef790 */
    c->eip = 0x7ef76au; recomp_jump(c, 0x7ef76cu); return;
}
__attribute__((noinline)) void fn_007ef76c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 007ef76c MOV EDI,EAX */
    c->r[1] = rd32((c->r[7] + 0x1a4u));  /* 007ef76e MOV ECX,dword ptr [EDI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007ef774 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7ef77au); return;  /* 007ef77a RDTSC */
    c->eip = 0x7ef77au; recomp_jump(c, 0x7ef77cu); return;
}
__attribute__((noinline)) void fn_007ef77c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007ef77c MOV dword ptr [ESP + 0xc],EAX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 007ef780 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007ef784 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007ef787 ADD ECX,0xc */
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
    wr32((c->r[7] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ef78a MOV dword ptr [EDI + 0x1a4],ECX */
    c->eip = 0x7ef78au; recomp_jump(c, 0x7ef790u); return;
}
__attribute__((noinline)) void fn_007ef790(X86 *RECOMP_CTX c) {
    {   /* 007ef790 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[6] + 0x50u);  /* 007ef791 LEA EAX,dword ptr [ESI + 0x50] */
    {   /* 007ef794 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ef795 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007ef796 MOV ESP,EBP */
    {   /* 007ef798 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef799 RET */
}
__attribute__((noinline)) void fn_007ef7a0(X86 *RECOMP_CTX c) {
    {   /* 007ef7a0 SUB ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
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
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 007ef7a3 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 007ef7a7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef7a9 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 007ef7ab MOV dword ptr [ESP + 0x20],EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 007ef7af MOV dword ptr [ESP + 0x24],EAX */
    wr8((c->r[4] + 0x31u), (uint8_t)((uint8_t)c->r[0]));  /* 007ef7b3 MOV byte ptr [ESP + 0x31],AL */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 007ef7b7 MOV dword ptr [ESP + 0x28],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007ef7bb MOV dword ptr [ESP + 0x1c],EAX */
    wr8((c->r[4] + 0x30u), (uint8_t)((uint8_t)c->r[0]));  /* 007ef7bf MOV byte ptr [ESP + 0x30],AL */
    {   /* 007ef7c3 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 007ef7c5 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 007ef7c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x7ef520u));  /* 007ef7ca MOV dword ptr [ESP + 0xc],0x7ef520 */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x7ef5b0u));  /* 007ef7d2 MOV dword ptr [ESP + 0x34],0x7ef5b0 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x7ef540u));  /* 007ef7da MOV dword ptr [ESP + 0x14],0x7ef540 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x7ef4b0u));  /* 007ef7e2 MOV dword ptr [ESP + 0x18],0x7ef4b0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x7ef4f0u));  /* 007ef7ea MOV dword ptr [ESP + 0x1c],0x7ef4f0 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x463110u));  /* 007ef7f2 MOV dword ptr [ESP + 0x20],0x463110 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x7ef5a0u));  /* 007ef7fa MOV dword ptr [ESP + 0x10],0x7ef5a0 */
    {   /* 007ef802 CALL 0x7c4130 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ef807u);
        recomp_call(c, 0x7c4130u);
    }
    c->eip = 0x7ef802u; recomp_jump(c, 0x7ef807u); return;
}
__attribute__((noinline)) void fn_007ef807(X86 *RECOMP_CTX c) {
    {   /* 007ef807 ADD ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef80a RET */
}
__attribute__((noinline)) void fn_007ef810(X86 *RECOMP_CTX c) {
    {   /* 007ef810 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007ef811 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x31u))) & 0xffu);  /* 007ef813 MOV AL,byte ptr [ESI + 0x31] */
    {   /* 007ef816 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef817 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef819 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7ef81bu; recomp_jump(c, 0x7ef83cu); return; }  /* 007ef81b JBE 0x7ef83c */
    c->eip = 0x7ef81bu; recomp_jump(c, 0x7ef81du); return;
}
__attribute__((noinline)) void fn_007ef81d(X86 *RECOMP_CTX c) {
    {   /* 007ef81d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[6] + 0x12u);  /* 007ef81e LEA EBX,dword ptr [ESI + 0x12] */
    c->eip = 0x7ef81eu; recomp_jump(c, 0x7ef821u); return;
}
__attribute__((noinline)) void fn_007ef821(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007ef821 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 007ef824 MOV EAX,dword ptr [ECX] */
    {   /* 007ef826 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16(c->r[3])) & 0xffffu);  /* 007ef828 MOV DX,word ptr [EBX] */
    {   /* 007ef82b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef82c CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ef82fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ef82cu; recomp_jump(c, 0x7ef82fu); return;
}
__attribute__((noinline)) void fn_007ef82f(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x31u)));  /* 007ef82f MOVZX EAX,byte ptr [ESI + 0x31] */
    {   /* 007ef833 INC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef834 ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef837 CMP EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7ef839u; recomp_jump(c, 0x7ef821u); return; }  /* 007ef839 JL 0x7ef821 */
    c->eip = 0x7ef839u; recomp_jump(c, 0x7ef83bu); return;
}
__attribute__((noinline)) void fn_007ef83b(X86 *RECOMP_CTX c) {
    {   /* 007ef83b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x7ef83bu; recomp_jump(c, 0x7ef83cu); return;
}
__attribute__((noinline)) void fn_007ef83c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007ef83c MOV EDX,dword ptr [ESI] */
    {   /* 007ef83e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007ef840 MOV ECX,ESI */
    {   /* 007ef842 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7ef844u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ef842u; recomp_jump(c, 0x7ef844u); return;
}
__attribute__((noinline)) void fn_007ef844(X86 *RECOMP_CTX c) {
    {   /* 007ef844 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ef845 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef846 RET */
}
__attribute__((noinline)) void fn_007ef850(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 007ef850 MOV EDX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32(c->r[2]);  /* 007ef854 MOV EAX,dword ptr [EDX] */
    fpush(c, (double)rdf32((c->r[0] + 0x1cu)));  /* 007ef856 FLD float ptr [EAX + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007ef859 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 007ef85d FMUL float ptr [0xa4da9c] */
        double v_ = (double)rdf32(0xa4da9cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007ef863 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 007ef864 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 007ef868 FCOMP float ptr [ECX + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[1] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ef86b FNSTSW AX */
    {   /* 007ef86d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x7ef870u; recomp_jump(c, 0x7ef8bdu); return; }  /* 007ef870 JNP 0x7ef8bd */
    c->eip = 0x7ef870u; recomp_jump(c, 0x7ef872u); return;
}
__attribute__((noinline)) void fn_007ef872(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007ef872 MOV EAX,dword ptr [ESI] */
    { const uint32_t left_ = rd32((c->r[0] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa4da9cu);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007ef87d FCOMP float ptr [ECX + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[1] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007ef880 FNSTSW AX */
    {   /* 007ef882 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x7ef885u; recomp_jump(c, 0x7ef8bdu); return; }  /* 007ef885 JNP 0x7ef8bd */
    c->eip = 0x7ef885u; recomp_jump(c, 0x7ef887u); return;
}
__attribute__((noinline)) void fn_007ef887(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 007ef887 MOV ECX,dword ptr [0xb49468] */
    c->r[2] = rd32(c->r[1]);  /* 007ef88d MOV EDX,dword ptr [ECX] */
    {   /* 007ef88f PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef891 PUSH 0x60 */
        uint32_t v_ = 0x60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef893 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7ef896u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7ef893u; recomp_jump(c, 0x7ef896u); return;
}
__attribute__((noinline)) void fn_007ef896(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ef896 MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007ef898 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = (c->r[6] + 0x10u);  /* 007ef89c LEA ECX,dword ptr [ESI + 0x10] */
    wr16((c->r[6] + 0x4u), (uint16_t)(0x60u));  /* 007ef89f MOV word ptr [ESI + 0x4],0x60 */
    wr16((c->r[6] + 0x6u), (uint16_t)(0x1u));  /* 007ef8a5 MOV word ptr [ESI + 0x6],0x1 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 007ef8ab MOV dword ptr [ESI + 0x8],EAX */
    wr32(c->r[6], (uint32_t)(0xa4da68u));  /* 007ef8ae MOV dword ptr [ESI],0xa4da68 */
    {   /* 007ef8b4 CALL 0x8292d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ef8b9u);
        recomp_call(c, 0x8292d0u);
    }
    c->eip = 0x7ef8b4u; recomp_jump(c, 0x7ef8b9u); return;
}
__attribute__((noinline)) void fn_007ef8b9(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007ef8b9 MOV EAX,ESI */
    {   /* 007ef8bb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef8bc RET */
}
__attribute__((noinline)) void fn_007ef8bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007ef8bd MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 007ef8c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef8c2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef8c3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef8c4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef8c5 CALL 0x82c290 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ef8cau);
        recomp_call(c, 0x82c290u);
    }
    c->eip = 0x7ef8c5u; recomp_jump(c, 0x7ef8cau); return;
}
__attribute__((noinline)) void fn_007ef8ca(X86 *RECOMP_CTX c) {
    {   /* 007ef8ca ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef8cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef8ce RET */
}
__attribute__((noinline)) void fn_007ef8d0(X86 *RECOMP_CTX c) {
    {   /* 007ef8d0 MOVAPS XMM0,xmmword ptr [ECX + 0x50] */
        uint32_t s0_ = rd32((c->r[1] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x50u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ef8d4 MOVAPS xmmword ptr [ECX + 0xc0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[1] + 0xc0u) + 0u, s0_);
        wr32((c->r[1] + 0xc0u) + 4u, s1_);
        wr32((c->r[1] + 0xc0u) + 8u, s2_);
        wr32((c->r[1] + 0xc0u) + 12u, s3_);
    }
    {   /* 007ef8db MOVAPS XMM3,xmmword ptr [ECX + 0x40] */
        uint32_t s0_ = rd32((c->r[1] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x40u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ef8df MOVAPS XMM1,xmmword ptr [ECX + 0xc0] */
        uint32_t s0_ = rd32((c->r[1] + 0xc0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xc0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xc0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xc0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007ef8e6 MOVAPS XMM2,xmmword ptr [ECX + 0x20] */
        uint32_t s0_ = rd32((c->r[1] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x20u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007ef8ea MOVAPS XMM5,xmmword ptr [ECX + 0x30] */
        uint32_t s0_ = rd32((c->r[1] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x30u) + 12u);
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ef8ee MOVAPS XMM4,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 007ef8f1 SHUFPS XMM4,XMM3,0x44 */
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
    {   /* 007ef8f5 MOVAPS XMM7,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 007ef8f8 MOVAPS XMM0,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007ef8fb SHUFPS XMM0,XMM5,0x44 */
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
    {   /* 007ef8ff SHUFPS XMM7,XMM3,0xee */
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
    {   /* 007ef903 SHUFPS XMM2,XMM5,0xee */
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
    {   /* 007ef907 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007ef90a MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ef90d SHUFPS XMM3,XMM1,0x55 */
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
    {   /* 007ef911 SHUFPS XMM5,XMM4,0xdd */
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
    {   /* 007ef915 MULPS XMM5,XMM3 */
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
    {   /* 007ef918 SHUFPS XMM0,XMM4,0x88 */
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
    {   /* 007ef91c MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007ef91f MOVAPS XMM6,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007ef922 SHUFPS XMM3,XMM1,0x0 */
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
    {   /* 007ef926 MULPS XMM0,XMM3 */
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
    {   /* 007ef929 SHUFPS XMM6,XMM1,0xaa */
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
    {   /* 007ef92d SHUFPS XMM2,XMM7,0x88 */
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
    {   /* 007ef931 MULPS XMM2,XMM6 */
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
    {   /* 007ef934 ADDPS XMM0,XMM5 */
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
    {   /* 007ef937 ADDPS XMM0,XMM2 */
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
    {   /* 007ef93a MOVAPS xmmword ptr [ECX + 0xd0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[1] + 0xd0u) + 0u, s0_);
        wr32((c->r[1] + 0xd0u) + 4u, s1_);
        wr32((c->r[1] + 0xd0u) + 8u, s2_);
        wr32((c->r[1] + 0xd0u) + 12u, s3_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ef941 RET */
}
__attribute__((noinline)) void fn_007ef950(X86 *RECOMP_CTX c) {
    {   /* 007ef950 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007ef951 MOV EBP,ESP */
    {   /* 007ef953 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ef956 SUB ESP,0x1a4 */
        uint32_t a_ = c->r[4], b_ = 0x1a4u;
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
    {   /* 007ef95c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->fs_base + 0x2cu));  /* 007ef95d MOV EBX,dword ptr FS:[0x2c] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 007ef964 MOV dword ptr [ESP + 0x14],ECX */
    c->r[1] = rd32(0xb54440u);  /* 007ef968 MOV ECX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[3] + c->r[1] * 4u));  /* 007ef96e MOV EAX,dword ptr [EBX + ECX*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007ef971 MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 007ef977 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef978 CMP EDX,dword ptr [EAX + 0x1a8] */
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
    {   /* 007ef97e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ef97fu; recomp_jump(c, 0x7ef9a5u); return; }  /* 007ef97f JAE 0x7ef9a5 */
    c->eip = 0x7ef97fu; recomp_jump(c, 0x7ef981u); return;
}
__attribute__((noinline)) void fn_007ef981(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007ef981 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007ef983 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4daa0u));  /* 007ef989 MOV dword ptr [ECX],0xa4daa0 */
    reob_stop(c,6u,0x7ef98fu); return;  /* 007ef98f RDTSC */
    c->eip = 0x7ef98fu; recomp_jump(c, 0x7ef991u); return;
}
__attribute__((noinline)) void fn_007ef991(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007ef991 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007ef995 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007ef999 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007ef99c ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007ef99f MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7ef99fu; recomp_jump(c, 0x7ef9a5u); return;
}
__attribute__((noinline)) void fn_007ef9a5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 007ef9a5 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 007ef9a8 MOV EAX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 007ef9aa MOV EDX,dword ptr [EAX + 0xc] */
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 007ef9ad MOV EDI,dword ptr [EBP + 0xc] */
    c->r[1] = rd32(c->r[7]);  /* 007ef9b0 MOV ECX,dword ptr [EDI] */
    {   /* 007ef9b2 MOVAPS XMM1,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 007ef9b6 MOV EAX,dword ptr [ECX + 0xc] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 007ef9b9 MOV dword ptr [ESP + 0x18],EDX */
    {   /* 007ef9bd MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 007ef9c3 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 007ef9c6 SHUFPS XMM0,XMM0,0x0 */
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
    {   /* 007ef9ca ADDPS XMM1,XMM0 */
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
    {   /* 007ef9cd MOVAPS xmmword ptr [ESP + 0x20],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 007ef9d2 MOVAPS XMM1,xmmword ptr [ECX + 0x10] */
        uint32_t s0_ = rd32((c->r[1] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 007ef9d6 MOV ECX,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007ef9d9 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 007ef9dd MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007ef9e3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ef9e4 SHUFPS XMM0,XMM0,0x0 */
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
    {   /* 007ef9e8 ADDPS XMM1,XMM0 */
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
    {   /* 007ef9eb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x48u);  /* 007ef9ec LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 007ef9f0 MOVAPS xmmword ptr [ESP + 0x38],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x38u) + 0u, s0_);
        wr32((c->r[4] + 0x38u) + 4u, s1_);
        wr32((c->r[4] + 0x38u) + 8u, s2_);
        wr32((c->r[4] + 0x38u) + 12u, s3_);
    }
    {   /* 007ef9f5 CALL 0x7597e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ef9fau);
        recomp_call(c, 0x7597e0u);
    }
    c->eip = 0x7ef9f5u; recomp_jump(c, 0x7ef9fau); return;
}
__attribute__((noinline)) void fn_007ef9fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 007ef9fa MOV EAX,dword ptr [EBP + 0x10] */
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 007ef9fd FLD float ptr [EAX + 0x8] */
    c->r[2] = rd32((c->r[5] + 0x14u));  /* 007efa00 MOV EDX,dword ptr [EBP + 0x14] */
    {   /* 007efa03 MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wrf32((c->r[4] + 0x130u), fto_float(c, ST(c, 0)));  /* 007efa08 FST float ptr [ESP + 0x130] */
    wr32((c->r[4] + 0x88u), (uint32_t)(c->r[0]));  /* 007efa0f MOV dword ptr [ESP + 0x88],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007efa16 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 007efa1a FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 007efa1e MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[1]));  /* 007efa21 MOV dword ptr [ESP + 0x8c],ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007efa28 MOV ECX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[2]));  /* 007efa2b MOV dword ptr [ESP + 0x90],EDX */
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 007efa32 MOV EDX,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[1]));  /* 007efa35 MOV dword ptr [ESP + 0x94],ECX */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 007efa3c MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 007efa40 MOVAPS xmmword ptr [ESP + 0xa0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xa0u) + 0u, s0_);
        wr32((c->r[4] + 0xa0u) + 4u, s1_);
        wr32((c->r[4] + 0xa0u) + 8u, s2_);
        wr32((c->r[4] + 0xa0u) + 12u, s3_);
    }
    {   /* 007efa48 MOVAPS XMM0,xmmword ptr [ESP + 0x50] */
        uint32_t s0_ = rd32((c->r[4] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x50u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(c->r[2]));  /* 007efa4d MOV dword ptr [ESP + 0x98],EDX */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 007efa54 MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0xe0u), (uint32_t)(c->r[1]));  /* 007efa58 MOV dword ptr [ESP + 0xe0],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 007efa5f MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 007efa63 MOVAPS xmmword ptr [ESP + 0xb0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xb0u) + 0u, s0_);
        wr32((c->r[4] + 0xb0u) + 4u, s1_);
        wr32((c->r[4] + 0xb0u) + 8u, s2_);
        wr32((c->r[4] + 0xb0u) + 12u, s3_);
    }
    {   /* 007efa6b MOVAPS XMM0,xmmword ptr [ESP + 0x60] */
        uint32_t s0_ = rd32((c->r[4] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32((c->r[4] + 0xe4u), (uint32_t)(c->r[2]));  /* 007efa70 MOV dword ptr [ESP + 0xe4],EDX */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 007efa77 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 007efa7b MOVAPS xmmword ptr [ESP + 0xc0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xc0u) + 0u, s0_);
        wr32((c->r[4] + 0xc0u) + 4u, s1_);
        wr32((c->r[4] + 0xc0u) + 8u, s2_);
        wr32((c->r[4] + 0xc0u) + 12u, s3_);
    }
    {   /* 007efa83 MOVAPS XMM0,xmmword ptr [ESP + 0x70] */
        uint32_t s0_ = rd32((c->r[4] + 0x70u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x70u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x70u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x70u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32((c->r[4] + 0xe8u), (uint32_t)(c->r[1]));  /* 007efa88 MOV dword ptr [ESP + 0xe8],ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 007efa8f MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 007efa93 MOVAPS xmmword ptr [ESP + 0xd0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xd0u) + 0u, s0_);
        wr32((c->r[4] + 0xd0u) + 4u, s1_);
        wr32((c->r[4] + 0xd0u) + 8u, s2_);
        wr32((c->r[4] + 0xd0u) + 12u, s3_);
    }
    {   /* 007efa9b MOVSS XMM0,dword ptr [ESP + 0x1c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x1cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    wr32((c->r[4] + 0xecu), (uint32_t)(c->r[2]));  /* 007efaa1 MOV dword ptr [ESP + 0xec],EDX */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 007efaa8 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0xf0u), (uint32_t)(c->r[1]));  /* 007efaac MOV dword ptr [ESP + 0xf0],ECX */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 007efab3 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 007efab7 SHUFPS XMM0,XMM0,0x0 */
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
    wr32((c->r[4] + 0xf4u), (uint32_t)(c->r[2]));  /* 007efabb MOV dword ptr [ESP + 0xf4],EDX */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 007efac2 MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 007efac6 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007efac9 ADDPS XMM1,xmmword ptr [ESP + 0x20] */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x20u) + 0u));
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x20u) + 4u));
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x20u) + 8u));
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x20u) + 12u));
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007eface ADD EAX,0x10 */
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
    wr32((c->r[4] + 0xf8u), (uint32_t)(c->r[1]));  /* 007efad1 MOV dword ptr [ESP + 0xf8],ECX */
    {   /* 007efad8 MOVAPS xmmword ptr [ESP + 0x100],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x100u) + 0u, s0_);
        wr32((c->r[4] + 0x100u) + 4u, s1_);
        wr32((c->r[4] + 0x100u) + 8u, s2_);
        wr32((c->r[4] + 0x100u) + 12u, s3_);
    }
    {   /* 007efae0 ADDPS XMM0,xmmword ptr [ESP + 0x30] */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x30u) + 0u));
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x30u) + 4u));
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x30u) + 8u));
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x30u) + 12u));
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007efae5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x84u);  /* 007efae6 LEA ECX,dword ptr [ESP + 0x84] */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[6]));  /* 007efaed MOV dword ptr [ESP + 0x84],ESI */
    wr32((c->r[4] + 0x88u), (uint32_t)(c->r[7]));  /* 007efaf4 MOV dword ptr [ESP + 0x88],EDI */
    wr32((c->r[4] + 0x100u), (uint32_t)(c->r[2]));  /* 007efafb MOV dword ptr [ESP + 0x100],EDX */
    wr32((c->r[4] + 0x138u), (uint32_t)(0x3c23d70au));  /* 007efb02 MOV dword ptr [ESP + 0x138],0x3c23d70a */
    {   /* 007efb0d MOVAPS xmmword ptr [ESP + 0x114],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x114u) + 0u, s0_);
        wr32((c->r[4] + 0x114u) + 4u, s1_);
        wr32((c->r[4] + 0x114u) + 8u, s2_);
        wr32((c->r[4] + 0x114u) + 12u, s3_);
    }
    {   /* 007efb15 MOVAPS xmmword ptr [ESP + 0x124],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x124u) + 0u, s0_);
        wr32((c->r[4] + 0x124u) + 4u, s1_);
        wr32((c->r[4] + 0x124u) + 8u, s2_);
        wr32((c->r[4] + 0x124u) + 12u, s3_);
    }
    {   /* 007efb1d CALL 0x82b570 */
        c->r[4] -= 4; wr32(c->r[4], 0x7efb22u);
        recomp_call(c, 0x82b570u);
    }
    c->eip = 0x7efb1du; recomp_jump(c, 0x7efb22u); return;
}
__attribute__((noinline)) void fn_007efb22(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 007efb22 MOV ECX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[3] + c->r[1] * 4u));  /* 007efb28 MOV EAX,dword ptr [EBX + ECX*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007efb2b MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 007efb31 CMP EDX,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7efb37u; recomp_jump(c, 0x7efb5du); return; }  /* 007efb37 JAE 0x7efb5d */
    c->eip = 0x7efb37u; recomp_jump(c, 0x7efb39u); return;
}
__attribute__((noinline)) void fn_007efb39(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 007efb39 MOV EBX,EAX */
    c->r[1] = rd32((c->r[3] + 0x1a4u));  /* 007efb3b MOV ECX,dword ptr [EBX + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007efb41 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7efb47u); return;  /* 007efb47 RDTSC */
    c->eip = 0x7efb47u; recomp_jump(c, 0x7efb49u); return;
}
__attribute__((noinline)) void fn_007efb49(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007efb49 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007efb4d MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007efb51 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007efb54 ADD ECX,0xc */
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
    wr32((c->r[3] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007efb57 MOV dword ptr [EBX + 0x1a4],ECX */
    c->eip = 0x7efb57u; recomp_jump(c, 0x7efb5du); return;
}
__attribute__((noinline)) void fn_007efb5d(X86 *RECOMP_CTX c) {
    {   /* 007efb5d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007efb5e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007efb5f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007efb60 MOV ESP,EBP */
    {   /* 007efb62 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007efb63 RET 0x10 */
}
__attribute__((noinline)) void fn_007efb70(X86 *RECOMP_CTX c) {
    {   /* 007efb70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007efb71 MOV EBP,ESP */
    {   /* 007efb73 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007efb76 SUB ESP,0x1d4 */
        uint32_t a_ = c->r[4], b_ = 0x1d4u;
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
    c->r[1] = rd32(0xb54440u);  /* 007efb7c MOV ECX,dword ptr [0xb54440] */
    {   /* 007efb82 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->fs_base + 0x2cu));  /* 007efb83 MOV EBX,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[3] + c->r[1] * 4u));  /* 007efb8a MOV EAX,dword ptr [EBX + ECX*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007efb8d MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 007efb93 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007efb94 CMP EDX,dword ptr [EAX + 0x1a8] */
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
    {   /* 007efb9a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x7efb9bu; recomp_jump(c, 0x7efbc1u); return; }  /* 007efb9b JAE 0x7efbc1 */
    c->eip = 0x7efb9bu; recomp_jump(c, 0x7efb9du); return;
}
__attribute__((noinline)) void fn_007efb9d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007efb9d MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007efb9f MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4daa0u));  /* 007efba5 MOV dword ptr [ECX],0xa4daa0 */
    reob_stop(c,6u,0x7efbabu); return;  /* 007efbab RDTSC */
    c->eip = 0x7efbabu; recomp_jump(c, 0x7efbadu); return;
}
__attribute__((noinline)) void fn_007efbad(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007efbad MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007efbb1 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007efbb5 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007efbb8 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007efbbb MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7efbbbu; recomp_jump(c, 0x7efbc1u); return;
}
__attribute__((noinline)) void fn_007efbc1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 007efbc1 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 007efbc4 MOV EAX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 007efbc6 MOV EDX,dword ptr [EAX + 0xc] */
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 007efbc9 MOV EDI,dword ptr [EBP + 0xc] */
    c->r[1] = rd32(c->r[7]);  /* 007efbcc MOV ECX,dword ptr [EDI] */
    {   /* 007efbce MOVAPS XMM1,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 007efbd2 MOV EAX,dword ptr [ECX + 0xc] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 007efbd5 MOV dword ptr [ESP + 0x18],EDX */
    {   /* 007efbd9 MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 007efbdf MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 007efbe2 SHUFPS XMM0,XMM0,0x0 */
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
    {   /* 007efbe6 ADDPS XMM1,XMM0 */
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
    {   /* 007efbe9 MOVAPS xmmword ptr [ESP + 0x30],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 007efbee MOVAPS XMM1,xmmword ptr [ECX + 0x10] */
        uint32_t s0_ = rd32((c->r[1] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 007efbf2 MOV ECX,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007efbf5 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 007efbf9 MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007efbff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007efc00 SHUFPS XMM0,XMM0,0x0 */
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
    {   /* 007efc04 ADDPS XMM1,XMM0 */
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
    {   /* 007efc07 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x78u);  /* 007efc08 LEA ECX,dword ptr [ESP + 0x78] */
    {   /* 007efc0c MOVAPS xmmword ptr [ESP + 0x28],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x28u) + 0u, s0_);
        wr32((c->r[4] + 0x28u) + 4u, s1_);
        wr32((c->r[4] + 0x28u) + 8u, s2_);
        wr32((c->r[4] + 0x28u) + 12u, s3_);
    }
    {   /* 007efc11 CALL 0x7597e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7efc16u);
        recomp_call(c, 0x7597e0u);
    }
    c->eip = 0x7efc11u; recomp_jump(c, 0x7efc16u); return;
}
__attribute__((noinline)) void fn_007efc16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 007efc16 MOV EAX,dword ptr [EBP + 0x10] */
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 007efc19 FLD float ptr [EAX + 0x8] */
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 007efc1c MOV EDX,dword ptr [EDI + 0x8] */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007efc1f MOV ECX,dword ptr [ESI + 0x8] */
    wrf32((c->r[4] + 0x160u), fto_float(c, ST(c, 0)));  /* 007efc22 FST float ptr [ESP + 0x160] */
    {   /* 007efc29 MOVAPS XMM0,xmmword ptr [ESP + 0x70] */
        uint32_t s0_ = rd32((c->r[4] + 0x70u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x70u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x70u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x70u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007efc2e FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007efc32 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xb8u), (uint32_t)(c->r[0]));  /* 007efc34 MOV dword ptr [ESP + 0xb8],EAX */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[0]));  /* 007efc3b MOV dword ptr [ESP + 0xbc],EAX */
    wr32((c->r[4] + 0xc0u), (uint32_t)(c->r[0]));  /* 007efc42 MOV dword ptr [ESP + 0xc0],EAX */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 007efc49 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 007efc4d MOVAPS xmmword ptr [ESP + 0xd0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xd0u) + 0u, s0_);
        wr32((c->r[4] + 0xd0u) + 4u, s1_);
        wr32((c->r[4] + 0xd0u) + 8u, s2_);
        wr32((c->r[4] + 0xd0u) + 12u, s3_);
    }
    {   /* 007efc55 MOVAPS XMM0,xmmword ptr [ESP + 0x80] */
        uint32_t s0_ = rd32((c->r[4] + 0x80u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x80u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x80u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x80u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32((c->r[4] + 0xc4u), (uint32_t)(c->r[1]));  /* 007efc5d MOV dword ptr [ESP + 0xc4],ECX */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 007efc64 MOV ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0xc8u), (uint32_t)(c->r[2]));  /* 007efc68 MOV dword ptr [ESP + 0xc8],EDX */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 007efc6f MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 007efc73 MOVAPS xmmword ptr [ESP + 0xe0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xe0u) + 0u, s0_);
        wr32((c->r[4] + 0xe0u) + 4u, s1_);
        wr32((c->r[4] + 0xe0u) + 8u, s2_);
        wr32((c->r[4] + 0xe0u) + 12u, s3_);
    }
    {   /* 007efc7b MOVAPS XMM0,xmmword ptr [ESP + 0x90] */
        uint32_t s0_ = rd32((c->r[4] + 0x90u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x90u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x90u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x90u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32((c->r[4] + 0x110u), (uint32_t)(c->r[0]));  /* 007efc83 MOV dword ptr [ESP + 0x110],EAX */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 007efc8a MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 007efc8e MOVAPS xmmword ptr [ESP + 0xf0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xf0u) + 0u, s0_);
        wr32((c->r[4] + 0xf0u) + 4u, s1_);
        wr32((c->r[4] + 0xf0u) + 8u, s2_);
        wr32((c->r[4] + 0xf0u) + 12u, s3_);
    }
    {   /* 007efc96 MOVAPS XMM0,xmmword ptr [ESP + 0xa0] */
        uint32_t s0_ = rd32((c->r[4] + 0xa0u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0xa0u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0xa0u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0xa0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32((c->r[4] + 0x114u), (uint32_t)(c->r[1]));  /* 007efc9e MOV dword ptr [ESP + 0x114],ECX */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 007efca5 MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x118u), (uint32_t)(c->r[2]));  /* 007efca9 MOV dword ptr [ESP + 0x118],EDX */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 007efcb0 MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x11cu), (uint32_t)(c->r[0]));  /* 007efcb4 MOV dword ptr [ESP + 0x11c],EAX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 007efcbb MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 007efcbf MOVAPS xmmword ptr [ESP + 0x100],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x100u) + 0u, s0_);
        wr32((c->r[4] + 0x100u) + 4u, s1_);
        wr32((c->r[4] + 0x100u) + 8u, s2_);
        wr32((c->r[4] + 0x100u) + 12u, s3_);
    }
    {   /* 007efcc7 MOVSS XMM0,dword ptr [ESP + 0x18] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x18u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    wr32((c->r[4] + 0x120u), (uint32_t)(c->r[1]));  /* 007efccd MOV dword ptr [ESP + 0x120],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 007efcd4 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x124u), (uint32_t)(c->r[2]));  /* 007efcd8 MOV dword ptr [ESP + 0x124],EDX */
    {   /* 007efcdf SHUFPS XMM0,XMM0,0x0 */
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
    c->r[2] = (c->r[4] + 0x40u);  /* 007efce3 LEA EDX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x128u), (uint32_t)(c->r[0]));  /* 007efce7 MOV dword ptr [ESP + 0x128],EAX */
    {   /* 007efcee MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007efcf1 ADDPS XMM1,xmmword ptr [ESP + 0x30] */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x30u) + 0u));
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x30u) + 4u));
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x30u) + 8u));
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x30u) + 12u));
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007efcf6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 007efcf7 LEA EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x130u), (uint32_t)(c->r[1]));  /* 007efcfb MOV dword ptr [ESP + 0x130],ECX */
    {   /* 007efd02 MOVAPS xmmword ptr [ESP + 0x134],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x134u) + 0u, s0_);
        wr32((c->r[4] + 0x134u) + 4u, s1_);
        wr32((c->r[4] + 0x134u) + 8u, s2_);
        wr32((c->r[4] + 0x134u) + 12u, s3_);
    }
    {   /* 007efd0a ADDPS XMM0,xmmword ptr [ESP + 0x24] */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x24u) + 0u));
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x24u) + 4u));
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x24u) + 8u));
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x24u) + 12u));
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    {   /* 007efd0f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xb8u);  /* 007efd10 LEA ECX,dword ptr [ESP + 0xb8] */
    wr32((c->r[4] + 0xb8u), (uint32_t)(c->r[6]));  /* 007efd17 MOV dword ptr [ESP + 0xb8],ESI */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[7]));  /* 007efd1e MOV dword ptr [ESP + 0xbc],EDI */
    wr32((c->r[4] + 0x16cu), (uint32_t)(0x3c23d70au));  /* 007efd25 MOV dword ptr [ESP + 0x16c],0x3c23d70a */
    {   /* 007efd30 MOVAPS xmmword ptr [ESP + 0x148],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x148u) + 0u, s0_);
        wr32((c->r[4] + 0x148u) + 4u, s1_);
        wr32((c->r[4] + 0x148u) + 8u, s2_);
        wr32((c->r[4] + 0x148u) + 12u, s3_);
    }
    {   /* 007efd38 MOVAPS xmmword ptr [ESP + 0x158],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x158u) + 0u, s0_);
        wr32((c->r[4] + 0x158u) + 4u, s1_);
        wr32((c->r[4] + 0x158u) + 8u, s2_);
        wr32((c->r[4] + 0x158u) + 12u, s3_);
    }
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[6]));  /* 007efd40 MOV dword ptr [ESP + 0x68],ESI */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[7]));  /* 007efd44 MOV dword ptr [ESP + 0x6c],EDI */
    {   /* 007efd48 CALL 0x82b470 */
        c->r[4] -= 4; wr32(c->r[4], 0x7efd4du);
        recomp_call(c, 0x82b470u);
    }
    c->eip = 0x7efd48u; recomp_jump(c, 0x7efd4du); return;
}
__attribute__((noinline)) void fn_007efd4d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 007efd4d MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 007efd51 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7efd53u; recomp_jump(c, 0x7efd62u); return; }  /* 007efd53 JE 0x7efd62 */
    c->eip = 0x7efd53u; recomp_jump(c, 0x7efd55u); return;
}
__attribute__((noinline)) void fn_007efd55(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007efd55 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[2] = rd32(c->r[1]);  /* 007efd58 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x40u);  /* 007efd5a LEA EAX,dword ptr [ESP + 0x40] */
    {   /* 007efd5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007efd5f CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7efd62u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7efd5fu; recomp_jump(c, 0x7efd62u); return;
}
__attribute__((noinline)) void fn_007efd62(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 007efd62 MOV ECX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[3] + c->r[1] * 4u));  /* 007efd68 MOV EAX,dword ptr [EBX + ECX*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007efd6b MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 007efd71 CMP EDX,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7efd77u; recomp_jump(c, 0x7efd9du); return; }  /* 007efd77 JAE 0x7efd9d */
    c->eip = 0x7efd77u; recomp_jump(c, 0x7efd79u); return;
}
__attribute__((noinline)) void fn_007efd79(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007efd79 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007efd7b MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007efd81 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7efd87u); return;  /* 007efd87 RDTSC */
    c->eip = 0x7efd87u; recomp_jump(c, 0x7efd89u); return;
}
__attribute__((noinline)) void fn_007efd89(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007efd89 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007efd8d MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007efd91 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007efd94 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007efd97 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7efd97u; recomp_jump(c, 0x7efd9du); return;
}
__attribute__((noinline)) void fn_007efd9d(X86 *RECOMP_CTX c) {
    {   /* 007efd9d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007efd9e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007efd9f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007efda0 MOV ESP,EBP */
    {   /* 007efda2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007efda3 RET */
}
__attribute__((noinline)) void fn_007efdb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007efdb0 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007efdb4 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 007efdb8 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 007efdbc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 007efdbd MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 007efdc1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007efdc2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007efdc3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007efdc4 CALL 0x7efb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x7efdc9u);
        recomp_call(c, 0x7efb70u);
    }
    c->eip = 0x7efdc4u; recomp_jump(c, 0x7efdc9u); return;
}
__attribute__((noinline)) void fn_007efdc9(X86 *RECOMP_CTX c) {
    {   /* 007efdc9 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007efdcc RET 0x10 */
}
__attribute__((noinline)) void fn_007efdd0(X86 *RECOMP_CTX c) {
    {   /* 007efdd0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007efdd1 MOV EBP,ESP */
    {   /* 007efdd3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007efdd6 SUB ESP,0x194 */
        uint32_t a_ = c->r[4], b_ = 0x194u;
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
    c->r[1] = rd32(0xb54440u);  /* 007efddc MOV ECX,dword ptr [0xb54440] */
    {   /* 007efde2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->fs_base + 0x2cu));  /* 007efde3 MOV EBX,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[3] + c->r[1] * 4u));  /* 007efdea MOV EAX,dword ptr [EBX + ECX*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007efded MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 007efdf3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007efdf4 CMP EDX,dword ptr [EAX + 0x1a8] */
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
    {   /* 007efdfa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x7efdfbu; recomp_jump(c, 0x7efe21u); return; }  /* 007efdfb JAE 0x7efe21 */
    c->eip = 0x7efdfbu; recomp_jump(c, 0x7efdfdu); return;
}
__attribute__((noinline)) void fn_007efdfd(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007efdfd MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007efdff MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4daa0u));  /* 007efe05 MOV dword ptr [ECX],0xa4daa0 */
    reob_stop(c,6u,0x7efe0bu); return;  /* 007efe0b RDTSC */
    c->eip = 0x7efe0bu; recomp_jump(c, 0x7efe0du); return;
}
__attribute__((noinline)) void fn_007efe0d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007efe0d MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007efe11 MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007efe15 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007efe18 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007efe1b MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7efe1bu; recomp_jump(c, 0x7efe21u); return;
}
__attribute__((noinline)) void fn_007efe21(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 007efe21 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 007efe24 MOV EAX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 007efe26 MOV EDX,dword ptr [EAX + 0xc] */
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 007efe29 MOV EDI,dword ptr [EBP + 0xc] */
    c->r[1] = rd32(c->r[7]);  /* 007efe2c MOV ECX,dword ptr [EDI] */
    {   /* 007efe2e MOVAPS XMM1,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 007efe32 MOV EAX,dword ptr [ECX + 0xc] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 007efe35 MOV dword ptr [ESP + 0xc],EDX */
    {   /* 007efe39 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 007efe3f MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 007efe42 SHUFPS XMM0,XMM0,0x0 */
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
    {   /* 007efe46 ADDPS XMM1,XMM0 */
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
    {   /* 007efe49 MOVAPS xmmword ptr [ESP + 0x20],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 007efe4e MOVAPS XMM1,xmmword ptr [ECX + 0x10] */
        uint32_t s0_ = rd32((c->r[1] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 007efe52 MOV ECX,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007efe55 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 007efe59 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007efe5f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007efe60 SHUFPS XMM0,XMM0,0x0 */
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
    {   /* 007efe64 ADDPS XMM1,XMM0 */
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
    {   /* 007efe67 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 007efe68 LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 007efe6c MOVAPS xmmword ptr [ESP + 0x18],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x18u) + 0u, s0_);
        wr32((c->r[4] + 0x18u) + 4u, s1_);
        wr32((c->r[4] + 0x18u) + 8u, s2_);
        wr32((c->r[4] + 0x18u) + 12u, s3_);
    }
    {   /* 007efe71 CALL 0x7597e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7efe76u);
        recomp_call(c, 0x7597e0u);
    }
    c->eip = 0x7efe71u; recomp_jump(c, 0x7efe76u); return;
}
__attribute__((noinline)) void fn_007efe76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 007efe76 MOV EAX,dword ptr [EBP + 0x10] */
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 007efe79 FLD float ptr [EAX + 0x8] */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007efe7c MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 007efe7f MOVAPS XMM0,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wrf32((c->r[4] + 0x120u), fto_float(c, ST(c, 0)));  /* 007efe84 FST float ptr [ESP + 0x120] */
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 007efe8b MOV EDX,dword ptr [EDI + 0x8] */
    {   /* 007efe8e FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007efe92 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007efe94 MOVAPS xmmword ptr [ESP + 0x90],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x90u) + 0u, s0_);
        wr32((c->r[4] + 0x90u) + 4u, s1_);
        wr32((c->r[4] + 0x90u) + 8u, s2_);
        wr32((c->r[4] + 0x90u) + 12u, s3_);
    }
    {   /* 007efe9c MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[1]));  /* 007efea1 MOV dword ptr [ESP + 0x84],ECX */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 007efea8 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 007efeac MOVAPS xmmword ptr [ESP + 0xa0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xa0u) + 0u, s0_);
        wr32((c->r[4] + 0xa0u) + 4u, s1_);
        wr32((c->r[4] + 0xa0u) + 8u, s2_);
        wr32((c->r[4] + 0xa0u) + 12u, s3_);
    }
    {   /* 007efeb4 MOVAPS XMM0,xmmword ptr [ESP + 0x50] */
        uint32_t s0_ = rd32((c->r[4] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x50u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[0]));  /* 007efeb9 MOV dword ptr [ESP + 0x78],EAX */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 007efebd MOV dword ptr [ESP + 0x7c],EAX */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[0]));  /* 007efec1 MOV dword ptr [ESP + 0x80],EAX */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 007efec8 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 007efecc MOVAPS xmmword ptr [ESP + 0xb0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xb0u) + 0u, s0_);
        wr32((c->r[4] + 0xb0u) + 4u, s1_);
        wr32((c->r[4] + 0xb0u) + 8u, s2_);
        wr32((c->r[4] + 0xb0u) + 12u, s3_);
    }
    {   /* 007efed4 MOVAPS XMM0,xmmword ptr [ESP + 0x60] */
        uint32_t s0_ = rd32((c->r[4] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32((c->r[4] + 0xd4u), (uint32_t)(c->r[1]));  /* 007efed9 MOV dword ptr [ESP + 0xd4],ECX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007efee0 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x88u), (uint32_t)(c->r[2]));  /* 007efee4 MOV dword ptr [ESP + 0x88],EDX */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 007efeeb MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 007efeef MOVAPS xmmword ptr [ESP + 0xc0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xc0u) + 0u, s0_);
        wr32((c->r[4] + 0xc0u) + 4u, s1_);
        wr32((c->r[4] + 0xc0u) + 8u, s2_);
        wr32((c->r[4] + 0xc0u) + 12u, s3_);
    }
    {   /* 007efef7 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    wr32((c->r[4] + 0xd0u), (uint32_t)(c->r[0]));  /* 007efefd MOV dword ptr [ESP + 0xd0],EAX */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 007eff04 MOV EAX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0xe0u), (uint32_t)(c->r[1]));  /* 007eff08 MOV dword ptr [ESP + 0xe0],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 007eff0f MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 007eff13 SHUFPS XMM0,XMM0,0x0 */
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
    wr32((c->r[4] + 0xd8u), (uint32_t)(c->r[2]));  /* 007eff17 MOV dword ptr [ESP + 0xd8],EDX */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 007eff1e MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0xdcu), (uint32_t)(c->r[0]));  /* 007eff22 MOV dword ptr [ESP + 0xdc],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007eff29 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 007eff2d MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007eff30 ADDPS XMM1,xmmword ptr [ESP + 0x20] */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x20u) + 0u));
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x20u) + 4u));
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x20u) + 8u));
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x20u) + 12u));
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    wr32((c->r[4] + 0xecu), (uint32_t)(c->r[1]));  /* 007eff35 MOV dword ptr [ESP + 0xec],ECX */
    {   /* 007eff3c MOVAPS xmmword ptr [ESP + 0xf0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xf0u) + 0u, s0_);
        wr32((c->r[4] + 0xf0u) + 4u, s1_);
        wr32((c->r[4] + 0xf0u) + 8u, s2_);
        wr32((c->r[4] + 0xf0u) + 12u, s3_);
    }
    {   /* 007eff44 ADDPS XMM0,xmmword ptr [ESP + 0x10] */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x10u) + 0u));
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x10u) + 4u));
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x10u) + 8u));
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x10u) + 12u));
        c->xmm[0][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[0][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[0][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[0][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    c->r[1] = (c->r[4] + 0x70u);  /* 007eff49 LEA ECX,dword ptr [ESP + 0x70] */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[6]));  /* 007eff4d MOV dword ptr [ESP + 0x70],ESI */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[7]));  /* 007eff51 MOV dword ptr [ESP + 0x74],EDI */
    wr32((c->r[4] + 0xe4u), (uint32_t)(c->r[2]));  /* 007eff55 MOV dword ptr [ESP + 0xe4],EDX */
    wr32((c->r[4] + 0xe8u), (uint32_t)(c->r[0]));  /* 007eff5c MOV dword ptr [ESP + 0xe8],EAX */
    wr32((c->r[4] + 0x124u), (uint32_t)(0x3c23d70au));  /* 007eff63 MOV dword ptr [ESP + 0x124],0x3c23d70a */
    {   /* 007eff6e MOVAPS xmmword ptr [ESP + 0x100],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x100u) + 0u, s0_);
        wr32((c->r[4] + 0x100u) + 4u, s1_);
        wr32((c->r[4] + 0x100u) + 8u, s2_);
        wr32((c->r[4] + 0x100u) + 12u, s3_);
    }
    {   /* 007eff76 MOVAPS xmmword ptr [ESP + 0x110],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x110u) + 0u, s0_);
        wr32((c->r[4] + 0x110u) + 4u, s1_);
        wr32((c->r[4] + 0x110u) + 8u, s2_);
        wr32((c->r[4] + 0x110u) + 12u, s3_);
    }
    {   /* 007eff7e CALL 0x7ef8d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eff83u);
        recomp_call(c, 0x7ef8d0u);
    }
    c->eip = 0x7eff7eu; recomp_jump(c, 0x7eff83u); return;
}
__attribute__((noinline)) void fn_007eff83(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xf0u);  /* 007eff83 LEA EDX,dword ptr [ESP + 0xf0] */
    {   /* 007eff8a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x74u);  /* 007eff8b LEA ECX,dword ptr [ESP + 0x74] */
    {   /* 007eff8f CALL 0x82a670 */
        c->r[4] -= 4; wr32(c->r[4], 0x7eff94u);
        recomp_call(c, 0x82a670u);
    }
    c->eip = 0x7eff8fu; recomp_jump(c, 0x7eff94u); return;
}
__attribute__((noinline)) void fn_007eff94(X86 *RECOMP_CTX c) {
    {   /* 007eff94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7eff96u; recomp_jump(c, 0x7effa2u); return; }  /* 007eff96 JNE 0x7effa2 */
    c->eip = 0x7eff96u; recomp_jump(c, 0x7eff98u); return;
}
__attribute__((noinline)) void fn_007eff98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007eff98 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 007eff9b MOV EAX,dword ptr [ECX] */
    {   /* 007eff9d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eff9e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007eff9f CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7effa2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7eff9fu; recomp_jump(c, 0x7effa2u); return;
}
__attribute__((noinline)) void fn_007effa2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 007effa2 MOV ECX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[3] + c->r[1] * 4u));  /* 007effa8 MOV EAX,dword ptr [EBX + ECX*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007effab MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 007effb1 CMP EDX,dword ptr [EAX + 0x1a8] */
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
    if (!c->eflags_cf) { c->eip = 0x7effb7u; recomp_jump(c, 0x7effddu); return; }  /* 007effb7 JAE 0x7effdd */
    c->eip = 0x7effb7u; recomp_jump(c, 0x7effb9u); return;
}
__attribute__((noinline)) void fn_007effb9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007effb9 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007effbb MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007effc1 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7effc7u); return;  /* 007effc7 RDTSC */
    c->eip = 0x7effc7u; recomp_jump(c, 0x7effc9u); return;
}
__attribute__((noinline)) void fn_007effc9(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007effc9 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007effcd MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007effd1 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 007effd4 ADD ECX,0xc */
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007effd7 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7effd7u; recomp_jump(c, 0x7effddu); return;
}
__attribute__((noinline)) void fn_007effdd(X86 *RECOMP_CTX c) {
    {   /* 007effdd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007effde POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007effdf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007effe0 MOV ESP,EBP */
    {   /* 007effe2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007effe3 RET */
}
__attribute__((noinline)) void fn_007efff0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007efff0 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007efff4 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 007efff8 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 007efffc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 007efffd MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 007f0001 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007f0002 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007f0003 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007f0004 CALL 0x7efdd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7f0009u);
        recomp_call(c, 0x7efdd0u);
    }
    c->eip = 0x7f0004u; recomp_jump(c, 0x7f0009u); return;
}
bool unit_007ecd65(X86* c, uint32_t va) {
    switch (va) {
    case 0x7ecd65: fn_007ecd65(c); return true;
    case 0x7ecd9c: fn_007ecd9c(c); return true;
    case 0x7ecd9e: fn_007ecd9e(c); return true;
    case 0x7ecda0: fn_007ecda0(c); return true;
    case 0x7ecdbe: fn_007ecdbe(c); return true;
    case 0x7ecdce: fn_007ecdce(c); return true;
    case 0x7ecde2: fn_007ecde2(c); return true;
    case 0x7ecdf0: fn_007ecdf0(c); return true;
    case 0x7ece1a: fn_007ece1a(c); return true;
    case 0x7ece2a: fn_007ece2a(c); return true;
    case 0x7ece3e: fn_007ece3e(c); return true;
    case 0x7ece60: fn_007ece60(c); return true;
    case 0x7ece94: fn_007ece94(c); return true;
    case 0x7ecf2a: fn_007ecf2a(c); return true;
    case 0x7ecf83: fn_007ecf83(c); return true;
    case 0x7ecfb2: fn_007ecfb2(c); return true;
    case 0x7ecfbf: fn_007ecfbf(c); return true;
    case 0x7ecfd9: fn_007ecfd9(c); return true;
    case 0x7ecfe6: fn_007ecfe6(c); return true;
    case 0x7ed004: fn_007ed004(c); return true;
    case 0x7ed01a: fn_007ed01a(c); return true;
    case 0x7ed030: fn_007ed030(c); return true;
    case 0x7ed03f: fn_007ed03f(c); return true;
    case 0x7ed045: fn_007ed045(c); return true;
    case 0x7ed07c: fn_007ed07c(c); return true;
    case 0x7ed07e: fn_007ed07e(c); return true;
    case 0x7ed080: fn_007ed080(c); return true;
    case 0x7ed09e: fn_007ed09e(c); return true;
    case 0x7ed0ae: fn_007ed0ae(c); return true;
    case 0x7ed0c2: fn_007ed0c2(c); return true;
    case 0x7ed0d0: fn_007ed0d0(c); return true;
    case 0x7ed0fa: fn_007ed0fa(c); return true;
    case 0x7ed10a: fn_007ed10a(c); return true;
    case 0x7ed11e: fn_007ed11e(c); return true;
    case 0x7ed140: fn_007ed140(c); return true;
    case 0x7ed1e3: fn_007ed1e3(c); return true;
    case 0x7ed1f0: fn_007ed1f0(c); return true;
    case 0x7ed20e: fn_007ed20e(c); return true;
    case 0x7ed21e: fn_007ed21e(c); return true;
    case 0x7ed232: fn_007ed232(c); return true;
    case 0x7ed240: fn_007ed240(c); return true;
    case 0x7ed259: fn_007ed259(c); return true;
    case 0x7ed260: fn_007ed260(c); return true;
    case 0x7ed290: fn_007ed290(c); return true;
    case 0x7ed2a0: fn_007ed2a0(c); return true;
    case 0x7ed2d0: fn_007ed2d0(c); return true;
    case 0x7ed2e0: fn_007ed2e0(c); return true;
    case 0x7ed313: fn_007ed313(c); return true;
    case 0x7ed320: fn_007ed320(c); return true;
    case 0x7ed353: fn_007ed353(c); return true;
    case 0x7ed360: fn_007ed360(c); return true;
    case 0x7ed38c: fn_007ed38c(c); return true;
    case 0x7ed390: fn_007ed390(c); return true;
    case 0x7ed39c: fn_007ed39c(c); return true;
    case 0x7ed3d1: fn_007ed3d1(c); return true;
    case 0x7ed3e4: fn_007ed3e4(c); return true;
    case 0x7ed3f6: fn_007ed3f6(c); return true;
    case 0x7ed400: fn_007ed400(c); return true;
    case 0x7ed442: fn_007ed442(c); return true;
    case 0x7ed47c: fn_007ed47c(c); return true;
    case 0x7ed490: fn_007ed490(c); return true;
    case 0x7ed4a0: fn_007ed4a0(c); return true;
    case 0x7ed4d4: fn_007ed4d4(c); return true;
    case 0x7ed4e0: fn_007ed4e0(c); return true;
    case 0x7ed4f0: fn_007ed4f0(c); return true;
    case 0x7ed524: fn_007ed524(c); return true;
    case 0x7ed540: fn_007ed540(c); return true;
    case 0x7ed56e: fn_007ed56e(c); return true;
    case 0x7ed57e: fn_007ed57e(c); return true;
    case 0x7ed592: fn_007ed592(c); return true;
    case 0x7ed5d0: fn_007ed5d0(c); return true;
    case 0x7ed60d: fn_007ed60d(c); return true;
    case 0x7ed625: fn_007ed625(c); return true;
    case 0x7ed649: fn_007ed649(c); return true;
    case 0x7ed68d: fn_007ed68d(c); return true;
    case 0x7ed69f: fn_007ed69f(c); return true;
    case 0x7ed6a3: fn_007ed6a3(c); return true;
    case 0x7ed6ae: fn_007ed6ae(c); return true;
    case 0x7ed6ba: fn_007ed6ba(c); return true;
    case 0x7ed6cc: fn_007ed6cc(c); return true;
    case 0x7ed6d5: fn_007ed6d5(c); return true;
    case 0x7ed6db: fn_007ed6db(c); return true;
    case 0x7ed6f9: fn_007ed6f9(c); return true;
    case 0x7ed709: fn_007ed709(c); return true;
    case 0x7ed71d: fn_007ed71d(c); return true;
    case 0x7ed730: fn_007ed730(c); return true;
    case 0x7ed761: fn_007ed761(c); return true;
    case 0x7ed771: fn_007ed771(c); return true;
    case 0x7ed785: fn_007ed785(c); return true;
    case 0x7ed7c0: fn_007ed7c0(c); return true;
    case 0x7ed7fd: fn_007ed7fd(c); return true;
    case 0x7ed815: fn_007ed815(c); return true;
    case 0x7ed835: fn_007ed835(c); return true;
    case 0x7ed87e: fn_007ed87e(c); return true;
    case 0x7ed880: fn_007ed880(c); return true;
    case 0x7ed882: fn_007ed882(c); return true;
    case 0x7ed8a0: fn_007ed8a0(c); return true;
    case 0x7ed8b0: fn_007ed8b0(c); return true;
    case 0x7ed8c4: fn_007ed8c4(c); return true;
    case 0x7ed8d0: fn_007ed8d0(c); return true;
    case 0x7ed8fd: fn_007ed8fd(c); return true;
    case 0x7ed90d: fn_007ed90d(c); return true;
    case 0x7ed921: fn_007ed921(c); return true;
    case 0x7ed934: fn_007ed934(c); return true;
    case 0x7ed973: fn_007ed973(c); return true;
    case 0x7ed9b0: fn_007ed9b0(c); return true;
    case 0x7ed9c8: fn_007ed9c8(c); return true;
    case 0x7ed9ec: fn_007ed9ec(c); return true;
    case 0x7eda35: fn_007eda35(c); return true;
    case 0x7eda37: fn_007eda37(c); return true;
    case 0x7eda39: fn_007eda39(c); return true;
    case 0x7eda57: fn_007eda57(c); return true;
    case 0x7eda67: fn_007eda67(c); return true;
    case 0x7eda7b: fn_007eda7b(c); return true;
    case 0x7eda90: fn_007eda90(c); return true;
    case 0x7edabc: fn_007edabc(c); return true;
    case 0x7edacc: fn_007edacc(c); return true;
    case 0x7edae0: fn_007edae0(c); return true;
    case 0x7edb72: fn_007edb72(c); return true;
    case 0x7edb8a: fn_007edb8a(c); return true;
    case 0x7edb94: fn_007edb94(c); return true;
    case 0x7edbb2: fn_007edbb2(c); return true;
    case 0x7edbc2: fn_007edbc2(c); return true;
    case 0x7edbd6: fn_007edbd6(c); return true;
    case 0x7edbe0: fn_007edbe0(c); return true;
    case 0x7edc0a: fn_007edc0a(c); return true;
    case 0x7edc1a: fn_007edc1a(c); return true;
    case 0x7edc2e: fn_007edc2e(c); return true;
    case 0x7edc4a: fn_007edc4a(c); return true;
    case 0x7edccf: fn_007edccf(c); return true;
    case 0x7edce7: fn_007edce7(c); return true;
    case 0x7edcf4: fn_007edcf4(c); return true;
    case 0x7edd12: fn_007edd12(c); return true;
    case 0x7edd22: fn_007edd22(c); return true;
    case 0x7edd36: fn_007edd36(c); return true;
    case 0x7edd40: fn_007edd40(c); return true;
    case 0x7edd70: fn_007edd70(c); return true;
    case 0x7edd80: fn_007edd80(c); return true;
    case 0x7eddb0: fn_007eddb0(c); return true;
    case 0x7eddc0: fn_007eddc0(c); return true;
    case 0x7eddf3: fn_007eddf3(c); return true;
    case 0x7ede00: fn_007ede00(c); return true;
    case 0x7ede33: fn_007ede33(c); return true;
    case 0x7ede40: fn_007ede40(c); return true;
    case 0x7ede6c: fn_007ede6c(c); return true;
    case 0x7ede70: fn_007ede70(c); return true;
    case 0x7ede7c: fn_007ede7c(c); return true;
    case 0x7edeb1: fn_007edeb1(c); return true;
    case 0x7edec4: fn_007edec4(c); return true;
    case 0x7eded6: fn_007eded6(c); return true;
    case 0x7edee0: fn_007edee0(c); return true;
    case 0x7edef0: fn_007edef0(c); return true;
    case 0x7edf03: fn_007edf03(c); return true;
    case 0x7edf10: fn_007edf10(c); return true;
    case 0x7edf52: fn_007edf52(c); return true;
    case 0x7edf8c: fn_007edf8c(c); return true;
    case 0x7edfa0: fn_007edfa0(c); return true;
    case 0x7edfaf: fn_007edfaf(c); return true;
    case 0x7edfd0: fn_007edfd0(c); return true;
    case 0x7edfdf: fn_007edfdf(c); return true;
    case 0x7ee000: fn_007ee000(c); return true;
    case 0x7ee02e: fn_007ee02e(c); return true;
    case 0x7ee03e: fn_007ee03e(c); return true;
    case 0x7ee052: fn_007ee052(c); return true;
    case 0x7ee090: fn_007ee090(c); return true;
    case 0x7ee0cd: fn_007ee0cd(c); return true;
    case 0x7ee0e2: fn_007ee0e2(c); return true;
    case 0x7ee13d: fn_007ee13d(c); return true;
    case 0x7ee14e: fn_007ee14e(c); return true;
    case 0x7ee15d: fn_007ee15d(c); return true;
    case 0x7ee1a7: fn_007ee1a7(c); return true;
    case 0x7ee1b4: fn_007ee1b4(c); return true;
    case 0x7ee1c3: fn_007ee1c3(c); return true;
    case 0x7ee1cc: fn_007ee1cc(c); return true;
    case 0x7ee1d0: fn_007ee1d0(c); return true;
    case 0x7ee1fb: fn_007ee1fb(c); return true;
    case 0x7ee2a9: fn_007ee2a9(c); return true;
    case 0x7ee2be: fn_007ee2be(c); return true;
    case 0x7ee2c2: fn_007ee2c2(c); return true;
    case 0x7ee2cd: fn_007ee2cd(c); return true;
    case 0x7ee2d9: fn_007ee2d9(c); return true;
    case 0x7ee2eb: fn_007ee2eb(c); return true;
    case 0x7ee2f4: fn_007ee2f4(c); return true;
    case 0x7ee2fa: fn_007ee2fa(c); return true;
    case 0x7ee318: fn_007ee318(c); return true;
    case 0x7ee328: fn_007ee328(c); return true;
    case 0x7ee33c: fn_007ee33c(c); return true;
    case 0x7ee350: fn_007ee350(c); return true;
    case 0x7ee37d: fn_007ee37d(c); return true;
    case 0x7ee38d: fn_007ee38d(c); return true;
    case 0x7ee3a1: fn_007ee3a1(c); return true;
    case 0x7ee3e0: fn_007ee3e0(c); return true;
    case 0x7ee41d: fn_007ee41d(c); return true;
    case 0x7ee432: fn_007ee432(c); return true;
    case 0x7ee489: fn_007ee489(c); return true;
    case 0x7ee49a: fn_007ee49a(c); return true;
    case 0x7ee4a5: fn_007ee4a5(c); return true;
    case 0x7ee4ec: fn_007ee4ec(c); return true;
    case 0x7ee4f9: fn_007ee4f9(c); return true;
    case 0x7ee508: fn_007ee508(c); return true;
    case 0x7ee50f: fn_007ee50f(c); return true;
    case 0x7ee536: fn_007ee536(c); return true;
    case 0x7ee5e7: fn_007ee5e7(c); return true;
    case 0x7ee5e9: fn_007ee5e9(c); return true;
    case 0x7ee5eb: fn_007ee5eb(c); return true;
    case 0x7ee609: fn_007ee609(c); return true;
    case 0x7ee619: fn_007ee619(c); return true;
    case 0x7ee62d: fn_007ee62d(c); return true;
    case 0x7ee640: fn_007ee640(c); return true;
    case 0x7ee66d: fn_007ee66d(c); return true;
    case 0x7ee67d: fn_007ee67d(c); return true;
    case 0x7ee691: fn_007ee691(c); return true;
    case 0x7ee6d0: fn_007ee6d0(c); return true;
    case 0x7ee70d: fn_007ee70d(c); return true;
    case 0x7ee722: fn_007ee722(c); return true;
    case 0x7ee779: fn_007ee779(c); return true;
    case 0x7ee78a: fn_007ee78a(c); return true;
    case 0x7ee795: fn_007ee795(c); return true;
    case 0x7ee7dc: fn_007ee7dc(c); return true;
    case 0x7ee7e9: fn_007ee7e9(c); return true;
    case 0x7ee7f8: fn_007ee7f8(c); return true;
    case 0x7ee7ff: fn_007ee7ff(c); return true;
    case 0x7ee826: fn_007ee826(c); return true;
    case 0x7ee8d7: fn_007ee8d7(c); return true;
    case 0x7ee8d9: fn_007ee8d9(c); return true;
    case 0x7ee8db: fn_007ee8db(c); return true;
    case 0x7ee8f9: fn_007ee8f9(c); return true;
    case 0x7ee909: fn_007ee909(c); return true;
    case 0x7ee91d: fn_007ee91d(c); return true;
    case 0x7ee930: fn_007ee930(c); return true;
    case 0x7ee95a: fn_007ee95a(c); return true;
    case 0x7ee96a: fn_007ee96a(c); return true;
    case 0x7ee97e: fn_007ee97e(c); return true;
    case 0x7ee9b2: fn_007ee9b2(c); return true;
    case 0x7ee9ef: fn_007ee9ef(c); return true;
    case 0x7eea04: fn_007eea04(c); return true;
    case 0x7eea50: fn_007eea50(c); return true;
    case 0x7eea5d: fn_007eea5d(c); return true;
    case 0x7eea7b: fn_007eea7b(c); return true;
    case 0x7eea8b: fn_007eea8b(c); return true;
    case 0x7eea9f: fn_007eea9f(c); return true;
    case 0x7eeab0: fn_007eeab0(c); return true;
    case 0x7eeac9: fn_007eeac9(c); return true;
    case 0x7eead0: fn_007eead0(c); return true;
    case 0x7eeb00: fn_007eeb00(c); return true;
    case 0x7eeb10: fn_007eeb10(c); return true;
    case 0x7eeb40: fn_007eeb40(c); return true;
    case 0x7eeb50: fn_007eeb50(c); return true;
    case 0x7eeb83: fn_007eeb83(c); return true;
    case 0x7eeb90: fn_007eeb90(c); return true;
    case 0x7eebc3: fn_007eebc3(c); return true;
    case 0x7eebd0: fn_007eebd0(c); return true;
    case 0x7eebfc: fn_007eebfc(c); return true;
    case 0x7eec00: fn_007eec00(c); return true;
    case 0x7eec0c: fn_007eec0c(c); return true;
    case 0x7eec41: fn_007eec41(c); return true;
    case 0x7eec54: fn_007eec54(c); return true;
    case 0x7eec66: fn_007eec66(c); return true;
    case 0x7eec70: fn_007eec70(c); return true;
    case 0x7eecb2: fn_007eecb2(c); return true;
    case 0x7eecec: fn_007eecec(c); return true;
    case 0x7eed00: fn_007eed00(c); return true;
    case 0x7eed0f: fn_007eed0f(c); return true;
    case 0x7eed18: fn_007eed18(c); return true;
    case 0x7eed1e: fn_007eed1e(c); return true;
    case 0x7eed26: fn_007eed26(c); return true;
    case 0x7eed30: fn_007eed30(c); return true;
    case 0x7eed3f: fn_007eed3f(c); return true;
    case 0x7eed60: fn_007eed60(c); return true;
    case 0x7eed8c: fn_007eed8c(c); return true;
    case 0x7eed9c: fn_007eed9c(c); return true;
    case 0x7eedb0: fn_007eedb0(c); return true;
    case 0x7eee15: fn_007eee15(c); return true;
    case 0x7eee2b: fn_007eee2b(c); return true;
    case 0x7eee5d: fn_007eee5d(c); return true;
    case 0x7eee70: fn_007eee70(c); return true;
    case 0x7eee9f: fn_007eee9f(c); return true;
    case 0x7eeeb4: fn_007eeeb4(c); return true;
    case 0x7eeeb8: fn_007eeeb8(c); return true;
    case 0x7eeec3: fn_007eeec3(c); return true;
    case 0x7eeecd: fn_007eeecd(c); return true;
    case 0x7eeed4: fn_007eeed4(c); return true;
    case 0x7eeeeb: fn_007eeeeb(c); return true;
    case 0x7eeefb: fn_007eeefb(c); return true;
    case 0x7eef0f: fn_007eef0f(c); return true;
    case 0x7eef18: fn_007eef18(c); return true;
    case 0x7eef24: fn_007eef24(c); return true;
    case 0x7eef2d: fn_007eef2d(c); return true;
    case 0x7eef40: fn_007eef40(c); return true;
    case 0x7eef6a: fn_007eef6a(c); return true;
    case 0x7eef7a: fn_007eef7a(c); return true;
    case 0x7eef8e: fn_007eef8e(c); return true;
    case 0x7eeffb: fn_007eeffb(c); return true;
    case 0x7ef00c: fn_007ef00c(c); return true;
    case 0x7ef03a: fn_007ef03a(c); return true;
    case 0x7ef059: fn_007ef059(c); return true;
    case 0x7ef09a: fn_007ef09a(c); return true;
    case 0x7ef0ab: fn_007ef0ab(c); return true;
    case 0x7ef0bb: fn_007ef0bb(c); return true;
    case 0x7ef0cf: fn_007ef0cf(c); return true;
    case 0x7ef0e0: fn_007ef0e0(c); return true;
    case 0x7ef10a: fn_007ef10a(c); return true;
    case 0x7ef11a: fn_007ef11a(c); return true;
    case 0x7ef12e: fn_007ef12e(c); return true;
    case 0x7ef19b: fn_007ef19b(c); return true;
    case 0x7ef1ac: fn_007ef1ac(c); return true;
    case 0x7ef1da: fn_007ef1da(c); return true;
    case 0x7ef1f9: fn_007ef1f9(c); return true;
    case 0x7ef23a: fn_007ef23a(c); return true;
    case 0x7ef24b: fn_007ef24b(c); return true;
    case 0x7ef25b: fn_007ef25b(c); return true;
    case 0x7ef26f: fn_007ef26f(c); return true;
    case 0x7ef280: fn_007ef280(c); return true;
    case 0x7ef2a8: fn_007ef2a8(c); return true;
    case 0x7ef2b8: fn_007ef2b8(c); return true;
    case 0x7ef2cc: fn_007ef2cc(c); return true;
    case 0x7ef321: fn_007ef321(c); return true;
    case 0x7ef32b: fn_007ef32b(c); return true;
    case 0x7ef33c: fn_007ef33c(c); return true;
    case 0x7ef34c: fn_007ef34c(c); return true;
    case 0x7ef360: fn_007ef360(c); return true;
    case 0x7ef370: fn_007ef370(c); return true;
    case 0x7ef398: fn_007ef398(c); return true;
    case 0x7ef3a8: fn_007ef3a8(c); return true;
    case 0x7ef3bc: fn_007ef3bc(c); return true;
    case 0x7ef411: fn_007ef411(c); return true;
    case 0x7ef41b: fn_007ef41b(c); return true;
    case 0x7ef42c: fn_007ef42c(c); return true;
    case 0x7ef43c: fn_007ef43c(c); return true;
    case 0x7ef450: fn_007ef450(c); return true;
    case 0x7ef460: fn_007ef460(c); return true;
    case 0x7ef49f: fn_007ef49f(c); return true;
    case 0x7ef4b0: fn_007ef4b0(c); return true;
    case 0x7ef4bf: fn_007ef4bf(c); return true;
    case 0x7ef4c8: fn_007ef4c8(c); return true;
    case 0x7ef4cd: fn_007ef4cd(c); return true;
    case 0x7ef4d5: fn_007ef4d5(c); return true;
    case 0x7ef4d8: fn_007ef4d8(c); return true;
    case 0x7ef4de: fn_007ef4de(c); return true;
    case 0x7ef4e6: fn_007ef4e6(c); return true;
    case 0x7ef4f0: fn_007ef4f0(c); return true;
    case 0x7ef4ff: fn_007ef4ff(c); return true;
    case 0x7ef502: fn_007ef502(c); return true;
    case 0x7ef509: fn_007ef509(c); return true;
    case 0x7ef511: fn_007ef511(c); return true;
    case 0x7ef513: fn_007ef513(c); return true;
    case 0x7ef51d: fn_007ef51d(c); return true;
    case 0x7ef520: fn_007ef520(c); return true;
    case 0x7ef529: fn_007ef529(c); return true;
    case 0x7ef530: fn_007ef530(c); return true;
    case 0x7ef540: fn_007ef540(c); return true;
    case 0x7ef54f: fn_007ef54f(c); return true;
    case 0x7ef560: fn_007ef560(c); return true;
    case 0x7ef56b: fn_007ef56b(c); return true;
    case 0x7ef573: fn_007ef573(c); return true;
    case 0x7ef57f: fn_007ef57f(c); return true;
    case 0x7ef581: fn_007ef581(c); return true;
    case 0x7ef5a0: fn_007ef5a0(c); return true;
    case 0x7ef5b0: fn_007ef5b0(c); return true;
    case 0x7ef5dd: fn_007ef5dd(c); return true;
    case 0x7ef5ed: fn_007ef5ed(c); return true;
    case 0x7ef601: fn_007ef601(c); return true;
    case 0x7ef745: fn_007ef745(c); return true;
    case 0x7ef76c: fn_007ef76c(c); return true;
    case 0x7ef77c: fn_007ef77c(c); return true;
    case 0x7ef790: fn_007ef790(c); return true;
    case 0x7ef7a0: fn_007ef7a0(c); return true;
    case 0x7ef807: fn_007ef807(c); return true;
    case 0x7ef810: fn_007ef810(c); return true;
    case 0x7ef81d: fn_007ef81d(c); return true;
    case 0x7ef821: fn_007ef821(c); return true;
    case 0x7ef82f: fn_007ef82f(c); return true;
    case 0x7ef83b: fn_007ef83b(c); return true;
    case 0x7ef83c: fn_007ef83c(c); return true;
    case 0x7ef844: fn_007ef844(c); return true;
    case 0x7ef850: fn_007ef850(c); return true;
    case 0x7ef872: fn_007ef872(c); return true;
    case 0x7ef887: fn_007ef887(c); return true;
    case 0x7ef896: fn_007ef896(c); return true;
    case 0x7ef8b9: fn_007ef8b9(c); return true;
    case 0x7ef8bd: fn_007ef8bd(c); return true;
    case 0x7ef8ca: fn_007ef8ca(c); return true;
    case 0x7ef8d0: fn_007ef8d0(c); return true;
    case 0x7ef950: fn_007ef950(c); return true;
    case 0x7ef981: fn_007ef981(c); return true;
    case 0x7ef991: fn_007ef991(c); return true;
    case 0x7ef9a5: fn_007ef9a5(c); return true;
    case 0x7ef9fa: fn_007ef9fa(c); return true;
    case 0x7efb22: fn_007efb22(c); return true;
    case 0x7efb39: fn_007efb39(c); return true;
    case 0x7efb49: fn_007efb49(c); return true;
    case 0x7efb5d: fn_007efb5d(c); return true;
    case 0x7efb70: fn_007efb70(c); return true;
    case 0x7efb9d: fn_007efb9d(c); return true;
    case 0x7efbad: fn_007efbad(c); return true;
    case 0x7efbc1: fn_007efbc1(c); return true;
    case 0x7efc16: fn_007efc16(c); return true;
    case 0x7efd4d: fn_007efd4d(c); return true;
    case 0x7efd55: fn_007efd55(c); return true;
    case 0x7efd62: fn_007efd62(c); return true;
    case 0x7efd79: fn_007efd79(c); return true;
    case 0x7efd89: fn_007efd89(c); return true;
    case 0x7efd9d: fn_007efd9d(c); return true;
    case 0x7efdb0: fn_007efdb0(c); return true;
    case 0x7efdc9: fn_007efdc9(c); return true;
    case 0x7efdd0: fn_007efdd0(c); return true;
    case 0x7efdfd: fn_007efdfd(c); return true;
    case 0x7efe0d: fn_007efe0d(c); return true;
    case 0x7efe21: fn_007efe21(c); return true;
    case 0x7efe76: fn_007efe76(c); return true;
    case 0x7eff83: fn_007eff83(c); return true;
    case 0x7eff94: fn_007eff94(c); return true;
    case 0x7eff98: fn_007eff98(c); return true;
    case 0x7effa2: fn_007effa2(c); return true;
    case 0x7effb9: fn_007effb9(c); return true;
    case 0x7effc9: fn_007effc9(c); return true;
    case 0x7effdd: fn_007effdd(c); return true;
    case 0x7efff0: fn_007efff0(c); return true;
    default: return false;
    }
}
