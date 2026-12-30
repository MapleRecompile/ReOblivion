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
__attribute__((noinline)) void fn_0075666a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0075666a MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0075666e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0075666f MOV dword ptr FS:[0x0],ECX */
    {   /* 00756676 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00756679 RET */
}
__attribute__((noinline)) void fn_00756680(X86 *RECOMP_CTX c) {
    {   /* 00756680 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00756681 MOV EBP,ESP */
    {   /* 00756683 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00756686 SUB ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    {   /* 00756689 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075668a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0075668b MOV EDI,ECX */
    {   /* 0075668d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75668fu; recomp_jump(c, 0x7566d1u); return; }  /* 0075668f JE 0x7566d1 */
    c->eip = 0x75668fu; recomp_jump(c, 0x756691u); return;
}
__attribute__((noinline)) void fn_00756691(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 00756691 MOV ESI,dword ptr [EDI + 0x8] */
    {   /* 00756694 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x756696u; recomp_jump(c, 0x7566d1u); return; }  /* 00756696 JE 0x7566d1 */
    c->eip = 0x756696u; recomp_jump(c, 0x756698u); return;
}
__attribute__((noinline)) void fn_00756698(X86 *RECOMP_CTX c) {
    {   /* 00756698 CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x75669du);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x756698u; recomp_jump(c, 0x75669du); return;
}
__attribute__((noinline)) void fn_0075669d(X86 *RECOMP_CTX c) {
    {   /* 0075669d MOVAPS XMM0,xmmword ptr [ESI + 0x70] */
        uint32_t s0_ = rd32((c->r[6] + 0x70u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x70u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x70u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x70u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007566a1 MOVAPS xmmword ptr [ESP + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x10u) + 0u, s0_);
        wr32((c->r[4] + 0x10u) + 4u, s1_);
        wr32((c->r[4] + 0x10u) + 8u, s2_);
        wr32((c->r[4] + 0x10u) + 12u, s3_);
    }
    {   /* 007566a6 MOVAPS XMM0,xmmword ptr [ESI + 0x80] */
        uint32_t s0_ = rd32((c->r[6] + 0x80u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x80u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x80u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x80u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007566ad MOVAPS xmmword ptr [ESP + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 007566b2 MOVAPS XMM0,xmmword ptr [ESI + 0x90] */
        uint32_t s0_ = rd32((c->r[6] + 0x90u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x90u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x90u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x90u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007566b9 MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 007566be MOVAPS XMM0,xmmword ptr [ESI + 0xa0] */
        uint32_t s0_ = rd32((c->r[6] + 0xa0u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0xa0u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0xa0u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0xa0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = c->r[7];  /* 007566c5 MOV ECX,EDI */
    {   /* 007566c7 MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    {   /* 007566cc CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x7566d1u);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x7566ccu; recomp_jump(c, 0x7566d1u); return;
}
__attribute__((noinline)) void fn_007566d1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 007566d1 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[0] = (c->r[4] + 0x10u);  /* 007566d4 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007566d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007566d9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007566da CALL 0x5f7650 */
        c->r[4] -= 4; wr32(c->r[4], 0x7566dfu);
        recomp_call(c, 0x5f7650u);
    }
    c->eip = 0x7566dau; recomp_jump(c, 0x7566dfu); return;
}
__attribute__((noinline)) void fn_007566df(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x48u);  /* 007566df LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 007566e3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007566e4 ADD ESI,0x24 */
        uint32_t a_ = c->r[6], b_ = 0x24u;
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
    {   /* 007566e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007566e8 CALL 0x43a3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7566edu);
        recomp_call(c, 0x43a3b0u);
    }
    c->eip = 0x7566e8u; recomp_jump(c, 0x7566edu); return;
}
__attribute__((noinline)) void fn_007566ed(X86 *RECOMP_CTX c) {
    {   /* 007566ed ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007566f0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007566f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 007566f2 MOV ESP,EBP */
    {   /* 007566f4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007566f5 RET 0x4 */
}
__attribute__((noinline)) void fn_00756700(X86 *RECOMP_CTX c) {
    {   /* 00756700 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00756701 MOV EBP,ESP */
    {   /* 00756703 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00756706 SUB ESP,0x44 */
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
    {   /* 00756709 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0075670a MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 0075670d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075670e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075670f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00756710 MOV ESI,ECX */
    {   /* 00756712 CALL 0x72dfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756717u);
        recomp_call(c, 0x72dfb0u);
    }
    c->eip = 0x756712u; recomp_jump(c, 0x756717u); return;
}
__attribute__((noinline)) void fn_00756717(X86 *RECOMP_CTX c) {
    {   /* 00756717 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x756719u; recomp_jump(c, 0x75675du); return; }  /* 00756719 JE 0x75675d */
    c->eip = 0x756719u; recomp_jump(c, 0x75671bu); return;
}
__attribute__((noinline)) void fn_0075671b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0075671b MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 0075671e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x756720u; recomp_jump(c, 0x75675du); return; }  /* 00756720 JE 0x75675d */
    c->eip = 0x756720u; recomp_jump(c, 0x756722u); return;
}
__attribute__((noinline)) void fn_00756722(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00756722 MOV ECX,ESI */
    {   /* 00756724 CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x756729u);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x756724u; recomp_jump(c, 0x756729u); return;
}
__attribute__((noinline)) void fn_00756729(X86 *RECOMP_CTX c) {
    {   /* 00756729 MOVAPS XMM0,xmmword ptr [EDI + 0x70] */
        uint32_t s0_ = rd32((c->r[7] + 0x70u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x70u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x70u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x70u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0075672d MOVAPS xmmword ptr [ESP + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x10u) + 0u, s0_);
        wr32((c->r[4] + 0x10u) + 4u, s1_);
        wr32((c->r[4] + 0x10u) + 8u, s2_);
        wr32((c->r[4] + 0x10u) + 12u, s3_);
    }
    {   /* 00756732 MOVAPS XMM0,xmmword ptr [EDI + 0x80] */
        uint32_t s0_ = rd32((c->r[7] + 0x80u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x80u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x80u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x80u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00756739 MOVAPS xmmword ptr [ESP + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 0075673e MOVAPS XMM0,xmmword ptr [EDI + 0x90] */
        uint32_t s0_ = rd32((c->r[7] + 0x90u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x90u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x90u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x90u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00756745 MOVAPS xmmword ptr [ESP + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x30u) + 0u, s0_);
        wr32((c->r[4] + 0x30u) + 4u, s1_);
        wr32((c->r[4] + 0x30u) + 8u, s2_);
        wr32((c->r[4] + 0x30u) + 12u, s3_);
    }
    {   /* 0075674a MOVAPS XMM0,xmmword ptr [EDI + 0xa0] */
        uint32_t s0_ = rd32((c->r[7] + 0xa0u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0xa0u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0xa0u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0xa0u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = c->r[6];  /* 00756751 MOV ECX,ESI */
    {   /* 00756753 MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    {   /* 00756758 CALL 0x76f360 */
        c->r[4] -= 4; wr32(c->r[4], 0x75675du);
        recomp_call(c, 0x76f360u);
    }
    c->eip = 0x756758u; recomp_jump(c, 0x75675du); return;
}
__attribute__((noinline)) void fn_0075675d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0075675d LEA EAX,dword ptr [ESP + 0x10] */
    c->r[6] = (c->r[3] + 0x20u);  /* 00756761 LEA ESI,dword ptr [EBX + 0x20] */
    {   /* 00756764 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756765 MOV ECX,ESI */
    {   /* 00756767 CALL 0x476470 */
        c->r[4] -= 4; wr32(c->r[4], 0x75676cu);
        recomp_call(c, 0x476470u);
    }
    c->eip = 0x756767u; recomp_jump(c, 0x75676cu); return;
}
__attribute__((noinline)) void fn_0075676c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0075676c LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 00756770 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x10u);  /* 00756771 LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 00756774 CALL 0x476470 */
        c->r[4] -= 4; wr32(c->r[4], 0x756779u);
        recomp_call(c, 0x476470u);
    }
    c->eip = 0x756774u; recomp_jump(c, 0x756779u); return;
}
__attribute__((noinline)) void fn_00756779(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x30u);  /* 00756779 LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 0075677d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x20u);  /* 0075677e LEA ECX,dword ptr [ESI + 0x20] */
    {   /* 00756781 CALL 0x476470 */
        c->r[4] -= 4; wr32(c->r[4], 0x756786u);
        recomp_call(c, 0x476470u);
    }
    c->eip = 0x756781u; recomp_jump(c, 0x756786u); return;
}
__attribute__((noinline)) void fn_00756786(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x40u);  /* 00756786 LEA EAX,dword ptr [ESP + 0x40] */
    {   /* 0075678a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x30u);  /* 0075678b LEA ECX,dword ptr [ESI + 0x30] */
    {   /* 0075678e CALL 0x476470 */
        c->r[4] -= 4; wr32(c->r[4], 0x756793u);
        recomp_call(c, 0x476470u);
    }
    c->eip = 0x75678eu; recomp_jump(c, 0x756793u); return;
}
__attribute__((noinline)) void fn_00756793(X86 *RECOMP_CTX c) {
    {   /* 00756793 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00756794 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00756795 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00756796 MOV ESP,EBP */
    {   /* 00756798 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756799 RET 0x4 */
}
__attribute__((noinline)) void fn_007567a0(X86 *RECOMP_CTX c) {
    {   /* 007567a0 SUB ESP,0x34 */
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
    {   /* 007567a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007567a4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x40u));  /* 007567a5 MOV ESI,dword ptr [ESP + 0x40] */
    {   /* 007567a9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007567aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 007567ab MOV EBX,ECX */
    {   /* 007567ad CALL 0x7565d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7567b2u);
        recomp_call(c, 0x7565d0u);
    }
    c->eip = 0x7567adu; recomp_jump(c, 0x7567b2u); return;
}
__attribute__((noinline)) void fn_007567b2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb497dcu);  /* 007567b2 MOV EAX,dword ptr [0xb497dc] */
    {   /* 007567b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007567b8 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x7567bdu);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x7567b8u; recomp_jump(c, 0x7567bdu); return;
}
__attribute__((noinline)) void fn_007567bd(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007567bd MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007567c1 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007567c5 ADD ESP,0x4 */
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
    {   /* 007567c8 CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 007567ca MOV dword ptr [ESP + 0x44],EAX */
    if (c->eflags_cf) { c->eip = 0x7567ceu; recomp_jump(c, 0x7567deu); return; }  /* 007567ce JB 0x7567de */
    c->eip = 0x7567ceu; recomp_jump(c, 0x7567d0u); return;
}
__attribute__((noinline)) void fn_007567d0(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007567d0 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007567d4 ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 007567d6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007567d7 MOV ECX,ESI */
    {   /* 007567d9 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7567deu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7567d9u; recomp_jump(c, 0x7567deu); return;
}
__attribute__((noinline)) void fn_007567de(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x44u);  /* 007567de LEA EAX,dword ptr [ESP + 0x44] */
    {   /* 007567e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007567e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007567e4 MOV ECX,ESI */
    {   /* 007567e6 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7567ebu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7567e6u; recomp_jump(c, 0x7567ebu); return;
}
__attribute__((noinline)) void fn_007567eb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 007567eb LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 007567ef PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 007567f0 MOV ECX,EBX */
    {   /* 007567f2 CALL 0x756680 */
        c->r[4] -= 4; wr32(c->r[4], 0x7567f7u);
        recomp_call(c, 0x756680u);
    }
    c->eip = 0x7567f2u; recomp_jump(c, 0x7567f7u); return;
}
__attribute__((noinline)) void fn_007567f7(X86 *RECOMP_CTX c) {
    {   /* 007567f7 PUSH 0xa3eb90 */
        uint32_t v_ = 0xa3eb90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 007567fc LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00756800 CALL 0x7186d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756805u);
        recomp_call(c, 0x7186d0u);
    }
    c->eip = 0x756800u; recomp_jump(c, 0x756805u); return;
}
__attribute__((noinline)) void fn_00756805(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00756805 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00756809 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0075680d CMP EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 0075680f MOV dword ptr [ESP + 0x44],EAX */
    if (c->eflags_cf) { c->eip = 0x756813u; recomp_jump(c, 0x756823u); return; }  /* 00756813 JB 0x756823 */
    c->eip = 0x756813u; recomp_jump(c, 0x756815u); return;
}
__attribute__((noinline)) void fn_00756815(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00756815 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00756819 ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 0075681b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075681c MOV ECX,ESI */
    {   /* 0075681e CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x756823u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x75681eu; recomp_jump(c, 0x756823u); return;
}
__attribute__((noinline)) void fn_00756823(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x44u);  /* 00756823 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 00756827 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756828 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756829 MOV ECX,ESI */
    {   /* 0075682b CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756830u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x75682bu; recomp_jump(c, 0x756830u); return;
}
__attribute__((noinline)) void fn_00756830(X86 *RECOMP_CTX c) {
    {   /* 00756830 PUSH 0xa3eb94 */
        uint32_t v_ = 0xa3eb94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 00756835 LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 00756839 CALL 0x6fcee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75683eu);
        recomp_call(c, 0x6fcee0u);
    }
    c->eip = 0x756839u; recomp_jump(c, 0x75683eu); return;
}
__attribute__((noinline)) void fn_0075683e(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0075683e MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00756842 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00756846 CMP EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 00756848 MOV dword ptr [ESP + 0x44],EAX */
    if (c->eflags_cf) { c->eip = 0x75684cu; recomp_jump(c, 0x75685cu); return; }  /* 0075684c JB 0x75685c */
    c->eip = 0x75684cu; recomp_jump(c, 0x75684eu); return;
}
__attribute__((noinline)) void fn_0075684e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0075684e MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00756852 ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 00756854 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756855 MOV ECX,ESI */
    {   /* 00756857 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x75685cu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x756857u; recomp_jump(c, 0x75685cu); return;
}
__attribute__((noinline)) void fn_0075685c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x44u);  /* 0075685c LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 00756860 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756861 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756862 MOV ECX,ESI */
    {   /* 00756864 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756869u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x756864u; recomp_jump(c, 0x756869u); return;
}
__attribute__((noinline)) void fn_00756869(X86 *RECOMP_CTX c) {
    {   /* 00756869 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075686a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075686b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0075686c ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075686f RET 0x4 */
}
__attribute__((noinline)) void fn_00756880(X86 *RECOMP_CTX c) {
    {   /* 00756880 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756882 PUSH 0x989f98 */
        uint32_t v_ = 0x989f98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00756887 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0075688d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0075688e MOV dword ptr FS:[0x0],ESP */
    {   /* 00756895 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756896 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00756897 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00756899 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa11dacu));  /* 0075689d MOV dword ptr [ESI],0xa11dac */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 007568a3 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 007568ab CALL 0x72ab60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7568b0u);
        recomp_call(c, 0x72ab60u);
    }
    c->eip = 0x7568abu; recomp_jump(c, 0x7568b0u); return;
}
__attribute__((noinline)) void fn_007568b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb497e4u);  /* 007568b0 MOV EAX,dword ptr [0xb497e4] */
    {   /* 007568b5 DEC EAX */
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
    c->r[1] = c->r[6];  /* 007568b6 MOV ECX,ESI */
    wr32(0xb497e4u, (uint32_t)(c->r[0]));  /* 007568b8 MOV dword ptr [0xb497e4],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 007568bd MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 007568c5 CALL 0x756620 */
        c->r[4] -= 4; wr32(c->r[4], 0x7568cau);
        recomp_call(c, 0x756620u);
    }
    c->eip = 0x7568c5u; recomp_jump(c, 0x7568cau); return;
}
__attribute__((noinline)) void fn_007568ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 007568ca MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 007568ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007568cf MOV dword ptr FS:[0x0],ECX */
    {   /* 007568d6 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007568d9 RET */
}
__attribute__((noinline)) void fn_007568e0(X86 *RECOMP_CTX c) {
    {   /* 007568e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007568e1 MOV ESI,ECX */
    {   /* 007568e3 CALL 0x72acc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7568e8u);
        recomp_call(c, 0x72acc0u);
    }
    c->eip = 0x7568e3u; recomp_jump(c, 0x7568e8u); return;
}
__attribute__((noinline)) void fn_007568e8(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa11abcu));  /* 007568e8 MOV dword ptr [ESI],0xa11abc */
    {   /* 007568ee XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 007568f0 MOV dword ptr [ESI + 0xc],EAX */
    {   /* 007568f3 INC dword ptr [0xb48dd8] */
        uint32_t ad_ = 0xb48dd8u;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa11c8cu));  /* 007568f9 MOV dword ptr [ESI],0xa11c8c */
    {   /* 007568ff INC dword ptr [0xb497cc] */
        uint32_t ad_ = 0xb497ccu;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[6] + 0x10u), (uint8_t)((uint8_t)c->r[0]));  /* 00756905 MOV byte ptr [ESI + 0x10],AL */
    wr32(c->r[6], (uint32_t)(0xa11d1cu));  /* 00756908 MOV dword ptr [ESI],0xa11d1c */
    {   /* 0075690e INC dword ptr [0xb497d8] */
        uint32_t ad_ = 0xb497d8u;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[6] + 0x10u), (uint8_t)((uint8_t)c->r[0]));  /* 00756914 MOV byte ptr [ESI + 0x10],AL */
    wr32(c->r[6], (uint32_t)(0xa11dacu));  /* 00756917 MOV dword ptr [ESI],0xa11dac */
    {   /* 0075691d INC dword ptr [0xb497e4] */
        uint32_t ad_ = 0xb497e4u;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[6] + 0x10u), (uint8_t)((uint8_t)c->r[0]));  /* 00756923 MOV byte ptr [ESI + 0x10],AL */
    c->r[0] = c->r[6];  /* 00756926 MOV EAX,ESI */
    {   /* 00756928 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00756929 RET */
}
__attribute__((noinline)) void fn_00756930(X86 *RECOMP_CTX c) {
    {   /* 00756930 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756932 PUSH 0x989fbb */
        uint32_t v_ = 0x989fbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00756937 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0075693d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0075693e MOV dword ptr FS:[0x0],ESP */
    {   /* 00756945 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756946 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756948 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75694du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x756948u; recomp_jump(c, 0x75694du); return;
}
__attribute__((noinline)) void fn_0075694d(X86 *RECOMP_CTX c) {
    {   /* 0075694d ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 00756950 MOV dword ptr [ESP],EAX */
    {   /* 00756953 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 00756955 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x75695du; recomp_jump(c, 0x756975u); return; }  /* 0075695d JE 0x756975 */
    c->eip = 0x75695du; recomp_jump(c, 0x75695fu); return;
}
__attribute__((noinline)) void fn_0075695f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0075695f MOV ECX,EAX */
    {   /* 00756961 CALL 0x7568e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756966u);
        recomp_call(c, 0x7568e0u);
    }
    c->eip = 0x756961u; recomp_jump(c, 0x756966u); return;
}
__attribute__((noinline)) void fn_00756966(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00756966 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0075696a MOV dword ptr FS:[0x0],ECX */
    {   /* 00756971 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00756974 RET */
}
__attribute__((noinline)) void fn_00756975(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00756975 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 00756979 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0075697b MOV dword ptr FS:[0x0],ECX */
    {   /* 00756982 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00756985 RET */
}
__attribute__((noinline)) void fn_00756990(X86 *RECOMP_CTX c) {
    {   /* 00756990 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756992 PUSH 0x989fbb */
        uint32_t v_ = 0x989fbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00756997 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0075699d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0075699e MOV dword ptr FS:[0x0],ESP */
    {   /* 007569a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007569a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007569a7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007569a8 PUSH 0xb48d00 */
        uint32_t v_ = 0xb48d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007569ad MOV EDI,ECX */
    {   /* 007569af CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7569b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7569afu; recomp_jump(c, 0x7569b5u); return;
}
__attribute__((noinline)) void fn_007569b5(X86 *RECOMP_CTX c) {
    {   /* 007569b5 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x7569bbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7569b5u; recomp_jump(c, 0x7569bbu); return;
}
__attribute__((noinline)) void fn_007569bb(X86 *RECOMP_CTX c) {
    wr32(0xb48d78u, (uint32_t)(c->r[0]));  /* 007569bb MOV dword ptr [0xb48d78],EAX */
    c->r[0] = rd32(0xb48d7cu);  /* 007569c0 MOV EAX,dword ptr [0xb48d7c] */
    {   /* 007569c5 INC EAX */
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
    {   /* 007569c6 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xb48d7cu, (uint32_t)(c->r[0]));  /* 007569c8 MOV dword ptr [0xb48d7c],EAX */
    {   /* 007569cd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7569d2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7569cdu; recomp_jump(c, 0x7569d2u); return;
}
__attribute__((noinline)) void fn_007569d2(X86 *RECOMP_CTX c) {
    {   /* 007569d2 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007569d5 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 007569d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 007569db MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x7569e3u; recomp_jump(c, 0x7569f0u); return; }  /* 007569e3 JE 0x7569f0 */
    c->eip = 0x7569e3u; recomp_jump(c, 0x7569e5u); return;
}
__attribute__((noinline)) void fn_007569e5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 007569e5 MOV ECX,EAX */
    {   /* 007569e7 CALL 0x7568e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7569ecu);
        recomp_call(c, 0x7568e0u);
    }
    c->eip = 0x7569e7u; recomp_jump(c, 0x7569ecu); return;
}
__attribute__((noinline)) void fn_007569ec(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007569ec MOV ESI,EAX */
    c->eip = 0x7569eeu; recomp_jump(c, 0x7569f2u); return;  /* 007569ee JMP 0x7569f2 */
}
__attribute__((noinline)) void fn_007569f0(X86 *RECOMP_CTX c) {
    {   /* 007569f0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7569f0u; recomp_jump(c, 0x7569f2u); return;
}
__attribute__((noinline)) void fn_007569f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007569f2 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 007569f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007569f7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007569f8 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 007569fa MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 00756a02 CALL 0x72e000 */
        c->r[4] -= 4; wr32(c->r[4], 0x756a07u);
        recomp_call(c, 0x72e000u);
    }
    c->eip = 0x756a02u; recomp_jump(c, 0x756a07u); return;
}
__attribute__((noinline)) void fn_00756a07(X86 *RECOMP_CTX c) {
    {   /* 00756a07 DEC dword ptr [0xb48d7c] */
        uint32_t ad_ = 0xb48d7cu;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x756a0du; recomp_jump(c, 0x756a19u); return; }  /* 00756a0d JNE 0x756a19 */
    c->eip = 0x756a0du; recomp_jump(c, 0x756a0fu); return;
}
__attribute__((noinline)) void fn_00756a0f(X86 *RECOMP_CTX c) {
    wr32(0xb48d78u, (uint32_t)(0x0u));  /* 00756a0f MOV dword ptr [0xb48d78],0x0 */
    c->eip = 0x756a0fu; recomp_jump(c, 0x756a19u); return;
}
__attribute__((noinline)) void fn_00756a19(X86 *RECOMP_CTX c) {
    {   /* 00756a19 PUSH 0xb48d00 */
        uint32_t v_ = 0xb48d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756a1e CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x756a24u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756a1eu; recomp_jump(c, 0x756a24u); return;
}
__attribute__((noinline)) void fn_00756a24(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00756a24 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00756a28 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 00756a29 MOV EAX,ESI */
    {   /* 00756a2b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00756a2c MOV dword ptr FS:[0x0],ECX */
    {   /* 00756a33 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756a36 RET 0x4 */
}
__attribute__((noinline)) void fn_00756a40(X86 *RECOMP_CTX c) {
    {   /* 00756a40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00756a41 MOV EBP,ESP */
    {   /* 00756a43 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00756a46 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756a48 PUSH 0x989fdb */
        uint32_t v_ = 0x989fdbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00756a4d MOV EAX,dword ptr FS:[0x0] */
    {   /* 00756a53 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00756a54 MOV dword ptr FS:[0x0],ESP */
    {   /* 00756a5b SUB ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    {   /* 00756a5e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756a5f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756a60 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 00756a61 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 00756a64 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 00756a66 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x756a68u; recomp_jump(c, 0x756acdu); return; }  /* 00756a68 JE 0x756acd */
    c->eip = 0x756a68u; recomp_jump(c, 0x756a6au); return;
}
__attribute__((noinline)) void fn_00756a6a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 00756a6a MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 00756a70 MOV EAX,dword ptr [ECX] */
    {   /* 00756a72 PUSH 0x2e */
        uint32_t v_ = 0x2eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756a74 PUSH 0x130 */
        uint32_t v_ = 0x130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756a79 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x756a7cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756a79u; recomp_jump(c, 0x756a7cu); return;
}
__attribute__((noinline)) void fn_00756a7c(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00756a7c MOV EBX,EAX */
    wr16((c->r[3] + 0x4u), (uint16_t)(0x130u));  /* 00756a7e MOV word ptr [EBX + 0x4],0x130 */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 00756a84 MOV dword ptr [ESP + 0xc],EBX */
    c->r[1] = rd32(c->r[7]);  /* 00756a88 MOV ECX,dword ptr [EDI] */
    {   /* 00756a8a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 00756a8b LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 00756a8f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x20u);  /* 00756a90 LEA ECX,dword ptr [EDI + 0x20] */
    wr32((c->r[4] + 0x64u), (uint32_t)(0x0u));  /* 00756a93 MOV dword ptr [ESP + 0x64],0x0 */
    {   /* 00756a9b CALL 0x734230 */
        c->r[4] -= 4; wr32(c->r[4], 0x756aa0u);
        recomp_call(c, 0x734230u);
    }
    c->eip = 0x756a9bu; recomp_jump(c, 0x756aa0u); return;
}
__attribute__((noinline)) void fn_00756aa0(X86 *RECOMP_CTX c) {
    {   /* 00756aa0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 00756aa1 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 00756aa4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00756aa5 MOV ECX,EBX */
    {   /* 00756aa7 CALL 0x7d3820 */
        c->r[4] -= 4; wr32(c->r[4], 0x756aacu);
        recomp_call(c, 0x7d3820u);
    }
    c->eip = 0x756aa7u; recomp_jump(c, 0x756aacu); return;
}
__attribute__((noinline)) void fn_00756aac(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00756aac MOV EDX,dword ptr [ESI] */
    c->r[3] = c->r[0];  /* 00756aae MOV EBX,EAX */
    {   /* 00756ab0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756ab1 MOV ECX,ESI */
    wr32((c->r[4] + 0x60u), (uint32_t)(0xffffffffu));  /* 00756ab3 MOV dword ptr [ESP + 0x60],0xffffffff */
    {   /* 00756abb CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x756abeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756abbu; recomp_jump(c, 0x756abeu); return;
}
__attribute__((noinline)) void fn_00756abe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00756abe MOV ECX,EBX */
    {   /* 00756ac0 CALL 0x78dfc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756ac5u);
        recomp_call(c, 0x78dfc0u);
    }
    c->eip = 0x756ac0u; recomp_jump(c, 0x756ac5u); return;
}
__attribute__((noinline)) void fn_00756ac5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00756ac5 MOV EAX,dword ptr [ESI] */
    {   /* 00756ac7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756ac8 MOV ECX,ESI */
    {   /* 00756aca CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x756acdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756acau; recomp_jump(c, 0x756acdu); return;
}
__attribute__((noinline)) void fn_00756acd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 00756acd MOV ECX,dword ptr [ESP + 0x54] */
    {   /* 00756ad1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00756ad2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00756ad3 MOV dword ptr FS:[0x0],ECX */
    {   /* 00756ada POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00756adb MOV ESP,EBP */
    {   /* 00756add POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756ade RET 0x4 */
}
__attribute__((noinline)) void fn_00756af0(X86 *RECOMP_CTX c) {
    {   /* 00756af0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00756af1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 00756af5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756af6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756af7 CALL 0x7567a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756afcu);
        recomp_call(c, 0x7567a0u);
    }
    c->eip = 0x756af7u; recomp_jump(c, 0x756afcu); return;
}
__attribute__((noinline)) void fn_00756afc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb497e8u);  /* 00756afc MOV EAX,dword ptr [0xb497e8] */
    {   /* 00756b01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756b02 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x756b07u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x756b02u; recomp_jump(c, 0x756b07u); return;
}
__attribute__((noinline)) void fn_00756b07(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00756b07 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00756b0b MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00756b0f ADD ESP,0x4 */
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
    {   /* 00756b12 CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00756b14 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_cf) { c->eip = 0x756b18u; recomp_jump(c, 0x756b28u); return; }  /* 00756b18 JB 0x756b28 */
    c->eip = 0x756b18u; recomp_jump(c, 0x756b1au); return;
}
__attribute__((noinline)) void fn_00756b1a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00756b1a MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00756b1e ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 00756b20 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756b21 MOV ECX,ESI */
    {   /* 00756b23 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x756b28u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x756b23u; recomp_jump(c, 0x756b28u); return;
}
__attribute__((noinline)) void fn_00756b28(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 00756b28 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 00756b2c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756b2d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756b2e MOV ECX,ESI */
    {   /* 00756b30 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756b35u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x756b30u; recomp_jump(c, 0x756b35u); return;
}
__attribute__((noinline)) void fn_00756b35(X86 *RECOMP_CTX c) {
    {   /* 00756b35 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00756b36 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756b37 RET 0x4 */
}
__attribute__((noinline)) void fn_00756b40(X86 *RECOMP_CTX c) {
    {   /* 00756b40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00756b41 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00756b43 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00756b46 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x756b48u; recomp_jump(c, 0x756b94u); return; }  /* 00756b48 JNE 0x756b94 */
    c->eip = 0x756b48u; recomp_jump(c, 0x756b4au); return;
}
__attribute__((noinline)) void fn_00756b4a(X86 *RECOMP_CTX c) {
    {   /* 00756b4a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756b4b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756b4d PUSH 0x70 */
        uint32_t v_ = 0x70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 00756b4f MOV ECX,0xaae940 */
    {   /* 00756b54 CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756b59u);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x756b54u; recomp_jump(c, 0x756b59u); return;
}
__attribute__((noinline)) void fn_00756b59(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00756b59 MOV EBX,EAX */
    c->r[1] = (c->r[1] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 00756b5b MOV CL,BL */
    {   /* 00756b5d AND CL,0xf */
        uint32_t r_ = ((uint8_t)c->r[1] & 0xfu) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x10u) & 0xffu);  /* 00756b60 MOV AL,0x10 */
    {   /* 00756b62 SUB AL,CL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 00756b64 MOVZX EDX,AL */
    {   /* 00756b67 ADD EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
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
    c->r[1] = c->r[3];  /* 00756b69 MOV ECX,EBX */
    wr8((c->r[3] + 0xffffffffu), (uint8_t)((uint8_t)c->r[0]));  /* 00756b6b MOV byte ptr [EBX + -0x1],AL */
    {   /* 00756b6e CALL 0x5270e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756b73u);
        recomp_call(c, 0x5270e0u);
    }
    c->eip = 0x756b6eu; recomp_jump(c, 0x756b73u); return;
}
__attribute__((noinline)) void fn_00756b73(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00756b73 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00756b76 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 00756b78 MOV dword ptr [ESI + 0xc],EBX */
    if (c->eflags_zf) { c->eip = 0x756b7bu; recomp_jump(c, 0x756b85u); return; }  /* 00756b7b JE 0x756b85 */
    c->eip = 0x756b7bu; recomp_jump(c, 0x756b7du); return;
}
__attribute__((noinline)) void fn_00756b7d(X86 *RECOMP_CTX c) {
    {   /* 00756b7d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756b7e MOV ECX,ESI */
    {   /* 00756b80 CALL 0x756700 */
        c->r[4] -= 4; wr32(c->r[4], 0x756b85u);
        recomp_call(c, 0x756700u);
    }
    c->eip = 0x756b80u; recomp_jump(c, 0x756b85u); return;
}
__attribute__((noinline)) void fn_00756b85(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00756b85 MOV EAX,dword ptr [ESP + 0xc] */
    wr8(c->r[0], (uint8_t)(0x1u));  /* 00756b89 MOV byte ptr [EAX],0x1 */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00756b8c MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00756b8f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00756b90 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756b91 RET 0x4 */
}
__attribute__((noinline)) void fn_00756b94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00756b94 MOV ECX,dword ptr [ESP + 0x8] */
    wr8(c->r[1], (uint8_t)(0x0u));  /* 00756b98 MOV byte ptr [ECX],0x0 */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00756b9b MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00756b9e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756b9f RET 0x4 */
}
__attribute__((noinline)) void fn_00756bb0(X86 *RECOMP_CTX c) {
    {   /* 00756bb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00756bb1 MOV ESI,ECX */
    {   /* 00756bb3 CALL 0x72acc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756bb8u);
        recomp_call(c, 0x72acc0u);
    }
    c->eip = 0x756bb3u; recomp_jump(c, 0x756bb8u); return;
}
__attribute__((noinline)) void fn_00756bb8(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa11a0cu));  /* 00756bb8 MOV dword ptr [ESI],0xa11a0c */
    {   /* 00756bbe XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 00756bc0 MOV dword ptr [ESI + 0xc],EAX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 00756bc3 MOV dword ptr [ESI + 0x10],EAX */
    {   /* 00756bc6 INC dword ptr [0xb492e8] */
        uint32_t ad_ = 0xb492e8u;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa11b4cu));  /* 00756bcc MOV dword ptr [ESI],0xa11b4c */
    {   /* 00756bd2 INC dword ptr [0xb497b4] */
        uint32_t ad_ = 0xb497b4u;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa11becu));  /* 00756bd8 MOV dword ptr [ESI],0xa11bec */
    {   /* 00756bde INC dword ptr [0xb497c0] */
        uint32_t ad_ = 0xb497c0u;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa11e3cu));  /* 00756be4 MOV dword ptr [ESI],0xa11e3c */
    {   /* 00756bea INC dword ptr [0xb497f0] */
        uint32_t ad_ = 0xb497f0u;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 00756bf0 MOV EAX,ESI */
    {   /* 00756bf2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00756bf3 RET */
}
__attribute__((noinline)) void fn_00756c00(X86 *RECOMP_CTX c) {
    {   /* 00756c00 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756c02 PUSH 0x989ff8 */
        uint32_t v_ = 0x989ff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00756c07 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00756c0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00756c0e MOV dword ptr FS:[0x0],ESP */
    {   /* 00756c15 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756c16 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00756c17 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00756c19 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa11e3cu));  /* 00756c1d MOV dword ptr [ESI],0xa11e3c */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00756c23 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 00756c2b CALL 0x72ab60 */
        c->r[4] -= 4; wr32(c->r[4], 0x756c30u);
        recomp_call(c, 0x72ab60u);
    }
    c->eip = 0x756c2bu; recomp_jump(c, 0x756c30u); return;
}
__attribute__((noinline)) void fn_00756c30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb497f0u);  /* 00756c30 MOV EAX,dword ptr [0xb497f0] */
    {   /* 00756c35 DEC EAX */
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
    c->r[1] = c->r[6];  /* 00756c36 MOV ECX,ESI */
    wr32(0xb497f0u, (uint32_t)(c->r[0]));  /* 00756c38 MOV dword ptr [0xb497f0],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 00756c3d MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 00756c45 CALL 0x7563c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756c4au);
        recomp_call(c, 0x7563c0u);
    }
    c->eip = 0x756c45u; recomp_jump(c, 0x756c4au); return;
}
__attribute__((noinline)) void fn_00756c4a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00756c4a MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 00756c4e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00756c4f MOV dword ptr FS:[0x0],ECX */
    {   /* 00756c56 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00756c59 RET */
}
__attribute__((noinline)) void fn_00756c60(X86 *RECOMP_CTX c) {
    {   /* 00756c60 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756c62 PUSH 0x98a01b */
        uint32_t v_ = 0x98a01bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00756c67 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00756c6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00756c6e MOV dword ptr FS:[0x0],ESP */
    {   /* 00756c75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756c76 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756c78 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756c7du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x756c78u; recomp_jump(c, 0x756c7du); return;
}
__attribute__((noinline)) void fn_00756c7d(X86 *RECOMP_CTX c) {
    {   /* 00756c7d ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 00756c80 MOV dword ptr [ESP],EAX */
    {   /* 00756c83 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 00756c85 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x756c8du; recomp_jump(c, 0x756ca5u); return; }  /* 00756c8d JE 0x756ca5 */
    c->eip = 0x756c8du; recomp_jump(c, 0x756c8fu); return;
}
__attribute__((noinline)) void fn_00756c8f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00756c8f MOV ECX,EAX */
    {   /* 00756c91 CALL 0x756bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756c96u);
        recomp_call(c, 0x756bb0u);
    }
    c->eip = 0x756c91u; recomp_jump(c, 0x756c96u); return;
}
__attribute__((noinline)) void fn_00756c96(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00756c96 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00756c9a MOV dword ptr FS:[0x0],ECX */
    {   /* 00756ca1 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00756ca4 RET */
}
__attribute__((noinline)) void fn_00756ca5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00756ca5 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 00756ca9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00756cab MOV dword ptr FS:[0x0],ECX */
    {   /* 00756cb2 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00756cb5 RET */
}
__attribute__((noinline)) void fn_00756cc0(X86 *RECOMP_CTX c) {
    {   /* 00756cc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756cc2 PUSH 0x98a01b */
        uint32_t v_ = 0x98a01bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00756cc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00756ccd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00756cce MOV dword ptr FS:[0x0],ESP */
    {   /* 00756cd5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756cd6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756cd7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756cd8 PUSH 0xb48d00 */
        uint32_t v_ = 0xb48d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00756cdd MOV ESI,ECX */
    {   /* 00756cdf CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x756ce5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756cdfu; recomp_jump(c, 0x756ce5u); return;
}
__attribute__((noinline)) void fn_00756ce5(X86 *RECOMP_CTX c) {
    {   /* 00756ce5 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x756cebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756ce5u; recomp_jump(c, 0x756cebu); return;
}
__attribute__((noinline)) void fn_00756ceb(X86 *RECOMP_CTX c) {
    wr32(0xb48d78u, (uint32_t)(c->r[0]));  /* 00756ceb MOV dword ptr [0xb48d78],EAX */
    c->r[0] = rd32(0xb48d7cu);  /* 00756cf0 MOV EAX,dword ptr [0xb48d7c] */
    {   /* 00756cf5 INC EAX */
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
    {   /* 00756cf6 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xb48d7cu, (uint32_t)(c->r[0]));  /* 00756cf8 MOV dword ptr [0xb48d7c],EAX */
    {   /* 00756cfd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756d02u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x756cfdu; recomp_jump(c, 0x756d02u); return;
}
__attribute__((noinline)) void fn_00756d02(X86 *RECOMP_CTX c) {
    {   /* 00756d02 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 00756d05 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 00756d09 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 00756d0b MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x756d13u; recomp_jump(c, 0x756d20u); return; }  /* 00756d13 JE 0x756d20 */
    c->eip = 0x756d13u; recomp_jump(c, 0x756d15u); return;
}
__attribute__((noinline)) void fn_00756d15(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00756d15 MOV ECX,EAX */
    {   /* 00756d17 CALL 0x756bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756d1cu);
        recomp_call(c, 0x756bb0u);
    }
    c->eip = 0x756d17u; recomp_jump(c, 0x756d1cu); return;
}
__attribute__((noinline)) void fn_00756d1c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00756d1c MOV EDI,EAX */
    c->eip = 0x756d1eu; recomp_jump(c, 0x756d22u); return;  /* 00756d1e JMP 0x756d22 */
}
__attribute__((noinline)) void fn_00756d20(X86 *RECOMP_CTX c) {
    {   /* 00756d20 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x756d20u; recomp_jump(c, 0x756d22u); return;
}
__attribute__((noinline)) void fn_00756d22(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00756d22 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32(c->r[6]);  /* 00756d26 MOV EAX,dword ptr [ESI] */
    {   /* 00756d28 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756d29 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756d2a MOV ECX,ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00756d2c MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 00756d34 CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x756d3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756d34u; recomp_jump(c, 0x756d3au); return;
}
__attribute__((noinline)) void fn_00756d3a(X86 *RECOMP_CTX c) {
    {   /* 00756d3a DEC dword ptr [0xb48d7c] */
        uint32_t ad_ = 0xb48d7cu;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x756d40u; recomp_jump(c, 0x756d4cu); return; }  /* 00756d40 JNE 0x756d4c */
    c->eip = 0x756d40u; recomp_jump(c, 0x756d42u); return;
}
__attribute__((noinline)) void fn_00756d42(X86 *RECOMP_CTX c) {
    wr32(0xb48d78u, (uint32_t)(0x0u));  /* 00756d42 MOV dword ptr [0xb48d78],0x0 */
    c->eip = 0x756d42u; recomp_jump(c, 0x756d4cu); return;
}
__attribute__((noinline)) void fn_00756d4c(X86 *RECOMP_CTX c) {
    {   /* 00756d4c PUSH 0xb48d00 */
        uint32_t v_ = 0xb48d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756d51 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x756d57u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756d51u; recomp_jump(c, 0x756d57u); return;
}
__attribute__((noinline)) void fn_00756d57(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00756d57 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[7];  /* 00756d5b MOV EAX,EDI */
    {   /* 00756d5d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00756d5e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00756d5f MOV dword ptr FS:[0x0],ECX */
    {   /* 00756d66 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756d69 RET 0x4 */
}
__attribute__((noinline)) void fn_00756d70(X86 *RECOMP_CTX c) {
    {   /* 00756d70 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756d71 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00756d72 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 00756d74 MOV EAX,dword ptr [ESI] */
    c->r[1] = (c->r[4] + 0x7u);  /* 00756d76 LEA ECX,dword ptr [ESP + 0x7] */
    {   /* 00756d7a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756d7b MOV ECX,ESI */
    {   /* 00756d7d CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x756d80u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756d7du; recomp_jump(c, 0x756d80u); return;
}
__attribute__((noinline)) void fn_00756d80(X86 *RECOMP_CTX c) {
    {   /* 00756d80 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00756d82 MOV ECX,dword ptr [ESP + 0x10] */
    if (c->eflags_zf) { c->eip = 0x756d86u; recomp_jump(c, 0x756d91u); return; }  /* 00756d86 JE 0x756d91 */
    c->eip = 0x756d86u; recomp_jump(c, 0x756d88u); return;
}
__attribute__((noinline)) void fn_00756d88(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[1] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00756d8e FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x756d8eu; recomp_jump(c, 0x756d91u); return;
}
__attribute__((noinline)) void fn_00756d91(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 00756d91 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 00756d95 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756d96 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756d97 MOV ECX,ESI */
    {   /* 00756d99 CALL 0x734800 */
        c->r[4] -= 4; wr32(c->r[4], 0x756d9eu);
        recomp_call(c, 0x734800u);
    }
    c->eip = 0x756d99u; recomp_jump(c, 0x756d9eu); return;
}
__attribute__((noinline)) void fn_00756d9e(X86 *RECOMP_CTX c) {
    {   /* 00756d9e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00756d9f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00756da0 RET 0x8 */
}
__attribute__((noinline)) void fn_00756db0(X86 *RECOMP_CTX c) {
    {   /* 00756db0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00756db1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00756db3 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00756db6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x756db8u; recomp_jump(c, 0x756dfbu); return; }  /* 00756db8 JNE 0x756dfb */
    c->eip = 0x756db8u; recomp_jump(c, 0x756dbau); return;
}
__attribute__((noinline)) void fn_00756dba(X86 *RECOMP_CTX c) {
    {   /* 00756dba PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756dbc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756dc1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x756dbcu; recomp_jump(c, 0x756dc1u); return;
}
__attribute__((noinline)) void fn_00756dc1(X86 *RECOMP_CTX c) {
    {   /* 00756dc1 ADD ESP,0x4 */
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
    {   /* 00756dc4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x756dc6u; recomp_jump(c, 0x756dd9u); return; }  /* 00756dc6 JE 0x756dd9 */
    c->eip = 0x756dc6u; recomp_jump(c, 0x756dc8u); return;
}
__attribute__((noinline)) void fn_00756dc8(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 00756dc8 MOV dword ptr [EAX],0x0 */
    c->r[1] = rd32(0xad12c4u);  /* 00756dce MOV ECX,dword ptr [0xad12c4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 00756dd4 MOV dword ptr [EAX + 0x4],ECX */
    c->eip = 0x756dd7u; recomp_jump(c, 0x756ddbu); return;  /* 00756dd7 JMP 0x756ddb */
}
__attribute__((noinline)) void fn_00756dd9(X86 *RECOMP_CTX c) {
    {   /* 00756dd9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x756dd9u; recomp_jump(c, 0x756ddbu); return;
}
__attribute__((noinline)) void fn_00756ddb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 00756ddb MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 00756dde TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 00756de0 MOV dword ptr [ESI + 0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x756de3u; recomp_jump(c, 0x756dedu); return; }  /* 00756de3 JE 0x756ded */
    c->eip = 0x756de3u; recomp_jump(c, 0x756de5u); return;
}
__attribute__((noinline)) void fn_00756de5(X86 *RECOMP_CTX c) {
    {   /* 00756de5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756de6 MOV ECX,ESI */
    {   /* 00756de8 CALL 0x756420 */
        c->r[4] -= 4; wr32(c->r[4], 0x756dedu);
        recomp_call(c, 0x756420u);
    }
    c->eip = 0x756de8u; recomp_jump(c, 0x756dedu); return;
}
__attribute__((noinline)) void fn_00756ded(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 00756ded MOV EDX,dword ptr [ESP + 0x8] */
    wr8(c->r[2], (uint8_t)(0x1u));  /* 00756df1 MOV byte ptr [EDX],0x1 */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00756df4 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00756df7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756df8 RET 0x4 */
}
__attribute__((noinline)) void fn_00756dfb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00756dfb MOV EAX,dword ptr [ESP + 0x8] */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 00756dff MOV byte ptr [EAX],0x0 */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00756e02 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00756e05 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756e06 RET 0x4 */
}
__attribute__((noinline)) void fn_00756e10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00756e10 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00756e16 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756e18 PUSH 0x98a03b */
        uint32_t v_ = 0x98a03bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756e1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00756e1e MOV dword ptr FS:[0x0],ESP */
    {   /* 00756e25 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00756e26 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 00756e2a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00756e2c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756e2d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00756e2e MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x756e30u; recomp_jump(c, 0x756e92u); return; }  /* 00756e30 JE 0x756e92 */
    c->eip = 0x756e30u; recomp_jump(c, 0x756e32u); return;
}
__attribute__((noinline)) void fn_00756e32(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 00756e32 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 00756e38 MOV EAX,dword ptr [ECX] */
    {   /* 00756e3a PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756e3c PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756e3e CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x756e41u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756e3eu; recomp_jump(c, 0x756e41u); return;
}
__attribute__((noinline)) void fn_00756e41(X86 *RECOMP_CTX c) {
    wr16((c->r[0] + 0x4u), (uint16_t)(0x10u));  /* 00756e41 MOV word ptr [EAX + 0x4],0x10 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00756e47 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 00756e4b MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 00756e4e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00756e4f MOV ECX,EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 00756e51 MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 00756e59 CALL 0x7d3c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x756e5eu);
        recomp_call(c, 0x7d3c70u);
    }
    c->eip = 0x756e59u; recomp_jump(c, 0x756e5eu); return;
}
__attribute__((noinline)) void fn_00756e5e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00756e5e MOV EDX,dword ptr [EDI] */
    c->r[6] = c->r[0];  /* 00756e60 MOV ESI,EAX */
    {   /* 00756e62 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00756e63 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00756e65 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 00756e6d CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x756e70u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756e6du; recomp_jump(c, 0x756e70u); return;
}
__attribute__((noinline)) void fn_00756e70(X86 *RECOMP_CTX c) {
    {   /* 00756e70 CMP word ptr [ESI + 0x4],0x0 */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x756e75u; recomp_jump(c, 0x756e8au); return; }  /* 00756e75 JE 0x756e8a */
    c->eip = 0x756e75u; recomp_jump(c, 0x756e77u); return;
}
__attribute__((noinline)) void fn_00756e77(X86 *RECOMP_CTX c) {
    {   /* 00756e77 DEC word ptr [ESI + 0x6] */
        uint32_t ad_ = (c->r[6] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00756e7b CMP word ptr [ESI + 0x6],0x0 */
        uint32_t ad_ = (c->r[6] + 0x6u);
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
    if (!c->eflags_zf) { c->eip = 0x756e80u; recomp_jump(c, 0x756e8au); return; }  /* 00756e80 JNE 0x756e8a */
    c->eip = 0x756e80u; recomp_jump(c, 0x756e82u); return;
}
__attribute__((noinline)) void fn_00756e82(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00756e82 MOV EAX,dword ptr [ESI] */
    {   /* 00756e84 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756e86 MOV ECX,ESI */
    {   /* 00756e88 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x756e8au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756e88u; recomp_jump(c, 0x756e8au); return;
}
__attribute__((noinline)) void fn_00756e8a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00756e8a MOV EDX,dword ptr [EDI] */
    {   /* 00756e8c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00756e8d MOV ECX,EDI */
    {   /* 00756e8f CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x756e92u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756e8fu; recomp_jump(c, 0x756e92u); return;
}
__attribute__((noinline)) void fn_00756e92(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00756e92 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00756e96 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00756e97 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00756e98 MOV dword ptr FS:[0x0],ECX */
    {   /* 00756e9f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00756ea0 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756ea3 RET 0x4 */
}
__attribute__((noinline)) void fn_00756eb0(X86 *RECOMP_CTX c) {
    {   /* 00756eb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756eb1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00756eb2 MOV EDI,ECX */
    {   /* 00756eb4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x756eb6u; recomp_jump(c, 0x756ec4u); return; }  /* 00756eb6 JE 0x756ec4 */
    c->eip = 0x756eb6u; recomp_jump(c, 0x756eb8u); return;
}
__attribute__((noinline)) void fn_00756eb8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 00756eb8 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 00756ebb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x756ebdu; recomp_jump(c, 0x756ec4u); return; }  /* 00756ebd JE 0x756ec4 */
    c->eip = 0x756ebdu; recomp_jump(c, 0x756ebfu); return;
}
__attribute__((noinline)) void fn_00756ebf(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 00756ebf FLD float ptr [EAX + 0xc] */
    c->eip = 0x756ec2u; recomp_jump(c, 0x756ecau); return;  /* 00756ec2 JMP 0x756eca */
}
__attribute__((noinline)) void fn_00756ec4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad12c4u));  /* 00756ec4 FLD float ptr [0xad12c4] */
    c->eip = 0x756ec4u; recomp_jump(c, 0x756ecau); return;
}
__attribute__((noinline)) void fn_00756eca(X86 *RECOMP_CTX c) {
    {   /* 00756eca FMUL float ptr [0x9f2e90] */
        double v_ = (double)rdf32(0x9f2e90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00756ed0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756ed2 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756ed4 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756ed6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756ed7 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00756eda CALL 0x76cda0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756edfu);
        recomp_call(c, 0x76cda0u);
    }
    c->eip = 0x756edau; recomp_jump(c, 0x756edfu); return;
}
__attribute__((noinline)) void fn_00756edf(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00756edf MOV ESI,EAX */
    {   /* 00756ee1 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00756ee4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x756ee6u; recomp_jump(c, 0x756f0eu); return; }  /* 00756ee6 JE 0x756f0e */
    c->eip = 0x756ee6u; recomp_jump(c, 0x756ee8u); return;
}
__attribute__((noinline)) void fn_00756ee8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00756ee8 MOV EAX,dword ptr [EDI] */
    {   /* 00756eea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00756eeb MOV ECX,EDI */
    {   /* 00756eed CALL dword ptr [EAX + 0x98] */
        uint32_t t_ = rd32((c->r[0] + 0x98u));
        c->r[4] -= 4; wr32(c->r[4], 0x756ef3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756eedu; recomp_jump(c, 0x756ef3u); return;
}
__attribute__((noinline)) void fn_00756ef3(X86 *RECOMP_CTX c) {
    {   /* 00756ef3 PUSH 0xa3a230 */
        uint32_t v_ = 0xa3a230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756ef8 MOV ECX,ESI */
    {   /* 00756efa CALL 0x6f14d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756effu);
        recomp_call(c, 0x6f14d0u);
    }
    c->eip = 0x756efau; recomp_jump(c, 0x756effu); return;
}
__attribute__((noinline)) void fn_00756eff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00756eff MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 00756f03 MOV EDX,dword ptr [ECX] */
    {   /* 00756f05 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756f07 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756f08 CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x756f0eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x756f08u; recomp_jump(c, 0x756f0eu); return;
}
__attribute__((noinline)) void fn_00756f0e(X86 *RECOMP_CTX c) {
    {   /* 00756f0e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00756f0f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756f10 RET 0x4 */
}
__attribute__((noinline)) void fn_00756f20(X86 *RECOMP_CTX c) {
    {   /* 00756f20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00756f21 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 00756f25 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756f26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756f27 CALL 0x756470 */
        c->r[4] -= 4; wr32(c->r[4], 0x756f2cu);
        recomp_call(c, 0x756470u);
    }
    c->eip = 0x756f27u; recomp_jump(c, 0x756f2cu); return;
}
__attribute__((noinline)) void fn_00756f2c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb497f4u);  /* 00756f2c MOV EAX,dword ptr [0xb497f4] */
    {   /* 00756f31 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756f32 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x756f37u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x756f32u; recomp_jump(c, 0x756f37u); return;
}
__attribute__((noinline)) void fn_00756f37(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00756f37 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00756f3b MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00756f3f ADD ESP,0x4 */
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
    {   /* 00756f42 CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00756f44 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_cf) { c->eip = 0x756f48u; recomp_jump(c, 0x756f58u); return; }  /* 00756f48 JB 0x756f58 */
    c->eip = 0x756f48u; recomp_jump(c, 0x756f4au); return;
}
__attribute__((noinline)) void fn_00756f4a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00756f4a MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00756f4e ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 00756f50 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756f51 MOV ECX,ESI */
    {   /* 00756f53 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x756f58u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x756f53u; recomp_jump(c, 0x756f58u); return;
}
__attribute__((noinline)) void fn_00756f58(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 00756f58 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 00756f5c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756f5d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00756f5e MOV ECX,ESI */
    {   /* 00756f60 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756f65u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x756f60u; recomp_jump(c, 0x756f65u); return;
}
__attribute__((noinline)) void fn_00756f65(X86 *RECOMP_CTX c) {
    {   /* 00756f65 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00756f66 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00756f67 RET 0x4 */
}
__attribute__((noinline)) void fn_00756f70(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[4] + 0x10u)));  /* 00756f70 MOVZX EAX,byte ptr [ESP + 0x10] */
    c->r[1] = (uint32_t)(rd8((c->r[4] + 0x4u)));  /* 00756f75 MOVZX ECX,byte ptr [ESP + 0x4] */
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x8u)));  /* 00756f7a MOVZX EDX,byte ptr [ESP + 0x8] */
    c->r[0] = shl32_f(c, c->r[0], 0x8u);  /* 00756f7f SHL EAX,0x8 */
    {   /* 00756f82 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[1] = (uint32_t)(rd8((c->r[4] + 0xcu)));  /* 00756f84 MOVZX ECX,byte ptr [ESP + 0xc] */
    c->r[0] = shl32_f(c, c->r[0], 0x8u);  /* 00756f89 SHL EAX,0x8 */
    {   /* 00756f8c ADD EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    c->r[0] = shl32_f(c, c->r[0], 0x8u);  /* 00756f8e SHL EAX,0x8 */
    {   /* 00756f91 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00756f93 RET */
}
__attribute__((noinline)) void fn_00756fa0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00756fa0 FLD float ptr [ESP + 0x10] */
    {   /* 00756fa4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756fa5 FMUL float ptr [0xa021d8] */
        double v_ = (double)rdf32(0xa021d8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00756fab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00756fac FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00756faf CALL 0x7d40f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756fb4u);
        recomp_call(c, 0x7d40f0u);
    }
    c->eip = 0x756fafu; recomp_jump(c, 0x756fb4u); return;
}
__attribute__((noinline)) void fn_00756fb4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 00756fb4 FLD float ptr [ESP + 0xc] */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 00756fb8 MOV BL,AL */
    {   /* 00756fba FMUL float ptr [0xa021d8] */
        double v_ = (double)rdf32(0xa021d8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00756fc0 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00756fc3 CALL 0x7d40f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756fc8u);
        recomp_call(c, 0x7d40f0u);
    }
    c->eip = 0x756fc3u; recomp_jump(c, 0x756fc8u); return;
}
__attribute__((noinline)) void fn_00756fc8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00756fc8 FLD float ptr [ESP + 0x10] */
    wr8((c->r[4] + 0x18u), (uint8_t)((uint8_t)c->r[0]));  /* 00756fcc MOV byte ptr [ESP + 0x18],AL */
    {   /* 00756fd0 FMUL float ptr [0xa021d8] */
        double v_ = (double)rdf32(0xa021d8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00756fd6 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00756fd9 CALL 0x7d40f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756fdeu);
        recomp_call(c, 0x7d40f0u);
    }
    c->eip = 0x756fd9u; recomp_jump(c, 0x756fdeu); return;
}
__attribute__((noinline)) void fn_00756fde(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00756fde FLD float ptr [ESP + 0x14] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 00756fe2 MOV byte ptr [ESP + 0xc],AL */
    {   /* 00756fe6 FMUL float ptr [0xa021d8] */
        double v_ = (double)rdf32(0xa021d8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00756fec FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00756fef CALL 0x7d40f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x756ff4u);
        recomp_call(c, 0x7d40f0u);
    }
    c->eip = 0x756fefu; recomp_jump(c, 0x756ff4u); return;
}
__attribute__((noinline)) void fn_00756ff4(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x18u)));  /* 00756ff4 MOVZX EDX,byte ptr [ESP + 0x18] */
    c->r[1] = (uint32_t)((uint8_t)c->r[3]);  /* 00756ff9 MOVZX ECX,BL */
    c->r[1] = shl32_f(c, c->r[1], 0x8u);  /* 00756ffc SHL ECX,0x8 */
    {   /* 00756fff ADD ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0xcu)));  /* 00757001 MOVZX EDX,byte ptr [ESP + 0xc] */
    c->r[1] = shl32_f(c, c->r[1], 0x8u);  /* 00757006 SHL ECX,0x8 */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 00757009 MOVZX EAX,AL */
    {   /* 0075700c ADD ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 0075700e ADD ESP,0x4 */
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
    c->r[1] = shl32_f(c, c->r[1], 0x8u);  /* 00757011 SHL ECX,0x8 */
    {   /* 00757014 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    {   /* 00757016 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757017 RET */
}
__attribute__((noinline)) void fn_00757020(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x18u));  /* 00757020 MOV EAX,dword ptr [ECX + 0x18] */
    {   /* 00757023 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x10u);  /* 00757024 LEA ESI,dword ptr [ECX + 0x10] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00757027 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0075702a AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075702f CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x757031u; recomp_jump(c, 0x75703eu); return; }  /* 00757031 JNE 0x75703e */
    c->eip = 0x757031u; recomp_jump(c, 0x757033u); return;
}
__attribute__((noinline)) void fn_00757033(X86 *RECOMP_CTX c) {
    {   /* 00757033 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757035 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757036 CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x75703bu);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x757036u; recomp_jump(c, 0x75703bu); return;
}
__attribute__((noinline)) void fn_0075703b(X86 *RECOMP_CTX c) {
    {   /* 0075703b ADD ESP,0x8 */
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
    c->eip = 0x75703bu; recomp_jump(c, 0x75703eu); return;
}
__attribute__((noinline)) void fn_0075703e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0075703e MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 00757041 MOV EDX,dword ptr [ESI] */
    c->r[0] = (c->r[1] + c->r[1] * 2u);  /* 00757043 LEA EAX,dword ptr [ECX + ECX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 00757046 SHL EAX,0x4 */
    {   /* 00757049 ADD EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    {   /* 0075704b INC ECX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0075704c MOV dword ptr [ESI + 0x4],ECX */
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0075704f MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 00757053 MOVAPS XMM0,xmmword ptr [ESI] */
        uint32_t s0_ = rd32(c->r[6] + 0u);
        uint32_t s1_ = rd32(c->r[6] + 4u);
        uint32_t s2_ = rd32(c->r[6] + 8u);
        uint32_t s3_ = rd32(c->r[6] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00757056 MOVAPS xmmword ptr [EAX],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[0] + 0u, s0_);
        wr32(c->r[0] + 4u, s1_);
        wr32(c->r[0] + 8u, s2_);
        wr32(c->r[0] + 12u, s3_);
    }
    {   /* 00757059 MOVAPS XMM0,xmmword ptr [ESI + 0x10] */
        uint32_t s0_ = rd32((c->r[6] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0075705d MOVAPS xmmword ptr [EAX + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x10u) + 0u, s0_);
        wr32((c->r[0] + 0x10u) + 4u, s1_);
        wr32((c->r[0] + 0x10u) + 8u, s2_);
        wr32((c->r[0] + 0x10u) + 12u, s3_);
    }
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 00757061 MOV ECX,dword ptr [ESI + 0x20] */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 00757064 MOV EDX,dword ptr [ECX + 0xc] */
    {   /* 00757067 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757069u; recomp_jump(c, 0x757079u); return; }  /* 00757069 JE 0x757079 */
    c->eip = 0x757069u; recomp_jump(c, 0x75706bu); return;
}
__attribute__((noinline)) void fn_0075706b(X86 *RECOMP_CTX c) {
    c->eip = 0x75706bu; recomp_jump(c, 0x757070u); return;  /* 0075706b JMP 0x757070 */
}
__attribute__((noinline)) void fn_00757070(X86 *RECOMP_CTX c) {
L_00757070: ;
    c->r[1] = c->r[2];  /* 00757070 MOV ECX,EDX */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 00757072 MOV EDX,dword ptr [ECX + 0xc] */
    {   /* 00757075 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x00757070u); }  /* 00757077 JNE 0x757070 */
    c->eip = 0x757077u; recomp_jump(c, 0x757079u); return;
}
__attribute__((noinline)) void fn_00757079(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x20u), (uint32_t)(c->r[1]));  /* 00757079 MOV dword ptr [EAX + 0x20],ECX */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0075707c MOV ECX,dword ptr [ESI + 0x20] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0075707f MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x24u), (uint32_t)(c->r[2]));  /* 00757082 MOV dword ptr [EAX + 0x24],EDX */
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 00757085 MOV EDX,dword ptr [ESI + 0x24] */
    c->r[1] = rd32((c->r[2] + 0xcu));  /* 00757088 MOV ECX,dword ptr [EDX + 0xc] */
    {   /* 0075708b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75708du; recomp_jump(c, 0x757099u); return; }  /* 0075708d JE 0x757099 */
    c->eip = 0x75708du; recomp_jump(c, 0x75708fu); return;
}
__attribute__((noinline)) void fn_0075708f(X86 *RECOMP_CTX c) {
    ;  /* 0075708f NOP */
    c->eip = 0x75708fu; recomp_jump(c, 0x757090u); return;
}
__attribute__((noinline)) void fn_00757090(X86 *RECOMP_CTX c) {
L_00757090: ;
    c->r[2] = c->r[1];  /* 00757090 MOV EDX,ECX */
    c->r[1] = rd32((c->r[2] + 0xcu));  /* 00757092 MOV ECX,dword ptr [EDX + 0xc] */
    {   /* 00757095 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x00757090u); }  /* 00757097 JNE 0x757090 */
    c->eip = 0x757097u; recomp_jump(c, 0x757099u); return;
}
__attribute__((noinline)) void fn_00757099(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[2]));  /* 00757099 MOV dword ptr [EAX + 0x28],EDX */
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0075709c MOV ECX,dword ptr [ESI + 0x24] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0075709f MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x2cu), (uint32_t)(c->r[2]));  /* 007570a2 MOV dword ptr [EAX + 0x2c],EDX */
    {   /* 007570a5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007570a6 RET 0x4 */
}
__attribute__((noinline)) void fn_007570b0(X86 *RECOMP_CTX c) {
    {   /* 007570b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007570b1 MOV EBP,ESP */
    {   /* 007570b3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007570b6 SUB ESP,0x64 */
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
    {   /* 007570b9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 007570ba MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 007570bd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007570be PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 007570bf MOV EDI,dword ptr [EBP + 0xc] */
    c->eip = 0x7570bfu; recomp_jump(c, 0x7570c2u); return;
}
__attribute__((noinline)) void fn_007570c2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 007570c2 MOV EDX,dword ptr [EBP + 0x10] */
    c->r[0] = (c->r[7] + c->r[2]);  /* 007570c5 LEA EAX,dword ptr [EDI + EDX*0x1] */
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 007570c8 SAR EAX,0x1 */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 007570ca LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 007570cd SHL EAX,0x4 */
    {   /* 007570d0 MOVAPS XMM0,xmmword ptr [EAX + EBX*0x1 + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + c->r[3] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + c->r[3] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + c->r[3] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + c->r[3] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[6] = c->r[7];  /* 007570d5 MOV ESI,EDI */
    {   /* 007570d7 MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    c->r[4] = c->r[4];  /* 007570dc LEA ESP,dword ptr [ESP] */
    c->eip = 0x7570dcu; recomp_jump(c, 0x7570e0u); return;
}
__attribute__((noinline)) void fn_007570e0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + c->r[6] * 2u);  /* 007570e0 LEA ECX,dword ptr [ESI + ESI*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 007570e3 SHL ECX,0x4 */
    c->r[1] = (c->r[1] + c->r[3] + 0x1cu);  /* 007570e6 LEA ECX,dword ptr [ECX + EBX*0x1 + 0x1c] */
    c->r[3] = c->r[3];  /* 007570ea LEA EBX,dword ptr [EBX] */
    c->eip = 0x7570eau; recomp_jump(c, 0x7570f0u); return;
}
__attribute__((noinline)) void fn_007570f0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[1]));  /* 007570f0 FLD float ptr [ECX] */
    {   /* 007570f2 FCOMP float ptr [ESP + 0x5c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x5cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007570f6 FNSTSW AX */
    {   /* 007570f8 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7570fbu; recomp_jump(c, 0x757103u); return; }  /* 007570fb JP 0x757103 */
    c->eip = 0x7570fbu; recomp_jump(c, 0x7570fdu); return;
}
__attribute__((noinline)) void fn_007570fd(X86 *RECOMP_CTX c) {
    {   /* 007570fd INC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007570fe ADD ECX,0x30 */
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
    c->eip = 0x757101u; recomp_jump(c, 0x7570f0u); return;  /* 00757101 JMP 0x7570f0 */
}
__attribute__((noinline)) void fn_00757103(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[2] + c->r[2] * 2u);  /* 00757103 LEA EAX,dword ptr [EDX + EDX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 00757106 SHL EAX,0x4 */
    c->r[1] = (c->r[0] + c->r[3] + 0x1cu);  /* 00757109 LEA ECX,dword ptr [EAX + EBX*0x1 + 0x1c] */
    c->r[1] = c->r[1];  /* 0075710d LEA ECX,dword ptr [ECX] */
    c->eip = 0x75710du; recomp_jump(c, 0x757110u); return;
}
__attribute__((noinline)) void fn_00757110(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 00757110 FLD float ptr [ESP + 0x5c] */
    {   /* 00757114 FCOMP float ptr [ECX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[1]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00757116 FNSTSW AX */
    {   /* 00757118 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x75711bu; recomp_jump(c, 0x757123u); return; }  /* 0075711b JP 0x757123 */
    c->eip = 0x75711bu; recomp_jump(c, 0x75711du); return;
}
__attribute__((noinline)) void fn_0075711d(X86 *RECOMP_CTX c) {
    {   /* 0075711d DEC EDX */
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
    {   /* 0075711e SUB ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    c->eip = 0x757121u; recomp_jump(c, 0x757110u); return;  /* 00757121 JMP 0x757110 */
}
__attribute__((noinline)) void fn_00757123(X86 *RECOMP_CTX c) {
    {   /* 00757123 CMP EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x757125u; recomp_jump(c, 0x7571b6u); return; }  /* 00757125 JL 0x7571b6 */
    c->eip = 0x757125u; recomp_jump(c, 0x75712bu); return;
}
__attribute__((noinline)) void fn_0075712b(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x75712bu; recomp_jump(c, 0x7571acu); return; }  /* 0075712b JE 0x7571ac */
    c->eip = 0x75712bu; recomp_jump(c, 0x75712du); return;
}
__attribute__((noinline)) void fn_0075712d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[2] + c->r[2] * 2u);  /* 0075712d LEA ECX,dword ptr [EDX + EDX*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 00757130 SHL ECX,0x4 */
    c->r[7] = rd32((c->r[1] + c->r[3] + 0x20u));  /* 00757133 MOV EDI,dword ptr [ECX + EBX*0x1 + 0x20] */
    {   /* 00757137 MOVAPS XMM0,xmmword ptr [ECX + EBX*0x1] */
        uint32_t s0_ = rd32((c->r[1] + c->r[3]) + 0u);
        uint32_t s1_ = rd32((c->r[1] + c->r[3]) + 4u);
        uint32_t s2_ = rd32((c->r[1] + c->r[3]) + 8u);
        uint32_t s3_ = rd32((c->r[1] + c->r[3]) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0075713b MOVAPS XMM1,xmmword ptr [ECX + EBX*0x1 + 0x10] */
        uint32_t s0_ = rd32((c->r[1] + c->r[3] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + c->r[3] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + c->r[3] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + c->r[3] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[0] = (c->r[1] + c->r[3]);  /* 00757140 LEA EAX,dword ptr [ECX + EBX*0x1] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 00757143 MOV ECX,dword ptr [EAX + 0x24] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 00757146 MOV dword ptr [ESP + 0x34],ECX */
    c->r[1] = rd32((c->r[0] + 0x28u));  /* 0075714a MOV ECX,dword ptr [EAX + 0x28] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 0075714d MOV dword ptr [ESP + 0x38],ECX */
    c->r[1] = rd32((c->r[0] + 0x2cu));  /* 00757151 MOV ECX,dword ptr [EAX + 0x2c] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 00757154 MOV dword ptr [ESP + 0x3c],ECX */
    c->r[1] = (c->r[6] + c->r[6] * 2u);  /* 00757158 LEA ECX,dword ptr [ESI + ESI*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0075715b SHL ECX,0x4 */
    {   /* 0075715e MOVAPS XMM2,xmmword ptr [ECX + EBX*0x1] */
        uint32_t s0_ = rd32((c->r[1] + c->r[3]) + 0u);
        uint32_t s1_ = rd32((c->r[1] + c->r[3]) + 4u);
        uint32_t s2_ = rd32((c->r[1] + c->r[3]) + 8u);
        uint32_t s3_ = rd32((c->r[1] + c->r[3]) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00757162 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 00757164 MOVAPS xmmword ptr [EAX],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32(c->r[0] + 0u, s0_);
        wr32(c->r[0] + 4u, s1_);
        wr32(c->r[0] + 8u, s2_);
        wr32(c->r[0] + 12u, s3_);
    }
    {   /* 00757167 MOVAPS XMM2,xmmword ptr [ECX + 0x10] */
        uint32_t s0_ = rd32((c->r[1] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x10u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0075716b MOVAPS xmmword ptr [EAX + 0x10],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[0] + 0x10u) + 0u, s0_);
        wr32((c->r[0] + 0x10u) + 4u, s1_);
        wr32((c->r[0] + 0x10u) + 8u, s2_);
        wr32((c->r[0] + 0x10u) + 12u, s3_);
    }
    c->r[3] = rd32((c->r[1] + 0x20u));  /* 0075716f MOV EBX,dword ptr [ECX + 0x20] */
    wr32((c->r[0] + 0x20u), (uint32_t)(c->r[3]));  /* 00757172 MOV dword ptr [EAX + 0x20],EBX */
    c->r[3] = rd32((c->r[1] + 0x24u));  /* 00757175 MOV EBX,dword ptr [ECX + 0x24] */
    wr32((c->r[0] + 0x24u), (uint32_t)(c->r[3]));  /* 00757178 MOV dword ptr [EAX + 0x24],EBX */
    c->r[3] = rd32((c->r[1] + 0x28u));  /* 0075717b MOV EBX,dword ptr [ECX + 0x28] */
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[3]));  /* 0075717e MOV dword ptr [EAX + 0x28],EBX */
    c->r[3] = rd32((c->r[1] + 0x2cu));  /* 00757181 MOV EBX,dword ptr [ECX + 0x2c] */
    wr32((c->r[0] + 0x2cu), (uint32_t)(c->r[3]));  /* 00757184 MOV dword ptr [EAX + 0x2c],EBX */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 00757187 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0075718b MOV EBX,dword ptr [EBP + 0x8] */
    wr32((c->r[1] + 0x24u), (uint32_t)(c->r[0]));  /* 0075718e MOV dword ptr [ECX + 0x24],EAX */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 00757191 MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 00757195 MOV dword ptr [ECX + 0x28],EAX */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 00757198 MOV EAX,dword ptr [ESP + 0x3c] */
    wr32((c->r[1] + 0x20u), (uint32_t)(c->r[7]));  /* 0075719c MOV dword ptr [ECX + 0x20],EDI */
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 0075719f MOV EDI,dword ptr [EBP + 0xc] */
    {   /* 007571a2 MOVAPS xmmword ptr [ECX],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[1] + 0u, s0_);
        wr32(c->r[1] + 4u, s1_);
        wr32(c->r[1] + 8u, s2_);
        wr32(c->r[1] + 12u, s3_);
    }
    {   /* 007571a5 MOVAPS xmmword ptr [ECX + 0x10],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[1] + 0x10u) + 0u, s0_);
        wr32((c->r[1] + 0x10u) + 4u, s1_);
        wr32((c->r[1] + 0x10u) + 8u, s2_);
        wr32((c->r[1] + 0x10u) + 12u, s3_);
    }
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[0]));  /* 007571a9 MOV dword ptr [ECX + 0x2c],EAX */
    c->eip = 0x7571a9u; recomp_jump(c, 0x7571acu); return;
}
__attribute__((noinline)) void fn_007571ac(X86 *RECOMP_CTX c) {
    {   /* 007571ac DEC EDX */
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
    {   /* 007571ad INC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007571ae CMP ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7571b0u; recomp_jump(c, 0x7570e0u); return; }  /* 007571b0 JLE 0x7570e0 */
    c->eip = 0x7571b0u; recomp_jump(c, 0x7571b6u); return;
}
__attribute__((noinline)) void fn_007571b6(X86 *RECOMP_CTX c) {
    {   /* 007571b6 CMP EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7571b8u; recomp_jump(c, 0x7571c9u); return; }  /* 007571b8 JGE 0x7571c9 */
    c->eip = 0x7571b8u; recomp_jump(c, 0x7571bau); return;
}
__attribute__((noinline)) void fn_007571ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 007571ba MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 007571bd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007571be PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007571bf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007571c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007571c1 CALL 0x7570b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7571c6u);
        recomp_call(c, 0x7570b0u);
    }
    c->eip = 0x7571c1u; recomp_jump(c, 0x7571c6u); return;
}
__attribute__((noinline)) void fn_007571c6(X86 *RECOMP_CTX c) {
    {   /* 007571c6 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7571c6u; recomp_jump(c, 0x7571c9u); return;
}
__attribute__((noinline)) void fn_007571c9(X86 *RECOMP_CTX c) {
    {   /* 007571c9 CMP ESI,dword ptr [EBP + 0x10] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0x10u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7571ccu; recomp_jump(c, 0x7571d8u); return; }  /* 007571cc JGE 0x7571d8 */
    c->eip = 0x7571ccu; recomp_jump(c, 0x7571ceu); return;
}
__attribute__((noinline)) void fn_007571ce(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[6];  /* 007571ce MOV EDI,ESI */
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[7]));  /* 007571d0 MOV dword ptr [EBP + 0xc],EDI */
    c->eip = 0x7571d3u; recomp_jump(c, 0x7570c2u); return;  /* 007571d3 JMP 0x7570c2 */
}
__attribute__((noinline)) void fn_007571d8(X86 *RECOMP_CTX c) {
    {   /* 007571d8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007571d9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007571da POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007571db MOV ESP,EBP */
    {   /* 007571dd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007571de RET */
}
__attribute__((noinline)) void fn_007571e0(X86 *RECOMP_CTX c) {
    {   /* 007571e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 007571e1 MOV EAX,dword ptr [ECX + 0x14] */
    {   /* 007571e4 CMP EAX,0x1 */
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
    wr8(c->r[4], (uint8_t)(0x0u));  /* 007571e7 MOV byte ptr [ESP],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7571ebu; recomp_jump(c, 0x757201u); return; }  /* 007571eb JLE 0x757201 */
    c->eip = 0x7571ebu; recomp_jump(c, 0x7571edu); return;
}
__attribute__((noinline)) void fn_007571ed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[4]);  /* 007571ed MOV EDX,dword ptr [ESP] */
    {   /* 007571f0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007571f1 DEC EAX */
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
    {   /* 007571f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 007571f3 MOV EAX,dword ptr [ECX + 0x10] */
    {   /* 007571f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007571f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007571f9 CALL 0x7570b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7571feu);
        recomp_call(c, 0x7570b0u);
    }
    c->eip = 0x7571f9u; recomp_jump(c, 0x7571feu); return;
}
__attribute__((noinline)) void fn_007571fe(X86 *RECOMP_CTX c) {
    {   /* 007571fe ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7571feu; recomp_jump(c, 0x757201u); return;
}
__attribute__((noinline)) void fn_00757201(X86 *RECOMP_CTX c) {
    {   /* 00757201 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757202 RET */
}
__attribute__((noinline)) void fn_00757210(X86 *RECOMP_CTX c) {
    {   /* 00757210 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00757211 MOV EBP,ESP */
    {   /* 00757213 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757216 SUB ESP,0xe4 */
        uint32_t a_ = c->r[4], b_ = 0xe4u;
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
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0075721c MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0075721f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757220 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757222 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757224 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757225 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[0]));  /* 00757226 MOV byte ptr [ESP + 0xf],AL */
    if (c->eflags_zf) { c->eip = 0x75722au; recomp_jump(c, 0x757439u); return; }  /* 0075722a JE 0x757439 */
    c->eip = 0x75722au; recomp_jump(c, 0x757230u); return;
}
__attribute__((noinline)) void fn_00757230(X86 *RECOMP_CTX c) {
    {   /* 00757230 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757231 CALL 0x4786b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757236u);
        recomp_call(c, 0x4786b0u);
    }
    c->eip = 0x757231u; recomp_jump(c, 0x757236u); return;
}
__attribute__((noinline)) void fn_00757236(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00757236 MOV EDI,EAX */
    {   /* 00757238 ADD ESP,0x4 */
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
    {   /* 0075723b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75723du; recomp_jump(c, 0x7573deu); return; }  /* 0075723d JE 0x7573de */
    c->eip = 0x75723du; recomp_jump(c, 0x757243u); return;
}
__attribute__((noinline)) void fn_00757243(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x10u));  /* 00757243 MOV ESI,dword ptr [EDI + 0x10] */
    {   /* 00757246 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757248u; recomp_jump(c, 0x7573deu); return; }  /* 00757248 JE 0x7573de */
    c->eip = 0x757248u; recomp_jump(c, 0x75724eu); return;
}
__attribute__((noinline)) void fn_0075724e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0075724e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00757251 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757253u; recomp_jump(c, 0x75725fu); return; }  /* 00757253 JE 0x75725f */
    c->eip = 0x757253u; recomp_jump(c, 0x757255u); return;
}
__attribute__((noinline)) void fn_00757255(X86 *RECOMP_CTX c) {
    {   /* 00757255 ADD EAX,0x14 */
        uint32_t a_ = c->r[0], b_ = 0x14u;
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
    if (c->eflags_zf) { c->eip = 0x757258u; recomp_jump(c, 0x75725fu); return; }  /* 00757258 JE 0x75725f */
    c->eip = 0x757258u; recomp_jump(c, 0x75725au); return;
}
__attribute__((noinline)) void fn_0075725a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0075725a MOV EAX,dword ptr [EAX + 0x1c] */
    c->eip = 0x75725du; recomp_jump(c, 0x757261u); return;  /* 0075725d JMP 0x757261 */
}
__attribute__((noinline)) void fn_0075725f(X86 *RECOMP_CTX c) {
    {   /* 0075725f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x75725fu; recomp_jump(c, 0x757261u); return;
}
__attribute__((noinline)) void fn_00757261(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00757261 MOV ECX,EAX */
    {   /* 00757263 AND CL,0x3f */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x3fu) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757266 CMP CL,0x8 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x757269u; recomp_jump(c, 0x7573deu); return; }  /* 00757269 JNE 0x7573de */
    c->eip = 0x757269u; recomp_jump(c, 0x75726fu); return;
}
__attribute__((noinline)) void fn_0075726f(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x8u);  /* 0075726f SHR EAX,0x8 */
    {   /* 00757272 AND EAX,0x1f */
        uint32_t r_ = (c->r[0] & 0x1fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757275 DEC EAX */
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
    {   /* 00757276 CMP EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x757279u; recomp_jump(c, 0x7573deu); return; }  /* 00757279 JA 0x7573de */
    c->eip = 0x757279u; recomp_jump(c, 0x75727fu); return;
}
__attribute__((noinline)) void fn_0075727f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[0] + 0x75744cu)));  /* 0075727f MOVZX EDX,byte ptr [EAX + 0x75744c] */
    {   /* 00757286 JMP dword ptr [EDX*0x4 + 0x757440] */
        uint32_t t_ = rd32((c->r[2] * 4u + 0x757440u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0075728d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[5] + 0x14u))) & 0xffu);  /* 0075728d MOV DL,byte ptr [EBP + 0x14] */
    {   /* 00757290 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00757292 SETE AL */
    {   /* 00757295 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757297u; recomp_jump(c, 0x7573deu); return; }  /* 00757297 JE 0x7573de */
    c->eip = 0x757297u; recomp_jump(c, 0x75729du); return;
}
__attribute__((noinline)) void fn_0075729d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0075729d MOV ECX,ESI */
    {   /* 0075729f CALL 0x48db90 */
        c->r[4] -= 4; wr32(c->r[4], 0x7572a4u);
        recomp_call(c, 0x48db90u);
    }
    c->eip = 0x75729fu; recomp_jump(c, 0x7572a4u); return;
}
__attribute__((noinline)) void fn_007572a4(X86 *RECOMP_CTX c) {
    {   /* 007572a4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7572a6u; recomp_jump(c, 0x7573deu); return; }  /* 007572a6 JE 0x7573de */
    c->eip = 0x7572a6u; recomp_jump(c, 0x7572acu); return;
}
__attribute__((noinline)) void fn_007572ac(X86 *RECOMP_CTX c) {
    {   /* 007572ac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007572ad PUSH 0xb49848 */
        uint32_t v_ = 0xb49848u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007572b2 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x7572b7u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x7572b2u; recomp_jump(c, 0x7572b7u); return;
}
__attribute__((noinline)) void fn_007572b7(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 007572b7 MOV EBX,EAX */
    {   /* 007572b9 ADD ESP,0x8 */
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
    {   /* 007572bc TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7572beu; recomp_jump(c, 0x7573deu); return; }  /* 007572be JE 0x7573de */
    c->eip = 0x7572beu; recomp_jump(c, 0x7572c4u); return;
}
__attribute__((noinline)) void fn_007572c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007572c4 MOV EAX,dword ptr [ESI] */
    c->r[1] = (c->r[4] + 0x10u);  /* 007572c6 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 007572ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007572cb MOV ECX,ESI */
    {   /* 007572cd CALL dword ptr [EAX + 0xac] */
        uint32_t t_ = rd32((c->r[0] + 0xacu));
        c->r[4] -= 4; wr32(c->r[4], 0x7572d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7572cdu; recomp_jump(c, 0x7572d3u); return;
}
__attribute__((noinline)) void fn_007572d3(X86 *RECOMP_CTX c) {
    {   /* 007572d3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007572d4 PUSH 0xb48690 */
        uint32_t v_ = 0xb48690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007572d9 CALL 0x405030 */
        c->r[4] -= 4; wr32(c->r[4], 0x7572deu);
        recomp_call(c, 0x405030u);
    }
    c->eip = 0x7572d9u; recomp_jump(c, 0x7572deu); return;
}
__attribute__((noinline)) void fn_007572de(X86 *RECOMP_CTX c) {
    {   /* 007572de ADD ESP,0x8 */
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
    {   /* 007572e1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 007572e3 MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x7572e5u; recomp_jump(c, 0x75738cu); return; }  /* 007572e5 JE 0x75738c */
    c->eip = 0x7572e5u; recomp_jump(c, 0x7572ebu); return;
}
__attribute__((noinline)) void fn_007572eb(X86 *RECOMP_CTX c) {
    {   /* 007572eb CALL 0x5f7740 */
        c->r[4] -= 4; wr32(c->r[4], 0x7572f0u);
        recomp_call(c, 0x5f7740u);
    }
    c->eip = 0x7572ebu; recomp_jump(c, 0x7572f0u); return;
}
__attribute__((noinline)) void fn_007572f0(X86 *RECOMP_CTX c) {
    {   /* 007572f0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7572f2u; recomp_jump(c, 0x757301u); return; }  /* 007572f2 JE 0x757301 */
    c->eip = 0x7572f2u; recomp_jump(c, 0x7572f4u); return;
}
__attribute__((noinline)) void fn_007572f4(X86 *RECOMP_CTX c) {
    {   /* 007572f4 CMP dword ptr [EDI + 0x14],0x3f800000 */
        uint32_t ad_ = (c->r[7] + 0x14u);
        uint32_t a_ = rd32(ad_), b_ = 0x3f800000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7572fbu; recomp_jump(c, 0x757399u); return; }  /* 007572fb JNE 0x757399 */
    c->eip = 0x7572fbu; recomp_jump(c, 0x757301u); return;
}
__attribute__((noinline)) void fn_00757301(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 00757301 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 00757304 ADD EDX,0x14c */
        uint32_t a_ = c->r[2], b_ = 0x14cu;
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
    {   /* 0075730a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0075730b LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0075730f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757310 CALL 0x52e810 */
        c->r[4] -= 4; wr32(c->r[4], 0x757315u);
        recomp_call(c, 0x52e810u);
    }
    c->eip = 0x757310u; recomp_jump(c, 0x757315u); return;
}
__attribute__((noinline)) void fn_00757315(X86 *RECOMP_CTX c) {
    {   /* 00757315 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757316 PUSH 0xb49ddc */
        uint32_t v_ = 0xb49ddcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075731b CALL 0x405030 */
        c->r[4] -= 4; wr32(c->r[4], 0x757320u);
        recomp_call(c, 0x405030u);
    }
    c->eip = 0x75731bu; recomp_jump(c, 0x757320u); return;
}
__attribute__((noinline)) void fn_00757320(X86 *RECOMP_CTX c) {
    {   /* 00757320 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757323 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757325u; recomp_jump(c, 0x757399u); return; }  /* 00757325 JE 0x757399 */
    c->eip = 0x757325u; recomp_jump(c, 0x757327u); return;
}
__attribute__((noinline)) void fn_00757327(X86 *RECOMP_CTX c) {
    {   /* 00757327 MOVAPS XMM0,xmmword ptr [ESP + 0x10] */
        uint32_t s0_ = rd32((c->r[4] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0075732c MOVAPS xmmword ptr [ESP + 0x70],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x70u) + 0u, s0_);
        wr32((c->r[4] + 0x70u) + 4u, s1_);
        wr32((c->r[4] + 0x70u) + 8u, s2_);
        wr32((c->r[4] + 0x70u) + 12u, s3_);
    }
    {   /* 00757331 MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00757336 MOVAPS xmmword ptr [ESP + 0x80],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x80u) + 0u, s0_);
        wr32((c->r[4] + 0x80u) + 4u, s1_);
        wr32((c->r[4] + 0x80u) + 8u, s2_);
        wr32((c->r[4] + 0x80u) + 12u, s3_);
    }
    {   /* 0075733e MOVAPS XMM0,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[1] = (c->r[6] + 0x20u);  /* 00757343 LEA ECX,dword ptr [ESI + 0x20] */
    {   /* 00757346 MOVAPS xmmword ptr [ESP + 0x90],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x90u) + 0u, s0_);
        wr32((c->r[4] + 0x90u) + 4u, s1_);
        wr32((c->r[4] + 0x90u) + 8u, s2_);
        wr32((c->r[4] + 0x90u) + 12u, s3_);
    }
    {   /* 0075734e MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00757353 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xb4u);  /* 00757354 LEA ECX,dword ptr [ESP + 0xb4] */
    {   /* 0075735b MOVAPS xmmword ptr [ESP + 0xa4],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xa4u) + 0u, s0_);
        wr32((c->r[4] + 0xa4u) + 4u, s1_);
        wr32((c->r[4] + 0xa4u) + 8u, s2_);
        wr32((c->r[4] + 0xa4u) + 12u, s3_);
    }
    {   /* 00757363 CALL 0x7595c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757368u);
        recomp_call(c, 0x7595c0u);
    }
    c->eip = 0x757363u; recomp_jump(c, 0x757368u); return;
}
__attribute__((noinline)) void fn_00757368(X86 *RECOMP_CTX c) {
    {   /* 00757368 MOVAPS XMM0,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = (c->r[4] + 0xb0u);  /* 0075736c LEA EDX,dword ptr [ESP + 0xb0] */
    {   /* 00757373 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x74u);  /* 00757374 LEA EAX,dword ptr [ESP + 0x74] */
    {   /* 00757378 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00757379 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0075737d MOVAPS xmmword ptr [ESP + 0xe8],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0xe8u) + 0u, s0_);
        wr32((c->r[4] + 0xe8u) + 4u, s1_);
        wr32((c->r[4] + 0xe8u) + 8u, s2_);
        wr32((c->r[4] + 0xe8u) + 12u, s3_);
    }
    {   /* 00757385 CALL 0x759760 */
        c->r[4] -= 4; wr32(c->r[4], 0x75738au);
        recomp_call(c, 0x759760u);
    }
    c->eip = 0x757385u; recomp_jump(c, 0x75738au); return;
}
__attribute__((noinline)) void fn_0075738a(X86 *RECOMP_CTX c) {
    c->eip = 0x75738au; recomp_jump(c, 0x757399u); return;  /* 0075738a JMP 0x757399 */
}
__attribute__((noinline)) void fn_0075738c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0075738c MOV EDX,dword ptr [ESI] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0075738e LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00757392 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757393 CALL dword ptr [EDX + 0xac] */
        uint32_t t_ = rd32((c->r[2] + 0xacu));
        c->r[4] -= 4; wr32(c->r[4], 0x757399u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757393u; recomp_jump(c, 0x757399u); return;
}
__attribute__((noinline)) void fn_00757399(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00757399 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[1] = (c->r[4] + 0x50u);  /* 0075739c LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 007573a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 007573a1 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 007573a5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007573a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 007573a7 MOV ECX,EBX */
    {   /* 007573a9 CALL 0x75e5a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7573aeu);
        recomp_call(c, 0x75e5a0u);
    }
    c->eip = 0x7573a9u; recomp_jump(c, 0x7573aeu); return;
}
__attribute__((noinline)) void fn_007573ae(X86 *RECOMP_CTX c) {
    {   /* 007573ae TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7573b0u; recomp_jump(c, 0x7573deu); return; }  /* 007573b0 JE 0x7573de */
    c->eip = 0x7573b0u; recomp_jump(c, 0x7573b2u); return;
}
__attribute__((noinline)) void fn_007573b2(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 007573b2 MOV EBX,dword ptr [EBP + 0x10] */
    {   /* 007573b5 CMP dword ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7573b8u; recomp_jump(c, 0x7573c8u); return; }  /* 007573b8 JE 0x7573c8 */
    c->eip = 0x7573b8u; recomp_jump(c, 0x7573bau); return;
}
__attribute__((noinline)) void fn_007573ba(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0x2cu)));  /* 007573ba FLD float ptr [EBX + 0x2c] */
    {   /* 007573bd FCOMP float ptr [ESP + 0x6c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x6cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007573c1 FNSTSW AX */
    {   /* 007573c3 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7573c6u; recomp_jump(c, 0x7573e1u); return; }  /* 007573c6 JNE 0x7573e1 */
    c->eip = 0x7573c6u; recomp_jump(c, 0x7573c8u); return;
}
__attribute__((noinline)) void fn_007573c8(X86 *RECOMP_CTX c) {
    {   /* 007573c8 MOVAPS XMM0,xmmword ptr [ESP + 0x50] */
        uint32_t s0_ = rd32((c->r[4] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x50u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    wr32(c->r[3], (uint32_t)(c->r[6]));  /* 007573cd MOV dword ptr [EBX],ESI */
    {   /* 007573cf MOVAPS xmmword ptr [EBX + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[3] + 0x10u) + 0u, s0_);
        wr32((c->r[3] + 0x10u) + 4u, s1_);
        wr32((c->r[3] + 0x10u) + 8u, s2_);
        wr32((c->r[3] + 0x10u) + 12u, s3_);
    }
    {   /* 007573d3 MOVAPS XMM0,xmmword ptr [ESP + 0x60] */
        uint32_t s0_ = rd32((c->r[4] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x60u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007573d8 MOVAPS xmmword ptr [EBX + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[3] + 0x20u) + 0u, s0_);
        wr32((c->r[3] + 0x20u) + 4u, s1_);
        wr32((c->r[3] + 0x20u) + 8u, s2_);
        wr32((c->r[3] + 0x20u) + 12u, s3_);
    }
    c->eip = 0x7573dcu; recomp_jump(c, 0x7573e1u); return;  /* 007573dc JMP 0x7573e1 */
}
__attribute__((noinline)) void fn_007573de(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 007573de MOV EBX,dword ptr [EBP + 0x10] */
    c->eip = 0x7573deu; recomp_jump(c, 0x7573e1u); return;
}
__attribute__((noinline)) void fn_007573e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 007573e1 MOV ECX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 007573e4 MOV EDX,dword ptr [ECX] */
    {   /* 007573e6 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7573e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7573e6u; recomp_jump(c, 0x7573e9u); return;
}
__attribute__((noinline)) void fn_007573e9(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 007573e9 MOV EDI,EAX */
    {   /* 007573eb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7573edu; recomp_jump(c, 0x757435u); return; }  /* 007573ed JE 0x757435 */
    c->eip = 0x7573edu; recomp_jump(c, 0x7573efu); return;
}
__attribute__((noinline)) void fn_007573ef(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 007573ef MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 007573f6 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007573f8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7573fau; recomp_jump(c, 0x757435u); return; }  /* 007573fa JBE 0x757435 */
    c->eip = 0x7573fau; recomp_jump(c, 0x7573fcu); return;
}
__attribute__((noinline)) void fn_007573fc(X86 *RECOMP_CTX c) {
    {   /* 007573fc CMP EAX,ESI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x7573feu; recomp_jump(c, 0x757404u); return; }  /* 007573fe JA 0x757404 */
    c->eip = 0x7573feu; recomp_jump(c, 0x757400u); return;
}
__attribute__((noinline)) void fn_00757400(X86 *RECOMP_CTX c) {
    {   /* 00757400 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757402u; recomp_jump(c, 0x75740du); return;  /* 00757402 JMP 0x75740d */
}
__attribute__((noinline)) void fn_00757404(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x204u));  /* 00757404 MOV EAX,dword ptr [EDI + 0x204] */
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u));  /* 0075740a MOV EAX,dword ptr [EAX + ESI*0x4] */
    c->eip = 0x75740au; recomp_jump(c, 0x75740du); return;
}
__attribute__((noinline)) void fn_0075740d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 0075740d MOV ECX,dword ptr [EBP + 0x14] */
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 00757410 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 00757413 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757414 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757415 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757416 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757417 CALL 0x757210 */
        c->r[4] -= 4; wr32(c->r[4], 0x75741cu);
        recomp_call(c, 0x757210u);
    }
    c->eip = 0x757417u; recomp_jump(c, 0x75741cu); return;
}
__attribute__((noinline)) void fn_0075741c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x1fu))) & 0xffu);  /* 0075741c MOV CL,byte ptr [ESP + 0x1f] */
    {   /* 00757420 OR CL,AL */
        uint32_t r_ = ((uint8_t)c->r[1] | (uint8_t)c->r[0]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 00757422 MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 00757429 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075742c INC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075742d CMP EAX,ESI */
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
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 0075742f MOV byte ptr [ESP + 0xf],CL */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x757433u; recomp_jump(c, 0x757404u); return; }  /* 00757433 JA 0x757404 */
    c->eip = 0x757433u; recomp_jump(c, 0x757435u); return;
}
__attribute__((noinline)) void fn_00757435(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 00757435 MOV AL,byte ptr [ESP + 0xf] */
    c->eip = 0x757435u; recomp_jump(c, 0x757439u); return;
}
__attribute__((noinline)) void fn_00757439(X86 *RECOMP_CTX c) {
    {   /* 00757439 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075743a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075743b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0075743c MOV ESP,EBP */
    {   /* 0075743e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0075743f RET */
}
__attribute__((noinline)) void fn_00757460(X86 *RECOMP_CTX c) {
    {   /* 00757460 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757461 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00757462 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00757466 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757467 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757469 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75746bu; recomp_jump(c, 0x7574d8u); return; }  /* 0075746b JE 0x7574d8 */
    c->eip = 0x75746bu; recomp_jump(c, 0x75746du); return;
}
__attribute__((noinline)) void fn_0075746d(X86 *RECOMP_CTX c) {
    {   /* 0075746d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075746e CALL 0x4786b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757473u);
        recomp_call(c, 0x4786b0u);
    }
    c->eip = 0x75746eu; recomp_jump(c, 0x757473u); return;
}
__attribute__((noinline)) void fn_00757473(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 00757473 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 00757477 ADD ESP,0x4 */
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
    {   /* 0075747a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75747cu; recomp_jump(c, 0x7574a2u); return; }  /* 0075747c JE 0x7574a2 */
    c->eip = 0x75747cu; recomp_jump(c, 0x75747eu); return;
}
__attribute__((noinline)) void fn_0075747e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 0075747e MOV EAX,dword ptr [EAX + 0x10] */
    {   /* 00757481 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757483u; recomp_jump(c, 0x7574a2u); return; }  /* 00757483 JE 0x7574a2 */
    c->eip = 0x757483u; recomp_jump(c, 0x757485u); return;
}
__attribute__((noinline)) void fn_00757485(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 00757485 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 00757488 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75748au; recomp_jump(c, 0x757496u); return; }  /* 0075748a JE 0x757496 */
    c->eip = 0x75748au; recomp_jump(c, 0x75748cu); return;
}
__attribute__((noinline)) void fn_0075748c(X86 *RECOMP_CTX c) {
    {   /* 0075748c ADD ECX,0x14 */
        uint32_t a_ = c->r[1], b_ = 0x14u;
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
    if (c->eflags_zf) { c->eip = 0x75748fu; recomp_jump(c, 0x757496u); return; }  /* 0075748f JE 0x757496 */
    c->eip = 0x75748fu; recomp_jump(c, 0x757491u); return;
}
__attribute__((noinline)) void fn_00757491(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x1cu));  /* 00757491 MOV ECX,dword ptr [ECX + 0x1c] */
    c->eip = 0x757494u; recomp_jump(c, 0x757498u); return;  /* 00757494 JMP 0x757498 */
}
__attribute__((noinline)) void fn_00757496(X86 *RECOMP_CTX c) {
    {   /* 00757496 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757496u; recomp_jump(c, 0x757498u); return;
}
__attribute__((noinline)) void fn_00757498(X86 *RECOMP_CTX c) {
    c->r[1] = shr32_f(c, c->r[1], 0x8u);  /* 00757498 SHR ECX,0x8 */
    {   /* 0075749b AND ECX,0x1f */
        uint32_t r_ = (c->r[1] & 0x1fu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075749e CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7574a0u; recomp_jump(c, 0x7574dau); return; }  /* 007574a0 JE 0x7574da */
    c->eip = 0x7574a0u; recomp_jump(c, 0x7574a2u); return;
}
__attribute__((noinline)) void fn_007574a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007574a2 MOV EAX,dword ptr [ESI] */
    {   /* 007574a4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007574a5 MOV ECX,ESI */
    {   /* 007574a7 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7574aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7574a7u; recomp_jump(c, 0x7574aau); return;
}
__attribute__((noinline)) void fn_007574aa(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 007574aa MOV EBX,EAX */
    {   /* 007574ac TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7574aeu; recomp_jump(c, 0x7574d7u); return; }  /* 007574ae JE 0x7574d7 */
    c->eip = 0x7574aeu; recomp_jump(c, 0x7574b0u); return;
}
__attribute__((noinline)) void fn_007574b0(X86 *RECOMP_CTX c) {
    {   /* 007574b0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7574b0u; recomp_jump(c, 0x7574b2u); return;
}
__attribute__((noinline)) void fn_007574b2(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x20au)));  /* 007574b2 MOVZX EAX,word ptr [EBX + 0x20a] */
    {   /* 007574b9 CMP EAX,ESI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7574bbu; recomp_jump(c, 0x7574d7u); return; }  /* 007574bb JBE 0x7574d7 */
    c->eip = 0x7574bbu; recomp_jump(c, 0x7574bdu); return;
}
__attribute__((noinline)) void fn_007574bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x204u));  /* 007574bd MOV ECX,dword ptr [EBX + 0x204] */
    c->r[0] = rd32((c->r[1] + c->r[6] * 4u));  /* 007574c3 MOV EAX,dword ptr [ECX + ESI*0x4] */
    {   /* 007574c6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007574c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007574c8 CALL 0x757460 */
        c->r[4] -= 4; wr32(c->r[4], 0x7574cdu);
        recomp_call(c, 0x757460u);
    }
    c->eip = 0x7574c8u; recomp_jump(c, 0x7574cdu); return;
}
__attribute__((noinline)) void fn_007574cd(X86 *RECOMP_CTX c) {
    {   /* 007574cd ADD ESP,0x8 */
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
    c->r[7] = c->r[0];  /* 007574d0 MOV EDI,EAX */
    {   /* 007574d2 INC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007574d3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7574d5u; recomp_jump(c, 0x7574b2u); return; }  /* 007574d5 JE 0x7574b2 */
    c->eip = 0x7574d5u; recomp_jump(c, 0x7574d7u); return;
}
__attribute__((noinline)) void fn_007574d7(X86 *RECOMP_CTX c) {
    {   /* 007574d7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x7574d7u; recomp_jump(c, 0x7574d8u); return;
}
__attribute__((noinline)) void fn_007574d8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 007574d8 MOV EAX,EDI */
    c->eip = 0x7574d8u; recomp_jump(c, 0x7574dau); return;
}
__attribute__((noinline)) void fn_007574da(X86 *RECOMP_CTX c) {
    {   /* 007574da POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007574db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007574dc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007574dd RET */
}
__attribute__((noinline)) void fn_007574e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 007574e0 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 007574e4 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 007574e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7574e9u; recomp_jump(c, 0x7574edu); return; }  /* 007574e9 JNE 0x7574ed */
    c->eip = 0x7574e9u; recomp_jump(c, 0x7574ebu); return;
}
__attribute__((noinline)) void fn_007574eb(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 007574eb MOV EAX,ECX */
    c->eip = 0x7574ebu; recomp_jump(c, 0x7574edu); return;
}
__attribute__((noinline)) void fn_007574ed(X86 *RECOMP_CTX c) {
    {   /* 007574ed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007574ee XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007574f0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7574f2u; recomp_jump(c, 0x75752eu); return; }  /* 007574f2 JE 0x75752e */
    c->eip = 0x7574f2u; recomp_jump(c, 0x7574f4u); return;
}
__attribute__((noinline)) void fn_007574f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 007574f4 MOV EAX,dword ptr [EAX] */
    {   /* 007574f6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7574f8u; recomp_jump(c, 0x7574ffu); return; }  /* 007574f8 JE 0x7574ff */
    c->eip = 0x7574f8u; recomp_jump(c, 0x7574fau); return;
}
__attribute__((noinline)) void fn_007574fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 007574fa MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x7574fdu; recomp_jump(c, 0x757501u); return;  /* 007574fd JMP 0x757501 */
}
__attribute__((noinline)) void fn_007574ff(X86 *RECOMP_CTX c) {
    {   /* 007574ff XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7574ffu; recomp_jump(c, 0x757501u); return;
}
__attribute__((noinline)) void fn_00757501(X86 *RECOMP_CTX c) {
    {   /* 00757501 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757502 PUSH 0xb4980c */
        uint32_t v_ = 0xb4980cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757507 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x75750cu);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x757507u; recomp_jump(c, 0x75750cu); return;
}
__attribute__((noinline)) void fn_0075750c(X86 *RECOMP_CTX c) {
    {   /* 0075750c ADD ESP,0x8 */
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
    {   /* 0075750f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757511u; recomp_jump(c, 0x75752eu); return; }  /* 00757511 JE 0x75752e */
    c->eip = 0x757511u; recomp_jump(c, 0x757513u); return;
}
__attribute__((noinline)) void fn_00757513(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00757513 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00757516 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757518u; recomp_jump(c, 0x75751fu); return; }  /* 00757518 JE 0x75751f */
    c->eip = 0x757518u; recomp_jump(c, 0x75751au); return;
}
__attribute__((noinline)) void fn_0075751a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0075751a MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x75751du; recomp_jump(c, 0x757521u); return;  /* 0075751d JMP 0x757521 */
}
__attribute__((noinline)) void fn_0075751f(X86 *RECOMP_CTX c) {
    {   /* 0075751f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x75751fu; recomp_jump(c, 0x757521u); return;
}
__attribute__((noinline)) void fn_00757521(X86 *RECOMP_CTX c) {
    {   /* 00757521 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757523u; recomp_jump(c, 0x75752au); return; }  /* 00757523 JE 0x75752a */
    c->eip = 0x757523u; recomp_jump(c, 0x757525u); return;
}
__attribute__((noinline)) void fn_00757525(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00757525 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00757528 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757529 RET */
}
__attribute__((noinline)) void fn_0075752a(X86 *RECOMP_CTX c) {
    {   /* 0075752a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075752c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0075752d RET */
}
__attribute__((noinline)) void fn_0075752e(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0075752e MOV EAX,ESI */
    {   /* 00757530 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757531 RET */
}
__attribute__((noinline)) void fn_00757540(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00757540 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 00757544 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 00757547 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x757549u; recomp_jump(c, 0x75754du); return; }  /* 00757549 JNE 0x75754d */
    c->eip = 0x757549u; recomp_jump(c, 0x75754bu); return;
}
__attribute__((noinline)) void fn_0075754b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0075754b MOV EAX,ECX */
    c->eip = 0x75754bu; recomp_jump(c, 0x75754du); return;
}
__attribute__((noinline)) void fn_0075754d(X86 *RECOMP_CTX c) {
    {   /* 0075754d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075754e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757550 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757552u; recomp_jump(c, 0x757583u); return; }  /* 00757552 JE 0x757583 */
    c->eip = 0x757552u; recomp_jump(c, 0x757554u); return;
}
__attribute__((noinline)) void fn_00757554(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 00757554 MOV EAX,dword ptr [EAX] */
    {   /* 00757556 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757558u; recomp_jump(c, 0x75755fu); return; }  /* 00757558 JE 0x75755f */
    c->eip = 0x757558u; recomp_jump(c, 0x75755au); return;
}
__attribute__((noinline)) void fn_0075755a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0075755a MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x75755du; recomp_jump(c, 0x757561u); return;  /* 0075755d JMP 0x757561 */
}
__attribute__((noinline)) void fn_0075755f(X86 *RECOMP_CTX c) {
    {   /* 0075755f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x75755fu; recomp_jump(c, 0x757561u); return;
}
__attribute__((noinline)) void fn_00757561(X86 *RECOMP_CTX c) {
    {   /* 00757561 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757562 PUSH 0xb4980c */
        uint32_t v_ = 0xb4980cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757567 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x75756cu);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x757567u; recomp_jump(c, 0x75756cu); return;
}
__attribute__((noinline)) void fn_0075756c(X86 *RECOMP_CTX c) {
    {   /* 0075756c ADD ESP,0x8 */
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
    {   /* 0075756f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757571u; recomp_jump(c, 0x757583u); return; }  /* 00757571 JE 0x757583 */
    c->eip = 0x757571u; recomp_jump(c, 0x757573u); return;
}
__attribute__((noinline)) void fn_00757573(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00757573 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00757576 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757578u; recomp_jump(c, 0x75757fu); return; }  /* 00757578 JE 0x75757f */
    c->eip = 0x757578u; recomp_jump(c, 0x75757au); return;
}
__attribute__((noinline)) void fn_0075757a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0075757a MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0075757d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0075757e RET */
}
__attribute__((noinline)) void fn_0075757f(X86 *RECOMP_CTX c) {
    {   /* 0075757f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757581 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757582 RET */
}
__attribute__((noinline)) void fn_00757583(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00757583 MOV EAX,ESI */
    {   /* 00757585 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757586 RET */
}
__attribute__((noinline)) void fn_00757590(X86 *RECOMP_CTX c) {
    {   /* 00757590 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757591 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00757592 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00757596 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757597 CALL 0x7574e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75759cu);
        recomp_call(c, 0x7574e0u);
    }
    c->eip = 0x757597u; recomp_jump(c, 0x75759cu); return;
}
__attribute__((noinline)) void fn_0075759c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0075759c MOV ESI,EAX */
    {   /* 0075759e ADD ESP,0x4 */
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
    {   /* 007575a1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007575a3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7575a5u; recomp_jump(c, 0x7575cdu); return; }  /* 007575a5 JE 0x7575cd */
    c->eip = 0x7575a5u; recomp_jump(c, 0x7575a7u); return;
}
__attribute__((noinline)) void fn_007575a7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 007575a7 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[0] = rd32(c->r[6]);  /* 007575aa MOV EAX,dword ptr [ESI] */
    {   /* 007575ac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007575ad MOV ECX,ESI */
    {   /* 007575af CALL dword ptr [EAX + 0x9c] */
        uint32_t t_ = rd32((c->r[0] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7575b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7575afu; recomp_jump(c, 0x7575b5u); return;
}
__attribute__((noinline)) void fn_007575b5(X86 *RECOMP_CTX c) {
    {   /* 007575b5 CMP EAX,0x1e */
        uint32_t a_ = c->r[0], b_ = 0x1eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7575b8u; recomp_jump(c, 0x7575c8u); return; }  /* 007575b8 JGE 0x7575c8 */
    c->eip = 0x7575b8u; recomp_jump(c, 0x7575bau); return;
}
__attribute__((noinline)) void fn_007575ba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007575ba MOV EDX,dword ptr [ESI] */
    {   /* 007575bc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007575bd MOV ECX,ESI */
    {   /* 007575bf CALL dword ptr [EDX + 0x9c] */
        uint32_t t_ = rd32((c->r[2] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7575c5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7575bfu; recomp_jump(c, 0x7575c5u); return;
}
__attribute__((noinline)) void fn_007575c5(X86 *RECOMP_CTX c) {
    {   /* 007575c5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007575c6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007575c7 RET */
}
__attribute__((noinline)) void fn_007575c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1eu;  /* 007575c8 MOV EAX,0x1e */
    c->eip = 0x7575c8u; recomp_jump(c, 0x7575cdu); return;
}
__attribute__((noinline)) void fn_007575cd(X86 *RECOMP_CTX c) {
    {   /* 007575cd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007575ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007575cf RET */
}
__attribute__((noinline)) void fn_007575d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 007575d0 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x18u))) & 0xffu);  /* 007575d4 MOV DL,byte ptr [EAX + 0x18] */
    {   /* 007575d7 SUB ESP,0x8 */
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
    {   /* 007575da PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007575db XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007575dd CMP DL,0x1 */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7575e0u; recomp_jump(c, 0x75760fu); return; }  /* 007575e0 JNE 0x75760f */
    c->eip = 0x7575e0u; recomp_jump(c, 0x7575e2u); return;
}
__attribute__((noinline)) void fn_007575e2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 007575e2 MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 007575e5 ADD ECX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x7575e7u; recomp_jump(c, 0x75760fu); return; }  /* 007575e7 JE 0x75760f */
    c->eip = 0x7575e7u; recomp_jump(c, 0x7575e9u); return;
}
__attribute__((noinline)) void fn_007575e9(X86 *RECOMP_CTX c) {
    {   /* 007575e9 PUSH 0xb48880 */
        uint32_t v_ = 0xb48880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 007575ee LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 007575f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007575f3 CALL 0x4785f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7575f8u);
        recomp_call(c, 0x4785f0u);
    }
    c->eip = 0x7575f3u; recomp_jump(c, 0x7575f8u); return;
}
__attribute__((noinline)) void fn_007575f8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 007575f8 MOV EAX,dword ptr [EAX] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 007575fa CDQ */
    {   /* 007575fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 007575fd MOV dword ptr [ESP + 0x8],EDX */
    if (c->eflags_zf) { c->eip = 0x757601u; recomp_jump(c, 0x757661u); return; }  /* 00757601 JE 0x757661 */
    c->eip = 0x757601u; recomp_jump(c, 0x757603u); return;
}
__attribute__((noinline)) void fn_00757603(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00757603 MOV ECX,EAX */
    {   /* 00757605 CALL 0x7ff190 */
        c->r[4] -= 4; wr32(c->r[4], 0x75760au);
        recomp_call(c, 0x7ff190u);
    }
    c->eip = 0x757605u; recomp_jump(c, 0x75760au); return;
}
__attribute__((noinline)) void fn_0075760a(X86 *RECOMP_CTX c) {
    {   /* 0075760a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075760b ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0075760e RET */
}
__attribute__((noinline)) void fn_0075760f(X86 *RECOMP_CTX c) {
    {   /* 0075760f CMP DL,0x2 */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x757612u; recomp_jump(c, 0x757661u); return; }  /* 00757612 JNE 0x757661 */
    c->eip = 0x757612u; recomp_jump(c, 0x757614u); return;
}
__attribute__((noinline)) void fn_00757614(X86 *RECOMP_CTX c) {
    {   /* 00757614 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x10u));  /* 00757615 MOV ESI,dword ptr [EAX + 0x10] */
    {   /* 00757618 ADD ESI,EAX */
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
    if (c->eflags_zf) { c->eip = 0x75761au; recomp_jump(c, 0x757659u); return; }  /* 0075761a JE 0x757659 */
    c->eip = 0x75761au; recomp_jump(c, 0x75761cu); return;
}
__attribute__((noinline)) void fn_0075761c(X86 *RECOMP_CTX c) {
    {   /* 0075761c PUSH 0xb48880 */
        uint32_t v_ = 0xb48880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 00757621 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 00757625 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757626 MOV ECX,ESI */
    {   /* 00757628 CALL 0x4785f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75762du);
        recomp_call(c, 0x4785f0u);
    }
    c->eip = 0x757628u; recomp_jump(c, 0x75762du); return;
}
__attribute__((noinline)) void fn_0075762d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0075762d MOV EAX,dword ptr [EAX] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0075762f CDQ */
    {   /* 00757630 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 00757632 MOV dword ptr [ESP + 0xc],EDX */
    if (c->eflags_zf) { c->eip = 0x757636u; recomp_jump(c, 0x757645u); return; }  /* 00757636 JE 0x757645 */
    c->eip = 0x757636u; recomp_jump(c, 0x757638u); return;
}
__attribute__((noinline)) void fn_00757638(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00757638 MOV ECX,EAX */
    {   /* 0075763a CALL 0x7ff190 */
        c->r[4] -= 4; wr32(c->r[4], 0x75763fu);
        recomp_call(c, 0x7ff190u);
    }
    c->eip = 0x75763au; recomp_jump(c, 0x75763fu); return;
}
__attribute__((noinline)) void fn_0075763f(X86 *RECOMP_CTX c) {
    {   /* 0075763f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00757640 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757641 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757644 RET */
}
__attribute__((noinline)) void fn_00757645(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00757645 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 00757648 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75764au; recomp_jump(c, 0x757659u); return; }  /* 0075764a JE 0x757659 */
    c->eip = 0x75764au; recomp_jump(c, 0x75764cu); return;
}
__attribute__((noinline)) void fn_0075764c(X86 *RECOMP_CTX c) {
    {   /* 0075764c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075764e CALL 0x72e0e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757653u);
        recomp_call(c, 0x72e0e0u);
    }
    c->eip = 0x75764eu; recomp_jump(c, 0x757653u); return;
}
__attribute__((noinline)) void fn_00757653(X86 *RECOMP_CTX c) {
    {   /* 00757653 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00757654 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757655 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757658 RET */
}
__attribute__((noinline)) void fn_00757659(X86 *RECOMP_CTX c) {
    {   /* 00757659 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[7];  /* 0075765a MOV EAX,EDI */
    {   /* 0075765c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075765d ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757660 RET */
}
__attribute__((noinline)) void fn_00757661(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 00757661 MOV EAX,EDI */
    {   /* 00757663 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757664 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757667 RET */
}
__attribute__((noinline)) void fn_00757670(X86 *RECOMP_CTX c) {
    {   /* 00757670 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00757671 MOV EBP,ESP */
    {   /* 00757673 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757676 SUB ESP,0x30 */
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
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 00757679 MOV EAX,dword ptr [EBP + 0x10] */
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0075767c MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 0075767f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00757680 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = (c->r[4] + 0x4u);  /* 00757683 LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 00757687 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757688 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757689 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0075768a MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 00757692 CALL 0x757210 */
        c->r[4] -= 4; wr32(c->r[4], 0x757697u);
        recomp_call(c, 0x757210u);
    }
    c->eip = 0x757692u; recomp_jump(c, 0x757697u); return;
}
__attribute__((noinline)) void fn_00757697(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00757697 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0075769b ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[5];  /* 0075769e MOV ESP,EBP */
    {   /* 007576a0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007576a1 RET */
}
__attribute__((noinline)) void fn_007576b0(X86 *RECOMP_CTX c) {
    {   /* 007576b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007576b1 MOV EBP,ESP */
    {   /* 007576b3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007576b6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007576b8 PUSH 0x98a077 */
        uint32_t v_ = 0x98a077u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007576bd MOV EAX,dword ptr FS:[0x0] */
    {   /* 007576c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007576c4 MOV dword ptr FS:[0x0],ESP */
    {   /* 007576cb SUB ESP,0x11c */
        uint32_t a_ = c->r[4], b_ = 0x11cu;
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
    fpush(c, (double)rdf32((c->r[5] + 0xcu)));  /* 007576d1 FLD float ptr [EBP + 0xc] */
    {   /* 007576d4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 007576d5 FADD ST0,ST0 */
    {   /* 007576d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[5] + 0x8u)));  /* 007576d8 FLD float ptr [EBP + 0x8] */
    {   /* 007576db XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 007576dd MOV dword ptr [ESP + 0x10],EDI */
    {   /* 007576e1 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 007576e3 MOV dword ptr [ESP + 0x2c],EDI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 007576e7 MOV dword ptr [ESP + 0x3c],EDI */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007576eb FNSTSW AX */
    {   /* 007576ed TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7576f0u; recomp_jump(c, 0x7576fdu); return; }  /* 007576f0 JP 0x7576fd */
    c->eip = 0x7576f0u; recomp_jump(c, 0x7576f2u); return;
}
__attribute__((noinline)) void fn_007576f2(X86 *RECOMP_CTX c) {
    {   /* 007576f2 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007576f8 FSTP float ptr [EBP + 0x8] */
        wrf32((c->r[5] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x7576fbu; recomp_jump(c, 0x7576ffu); return;  /* 007576fb JMP 0x7576ff */
}
__attribute__((noinline)) void fn_007576fd(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007576fd FSTP ST0 */
    c->eip = 0x7576fdu; recomp_jump(c, 0x7576ffu); return;
}
__attribute__((noinline)) void fn_007576ff(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0xcu)));  /* 007576ff FLD float ptr [EBP + 0xc] */
    {   /* 00757702 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757704 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0075770a MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 00757712 MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 0075771a MOV dword ptr [ESP + 0x34],0x0 */
    wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));  /* 00757722 FST float ptr [ESP + 0x18] */
    fpush(c, (double)rdf32((c->r[5] + 0x8u)));  /* 00757726 FLD float ptr [EBP + 0x8] */
    {   /* 00757729 FSUB float ptr [EBP + 0xc] */
        double v_ = (double)rdf32((c->r[5] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 0075772c MOV dword ptr [ESP + 0x38],0x0 */
    {   /* 00757734 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0075773a FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075773e FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00757742 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757747u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x757742u; recomp_jump(c, 0x757747u); return;
}
__attribute__((noinline)) void fn_00757747(X86 *RECOMP_CTX c) {
    {   /* 00757747 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0075774a MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0075774e CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x12cu), (uint32_t)(c->r[7]));  /* 00757750 MOV dword ptr [ESP + 0x12c],EDI */
    if (c->eflags_zf) { c->eip = 0x757757u; recomp_jump(c, 0x757769u); return; }  /* 00757757 JE 0x757769 */
    c->eip = 0x757757u; recomp_jump(c, 0x757759u); return;
}
__attribute__((noinline)) void fn_00757759(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00757759 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0075775d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0075775e MOV ECX,EAX */
    {   /* 00757760 CALL 0x557c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x757765u);
        recomp_call(c, 0x557c00u);
    }
    c->eip = 0x757760u; recomp_jump(c, 0x757765u); return;
}
__attribute__((noinline)) void fn_00757765(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00757765 MOV ESI,EAX */
    c->eip = 0x757767u; recomp_jump(c, 0x75776bu); return;  /* 00757767 JMP 0x75776b */
}
__attribute__((noinline)) void fn_00757769(X86 *RECOMP_CTX c) {
    {   /* 00757769 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757769u; recomp_jump(c, 0x75776bu); return;
}
__attribute__((noinline)) void fn_0075776b(X86 *RECOMP_CTX c) {
    {   /* 0075776b CMP ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x12cu), (uint32_t)(0xffffffffu));  /* 0075776d MOV dword ptr [ESP + 0x12c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x757778u; recomp_jump(c, 0x757859u); return; }  /* 00757778 JE 0x757859 */
    c->eip = 0x757778u; recomp_jump(c, 0x75777eu); return;
}
__attribute__((noinline)) void fn_0075777e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x40u);  /* 0075777e LEA ECX,dword ptr [ESP + 0x40] */
    wr32((c->r[6] + 0x10u), (uint32_t)(0x9u));  /* 00757782 MOV dword ptr [ESI + 0x10],0x9 */
    {   /* 00757789 CALL 0x7377a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75778eu);
        recomp_call(c, 0x7377a0u);
    }
    c->eip = 0x757789u; recomp_jump(c, 0x75778eu); return;
}
__attribute__((noinline)) void fn_0075778e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0075778e MOV ESI,dword ptr [ESI + 0x8] */
    c->r[0] = 0x40009u;  /* 00757791 MOV EAX,0x40009 */
    {   /* 00757796 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x130u), (uint32_t)(0x1u));  /* 00757798 MOV dword ptr [ESP + 0x130],0x1 */
    wr32((c->r[4] + 0xf4u), (uint32_t)(0x0u));  /* 007577a3 MOV dword ptr [ESP + 0xf4],0x0 */
    wr32((c->r[4] + 0x100u), (uint32_t)(0x3f19999au));  /* 007577ae MOV dword ptr [ESP + 0x100],0x3f19999a */
    wr8((c->r[4] + 0x114u), (uint8_t)(0x7u));  /* 007577b9 MOV byte ptr [ESP + 0x114],0x7 */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 007577c1 MOV dword ptr [ESP + 0x44],EAX */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[0]));  /* 007577c5 MOV dword ptr [ESP + 0x64],EAX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[6]));  /* 007577c9 MOV dword ptr [ESP + 0x48],ESI */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[6]));  /* 007577cd MOV dword ptr [ESP + 0x68],ESI */
    {   /* 007577d1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7577d6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7577d1u; recomp_jump(c, 0x7577d6u); return;
}
__attribute__((noinline)) void fn_007577d6(X86 *RECOMP_CTX c) {
    {   /* 007577d6 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007577d9 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 007577dd CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x12cu), (uint8_t)(0x2u));  /* 007577df MOV byte ptr [ESP + 0x12c],0x2 */
    if (c->eflags_zf) { c->eip = 0x7577e7u; recomp_jump(c, 0x7577f9u); return; }  /* 007577e7 JE 0x7577f9 */
    c->eip = 0x7577e7u; recomp_jump(c, 0x7577e9u); return;
}
__attribute__((noinline)) void fn_007577e9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x40u);  /* 007577e9 LEA EDX,dword ptr [ESP + 0x40] */
    {   /* 007577ed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 007577ee MOV ECX,EAX */
    {   /* 007577f0 CALL 0x528280 */
        c->r[4] -= 4; wr32(c->r[4], 0x7577f5u);
        recomp_call(c, 0x528280u);
    }
    c->eip = 0x7577f0u; recomp_jump(c, 0x7577f5u); return;
}
__attribute__((noinline)) void fn_007577f5(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007577f5 MOV ESI,EAX */
    c->eip = 0x7577f7u; recomp_jump(c, 0x7577fbu); return;  /* 007577f7 JMP 0x7577fb */
}
__attribute__((noinline)) void fn_007577f9(X86 *RECOMP_CTX c) {
    {   /* 007577f9 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7577f9u; recomp_jump(c, 0x7577fbu); return;
}
__attribute__((noinline)) void fn_007577fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 007577fb MOV EAX,dword ptr [ESP + 0x54] */
    {   /* 007577ff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x12cu), (uint32_t)(0xffffffffu));  /* 00757801 MOV dword ptr [ESP + 0x12c],0xffffffff */
    if (c->eflags_sf) { c->eip = 0x75780cu; recomp_jump(c, 0x757843u); return; }  /* 0075780c JS 0x757843 */
    c->eip = 0x75780cu; recomp_jump(c, 0x75780eu); return;
}
__attribute__((noinline)) void fn_0075780e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0075780e MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 00757814 MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0075781b MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0075781e MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 00757824 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x757826u; recomp_jump(c, 0x75782eu); return; }  /* 00757826 JNE 0x75782e */
    c->eip = 0x757826u; recomp_jump(c, 0x757828u); return;
}
__attribute__((noinline)) void fn_00757828(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 00757828 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x757828u; recomp_jump(c, 0x75782eu); return;
}
__attribute__((noinline)) void fn_0075782e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 0075782e MOV EDX,dword ptr [ESP + 0x4c] */
    {   /* 00757832 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757837 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 00757839 SHL EAX,0x3 */
    {   /* 0075783c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075783d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075783e CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x757843u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x75783eu; recomp_jump(c, 0x757843u); return;
}
__attribute__((noinline)) void fn_00757843(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00757843 MOV EAX,ESI */
    c->r[1] = rd32((c->r[4] + 0x124u));  /* 00757845 MOV ECX,dword ptr [ESP + 0x124] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0075784c MOV dword ptr FS:[0x0],ECX */
    {   /* 00757853 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757854 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 00757855 MOV ESP,EBP */
    {   /* 00757857 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757858 RET */
}
__attribute__((noinline)) void fn_00757859(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x124u));  /* 00757859 MOV ECX,dword ptr [ESP + 0x124] */
    c->r[0] = c->r[7];  /* 00757860 MOV EAX,EDI */
    {   /* 00757862 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00757863 MOV dword ptr FS:[0x0],ECX */
    {   /* 0075786a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 0075786b MOV ESP,EBP */
    {   /* 0075786d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0075786e RET */
}
__attribute__((noinline)) void fn_00757870(X86 *RECOMP_CTX c) {
    {   /* 00757870 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757872 PUSH 0x98a098 */
        uint32_t v_ = 0x98a098u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00757877 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0075787d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0075787e MOV dword ptr FS:[0x0],ESP */
    {   /* 00757885 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757886 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00757887 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00757889 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa11ef4u));  /* 0075788d MOV dword ptr [ESI],0xa11ef4 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00757893 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0075789b CALL 0x72ab60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7578a0u);
        recomp_call(c, 0x72ab60u);
    }
    c->eip = 0x75789bu; recomp_jump(c, 0x7578a0u); return;
}
__attribute__((noinline)) void fn_007578a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb497fcu);  /* 007578a0 MOV EAX,dword ptr [0xb497fc] */
    {   /* 007578a5 DEC EAX */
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
    c->r[1] = c->r[6];  /* 007578a6 MOV ECX,ESI */
    wr32(0xb497fcu, (uint32_t)(c->r[0]));  /* 007578a8 MOV dword ptr [0xb497fc],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 007578ad MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 007578b5 CALL 0x72dd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x7578bau);
        recomp_call(c, 0x72dd30u);
    }
    c->eip = 0x7578b5u; recomp_jump(c, 0x7578bau); return;
}
__attribute__((noinline)) void fn_007578ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 007578ba MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 007578be POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007578bf MOV dword ptr FS:[0x0],ECX */
    {   /* 007578c6 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007578c9 RET */
}
__attribute__((noinline)) void fn_007578d0(X86 *RECOMP_CTX c) {
    c->eip = 0x7578d0u; recomp_jump(c, 0x72e320u); return;  /* 007578d0 JMP 0x72e320 */
}
__attribute__((noinline)) void fn_007578e0(X86 *RECOMP_CTX c) {
    {   /* 007578e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007578e1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007578e2 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 007578e4 MOV EAX,dword ptr [ESI] */
    {   /* 007578e6 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007578e8 CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x7578ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7578e8u; recomp_jump(c, 0x7578ebu); return;
}
__attribute__((noinline)) void fn_007578eb(X86 *RECOMP_CTX c) {
    {   /* 007578eb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7578edu; recomp_jump(c, 0x7578f7u); return; }  /* 007578ed JE 0x7578f7 */
    c->eip = 0x7578edu; recomp_jump(c, 0x7578efu); return;
}
__attribute__((noinline)) void fn_007578ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x2b0u));  /* 007578ef MOV EAX,dword ptr [EAX + 0x2b0] */
    c->eip = 0x7578f5u; recomp_jump(c, 0x7578f9u); return;  /* 007578f5 JMP 0x7578f9 */
}
__attribute__((noinline)) void fn_007578f7(X86 *RECOMP_CTX c) {
    {   /* 007578f7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7578f7u; recomp_jump(c, 0x7578f9u); return;
}
__attribute__((noinline)) void fn_007578f9(X86 *RECOMP_CTX c) {
    {   /* 007578f9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7578fbu; recomp_jump(c, 0x75790bu); return; }  /* 007578fb JE 0x75790b */
    c->eip = 0x7578fbu; recomp_jump(c, 0x7578fdu); return;
}
__attribute__((noinline)) void fn_007578fd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007578fd MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 00757900 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00757901 MOV ECX,EAX */
    {   /* 00757903 CALL 0x6f6220 */
        c->r[4] -= 4; wr32(c->r[4], 0x757908u);
        recomp_call(c, 0x6f6220u);
    }
    c->eip = 0x757903u; recomp_jump(c, 0x757908u); return;
}
__attribute__((noinline)) void fn_00757908(X86 *RECOMP_CTX c) {
    {   /* 00757908 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00757909 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0075790a RET */
}
__attribute__((noinline)) void fn_0075790b(X86 *RECOMP_CTX c) {
    {   /* 0075790b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0075790c MOV AL,BL */
    {   /* 0075790e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0075790f RET */
}
__attribute__((noinline)) void fn_00757910(X86 *RECOMP_CTX c) {
    {   /* 00757910 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00757911 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 00757913 MOV EAX,dword ptr [ESI] */
    {   /* 00757915 CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x757918u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757915u; recomp_jump(c, 0x757918u); return;
}
__attribute__((noinline)) void fn_00757918(X86 *RECOMP_CTX c) {
    {   /* 00757918 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75791au; recomp_jump(c, 0x75792bu); return; }  /* 0075791a JE 0x75792b */
    c->eip = 0x75791au; recomp_jump(c, 0x75791cu); return;
}
__attribute__((noinline)) void fn_0075791c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0075791c MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0075791f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757921 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757923 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00757924 MOV ECX,EAX */
    {   /* 00757926 CALL 0x74ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x75792bu);
        recomp_call(c, 0x74ee10u);
    }
    c->eip = 0x757926u; recomp_jump(c, 0x75792bu); return;
}
__attribute__((noinline)) void fn_0075792b(X86 *RECOMP_CTX c) {
    {   /* 0075792b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0075792c RET */
}
__attribute__((noinline)) void fn_00757930(X86 *RECOMP_CTX c) {
    {   /* 00757930 SUB ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    c->r[0] = rd32(0xad3404u);  /* 00757933 MOV EAX,dword ptr [0xad3404] */
    {   /* 00757938 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757939 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x54u));  /* 0075793a MOV ESI,dword ptr [ESP + 0x54] */
    {   /* 0075793e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075793f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 00757940 MOV dword ptr [ESP + 0x54],EAX */
    c->r[7] = c->r[1];  /* 00757944 MOV EDI,ECX */
    {   /* 00757946 CALL 0x72e5a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75794bu);
        recomp_call(c, 0x72e5a0u);
    }
    c->eip = 0x757946u; recomp_jump(c, 0x75794bu); return;
}
__attribute__((noinline)) void fn_0075794b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49800u);  /* 0075794b MOV EAX,dword ptr [0xb49800] */
    {   /* 00757950 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757951 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x757956u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x757951u; recomp_jump(c, 0x757956u); return;
}
__attribute__((noinline)) void fn_00757956(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00757956 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0075795a MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0075795e ADD ESP,0x4 */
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
    {   /* 00757961 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00757963 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_cf) { c->eip = 0x757967u; recomp_jump(c, 0x757977u); return; }  /* 00757967 JB 0x757977 */
    c->eip = 0x757967u; recomp_jump(c, 0x757969u); return;
}
__attribute__((noinline)) void fn_00757969(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00757969 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0075796d ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 0075796f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757970 MOV ECX,ESI */
    {   /* 00757972 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x757977u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x757972u; recomp_jump(c, 0x757977u); return;
}
__attribute__((noinline)) void fn_00757977(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 00757977 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0075797b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075797c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075797d MOV ECX,ESI */
    {   /* 0075797f CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757984u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x75797fu; recomp_jump(c, 0x757984u); return;
}
__attribute__((noinline)) void fn_00757984(X86 *RECOMP_CTX c) {
    {   /* 00757984 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757986 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x757988u; recomp_jump(c, 0x75799du); return; }  /* 00757988 JE 0x75799d */
    c->eip = 0x757988u; recomp_jump(c, 0x75798au); return;
}
__attribute__((noinline)) void fn_0075798a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0075798a MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0075798d CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75798fu; recomp_jump(c, 0x75799du); return; }  /* 0075798f JE 0x75799d */
    c->eip = 0x75798fu; recomp_jump(c, 0x757991u); return;
}
__attribute__((noinline)) void fn_00757991(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x58u);  /* 00757991 LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 00757995 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757996 CALL 0x73fcd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75799bu);
        recomp_call(c, 0x73fcd0u);
    }
    c->eip = 0x757996u; recomp_jump(c, 0x75799bu); return;
}
__attribute__((noinline)) void fn_0075799b(X86 *RECOMP_CTX c) {
    c->eip = 0x75799bu; recomp_jump(c, 0x7579a5u); return;  /* 0075799b JMP 0x7579a5 */
}
__attribute__((noinline)) void fn_0075799d(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x58u), (uint8_t)((uint8_t)c->r[3]));  /* 0075799d MOV byte ptr [ESP + 0x58],BL */
    c->r[0] = (c->r[4] + 0x58u);  /* 007579a1 LEA EAX,dword ptr [ESP + 0x58] */
    c->eip = 0x7579a1u; recomp_jump(c, 0x7579a5u); return;
}
__attribute__((noinline)) void fn_007579a5(X86 *RECOMP_CTX c) {
    {   /* 007579a5 CMP byte ptr [EAX],BL */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007579a7 SETNE AL */
    {   /* 007579aa PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007579ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007579ac PUSH 0xa3da44 */
        uint32_t v_ = 0xa3da44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007579b1 CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7579b6u);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x7579b1u; recomp_jump(c, 0x7579b6u); return;
}
__attribute__((noinline)) void fn_007579b6(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007579b6 MOVZX EBP,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007579ba MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007579be ADD ESP,0x8 */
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
    {   /* 007579c1 CMP EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007579c3 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x7579c7u; recomp_jump(c, 0x7579d7u); return; }  /* 007579c7 JB 0x7579d7 */
    c->eip = 0x7579c7u; recomp_jump(c, 0x7579c9u); return;
}
__attribute__((noinline)) void fn_007579c9(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007579c9 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007579cd ADD EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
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
    {   /* 007579cf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007579d0 MOV ECX,ESI */
    {   /* 007579d2 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7579d7u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7579d2u; recomp_jump(c, 0x7579d7u); return;
}
__attribute__((noinline)) void fn_007579d7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 007579d7 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007579db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007579dc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007579dd MOV ECX,ESI */
    {   /* 007579df CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7579e4u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7579dfu; recomp_jump(c, 0x7579e4u); return;
}
__attribute__((noinline)) void fn_007579e4(X86 *RECOMP_CTX c) {
    {   /* 007579e4 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x7579e6u; recomp_jump(c, 0x7579fbu); return; }  /* 007579e6 JE 0x7579fb */
    c->eip = 0x7579e6u; recomp_jump(c, 0x7579e8u); return;
}
__attribute__((noinline)) void fn_007579e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 007579e8 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 007579eb CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x7579edu; recomp_jump(c, 0x7579fbu); return; }  /* 007579ed JE 0x7579fb */
    c->eip = 0x7579edu; recomp_jump(c, 0x7579efu); return;
}
__attribute__((noinline)) void fn_007579ef(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x91u))) & 0xffu);  /* 007579ef MOV CL,byte ptr [EAX + 0x91] */
    wr8((c->r[4] + 0x5cu), (uint8_t)((uint8_t)c->r[1]));  /* 007579f5 MOV byte ptr [ESP + 0x5c],CL */
    c->eip = 0x7579f9u; recomp_jump(c, 0x7579ffu); return;  /* 007579f9 JMP 0x7579ff */
}
__attribute__((noinline)) void fn_007579fb(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x5cu), (uint8_t)((uint8_t)c->r[3]));  /* 007579fb MOV byte ptr [ESP + 0x5c],BL */
    c->eip = 0x7579fbu; recomp_jump(c, 0x7579ffu); return;
}
__attribute__((noinline)) void fn_007579ff(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x5cu);  /* 007579ff LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 00757a03 CMP byte ptr [EAX],BL */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00757a05 SETNE DL */
    {   /* 00757a08 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757a09 PUSH 0xa3ed7c */
        uint32_t v_ = 0xa3ed7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757a0e CALL 0x70c0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757a13u);
        recomp_call(c, 0x70c0c0u);
    }
    c->eip = 0x757a0eu; recomp_jump(c, 0x757a13u); return;
}
__attribute__((noinline)) void fn_00757a13(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00757a13 MOVZX EBP,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00757a17 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00757a1b MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 00757a1f ADD ESP,0x8 */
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
    {   /* 00757a22 CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x757a24u; recomp_jump(c, 0x757a34u); return; }  /* 00757a24 JB 0x757a34 */
    c->eip = 0x757a24u; recomp_jump(c, 0x757a26u); return;
}
__attribute__((noinline)) void fn_00757a26(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00757a26 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00757a2a ADD ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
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
    {   /* 00757a2c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757a2d MOV ECX,ESI */
    {   /* 00757a2f CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x757a34u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x757a2fu; recomp_jump(c, 0x757a34u); return;
}
__attribute__((noinline)) void fn_00757a34(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 00757a34 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00757a38 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757a39 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757a3a MOV ECX,ESI */
    {   /* 00757a3c CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757a41u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x757a3cu; recomp_jump(c, 0x757a41u); return;
}
__attribute__((noinline)) void fn_00757a41(X86 *RECOMP_CTX c) {
    {   /* 00757a41 CMP EDI,EBX */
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
    {   /* 00757a43 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x757a44u; recomp_jump(c, 0x757a52u); return; }  /* 00757a44 JE 0x757a52 */
    c->eip = 0x757a44u; recomp_jump(c, 0x757a46u); return;
}
__attribute__((noinline)) void fn_00757a46(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 00757a46 MOV EDI,dword ptr [EDI + 0x8] */
    {   /* 00757a49 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x757a4bu; recomp_jump(c, 0x757a52u); return; }  /* 00757a4b JE 0x757a52 */
    c->eip = 0x757a4bu; recomp_jump(c, 0x757a4du); return;
}
__attribute__((noinline)) void fn_00757a4d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x54u));  /* 00757a4d MOV EDI,dword ptr [EDI + 0x54] */
    c->eip = 0x757a50u; recomp_jump(c, 0x757a54u); return;  /* 00757a50 JMP 0x757a54 */
}
__attribute__((noinline)) void fn_00757a52(X86 *RECOMP_CTX c) {
    {   /* 00757a52 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757a52u; recomp_jump(c, 0x757a54u); return;
}
__attribute__((noinline)) void fn_00757a54(X86 *RECOMP_CTX c) {
    {   /* 00757a54 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 00757a55 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 00757a59 PUSH 0xa3c78c */
        uint32_t v_ = 0xa3c78cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757a5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757a5f CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x757a64u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x757a5fu; recomp_jump(c, 0x757a64u); return;
}
__attribute__((noinline)) void fn_00757a64(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 00757a64 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00757a68 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757a69 PUSH 0xa40ab8 */
        uint32_t v_ = 0xa40ab8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757a6e CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x757a73u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x757a6eu; recomp_jump(c, 0x757a73u); return;
}
__attribute__((noinline)) void fn_00757a73(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00757a73 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00757a77 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00757a7b ADD ESP,0x14 */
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
    {   /* 00757a7e CMP EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00757a80 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_cf) { c->eip = 0x757a84u; recomp_jump(c, 0x757a94u); return; }  /* 00757a84 JB 0x757a94 */
    c->eip = 0x757a84u; recomp_jump(c, 0x757a86u); return;
}
__attribute__((noinline)) void fn_00757a86(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00757a86 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00757a8a ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 00757a8c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757a8d MOV ECX,ESI */
    {   /* 00757a8f CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x757a94u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x757a8fu; recomp_jump(c, 0x757a94u); return;
}
__attribute__((noinline)) void fn_00757a94(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 00757a94 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 00757a98 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757a99 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757a9a MOV ECX,ESI */
    {   /* 00757a9c CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757aa1u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x757a9cu; recomp_jump(c, 0x757aa1u); return;
}
__attribute__((noinline)) void fn_00757aa1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 00757aa1 MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 00757aa5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757aa6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00757aa7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00757aa8 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x757aadu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x757aa8u; recomp_jump(c, 0x757aadu); return;
}
__attribute__((noinline)) void fn_00757aad(X86 *RECOMP_CTX c) {
    {   /* 00757aad ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757ab0 RET 0x4 */
}
__attribute__((noinline)) void fn_00757ac0(X86 *RECOMP_CTX c) {
    {   /* 00757ac0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757ac2 PUSH 0x98a0b8 */
        uint32_t v_ = 0x98a0b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00757ac7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00757acd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00757ace MOV dword ptr FS:[0x0],ESP */
    {   /* 00757ad5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757ad6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00757ad7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00757ad9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa11f84u));  /* 00757add MOV dword ptr [ESI],0xa11f84 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00757ae3 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 00757aeb CALL 0x72ab60 */
        c->r[4] -= 4; wr32(c->r[4], 0x757af0u);
        recomp_call(c, 0x72ab60u);
    }
    c->eip = 0x757aebu; recomp_jump(c, 0x757af0u); return;
}
__attribute__((noinline)) void fn_00757af0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49808u);  /* 00757af0 MOV EAX,dword ptr [0xb49808] */
    {   /* 00757af5 DEC EAX */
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
    c->r[1] = c->r[6];  /* 00757af6 MOV ECX,ESI */
    wr32(0xb49808u, (uint32_t)(c->r[0]));  /* 00757af8 MOV dword ptr [0xb49808],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 00757afd MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 00757b05 CALL 0x7346f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757b0au);
        recomp_call(c, 0x7346f0u);
    }
    c->eip = 0x757b05u; recomp_jump(c, 0x757b0au); return;
}
__attribute__((noinline)) void fn_00757b0a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00757b0a MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 00757b0e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00757b0f MOV dword ptr FS:[0x0],ECX */
    {   /* 00757b16 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757b19 RET */
}
__attribute__((noinline)) void fn_00757b20(X86 *RECOMP_CTX c) {
    {   /* 00757b20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757b21 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00757b22 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00757b26 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00757b27 MOV ESI,ECX */
    {   /* 00757b29 CALL 0x734820 */
        c->r[4] -= 4; wr32(c->r[4], 0x757b2eu);
        recomp_call(c, 0x734820u);
    }
    c->eip = 0x757b29u; recomp_jump(c, 0x757b2eu); return;
}
__attribute__((noinline)) void fn_00757b2e(X86 *RECOMP_CTX c) {
    {   /* 00757b2e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757b30u; recomp_jump(c, 0x757b44u); return; }  /* 00757b30 JE 0x757b44 */
    c->eip = 0x757b30u; recomp_jump(c, 0x757b32u); return;
}
__attribute__((noinline)) void fn_00757b32(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 00757b32 MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 00757b35 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757b37u; recomp_jump(c, 0x757b44u); return; }  /* 00757b37 JE 0x757b44 */
    c->eip = 0x757b37u; recomp_jump(c, 0x757b39u); return;
}
__attribute__((noinline)) void fn_00757b39(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0xcu));  /* 00757b39 MOV ESI,dword ptr [ESI + 0xc] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[6]));  /* 00757b3c MOV dword ptr [EDI + 0x4],ESI */
    {   /* 00757b3f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757b40 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757b41 RET 0x4 */
}
__attribute__((noinline)) void fn_00757b44(X86 *RECOMP_CTX c) {
    {   /* 00757b44 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 00757b46 MOV dword ptr [EDI + 0x4],EAX */
    {   /* 00757b49 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757b4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757b4b RET 0x4 */
}
__attribute__((noinline)) void fn_00757b50(X86 *RECOMP_CTX c) {
    {   /* 00757b50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757b51 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757b52 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00757b53 MOV EBX,ECX */
    c->r[0] = rd32(c->r[3]);  /* 00757b55 MOV EAX,dword ptr [EBX] */
    {   /* 00757b57 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xfu);  /* 00757b58 LEA ECX,dword ptr [ESP + 0xf] */
    {   /* 00757b5c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00757b5d MOV ECX,EBX */
    {   /* 00757b5f CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x757b62u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757b5fu; recomp_jump(c, 0x757b62u); return;
}
__attribute__((noinline)) void fn_00757b62(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 00757b62 MOV EBP,dword ptr [ESP + 0x18] */
    c->r[7] = c->r[0];  /* 00757b66 MOV EDI,EAX */
    {   /* 00757b68 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757b6au; recomp_jump(c, 0x757ba5u); return; }  /* 00757b6a JE 0x757ba5 */
    c->eip = 0x757b6au; recomp_jump(c, 0x757b6cu); return;
}
__attribute__((noinline)) void fn_00757b6c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 00757b6c MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 00757b6f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757b71 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x757b72u; recomp_jump(c, 0x757b79u); return; }  /* 00757b72 JE 0x757b79 */
    c->eip = 0x757b72u; recomp_jump(c, 0x757b74u); return;
}
__attribute__((noinline)) void fn_00757b74(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 00757b74 MOV ESI,dword ptr [EAX + 0x8] */
    c->eip = 0x757b77u; recomp_jump(c, 0x757b7bu); return;  /* 00757b77 JMP 0x757b7b */
}
__attribute__((noinline)) void fn_00757b79(X86 *RECOMP_CTX c) {
    {   /* 00757b79 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757b79u; recomp_jump(c, 0x757b7bu); return;
}
__attribute__((noinline)) void fn_00757b7b(X86 *RECOMP_CTX c) {
    {   /* 00757b7b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757b7du; recomp_jump(c, 0x757ba4u); return; }  /* 00757b7d JE 0x757ba4 */
    c->eip = 0x757b7du; recomp_jump(c, 0x757b7fu); return;
}
__attribute__((noinline)) void fn_00757b7f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00757b7f MOV EDX,dword ptr [ESI] */
    {   /* 00757b81 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757b82 MOV ECX,ESI */
    {   /* 00757b84 CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x757b8au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757b84u; recomp_jump(c, 0x757b8au); return;
}
__attribute__((noinline)) void fn_00757b8a(X86 *RECOMP_CTX c) {
    {   /* 00757b8a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x757b8cu; recomp_jump(c, 0x757ba4u); return; }  /* 00757b8c JNE 0x757ba4 */
    c->eip = 0x757b8cu; recomp_jump(c, 0x757b8eu); return;
}
__attribute__((noinline)) void fn_00757b8e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00757b8e MOV EAX,dword ptr [ESI] */
    {   /* 00757b90 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757b91 MOV ECX,ESI */
    {   /* 00757b93 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x757b96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757b93u; recomp_jump(c, 0x757b96u); return;
}
__attribute__((noinline)) void fn_00757b96(X86 *RECOMP_CTX c) {
    {   /* 00757b96 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757b98u; recomp_jump(c, 0x757b9fu); return; }  /* 00757b98 JE 0x757b9f */
    c->eip = 0x757b98u; recomp_jump(c, 0x757b9au); return;
}
__attribute__((noinline)) void fn_00757b9a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00757b9a MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x757b9du; recomp_jump(c, 0x757ba1u); return;  /* 00757b9d JMP 0x757ba1 */
}
__attribute__((noinline)) void fn_00757b9f(X86 *RECOMP_CTX c) {
    {   /* 00757b9f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757b9fu; recomp_jump(c, 0x757ba1u); return;
}
__attribute__((noinline)) void fn_00757ba1(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 00757ba1 MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x757ba1u; recomp_jump(c, 0x757ba4u); return;
}
__attribute__((noinline)) void fn_00757ba4(X86 *RECOMP_CTX c) {
    {   /* 00757ba4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x757ba4u; recomp_jump(c, 0x757ba5u); return;
}
__attribute__((noinline)) void fn_00757ba5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00757ba5 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00757ba9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757baa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00757bab MOV ECX,EBX */
    {   /* 00757bad CALL 0x734800 */
        c->r[4] -= 4; wr32(c->r[4], 0x757bb2u);
        recomp_call(c, 0x734800u);
    }
    c->eip = 0x757badu; recomp_jump(c, 0x757bb2u); return;
}
__attribute__((noinline)) void fn_00757bb2(X86 *RECOMP_CTX c) {
    {   /* 00757bb2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757bb3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00757bb4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00757bb5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00757bb6 RET 0x8 */
}
__attribute__((noinline)) void fn_00757bc0(X86 *RECOMP_CTX c) {
    {   /* 00757bc0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757bc1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757bc2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00757bc3 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 00757bc5 MOV EAX,dword ptr [ESI] */
    {   /* 00757bc7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xfu);  /* 00757bc8 LEA ECX,dword ptr [ESP + 0xf] */
    {   /* 00757bcc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757bcd MOV ECX,ESI */
    {   /* 00757bcf CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x757bd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757bcfu; recomp_jump(c, 0x757bd2u); return;
}
__attribute__((noinline)) void fn_00757bd2(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00757bd2 MOV EBX,dword ptr [ESP + 0x14] */
    c->r[1] = c->r[3];  /* 00757bd6 MOV ECX,EBX */
    c->r[7] = c->r[0];  /* 00757bd8 MOV EDI,EAX */
    {   /* 00757bda CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x757bdfu);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x757bdau; recomp_jump(c, 0x757bdfu); return;
}
__attribute__((noinline)) void fn_00757bdf(X86 *RECOMP_CTX c) {
    {   /* 00757bdf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757be1u; recomp_jump(c, 0x757be9u); return; }  /* 00757be1 JE 0x757be9 */
    c->eip = 0x757be1u; recomp_jump(c, 0x757be3u); return;
}
__attribute__((noinline)) void fn_00757be3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 00757be3 MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[2]));  /* 00757be6 MOV dword ptr [EDI + 0x4],EDX */
    c->eip = 0x757be6u; recomp_jump(c, 0x757be9u); return;
}
__attribute__((noinline)) void fn_00757be9(X86 *RECOMP_CTX c) {
    {   /* 00757be9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757bea MOV ECX,ESI */
    {   /* 00757bec CALL 0x734790 */
        c->r[4] -= 4; wr32(c->r[4], 0x757bf1u);
        recomp_call(c, 0x734790u);
    }
    c->eip = 0x757becu; recomp_jump(c, 0x757bf1u); return;
}
__attribute__((noinline)) void fn_00757bf1(X86 *RECOMP_CTX c) {
    {   /* 00757bf1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757bf2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00757bf3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00757bf4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757bf5 RET 0x4 */
}
__attribute__((noinline)) void fn_00757c00(X86 *RECOMP_CTX c) {
    {   /* 00757c00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00757c01 MOV ESI,ECX */
    {   /* 00757c03 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757c05 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x757c06u; recomp_jump(c, 0x757c14u); return; }  /* 00757c06 JE 0x757c14 */
    c->eip = 0x757c06u; recomp_jump(c, 0x757c08u); return;
}
__attribute__((noinline)) void fn_00757c08(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00757c08 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00757c0b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757c0du; recomp_jump(c, 0x757c14u); return; }  /* 00757c0d JE 0x757c14 */
    c->eip = 0x757c0du; recomp_jump(c, 0x757c0fu); return;
}
__attribute__((noinline)) void fn_00757c0f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00757c0f MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x757c12u; recomp_jump(c, 0x757c16u); return;  /* 00757c12 JMP 0x757c16 */
}
__attribute__((noinline)) void fn_00757c14(X86 *RECOMP_CTX c) {
    {   /* 00757c14 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757c14u; recomp_jump(c, 0x757c16u); return;
}
__attribute__((noinline)) void fn_00757c16(X86 *RECOMP_CTX c) {
    {   /* 00757c16 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00757c18 MOV EDI,dword ptr [ESP + 0xc] */
    if (c->eflags_zf) { c->eip = 0x757c1cu; recomp_jump(c, 0x757c2bu); return; }  /* 00757c1c JE 0x757c2b */
    c->eip = 0x757c1cu; recomp_jump(c, 0x757c1eu); return;
}
__attribute__((noinline)) void fn_00757c1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 00757c1e MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 00757c21 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757c23u; recomp_jump(c, 0x757c2bu); return; }  /* 00757c23 JE 0x757c2b */
    c->eip = 0x757c23u; recomp_jump(c, 0x757c25u); return;
}
__attribute__((noinline)) void fn_00757c25(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00757c25 MOV EAX,dword ptr [ECX] */
    {   /* 00757c27 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757c28 CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x757c2bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757c28u; recomp_jump(c, 0x757c2bu); return;
}
__attribute__((noinline)) void fn_00757c2b(X86 *RECOMP_CTX c) {
    {   /* 00757c2b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757c2c MOV ECX,ESI */
    {   /* 00757c2e CALL 0x7af4b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757c33u);
        recomp_call(c, 0x7af4b0u);
    }
    c->eip = 0x757c2eu; recomp_jump(c, 0x757c33u); return;
}
__attribute__((noinline)) void fn_00757c33(X86 *RECOMP_CTX c) {
    {   /* 00757c33 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757c34 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757c35 RET 0x4 */
}
__attribute__((noinline)) void fn_00757c40(X86 *RECOMP_CTX c) {
    {   /* 00757c40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757c41 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00757c42 MOV EDI,ECX */
    {   /* 00757c44 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757c46u; recomp_jump(c, 0x757c54u); return; }  /* 00757c46 JE 0x757c54 */
    c->eip = 0x757c46u; recomp_jump(c, 0x757c48u); return;
}
__attribute__((noinline)) void fn_00757c48(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 00757c48 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 00757c4b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757c4du; recomp_jump(c, 0x757c54u); return; }  /* 00757c4d JE 0x757c54 */
    c->eip = 0x757c4du; recomp_jump(c, 0x757c4fu); return;
}
__attribute__((noinline)) void fn_00757c4f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00757c4f MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x757c52u; recomp_jump(c, 0x757c56u); return;  /* 00757c52 JMP 0x757c56 */
}
__attribute__((noinline)) void fn_00757c54(X86 *RECOMP_CTX c) {
    {   /* 00757c54 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757c54u; recomp_jump(c, 0x757c56u); return;
}
__attribute__((noinline)) void fn_00757c56(X86 *RECOMP_CTX c) {
    {   /* 00757c56 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00757c58 MOV ESI,dword ptr [ESP + 0xc] */
    if (c->eflags_zf) { c->eip = 0x757c5cu; recomp_jump(c, 0x757c6du); return; }  /* 00757c5c JE 0x757c6d */
    c->eip = 0x757c5cu; recomp_jump(c, 0x757c5eu); return;
}
__attribute__((noinline)) void fn_00757c5e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00757c5e MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00757c61 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757c63u; recomp_jump(c, 0x757c6du); return; }  /* 00757c63 JE 0x757c6d */
    c->eip = 0x757c63u; recomp_jump(c, 0x757c65u); return;
}
__attribute__((noinline)) void fn_00757c65(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00757c65 MOV EDX,dword ptr [ESI] */
    {   /* 00757c67 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757c68 MOV ECX,ESI */
    {   /* 00757c6a CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x757c6du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757c6au; recomp_jump(c, 0x757c6du); return;
}
__attribute__((noinline)) void fn_00757c6d(X86 *RECOMP_CTX c) {
    {   /* 00757c6d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00757c6e MOV ECX,EDI */
    {   /* 00757c70 CALL 0x7347a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757c75u);
        recomp_call(c, 0x7347a0u);
    }
    c->eip = 0x757c70u; recomp_jump(c, 0x757c75u); return;
}
__attribute__((noinline)) void fn_00757c75(X86 *RECOMP_CTX c) {
    {   /* 00757c75 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757c76 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757c77 RET 0x4 */
}
__attribute__((noinline)) void fn_00757c80(X86 *RECOMP_CTX c) {
    c->eip = 0x757c80u; recomp_jump(c, 0x7347e0u); return;  /* 00757c80 JMP 0x7347e0 */
}
__attribute__((noinline)) void fn_00757c90(X86 *RECOMP_CTX c) {
    {   /* 00757c90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 00757c91 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 00757c95 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757c97 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00757c98 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x757c9au; recomp_jump(c, 0x757cd0u); return; }  /* 00757c9a JE 0x757cd0 */
    c->eip = 0x757c9au; recomp_jump(c, 0x757c9cu); return;
}
__attribute__((noinline)) void fn_00757c9c(X86 *RECOMP_CTX c) {
    {   /* 00757c9c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757c9eu; recomp_jump(c, 0x757cacu); return; }  /* 00757c9e JE 0x757cac */
    c->eip = 0x757c9eu; recomp_jump(c, 0x757ca0u); return;
}
__attribute__((noinline)) void fn_00757ca0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 00757ca0 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 00757ca3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757ca5u; recomp_jump(c, 0x757cacu); return; }  /* 00757ca5 JE 0x757cac */
    c->eip = 0x757ca5u; recomp_jump(c, 0x757ca7u); return;
}
__attribute__((noinline)) void fn_00757ca7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00757ca7 MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x757caau; recomp_jump(c, 0x757caeu); return;  /* 00757caa JMP 0x757cae */
}
__attribute__((noinline)) void fn_00757cac(X86 *RECOMP_CTX c) {
    {   /* 00757cac XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757cacu; recomp_jump(c, 0x757caeu); return;
}
__attribute__((noinline)) void fn_00757cae(X86 *RECOMP_CTX c) {
    {   /* 00757cae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757cb0u; recomp_jump(c, 0x757d05u); return; }  /* 00757cb0 JE 0x757d05 */
    c->eip = 0x757cb0u; recomp_jump(c, 0x757cb2u); return;
}
__attribute__((noinline)) void fn_00757cb2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00757cb2 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00757cb5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757cb7u; recomp_jump(c, 0x757d05u); return; }  /* 00757cb7 JE 0x757d05 */
    c->eip = 0x757cb7u; recomp_jump(c, 0x757cb9u); return;
}
__attribute__((noinline)) void fn_00757cb9(X86 *RECOMP_CTX c) {
    {   /* 00757cb9 ADD EAX,0x4 */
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
    {   /* 00757cbc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757cbd CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x757cc3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757cbdu; recomp_jump(c, 0x757cc3u); return;
}
__attribute__((noinline)) void fn_00757cc3(X86 *RECOMP_CTX c) {
    {   /* 00757cc3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00757cc4 MOV ECX,EDI */
    {   /* 00757cc6 CALL 0x734850 */
        c->r[4] -= 4; wr32(c->r[4], 0x757ccbu);
        recomp_call(c, 0x734850u);
    }
    c->eip = 0x757cc6u; recomp_jump(c, 0x757ccbu); return;
}
__attribute__((noinline)) void fn_00757ccb(X86 *RECOMP_CTX c) {
    {   /* 00757ccb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757ccc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757ccd RET 0x4 */
}
__attribute__((noinline)) void fn_00757cd0(X86 *RECOMP_CTX c) {
    {   /* 00757cd0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757cd2u; recomp_jump(c, 0x757ce0u); return; }  /* 00757cd2 JE 0x757ce0 */
    c->eip = 0x757cd2u; recomp_jump(c, 0x757cd4u); return;
}
__attribute__((noinline)) void fn_00757cd4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 00757cd4 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 00757cd7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757cd9u; recomp_jump(c, 0x757ce0u); return; }  /* 00757cd9 JE 0x757ce0 */
    c->eip = 0x757cd9u; recomp_jump(c, 0x757cdbu); return;
}
__attribute__((noinline)) void fn_00757cdb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00757cdb MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x757cdeu; recomp_jump(c, 0x757ce2u); return;  /* 00757cde JMP 0x757ce2 */
}
__attribute__((noinline)) void fn_00757ce0(X86 *RECOMP_CTX c) {
    {   /* 00757ce0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757ce0u; recomp_jump(c, 0x757ce2u); return;
}
__attribute__((noinline)) void fn_00757ce2(X86 *RECOMP_CTX c) {
    {   /* 00757ce2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757ce4u; recomp_jump(c, 0x757d05u); return; }  /* 00757ce4 JE 0x757d05 */
    c->eip = 0x757ce4u; recomp_jump(c, 0x757ce6u); return;
}
__attribute__((noinline)) void fn_00757ce6(X86 *RECOMP_CTX c) {
    {   /* 00757ce6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 00757ce7 MOV ESI,dword ptr [EAX + 0x8] */
    {   /* 00757cea TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757cecu; recomp_jump(c, 0x757d04u); return; }  /* 00757cec JE 0x757d04 */
    c->eip = 0x757cecu; recomp_jump(c, 0x757ceeu); return;
}
__attribute__((noinline)) void fn_00757cee(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00757cee LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00757cf1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757cf2 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x757cf8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757cf2u; recomp_jump(c, 0x757cf8u); return;
}
__attribute__((noinline)) void fn_00757cf8(X86 *RECOMP_CTX c) {
    {   /* 00757cf8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x757cfau; recomp_jump(c, 0x757d04u); return; }  /* 00757cfa JNE 0x757d04 */
    c->eip = 0x757cfau; recomp_jump(c, 0x757cfcu); return;
}
__attribute__((noinline)) void fn_00757cfc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00757cfc MOV EDX,dword ptr [ESI] */
    {   /* 00757cfe PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757d00 MOV ECX,ESI */
    {   /* 00757d02 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x757d04u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757d02u; recomp_jump(c, 0x757d04u); return;
}
__attribute__((noinline)) void fn_00757d04(X86 *RECOMP_CTX c) {
    {   /* 00757d04 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x757d04u; recomp_jump(c, 0x757d05u); return;
}
__attribute__((noinline)) void fn_00757d05(X86 *RECOMP_CTX c) {
    {   /* 00757d05 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00757d06 MOV ECX,EDI */
    {   /* 00757d08 CALL 0x734850 */
        c->r[4] -= 4; wr32(c->r[4], 0x757d0du);
        recomp_call(c, 0x734850u);
    }
    c->eip = 0x757d08u; recomp_jump(c, 0x757d0du); return;
}
__attribute__((noinline)) void fn_00757d0d(X86 *RECOMP_CTX c) {
    {   /* 00757d0d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757d0e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757d0f RET 0x4 */
}
__attribute__((noinline)) void fn_00757d20(X86 *RECOMP_CTX c) {
    {   /* 00757d20 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757d22u; recomp_jump(c, 0x757d30u); return; }  /* 00757d22 JE 0x757d30 */
    c->eip = 0x757d22u; recomp_jump(c, 0x757d24u); return;
}
__attribute__((noinline)) void fn_00757d24(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 00757d24 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 00757d27 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757d29u; recomp_jump(c, 0x757d30u); return; }  /* 00757d29 JE 0x757d30 */
    c->eip = 0x757d29u; recomp_jump(c, 0x757d2bu); return;
}
__attribute__((noinline)) void fn_00757d2b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00757d2b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x757d2eu; recomp_jump(c, 0x757d32u); return;  /* 00757d2e JMP 0x757d32 */
}
__attribute__((noinline)) void fn_00757d30(X86 *RECOMP_CTX c) {
    {   /* 00757d30 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757d30u; recomp_jump(c, 0x757d32u); return;
}
__attribute__((noinline)) void fn_00757d32(X86 *RECOMP_CTX c) {
    {   /* 00757d32 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757d34u; recomp_jump(c, 0x757d47u); return; }  /* 00757d34 JE 0x757d47 */
    c->eip = 0x757d34u; recomp_jump(c, 0x757d36u); return;
}
__attribute__((noinline)) void fn_00757d36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00757d36 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00757d39 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757d3bu; recomp_jump(c, 0x757d47u); return; }  /* 00757d3b JE 0x757d47 */
    c->eip = 0x757d3bu; recomp_jump(c, 0x757d3du); return;
}
__attribute__((noinline)) void fn_00757d3d(X86 *RECOMP_CTX c) {
L_00757d3d: ;
    c->r[2] = rd32(c->r[0]);  /* 00757d3d MOV EDX,dword ptr [EAX] */
L_00757d3f: ;
    c->r[1] = c->r[0];  /* 00757d3f MOV ECX,EAX */
L_00757d41: ;
    {   /* 00757d41 JMP dword ptr [EDX + 0x90] */
        uint32_t t_ = rd32((c->r[2] + 0x90u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_00757d47(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757d47 RET 0x4 */
}
__attribute__((noinline)) void fn_00757d50(X86 *RECOMP_CTX c) {
    {   /* 00757d50 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757d52u; recomp_jump(c, 0x757d60u); return; }  /* 00757d52 JE 0x757d60 */
    c->eip = 0x757d52u; recomp_jump(c, 0x757d54u); return;
}
__attribute__((noinline)) void fn_00757d54(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 00757d54 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 00757d57 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757d59u; recomp_jump(c, 0x757d60u); return; }  /* 00757d59 JE 0x757d60 */
    c->eip = 0x757d59u; recomp_jump(c, 0x757d5bu); return;
}
__attribute__((noinline)) void fn_00757d5b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00757d5b MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x757d5eu; recomp_jump(c, 0x757d62u); return;  /* 00757d5e JMP 0x757d62 */
}
__attribute__((noinline)) void fn_00757d60(X86 *RECOMP_CTX c) {
    {   /* 00757d60 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757d60u; recomp_jump(c, 0x757d62u); return;
}
__attribute__((noinline)) void fn_00757d62(X86 *RECOMP_CTX c) {
    {   /* 00757d62 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757d64u; recomp_jump(c, 0x757d77u); return; }  /* 00757d64 JE 0x757d77 */
    c->eip = 0x757d64u; recomp_jump(c, 0x757d66u); return;
}
__attribute__((noinline)) void fn_00757d66(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00757d66 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00757d69 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757d6bu; recomp_jump(c, 0x757d77u); return; }  /* 00757d6b JE 0x757d77 */
    c->eip = 0x757d6bu; recomp_jump(c, 0x757d6du); return;
}
__attribute__((noinline)) void fn_00757d6d(X86 *RECOMP_CTX c) {
L_00757d6d: ;
    c->r[2] = rd32(c->r[0]);  /* 00757d6d MOV EDX,dword ptr [EAX] */
L_00757d6f: ;
    c->r[1] = c->r[0];  /* 00757d6f MOV ECX,EAX */
L_00757d71: ;
    {   /* 00757d71 JMP dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_00757d77(X86 *RECOMP_CTX c) {
    c->eip = 0x757d77u; recomp_jump(c, 0x7348e0u); return;  /* 00757d77 JMP 0x7348e0 */
}
__attribute__((noinline)) void fn_00757d80(X86 *RECOMP_CTX c) {
    {   /* 00757d80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757d81 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00757d82 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00757d86 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757d87 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00757d88 MOV EDI,ECX */
    {   /* 00757d8a CALL 0x734be0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757d8fu);
        recomp_call(c, 0x734be0u);
    }
    c->eip = 0x757d8au; recomp_jump(c, 0x757d8fu); return;
}
__attribute__((noinline)) void fn_00757d8f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4980cu);  /* 00757d8f MOV EAX,dword ptr [0xb4980c] */
    {   /* 00757d94 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757d95 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x757d9au);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x757d95u; recomp_jump(c, 0x757d9au); return;
}
__attribute__((noinline)) void fn_00757d9a(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00757d9a MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00757d9e MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00757da2 ADD ESP,0x4 */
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
    {   /* 00757da5 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00757da7 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x757dabu; recomp_jump(c, 0x757dbbu); return; }  /* 00757dab JB 0x757dbb */
    c->eip = 0x757dabu; recomp_jump(c, 0x757dadu); return;
}
__attribute__((noinline)) void fn_00757dad(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00757dad MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00757db1 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 00757db3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757db4 MOV ECX,ESI */
    {   /* 00757db6 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x757dbbu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x757db6u; recomp_jump(c, 0x757dbbu); return;
}
__attribute__((noinline)) void fn_00757dbb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00757dbb LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00757dbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757dc0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757dc1 MOV ECX,ESI */
    {   /* 00757dc3 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757dc8u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x757dc3u; recomp_jump(c, 0x757dc8u); return;
}
__attribute__((noinline)) void fn_00757dc8(X86 *RECOMP_CTX c) {
    {   /* 00757dc8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757dcau; recomp_jump(c, 0x757dd8u); return; }  /* 00757dca JE 0x757dd8 */
    c->eip = 0x757dcau; recomp_jump(c, 0x757dccu); return;
}
__attribute__((noinline)) void fn_00757dcc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 00757dcc MOV EDI,dword ptr [EDI + 0x8] */
    {   /* 00757dcf TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757dd1u; recomp_jump(c, 0x757dd8u); return; }  /* 00757dd1 JE 0x757dd8 */
    c->eip = 0x757dd1u; recomp_jump(c, 0x757dd3u); return;
}
__attribute__((noinline)) void fn_00757dd3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 00757dd3 MOV EAX,dword ptr [EDI + 0xc] */
    c->eip = 0x757dd6u; recomp_jump(c, 0x757ddau); return;  /* 00757dd6 JMP 0x757dda */
}
__attribute__((noinline)) void fn_00757dd8(X86 *RECOMP_CTX c) {
    {   /* 00757dd8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757dd8u; recomp_jump(c, 0x757ddau); return;
}
__attribute__((noinline)) void fn_00757dda(X86 *RECOMP_CTX c) {
    {   /* 00757dda TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757ddcu; recomp_jump(c, 0x757debu); return; }  /* 00757ddc JE 0x757deb */
    c->eip = 0x757ddcu; recomp_jump(c, 0x757ddeu); return;
}
__attribute__((noinline)) void fn_00757dde(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 00757dde MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 00757de1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757de3u; recomp_jump(c, 0x757debu); return; }  /* 00757de3 JE 0x757deb */
    c->eip = 0x757de3u; recomp_jump(c, 0x757de5u); return;
}
__attribute__((noinline)) void fn_00757de5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00757de5 MOV EDX,dword ptr [ECX] */
    {   /* 00757de7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757de8 CALL dword ptr [EDX + 0x30] */
        uint32_t t_ = rd32((c->r[2] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x757debu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757de8u; recomp_jump(c, 0x757debu); return;
}
__attribute__((noinline)) void fn_00757deb(X86 *RECOMP_CTX c) {
    {   /* 00757deb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757dec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00757ded POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757dee RET 0x4 */
}
__attribute__((noinline)) void fn_00757e00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00757e00 MOV EAX,dword ptr [ESP + 0x4] */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 00757e04 MOV byte ptr [EAX],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757e07 RET 0x4 */
}
__attribute__((noinline)) void fn_00757e10(X86 *RECOMP_CTX c) {
    {   /* 00757e10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757e12 PUSH 0x98a0d8 */
        uint32_t v_ = 0x98a0d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00757e17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00757e1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00757e1e MOV dword ptr FS:[0x0],ESP */
    {   /* 00757e25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757e26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00757e27 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00757e29 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa12024u));  /* 00757e2d MOV dword ptr [ESI],0xa12024 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00757e33 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 00757e3b CALL 0x72ab60 */
        c->r[4] -= 4; wr32(c->r[4], 0x757e40u);
        recomp_call(c, 0x72ab60u);
    }
    c->eip = 0x757e3bu; recomp_jump(c, 0x757e40u); return;
}
__attribute__((noinline)) void fn_00757e40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49814u);  /* 00757e40 MOV EAX,dword ptr [0xb49814] */
    {   /* 00757e45 DEC EAX */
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
    c->r[1] = c->r[6];  /* 00757e46 MOV ECX,ESI */
    wr32(0xb49814u, (uint32_t)(c->r[0]));  /* 00757e48 MOV dword ptr [0xb49814],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 00757e4d MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 00757e55 CALL 0x757ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757e5au);
        recomp_call(c, 0x757ac0u);
    }
    c->eip = 0x757e55u; recomp_jump(c, 0x757e5au); return;
}
__attribute__((noinline)) void fn_00757e5a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00757e5a MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 00757e5e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00757e5f MOV dword ptr FS:[0x0],ECX */
    {   /* 00757e66 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00757e69 RET */
}
__attribute__((noinline)) void fn_00757e70(X86 *RECOMP_CTX c) {
    {   /* 00757e70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00757e71 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 00757e75 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757e76 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00757e77 MOV EDI,ECX */
    {   /* 00757e79 CALL 0x757b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x757e7eu);
        recomp_call(c, 0x757b20u);
    }
    c->eip = 0x757e79u; recomp_jump(c, 0x757e7eu); return;
}
__attribute__((noinline)) void fn_00757e7e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 00757e7e MOV EDI,dword ptr [EDI + 0x8] */
    {   /* 00757e81 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757e83u; recomp_jump(c, 0x757ebfu); return; }  /* 00757e83 JE 0x757ebf */
    c->eip = 0x757e83u; recomp_jump(c, 0x757e85u); return;
}
__attribute__((noinline)) void fn_00757e85(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 00757e85 MOV EDI,dword ptr [EDI + 0xc] */
    {   /* 00757e88 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757e8au; recomp_jump(c, 0x757ebfu); return; }  /* 00757e8a JE 0x757ebf */
    c->eip = 0x757e8au; recomp_jump(c, 0x757e8cu); return;
}
__attribute__((noinline)) void fn_00757e8c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 00757e8c MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 00757e8f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x757e91u; recomp_jump(c, 0x757ebfu); return; }  /* 00757e91 JE 0x757ebf */
    c->eip = 0x757e91u; recomp_jump(c, 0x757e93u); return;
}
__attribute__((noinline)) void fn_00757e93(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[0] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x58u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00757e99 FSTP float ptr [ESI + 0x2c] */
        wrf32((c->r[6] + 0x2cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x14u)));  /* 00757e9c FLD float ptr [EAX + 0x14] */
    {   /* 00757e9f FSUB float ptr [EAX + 0x58] */
        double v_ = (double)rdf32((c->r[0] + 0x58u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00757ea2 FSTP float ptr [ESI + 0x28] */
        wrf32((c->r[6] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00757ea5 MOVAPS XMM0,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00757ea9 MOVAPS xmmword ptr [ESI + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x10u) + 0u, s0_);
        wr32((c->r[6] + 0x10u) + 4u, s1_);
        wr32((c->r[6] + 0x10u) + 8u, s2_);
        wr32((c->r[6] + 0x10u) + 12u, s3_);
    }
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 00757ead MOV ECX,dword ptr [EAX + 0xc] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 00757eb0 MOV dword ptr [ESI + 0x20],ECX */
    c->r[2] = rd32((c->r[0] + 0x10u));  /* 00757eb3 MOV EDX,dword ptr [EAX + 0x10] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[2]));  /* 00757eb6 MOV dword ptr [ESI + 0x24],EDX */
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 00757eb9 MOV EAX,dword ptr [EAX + 0x60] */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00757ebc MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x757ebcu; recomp_jump(c, 0x757ebfu); return;
}
__attribute__((noinline)) void fn_00757ebf(X86 *RECOMP_CTX c) {
    {   /* 00757ebf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00757ec0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757ec1 RET 0x4 */
}
__attribute__((noinline)) void fn_00757ed0(X86 *RECOMP_CTX c) {
    {   /* 00757ed0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757ed2 PUSH 0x98a0fb */
        uint32_t v_ = 0x98a0fbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00757ed7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00757edd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00757ede MOV dword ptr FS:[0x0],ESP */
    {   /* 00757ee5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757ee6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757ee7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757ee8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757ee9 PUSH 0xb48d00 */
        uint32_t v_ = 0xb48d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00757eee MOV EBX,ECX */
    {   /* 00757ef0 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x757ef6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757ef0u; recomp_jump(c, 0x757ef6u); return;
}
__attribute__((noinline)) void fn_00757ef6(X86 *RECOMP_CTX c) {
    {   /* 00757ef6 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x757efcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757ef6u; recomp_jump(c, 0x757efcu); return;
}
__attribute__((noinline)) void fn_00757efc(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb48d7cu);  /* 00757efc MOV ESI,dword ptr [0xb48d7c] */
    {   /* 00757f02 INC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757f03 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xb48d78u, (uint32_t)(c->r[0]));  /* 00757f05 MOV dword ptr [0xb48d78],EAX */
    wr32(0xb48d7cu, (uint32_t)(c->r[6]));  /* 00757f0a MOV dword ptr [0xb48d7c],ESI */
    {   /* 00757f10 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757f15u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x757f10u; recomp_jump(c, 0x757f15u); return;
}
__attribute__((noinline)) void fn_00757f15(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00757f15 MOV ESI,EAX */
    {   /* 00757f17 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 00757f1a MOV dword ptr [ESP + 0xc],ESI */
    {   /* 00757f1e XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757f20 CMP ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 00757f22 MOV dword ptr [ESP + 0x18],EDI */
    if (c->eflags_zf) { c->eip = 0x757f26u; recomp_jump(c, 0x757f5bu); return; }  /* 00757f26 JE 0x757f5b */
    c->eip = 0x757f26u; recomp_jump(c, 0x757f28u); return;
}
__attribute__((noinline)) void fn_00757f28(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00757f28 MOV ECX,ESI */
    {   /* 00757f2a CALL 0x72acc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x757f2fu);
        recomp_call(c, 0x72acc0u);
    }
    c->eip = 0x757f2au; recomp_jump(c, 0x757f2fu); return;
}
__attribute__((noinline)) void fn_00757f2f(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa11a0cu));  /* 00757f2f MOV dword ptr [ESI],0xa11a0c */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 00757f35 MOV dword ptr [ESI + 0xc],EDI */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[7]));  /* 00757f38 MOV dword ptr [ESI + 0x10],EDI */
    {   /* 00757f3b INC dword ptr [0xb492e8] */
        uint32_t ad_ = 0xb492e8u;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa11f84u));  /* 00757f41 MOV dword ptr [ESI],0xa11f84 */
    {   /* 00757f47 INC dword ptr [0xb49808] */
        uint32_t ad_ = 0xb49808u;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa12024u));  /* 00757f4d MOV dword ptr [ESI],0xa12024 */
    {   /* 00757f53 INC dword ptr [0xb49814] */
        uint32_t ad_ = 0xb49814u;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757f59u; recomp_jump(c, 0x757f5du); return;  /* 00757f59 JMP 0x757f5d */
}
__attribute__((noinline)) void fn_00757f5b(X86 *RECOMP_CTX c) {
    {   /* 00757f5b XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x757f5bu; recomp_jump(c, 0x757f5du); return;
}
__attribute__((noinline)) void fn_00757f5d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00757f5d MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[3]);  /* 00757f61 MOV EAX,dword ptr [EBX] */
    {   /* 00757f63 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757f64 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00757f65 MOV ECX,EBX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 00757f67 MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 00757f6f CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x757f75u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757f6fu; recomp_jump(c, 0x757f75u); return;
}
__attribute__((noinline)) void fn_00757f75(X86 *RECOMP_CTX c) {
    {   /* 00757f75 DEC dword ptr [0xb48d7c] */
        uint32_t ad_ = 0xb48d7cu;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x757f7bu; recomp_jump(c, 0x757f83u); return; }  /* 00757f7b JNE 0x757f83 */
    c->eip = 0x757f7bu; recomp_jump(c, 0x757f7du); return;
}
__attribute__((noinline)) void fn_00757f7d(X86 *RECOMP_CTX c) {
    wr32(0xb48d78u, (uint32_t)(c->r[7]));  /* 00757f7d MOV dword ptr [0xb48d78],EDI */
    c->eip = 0x757f7du; recomp_jump(c, 0x757f83u); return;
}
__attribute__((noinline)) void fn_00757f83(X86 *RECOMP_CTX c) {
    {   /* 00757f83 PUSH 0xb48d00 */
        uint32_t v_ = 0xb48d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757f88 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x757f8eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757f88u; recomp_jump(c, 0x757f8eu); return;
}
__attribute__((noinline)) void fn_00757f8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00757f8e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00757f92 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 00757f93 MOV EAX,ESI */
    {   /* 00757f95 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00757f96 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00757f97 MOV dword ptr FS:[0x0],ECX */
    {   /* 00757f9e ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00757fa1 RET 0x4 */
}
__attribute__((noinline)) void fn_00757fb0(X86 *RECOMP_CTX c) {
    {   /* 00757fb0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757fb1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00757fb2 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 00757fb4 MOV EAX,dword ptr [ESI] */
    c->r[1] = (c->r[4] + 0x7u);  /* 00757fb6 LEA ECX,dword ptr [ESP + 0x7] */
    {   /* 00757fba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757fbb MOV ECX,ESI */
    {   /* 00757fbd CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x757fc0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x757fbdu; recomp_jump(c, 0x757fc0u); return;
}
__attribute__((noinline)) void fn_00757fc0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00757fc0 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00757fc4 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00757fc8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757fc9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00757fca MOV ECX,ESI */
    {   /* 00757fcc CALL 0x757b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x757fd1u);
        recomp_call(c, 0x757b50u);
    }
    c->eip = 0x757fccu; recomp_jump(c, 0x757fd1u); return;
}
__attribute__((noinline)) void fn_00757fd1(X86 *RECOMP_CTX c) {
    {   /* 00757fd1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00757fd2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00757fd3 RET 0x8 */
}
__attribute__((noinline)) void fn_00757fe0(X86 *RECOMP_CTX c) {
    {   /* 00757fe0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00757fe1 MOV EBP,ESP */
    {   /* 00757fe3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00757fe6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757fe8 PUSH 0x98a131 */
        uint32_t v_ = 0x98a131u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00757fed MOV EAX,dword ptr FS:[0x0] */
    {   /* 00757ff3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00757ff4 MOV dword ptr FS:[0x0],ESP */
    {   /* 00757ffb SUB ESP,0x18 */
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
    {   /* 00757ffe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00757fff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00758000 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 00758001 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 00758004 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 00758006 MOV dword ptr [ESP + 0x14],ECX */
    if (c->eflags_zf) { c->eip = 0x75800au; recomp_jump(c, 0x75812du); return; }  /* 0075800a JE 0x75812d */
    c->eip = 0x75800au; recomp_jump(c, 0x758010u); return;
}
__attribute__((noinline)) void fn_00758010(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 00758010 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 00758016 MOV EAX,dword ptr [ECX] */
    {   /* 00758018 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075801a PUSH 0x70 */
        uint32_t v_ = 0x70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075801c CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x75801fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75801cu; recomp_jump(c, 0x75801fu); return;
}
__attribute__((noinline)) void fn_0075801f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0075801f MOV ESI,EAX */
    wr16((c->r[6] + 0x4u), (uint16_t)(0x70u));  /* 00758021 MOV word ptr [ESI + 0x4],0x70 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 00758027 MOV dword ptr [ESP + 0x18],ESI */
    {   /* 0075802b ADD EDI,0x10 */
        uint32_t a_ = c->r[7], b_ = 0x10u;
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
    {   /* 0075802e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075802f MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 00758031 MOV dword ptr [ESP + 0x30],0x0 */
    {   /* 00758039 CALL 0x7d6bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x75803eu);
        recomp_call(c, 0x7d6bb0u);
    }
    c->eip = 0x758039u; recomp_jump(c, 0x75803eu); return;
}
__attribute__((noinline)) void fn_0075803e(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa40af4u));  /* 0075803e MOV dword ptr [ESI],0xa40af4 */
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 00758044 MOV ECX,dword ptr [EDI + 0x20] */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[1]));  /* 00758047 MOV dword ptr [ESI + 0x60],ECX */
    c->r[1] = rd32(0xb49468u);  /* 0075804a MOV ECX,dword ptr [0xb49468] */
    c->r[2] = rd32(c->r[1]);  /* 00758050 MOV EDX,dword ptr [ECX] */
    {   /* 00758052 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00758054 OR EDI,0xffffffff */
        uint32_t r_ = (c->r[7] | 0xffffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00758057 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 00758059 MOV dword ptr [ESP + 0x34],EDI */
    {   /* 0075805d CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x758060u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75805du; recomp_jump(c, 0x758060u); return;
}
__attribute__((noinline)) void fn_00758060(X86 *RECOMP_CTX c) {
    wr16((c->r[0] + 0x4u), (uint16_t)(0x18u));  /* 00758060 MOV word ptr [EAX + 0x4],0x18 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00758066 MOV dword ptr [ESP + 0x18],EAX */
    c->r[1] = rd32(0xad12c4u);  /* 0075806a MOV ECX,dword ptr [0xad12c4] */
    {   /* 00758070 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00758071 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00758072 MOV ECX,EAX */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x1u));  /* 00758074 MOV dword ptr [ESP + 0x34],0x1 */
    {   /* 0075807c CALL 0x7d7620 */
        c->r[4] -= 4; wr32(c->r[4], 0x758081u);
        recomp_call(c, 0x7d7620u);
    }
    c->eip = 0x75807cu; recomp_jump(c, 0x758081u); return;
}
__attribute__((noinline)) void fn_00758081(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 00758081 MOV ECX,dword ptr [0xb49468] */
    c->r[2] = rd32(c->r[1]);  /* 00758087 MOV EDX,dword ptr [ECX] */
    {   /* 00758089 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075808b PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0075808d MOV EBX,EAX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 0075808f MOV dword ptr [ESP + 0x34],EDI */
    {   /* 00758093 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x758096u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x758093u; recomp_jump(c, 0x758096u); return;
}
__attribute__((noinline)) void fn_00758096(X86 *RECOMP_CTX c) {
    wr16((c->r[0] + 0x4u), (uint16_t)(0x14u));  /* 00758096 MOV word ptr [EAX + 0x4],0x14 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0075809c MOV dword ptr [ESP + 0x18],EAX */
    {   /* 007580a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[4];  /* 007580a1 MOV ECX,ESP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[4]));  /* 007580a3 MOV dword ptr [ESP + 0x20],ESP */
    wr8(c->r[1], (uint8_t)(0x1u));  /* 007580a7 MOV byte ptr [ECX],0x1 */
    {   /* 007580aa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 007580ab MOV ECX,EAX */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x2u));  /* 007580ad MOV dword ptr [ESP + 0x34],0x2 */
    {   /* 007580b5 CALL 0x7d6fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7580bau);
        recomp_call(c, 0x7d6fa0u);
    }
    c->eip = 0x7580b5u; recomp_jump(c, 0x7580bau); return;
}
__attribute__((noinline)) void fn_007580ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007580ba MOV ECX,dword ptr [ESP + 0x14] */
    c->r[7] = c->r[0];  /* 007580be MOV EDI,EAX */
    wr8((c->r[7] + 0x10u), (uint8_t)(0x0u));  /* 007580c0 MOV byte ptr [EDI + 0x10],0x0 */
    c->r[0] = rd32(c->r[1]);  /* 007580c4 MOV EAX,dword ptr [ECX] */
    {   /* 007580c6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 007580c7 MOV dword ptr [ESP + 0x30],0xffffffff */
    {   /* 007580cf CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7580d2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7580cfu; recomp_jump(c, 0x7580d2u); return;
}
__attribute__((noinline)) void fn_007580d2(X86 *RECOMP_CTX c) {
    {   /* 007580d2 CMP word ptr [EDI + 0x4],0x0 */
        uint32_t ad_ = (c->r[7] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x7580d7u; recomp_jump(c, 0x7580ecu); return; }  /* 007580d7 JE 0x7580ec */
    c->eip = 0x7580d7u; recomp_jump(c, 0x7580d9u); return;
}
__attribute__((noinline)) void fn_007580d9(X86 *RECOMP_CTX c) {
    {   /* 007580d9 DEC word ptr [EDI + 0x6] */
        uint32_t ad_ = (c->r[7] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007580dd CMP word ptr [EDI + 0x6],0x0 */
        uint32_t ad_ = (c->r[7] + 0x6u);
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
    if (!c->eflags_zf) { c->eip = 0x7580e2u; recomp_jump(c, 0x7580ecu); return; }  /* 007580e2 JNE 0x7580ec */
    c->eip = 0x7580e2u; recomp_jump(c, 0x7580e4u); return;
}
__attribute__((noinline)) void fn_007580e4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 007580e4 MOV EDX,dword ptr [EDI] */
    {   /* 007580e6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007580e8 MOV ECX,EDI */
    {   /* 007580ea CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7580ecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7580eau; recomp_jump(c, 0x7580ecu); return;
}
__attribute__((noinline)) void fn_007580ec(X86 *RECOMP_CTX c) {
    {   /* 007580ec CMP word ptr [EBX + 0x4],0x0 */
        uint32_t ad_ = (c->r[3] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x7580f1u; recomp_jump(c, 0x758106u); return; }  /* 007580f1 JE 0x758106 */
    c->eip = 0x7580f1u; recomp_jump(c, 0x7580f3u); return;
}
__attribute__((noinline)) void fn_007580f3(X86 *RECOMP_CTX c) {
    {   /* 007580f3 DEC word ptr [EBX + 0x6] */
        uint32_t ad_ = (c->r[3] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007580f7 CMP word ptr [EBX + 0x6],0x0 */
        uint32_t ad_ = (c->r[3] + 0x6u);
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
    if (!c->eflags_zf) { c->eip = 0x7580fcu; recomp_jump(c, 0x758106u); return; }  /* 007580fc JNE 0x758106 */
    c->eip = 0x7580fcu; recomp_jump(c, 0x7580feu); return;
}
__attribute__((noinline)) void fn_007580fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 007580fe MOV EAX,dword ptr [EBX] */
    {   /* 00758100 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00758102 MOV ECX,EBX */
    {   /* 00758104 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x758106u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x758104u; recomp_jump(c, 0x758106u); return;
}
__attribute__((noinline)) void fn_00758106(X86 *RECOMP_CTX c) {
    {   /* 00758106 CMP word ptr [ESI + 0x4],0x0 */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x75810bu; recomp_jump(c, 0x758120u); return; }  /* 0075810b JE 0x758120 */
    c->eip = 0x75810bu; recomp_jump(c, 0x75810du); return;
}
__attribute__((noinline)) void fn_0075810d(X86 *RECOMP_CTX c) {
    {   /* 0075810d DEC word ptr [ESI + 0x6] */
        uint32_t ad_ = (c->r[6] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00758111 CMP word ptr [ESI + 0x6],0x0 */
        uint32_t ad_ = (c->r[6] + 0x6u);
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
    if (!c->eflags_zf) { c->eip = 0x758116u; recomp_jump(c, 0x758120u); return; }  /* 00758116 JNE 0x758120 */
    c->eip = 0x758116u; recomp_jump(c, 0x758118u); return;
}
__attribute__((noinline)) void fn_00758118(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00758118 MOV EDX,dword ptr [ESI] */
    {   /* 0075811a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075811c MOV ECX,ESI */
    {   /* 0075811e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x758120u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75811eu; recomp_jump(c, 0x758120u); return;
}
__attribute__((noinline)) void fn_00758120(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00758120 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 00758124 MOV EDX,dword ptr [EBP + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 00758127 MOV EAX,dword ptr [ECX] */
    {   /* 00758129 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075812a CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x75812du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x75812au; recomp_jump(c, 0x75812du); return;
}
__attribute__((noinline)) void fn_0075812d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0075812d MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 00758131 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00758132 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00758133 MOV dword ptr FS:[0x0],ECX */
    {   /* 0075813a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0075813b MOV ESP,EBP */
    {   /* 0075813d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0075813e RET 0x4 */
}
__attribute__((noinline)) void fn_00758150(X86 *RECOMP_CTX c) {
    c->eip = 0x758150u; recomp_jump(c, 0x734050u); return;  /* 00758150 JMP 0x734050 */
}
__attribute__((noinline)) void fn_00758160(X86 *RECOMP_CTX c) {
    {   /* 00758160 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00758161 MOV EBP,ESP */
    {   /* 00758163 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00758166 SUB ESP,0x84 */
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
    c->r[0] = rd32(0xad3404u);  /* 0075816c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[0]));  /* 00758171 MOV dword ptr [ESP + 0x80],EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00758178 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0075817b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075817c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0075817d MOV ESI,ECX */
    c->r[1] = rd32(c->r[0]);  /* 0075817f MOV ECX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00758181 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00758184 DEC EAX */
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
    {   /* 00758185 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 00758186 MOV EDI,dword ptr [EBP + 0xc] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 00758189 MOV dword ptr [ESP + 0x20],ECX */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0075818d MOV dword ptr [ESP + 0x40],0x0 */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x3f800000u));  /* 00758195 MOV dword ptr [ESP + 0x44],0x3f800000 */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x0u));  /* 0075819d MOV dword ptr [ESP + 0x48],0x0 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x7f7fffffu));  /* 007581a5 MOV dword ptr [ESP + 0x4c],0x7f7fffff */
    if (c->eflags_sf) { c->eip = 0x7581adu; recomp_jump(c, 0x7583b5u); return; }  /* 007581ad JS 0x7583b5 */
    c->eip = 0x7581adu; recomp_jump(c, 0x7581b3u); return;
}
__attribute__((noinline)) void fn_007581b3(X86 *RECOMP_CTX c) {
    {   /* 007581b3 INC EAX */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 007581b4 MOV dword ptr [ESP + 0x2c],EAX */
    c->eip = 0x7581b8u; recomp_jump(c, 0x7581c0u); return;  /* 007581b8 JMP 0x7581c0 */
}
__attribute__((noinline)) void fn_007581c0(X86 *RECOMP_CTX c) {
    {   /* 007581c0 MOVAPS XMM0,xmmword ptr [ESP + 0x40] */
        uint32_t s0_ = rd32((c->r[4] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 007581c5 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 007581c9 MOVAPS xmmword ptr [EDI],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[7] + 0u, s0_);
        wr32(c->r[7] + 4u, s1_);
        wr32(c->r[7] + 8u, s2_);
        wr32(c->r[7] + 12u, s3_);
    }
    {   /* 007581cc MOVAPS XMM0,xmmword ptr [EDX] */
        uint32_t s0_ = rd32(c->r[2] + 0u);
        uint32_t s1_ = rd32(c->r[2] + 4u);
        uint32_t s2_ = rd32(c->r[2] + 8u);
        uint32_t s3_ = rd32(c->r[2] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007581cf MOVAPS XMM1,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007581d3 MOVAPS XMM3,xmmword ptr [ESI + 0x40] */
        uint32_t s0_ = rd32((c->r[6] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x40u) + 12u);
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007581d7 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007581da MULPS XMM2,XMM1 */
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
    {   /* 007581dd ADDPS XMM0,XMM3 */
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
    {   /* 007581e0 MOVAPS xmmword ptr [ESP + 0x50],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    {   /* 007581e5 MOVAPS XMM2,xmmword ptr [0xa40b20] */
        uint32_t s0_ = rd32(0xa40b20u + 0u);
        uint32_t s1_ = rd32(0xa40b20u + 4u);
        uint32_t s2_ = rd32(0xa40b20u + 8u);
        uint32_t s3_ = rd32(0xa40b20u + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007581ec MULPS XMM0,XMM1 */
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
    {   /* 007581ef ADDPS XMM0,XMM2 */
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
    {   /* 007581f2 MOVAPS xmmword ptr [ESP + 0x60],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x60u) + 0u, s0_);
        wr32((c->r[4] + 0x60u) + 4u, s1_);
        wr32((c->r[4] + 0x60u) + 8u, s2_);
        wr32((c->r[4] + 0x60u) + 12u, s3_);
    }
    c->r[0] = rd32((c->r[4] + 0x60u));  /* 007581f7 MOV EAX,dword ptr [ESP + 0x60] */
    c->r[1] = rd32((c->r[4] + 0x68u));  /* 007581fb MOV ECX,dword ptr [ESP + 0x68] */
    c->r[0] = shr32_f(c, c->r[0], 0x6u);  /* 007581ff SHR EAX,0x6 */
    c->r[1] = shr32_f(c, c->r[1], 0x6u);  /* 00758202 SHR ECX,0x6 */
    c->r[3] = (uint32_t)((uint16_t)c->r[0]);  /* 00758205 MOVZX EBX,AX */
    c->r[0] = (uint32_t)((uint16_t)c->r[1]);  /* 00758208 MOVZX EAX,CX */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0075820b MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0075820e DEC ECX */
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
    {   /* 0075820f CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 00758211 MOV dword ptr [ESP + 0x14],EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00758215 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x758219u; recomp_jump(c, 0x758398u); return; }  /* 00758219 JGE 0x758398 */
    c->eip = 0x758219u; recomp_jump(c, 0x75821fu); return;
}
__attribute__((noinline)) void fn_0075821f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 0075821f MOV EDX,dword ptr [ESI + 0x10] */
    {   /* 00758222 DEC EDX */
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
    {   /* 00758223 CMP EAX,EDX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x758225u; recomp_jump(c, 0x758398u); return; }  /* 00758225 JGE 0x758398 */
    c->eip = 0x758225u; recomp_jump(c, 0x75822bu); return;
}
__attribute__((noinline)) void fn_0075822b(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0075822b FILD dword ptr [ESP + 0x14] */
    c->r[1] = (c->r[3] + 0x1u);  /* 0075822f LEA ECX,dword ptr [EBX + 0x1] */
    {   /* 00758232 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 00758233 MOV dword ptr [ESP + 0x3c],ECX */
    {   /* 00758237 FSUBR float ptr [ESP + 0x54] */
        double v_ = (double)rdf32((c->r[4] + 0x54u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 0075823b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075823c MOV ECX,ESI */
    {   /* 0075823e FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 00758242 FILD dword ptr [ESP + 0x20] */
    {   /* 00758246 FSUBR float ptr [ESP + 0x60] */
        double v_ = (double)rdf32((c->r[4] + 0x60u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 0075824a FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075824e CALL 0x7584a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x758253u);
        recomp_call(c, 0x7584a0u);
    }
    c->eip = 0x75824eu; recomp_jump(c, 0x758253u); return;
}
__attribute__((noinline)) void fn_00758253(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00758253 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00758257 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075825b INC EAX */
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
    {   /* 0075825c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075825d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075825e MOV ECX,ESI */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 00758260 MOV dword ptr [ESP + 0x38],EAX */
    {   /* 00758264 CALL 0x7584a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x758269u);
        recomp_call(c, 0x7584a0u);
    }
    c->eip = 0x758264u; recomp_jump(c, 0x758269u); return;
}
__attribute__((noinline)) void fn_00758269(X86 *RECOMP_CTX c) {
    {   /* 00758269 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00758275 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0075827b FNSTSW AX */
    {   /* 0075827d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x758280u; recomp_jump(c, 0x7582c7u); return; }  /* 00758280 JNE 0x7582c7 */
    c->eip = 0x758280u; recomp_jump(c, 0x758282u); return;
}
__attribute__((noinline)) void fn_00758282(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00758282 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 00758286 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 0075828a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075828b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075828c MOV ECX,ESI */
    {   /* 0075828e CALL 0x7584a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x758293u);
        recomp_call(c, 0x7584a0u);
    }
    c->eip = 0x75828eu; recomp_jump(c, 0x758293u); return;
}
__attribute__((noinline)) void fn_00758293(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00758293 FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 00758297 FSUBR ST1 */
    {   /* 00758299 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0075829d FSUB float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007582a1 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 007582a5 FLD float ptr [ESP + 0x28] */
    {   /* 007582a9 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007582af FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007582bb FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 007582bd FADD float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 007582c1 FLD float ptr [ESP + 0x18] */
    c->eip = 0x7582c5u; recomp_jump(c, 0x7582fcu); return;  /* 007582c5 JMP 0x7582fc */
}
__attribute__((noinline)) void fn_007582c7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 007582c7 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 007582cb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007582cc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007582cd MOV ECX,ESI */
    {   /* 007582cf CALL 0x7584a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7582d4u);
        recomp_call(c, 0x7584a0u);
    }
    c->eip = 0x7582cfu; recomp_jump(c, 0x7582d4u); return;
}
__attribute__((noinline)) void fn_007582d4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 007582d4 FLD float ptr [ESP + 0x1c] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007582d8 FSUB ST1 */
    {   /* 007582da FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007582de FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007582e2 FSUB ST1 */
    wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));  /* 007582e4 FST float ptr [ESP + 0x14] */
    {   /* 007582e8 FMUL float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007582f4 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 007582f6 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 007582f8 FLD float ptr [ESP + 0x1c] */
    c->eip = 0x7582f8u; recomp_jump(c, 0x7582fcu); return;
}
__attribute__((noinline)) void fn_007582fc(X86 *RECOMP_CTX c) {
    fset(c, 0, -(ST(c, 0)));  /* 007582fc FCHS */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 007582fe MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00758302 FSTP float ptr [EDI] */
        wrf32(c->r[7], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x40400000u));  /* 00758304 MOV dword ptr [ESP + 0x34],0x40400000 */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0075830c FLD float ptr [ESP + 0x14] */
    fset(c, 0, -(ST(c, 0)));  /* 00758310 FCHS */
    {   /* 00758312 FSTP float ptr [EDI + 0x8] */
        wrf32((c->r[7] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00758315 MOVAPS XMM0,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00758319 MOVAPS XMM1,xmmword ptr [EDI] */
        uint32_t s0_ = rd32(c->r[7] + 0u);
        uint32_t s1_ = rd32(c->r[7] + 4u);
        uint32_t s2_ = rd32(c->r[7] + 8u);
        uint32_t s3_ = rd32(c->r[7] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 0075831c FLD float ptr [ESP + 0x54] */
    {   /* 00758320 MULPS XMM1,XMM0 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 00758323 FSUB ST1 */
    {   /* 00758325 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00758328 MULPS XMM0,XMM1 */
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
    {   /* 0075832b MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0075832e SHUFPS XMM2,XMM0,0x55 */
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
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 0));  /* 00758332 ADDSS XMM2,XMM0 */
    {   /* 00758336 MOVAPS XMM3,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00758339 SHUFPS XMM3,XMM0,0xaa */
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
    {   /* 0075833d MOVAPS XMM0,XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        uint32_t s2_ = c->xmm[3][2];
        uint32_t s3_ = c->xmm[3][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00758340 MOVSS XMM3,dword ptr [ESP + 0x34] */
        xmm_set_f32(c, 3, rdf32((c->r[4] + 0x34u)));
        c->xmm[3][1] = 0u;
        c->xmm[3][2] = 0u;
        c->xmm[3][3] = 0u;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) + xmm_f32(c, 2));  /* 00758346 ADDSS XMM0,XMM2 */
    {   /* 0075834a MOVAPS xmmword ptr [ESP + 0x70],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x70u) + 0u, s0_);
        wr32((c->r[4] + 0x70u) + 4u, s1_);
        wr32((c->r[4] + 0x70u) + 8u, s2_);
        wr32((c->r[4] + 0x70u) + 12u, s3_);
    }
    {   /* 0075834f RSQRTSS XMM2,XMM0 */
        float b0_ = sse_float(c->xmm[0][0]);
        c->xmm[2][0] = sse_float_bits(1.0f / recomp_sse_sqrtf(b0_));
    }
    wrf32((c->r[4] + 0x70u), xmm_f32(c, 2));  /* 00758353 MOVSS dword ptr [ESP + 0x70],XMM2 */
    {   /* 00758359 MOVAPS XMM2,xmmword ptr [ESP + 0x70] */
        uint32_t s0_ = rd32((c->r[4] + 0x70u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x70u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x70u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x70u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 0075835e MULSS XMM0,XMM2 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 00758362 MULSS XMM0,XMM2 */
    xmm_set_f32(c, 3, xmm_f32(c, 3) - xmm_f32(c, 0));  /* 00758366 SUBSS XMM3,XMM0 */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3f000000u));  /* 0075836a MOV dword ptr [ESP + 0x3c],0x3f000000 */
    {   /* 00758372 MOVSS XMM0,dword ptr [ESP + 0x3c] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x3cu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 2));  /* 00758378 MULSS XMM0,XMM2 */
    xmm_set_f32(c, 0, xmm_f32(c, 0) * xmm_f32(c, 3));  /* 0075837c MULSS XMM0,XMM3 */
    {   /* 00758380 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00758383 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 00758387 MULPS XMM2,XMM1 */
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
    {   /* 0075838a MOVAPS xmmword ptr [EDI],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32(c->r[7] + 0u, s0_);
        wr32(c->r[7] + 4u, s1_);
        wr32(c->r[7] + 8u, s2_);
        wr32(c->r[7] + 12u, s3_);
    }
    {   /* 0075838d FMUL float ptr [ESI + 0x24] */
        double v_ = (double)rdf32((c->r[6] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00758390 FSUB float ptr [EAX + 0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00758393 FSTP float ptr [EDI + 0xc] */
        wrf32((c->r[7] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00758396 FSTP ST0 */
    c->eip = 0x758396u; recomp_jump(c, 0x758398u); return;
}
__attribute__((noinline)) void fn_00758398(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00758398 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0075839c MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 007583a0 ADD ECX,0x10 */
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
    {   /* 007583a3 ADD EDI,0x10 */
        uint32_t a_ = c->r[7], b_ = 0x10u;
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
    {   /* 007583a6 DEC EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 007583a7 MOV dword ptr [ESP + 0x20],ECX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 007583ab MOV dword ptr [ESP + 0x2c],EAX */
    if (!c->eflags_zf) { c->eip = 0x7583afu; recomp_jump(c, 0x7581c0u); return; }  /* 007583af JNE 0x7581c0 */
    c->eip = 0x7583afu; recomp_jump(c, 0x7583b5u); return;
}
__attribute__((noinline)) void fn_007583b5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8cu));  /* 007583b5 MOV ECX,dword ptr [ESP + 0x8c] */
    {   /* 007583bc CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x7583c1u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x7583bcu; recomp_jump(c, 0x7583c1u); return;
}
__attribute__((noinline)) void fn_007583c1(X86 *RECOMP_CTX c) {
    {   /* 007583c1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007583c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007583c3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007583c4 MOV ESP,EBP */
    {   /* 007583c6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007583c7 RET 0x8 */
}
__attribute__((noinline)) void fn_007583d0(X86 *RECOMP_CTX c) {
    {   /* 007583d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007583d1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007583d2 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 007583d4 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 007583d7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007583d9 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x7583dbu; recomp_jump(c, 0x75843cu); return; }  /* 007583db JNE 0x75843c */
    c->eip = 0x7583dbu; recomp_jump(c, 0x7583ddu); return;
}
__attribute__((noinline)) void fn_007583dd(X86 *RECOMP_CTX c) {
    {   /* 007583dd PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007583df CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7583e4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7583dfu; recomp_jump(c, 0x7583e4u); return;
}
__attribute__((noinline)) void fn_007583e4(X86 *RECOMP_CTX c) {
    {   /* 007583e4 ADD ESP,0x4 */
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
    {   /* 007583e7 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x7583e9u; recomp_jump(c, 0x75841bu); return; }  /* 007583e9 JE 0x75841b */
    c->eip = 0x7583e9u; recomp_jump(c, 0x7583ebu); return;
}
__attribute__((noinline)) void fn_007583eb(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 007583eb MOV dword ptr [EAX],EBX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 007583ed MOV dword ptr [EAX + 0x4],EBX */
    c->r[1] = 0x3f800000u;  /* 007583f0 MOV ECX,0x3f800000 */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 007583f5 MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 007583f8 MOV dword ptr [EAX + 0x14],ECX */
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[1]));  /* 007583fb MOV dword ptr [EAX + 0x18],ECX */
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[3]));  /* 007583fe MOV dword ptr [EAX + 0x1c],EBX */
    c->r[1] = 0x2u;  /* 00758401 MOV ECX,0x2 */
    wr32((c->r[0] + 0x20u), (uint32_t)(c->r[1]));  /* 00758406 MOV dword ptr [EAX + 0x20],ECX */
    wr32((c->r[0] + 0x24u), (uint32_t)(c->r[1]));  /* 00758409 MOV dword ptr [EAX + 0x24],ECX */
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[3]));  /* 0075840c MOV dword ptr [EAX + 0x28],EBX */
    wr32((c->r[0] + 0x2cu), (uint32_t)(0xbf800000u));  /* 0075840f MOV dword ptr [EAX + 0x2c],0xbf800000 */
    wr32((c->r[0] + 0x30u), (uint32_t)(c->r[3]));  /* 00758416 MOV dword ptr [EAX + 0x30],EBX */
    c->eip = 0x758419u; recomp_jump(c, 0x75841du); return;  /* 00758419 JMP 0x75841d */
}
__attribute__((noinline)) void fn_0075841b(X86 *RECOMP_CTX c) {
    {   /* 0075841b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x75841bu; recomp_jump(c, 0x75841du); return;
}
__attribute__((noinline)) void fn_0075841d(X86 *RECOMP_CTX c) {
    {   /* 0075841d CMP dword ptr [ESI + 0x8],EBX */
        uint32_t ad_ = (c->r[6] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 00758420 MOV dword ptr [ESI + 0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x758423u; recomp_jump(c, 0x75842du); return; }  /* 00758423 JE 0x75842d */
    c->eip = 0x758423u; recomp_jump(c, 0x758425u); return;
}
__attribute__((noinline)) void fn_00758425(X86 *RECOMP_CTX c) {
    {   /* 00758425 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00758426 MOV ECX,ESI */
    {   /* 00758428 CALL 0x757e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x75842du);
        recomp_call(c, 0x757e70u);
    }
    c->eip = 0x758428u; recomp_jump(c, 0x75842du); return;
}
__attribute__((noinline)) void fn_0075842d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0075842d MOV EAX,dword ptr [ESP + 0xc] */
    wr8(c->r[0], (uint8_t)(0x1u));  /* 00758431 MOV byte ptr [EAX],0x1 */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00758434 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00758437 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00758438 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00758439 RET 0x4 */
}
__attribute__((noinline)) void fn_0075843c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0075843c MOV ECX,dword ptr [ESP + 0xc] */
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[3]));  /* 00758440 MOV byte ptr [ECX],BL */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00758442 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00758445 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00758446 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00758447 RET 0x4 */
}
__attribute__((noinline)) void fn_00758450(X86 *RECOMP_CTX c) {
    {   /* 00758450 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00758451 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 00758455 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00758456 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00758457 CALL 0x757d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x75845cu);
        recomp_call(c, 0x757d80u);
    }
    c->eip = 0x758457u; recomp_jump(c, 0x75845cu); return;
}
__attribute__((noinline)) void fn_0075845c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49818u);  /* 0075845c MOV EAX,dword ptr [0xb49818] */
    {   /* 00758461 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00758462 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x758467u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x758462u; recomp_jump(c, 0x758467u); return;
}
__attribute__((noinline)) void fn_00758467(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00758467 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0075846b MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0075846f ADD ESP,0x4 */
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
    {   /* 00758472 CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00758474 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_cf) { c->eip = 0x758478u; recomp_jump(c, 0x758488u); return; }  /* 00758478 JB 0x758488 */
    c->eip = 0x758478u; recomp_jump(c, 0x75847au); return;
}
__attribute__((noinline)) void fn_0075847a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0075847a MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0075847e ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 00758480 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00758481 MOV ECX,ESI */
    {   /* 00758483 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x758488u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x758483u; recomp_jump(c, 0x758488u); return;
}
__attribute__((noinline)) void fn_00758488(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 00758488 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0075848c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075848d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0075848e MOV ECX,ESI */
    {   /* 00758490 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x758495u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x758490u; recomp_jump(c, 0x758495u); return;
}
__attribute__((noinline)) void fn_00758495(X86 *RECOMP_CTX c) {
    {   /* 00758495 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00758496 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00758497 RET 0x4 */
}
__attribute__((noinline)) void fn_007584a0(X86 *RECOMP_CTX c) {
    {   /* 007584a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007584a1 MOV ESI,ECX */
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x10u)));  /* 007584a3 FILD dword ptr [ESI + 0x10] */
    {   /* 007584a6 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007584ac FISUB dword ptr [ESP + 0xc] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007584b0 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x7584b5u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x7584b0u; recomp_jump(c, 0x7584b5u); return;
}
__attribute__((noinline)) void fn_007584b5(X86 *RECOMP_CTX c) {
    c->r[0] = imul2_32_f(c, c->r[0], rd32((c->r[6] + 0xcu)));  /* 007584b5 IMUL EAX,dword ptr [ESI + 0xc] */
    {   /* 007584b9 ADD EAX,dword ptr [ESP + 0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x8u));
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
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 007584bd MOV ECX,dword ptr [ESI + 0x60] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 007584c0 LEA EAX,dword ptr [EAX + EAX*0x2] */
    {   /* 007584c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    fpush(c, (double)rdf32((c->r[1] + c->r[0] * 4u + 0x8u)));  /* 007584c4 FLD float ptr [ECX + EAX*0x4 + 0x8] */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007584c8 RET 0x8 */
}
__attribute__((noinline)) void fn_007584d0(X86 *RECOMP_CTX c) {
    {   /* 007584d0 SUB ESP,0x8 */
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
    {   /* 007584d3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x20u));  /* 007584d4 MOV ESI,dword ptr [ECX + 0x20] */
    {   /* 007584d7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7584d9u; recomp_jump(c, 0x758545u); return; }  /* 007584d9 JE 0x758545 */
    c->eip = 0x7584d9u; recomp_jump(c, 0x7584dbu); return;
}
__attribute__((noinline)) void fn_007584db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 007584db MOV EAX,dword ptr [ECX + 0x10] */
    {   /* 007584de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(0x7f7fffffu));  /* 007584e0 MOV dword ptr [ESP + 0x8],0x7f7fffff */
    wr32((c->r[4] + 0x4u), (uint32_t)(0xff7fffffu));  /* 007584e8 MOV dword ptr [ESP + 0x4],0xff7fffff */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7584f0u; recomp_jump(c, 0x758537u); return; }  /* 007584f0 JLE 0x758537 */
    c->eip = 0x7584f0u; recomp_jump(c, 0x7584f2u); return;
}
__attribute__((noinline)) void fn_007584f2(X86 *RECOMP_CTX c) {
    {   /* 007584f2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007584f3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x14u));  /* 007584f4 MOV EDI,dword ptr [ECX + 0x14] */
    c->r[3] = c->r[0];  /* 007584f7 MOV EBX,EAX */
    c->r[4] = c->r[4];  /* 007584f9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x7584f9u; recomp_jump(c, 0x758500u); return;
}
__attribute__((noinline)) void fn_00758500(X86 *RECOMP_CTX c) {
    {   /* 00758500 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x758502u; recomp_jump(c, 0x758532u); return; }  /* 00758502 JLE 0x758532 */
    c->eip = 0x758502u; recomp_jump(c, 0x758504u); return;
}
__attribute__((noinline)) void fn_00758504(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 00758504 MOV EDX,dword ptr [ECX + 0x14] */
    c->eip = 0x758504u; recomp_jump(c, 0x758507u); return;
}
__attribute__((noinline)) void fn_00758507(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x8u)));  /* 00758507 FLD float ptr [ESI + 0x8] */
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));  /* 0075850a FCOM float ptr [ESP + 0x10] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0075850e FNSTSW AX */
    {   /* 00758510 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x758513u; recomp_jump(c, 0x758519u); return; }  /* 00758513 JP 0x758519 */
    c->eip = 0x758513u; recomp_jump(c, 0x758515u); return;
}
__attribute__((noinline)) void fn_00758515(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 00758515 FST float ptr [ESP + 0x10] */
    c->eip = 0x758515u; recomp_jump(c, 0x758519u); return;
}
__attribute__((noinline)) void fn_00758519(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));  /* 00758519 FCOM float ptr [ESP + 0xc] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0075851d FNSTSW AX */
    {   /* 0075851f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x758522u; recomp_jump(c, 0x75852au); return; }  /* 00758522 JNE 0x75852a */
    c->eip = 0x758522u; recomp_jump(c, 0x758524u); return;
}
__attribute__((noinline)) void fn_00758524(X86 *RECOMP_CTX c) {
    {   /* 00758524 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x758528u; recomp_jump(c, 0x75852cu); return;  /* 00758528 JMP 0x75852c */
}
__attribute__((noinline)) void fn_0075852a(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0075852a FSTP ST0 */
    c->eip = 0x75852au; recomp_jump(c, 0x75852cu); return;
}
__attribute__((noinline)) void fn_0075852c(X86 *RECOMP_CTX c) {
    {   /* 0075852c ADD ESI,0xc */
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
    {   /* 0075852f DEC EDX */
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
    if (!c->eflags_zf) { c->eip = 0x758530u; recomp_jump(c, 0x758507u); return; }  /* 00758530 JNE 0x758507 */
    c->eip = 0x758530u; recomp_jump(c, 0x758532u); return;
}
__attribute__((noinline)) void fn_00758532(X86 *RECOMP_CTX c) {
    {   /* 00758532 DEC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x758533u; recomp_jump(c, 0x758500u); return; }  /* 00758533 JNE 0x758500 */
    c->eip = 0x758533u; recomp_jump(c, 0x758535u); return;
}
__attribute__((noinline)) void fn_00758535(X86 *RECOMP_CTX c) {
    {   /* 00758535 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00758536 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x758536u; recomp_jump(c, 0x758537u); return;
}
__attribute__((noinline)) void fn_00758537(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00758537 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0075853b MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 0075853f MOV dword ptr [ECX + 0x1c],EAX */
    wr32((c->r[1] + 0x18u), (uint32_t)(c->r[2]));  /* 00758542 MOV dword ptr [ECX + 0x18],EDX */
    c->eip = 0x758542u; recomp_jump(c, 0x758545u); return;
}
__attribute__((noinline)) void fn_00758545(X86 *RECOMP_CTX c) {
    {   /* 00758545 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00758546 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00758549 RET */
}
__attribute__((noinline)) void fn_007585d0(X86 *RECOMP_CTX c) {
    {   /* 007585d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007585d1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 007585d3 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 007585d6 MOV EDX,dword ptr [ESI] */
    c->r[1] = (c->r[0] * 8u + 0x8u);  /* 007585d8 LEA ECX,dword ptr [EAX*0x8 + 0x8] */
    {   /* 007585df PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007585e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007585e2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007585e3 CALL 0x7590b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7585e8u);
        recomp_call(c, 0x7590b0u);
    }
    c->eip = 0x7585e3u; recomp_jump(c, 0x7585e8u); return;
}
__attribute__((noinline)) void fn_007585e8(X86 *RECOMP_CTX c) {
    {   /* 007585e8 ADD ESP,0xc */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 007585eb MOV dword ptr [ESI + 0x4],0x0 */
    {   /* 007585f2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007585f3 RET */
}
__attribute__((noinline)) void fn_00758600(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 00758600 MOV EDX,dword ptr [ECX + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00758603 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32(c->r[1]);  /* 00758607 MOV ECX,dword ptr [ECX] */
    {   /* 00758609 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    c->r[0] = rd32((c->r[1] + c->r[2] * 8u + 0x8u));  /* 0075860b MOV EAX,dword ptr [ECX + EDX*0x8 + 0x8] */
    c->r[2] = rd32((c->r[1] + c->r[2] * 8u + 0xcu));  /* 0075860f MOV EDX,dword ptr [ECX + EDX*0x8 + 0xc] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00758613 RET 0x4 */
}
__attribute__((noinline)) void fn_00758620(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 00758620 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00758623 MOV EDX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32(c->r[1]);  /* 00758627 MOV ECX,dword ptr [ECX] */
    {   /* 00758629 ADD EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0075862b MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + c->r[0] * 8u + 0x8u), (uint32_t)(c->r[2]));  /* 0075862f MOV dword ptr [ECX + EAX*0x8 + 0x8],EDX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 00758633 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + c->r[0] * 8u + 0xcu), (uint32_t)(c->r[2]));  /* 00758637 MOV dword ptr [ECX + EAX*0x8 + 0xc],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0075863b RET 0xc */
}
__attribute__((noinline)) void fn_00758640(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 00758640 MOV EDX,dword ptr [ECX + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00758643 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 00758647 CMP EAX,EDX */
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
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00758649 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((((c->eflags_zf || c->eflags_sf != c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 0075864d SETLE CL */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 00758650 MOV byte ptr [EAX],CL */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00758652 RET 0x8 */
}
__attribute__((noinline)) void fn_00758660(X86 *RECOMP_CTX c) {
    {   /* 00758660 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00758661 MOV ESI,ECX */
    c->r[1] = rd32(0xb49468u);  /* 00758663 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 00758669 MOV EAX,dword ptr [ECX] */
    {   /* 0075866b PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075866d PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00758672 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x758675u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x758672u; recomp_jump(c, 0x758675u); return;
}
__attribute__((noinline)) void fn_00758675(X86 *RECOMP_CTX c) {
    {   /* 00758675 PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075867a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075867c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0075867d MOV dword ptr [ESI],EAX */
    {   /* 0075867f CALL 0x7590b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x758684u);
        recomp_call(c, 0x7590b0u);
    }
    c->eip = 0x75867fu; recomp_jump(c, 0x758684u); return;
}
__attribute__((noinline)) void fn_00758684(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00758684 MOV ECX,dword ptr [ESI] */
    {   /* 00758686 PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075868b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0075868d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 0075868e MOV dword ptr [ESI + 0x4],0x0 */
    wr32((c->r[6] + 0x8u), (uint32_t)(0xfu));  /* 00758695 MOV dword ptr [ESI + 0x8],0xf */
    {   /* 0075869c CALL 0x7590b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7586a1u);
        recomp_call(c, 0x7590b0u);
    }
    c->eip = 0x75869cu; recomp_jump(c, 0x7586a1u); return;
}
__attribute__((noinline)) void fn_007586a1(X86 *RECOMP_CTX c) {
    {   /* 007586a1 ADD ESP,0x18 */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 007586a4 MOV dword ptr [ESI + 0x4],0x0 */
    c->r[0] = c->r[6];  /* 007586ab MOV EAX,ESI */
    {   /* 007586ad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007586ae RET */
}
__attribute__((noinline)) void fn_007586b0(X86 *RECOMP_CTX c) {
    {   /* 007586b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[1];  /* 007586b1 MOV EAX,ECX */
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 007586b3 MOV ESI,dword ptr [EAX + 0x8] */
    c->r[1] = rd32(0xb49468u);  /* 007586b6 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[0]);  /* 007586bc MOV EAX,dword ptr [EAX] */
    c->r[2] = rd32(c->r[1]);  /* 007586be MOV EDX,dword ptr [ECX] */
    {   /* 007586c0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[6] * 8u + 0x8u);  /* 007586c2 LEA ESI,dword ptr [ESI*0x8 + 0x8] */
    {   /* 007586c9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007586ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007586cb CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x7586ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7586cbu; recomp_jump(c, 0x7586ceu); return;
}
__attribute__((noinline)) void fn_007586ce(X86 *RECOMP_CTX c) {
    {   /* 007586ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007586cf RET */
}
__attribute__((noinline)) void fn_007586d0(X86 *RECOMP_CTX c) {
    {   /* 007586d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007586d1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007586d2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007586d3 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 007586d5 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 007586d8 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = shl32_f(c, c->r[1], 0x1u);  /* 007586db SHL ECX,0x1 */
    {   /* 007586dd CMP ECX,EAX */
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
    {   /* 007586df PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7586e0u; recomp_jump(c, 0x7586eeu); return; }  /* 007586e0 JLE 0x7586ee */
    c->eip = 0x7586e0u; recomp_jump(c, 0x7586e2u); return;
}
__attribute__((noinline)) void fn_007586e2(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + c->r[0] + 0x2u);  /* 007586e2 LEA EDX,dword ptr [EAX + EAX*0x1 + 0x2] */
    {   /* 007586e6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007586e7 MOV ECX,ESI */
    {   /* 007586e9 CALL 0x7588b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7586eeu);
        recomp_call(c, 0x7588b0u);
    }
    c->eip = 0x7586e9u; recomp_jump(c, 0x7586eeu); return;
}
__attribute__((noinline)) void fn_007586ee(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 007586ee MOV EDI,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 007586f2 MOV EDX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32(c->r[6]);  /* 007586f5 MOV ECX,dword ptr [ESI] */
    c->r[0] = c->r[7];  /* 007586f7 MOV EAX,EDI */
    c->r[0] = shr32_f(c, c->r[0], 0x4u);  /* 007586f9 SHR EAX,0x4 */
    c->r[0] = imul2_32_f(c, c->r[0], 0x9e3779b1u);  /* 007586fc IMUL EAX,EAX,0x9e3779b1 */
    {   /* 00758702 AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00758704 CMP dword ptr [ECX + EAX*0x4],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[0] * 4u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x758708u; recomp_jump(c, 0x758720u); return; }  /* 00758708 JE 0x758720 */
    c->eip = 0x758708u; recomp_jump(c, 0x75870au); return;
}
__attribute__((noinline)) void fn_0075870a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0075870a LEA EBX,dword ptr [EBX] */
    c->eip = 0x75870au; recomp_jump(c, 0x758710u); return;
}
__attribute__((noinline)) void fn_00758710(X86 *RECOMP_CTX c) {
    {   /* 00758710 CMP dword ptr [ECX + EAX*0x4],EDI */
        uint32_t ad_ = (c->r[1] + c->r[0] * 4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x758713u; recomp_jump(c, 0x758720u); return; }  /* 00758713 JE 0x758720 */
    c->eip = 0x758713u; recomp_jump(c, 0x758715u); return;
}
__attribute__((noinline)) void fn_00758715(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[6]);  /* 00758715 MOV EBX,dword ptr [ESI] */
    {   /* 00758717 INC EAX */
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
    {   /* 00758718 AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0075871a CMP dword ptr [EBX + EAX*0x4],0x0 */
        uint32_t ad_ = (c->r[3] + c->r[0] * 4u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75871eu; recomp_jump(c, 0x758710u); return; }  /* 0075871e JNE 0x758710 */
    c->eip = 0x75871eu; recomp_jump(c, 0x758720u); return;
}
__attribute__((noinline)) void fn_00758720(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[1] + c->r[0] * 4u));  /* 00758720 MOV EBP,dword ptr [ECX + EAX*0x4] */
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 00758723 MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 00758726 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00758728 CMP EBP,EDI */
        uint32_t a_ = c->r[5], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0075872a SETNE DL */
    {   /* 0075872d ADD EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0075872f MOV dword ptr [ESI + 0x4],EBX */
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(c->r[7]));  /* 00758732 MOV dword ptr [ECX + EAX*0x4],EDI */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 00758735 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 00758738 MOV EDX,dword ptr [ESI] */
    {   /* 0075873a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0075873b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0075873c ADD ECX,EAX */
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
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0075873e MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00758742 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32((c->r[2] + c->r[1] * 4u + 0x4u), (uint32_t)(c->r[0]));  /* 00758743 MOV dword ptr [EDX + ECX*0x4 + 0x4],EAX */
    {   /* 00758747 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00758748 RET 0x8 */
}
__attribute__((noinline)) void fn_00758750(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 00758750 MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 00758753 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 00758754 MOV ESI,dword ptr [ECX] */
    {   /* 00758756 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00758757 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[7];  /* 0075875b MOV EAX,EDI */
    c->r[0] = shr32_f(c, c->r[0], 0x4u);  /* 0075875d SHR EAX,0x4 */
    c->r[0] = imul2_32_f(c, c->r[0], 0x9e3779b1u);  /* 00758760 IMUL EAX,EAX,0x9e3779b1 */
    {   /* 00758766 AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + c->r[0] * 4u));  /* 00758768 MOV ECX,dword ptr [ESI + EAX*0x4] */
    {   /* 0075876b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x75876du; recomp_jump(c, 0x75877eu); return; }  /* 0075876d JE 0x75877e */
    c->eip = 0x75876du; recomp_jump(c, 0x75876fu); return;
}
__attribute__((noinline)) void fn_0075876f(X86 *RECOMP_CTX c) {
    ;  /* 0075876f NOP */
    c->eip = 0x75876fu; recomp_jump(c, 0x758770u); return;
}
__attribute__((noinline)) void fn_00758770(X86 *RECOMP_CTX c) {
    {   /* 00758770 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x758772u; recomp_jump(c, 0x758781u); return; }  /* 00758772 JE 0x758781 */
    c->eip = 0x758772u; recomp_jump(c, 0x758774u); return;
}
__attribute__((noinline)) void fn_00758774(X86 *RECOMP_CTX c) {
    {   /* 00758774 INC EAX */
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
    {   /* 00758775 AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + c->r[0] * 4u));  /* 00758777 MOV ECX,dword ptr [ESI + EAX*0x4] */
    {   /* 0075877a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x75877cu; recomp_jump(c, 0x758770u); return; }  /* 0075877c JNE 0x758770 */
    c->eip = 0x75877cu; recomp_jump(c, 0x75877eu); return;
}
__attribute__((noinline)) void fn_0075877e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[2] + 0x1u);  /* 0075877e LEA EAX,dword ptr [EDX + 0x1] */
    c->eip = 0x75877eu; recomp_jump(c, 0x758781u); return;
}
__attribute__((noinline)) void fn_00758781(X86 *RECOMP_CTX c) {
    {   /* 00758781 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00758782 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00758783 RET 0x4 */
}
__attribute__((noinline)) void fn_00758790(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 00758790 MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 00758793 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 00758794 MOV ESI,dword ptr [ECX] */
    {   /* 00758796 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00758797 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[7];  /* 0075879b MOV EAX,EDI */
    c->r[0] = shr32_f(c, c->r[0], 0x4u);  /* 0075879d SHR EAX,0x4 */
    c->r[0] = imul2_32_f(c, c->r[0], 0x9e3779b1u);  /* 007587a0 IMUL EAX,EAX,0x9e3779b1 */
    {   /* 007587a6 AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + c->r[0] * 4u));  /* 007587a8 MOV ECX,dword ptr [ESI + EAX*0x4] */
    {   /* 007587ab TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7587adu; recomp_jump(c, 0x7587beu); return; }  /* 007587ad JE 0x7587be */
    c->eip = 0x7587adu; recomp_jump(c, 0x7587afu); return;
}
__attribute__((noinline)) void fn_007587af(X86 *RECOMP_CTX c) {
    ;  /* 007587af NOP */
    c->eip = 0x7587afu; recomp_jump(c, 0x7587b0u); return;
}
__attribute__((noinline)) void fn_007587b0(X86 *RECOMP_CTX c) {
    {   /* 007587b0 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7587b2u; recomp_jump(c, 0x7587c1u); return; }  /* 007587b2 JE 0x7587c1 */
    c->eip = 0x7587b2u; recomp_jump(c, 0x7587b4u); return;
}
bool unit_0075666a(X86* c, uint32_t va) {
    switch (va) {
    case 0x75666a: fn_0075666a(c); return true;
    case 0x756680: fn_00756680(c); return true;
    case 0x756691: fn_00756691(c); return true;
    case 0x756698: fn_00756698(c); return true;
    case 0x75669d: fn_0075669d(c); return true;
    case 0x7566d1: fn_007566d1(c); return true;
    case 0x7566df: fn_007566df(c); return true;
    case 0x7566ed: fn_007566ed(c); return true;
    case 0x756700: fn_00756700(c); return true;
    case 0x756717: fn_00756717(c); return true;
    case 0x75671b: fn_0075671b(c); return true;
    case 0x756722: fn_00756722(c); return true;
    case 0x756729: fn_00756729(c); return true;
    case 0x75675d: fn_0075675d(c); return true;
    case 0x75676c: fn_0075676c(c); return true;
    case 0x756779: fn_00756779(c); return true;
    case 0x756786: fn_00756786(c); return true;
    case 0x756793: fn_00756793(c); return true;
    case 0x7567a0: fn_007567a0(c); return true;
    case 0x7567b2: fn_007567b2(c); return true;
    case 0x7567bd: fn_007567bd(c); return true;
    case 0x7567d0: fn_007567d0(c); return true;
    case 0x7567de: fn_007567de(c); return true;
    case 0x7567eb: fn_007567eb(c); return true;
    case 0x7567f7: fn_007567f7(c); return true;
    case 0x756805: fn_00756805(c); return true;
    case 0x756815: fn_00756815(c); return true;
    case 0x756823: fn_00756823(c); return true;
    case 0x756830: fn_00756830(c); return true;
    case 0x75683e: fn_0075683e(c); return true;
    case 0x75684e: fn_0075684e(c); return true;
    case 0x75685c: fn_0075685c(c); return true;
    case 0x756869: fn_00756869(c); return true;
    case 0x756880: fn_00756880(c); return true;
    case 0x7568b0: fn_007568b0(c); return true;
    case 0x7568ca: fn_007568ca(c); return true;
    case 0x7568e0: fn_007568e0(c); return true;
    case 0x7568e8: fn_007568e8(c); return true;
    case 0x756930: fn_00756930(c); return true;
    case 0x75694d: fn_0075694d(c); return true;
    case 0x75695f: fn_0075695f(c); return true;
    case 0x756966: fn_00756966(c); return true;
    case 0x756975: fn_00756975(c); return true;
    case 0x756990: fn_00756990(c); return true;
    case 0x7569b5: fn_007569b5(c); return true;
    case 0x7569bb: fn_007569bb(c); return true;
    case 0x7569d2: fn_007569d2(c); return true;
    case 0x7569e5: fn_007569e5(c); return true;
    case 0x7569ec: fn_007569ec(c); return true;
    case 0x7569f0: fn_007569f0(c); return true;
    case 0x7569f2: fn_007569f2(c); return true;
    case 0x756a07: fn_00756a07(c); return true;
    case 0x756a0f: fn_00756a0f(c); return true;
    case 0x756a19: fn_00756a19(c); return true;
    case 0x756a24: fn_00756a24(c); return true;
    case 0x756a40: fn_00756a40(c); return true;
    case 0x756a6a: fn_00756a6a(c); return true;
    case 0x756a7c: fn_00756a7c(c); return true;
    case 0x756aa0: fn_00756aa0(c); return true;
    case 0x756aac: fn_00756aac(c); return true;
    case 0x756abe: fn_00756abe(c); return true;
    case 0x756ac5: fn_00756ac5(c); return true;
    case 0x756acd: fn_00756acd(c); return true;
    case 0x756af0: fn_00756af0(c); return true;
    case 0x756afc: fn_00756afc(c); return true;
    case 0x756b07: fn_00756b07(c); return true;
    case 0x756b1a: fn_00756b1a(c); return true;
    case 0x756b28: fn_00756b28(c); return true;
    case 0x756b35: fn_00756b35(c); return true;
    case 0x756b40: fn_00756b40(c); return true;
    case 0x756b4a: fn_00756b4a(c); return true;
    case 0x756b59: fn_00756b59(c); return true;
    case 0x756b73: fn_00756b73(c); return true;
    case 0x756b7d: fn_00756b7d(c); return true;
    case 0x756b85: fn_00756b85(c); return true;
    case 0x756b94: fn_00756b94(c); return true;
    case 0x756bb0: fn_00756bb0(c); return true;
    case 0x756bb8: fn_00756bb8(c); return true;
    case 0x756c00: fn_00756c00(c); return true;
    case 0x756c30: fn_00756c30(c); return true;
    case 0x756c4a: fn_00756c4a(c); return true;
    case 0x756c60: fn_00756c60(c); return true;
    case 0x756c7d: fn_00756c7d(c); return true;
    case 0x756c8f: fn_00756c8f(c); return true;
    case 0x756c96: fn_00756c96(c); return true;
    case 0x756ca5: fn_00756ca5(c); return true;
    case 0x756cc0: fn_00756cc0(c); return true;
    case 0x756ce5: fn_00756ce5(c); return true;
    case 0x756ceb: fn_00756ceb(c); return true;
    case 0x756d02: fn_00756d02(c); return true;
    case 0x756d15: fn_00756d15(c); return true;
    case 0x756d1c: fn_00756d1c(c); return true;
    case 0x756d20: fn_00756d20(c); return true;
    case 0x756d22: fn_00756d22(c); return true;
    case 0x756d3a: fn_00756d3a(c); return true;
    case 0x756d42: fn_00756d42(c); return true;
    case 0x756d4c: fn_00756d4c(c); return true;
    case 0x756d57: fn_00756d57(c); return true;
    case 0x756d70: fn_00756d70(c); return true;
    case 0x756d80: fn_00756d80(c); return true;
    case 0x756d88: fn_00756d88(c); return true;
    case 0x756d91: fn_00756d91(c); return true;
    case 0x756d9e: fn_00756d9e(c); return true;
    case 0x756db0: fn_00756db0(c); return true;
    case 0x756dba: fn_00756dba(c); return true;
    case 0x756dc1: fn_00756dc1(c); return true;
    case 0x756dc8: fn_00756dc8(c); return true;
    case 0x756dd9: fn_00756dd9(c); return true;
    case 0x756ddb: fn_00756ddb(c); return true;
    case 0x756de5: fn_00756de5(c); return true;
    case 0x756ded: fn_00756ded(c); return true;
    case 0x756dfb: fn_00756dfb(c); return true;
    case 0x756e10: fn_00756e10(c); return true;
    case 0x756e32: fn_00756e32(c); return true;
    case 0x756e41: fn_00756e41(c); return true;
    case 0x756e5e: fn_00756e5e(c); return true;
    case 0x756e70: fn_00756e70(c); return true;
    case 0x756e77: fn_00756e77(c); return true;
    case 0x756e82: fn_00756e82(c); return true;
    case 0x756e8a: fn_00756e8a(c); return true;
    case 0x756e92: fn_00756e92(c); return true;
    case 0x756eb0: fn_00756eb0(c); return true;
    case 0x756eb8: fn_00756eb8(c); return true;
    case 0x756ebf: fn_00756ebf(c); return true;
    case 0x756ec4: fn_00756ec4(c); return true;
    case 0x756eca: fn_00756eca(c); return true;
    case 0x756edf: fn_00756edf(c); return true;
    case 0x756ee8: fn_00756ee8(c); return true;
    case 0x756ef3: fn_00756ef3(c); return true;
    case 0x756eff: fn_00756eff(c); return true;
    case 0x756f0e: fn_00756f0e(c); return true;
    case 0x756f20: fn_00756f20(c); return true;
    case 0x756f2c: fn_00756f2c(c); return true;
    case 0x756f37: fn_00756f37(c); return true;
    case 0x756f4a: fn_00756f4a(c); return true;
    case 0x756f58: fn_00756f58(c); return true;
    case 0x756f65: fn_00756f65(c); return true;
    case 0x756f70: fn_00756f70(c); return true;
    case 0x756fa0: fn_00756fa0(c); return true;
    case 0x756fb4: fn_00756fb4(c); return true;
    case 0x756fc8: fn_00756fc8(c); return true;
    case 0x756fde: fn_00756fde(c); return true;
    case 0x756ff4: fn_00756ff4(c); return true;
    case 0x757020: fn_00757020(c); return true;
    case 0x757033: fn_00757033(c); return true;
    case 0x75703b: fn_0075703b(c); return true;
    case 0x75703e: fn_0075703e(c); return true;
    case 0x75706b: fn_0075706b(c); return true;
    case 0x757070: fn_00757070(c); return true;
    case 0x757079: fn_00757079(c); return true;
    case 0x75708f: fn_0075708f(c); return true;
    case 0x757090: fn_00757090(c); return true;
    case 0x757099: fn_00757099(c); return true;
    case 0x7570b0: fn_007570b0(c); return true;
    case 0x7570c2: fn_007570c2(c); return true;
    case 0x7570e0: fn_007570e0(c); return true;
    case 0x7570f0: fn_007570f0(c); return true;
    case 0x7570fd: fn_007570fd(c); return true;
    case 0x757103: fn_00757103(c); return true;
    case 0x757110: fn_00757110(c); return true;
    case 0x75711d: fn_0075711d(c); return true;
    case 0x757123: fn_00757123(c); return true;
    case 0x75712b: fn_0075712b(c); return true;
    case 0x75712d: fn_0075712d(c); return true;
    case 0x7571ac: fn_007571ac(c); return true;
    case 0x7571b6: fn_007571b6(c); return true;
    case 0x7571ba: fn_007571ba(c); return true;
    case 0x7571c6: fn_007571c6(c); return true;
    case 0x7571c9: fn_007571c9(c); return true;
    case 0x7571ce: fn_007571ce(c); return true;
    case 0x7571d8: fn_007571d8(c); return true;
    case 0x7571e0: fn_007571e0(c); return true;
    case 0x7571ed: fn_007571ed(c); return true;
    case 0x7571fe: fn_007571fe(c); return true;
    case 0x757201: fn_00757201(c); return true;
    case 0x757210: fn_00757210(c); return true;
    case 0x757230: fn_00757230(c); return true;
    case 0x757236: fn_00757236(c); return true;
    case 0x757243: fn_00757243(c); return true;
    case 0x75724e: fn_0075724e(c); return true;
    case 0x757255: fn_00757255(c); return true;
    case 0x75725a: fn_0075725a(c); return true;
    case 0x75725f: fn_0075725f(c); return true;
    case 0x757261: fn_00757261(c); return true;
    case 0x75726f: fn_0075726f(c); return true;
    case 0x75727f: fn_0075727f(c); return true;
    case 0x75728d: fn_0075728d(c); return true;
    case 0x75729d: fn_0075729d(c); return true;
    case 0x7572a4: fn_007572a4(c); return true;
    case 0x7572ac: fn_007572ac(c); return true;
    case 0x7572b7: fn_007572b7(c); return true;
    case 0x7572c4: fn_007572c4(c); return true;
    case 0x7572d3: fn_007572d3(c); return true;
    case 0x7572de: fn_007572de(c); return true;
    case 0x7572eb: fn_007572eb(c); return true;
    case 0x7572f0: fn_007572f0(c); return true;
    case 0x7572f4: fn_007572f4(c); return true;
    case 0x757301: fn_00757301(c); return true;
    case 0x757315: fn_00757315(c); return true;
    case 0x757320: fn_00757320(c); return true;
    case 0x757327: fn_00757327(c); return true;
    case 0x757368: fn_00757368(c); return true;
    case 0x75738a: fn_0075738a(c); return true;
    case 0x75738c: fn_0075738c(c); return true;
    case 0x757399: fn_00757399(c); return true;
    case 0x7573ae: fn_007573ae(c); return true;
    case 0x7573b2: fn_007573b2(c); return true;
    case 0x7573ba: fn_007573ba(c); return true;
    case 0x7573c8: fn_007573c8(c); return true;
    case 0x7573de: fn_007573de(c); return true;
    case 0x7573e1: fn_007573e1(c); return true;
    case 0x7573e9: fn_007573e9(c); return true;
    case 0x7573ef: fn_007573ef(c); return true;
    case 0x7573fc: fn_007573fc(c); return true;
    case 0x757400: fn_00757400(c); return true;
    case 0x757404: fn_00757404(c); return true;
    case 0x75740d: fn_0075740d(c); return true;
    case 0x75741c: fn_0075741c(c); return true;
    case 0x757435: fn_00757435(c); return true;
    case 0x757439: fn_00757439(c); return true;
    case 0x757460: fn_00757460(c); return true;
    case 0x75746d: fn_0075746d(c); return true;
    case 0x757473: fn_00757473(c); return true;
    case 0x75747e: fn_0075747e(c); return true;
    case 0x757485: fn_00757485(c); return true;
    case 0x75748c: fn_0075748c(c); return true;
    case 0x757491: fn_00757491(c); return true;
    case 0x757496: fn_00757496(c); return true;
    case 0x757498: fn_00757498(c); return true;
    case 0x7574a2: fn_007574a2(c); return true;
    case 0x7574aa: fn_007574aa(c); return true;
    case 0x7574b0: fn_007574b0(c); return true;
    case 0x7574b2: fn_007574b2(c); return true;
    case 0x7574bd: fn_007574bd(c); return true;
    case 0x7574cd: fn_007574cd(c); return true;
    case 0x7574d7: fn_007574d7(c); return true;
    case 0x7574d8: fn_007574d8(c); return true;
    case 0x7574da: fn_007574da(c); return true;
    case 0x7574e0: fn_007574e0(c); return true;
    case 0x7574eb: fn_007574eb(c); return true;
    case 0x7574ed: fn_007574ed(c); return true;
    case 0x7574f4: fn_007574f4(c); return true;
    case 0x7574fa: fn_007574fa(c); return true;
    case 0x7574ff: fn_007574ff(c); return true;
    case 0x757501: fn_00757501(c); return true;
    case 0x75750c: fn_0075750c(c); return true;
    case 0x757513: fn_00757513(c); return true;
    case 0x75751a: fn_0075751a(c); return true;
    case 0x75751f: fn_0075751f(c); return true;
    case 0x757521: fn_00757521(c); return true;
    case 0x757525: fn_00757525(c); return true;
    case 0x75752a: fn_0075752a(c); return true;
    case 0x75752e: fn_0075752e(c); return true;
    case 0x757540: fn_00757540(c); return true;
    case 0x75754b: fn_0075754b(c); return true;
    case 0x75754d: fn_0075754d(c); return true;
    case 0x757554: fn_00757554(c); return true;
    case 0x75755a: fn_0075755a(c); return true;
    case 0x75755f: fn_0075755f(c); return true;
    case 0x757561: fn_00757561(c); return true;
    case 0x75756c: fn_0075756c(c); return true;
    case 0x757573: fn_00757573(c); return true;
    case 0x75757a: fn_0075757a(c); return true;
    case 0x75757f: fn_0075757f(c); return true;
    case 0x757583: fn_00757583(c); return true;
    case 0x757590: fn_00757590(c); return true;
    case 0x75759c: fn_0075759c(c); return true;
    case 0x7575a7: fn_007575a7(c); return true;
    case 0x7575b5: fn_007575b5(c); return true;
    case 0x7575ba: fn_007575ba(c); return true;
    case 0x7575c5: fn_007575c5(c); return true;
    case 0x7575c8: fn_007575c8(c); return true;
    case 0x7575cd: fn_007575cd(c); return true;
    case 0x7575d0: fn_007575d0(c); return true;
    case 0x7575e2: fn_007575e2(c); return true;
    case 0x7575e9: fn_007575e9(c); return true;
    case 0x7575f8: fn_007575f8(c); return true;
    case 0x757603: fn_00757603(c); return true;
    case 0x75760a: fn_0075760a(c); return true;
    case 0x75760f: fn_0075760f(c); return true;
    case 0x757614: fn_00757614(c); return true;
    case 0x75761c: fn_0075761c(c); return true;
    case 0x75762d: fn_0075762d(c); return true;
    case 0x757638: fn_00757638(c); return true;
    case 0x75763f: fn_0075763f(c); return true;
    case 0x757645: fn_00757645(c); return true;
    case 0x75764c: fn_0075764c(c); return true;
    case 0x757653: fn_00757653(c); return true;
    case 0x757659: fn_00757659(c); return true;
    case 0x757661: fn_00757661(c); return true;
    case 0x757670: fn_00757670(c); return true;
    case 0x757697: fn_00757697(c); return true;
    case 0x7576b0: fn_007576b0(c); return true;
    case 0x7576f2: fn_007576f2(c); return true;
    case 0x7576fd: fn_007576fd(c); return true;
    case 0x7576ff: fn_007576ff(c); return true;
    case 0x757747: fn_00757747(c); return true;
    case 0x757759: fn_00757759(c); return true;
    case 0x757765: fn_00757765(c); return true;
    case 0x757769: fn_00757769(c); return true;
    case 0x75776b: fn_0075776b(c); return true;
    case 0x75777e: fn_0075777e(c); return true;
    case 0x75778e: fn_0075778e(c); return true;
    case 0x7577d6: fn_007577d6(c); return true;
    case 0x7577e9: fn_007577e9(c); return true;
    case 0x7577f5: fn_007577f5(c); return true;
    case 0x7577f9: fn_007577f9(c); return true;
    case 0x7577fb: fn_007577fb(c); return true;
    case 0x75780e: fn_0075780e(c); return true;
    case 0x757828: fn_00757828(c); return true;
    case 0x75782e: fn_0075782e(c); return true;
    case 0x757843: fn_00757843(c); return true;
    case 0x757859: fn_00757859(c); return true;
    case 0x757870: fn_00757870(c); return true;
    case 0x7578a0: fn_007578a0(c); return true;
    case 0x7578ba: fn_007578ba(c); return true;
    case 0x7578d0: fn_007578d0(c); return true;
    case 0x7578e0: fn_007578e0(c); return true;
    case 0x7578eb: fn_007578eb(c); return true;
    case 0x7578ef: fn_007578ef(c); return true;
    case 0x7578f7: fn_007578f7(c); return true;
    case 0x7578f9: fn_007578f9(c); return true;
    case 0x7578fd: fn_007578fd(c); return true;
    case 0x757908: fn_00757908(c); return true;
    case 0x75790b: fn_0075790b(c); return true;
    case 0x757910: fn_00757910(c); return true;
    case 0x757918: fn_00757918(c); return true;
    case 0x75791c: fn_0075791c(c); return true;
    case 0x75792b: fn_0075792b(c); return true;
    case 0x757930: fn_00757930(c); return true;
    case 0x75794b: fn_0075794b(c); return true;
    case 0x757956: fn_00757956(c); return true;
    case 0x757969: fn_00757969(c); return true;
    case 0x757977: fn_00757977(c); return true;
    case 0x757984: fn_00757984(c); return true;
    case 0x75798a: fn_0075798a(c); return true;
    case 0x757991: fn_00757991(c); return true;
    case 0x75799b: fn_0075799b(c); return true;
    case 0x75799d: fn_0075799d(c); return true;
    case 0x7579a5: fn_007579a5(c); return true;
    case 0x7579b6: fn_007579b6(c); return true;
    case 0x7579c9: fn_007579c9(c); return true;
    case 0x7579d7: fn_007579d7(c); return true;
    case 0x7579e4: fn_007579e4(c); return true;
    case 0x7579e8: fn_007579e8(c); return true;
    case 0x7579ef: fn_007579ef(c); return true;
    case 0x7579fb: fn_007579fb(c); return true;
    case 0x7579ff: fn_007579ff(c); return true;
    case 0x757a13: fn_00757a13(c); return true;
    case 0x757a26: fn_00757a26(c); return true;
    case 0x757a34: fn_00757a34(c); return true;
    case 0x757a41: fn_00757a41(c); return true;
    case 0x757a46: fn_00757a46(c); return true;
    case 0x757a4d: fn_00757a4d(c); return true;
    case 0x757a52: fn_00757a52(c); return true;
    case 0x757a54: fn_00757a54(c); return true;
    case 0x757a64: fn_00757a64(c); return true;
    case 0x757a73: fn_00757a73(c); return true;
    case 0x757a86: fn_00757a86(c); return true;
    case 0x757a94: fn_00757a94(c); return true;
    case 0x757aa1: fn_00757aa1(c); return true;
    case 0x757aad: fn_00757aad(c); return true;
    case 0x757ac0: fn_00757ac0(c); return true;
    case 0x757af0: fn_00757af0(c); return true;
    case 0x757b0a: fn_00757b0a(c); return true;
    case 0x757b20: fn_00757b20(c); return true;
    case 0x757b2e: fn_00757b2e(c); return true;
    case 0x757b32: fn_00757b32(c); return true;
    case 0x757b39: fn_00757b39(c); return true;
    case 0x757b44: fn_00757b44(c); return true;
    case 0x757b50: fn_00757b50(c); return true;
    case 0x757b62: fn_00757b62(c); return true;
    case 0x757b6c: fn_00757b6c(c); return true;
    case 0x757b74: fn_00757b74(c); return true;
    case 0x757b79: fn_00757b79(c); return true;
    case 0x757b7b: fn_00757b7b(c); return true;
    case 0x757b7f: fn_00757b7f(c); return true;
    case 0x757b8a: fn_00757b8a(c); return true;
    case 0x757b8e: fn_00757b8e(c); return true;
    case 0x757b96: fn_00757b96(c); return true;
    case 0x757b9a: fn_00757b9a(c); return true;
    case 0x757b9f: fn_00757b9f(c); return true;
    case 0x757ba1: fn_00757ba1(c); return true;
    case 0x757ba4: fn_00757ba4(c); return true;
    case 0x757ba5: fn_00757ba5(c); return true;
    case 0x757bb2: fn_00757bb2(c); return true;
    case 0x757bc0: fn_00757bc0(c); return true;
    case 0x757bd2: fn_00757bd2(c); return true;
    case 0x757bdf: fn_00757bdf(c); return true;
    case 0x757be3: fn_00757be3(c); return true;
    case 0x757be9: fn_00757be9(c); return true;
    case 0x757bf1: fn_00757bf1(c); return true;
    case 0x757c00: fn_00757c00(c); return true;
    case 0x757c08: fn_00757c08(c); return true;
    case 0x757c0f: fn_00757c0f(c); return true;
    case 0x757c14: fn_00757c14(c); return true;
    case 0x757c16: fn_00757c16(c); return true;
    case 0x757c1e: fn_00757c1e(c); return true;
    case 0x757c25: fn_00757c25(c); return true;
    case 0x757c2b: fn_00757c2b(c); return true;
    case 0x757c33: fn_00757c33(c); return true;
    case 0x757c40: fn_00757c40(c); return true;
    case 0x757c48: fn_00757c48(c); return true;
    case 0x757c4f: fn_00757c4f(c); return true;
    case 0x757c54: fn_00757c54(c); return true;
    case 0x757c56: fn_00757c56(c); return true;
    case 0x757c5e: fn_00757c5e(c); return true;
    case 0x757c65: fn_00757c65(c); return true;
    case 0x757c6d: fn_00757c6d(c); return true;
    case 0x757c75: fn_00757c75(c); return true;
    case 0x757c80: fn_00757c80(c); return true;
    case 0x757c90: fn_00757c90(c); return true;
    case 0x757c9c: fn_00757c9c(c); return true;
    case 0x757ca0: fn_00757ca0(c); return true;
    case 0x757ca7: fn_00757ca7(c); return true;
    case 0x757cac: fn_00757cac(c); return true;
    case 0x757cae: fn_00757cae(c); return true;
    case 0x757cb2: fn_00757cb2(c); return true;
    case 0x757cb9: fn_00757cb9(c); return true;
    case 0x757cc3: fn_00757cc3(c); return true;
    case 0x757ccb: fn_00757ccb(c); return true;
    case 0x757cd0: fn_00757cd0(c); return true;
    case 0x757cd4: fn_00757cd4(c); return true;
    case 0x757cdb: fn_00757cdb(c); return true;
    case 0x757ce0: fn_00757ce0(c); return true;
    case 0x757ce2: fn_00757ce2(c); return true;
    case 0x757ce6: fn_00757ce6(c); return true;
    case 0x757cee: fn_00757cee(c); return true;
    case 0x757cf8: fn_00757cf8(c); return true;
    case 0x757cfc: fn_00757cfc(c); return true;
    case 0x757d04: fn_00757d04(c); return true;
    case 0x757d05: fn_00757d05(c); return true;
    case 0x757d0d: fn_00757d0d(c); return true;
    case 0x757d20: fn_00757d20(c); return true;
    case 0x757d24: fn_00757d24(c); return true;
    case 0x757d2b: fn_00757d2b(c); return true;
    case 0x757d30: fn_00757d30(c); return true;
    case 0x757d32: fn_00757d32(c); return true;
    case 0x757d36: fn_00757d36(c); return true;
    case 0x757d3d: fn_00757d3d(c); return true;
    case 0x757d47: fn_00757d47(c); return true;
    case 0x757d50: fn_00757d50(c); return true;
    case 0x757d54: fn_00757d54(c); return true;
    case 0x757d5b: fn_00757d5b(c); return true;
    case 0x757d60: fn_00757d60(c); return true;
    case 0x757d62: fn_00757d62(c); return true;
    case 0x757d66: fn_00757d66(c); return true;
    case 0x757d6d: fn_00757d6d(c); return true;
    case 0x757d77: fn_00757d77(c); return true;
    case 0x757d80: fn_00757d80(c); return true;
    case 0x757d8f: fn_00757d8f(c); return true;
    case 0x757d9a: fn_00757d9a(c); return true;
    case 0x757dad: fn_00757dad(c); return true;
    case 0x757dbb: fn_00757dbb(c); return true;
    case 0x757dc8: fn_00757dc8(c); return true;
    case 0x757dcc: fn_00757dcc(c); return true;
    case 0x757dd3: fn_00757dd3(c); return true;
    case 0x757dd8: fn_00757dd8(c); return true;
    case 0x757dda: fn_00757dda(c); return true;
    case 0x757dde: fn_00757dde(c); return true;
    case 0x757de5: fn_00757de5(c); return true;
    case 0x757deb: fn_00757deb(c); return true;
    case 0x757e00: fn_00757e00(c); return true;
    case 0x757e10: fn_00757e10(c); return true;
    case 0x757e40: fn_00757e40(c); return true;
    case 0x757e5a: fn_00757e5a(c); return true;
    case 0x757e70: fn_00757e70(c); return true;
    case 0x757e7e: fn_00757e7e(c); return true;
    case 0x757e85: fn_00757e85(c); return true;
    case 0x757e8c: fn_00757e8c(c); return true;
    case 0x757e93: fn_00757e93(c); return true;
    case 0x757ebf: fn_00757ebf(c); return true;
    case 0x757ed0: fn_00757ed0(c); return true;
    case 0x757ef6: fn_00757ef6(c); return true;
    case 0x757efc: fn_00757efc(c); return true;
    case 0x757f15: fn_00757f15(c); return true;
    case 0x757f28: fn_00757f28(c); return true;
    case 0x757f2f: fn_00757f2f(c); return true;
    case 0x757f5b: fn_00757f5b(c); return true;
    case 0x757f5d: fn_00757f5d(c); return true;
    case 0x757f75: fn_00757f75(c); return true;
    case 0x757f7d: fn_00757f7d(c); return true;
    case 0x757f83: fn_00757f83(c); return true;
    case 0x757f8e: fn_00757f8e(c); return true;
    case 0x757fb0: fn_00757fb0(c); return true;
    case 0x757fc0: fn_00757fc0(c); return true;
    case 0x757fd1: fn_00757fd1(c); return true;
    case 0x757fe0: fn_00757fe0(c); return true;
    case 0x758010: fn_00758010(c); return true;
    case 0x75801f: fn_0075801f(c); return true;
    case 0x75803e: fn_0075803e(c); return true;
    case 0x758060: fn_00758060(c); return true;
    case 0x758081: fn_00758081(c); return true;
    case 0x758096: fn_00758096(c); return true;
    case 0x7580ba: fn_007580ba(c); return true;
    case 0x7580d2: fn_007580d2(c); return true;
    case 0x7580d9: fn_007580d9(c); return true;
    case 0x7580e4: fn_007580e4(c); return true;
    case 0x7580ec: fn_007580ec(c); return true;
    case 0x7580f3: fn_007580f3(c); return true;
    case 0x7580fe: fn_007580fe(c); return true;
    case 0x758106: fn_00758106(c); return true;
    case 0x75810d: fn_0075810d(c); return true;
    case 0x758118: fn_00758118(c); return true;
    case 0x758120: fn_00758120(c); return true;
    case 0x75812d: fn_0075812d(c); return true;
    case 0x758150: fn_00758150(c); return true;
    case 0x758160: fn_00758160(c); return true;
    case 0x7581b3: fn_007581b3(c); return true;
    case 0x7581c0: fn_007581c0(c); return true;
    case 0x75821f: fn_0075821f(c); return true;
    case 0x75822b: fn_0075822b(c); return true;
    case 0x758253: fn_00758253(c); return true;
    case 0x758269: fn_00758269(c); return true;
    case 0x758282: fn_00758282(c); return true;
    case 0x758293: fn_00758293(c); return true;
    case 0x7582c7: fn_007582c7(c); return true;
    case 0x7582d4: fn_007582d4(c); return true;
    case 0x7582fc: fn_007582fc(c); return true;
    case 0x758398: fn_00758398(c); return true;
    case 0x7583b5: fn_007583b5(c); return true;
    case 0x7583c1: fn_007583c1(c); return true;
    case 0x7583d0: fn_007583d0(c); return true;
    case 0x7583dd: fn_007583dd(c); return true;
    case 0x7583e4: fn_007583e4(c); return true;
    case 0x7583eb: fn_007583eb(c); return true;
    case 0x75841b: fn_0075841b(c); return true;
    case 0x75841d: fn_0075841d(c); return true;
    case 0x758425: fn_00758425(c); return true;
    case 0x75842d: fn_0075842d(c); return true;
    case 0x75843c: fn_0075843c(c); return true;
    case 0x758450: fn_00758450(c); return true;
    case 0x75845c: fn_0075845c(c); return true;
    case 0x758467: fn_00758467(c); return true;
    case 0x75847a: fn_0075847a(c); return true;
    case 0x758488: fn_00758488(c); return true;
    case 0x758495: fn_00758495(c); return true;
    case 0x7584a0: fn_007584a0(c); return true;
    case 0x7584b5: fn_007584b5(c); return true;
    case 0x7584d0: fn_007584d0(c); return true;
    case 0x7584db: fn_007584db(c); return true;
    case 0x7584f2: fn_007584f2(c); return true;
    case 0x758500: fn_00758500(c); return true;
    case 0x758504: fn_00758504(c); return true;
    case 0x758507: fn_00758507(c); return true;
    case 0x758515: fn_00758515(c); return true;
    case 0x758519: fn_00758519(c); return true;
    case 0x758524: fn_00758524(c); return true;
    case 0x75852a: fn_0075852a(c); return true;
    case 0x75852c: fn_0075852c(c); return true;
    case 0x758532: fn_00758532(c); return true;
    case 0x758535: fn_00758535(c); return true;
    case 0x758537: fn_00758537(c); return true;
    case 0x758545: fn_00758545(c); return true;
    case 0x7585d0: fn_007585d0(c); return true;
    case 0x7585e8: fn_007585e8(c); return true;
    case 0x758600: fn_00758600(c); return true;
    case 0x758620: fn_00758620(c); return true;
    case 0x758640: fn_00758640(c); return true;
    case 0x758660: fn_00758660(c); return true;
    case 0x758675: fn_00758675(c); return true;
    case 0x758684: fn_00758684(c); return true;
    case 0x7586a1: fn_007586a1(c); return true;
    case 0x7586b0: fn_007586b0(c); return true;
    case 0x7586ce: fn_007586ce(c); return true;
    case 0x7586d0: fn_007586d0(c); return true;
    case 0x7586e2: fn_007586e2(c); return true;
    case 0x7586ee: fn_007586ee(c); return true;
    case 0x75870a: fn_0075870a(c); return true;
    case 0x758710: fn_00758710(c); return true;
    case 0x758715: fn_00758715(c); return true;
    case 0x758720: fn_00758720(c); return true;
    case 0x758750: fn_00758750(c); return true;
    case 0x75876f: fn_0075876f(c); return true;
    case 0x758770: fn_00758770(c); return true;
    case 0x758774: fn_00758774(c); return true;
    case 0x75877e: fn_0075877e(c); return true;
    case 0x758781: fn_00758781(c); return true;
    case 0x758790: fn_00758790(c); return true;
    case 0x7587af: fn_007587af(c); return true;
    case 0x7587b0: fn_007587b0(c); return true;
    default: return false;
    }
}
