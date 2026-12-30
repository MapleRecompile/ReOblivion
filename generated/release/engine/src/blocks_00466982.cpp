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
__attribute__((noinline)) void fn_00866982(X86 *RECOMP_CTX c) {
    wr32(0xb4f234u, (uint32_t)(c->r[0]));  /* 00866982 MOV dword ptr [0xb4f234],EAX */
    wr32(0xad2168u, (uint32_t)(0xffffffffu));  /* 00866987 MOV dword ptr [0xad2168],0xffffffff */
    c->eip = 0x866987u; recomp_jump(c, 0x866991u); return;
}
__attribute__((noinline)) void fn_00866991(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x170u);  /* 00866991 LEA ECX,dword ptr [EBX + 0x170] */
    c->r[2] = rd32(c->r[1]);  /* 00866997 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 00866999 MOV EAX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0086699c MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 0086699f MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 008669a3 MOV dword ptr [ESP + 0x20],EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 008669a7 MOV dword ptr [ESP + 0x34],EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008669ab MOV dword ptr [ESP + 0x24],EAX */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008669af MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 008669b3 SUB ESP,0x10 */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 008669b6 MOV dword ptr [ESP + 0x48],ECX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 008669ba MOV dword ptr [ESP + 0x38],ECX */
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 008669be MOV ECX,dword ptr [ESP + 0x44] */
    c->r[2] = c->r[4];  /* 008669c2 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 008669c4 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 008669c6 MOV EAX,dword ptr [ESP + 0x48] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 008669ca MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 008669cd MOV dword ptr [ESP + 0x4c],0x0 */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 008669d5 MOV ECX,dword ptr [ESP + 0x4c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 008669d9 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 008669dc PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 008669de MOV dword ptr [EDX + 0xc],ECX */
    {   /* 008669e1 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8669e6u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8669e1u; recomp_jump(c, 0x8669e6u); return;
}
__attribute__((noinline)) void fn_008669e6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x14cu));  /* 008669e6 MOV EDX,dword ptr [EBX + 0x14c] */
    c->r[0] = rd32((c->r[3] + 0x158u));  /* 008669ec MOV EAX,dword ptr [EBX + 0x158] */
    c->r[1] = rd32((c->r[3] + 0x164u));  /* 008669f2 MOV ECX,dword ptr [EBX + 0x164] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 008669f8 MOV dword ptr [ESP + 0x34],EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 008669fc MOV dword ptr [ESP + 0x34],EDX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 00866a00 MOV dword ptr [ESP + 0x38],EAX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 00866a04 MOV dword ptr [ESP + 0x44],EDX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 00866a08 MOV dword ptr [ESP + 0x38],EAX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 00866a0c MOV dword ptr [ESP + 0x3c],ECX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 00866a10 MOV dword ptr [ESP + 0x48],EAX */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 00866a14 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 00866a18 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 00866a1b MOV dword ptr [ESP + 0x38],ECX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 00866a1f MOV dword ptr [ESP + 0x48],ECX */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00866a23 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = c->r[4];  /* 00866a27 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 00866a29 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 00866a2b MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 00866a2f MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 00866a32 MOV dword ptr [ESP + 0x3c],0x0 */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 00866a3a MOV ECX,dword ptr [ESP + 0x3c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 00866a3e MOV dword ptr [EDX + 0x8],EAX */
    {   /* 00866a41 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 00866a43 MOV dword ptr [EDX + 0xc],ECX */
    {   /* 00866a46 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x866a4bu);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x866a46u; recomp_jump(c, 0x866a4bu); return;
}
__attribute__((noinline)) void fn_00866a4b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x154u));  /* 00866a4b MOV EDX,dword ptr [EBX + 0x154] */
    c->r[0] = rd32((c->r[3] + 0x160u));  /* 00866a51 MOV EAX,dword ptr [EBX + 0x160] */
    c->r[1] = rd32((c->r[3] + 0x16cu));  /* 00866a57 MOV ECX,dword ptr [EBX + 0x16c] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 00866a5d MOV dword ptr [ESP + 0x44],EDX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 00866a61 MOV dword ptr [ESP + 0x44],EDX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 00866a65 MOV dword ptr [ESP + 0x48],EAX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 00866a69 MOV dword ptr [ESP + 0x34],EDX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 00866a6d MOV dword ptr [ESP + 0x48],EAX */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[1]));  /* 00866a71 MOV dword ptr [ESP + 0x4c],ECX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 00866a75 MOV dword ptr [ESP + 0x38],EAX */
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 00866a79 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 00866a7d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 00866a80 MOV dword ptr [ESP + 0x48],ECX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 00866a84 MOV dword ptr [ESP + 0x38],ECX */
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 00866a88 MOV ECX,dword ptr [ESP + 0x44] */
    c->r[2] = c->r[4];  /* 00866a8c MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 00866a8e MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 00866a90 MOV EAX,dword ptr [ESP + 0x48] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 00866a94 MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 00866a97 MOV dword ptr [ESP + 0x4c],0x0 */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 00866a9f MOV ECX,dword ptr [ESP + 0x4c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 00866aa3 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 00866aa6 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 00866aa8 MOV dword ptr [EDX + 0xc],ECX */
    {   /* 00866aab CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x866ab0u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x866aabu; recomp_jump(c, 0x866ab0u); return;
}
__attribute__((noinline)) void fn_00866ab0(X86 *RECOMP_CTX c) {
    {   /* 00866ab0 ADD ESP,0x14 */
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
    {   /* 00866ab3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00866ab5 MOV ECX,EBP */
    {   /* 00866ab7 CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x866abcu);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x866ab7u; recomp_jump(c, 0x866abcu); return;
}
__attribute__((noinline)) void fn_00866abc(X86 *RECOMP_CTX c) {
    {   /* 00866abc CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x866abeu; recomp_jump(c, 0x866b6fu); return; }  /* 00866abe JE 0x866b6f */
    c->eip = 0x866abeu; recomp_jump(c, 0x866ac4u); return;
}
__attribute__((noinline)) void fn_00866ac4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x180u));  /* 00866ac4 MOV EDX,dword ptr [EAX + 0x180] */
    fpush(c, (double)rdf32((c->r[0] + 0x184u)));  /* 00866aca FLD float ptr [EAX + 0x184] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 00866ad0 MOV dword ptr [ESP + 0x1c],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 00866ad4 FLD float ptr [ESP + 0x1c] */
    {   /* 00866ad8 ADD EAX,0x108 */
        uint32_t a_ = c->r[0], b_ = 0x108u;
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
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 00866add FSUBR ST1 */
    c->r[1] = rd32(c->r[0]);  /* 00866adf MOV ECX,dword ptr [EAX] */
    fxch(c, 1);  /* 00866ae1 FXCH ST0,ST1 */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00866ae3 MOV EDX,dword ptr [EAX + 0x4] */
    {   /* 00866ae6 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00866aea MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 00866aed MOV dword ptr [ESP + 0x30],ECX */
    {   /* 00866af1 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00866af5 MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 00866af9 MOV dword ptr [ESP + 0x34],EDX */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 00866afd MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 00866b01 MOV dword ptr [ESP + 0x38],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 00866b05 MOV dword ptr [ESP + 0x28],0x0 */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00866b0d MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 00866b11 MOV dword ptr [ESP + 0x2c],0x0 */
    wr32(0xb52430u, (uint32_t)(c->r[1]));  /* 00866b19 MOV dword ptr [0xb52430],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00866b1f MOV ECX,dword ptr [ESP + 0x2c] */
    wr32(0xb52434u, (uint32_t)(c->r[2]));  /* 00866b23 MOV dword ptr [0xb52434],EDX */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00866b29 MOV EDX,dword ptr [ESP + 0x30] */
    wr32(0xb52438u, (uint32_t)(c->r[0]));  /* 00866b2d MOV dword ptr [0xb52438],EAX */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 00866b32 MOV EAX,dword ptr [ESP + 0x34] */
    wr32(0xb5243cu, (uint32_t)(c->r[1]));  /* 00866b36 MOV dword ptr [0xb5243c],ECX */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 00866b3c MOV ECX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 00866b40 MOV dword ptr [ESP + 0x20],EDX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 00866b44 MOV dword ptr [ESP + 0x2c],0x0 */
    wr32(0xb52440u, (uint32_t)(c->r[2]));  /* 00866b4c MOV dword ptr [0xb52440],EDX */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00866b52 MOV EDX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00866b56 MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 00866b5a MOV dword ptr [ESP + 0x28],ECX */
    wr32(0xb52444u, (uint32_t)(c->r[0]));  /* 00866b5e MOV dword ptr [0xb52444],EAX */
    wr32(0xb52448u, (uint32_t)(c->r[1]));  /* 00866b63 MOV dword ptr [0xb52448],ECX */
    wr32(0xb5244cu, (uint32_t)(c->r[2]));  /* 00866b69 MOV dword ptr [0xb5244c],EDX */
    c->eip = 0x866b69u; recomp_jump(c, 0x866b6fu); return;
}
__attribute__((noinline)) void fn_00866b6f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb52974u));  /* 00866b6f FLD float ptr [0xb52974] */
    {   /* 00866b75 FSUB float ptr [0xb52970] */
        double v_ = (double)rdf32(0xb52970u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00866b7b FMUL float ptr [0xad1f78] */
        double v_ = (double)rdf32(0xad1f78u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00866b81 FADD float ptr [0xb52970] */
        double v_ = (double)rdf32(0xb52970u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00866b87 FSTP float ptr [0xb529c0] */
        wrf32(0xb529c0u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00866b8d CALL 0x84fc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x866b92u);
        recomp_call(c, 0x84fc40u);
    }
    c->eip = 0x866b8du; recomp_jump(c, 0x866b92u); return;
}
__attribute__((noinline)) void fn_00866b92(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00866b92 MOV ESI,EAX */
    {   /* 00866b94 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 00866b96 MOV dword ptr [ESP + 0x1c],ESI */
    if (c->eflags_zf) { c->eip = 0x866b9au; recomp_jump(c, 0x866ba2u); return; }  /* 00866b9a JE 0x866ba2 */
    c->eip = 0x866b9au; recomp_jump(c, 0x866b9cu); return;
}
__attribute__((noinline)) void fn_00866b9c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00866b9c LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00866b9f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866ba0 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x866ba2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866ba0u; recomp_jump(c, 0x866ba2u); return;
}
__attribute__((noinline)) void fn_00866ba2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00866ba2 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00866ba5 CMP ECX,0x1 */
        uint32_t a_ = c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x4u);  /* 00866ba8 LEA EAX,dword ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x1u));  /* 00866bab MOV dword ptr [ESP + 0x48],0x1 */
    if (!c->eflags_zf) { c->eip = 0x866bb3u; recomp_jump(c, 0x866bb8u); return; }  /* 00866bb3 JNE 0x866bb8 */
    c->eip = 0x866bb3u; recomp_jump(c, 0x866bb5u); return;
}
__attribute__((noinline)) void fn_00866bb5(X86 *RECOMP_CTX c) {
    {   /* 00866bb5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866bb6 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x866bb8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866bb6u; recomp_jump(c, 0x866bb8u); return;
}
__attribute__((noinline)) void fn_00866bb8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 00866bb8 MOV ECX,dword ptr [0xae8000] */
    c->r[5] = rd32((c->r[1] + 0x8u));  /* 00866bbe MOV EBP,dword ptr [ECX + 0x8] */
    {   /* 00866bc1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 00866bc3 MOV dword ptr [ESP + 0x14],EBP */
    if (c->eflags_zf) { c->eip = 0x866bc7u; recomp_jump(c, 0x866bcfu); return; }  /* 00866bc7 JE 0x866bcf */
    c->eip = 0x866bc7u; recomp_jump(c, 0x866bc9u); return;
}
__attribute__((noinline)) void fn_00866bc9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x4u);  /* 00866bc9 LEA EDX,dword ptr [EBP + 0x4] */
    {   /* 00866bcc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866bcd CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x866bcfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866bcdu; recomp_jump(c, 0x866bcfu); return;
}
__attribute__((noinline)) void fn_00866bcf(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0xae8000u);  /* 00866bcf MOV EBX,dword ptr [0xae8000] */
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 00866bd5 MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 00866bd8 ADD EBX,0x8 */
        uint32_t a_ = c->r[3], b_ = 0x8u;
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
    {   /* 00866bdb CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x48u), (uint8_t)(0x2u));  /* 00866bdd MOV byte ptr [ESP + 0x48],0x2 */
    if (c->eflags_zf) { c->eip = 0x866be2u; recomp_jump(c, 0x866c0eu); return; }  /* 00866be2 JE 0x866c0e */
    c->eip = 0x866be2u; recomp_jump(c, 0x866be4u); return;
}
__attribute__((noinline)) void fn_00866be4(X86 *RECOMP_CTX c) {
    {   /* 00866be4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866be6u; recomp_jump(c, 0x866c02u); return; }  /* 00866be6 JE 0x866c02 */
    c->eip = 0x866be6u; recomp_jump(c, 0x866be8u); return;
}
__attribute__((noinline)) void fn_00866be8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00866be8 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00866beb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866bec CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x866bf2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866becu; recomp_jump(c, 0x866bf2u); return;
}
__attribute__((noinline)) void fn_00866bf2(X86 *RECOMP_CTX c) {
    {   /* 00866bf2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x866bf4u; recomp_jump(c, 0x866c02u); return; }  /* 00866bf4 JNE 0x866c02 */
    c->eip = 0x866bf4u; recomp_jump(c, 0x866bf6u); return;
}
__attribute__((noinline)) void fn_00866bf6(X86 *RECOMP_CTX c) {
    {   /* 00866bf6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866bf8u; recomp_jump(c, 0x866c02u); return; }  /* 00866bf8 JE 0x866c02 */
    c->eip = 0x866bf8u; recomp_jump(c, 0x866bfau); return;
}
__attribute__((noinline)) void fn_00866bfa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00866bfa MOV EDX,dword ptr [EDI] */
    {   /* 00866bfc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00866bfe MOV ECX,EDI */
    {   /* 00866c00 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x866c02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866c00u; recomp_jump(c, 0x866c02u); return;
}
__attribute__((noinline)) void fn_00866c02(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00866c02 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00866c05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[3], (uint32_t)(c->r[6]));  /* 00866c06 MOV dword ptr [EBX],ESI */
    {   /* 00866c08 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x866c0eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866c08u; recomp_jump(c, 0x866c0eu); return;
}
__attribute__((noinline)) void fn_00866c0e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00866c0e MOV ECX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[6]);  /* 00866c12 MOV EAX,dword ptr [ESI] */
    {   /* 00866c14 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00866c15 MOV ECX,ESI */
    {   /* 00866c17 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x866c1au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866c17u; recomp_jump(c, 0x866c1au); return;
}
__attribute__((noinline)) void fn_00866c1a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x50u));  /* 00866c1a MOV EDX,dword ptr [ESP + 0x50] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00866c1e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00866c22 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[6] + 0x1b38u), (uint8_t)(0x1u));  /* 00866c23 MOV byte ptr [ESI + 0x1b38],0x1 */
    {   /* 00866c2a CALL 0x701340 */
        c->r[4] -= 4; wr32(c->r[4], 0x866c2fu);
        recomp_call(c, 0x701340u);
    }
    c->eip = 0x866c2au; recomp_jump(c, 0x866c2fu); return;
}
__attribute__((noinline)) void fn_00866c2f(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x1b39u), (uint8_t)(0x1u));  /* 00866c2f MOV byte ptr [ESI + 0x1b39],0x1 */
    c->r[0] = rd32(c->r[6]);  /* 00866c36 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00866c38 MOV ECX,ESI */
    {   /* 00866c3a CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x866c3du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866c3au; recomp_jump(c, 0x866c3du); return;
}
__attribute__((noinline)) void fn_00866c3d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0xae8000u);  /* 00866c3d MOV EBX,dword ptr [0xae8000] */
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 00866c43 MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 00866c46 ADD EBX,0x8 */
        uint32_t a_ = c->r[3], b_ = 0x8u;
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
    {   /* 00866c49 CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866c4bu; recomp_jump(c, 0x866c7bu); return; }  /* 00866c4b JE 0x866c7b */
    c->eip = 0x866c4bu; recomp_jump(c, 0x866c4du); return;
}
__attribute__((noinline)) void fn_00866c4d(X86 *RECOMP_CTX c) {
    {   /* 00866c4d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866c4fu; recomp_jump(c, 0x866c6bu); return; }  /* 00866c4f JE 0x866c6b */
    c->eip = 0x866c4fu; recomp_jump(c, 0x866c51u); return;
}
__attribute__((noinline)) void fn_00866c51(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 00866c51 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 00866c54 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866c55 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x866c5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866c55u; recomp_jump(c, 0x866c5bu); return;
}
__attribute__((noinline)) void fn_00866c5b(X86 *RECOMP_CTX c) {
    {   /* 00866c5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x866c5du; recomp_jump(c, 0x866c6bu); return; }  /* 00866c5d JNE 0x866c6b */
    c->eip = 0x866c5du; recomp_jump(c, 0x866c5fu); return;
}
__attribute__((noinline)) void fn_00866c5f(X86 *RECOMP_CTX c) {
    {   /* 00866c5f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866c61u; recomp_jump(c, 0x866c6bu); return; }  /* 00866c61 JE 0x866c6b */
    c->eip = 0x866c61u; recomp_jump(c, 0x866c63u); return;
}
__attribute__((noinline)) void fn_00866c63(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00866c63 MOV EDX,dword ptr [EDI] */
    {   /* 00866c65 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00866c67 MOV ECX,EDI */
    {   /* 00866c69 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x866c6bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866c69u; recomp_jump(c, 0x866c6bu); return;
}
__attribute__((noinline)) void fn_00866c6b(X86 *RECOMP_CTX c) {
    {   /* 00866c6b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 00866c6d MOV dword ptr [EBX],EBP */
    if (c->eflags_zf) { c->eip = 0x866c6fu; recomp_jump(c, 0x866c7bu); return; }  /* 00866c6f JE 0x866c7b */
    c->eip = 0x866c6fu; recomp_jump(c, 0x866c71u); return;
}
__attribute__((noinline)) void fn_00866c71(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x4u);  /* 00866c71 LEA EAX,dword ptr [EBP + 0x4] */
    {   /* 00866c74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866c75 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x866c7bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866c75u; recomp_jump(c, 0x866c7bu); return;
}
__attribute__((noinline)) void fn_00866c7b(X86 *RECOMP_CTX c) {
    {   /* 00866c7b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x48u), (uint8_t)(0x1u));  /* 00866c7d MOV byte ptr [ESP + 0x48],0x1 */
    if (c->eflags_zf) { c->eip = 0x866c82u; recomp_jump(c, 0x866c9bu); return; }  /* 00866c82 JE 0x866c9b */
    c->eip = 0x866c82u; recomp_jump(c, 0x866c84u); return;
}
__attribute__((noinline)) void fn_00866c84(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 00866c84 LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 00866c87 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866c88 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x866c8eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866c88u; recomp_jump(c, 0x866c8eu); return;
}
__attribute__((noinline)) void fn_00866c8e(X86 *RECOMP_CTX c) {
    {   /* 00866c8e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x866c90u; recomp_jump(c, 0x866c9bu); return; }  /* 00866c90 JNE 0x866c9b */
    c->eip = 0x866c90u; recomp_jump(c, 0x866c92u); return;
}
__attribute__((noinline)) void fn_00866c92(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00866c92 MOV EDX,dword ptr [EBP] */
    {   /* 00866c95 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00866c97 MOV ECX,EBP */
    {   /* 00866c99 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x866c9bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866c99u; recomp_jump(c, 0x866c9bu); return;
}
__attribute__((noinline)) void fn_00866c9b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00866c9b LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00866c9e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xffffffffu));  /* 00866c9f MOV dword ptr [ESP + 0x4c],0xffffffff */
    {   /* 00866ca7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x866cadu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866ca7u; recomp_jump(c, 0x866cadu); return;
}
__attribute__((noinline)) void fn_00866cad(X86 *RECOMP_CTX c) {
    {   /* 00866cad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x866cafu; recomp_jump(c, 0x866cb9u); return; }  /* 00866caf JNE 0x866cb9 */
    c->eip = 0x866cafu; recomp_jump(c, 0x866cb1u); return;
}
__attribute__((noinline)) void fn_00866cb1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00866cb1 MOV EAX,dword ptr [ESI] */
    {   /* 00866cb3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00866cb5 MOV ECX,ESI */
    {   /* 00866cb7 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x866cb9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866cb7u; recomp_jump(c, 0x866cb9u); return;
}
__attribute__((noinline)) void fn_00866cb9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 00866cb9 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 00866cbd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00866cbe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00866cbf POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00866cc0 MOV dword ptr FS:[0x0],ECX */
    {   /* 00866cc7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00866cc8 ADD ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00866ccb RET 0x4 */
}
__attribute__((noinline)) void fn_00866cd0(X86 *RECOMP_CTX c) {
    {   /* 00866cd0 SUB ESP,0x8 */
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
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00866cd3 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00866cd7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 00866cd9 MOV dword ptr [ESP + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x866cddu; recomp_jump(c, 0x866d58u); return; }  /* 00866cdd JE 0x866d58 */
    c->eip = 0x866cddu; recomp_jump(c, 0x866cdfu); return;
}
__attribute__((noinline)) void fn_00866cdf(X86 *RECOMP_CTX c) {
    {   /* 00866cdf PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[1] + 0x28cu));  /* 00866ce0 MOV EBP,dword ptr [ECX + 0x28c] */
    {   /* 00866ce6 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866ce8u; recomp_jump(c, 0x866d57u); return; }  /* 00866ce8 JE 0x866d57 */
    c->eip = 0x866ce8u; recomp_jump(c, 0x866ceau); return;
}
__attribute__((noinline)) void fn_00866cea(X86 *RECOMP_CTX c) {
    {   /* 00866cea PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866ceb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866cec PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[1];  /* 00866ced LEA ECX,dword ptr [ECX] */
    c->eip = 0x866cedu; recomp_jump(c, 0x866cf0u); return;
}
__attribute__((noinline)) void fn_00866cf0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 00866cf0 MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 00866cf3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0x8u);  /* 00866cf5 LEA EAX,dword ptr [EBP + 0x8] */
    c->r[5] = rd32(c->r[5]);  /* 00866cf8 MOV EBP,dword ptr [EBP] */
    if (c->eflags_zf) { c->eip = 0x866cfbu; recomp_jump(c, 0x866d3cu); return; }  /* 00866cfb JE 0x866d3c */
    c->eip = 0x866cfbu; recomp_jump(c, 0x866cfdu); return;
}
__attribute__((noinline)) void fn_00866cfd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00866cfd LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00866d01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00866d02 MOV ECX,ESI */
    {   /* 00866d04 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x866d09u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x866d04u; recomp_jump(c, 0x866d09u); return;
}
__attribute__((noinline)) void fn_00866d09(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00866d09 MOV EDX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00866d0b MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00866d0f MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00866d13 CMP EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00866d15 SETE BL */
    {   /* 00866d18 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866d1au; recomp_jump(c, 0x866d38u); return; }  /* 00866d1a JE 0x866d38 */
    c->eip = 0x866d1au; recomp_jump(c, 0x866d1cu); return;
}
__attribute__((noinline)) void fn_00866d1c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00866d1c MOV EDI,EAX */
    {   /* 00866d1e ADD EAX,0x4 */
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
    {   /* 00866d21 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866d22 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x866d28u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866d22u; recomp_jump(c, 0x866d28u); return;
}
__attribute__((noinline)) void fn_00866d28(X86 *RECOMP_CTX c) {
    {   /* 00866d28 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x866d2au; recomp_jump(c, 0x866d38u); return; }  /* 00866d2a JNE 0x866d38 */
    c->eip = 0x866d2au; recomp_jump(c, 0x866d2cu); return;
}
__attribute__((noinline)) void fn_00866d2c(X86 *RECOMP_CTX c) {
    {   /* 00866d2c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866d2eu; recomp_jump(c, 0x866d38u); return; }  /* 00866d2e JE 0x866d38 */
    c->eip = 0x866d2eu; recomp_jump(c, 0x866d30u); return;
}
__attribute__((noinline)) void fn_00866d30(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00866d30 MOV EDX,dword ptr [EDI] */
    {   /* 00866d32 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00866d34 MOV ECX,EDI */
    {   /* 00866d36 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x866d38u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866d36u; recomp_jump(c, 0x866d38u); return;
}
__attribute__((noinline)) void fn_00866d38(X86 *RECOMP_CTX c) {
    {   /* 00866d38 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x866d3au; recomp_jump(c, 0x866d4au); return; }  /* 00866d3a JNE 0x866d4a */
    c->eip = 0x866d3au; recomp_jump(c, 0x866d3cu); return;
}
__attribute__((noinline)) void fn_00866d3c(X86 *RECOMP_CTX c) {
    {   /* 00866d3c TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x866d3eu; recomp_jump(c, 0x866cf0u); return; }  /* 00866d3e JNE 0x866cf0 */
    c->eip = 0x866d3eu; recomp_jump(c, 0x866d40u); return;
}
__attribute__((noinline)) void fn_00866d40(X86 *RECOMP_CTX c) {
    {   /* 00866d40 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00866d41 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00866d42 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00866d43 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00866d44 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00866d47 RET 0x4 */
}
__attribute__((noinline)) void fn_00866d4a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00866d4a MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00866d4e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866d4f CALL 0x866310 */
        c->r[4] -= 4; wr32(c->r[4], 0x866d54u);
        recomp_call(c, 0x866310u);
    }
    c->eip = 0x866d4fu; recomp_jump(c, 0x866d54u); return;
}
__attribute__((noinline)) void fn_00866d54(X86 *RECOMP_CTX c) {
    {   /* 00866d54 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00866d55 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00866d56 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x866d56u; recomp_jump(c, 0x866d57u); return;
}
__attribute__((noinline)) void fn_00866d57(X86 *RECOMP_CTX c) {
    {   /* 00866d57 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x866d57u; recomp_jump(c, 0x866d58u); return;
}
__attribute__((noinline)) void fn_00866d58(X86 *RECOMP_CTX c) {
    {   /* 00866d58 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00866d5b RET 0x4 */
}
__attribute__((noinline)) void fn_00866d60(X86 *RECOMP_CTX c) {
    {   /* 00866d60 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 00866d61 MOV EBX,dword ptr [ESP + 0x8] */
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x20cu)));  /* 00866d65 MOVZX EAX,word ptr [EBX + 0x20c] */
    {   /* 00866d6c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866d6d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866d6e XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00866d70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[1];  /* 00866d72 MOV EBP,ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00866d74 MOV dword ptr [ESP + 0x10],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x866d78u; recomp_jump(c, 0x866dd3u); return; }  /* 00866d78 JBE 0x866dd3 */
    c->eip = 0x866d78u; recomp_jump(c, 0x866d7au); return;
}
__attribute__((noinline)) void fn_00866d7a(X86 *RECOMP_CTX c) {
    {   /* 00866d7a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x866d7bu; recomp_jump(c, 0x866d80u); return;  /* 00866d7b JMP 0x866d80 */
}
__attribute__((noinline)) void fn_00866d80(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x20au)));  /* 00866d80 MOVZX EAX,word ptr [EBX + 0x20a] */
    {   /* 00866d87 CMP EAX,EDI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x866d89u; recomp_jump(c, 0x866dc9u); return; }  /* 00866d89 JBE 0x866dc9 */
    c->eip = 0x866d89u; recomp_jump(c, 0x866d8bu); return;
}
__attribute__((noinline)) void fn_00866d8b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x204u));  /* 00866d8b MOV ECX,dword ptr [EBX + 0x204] */
    c->r[6] = rd32((c->r[1] + c->r[7] * 4u));  /* 00866d91 MOV ESI,dword ptr [ECX + EDI*0x4] */
    {   /* 00866d94 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866d96u; recomp_jump(c, 0x866dc9u); return; }  /* 00866d96 JE 0x866dc9 */
    c->eip = 0x866d96u; recomp_jump(c, 0x866d98u); return;
}
__attribute__((noinline)) void fn_00866d98(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00866d98 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00866d9a MOV ECX,ESI */
    {   /* 00866d9c CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x866d9fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866d9cu; recomp_jump(c, 0x866d9fu); return;
}
__attribute__((noinline)) void fn_00866d9f(X86 *RECOMP_CTX c) {
    {   /* 00866d9f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866da1u; recomp_jump(c, 0x866db1u); return; }  /* 00866da1 JE 0x866db1 */
    c->eip = 0x866da1u; recomp_jump(c, 0x866da3u); return;
}
__attribute__((noinline)) void fn_00866da3(X86 *RECOMP_CTX c) {
    {   /* 00866da3 CMP EAX,0xb49304 */
        uint32_t a_ = c->r[0], b_ = 0xb49304u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866da8u; recomp_jump(c, 0x866dd9u); return; }  /* 00866da8 JE 0x866dd9 */
    c->eip = 0x866da8u; recomp_jump(c, 0x866daau); return;
}
__attribute__((noinline)) void fn_00866daa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00866daa MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00866dad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x866dafu; recomp_jump(c, 0x866da3u); return; }  /* 00866daf JNE 0x866da3 */
    c->eip = 0x866dafu; recomp_jump(c, 0x866db1u); return;
}
__attribute__((noinline)) void fn_00866db1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00866db1 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00866db3 MOV ECX,ESI */
    {   /* 00866db5 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x866db8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866db5u; recomp_jump(c, 0x866db8u); return;
}
__attribute__((noinline)) void fn_00866db8(X86 *RECOMP_CTX c) {
    {   /* 00866db8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866dbau; recomp_jump(c, 0x866dc9u); return; }  /* 00866dba JE 0x866dc9 */
    c->eip = 0x866dbau; recomp_jump(c, 0x866dbcu); return;
}
__attribute__((noinline)) void fn_00866dbc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00866dbc MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00866dc0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866dc1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00866dc2 MOV ECX,EBP */
    {   /* 00866dc4 CALL 0x866d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x866dc9u);
        recomp_call(c, 0x866d60u);
    }
    c->eip = 0x866dc4u; recomp_jump(c, 0x866dc9u); return;
}
__attribute__((noinline)) void fn_00866dc9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00866dc9 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 00866dcd INC EDI */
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
    {   /* 00866dce CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x866dd0u; recomp_jump(c, 0x866d80u); return; }  /* 00866dd0 JB 0x866d80 */
    c->eip = 0x866dd0u; recomp_jump(c, 0x866dd2u); return;
}
__attribute__((noinline)) void fn_00866dd2(X86 *RECOMP_CTX c) {
    {   /* 00866dd2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x866dd2u; recomp_jump(c, 0x866dd3u); return;
}
__attribute__((noinline)) void fn_00866dd3(X86 *RECOMP_CTX c) {
    {   /* 00866dd3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00866dd4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00866dd5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00866dd6 RET 0x8 */
}
__attribute__((noinline)) void fn_00866dd9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 00866dd9 MOV AL,byte ptr [ESP + 0x18] */
    {   /* 00866ddd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[5];  /* 00866ddf MOV ECX,EBP */
    if (c->eflags_zf) { c->eip = 0x866de1u; recomp_jump(c, 0x866debu); return; }  /* 00866de1 JE 0x866deb */
    c->eip = 0x866de1u; recomp_jump(c, 0x866de3u); return;
}
__attribute__((noinline)) void fn_00866de3(X86 *RECOMP_CTX c) {
    {   /* 00866de3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866de4 CALL 0x866cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x866de9u);
        recomp_call(c, 0x866cd0u);
    }
    c->eip = 0x866de4u; recomp_jump(c, 0x866de9u); return;
}
__attribute__((noinline)) void fn_00866de9(X86 *RECOMP_CTX c) {
    c->eip = 0x866de9u; recomp_jump(c, 0x866dc9u); return;  /* 00866de9 JMP 0x866dc9 */
}
__attribute__((noinline)) void fn_00866deb(X86 *RECOMP_CTX c) {
    {   /* 00866deb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866ded PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866dee CALL 0x865480 */
        c->r[4] -= 4; wr32(c->r[4], 0x866df3u);
        recomp_call(c, 0x865480u);
    }
    c->eip = 0x866deeu; recomp_jump(c, 0x866df3u); return;
}
__attribute__((noinline)) void fn_00866df3(X86 *RECOMP_CTX c) {
    c->eip = 0x866df3u; recomp_jump(c, 0x866dc9u); return;  /* 00866df3 JMP 0x866dc9 */
}
__attribute__((noinline)) void fn_00866e00(X86 *RECOMP_CTX c) {
    {   /* 00866e00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866e01 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00866e02 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00866e06 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 00866e08 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x866e0au; recomp_jump(c, 0x866e65u); return; }  /* 00866e0a JE 0x866e65 */
    c->eip = 0x866e0au; recomp_jump(c, 0x866e0cu); return;
}
__attribute__((noinline)) void fn_00866e0c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f600u)) & 0xffu);  /* 00866e0c MOV AL,byte ptr [0xb4f600] */
    {   /* 00866e11 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866e12 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00866e14 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866e16u; recomp_jump(c, 0x866e36u); return; }  /* 00866e16 JE 0x866e36 */
    c->eip = 0x866e16u; recomp_jump(c, 0x866e18u); return;
}
__attribute__((noinline)) void fn_00866e18(X86 *RECOMP_CTX c) {
    {   /* 00866e18 PUSH 0xb4f680 */
        uint32_t v_ = 0xb4f680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866e1d CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x866e23u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866e1du; recomp_jump(c, 0x866e23u); return;
}
__attribute__((noinline)) void fn_00866e23(X86 *RECOMP_CTX c) {
    {   /* 00866e23 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x866e29u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866e23u; recomp_jump(c, 0x866e29u); return;
}
__attribute__((noinline)) void fn_00866e29(X86 *RECOMP_CTX c) {
    wr32(0xb4f6f8u, (uint32_t)(c->r[0]));  /* 00866e29 MOV dword ptr [0xb4f6f8],EAX */
    {   /* 00866e2e INC dword ptr [0xb4f6fc] */
        uint32_t ad_ = 0xb4f6fcu;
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
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00866e34 MOV BL,0x1 */
    c->eip = 0x866e34u; recomp_jump(c, 0x866e36u); return;
}
__attribute__((noinline)) void fn_00866e36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00866e36 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 00866e3a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866e3b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00866e3c MOV ECX,ESI */
    {   /* 00866e3e CALL 0x866d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x866e43u);
        recomp_call(c, 0x866d60u);
    }
    c->eip = 0x866e3eu; recomp_jump(c, 0x866e43u); return;
}
__attribute__((noinline)) void fn_00866e43(X86 *RECOMP_CTX c) {
    {   /* 00866e43 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00866e45 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x866e46u; recomp_jump(c, 0x866e65u); return; }  /* 00866e46 JE 0x866e65 */
    c->eip = 0x866e46u; recomp_jump(c, 0x866e48u); return;
}
__attribute__((noinline)) void fn_00866e48(X86 *RECOMP_CTX c) {
    {   /* 00866e48 DEC dword ptr [0xb4f6fc] */
        uint32_t ad_ = 0xb4f6fcu;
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
    if (!c->eflags_zf) { c->eip = 0x866e4eu; recomp_jump(c, 0x866e5au); return; }  /* 00866e4e JNE 0x866e5a */
    c->eip = 0x866e4eu; recomp_jump(c, 0x866e50u); return;
}
__attribute__((noinline)) void fn_00866e50(X86 *RECOMP_CTX c) {
    wr32(0xb4f6f8u, (uint32_t)(0x0u));  /* 00866e50 MOV dword ptr [0xb4f6f8],0x0 */
    c->eip = 0x866e50u; recomp_jump(c, 0x866e5au); return;
}
__attribute__((noinline)) void fn_00866e5a(X86 *RECOMP_CTX c) {
    {   /* 00866e5a PUSH 0xb4f680 */
        uint32_t v_ = 0xb4f680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866e5f CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x866e65u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x866e5fu; recomp_jump(c, 0x866e65u); return;
}
__attribute__((noinline)) void fn_00866e65(X86 *RECOMP_CTX c) {
    {   /* 00866e65 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00866e66 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00866e67 RET 0x8 */
}
__attribute__((noinline)) void fn_00866e70(X86 *RECOMP_CTX c) {
    {   /* 00866e70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00866e71 MOV ESI,ECX */
    {   /* 00866e73 CALL 0x8664c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x866e78u);
        recomp_call(c, 0x8664c0u);
    }
    c->eip = 0x866e73u; recomp_jump(c, 0x866e78u); return;
}
__attribute__((noinline)) void fn_00866e78(X86 *RECOMP_CTX c) {
    {   /* 00866e78 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866e7du; recomp_jump(c, 0x866e88u); return; }  /* 00866e7d JE 0x866e88 */
    c->eip = 0x866e7du; recomp_jump(c, 0x866e7fu); return;
}
__attribute__((noinline)) void fn_00866e7f(X86 *RECOMP_CTX c) {
    {   /* 00866e7f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866e80 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x866e85u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x866e80u; recomp_jump(c, 0x866e85u); return;
}
__attribute__((noinline)) void fn_00866e85(X86 *RECOMP_CTX c) {
    {   /* 00866e85 ADD ESP,0x4 */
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
    c->eip = 0x866e85u; recomp_jump(c, 0x866e88u); return;
}
__attribute__((noinline)) void fn_00866e88(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00866e88 MOV EAX,ESI */
    {   /* 00866e8a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00866e8b RET 0x4 */
}
__attribute__((noinline)) void fn_00866e90(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 00866e90 FLD float ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[1] + 0xdcu)));  /* 00866e94 FLD float ptr [ECX + 0xdc] */
    {   /* 00866e9a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00866e9c FNSTSW AX */
    {   /* 00866e9e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x866ea1u; recomp_jump(c, 0x866f31u); return; }  /* 00866ea1 JNP 0x866f31 */
    c->eip = 0x866ea1u; recomp_jump(c, 0x866ea7u); return;
}
__attribute__((noinline)) void fn_00866ea7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 00866ea7 MOV AL,byte ptr [ESP + 0x8] */
    {   /* 00866eab TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x866eadu; recomp_jump(c, 0x866ec6u); return; }  /* 00866ead JE 0x866ec6 */
    c->eip = 0x866eadu; recomp_jump(c, 0x866eafu); return;
}
__attribute__((noinline)) void fn_00866eaf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00866eaf MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0xe0u), (uint32_t)(0x3f800000u));  /* 00866eb3 MOV dword ptr [ECX + 0xe0],0x3f800000 */
    wr32((c->r[1] + 0xdcu), (uint32_t)(c->r[0]));  /* 00866ebd MOV dword ptr [ECX + 0xdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00866ec3 RET 0x8 */
}
__attribute__((noinline)) void fn_00866ec6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0xe0u)));  /* 00866ec6 FLD float ptr [ECX + 0xe0] */
    {   /* 00866ecc FDIV float ptr [0xad1f88] */
        double v_ = (double)rdf32(0xad1f88u);
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fpush_st(c, 0);  /* 00866ed2 FLD ST0 */
    {   /* 00866ed4 FCOMP double ptr [0x9fb158] */
        fcom(c, ST(c, 0), rdf64(0x9fb158u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00866eda FNSTSW AX */
    {   /* 00866edc TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x866edfu; recomp_jump(c, 0x866efeu); return; }  /* 00866edf JNP 0x866efe */
    c->eip = 0x866edfu; recomp_jump(c, 0x866ee1u); return;
}
__attribute__((noinline)) void fn_00866ee1(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 00866ee1 FLD ST0 */
    fpush(c, rdf64(0x9ebfb8u));  /* 00866ee3 FLD double ptr [0x9ebfb8] */
    {   /* 00866ee9 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00866eeb FNSTSW AX */
    fdrop(c);  /* 00866eed FSTP ST0 */
    {   /* 00866eef TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x866ef2u; recomp_jump(c, 0x866efeu); return; }  /* 00866ef2 JP 0x866efe */
    c->eip = 0x866ef2u; recomp_jump(c, 0x866ef4u); return;
}
__attribute__((noinline)) void fn_00866ef4(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00866ef4 FSTP ST0 */
    fpush(c, rdf64(0x9ebfb8u));  /* 00866ef6 FLD double ptr [0x9ebfb8] */
    c->eip = 0x866efcu; recomp_jump(c, 0x866f15u); return;  /* 00866efc JMP 0x866f15 */
}
__attribute__((noinline)) void fn_00866efe(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 00866efe FLD ST0 */
    {   /* 00866f00 FCOMP double ptr [0x9fb158] */
        fcom(c, ST(c, 0), rdf64(0x9fb158u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00866f06 FNSTSW AX */
    {   /* 00866f08 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x866f0bu; recomp_jump(c, 0x866f15u); return; }  /* 00866f0b JP 0x866f15 */
    c->eip = 0x866f0bu; recomp_jump(c, 0x866f0du); return;
}
__attribute__((noinline)) void fn_00866f0d(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00866f0d FSTP ST0 */
    fpush(c, rdf64(0x9fb158u));  /* 00866f0f FLD double ptr [0x9fb158] */
    c->eip = 0x866f0fu; recomp_jump(c, 0x866f15u); return;
}
__attribute__((noinline)) void fn_00866f15(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00866f15 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00866f19 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 00866f1f FMUL float ptr [0xad1f88] */
        double v_ = (double)rdf32(0xad1f88u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[1] + 0xdcu), (uint32_t)(c->r[0]));  /* 00866f25 MOV dword ptr [ECX + 0xdc],EAX */
    {   /* 00866f2b FSTP float ptr [ECX + 0xe0] */
        wrf32((c->r[1] + 0xe0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x866f2bu; recomp_jump(c, 0x866f31u); return;
}
__attribute__((noinline)) void fn_00866f31(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00866f31 RET 0x8 */
}
__attribute__((noinline)) void fn_00866f50(X86 *RECOMP_CTX c) {
    {   /* 00866f50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866f52 PUSH 0x98eb28 */
        uint32_t v_ = 0x98eb28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00866f57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00866f5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00866f5e MOV dword ptr FS:[0x0],ESP */
    {   /* 00866f65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866f66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00866f67 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00866f69 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa58d98u));  /* 00866f6d MOV dword ptr [ESI],0xa58d98 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00866f73 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 00866f7b CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x866f80u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x866f7bu; recomp_jump(c, 0x866f80u); return;
}
__attribute__((noinline)) void fn_00866f80(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00866f80 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa58d8cu));  /* 00866f84 MOV dword ptr [ESI],0xa58d8c */
    {   /* 00866f8a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00866f8b MOV dword ptr FS:[0x0],ECX */
    {   /* 00866f92 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00866f95 RET */
}
__attribute__((noinline)) void fn_00866fb0(X86 *RECOMP_CTX c) {
    {   /* 00866fb0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866fb2 PUSH 0x98eb48 */
        uint32_t v_ = 0x98eb48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00866fb7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00866fbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00866fbe MOV dword ptr FS:[0x0],ESP */
    {   /* 00866fc5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00866fc6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00866fc7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00866fc9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa58db0u));  /* 00866fcd MOV dword ptr [ESI],0xa58db0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00866fd3 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 00866fdb CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x866fe0u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x866fdbu; recomp_jump(c, 0x866fe0u); return;
}
__attribute__((noinline)) void fn_00866fe0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00866fe0 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa58da4u));  /* 00866fe4 MOV dword ptr [ESI],0xa58da4 */
    {   /* 00866fea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00866feb MOV dword ptr FS:[0x0],ECX */
    {   /* 00866ff2 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00866ff5 RET */
}
__attribute__((noinline)) void fn_00867040(X86 *RECOMP_CTX c) {
    {   /* 00867040 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867042 PUSH 0x98eb11 */
        uint32_t v_ = 0x98eb11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00867047 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0086704d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0086704e MOV dword ptr FS:[0x0],ESP */
    {   /* 00867055 SUB ESP,0x8 */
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
    {   /* 00867058 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867059 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086705a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086705b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0086705d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0086705e MOV EDI,ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 00867060 MOV dword ptr [ESP + 0x10],EBX */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 00867064 MOV EBP,dword ptr [EDI + 0x4] */
    c->r[0] = rd32(c->r[5]);  /* 00867067 MOV EAX,dword ptr [EBP] */
    {   /* 0086706a CMP EAX,EBX */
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
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0086706c MOV dword ptr [EDI + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x86706fu; recomp_jump(c, 0x867076u); return; }  /* 0086706f JE 0x867076 */
    c->eip = 0x86706fu; recomp_jump(c, 0x867071u); return;
}
__attribute__((noinline)) void fn_00867071(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 00867071 MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x867074u; recomp_jump(c, 0x867079u); return;  /* 00867074 JMP 0x867079 */
}
__attribute__((noinline)) void fn_00867076(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 00867076 MOV dword ptr [EDI + 0x8],EBX */
    c->eip = 0x867076u; recomp_jump(c, 0x867079u); return;
}
__attribute__((noinline)) void fn_00867079(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 00867079 MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 0086707c CMP ESI,EBX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0086707e MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x867082u; recomp_jump(c, 0x86708eu); return; }  /* 00867082 JE 0x86708e */
    c->eip = 0x867082u; recomp_jump(c, 0x867084u); return;
}
__attribute__((noinline)) void fn_00867084(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00867084 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00867087 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867088 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x86708eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867088u; recomp_jump(c, 0x86708eu); return;
}
__attribute__((noinline)) void fn_0086708e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0086708e MOV EDX,dword ptr [EDI] */
    {   /* 00867090 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00867091 MOV ECX,EDI */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x1u));  /* 00867093 MOV dword ptr [ESP + 0x24],0x1 */
    {   /* 0086709b CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x86709eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86709bu; recomp_jump(c, 0x86709eu); return;
}
__attribute__((noinline)) void fn_0086709e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0086709e MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 008670a1 DEC ECX */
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
    {   /* 008670a2 CMP ESI,EBX */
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
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[1]));  /* 008670a4 MOV dword ptr [EDI + 0xc],ECX */
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 008670a7 MOV EDI,dword ptr [ESP + 0x28] */
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 008670ab MOV dword ptr [EDI],ESI */
    if (c->eflags_zf) { c->eip = 0x8670adu; recomp_jump(c, 0x8670b9u); return; }  /* 008670ad JE 0x8670b9 */
    c->eip = 0x8670adu; recomp_jump(c, 0x8670afu); return;
}
__attribute__((noinline)) void fn_008670af(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 008670af LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 008670b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008670b3 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8670b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8670b3u; recomp_jump(c, 0x8670b9u); return;
}
__attribute__((noinline)) void fn_008670b9(X86 *RECOMP_CTX c) {
    {   /* 008670b9 CMP ESI,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(0x1u));  /* 008670bb MOV dword ptr [ESP + 0x10],0x1 */
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 008670c3 MOV byte ptr [ESP + 0x20],BL */
    if (c->eflags_zf) { c->eip = 0x8670c7u; recomp_jump(c, 0x8670dfu); return; }  /* 008670c7 JE 0x8670df */
    c->eip = 0x8670c7u; recomp_jump(c, 0x8670c9u); return;
}
__attribute__((noinline)) void fn_008670c9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 008670c9 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 008670cc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008670cd CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8670d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8670cdu; recomp_jump(c, 0x8670d3u); return;
}
__attribute__((noinline)) void fn_008670d3(X86 *RECOMP_CTX c) {
    {   /* 008670d3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8670d5u; recomp_jump(c, 0x8670dfu); return; }  /* 008670d5 JNE 0x8670df */
    c->eip = 0x8670d5u; recomp_jump(c, 0x8670d7u); return;
}
__attribute__((noinline)) void fn_008670d7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008670d7 MOV EDX,dword ptr [ESI] */
    {   /* 008670d9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008670db MOV ECX,ESI */
    {   /* 008670dd CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8670dfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8670ddu; recomp_jump(c, 0x8670dfu); return;
}
__attribute__((noinline)) void fn_008670df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008670df MOV ECX,dword ptr [ESP + 0x18] */
    c->r[0] = c->r[7];  /* 008670e3 MOV EAX,EDI */
    {   /* 008670e5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008670e6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008670e7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008670e8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008670e9 MOV dword ptr FS:[0x0],ECX */
    {   /* 008670f0 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008670f3 RET 0x4 */
}
__attribute__((noinline)) void fn_00867100(X86 *RECOMP_CTX c) {
    {   /* 00867100 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867102 PUSH 0x98eb11 */
        uint32_t v_ = 0x98eb11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00867107 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0086710d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0086710e MOV dword ptr FS:[0x0],ESP */
    {   /* 00867115 SUB ESP,0x8 */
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
    {   /* 00867118 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867119 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086711a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0086711b MOV EDI,ECX */
    {   /* 0086711d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0086711f MOV dword ptr [ESP + 0xc],ECX */
    c->r[5] = rd32((c->r[7] + 0x8u));  /* 00867123 MOV EBP,dword ptr [EDI + 0x8] */
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 00867126 MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 00867129 CMP EAX,ECX */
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
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[0]));  /* 0086712b MOV dword ptr [EDI + 0x8],EAX */
    if (c->eflags_zf) { c->eip = 0x86712eu; recomp_jump(c, 0x867134u); return; }  /* 0086712e JE 0x867134 */
    c->eip = 0x86712eu; recomp_jump(c, 0x867130u); return;
}
__attribute__((noinline)) void fn_00867130(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00867130 MOV dword ptr [EAX],ECX */
    c->eip = 0x867132u; recomp_jump(c, 0x867137u); return;  /* 00867132 JMP 0x867137 */
}
__attribute__((noinline)) void fn_00867134(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[1]));  /* 00867134 MOV dword ptr [EDI + 0x4],ECX */
    c->eip = 0x867134u; recomp_jump(c, 0x867137u); return;
}
__attribute__((noinline)) void fn_00867137(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 00867137 MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 0086713a CMP ESI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0086713c MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x867140u; recomp_jump(c, 0x86714cu); return; }  /* 00867140 JE 0x86714c */
    c->eip = 0x867140u; recomp_jump(c, 0x867142u); return;
}
__attribute__((noinline)) void fn_00867142(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00867142 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00867145 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867146 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x86714cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867146u; recomp_jump(c, 0x86714cu); return;
}
__attribute__((noinline)) void fn_0086714c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0086714c MOV EDX,dword ptr [EDI] */
    {   /* 0086714e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0086714f MOV ECX,EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x1u));  /* 00867151 MOV dword ptr [ESP + 0x20],0x1 */
    {   /* 00867159 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x86715cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867159u; recomp_jump(c, 0x86715cu); return;
}
__attribute__((noinline)) void fn_0086715c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0086715c MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 0086715f DEC ECX */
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
    {   /* 00867160 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[1]));  /* 00867162 MOV dword ptr [EDI + 0xc],ECX */
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 00867165 MOV EDI,dword ptr [ESP + 0x24] */
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 00867169 MOV dword ptr [EDI],ESI */
    if (c->eflags_zf) { c->eip = 0x86716bu; recomp_jump(c, 0x867177u); return; }  /* 0086716b JE 0x867177 */
    c->eip = 0x86716bu; recomp_jump(c, 0x86716du); return;
}
__attribute__((noinline)) void fn_0086716d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0086716d LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00867170 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867171 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x867177u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867171u; recomp_jump(c, 0x867177u); return;
}
__attribute__((noinline)) void fn_00867177(X86 *RECOMP_CTX c) {
    {   /* 00867177 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x1u));  /* 00867179 MOV dword ptr [ESP + 0xc],0x1 */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x0u));  /* 00867181 MOV byte ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x867186u; recomp_jump(c, 0x86719eu); return; }  /* 00867186 JE 0x86719e */
    c->eip = 0x867186u; recomp_jump(c, 0x867188u); return;
}
__attribute__((noinline)) void fn_00867188(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 00867188 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0086718b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086718c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x867192u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86718cu; recomp_jump(c, 0x867192u); return;
}
__attribute__((noinline)) void fn_00867192(X86 *RECOMP_CTX c) {
    {   /* 00867192 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867194u; recomp_jump(c, 0x86719eu); return; }  /* 00867194 JNE 0x86719e */
    c->eip = 0x867194u; recomp_jump(c, 0x867196u); return;
}
__attribute__((noinline)) void fn_00867196(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00867196 MOV EDX,dword ptr [ESI] */
    {   /* 00867198 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0086719a MOV ECX,ESI */
    {   /* 0086719c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x86719eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86719cu; recomp_jump(c, 0x86719eu); return;
}
__attribute__((noinline)) void fn_0086719e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0086719e MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = c->r[7];  /* 008671a2 MOV EAX,EDI */
    {   /* 008671a4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008671a5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008671a6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008671a7 MOV dword ptr FS:[0x0],ECX */
    {   /* 008671ae ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008671b1 RET 0x4 */
}
__attribute__((noinline)) void fn_008671c0(X86 *RECOMP_CTX c) {
    {   /* 008671c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008671c1 MOV ESI,ECX */
    {   /* 008671c3 CALL 0x866f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8671c8u);
        recomp_call(c, 0x866f50u);
    }
    c->eip = 0x8671c3u; recomp_jump(c, 0x8671c8u); return;
}
__attribute__((noinline)) void fn_008671c8(X86 *RECOMP_CTX c) {
    {   /* 008671c8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8671cdu; recomp_jump(c, 0x8671d8u); return; }  /* 008671cd JE 0x8671d8 */
    c->eip = 0x8671cdu; recomp_jump(c, 0x8671cfu); return;
}
__attribute__((noinline)) void fn_008671cf(X86 *RECOMP_CTX c) {
    {   /* 008671cf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008671d0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8671d5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x8671d0u; recomp_jump(c, 0x8671d5u); return;
}
__attribute__((noinline)) void fn_008671d5(X86 *RECOMP_CTX c) {
    {   /* 008671d5 ADD ESP,0x4 */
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
    c->eip = 0x8671d5u; recomp_jump(c, 0x8671d8u); return;
}
__attribute__((noinline)) void fn_008671d8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 008671d8 MOV EAX,ESI */
    {   /* 008671da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008671db RET 0x4 */
}
__attribute__((noinline)) void fn_008671e0(X86 *RECOMP_CTX c) {
    {   /* 008671e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008671e1 MOV ESI,ECX */
    {   /* 008671e3 CALL 0x866fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8671e8u);
        recomp_call(c, 0x866fb0u);
    }
    c->eip = 0x8671e3u; recomp_jump(c, 0x8671e8u); return;
}
__attribute__((noinline)) void fn_008671e8(X86 *RECOMP_CTX c) {
    {   /* 008671e8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8671edu; recomp_jump(c, 0x8671f8u); return; }  /* 008671ed JE 0x8671f8 */
    c->eip = 0x8671edu; recomp_jump(c, 0x8671efu); return;
}
__attribute__((noinline)) void fn_008671ef(X86 *RECOMP_CTX c) {
    {   /* 008671ef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008671f0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8671f5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x8671f0u; recomp_jump(c, 0x8671f5u); return;
}
__attribute__((noinline)) void fn_008671f5(X86 *RECOMP_CTX c) {
    {   /* 008671f5 ADD ESP,0x4 */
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
    c->eip = 0x8671f5u; recomp_jump(c, 0x8671f8u); return;
}
__attribute__((noinline)) void fn_008671f8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 008671f8 MOV EAX,ESI */
    {   /* 008671fa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008671fb RET 0x4 */
}
__attribute__((noinline)) void fn_00867200(X86 *RECOMP_CTX c) {
    {   /* 00867200 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[1] + 0x100u));  /* 00867201 MOV EAX,dword ptr [ECX + 0x100] */
    {   /* 00867207 TEST byte ptr [EAX + 0x100],0x1 */
        uint32_t r_ = (rd8((c->r[0] + 0x100u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86720eu; recomp_jump(c, 0x86738du); return; }  /* 0086720e JNE 0x86738d */
    c->eip = 0x86720eu; recomp_jump(c, 0x867214u); return;
}
__attribute__((noinline)) void fn_00867214(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xe8u));  /* 00867214 MOV ECX,dword ptr [ECX + 0xe8] */
    {   /* 0086721a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86721cu; recomp_jump(c, 0x86738du); return; }  /* 0086721c JE 0x86738d */
    c->eip = 0x86721cu; recomp_jump(c, 0x867222u); return;
}
__attribute__((noinline)) void fn_00867222(X86 *RECOMP_CTX c) {
    {   /* 00867222 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867223 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867224 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867225 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x867226u; recomp_jump(c, 0x867230u); return;  /* 00867226 JMP 0x867230 */
}
__attribute__((noinline)) void fn_00867228(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00867228 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[4] = c->r[4];  /* 0086722c LEA ESP,dword ptr [ESP] */
    c->eip = 0x86722cu; recomp_jump(c, 0x867230u); return;
}
__attribute__((noinline)) void fn_00867230(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[1] + 0x8u));  /* 00867230 MOV EBP,dword ptr [ECX + 0x8] */
    {   /* 00867233 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[1] + 0x8u);  /* 00867235 LEA EAX,dword ptr [ECX + 0x8] */
    c->r[1] = rd32(c->r[1]);  /* 00867238 MOV ECX,dword ptr [ECX] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0086723a MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x86723eu; recomp_jump(c, 0x86737du); return; }  /* 0086723e JE 0x86737d */
    c->eip = 0x86723eu; recomp_jump(c, 0x867244u); return;
}
__attribute__((noinline)) void fn_00867244(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x210u));  /* 00867244 MOV ESI,dword ptr [EBP + 0x210] */
    {   /* 0086724a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86724cu; recomp_jump(c, 0x86737du); return; }  /* 0086724c JE 0x86737d */
    c->eip = 0x86724cu; recomp_jump(c, 0x867252u); return;
}
__attribute__((noinline)) void fn_00867252(X86 *RECOMP_CTX c) {
    {   /* 00867252 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00867254 MOV ECX,EBP */
    {   /* 00867256 CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x86725bu);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x867256u; recomp_jump(c, 0x86725bu); return;
}
__attribute__((noinline)) void fn_0086725b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0086725b MOV EDI,EAX */
    c->r[0] = rd32((c->r[7] + 0x1ccu));  /* 0086725d MOV EAX,dword ptr [EDI + 0x1cc] */
    {   /* 00867263 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867265u; recomp_jump(c, 0x867280u); return; }  /* 00867265 JNE 0x867280 */
    c->eip = 0x867265u; recomp_jump(c, 0x867267u); return;
}
__attribute__((noinline)) void fn_00867267(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f1a0u);  /* 00867267 MOV EAX,dword ptr [0xb4f1a0] */
    {   /* 0086726c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86726eu; recomp_jump(c, 0x867278u); return; }  /* 0086726e JE 0x867278 */
    c->eip = 0x86726eu; recomp_jump(c, 0x867270u); return;
}
__attribute__((noinline)) void fn_00867270(X86 *RECOMP_CTX c) {
    {   /* 00867270 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867271 CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x867273u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867271u; recomp_jump(c, 0x867273u); return;
}
__attribute__((noinline)) void fn_00867273(X86 *RECOMP_CTX c) {
    {   /* 00867273 ADD ESP,0x4 */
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
    c->eip = 0x867276u; recomp_jump(c, 0x86727au); return;  /* 00867276 JMP 0x86727a */
}
__attribute__((noinline)) void fn_00867278(X86 *RECOMP_CTX c) {
    {   /* 00867278 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x867278u; recomp_jump(c, 0x86727au); return;
}
__attribute__((noinline)) void fn_0086727a(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x1ccu), (uint32_t)(c->r[0]));  /* 0086727a MOV dword ptr [EDI + 0x1cc],EAX */
    c->eip = 0x86727au; recomp_jump(c, 0x867280u); return;
}
__attribute__((noinline)) void fn_00867280(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1ccu));  /* 00867280 MOV ECX,dword ptr [EDI + 0x1cc] */
    c->r[0] = rd32(0xad1f80u);  /* 00867286 MOV EAX,dword ptr [0xad1f80] */
    c->r[2] = 0x1u;  /* 0086728b MOV EDX,0x1 */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 00867290 SHL EDX,CL */
    {   /* 00867292 TEST EDX,EAX */
        uint32_t r_ = (c->r[2] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867294u; recomp_jump(c, 0x86737du); return; }  /* 00867294 JE 0x86737d */
    c->eip = 0x867294u; recomp_jump(c, 0x86729au); return;
}
__attribute__((noinline)) void fn_0086729a(X86 *RECOMP_CTX c) {
    {   /* 0086729a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86729cu; recomp_jump(c, 0x86737du); return; }  /* 0086729c JE 0x86737d */
    c->eip = 0x86729cu; recomp_jump(c, 0x8672a2u); return;
}
__attribute__((noinline)) void fn_008672a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae8000u);  /* 008672a2 MOV EAX,dword ptr [0xae8000] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 008672a7 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 008672aa CALL 0x7b70a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8672afu);
        recomp_call(c, 0x7b70a0u);
    }
    c->eip = 0x8672aau; recomp_jump(c, 0x8672afu); return;
}
__attribute__((noinline)) void fn_008672af(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008672af MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 008672b1 MOV ECX,ESI */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 008672b3 MOV BL,AL */
    {   /* 008672b5 CALL dword ptr [EDX + 0x1c] */
        uint32_t t_ = rd32((c->r[2] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8672b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8672b5u; recomp_jump(c, 0x8672b8u); return;
}
__attribute__((noinline)) void fn_008672b8(X86 *RECOMP_CTX c) {
    {   /* 008672b8 CMP EAX,0x1 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8672bbu; recomp_jump(c, 0x867317u); return; }  /* 008672bb JL 0x867317 */
    c->eip = 0x8672bbu; recomp_jump(c, 0x8672bdu); return;
}
__attribute__((noinline)) void fn_008672bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008672bd MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 008672bf MOV ECX,ESI */
    {   /* 008672c1 CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8672c4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8672c1u; recomp_jump(c, 0x8672c4u); return;
}
__attribute__((noinline)) void fn_008672c4(X86 *RECOMP_CTX c) {
    {   /* 008672c4 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x8672c7u; recomp_jump(c, 0x867317u); return; }  /* 008672c7 JG 0x867317 */
    c->eip = 0x8672c7u; recomp_jump(c, 0x8672c9u); return;
}
__attribute__((noinline)) void fn_008672c9(X86 *RECOMP_CTX c) {
    {   /* 008672c9 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8672cbu; recomp_jump(c, 0x867371u); return; }  /* 008672cb JNE 0x867371 */
    c->eip = 0x8672cbu; recomp_jump(c, 0x8672d1u); return;
}
__attribute__((noinline)) void fn_008672d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20cu));  /* 008672d1 MOV ECX,dword ptr [EBP + 0x20c] */
    {   /* 008672d7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008672d9 CMP ECX,EAX */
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
    {   /* 008672db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xb4f1a8u, (uint32_t)(c->r[0]));  /* 008672dc MOV dword ptr [0xb4f1a8],EAX */
    if (c->eflags_zf) { c->eip = 0x8672e1u; recomp_jump(c, 0x8672f1u); return; }  /* 008672e1 JE 0x8672f1 */
    c->eip = 0x8672e1u; recomp_jump(c, 0x8672e3u); return;
}
__attribute__((noinline)) void fn_008672e3(X86 *RECOMP_CTX c) {
    wr32(0xb4f174u, (uint32_t)(0x14u));  /* 008672e3 MOV dword ptr [0xb4f174],0x14 */
    {   /* 008672ed PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8672efu; recomp_jump(c, 0x8672fdu); return;  /* 008672ef JMP 0x8672fd */
}
__attribute__((noinline)) void fn_008672f1(X86 *RECOMP_CTX c) {
    wr32(0xb4f174u, (uint32_t)(0x10u));  /* 008672f1 MOV dword ptr [0xb4f174],0x10 */
    {   /* 008672fb PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x8672fbu; recomp_jump(c, 0x8672fdu); return;
}
__attribute__((noinline)) void fn_008672fd(X86 *RECOMP_CTX c) {
    {   /* 008672fd CALL 0x879c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x867302u);
        recomp_call(c, 0x879c30u);
    }
    c->eip = 0x8672fdu; recomp_jump(c, 0x867302u); return;
}
__attribute__((noinline)) void fn_00867302(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00867302 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 00867305 MOV EDX,dword ptr [ECX] */
    {   /* 00867307 ADD ESP,0x8 */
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
    {   /* 0086730a CALL dword ptr [EDX + 0x48] */
        uint32_t t_ = rd32((c->r[2] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x86730du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86730au; recomp_jump(c, 0x86730du); return;
}
__attribute__((noinline)) void fn_0086730d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0086730d MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[0] = rd32(c->r[1]);  /* 00867310 MOV EAX,dword ptr [ECX] */
    {   /* 00867312 CALL dword ptr [EAX + 0x48] */
        uint32_t t_ = rd32((c->r[0] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x867315u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867312u; recomp_jump(c, 0x867315u); return;
}
__attribute__((noinline)) void fn_00867315(X86 *RECOMP_CTX c) {
    c->eip = 0x867315u; recomp_jump(c, 0x867371u); return;  /* 00867315 JMP 0x867371 */
}
__attribute__((noinline)) void fn_00867317(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00867317 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00867319 MOV ECX,ESI */
    {   /* 0086731b CALL dword ptr [EDX + 0x1c] */
        uint32_t t_ = rd32((c->r[2] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x86731eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86731bu; recomp_jump(c, 0x86731eu); return;
}
__attribute__((noinline)) void fn_0086731e(X86 *RECOMP_CTX c) {
    {   /* 0086731e CMP EAX,0x1b */
        uint32_t a_ = c->r[0], b_ = 0x1bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867321u; recomp_jump(c, 0x86737du); return; }  /* 00867321 JNE 0x86737d */
    c->eip = 0x867321u; recomp_jump(c, 0x867323u); return;
}
__attribute__((noinline)) void fn_00867323(X86 *RECOMP_CTX c) {
    {   /* 00867323 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867325u; recomp_jump(c, 0x867371u); return; }  /* 00867325 JNE 0x867371 */
    c->eip = 0x867325u; recomp_jump(c, 0x867327u); return;
}
__attribute__((noinline)) void fn_00867327(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20cu));  /* 00867327 MOV ECX,dword ptr [EBP + 0x20c] */
    {   /* 0086732d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0086732f CMP ECX,EAX */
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
    {   /* 00867331 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xb4f1a8u, (uint32_t)(c->r[0]));  /* 00867332 MOV dword ptr [0xb4f1a8],EAX */
    if (c->eflags_zf) { c->eip = 0x867337u; recomp_jump(c, 0x86734au); return; }  /* 00867337 JE 0x86734a */
    c->eip = 0x867337u; recomp_jump(c, 0x867339u); return;
}
__attribute__((noinline)) void fn_00867339(X86 *RECOMP_CTX c) {
    wr32(0xb4f174u, (uint32_t)(0x155u));  /* 00867339 MOV dword ptr [0xb4f174],0x155 */
    {   /* 00867343 PUSH 0x155 */
        uint32_t v_ = 0x155u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x867348u; recomp_jump(c, 0x867359u); return;  /* 00867348 JMP 0x867359 */
}
__attribute__((noinline)) void fn_0086734a(X86 *RECOMP_CTX c) {
    wr32(0xb4f174u, (uint32_t)(0x154u));  /* 0086734a MOV dword ptr [0xb4f174],0x154 */
    {   /* 00867354 PUSH 0x154 */
        uint32_t v_ = 0x154u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x867354u; recomp_jump(c, 0x867359u); return;
}
__attribute__((noinline)) void fn_00867359(X86 *RECOMP_CTX c) {
    {   /* 00867359 CALL 0x89cbd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86735eu);
        recomp_call(c, 0x89cbd0u);
    }
    c->eip = 0x867359u; recomp_jump(c, 0x86735eu); return;
}
__attribute__((noinline)) void fn_0086735e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0086735e MOV ECX,dword ptr [ESI + 0x30] */
    c->r[0] = rd32(c->r[1]);  /* 00867361 MOV EAX,dword ptr [ECX] */
    {   /* 00867363 ADD ESP,0x8 */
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
    {   /* 00867366 CALL dword ptr [EAX + 0x48] */
        uint32_t t_ = rd32((c->r[0] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x867369u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867366u; recomp_jump(c, 0x867369u); return;
}
__attribute__((noinline)) void fn_00867369(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 00867369 MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 0086736c MOV EDX,dword ptr [ECX] */
    {   /* 0086736e CALL dword ptr [EDX + 0x48] */
        uint32_t t_ = rd32((c->r[2] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x867371u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86736eu; recomp_jump(c, 0x867371u); return;
}
__attribute__((noinline)) void fn_00867371(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00867371 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00867375 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00867376 MOV ECX,EBP */
    {   /* 00867378 CALL 0x6fd080 */
        c->r[4] -= 4; wr32(c->r[4], 0x86737du);
        recomp_call(c, 0x6fd080u);
    }
    c->eip = 0x867378u; recomp_jump(c, 0x86737du); return;
}
__attribute__((noinline)) void fn_0086737d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0086737d MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00867381 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867383u; recomp_jump(c, 0x867228u); return; }  /* 00867383 JNE 0x867228 */
    c->eip = 0x867383u; recomp_jump(c, 0x867389u); return;
}
__attribute__((noinline)) void fn_00867389(X86 *RECOMP_CTX c) {
    {   /* 00867389 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0086738a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0086738b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0086738c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x86738cu; recomp_jump(c, 0x86738du); return;
}
__attribute__((noinline)) void fn_0086738d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0086738d MOV AL,0x1 */
    {   /* 0086738f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00867390 RET 0x4 */
}
__attribute__((noinline)) void fn_008673a0(X86 *RECOMP_CTX c) {
    {   /* 008673a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 008673a1 MOV EBX,ECX */
    {   /* 008673a3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0xe8u));  /* 008673a4 MOV EDI,dword ptr [EBX + 0xe8] */
    {   /* 008673aa TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8673acu; recomp_jump(c, 0x8673fcu); return; }  /* 008673ac JE 0x8673fc */
    c->eip = 0x8673acu; recomp_jump(c, 0x8673aeu); return;
}
__attribute__((noinline)) void fn_008673ae(X86 *RECOMP_CTX c) {
    {   /* 008673ae PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    ;  /* 008673af NOP */
    c->eip = 0x8673afu; recomp_jump(c, 0x8673b0u); return;
}
__attribute__((noinline)) void fn_008673b0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x8u);  /* 008673b0 LEA EAX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 008673b3 MOV EAX,dword ptr [EAX] */
    c->r[7] = rd32(c->r[7]);  /* 008673b5 MOV EDI,dword ptr [EDI] */
    {   /* 008673b7 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 008673b9 MOV ECX,EAX */
    {   /* 008673bb CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x8673c0u);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x8673bbu; recomp_jump(c, 0x8673c0u); return;
}
__attribute__((noinline)) void fn_008673c0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008673c0 MOV ESI,EAX */
    {   /* 008673c2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8673c4u; recomp_jump(c, 0x8673f7u); return; }  /* 008673c4 JE 0x8673f7 */
    c->eip = 0x8673c4u; recomp_jump(c, 0x8673c6u); return;
}
__attribute__((noinline)) void fn_008673c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008673c6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 008673c8 MOV ECX,ESI */
    {   /* 008673ca CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x8673cdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8673cau; recomp_jump(c, 0x8673cdu); return;
}
__attribute__((noinline)) void fn_008673cd(X86 *RECOMP_CTX c) {
    {   /* 008673cd CMP EAX,0x1 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8673d0u; recomp_jump(c, 0x8673e5u); return; }  /* 008673d0 JL 0x8673e5 */
    c->eip = 0x8673d0u; recomp_jump(c, 0x8673d2u); return;
}
__attribute__((noinline)) void fn_008673d2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008673d2 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 008673d4 MOV ECX,ESI */
    {   /* 008673d6 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x8673d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8673d6u; recomp_jump(c, 0x8673d9u); return;
}
__attribute__((noinline)) void fn_008673d9(X86 *RECOMP_CTX c) {
    {   /* 008673d9 CMP EAX,0xa */
        uint32_t a_ = c->r[0], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x8673dcu; recomp_jump(c, 0x8673e5u); return; }  /* 008673dc JG 0x8673e5 */
    c->eip = 0x8673dcu; recomp_jump(c, 0x8673deu); return;
}
__attribute__((noinline)) void fn_008673de(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 008673de MOV EAX,0x1 */
    c->eip = 0x8673e3u; recomp_jump(c, 0x8673e7u); return;  /* 008673e3 JMP 0x8673e7 */
}
__attribute__((noinline)) void fn_008673e5(X86 *RECOMP_CTX c) {
    {   /* 008673e5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8673e5u; recomp_jump(c, 0x8673e7u); return;
}
__attribute__((noinline)) void fn_008673e7(X86 *RECOMP_CTX c) {
    {   /* 008673e7 NEG EAX */
        uint32_t b_ = c->r[0], a_ = 0u;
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
    {   /* 008673e9 SBB EAX,EAX */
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
    {   /* 008673eb AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8673edu; recomp_jump(c, 0x8673f7u); return; }  /* 008673ed JE 0x8673f7 */
    c->eip = 0x8673edu; recomp_jump(c, 0x8673efu); return;
}
__attribute__((noinline)) void fn_008673ef(X86 *RECOMP_CTX c) {
    {   /* 008673ef PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 008673f0 MOV ECX,EAX */
    {   /* 008673f2 CALL 0x880740 */
        c->r[4] -= 4; wr32(c->r[4], 0x8673f7u);
        recomp_call(c, 0x880740u);
    }
    c->eip = 0x8673f2u; recomp_jump(c, 0x8673f7u); return;
}
__attribute__((noinline)) void fn_008673f7(X86 *RECOMP_CTX c) {
    {   /* 008673f7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8673f9u; recomp_jump(c, 0x8673b0u); return; }  /* 008673f9 JNE 0x8673b0 */
    c->eip = 0x8673f9u; recomp_jump(c, 0x8673fbu); return;
}
__attribute__((noinline)) void fn_008673fb(X86 *RECOMP_CTX c) {
    {   /* 008673fb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x8673fbu; recomp_jump(c, 0x8673fcu); return;
}
__attribute__((noinline)) void fn_008673fc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0xe4u);  /* 008673fc LEA ECX,dword ptr [EBX + 0xe4] */
    wr32(0xb4f174u, (uint32_t)(0xffffffffu));  /* 00867402 MOV dword ptr [0xb4f174],0xffffffff */
    wr32(0xb4f1a8u, (uint32_t)(0x0u));  /* 0086740c MOV dword ptr [0xb4f1a8],0x0 */
    {   /* 00867416 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x86741bu);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x867416u; recomp_jump(c, 0x86741bu); return;
}
__attribute__((noinline)) void fn_0086741b(X86 *RECOMP_CTX c) {
    {   /* 0086741b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = (c->r[3] + 0x134u);  /* 0086741c LEA ECX,dword ptr [EBX + 0x134] */
    {   /* 00867422 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x867423u; recomp_jump(c, 0x564b40u); return;  /* 00867423 JMP 0x564b40 */
}
__attribute__((noinline)) void fn_00867430(X86 *RECOMP_CTX c) {
    {   /* 00867430 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867432 PUSH 0x98eba9 */
        uint32_t v_ = 0x98eba9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00867437 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0086743d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0086743e MOV dword ptr FS:[0x0],ESP */
    {   /* 00867445 SUB ESP,0xe0 */
        uint32_t a_ = c->r[4], b_ = 0xe0u;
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
    {   /* 0086744b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086744c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086744d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0086744e MOV ESI,ECX */
    {   /* 00867450 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867451 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[3]));  /* 00867453 MOV dword ptr [ESP + 0x5c],EBX */
    c->r[1] = rd32((c->r[6] + 0x130u));  /* 00867457 MOV ECX,dword ptr [ESI + 0x130] */
    {   /* 0086745d PUSH 0xa407b4 */
        uint32_t v_ = 0xa407b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[6]));  /* 00867462 MOV dword ptr [ESP + 0xb4],ESI */
    {   /* 00867469 CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x86746eu);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x867469u; recomp_jump(c, 0x86746eu); return;
}
__attribute__((noinline)) void fn_0086746e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x14u)));  /* 0086746e FLD float ptr [EAX + 0x14] */
    c->r[1] = rd32((c->r[6] + 0x130u));  /* 00867471 MOV ECX,dword ptr [ESI + 0x130] */
    {   /* 00867477 FADD float ptr [ECX + 0x178] */
        double v_ = (double)rdf32((c->r[1] + 0x178u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0086747d ADD EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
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
    { const uint32_t left_ = rd32((c->r[0] + 0xfffffff8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x174u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x170u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xfffffff4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00867492 FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 00867496 MOV ECX,dword ptr [ESP + 0x60] */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[1]));  /* 0086749a MOV dword ptr [ESP + 0x104],ECX */
    {   /* 008674a1 FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 008674a5 MOV EDX,dword ptr [ESP + 0x64] */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[2]));  /* 008674a9 MOV dword ptr [ESP + 0x108],EDX */
    c->r[2] = rd32(c->r[0]);  /* 008674b0 MOV EDX,dword ptr [EAX] */
    {   /* 008674b2 FSTP float ptr [ESP + 0x68] */
        wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x68u));  /* 008674b6 MOV ECX,dword ptr [ESP + 0x68] */
    wr32((c->r[4] + 0x10cu), (uint32_t)(c->r[1]));  /* 008674ba MOV dword ptr [ESP + 0x10c],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 008674c1 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 008674c4 MOV dword ptr [ESP + 0x2c],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 008674c8 FLD float ptr [ESP + 0x2c] */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 008674cc MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 008674cf MOV dword ptr [ESP + 0x30],ECX */
    {   /* 008674d3 FCOMP float ptr [ESP + 0x30] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x30u)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 008674d7 MOV dword ptr [ESP + 0x34],EDX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008674db FNSTSW AX */
    {   /* 008674dd TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8674e0u; recomp_jump(c, 0x8674e8u); return; }  /* 008674e0 JNE 0x8674e8 */
    c->eip = 0x8674e0u; recomp_jump(c, 0x8674e2u); return;
}
__attribute__((noinline)) void fn_008674e2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 008674e2 FLD float ptr [ESP + 0x2c] */
    c->eip = 0x8674e6u; recomp_jump(c, 0x8674ecu); return;  /* 008674e6 JMP 0x8674ec */
}
__attribute__((noinline)) void fn_008674e8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 008674e8 FLD float ptr [ESP + 0x30] */
    c->eip = 0x8674e8u; recomp_jump(c, 0x8674ecu); return;
}
__attribute__((noinline)) void fn_008674ec(X86 *RECOMP_CTX c) {
    {   /* 008674ec FCOMP float ptr [ESP + 0x34] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x34u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008674f0 FNSTSW AX */
    {   /* 008674f2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8674f5u; recomp_jump(c, 0x86751au); return; }  /* 008674f5 JNE 0x86751a */
    c->eip = 0x8674f5u; recomp_jump(c, 0x8674f7u); return;
}
__attribute__((noinline)) void fn_008674f7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 008674f7 FLD float ptr [ESP + 0x2c] */
    {   /* 008674fb FCOMP float ptr [ESP + 0x30] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x30u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008674ff FNSTSW AX */
    {   /* 00867501 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867504u; recomp_jump(c, 0x867510u); return; }  /* 00867504 JNE 0x867510 */
    c->eip = 0x867504u; recomp_jump(c, 0x867506u); return;
}
__attribute__((noinline)) void fn_00867506(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00867506 MOV EAX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 0086750a MOV dword ptr [ESP + 0x48],EAX */
    c->eip = 0x86750eu; recomp_jump(c, 0x867522u); return;  /* 0086750e JMP 0x867522 */
}
__attribute__((noinline)) void fn_00867510(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00867510 MOV ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 00867514 MOV dword ptr [ESP + 0x48],ECX */
    c->eip = 0x867518u; recomp_jump(c, 0x867522u); return;  /* 00867518 JMP 0x867522 */
}
__attribute__((noinline)) void fn_0086751a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0086751a MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[2]));  /* 0086751e MOV dword ptr [ESP + 0x48],EDX */
    c->eip = 0x86751eu; recomp_jump(c, 0x867522u); return;
}
__attribute__((noinline)) void fn_00867522(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x100u));  /* 00867522 MOV EBP,dword ptr [ESP + 0x100] */
    {   /* 00867529 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0086752b CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[3]));  /* 0086752d MOV dword ptr [ESP + 0x4c],EBX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 00867531 MOV dword ptr [ESP + 0x44],EDI */
    if (c->eflags_zf) { c->eip = 0x867535u; recomp_jump(c, 0x867550u); return; }  /* 00867535 JE 0x867550 */
    c->eip = 0x867535u; recomp_jump(c, 0x867537u); return;
}
__attribute__((noinline)) void fn_00867537(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00867537 MOV ECX,EBP */
    {   /* 00867539 CALL 0x87f330 */
        c->r[4] -= 4; wr32(c->r[4], 0x86753eu);
        recomp_call(c, 0x87f330u);
    }
    c->eip = 0x867539u; recomp_jump(c, 0x86753eu); return;
}
__attribute__((noinline)) void fn_0086753e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0086753e MOV ECX,EBP */
    c->r[6] = c->r[0];  /* 00867540 MOV ESI,EAX */
    {   /* 00867542 CALL 0x87f800 */
        c->r[4] -= 4; wr32(c->r[4], 0x867547u);
        recomp_call(c, 0x87f800u);
    }
    c->eip = 0x867542u; recomp_jump(c, 0x867547u); return;
}
__attribute__((noinline)) void fn_00867547(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)((uint16_t)c->r[0]);  /* 00867547 MOVZX EDI,AX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 0086754a MOV dword ptr [ESP + 0x44],EDI */
    c->eip = 0x86754eu; recomp_jump(c, 0x8675a0u); return;  /* 0086754e JMP 0x8675a0 */
}
__attribute__((noinline)) void fn_00867550(X86 *RECOMP_CTX c) {
    {   /* 00867550 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867551 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867552 CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x867557u);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x867552u; recomp_jump(c, 0x867557u); return;
}
__attribute__((noinline)) void fn_00867557(X86 *RECOMP_CTX c) {
    {   /* 00867557 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0086755a MOV ECX,EAX */
    {   /* 0086755c CALL 0x864bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x867561u);
        recomp_call(c, 0x864bf0u);
    }
    c->eip = 0x86755cu; recomp_jump(c, 0x867561u); return;
}
__attribute__((noinline)) void fn_00867561(X86 *RECOMP_CTX c) {
    {   /* 00867561 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x867563u; recomp_jump(c, 0x867589u); return; }  /* 00867563 JE 0x867589 */
    c->eip = 0x867563u; recomp_jump(c, 0x867565u); return;
}
__attribute__((noinline)) void fn_00867565(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xf4u))) & 0xffu);  /* 00867565 MOV CL,byte ptr [EAX + 0xf4] */
    {   /* 0086756b TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86756du; recomp_jump(c, 0x867570u); return; }  /* 0086756d JNE 0x867570 */
    c->eip = 0x86756du; recomp_jump(c, 0x86756fu); return;
}
__attribute__((noinline)) void fn_0086756f(X86 *RECOMP_CTX c) {
    {   /* 0086756f INC EDI */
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
    c->eip = 0x86756fu; recomp_jump(c, 0x867570u); return;
}
__attribute__((noinline)) void fn_00867570(X86 *RECOMP_CTX c) {
    {   /* 00867570 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867571 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867572 CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x867577u);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x867572u; recomp_jump(c, 0x867577u); return;
}
__attribute__((noinline)) void fn_00867577(X86 *RECOMP_CTX c) {
    {   /* 00867577 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 0086757a MOV ECX,EAX */
    {   /* 0086757c CALL 0x864bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x867581u);
        recomp_call(c, 0x864bf0u);
    }
    c->eip = 0x86757cu; recomp_jump(c, 0x867581u); return;
}
__attribute__((noinline)) void fn_00867581(X86 *RECOMP_CTX c) {
    {   /* 00867581 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x867583u; recomp_jump(c, 0x867565u); return; }  /* 00867583 JNE 0x867565 */
    c->eip = 0x867583u; recomp_jump(c, 0x867585u); return;
}
__attribute__((noinline)) void fn_00867585(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 00867585 MOV dword ptr [ESP + 0x44],EDI */
    c->eip = 0x867585u; recomp_jump(c, 0x867589u); return;
}
__attribute__((noinline)) void fn_00867589(X86 *RECOMP_CTX c) {
    {   /* 00867589 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086758a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[3]));  /* 0086758b MOV dword ptr [ESP + 0x54],EBX */
    {   /* 0086758f CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x867594u);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x86758fu; recomp_jump(c, 0x867594u); return;
}
__attribute__((noinline)) void fn_00867594(X86 *RECOMP_CTX c) {
    {   /* 00867594 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 00867597 MOV ECX,EAX */
    {   /* 00867599 CALL 0x864bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86759eu);
        recomp_call(c, 0x864bf0u);
    }
    c->eip = 0x867599u; recomp_jump(c, 0x86759eu); return;
}
__attribute__((noinline)) void fn_0086759e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0086759e MOV ESI,EAX */
    c->eip = 0x86759eu; recomp_jump(c, 0x8675a0u); return;
}
__attribute__((noinline)) void fn_008675a0(X86 *RECOMP_CTX c) {
    {   /* 008675a0 CMP EDI,0x28 */
        uint32_t a_ = c->r[7], b_ = 0x28u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8675a3u; recomp_jump(c, 0x8675aeu); return; }  /* 008675a3 JL 0x8675ae */
    c->eip = 0x8675a3u; recomp_jump(c, 0x8675a5u); return;
}
__attribute__((noinline)) void fn_008675a5(X86 *RECOMP_CTX c) {
    c->r[7] = 0x28u;  /* 008675a5 MOV EDI,0x28 */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 008675aa MOV dword ptr [ESP + 0x44],EDI */
    c->eip = 0x8675aau; recomp_jump(c, 0x8675aeu); return;
}
__attribute__((noinline)) void fn_008675ae(X86 *RECOMP_CTX c) {
    {   /* 008675ae TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(0x9eb07cu);  /* 008675b0 MOV EBP,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 008675b6 MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 008675be MOV dword ptr [ESP + 0x10],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x8675c6u; recomp_jump(c, 0x86789eu); return; }  /* 008675c6 JLE 0x86789e */
    c->eip = 0x8675c6u; recomp_jump(c, 0x8675ccu); return;
}
__attribute__((noinline)) void fn_008675cc(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 008675cc LEA ESP,dword ptr [ESP] */
    c->eip = 0x8675ccu; recomp_jump(c, 0x8675d0u); return;
}
__attribute__((noinline)) void fn_008675d0(X86 *RECOMP_CTX c) {
    {   /* 008675d0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8675d2u; recomp_jump(c, 0x86785cu); return; }  /* 008675d2 JE 0x86785c */
    c->eip = 0x8675d2u; recomp_jump(c, 0x8675d8u); return;
}
__attribute__((noinline)) void fn_008675d8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xacu);  /* 008675d8 LEA EAX,dword ptr [ESP + 0xac] */
    {   /* 008675df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008675e0 MOV ECX,ESI */
    {   /* 008675e2 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x8675e7u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x8675e2u; recomp_jump(c, 0x8675e7u); return;
}
__attribute__((noinline)) void fn_008675e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 008675e7 MOV EAX,dword ptr [EAX] */
    fpush(c, (double)rdf32((c->r[0] + 0x178u)));  /* 008675e9 FLD float ptr [EAX + 0x178] */
    {   /* 008675ef FSUB float ptr [ESP + 0x10c] */
        double v_ = (double)rdf32((c->r[4] + 0x10cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 008675f6 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x174u)));  /* 008675fa FLD float ptr [EAX + 0x174] */
    {   /* 00867600 FSUB float ptr [ESP + 0x108] */
        double v_ = (double)rdf32((c->r[4] + 0x108u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00867607 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x170u)));  /* 0086760b FLD float ptr [EAX + 0x170] */
    c->r[0] = rd32((c->r[4] + 0xacu));  /* 00867611 MOV EAX,dword ptr [ESP + 0xac] */
    {   /* 00867618 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0086761a FSUB float ptr [ESP + 0x104] */
        double v_ = (double)rdf32((c->r[4] + 0x104u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00867621 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x867625u; recomp_jump(c, 0x867643u); return; }  /* 00867625 JE 0x867643 */
    c->eip = 0x867625u; recomp_jump(c, 0x867627u); return;
}
__attribute__((noinline)) void fn_00867627(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00867627 MOV EDI,EAX */
    {   /* 00867629 ADD EAX,0x4 */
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
    {   /* 0086762c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086762d CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x86762fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86762du; recomp_jump(c, 0x86762fu); return;
}
__attribute__((noinline)) void fn_0086762f(X86 *RECOMP_CTX c) {
    {   /* 0086762f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867631u; recomp_jump(c, 0x86763fu); return; }  /* 00867631 JNE 0x86763f */
    c->eip = 0x867631u; recomp_jump(c, 0x867633u); return;
}
__attribute__((noinline)) void fn_00867633(X86 *RECOMP_CTX c) {
    {   /* 00867633 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867635u; recomp_jump(c, 0x86763fu); return; }  /* 00867635 JE 0x86763f */
    c->eip = 0x867635u; recomp_jump(c, 0x867637u); return;
}
__attribute__((noinline)) void fn_00867637(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00867637 MOV EDX,dword ptr [EDI] */
    {   /* 00867639 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0086763b MOV ECX,EDI */
    {   /* 0086763d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x86763fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86763du; recomp_jump(c, 0x86763fu); return;
}
__attribute__((noinline)) void fn_0086763f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x44u));  /* 0086763f MOV EDI,dword ptr [ESP + 0x44] */
    c->eip = 0x86763fu; recomp_jump(c, 0x867643u); return;
}
__attribute__((noinline)) void fn_00867643(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xa8u);  /* 00867643 LEA EAX,dword ptr [ESP + 0xa8] */
    {   /* 0086764a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0086764b MOV ECX,ESI */
    {   /* 0086764d CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x867652u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x86764du; recomp_jump(c, 0x867652u); return;
}
__attribute__((noinline)) void fn_00867652(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x38u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = rd32(c->r[0]);  /* 0086765a MOV EAX,dword ptr [EAX] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0086765c FLD float ptr [ESP + 0x18] */
    wr32((c->r[4] + 0xf8u), (uint32_t)(0x0u));  /* 00867660 MOV dword ptr [ESP + 0xf8],0x0 */
    {   /* 0086766b FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0086766f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x5cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x5cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00867679 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));  /* 0086767b FST float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0086767f FSQRT */
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 00867681 FLD float ptr [ESP + 0x48] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 00867685 FSUBR ST1 */
    {   /* 00867687 FDIV float ptr [EAX + 0x29c] */
        double v_ = (double)rdf32((c->r[0] + 0x29cu));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0086768d FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 00867693 FLD float ptr [0xa60f94] */
    {   /* 00867699 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086769b FNSTSW AX */
    fdrop(c);  /* 0086769d FSTP ST0 */
    {   /* 0086769f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8676a2u; recomp_jump(c, 0x8676f1u); return; }  /* 008676a2 JE 0x8676f1 */
    c->eip = 0x8676a2u; recomp_jump(c, 0x8676a4u); return;
}
__attribute__((noinline)) void fn_008676a4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x88u);  /* 008676a4 LEA ECX,dword ptr [ESP + 0x88] */
    {   /* 008676ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008676ac MOV ECX,ESI */
    {   /* 008676ae CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x8676b3u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x8676aeu; recomp_jump(c, 0x8676b3u); return;
}
__attribute__((noinline)) void fn_008676b3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 008676b3 FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 008676b7 FSQRT */
    c->r[0] = rd32(c->r[0]);  /* 008676b9 MOV EAX,dword ptr [EAX] */
    {   /* 008676bb OR EBX,0x1 */
        uint32_t r_ = (c->r[3] | 0x1u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xf8u), (uint8_t)(0x1u));  /* 008676be MOV byte ptr [ESP + 0xf8],0x1 */
    {   /* 008676c6 FSUB float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 008676ca FDIV float ptr [EAX + 0x29c] */
        double v_ = (double)rdf32((c->r[0] + 0x29cu));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 008676d0 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008676d6 FLD float ptr [0x9eb4e0] */
    {   /* 008676dc FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008676de FNSTSW AX */
    fdrop(c);  /* 008676e0 FSTP ST0 */
    {   /* 008676e2 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8676e5u; recomp_jump(c, 0x8676f1u); return; }  /* 008676e5 JP 0x8676f1 */
    c->eip = 0x8676e5u; recomp_jump(c, 0x8676e7u); return;
}
__attribute__((noinline)) void fn_008676e7(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 008676e7 MOV dword ptr [ESP + 0x14],0x3f800000 */
    c->eip = 0x8676efu; recomp_jump(c, 0x86776eu); return;  /* 008676ef JMP 0x86776e */
}
__attribute__((noinline)) void fn_008676f1(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x78u);  /* 008676f1 LEA EDX,dword ptr [ESP + 0x78] */
    {   /* 008676f5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008676f6 MOV ECX,ESI */
    {   /* 008676f8 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x8676fdu);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x8676f8u; recomp_jump(c, 0x8676fdu); return;
}
__attribute__((noinline)) void fn_008676fd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 008676fd FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00867701 FSQRT */
    c->r[0] = rd32(c->r[0]);  /* 00867703 MOV EAX,dword ptr [EAX] */
    {   /* 00867705 OR EBX,0x2 */
        uint32_t r_ = (c->r[3] | 0x2u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xf8u), (uint32_t)(0x2u));  /* 00867708 MOV dword ptr [ESP + 0xf8],0x2 */
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 00867713 FLD float ptr [ESP + 0x48] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 00867717 FSUBR ST1 */
    {   /* 00867719 FDIV float ptr [EAX + 0x29c] */
        double v_ = (double)rdf32((c->r[0] + 0x29cu));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0086771f FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 00867725 FLD float ptr [0xa60f94] */
    {   /* 0086772b FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086772d FNSTSW AX */
    fdrop(c);  /* 0086772f FSTP ST0 */
    {   /* 00867731 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867734u; recomp_jump(c, 0x867740u); return; }  /* 00867734 JNE 0x867740 */
    c->eip = 0x867734u; recomp_jump(c, 0x867736u); return;
}
__attribute__((noinline)) void fn_00867736(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 00867736 MOV dword ptr [ESP + 0x14],0x0 */
    c->eip = 0x86773eu; recomp_jump(c, 0x86776eu); return;  /* 0086773e JMP 0x86776e */
}
__attribute__((noinline)) void fn_00867740(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x98u);  /* 00867740 LEA EAX,dword ptr [ESP + 0x98] */
    {   /* 00867747 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00867748 MOV ECX,ESI */
    {   /* 0086774a CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x86774fu);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x86774au; recomp_jump(c, 0x86774fu); return;
}
__attribute__((noinline)) void fn_0086774f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0086774f FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00867753 FSQRT */
    c->r[0] = rd32(c->r[0]);  /* 00867755 MOV EAX,dword ptr [EAX] */
    {   /* 00867757 OR EBX,0x4 */
        uint32_t r_ = (c->r[3] | 0x4u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0086775a FSUB float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0086775e FDIV float ptr [EAX + 0x29c] */
        double v_ = (double)rdf32((c->r[0] + 0x29cu));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 00867764 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 0086776a FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x86776au; recomp_jump(c, 0x86776eu); return;
}
__attribute__((noinline)) void fn_0086776e(X86 *RECOMP_CTX c) {
    {   /* 0086776e TEST BL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867771u; recomp_jump(c, 0x86779du); return; }  /* 00867771 JE 0x86779d */
    c->eip = 0x867771u; recomp_jump(c, 0x867773u); return;
}
__attribute__((noinline)) void fn_00867773(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x98u));  /* 00867773 MOV EAX,dword ptr [ESP + 0x98] */
    {   /* 0086777a AND EBX,0xfffffffb */
        uint32_t r_ = (c->r[3] & 0xfffffffbu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0086777d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[3]));  /* 0086777f MOV dword ptr [ESP + 0x5c],EBX */
    if (c->eflags_zf) { c->eip = 0x867783u; recomp_jump(c, 0x86779du); return; }  /* 00867783 JE 0x86779d */
    c->eip = 0x867783u; recomp_jump(c, 0x867785u); return;
}
__attribute__((noinline)) void fn_00867785(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00867785 MOV ESI,EAX */
    {   /* 00867787 ADD EAX,0x4 */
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
    {   /* 0086778a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086778b CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x86778du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86778bu; recomp_jump(c, 0x86778du); return;
}
__attribute__((noinline)) void fn_0086778d(X86 *RECOMP_CTX c) {
    {   /* 0086778d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86778fu; recomp_jump(c, 0x86779du); return; }  /* 0086778f JNE 0x86779d */
    c->eip = 0x86778fu; recomp_jump(c, 0x867791u); return;
}
__attribute__((noinline)) void fn_00867791(X86 *RECOMP_CTX c) {
    {   /* 00867791 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867793u; recomp_jump(c, 0x86779du); return; }  /* 00867793 JE 0x86779d */
    c->eip = 0x867793u; recomp_jump(c, 0x867795u); return;
}
__attribute__((noinline)) void fn_00867795(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00867795 MOV EDX,dword ptr [ESI] */
    {   /* 00867797 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00867799 MOV ECX,ESI */
    {   /* 0086779b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x86779du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86779bu; recomp_jump(c, 0x86779du); return;
}
__attribute__((noinline)) void fn_0086779d(X86 *RECOMP_CTX c) {
    {   /* 0086779d TEST BL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xf8u), (uint32_t)(0x1u));  /* 008677a0 MOV dword ptr [ESP + 0xf8],0x1 */
    if (c->eflags_zf) { c->eip = 0x8677abu; recomp_jump(c, 0x8677d4u); return; }  /* 008677ab JE 0x8677d4 */
    c->eip = 0x8677abu; recomp_jump(c, 0x8677adu); return;
}
__attribute__((noinline)) void fn_008677ad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x78u));  /* 008677ad MOV EAX,dword ptr [ESP + 0x78] */
    {   /* 008677b1 AND EBX,0xfffffffd */
        uint32_t r_ = (c->r[3] & 0xfffffffdu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008677b4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[3]));  /* 008677b6 MOV dword ptr [ESP + 0x5c],EBX */
    if (c->eflags_zf) { c->eip = 0x8677bau; recomp_jump(c, 0x8677d4u); return; }  /* 008677ba JE 0x8677d4 */
    c->eip = 0x8677bau; recomp_jump(c, 0x8677bcu); return;
}
__attribute__((noinline)) void fn_008677bc(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008677bc MOV ESI,EAX */
    {   /* 008677be ADD EAX,0x4 */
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
    {   /* 008677c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008677c2 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x8677c4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8677c2u; recomp_jump(c, 0x8677c4u); return;
}
__attribute__((noinline)) void fn_008677c4(X86 *RECOMP_CTX c) {
    {   /* 008677c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8677c6u; recomp_jump(c, 0x8677d4u); return; }  /* 008677c6 JNE 0x8677d4 */
    c->eip = 0x8677c6u; recomp_jump(c, 0x8677c8u); return;
}
__attribute__((noinline)) void fn_008677c8(X86 *RECOMP_CTX c) {
    {   /* 008677c8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8677cau; recomp_jump(c, 0x8677d4u); return; }  /* 008677ca JE 0x8677d4 */
    c->eip = 0x8677cau; recomp_jump(c, 0x8677ccu); return;
}
__attribute__((noinline)) void fn_008677cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008677cc MOV EAX,dword ptr [ESI] */
    {   /* 008677ce PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008677d0 MOV ECX,ESI */
    {   /* 008677d2 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8677d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8677d2u; recomp_jump(c, 0x8677d4u); return;
}
__attribute__((noinline)) void fn_008677d4(X86 *RECOMP_CTX c) {
    {   /* 008677d4 TEST BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xf8u), (uint32_t)(0x0u));  /* 008677d7 MOV dword ptr [ESP + 0xf8],0x0 */
    if (c->eflags_zf) { c->eip = 0x8677e2u; recomp_jump(c, 0x86780au); return; }  /* 008677e2 JE 0x86780a */
    c->eip = 0x8677e2u; recomp_jump(c, 0x8677e4u); return;
}
__attribute__((noinline)) void fn_008677e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x88u));  /* 008677e4 MOV EAX,dword ptr [ESP + 0x88] */
    {   /* 008677eb AND EBX,0xfffffffe */
        uint32_t r_ = (c->r[3] & 0xfffffffeu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008677ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8677f0u; recomp_jump(c, 0x86780au); return; }  /* 008677f0 JE 0x86780a */
    c->eip = 0x8677f0u; recomp_jump(c, 0x8677f2u); return;
}
__attribute__((noinline)) void fn_008677f2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008677f2 MOV ESI,EAX */
    {   /* 008677f4 ADD EAX,0x4 */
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
    {   /* 008677f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008677f8 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x8677fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8677f8u; recomp_jump(c, 0x8677fau); return;
}
__attribute__((noinline)) void fn_008677fa(X86 *RECOMP_CTX c) {
    {   /* 008677fa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8677fcu; recomp_jump(c, 0x86780au); return; }  /* 008677fc JNE 0x86780a */
    c->eip = 0x8677fcu; recomp_jump(c, 0x8677feu); return;
}
__attribute__((noinline)) void fn_008677fe(X86 *RECOMP_CTX c) {
    {   /* 008677fe TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867800u; recomp_jump(c, 0x86780au); return; }  /* 00867800 JE 0x86780a */
    c->eip = 0x867800u; recomp_jump(c, 0x867802u); return;
}
__attribute__((noinline)) void fn_00867802(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00867802 MOV EDX,dword ptr [ESI] */
    {   /* 00867804 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00867806 MOV ECX,ESI */
    {   /* 00867808 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x86780au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867808u; recomp_jump(c, 0x86780au); return;
}
__attribute__((noinline)) void fn_0086780a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xa8u));  /* 0086780a MOV ESI,dword ptr [ESP + 0xa8] */
    {   /* 00867811 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xf8u), (uint32_t)(0xffffffffu));  /* 00867813 MOV dword ptr [ESP + 0xf8],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x86781eu; recomp_jump(c, 0x867836u); return; }  /* 0086781e JE 0x867836 */
    c->eip = 0x86781eu; recomp_jump(c, 0x867820u); return;
}
__attribute__((noinline)) void fn_00867820(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00867820 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00867823 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867824 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x867826u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867824u; recomp_jump(c, 0x867826u); return;
}
__attribute__((noinline)) void fn_00867826(X86 *RECOMP_CTX c) {
    {   /* 00867826 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867828u; recomp_jump(c, 0x867836u); return; }  /* 00867828 JNE 0x867836 */
    c->eip = 0x867828u; recomp_jump(c, 0x86782au); return;
}
__attribute__((noinline)) void fn_0086782a(X86 *RECOMP_CTX c) {
    {   /* 0086782a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86782cu; recomp_jump(c, 0x867836u); return; }  /* 0086782c JE 0x867836 */
    c->eip = 0x86782cu; recomp_jump(c, 0x86782eu); return;
}
__attribute__((noinline)) void fn_0086782e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0086782e MOV EDX,dword ptr [ESI] */
    {   /* 00867830 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00867832 MOV ECX,ESI */
    {   /* 00867834 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x867836u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867834u; recomp_jump(c, 0x867836u); return;
}
__attribute__((noinline)) void fn_00867836(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00867836 MOV EAX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0086783a FLD float ptr [ESP + 0x14] */
    {   /* 0086783e FSTP float ptr [EAX*0x4 + 0xb4f7a0] */
        wrf32((c->r[0] * 4u + 0xb4f7a0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00867845 FLD float ptr [ESP + 0x14] */
    {   /* 00867849 FSTP float ptr [EAX*0x4 + 0xb4f700] */
        wrf32((c->r[0] * 4u + 0xb4f700u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00867858 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x867858u; recomp_jump(c, 0x86785cu); return;
}
__attribute__((noinline)) void fn_0086785c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x100u));  /* 0086785c MOV EAX,dword ptr [ESP + 0x100] */
    {   /* 00867863 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867865u; recomp_jump(c, 0x867870u); return; }  /* 00867865 JE 0x867870 */
    c->eip = 0x867865u; recomp_jump(c, 0x867867u); return;
}
__attribute__((noinline)) void fn_00867867(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00867867 MOV ECX,EAX */
    {   /* 00867869 CALL 0x87f5a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86786eu);
        recomp_call(c, 0x87f5a0u);
    }
    c->eip = 0x867869u; recomp_jump(c, 0x86786eu); return;
}
__attribute__((noinline)) void fn_0086786e(X86 *RECOMP_CTX c) {
    c->eip = 0x86786eu; recomp_jump(c, 0x86788bu); return;  /* 0086786e JMP 0x86788b */
}
__attribute__((noinline)) void fn_00867870(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 00867870 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 00867874 INC EAX */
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
    {   /* 00867875 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867876 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 00867878 MOV dword ptr [ESP + 0x54],EAX */
    {   /* 0086787c CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x867881u);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x86787cu; recomp_jump(c, 0x867881u); return;
}
__attribute__((noinline)) void fn_00867881(X86 *RECOMP_CTX c) {
    {   /* 00867881 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 00867884 MOV ECX,EAX */
    {   /* 00867886 CALL 0x864bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86788bu);
        recomp_call(c, 0x864bf0u);
    }
    c->eip = 0x867886u; recomp_jump(c, 0x86788bu); return;
}
__attribute__((noinline)) void fn_0086788b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0086788b MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0086788d MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00867891 INC EAX */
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
    {   /* 00867892 CMP EAX,EDI */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00867894 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x867898u; recomp_jump(c, 0x8675d0u); return; }  /* 00867898 JL 0x8675d0 */
    c->eip = 0x867898u; recomp_jump(c, 0x86789eu); return;
}
__attribute__((noinline)) void fn_0086789e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 0086789e MOV EAX,dword ptr [0xb482d0] */
    c->r[1] = rd32(0xb482d4u);  /* 008678a3 MOV ECX,dword ptr [0xb482d4] */
    c->r[2] = rd32(0xb482d8u);  /* 008678a9 MOV EDX,dword ptr [0xb482d8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 008678af MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32(0xb483f0u);  /* 008678b3 MOV EAX,dword ptr [0xb483f0] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008678b8 MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = rd32((c->r[4] + 0x100u));  /* 008678bc MOV EAX,dword ptr [ESP + 0x100] */
    {   /* 008678c3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 008678c5 MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = rd32(0xb483f4u);  /* 008678c9 MOV ECX,dword ptr [0xb483f4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 008678cf MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32(0xb483f8u);  /* 008678d3 MOV EDX,dword ptr [0xb483f8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 008678d9 MOV dword ptr [ESP + 0x18],0x0 */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 008678e1 MOV dword ptr [ESP + 0x30],ECX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 008678e5 MOV dword ptr [ESP + 0x34],EDX */
    if (c->eflags_zf) { c->eip = 0x8678e9u; recomp_jump(c, 0x8678f4u); return; }  /* 008678e9 JE 0x8678f4 */
    c->eip = 0x8678e9u; recomp_jump(c, 0x8678ebu); return;
}
__attribute__((noinline)) void fn_008678eb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 008678eb MOV ECX,EAX */
    {   /* 008678ed CALL 0x87f330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8678f2u);
        recomp_call(c, 0x87f330u);
    }
    c->eip = 0x8678edu; recomp_jump(c, 0x8678f2u); return;
}
__attribute__((noinline)) void fn_008678f2(X86 *RECOMP_CTX c) {
    c->eip = 0x8678f2u; recomp_jump(c, 0x86790fu); return;  /* 008678f2 JMP 0x86790f */
}
__attribute__((noinline)) void fn_008678f4(X86 *RECOMP_CTX c) {
    {   /* 008678f4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008678f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0x0u));  /* 008678f8 MOV dword ptr [ESP + 0x54],0x0 */
    {   /* 00867900 CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x867905u);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x867900u; recomp_jump(c, 0x867905u); return;
}
__attribute__((noinline)) void fn_00867905(X86 *RECOMP_CTX c) {
    {   /* 00867905 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 00867908 MOV ECX,EAX */
    {   /* 0086790a CALL 0x864bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86790fu);
        recomp_call(c, 0x864bf0u);
    }
    c->eip = 0x86790au; recomp_jump(c, 0x86790fu); return;
}
__attribute__((noinline)) void fn_0086790f(X86 *RECOMP_CTX c) {
    {   /* 0086790f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 00867911 MOV EDI,EAX */
    {   /* 00867913 CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x867918u);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x867913u; recomp_jump(c, 0x867918u); return;
}
__attribute__((noinline)) void fn_00867918(X86 *RECOMP_CTX c) {
    {   /* 00867918 ADD ESP,0x4 */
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
    c->r[1] = (c->r[4] + 0xa8u);  /* 0086791b LEA ECX,dword ptr [ESP + 0xa8] */
    {   /* 00867922 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[0] + 0x2bcu));  /* 00867923 MOV ECX,dword ptr [EAX + 0x2bc] */
    {   /* 00867929 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x86792eu);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x867929u; recomp_jump(c, 0x86792eu); return;
}
__attribute__((noinline)) void fn_0086792e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[0]);  /* 0086792e MOV EBX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0xa8u));  /* 00867930 MOV EAX,dword ptr [ESP + 0xa8] */
    {   /* 00867937 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x98u), (uint32_t)(c->r[3]));  /* 00867939 MOV dword ptr [ESP + 0x98],EBX */
    if (c->eflags_zf) { c->eip = 0x867940u; recomp_jump(c, 0x86795au); return; }  /* 00867940 JE 0x86795a */
    c->eip = 0x867940u; recomp_jump(c, 0x867942u); return;
}
__attribute__((noinline)) void fn_00867942(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00867942 MOV ESI,EAX */
    {   /* 00867944 ADD EAX,0x4 */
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
    {   /* 00867947 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867948 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x86794au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867948u; recomp_jump(c, 0x86794au); return;
}
__attribute__((noinline)) void fn_0086794a(X86 *RECOMP_CTX c) {
    {   /* 0086794a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86794cu; recomp_jump(c, 0x86795au); return; }  /* 0086794c JNE 0x86795a */
    c->eip = 0x86794cu; recomp_jump(c, 0x86794eu); return;
}
__attribute__((noinline)) void fn_0086794e(X86 *RECOMP_CTX c) {
    {   /* 0086794e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867950u; recomp_jump(c, 0x86795au); return; }  /* 00867950 JE 0x86795a */
    c->eip = 0x867950u; recomp_jump(c, 0x867952u); return;
}
__attribute__((noinline)) void fn_00867952(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00867952 MOV EDX,dword ptr [ESI] */
    {   /* 00867954 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00867956 MOV ECX,ESI */
    {   /* 00867958 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x86795au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867958u; recomp_jump(c, 0x86795au); return;
}
__attribute__((noinline)) void fn_0086795a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0x300u)));  /* 0086795a FLD float ptr [EBX + 0x300] */
    fset(c, 0, -(ST(c, 0)));  /* 00867960 FCHS */
    fpush(c, (double)rdf32((c->r[3] + 0x304u)));  /* 00867962 FLD float ptr [EBX + 0x304] */
    fset(c, 0, -(ST(c, 0)));  /* 00867968 FCHS */
    {   /* 0086796a FSTP float ptr [ESP + 0x70] */
        wrf32((c->r[4] + 0x70u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[3] + 0x308u)));  /* 0086796e FLD float ptr [EBX + 0x308] */
    fset(c, 0, -(ST(c, 0)));  /* 00867974 FCHS */
    fpush_st(c, 0);  /* 00867976 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00867978 FMUL ST1 */
    { const uint32_t left_ = rd32((c->r[4] + 0x70u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x70u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00867982 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 2);  /* 00867984 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 00867986 FMUL ST3 */
    {   /* 00867988 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0086798a FSQRT */
    fcom(c, ST(c, 0), (double)rdf32(0x9f2e7cu));  /* 0086798c FCOM float ptr [0x9f2e7c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00867992 FNSTSW AX */
    {   /* 00867994 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867997u; recomp_jump(c, 0x8679bbu); return; }  /* 00867997 JNE 0x8679bb */
    c->eip = 0x867997u; recomp_jump(c, 0x867999u); return;
}
__attribute__((noinline)) void fn_00867999(X86 *RECOMP_CTX c) {
    {   /* 00867999 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    fpush_st(c, 0);  /* 0086799f FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 008679a1 FMUL ST3 */
    {   /* 008679a3 FSTP float ptr [ESP + 0x6c] */
        wrf32((c->r[4] + 0x6cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x70u)));  /* 008679a7 FLD float ptr [ESP + 0x70] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 008679ab FMUL ST1 */
    {   /* 008679ad FSTP float ptr [ESP + 0x70] */
        wrf32((c->r[4] + 0x70u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 008679b1 FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 008679b3 FMUL ST1 */
    {   /* 008679b5 FSTP float ptr [ESP + 0x74] */
        wrf32((c->r[4] + 0x74u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x8679b9u; recomp_jump(c, 0x8679d5u); return;  /* 008679b9 JMP 0x8679d5 */
}
__attribute__((noinline)) void fn_008679bb(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008679bb FSTP ST0 */
    wr32((c->r[4] + 0x6cu), (uint32_t)(0x0u));  /* 008679bd MOV dword ptr [ESP + 0x6c],0x0 */
    wr32((c->r[4] + 0x70u), (uint32_t)(0x0u));  /* 008679c5 MOV dword ptr [ESP + 0x70],0x0 */
    wr32((c->r[4] + 0x74u), (uint32_t)(0x0u));  /* 008679cd MOV dword ptr [ESP + 0x74],0x0 */
    c->eip = 0x8679cdu; recomp_jump(c, 0x8679d5u); return;
}
__attribute__((noinline)) void fn_008679d5(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008679d5 FSTP ST0 */
    fdrop(c);  /* 008679d7 FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 008679d9 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 008679df FLD float ptr [ESP + 0x28] */
    {   /* 008679e3 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008679e5 FNSTSW AX */
    {   /* 008679e7 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8679eau; recomp_jump(c, 0x867a23u); return; }  /* 008679ea JP 0x867a23 */
    c->eip = 0x8679eau; recomp_jump(c, 0x8679ecu); return;
}
__attribute__((noinline)) void fn_008679ec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x6cu));  /* 008679ec MOV EAX,dword ptr [ESP + 0x6c] */
    c->r[1] = rd32((c->r[4] + 0x70u));  /* 008679f0 MOV ECX,dword ptr [ESP + 0x70] */
    c->r[2] = rd32((c->r[4] + 0x74u));  /* 008679f4 MOV EDX,dword ptr [ESP + 0x74] */
    {   /* 008679f8 ADD EBX,0x290 */
        uint32_t a_ = c->r[3], b_ = 0x290u;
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 008679fe MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32(c->r[3]);  /* 00867a02 MOV EAX,dword ptr [EBX] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 00867a04 MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 00867a08 MOV ECX,dword ptr [EBX + 0x4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 00867a0b MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32((c->r[3] + 0x8u));  /* 00867a0f MOV EDX,dword ptr [EBX + 0x8] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 00867a12 MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 00867a16 MOV dword ptr [ESP + 0x30],ECX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 00867a1a MOV dword ptr [ESP + 0x34],EDX */
    c->eip = 0x867a1eu; recomp_jump(c, 0x867ebeu); return;  /* 00867a1e JMP 0x867ebe */
}
__attribute__((noinline)) void fn_00867a23(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 00867a23 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 00867a27 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00867a29 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x867a2bu; recomp_jump(c, 0x867ebeu); return; }  /* 00867a2b JLE 0x867ebe */
    c->eip = 0x867a2bu; recomp_jump(c, 0x867a31u); return;
}
__attribute__((noinline)) void fn_00867a31(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0x9eb07cu);  /* 00867a31 MOV EBX,dword ptr [0x9eb07c] */
    c->eip = 0x867a31u; recomp_jump(c, 0x867a37u); return;
}
__attribute__((noinline)) void fn_00867a37(X86 *RECOMP_CTX c) {
    {   /* 00867a37 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867a39u; recomp_jump(c, 0x867e82u); return; }  /* 00867a39 JE 0x867e82 */
    c->eip = 0x867a39u; recomp_jump(c, 0x867a3fu); return;
}
__attribute__((noinline)) void fn_00867a3f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] * 4u + 0xb4f700u)));  /* 00867a3f FLD float ptr [ESI*0x4 + 0xb4f700] */
    {   /* 00867a46 FDIV float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));  /* 00867a4a FST float ptr [ESP + 0x14] */
    {   /* 00867a4e FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00867a54 FNSTSW AX */
    {   /* 00867a56 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867a59u; recomp_jump(c, 0x867e82u); return; }  /* 00867a59 JNE 0x867e82 */
    c->eip = 0x867a59u; recomp_jump(c, 0x867a5fu); return;
}
__attribute__((noinline)) void fn_00867a5f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x88u);  /* 00867a5f LEA EAX,dword ptr [ESP + 0x88] */
    {   /* 00867a66 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00867a67 MOV ECX,EDI */
    {   /* 00867a69 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x867a6eu);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x867a69u; recomp_jump(c, 0x867a6eu); return;
}
__attribute__((noinline)) void fn_00867a6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00867a6e MOV ECX,dword ptr [EAX] */
    fpush(c, (double)rdf32((c->r[1] + 0x29cu)));  /* 00867a70 FLD float ptr [ECX + 0x29c] */
    c->r[0] = rd32((c->r[4] + 0x88u));  /* 00867a76 MOV EAX,dword ptr [ESP + 0x88] */
    {   /* 00867a7d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00867a7f FMUL float ptr [ESI*0x4 + 0xb4f700] */
        double v_ = (double)rdf32((c->r[6] * 4u + 0xb4f700u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00867a86 FLD float ptr [0x9eb4e0] */
    {   /* 00867a8c FSUB float ptr [ESI*0x4 + 0xb4f700] */
        double v_ = (double)rdf32((c->r[6] * 4u + 0xb4f700u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00867a93 FMUL float ptr [0x9eb6b8] */
        double v_ = (double)rdf32(0x9eb6b8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00867a99 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 00867a9b FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00867a9f FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00867aa3 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x867aa7u; recomp_jump(c, 0x867ac2u); return; }  /* 00867aa7 JE 0x867ac2 */
    c->eip = 0x867aa7u; recomp_jump(c, 0x867aa9u); return;
}
__attribute__((noinline)) void fn_00867aa9(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00867aa9 MOV EBP,EAX */
    {   /* 00867aab ADD EAX,0x4 */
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
    {   /* 00867aae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867aaf CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x867ab1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867aafu; recomp_jump(c, 0x867ab1u); return;
}
__attribute__((noinline)) void fn_00867ab1(X86 *RECOMP_CTX c) {
    {   /* 00867ab1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867ab3u; recomp_jump(c, 0x867ac2u); return; }  /* 00867ab3 JNE 0x867ac2 */
    c->eip = 0x867ab3u; recomp_jump(c, 0x867ab5u); return;
}
__attribute__((noinline)) void fn_00867ab5(X86 *RECOMP_CTX c) {
    {   /* 00867ab5 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867ab7u; recomp_jump(c, 0x867ac2u); return; }  /* 00867ab7 JE 0x867ac2 */
    c->eip = 0x867ab7u; recomp_jump(c, 0x867ab9u); return;
}
__attribute__((noinline)) void fn_00867ab9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00867ab9 MOV EDX,dword ptr [EBP] */
    {   /* 00867abc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00867abe MOV ECX,EBP */
    {   /* 00867ac0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x867ac2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867ac0u; recomp_jump(c, 0x867ac2u); return;
}
__attribute__((noinline)) void fn_00867ac2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x78u);  /* 00867ac2 LEA EAX,dword ptr [ESP + 0x78] */
    {   /* 00867ac6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00867ac7 MOV ECX,EDI */
    {   /* 00867ac9 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x867aceu);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x867ac9u; recomp_jump(c, 0x867aceu); return;
}
__attribute__((noinline)) void fn_00867ace(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 00867ace MOV EAX,dword ptr [EAX] */
    fpush(c, (double)rdf32((c->r[0] + 0x170u)));  /* 00867ad0 FLD float ptr [EAX + 0x170] */
    {   /* 00867ad6 ADD EAX,0x170 */
        uint32_t a_ = c->r[0], b_ = 0x170u;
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
    {   /* 00867adb FSUB float ptr [ESP + 0x104] */
        double v_ = (double)rdf32((c->r[4] + 0x104u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00867ae2 FSTP float ptr [ESP + 0x50] */
        wrf32((c->r[4] + 0x50u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 00867ae6 FLD float ptr [EAX + 0x4] */
    {   /* 00867ae9 FSUB float ptr [ESP + 0x108] */
        double v_ = (double)rdf32((c->r[4] + 0x108u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00867af0 FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 00867af4 FLD float ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x78u));  /* 00867af7 MOV EAX,dword ptr [ESP + 0x78] */
    {   /* 00867afb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00867afd FSUB float ptr [ESP + 0x10c] */
        double v_ = (double)rdf32((c->r[4] + 0x10cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00867b04 FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x867b08u; recomp_jump(c, 0x867b23u); return; }  /* 00867b08 JE 0x867b23 */
    c->eip = 0x867b08u; recomp_jump(c, 0x867b0au); return;
}
__attribute__((noinline)) void fn_00867b0a(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00867b0a MOV EBP,EAX */
    {   /* 00867b0c ADD EAX,0x4 */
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
    {   /* 00867b0f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867b10 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x867b12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867b10u; recomp_jump(c, 0x867b12u); return;
}
__attribute__((noinline)) void fn_00867b12(X86 *RECOMP_CTX c) {
    {   /* 00867b12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867b14u; recomp_jump(c, 0x867b23u); return; }  /* 00867b14 JNE 0x867b23 */
    c->eip = 0x867b14u; recomp_jump(c, 0x867b16u); return;
}
__attribute__((noinline)) void fn_00867b16(X86 *RECOMP_CTX c) {
    {   /* 00867b16 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867b18u; recomp_jump(c, 0x867b23u); return; }  /* 00867b18 JE 0x867b23 */
    c->eip = 0x867b18u; recomp_jump(c, 0x867b1au); return;
}
__attribute__((noinline)) void fn_00867b1a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00867b1a MOV EDX,dword ptr [EBP] */
    {   /* 00867b1d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00867b1f MOV ECX,EBP */
    {   /* 00867b21 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x867b23u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867b21u; recomp_jump(c, 0x867b23u); return;
}
__attribute__((noinline)) void fn_00867b23(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x58u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x58u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x54u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x54u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00867b33 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x50u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x50u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00867b3d FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00867b3f FSQRT */
    fcom(c, ST(c, 0), (double)rdf32(0x9f2e7cu));  /* 00867b41 FCOM float ptr [0x9f2e7c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00867b47 FNSTSW AX */
    {   /* 00867b49 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867b4cu; recomp_jump(c, 0x867b7au); return; }  /* 00867b4c JNE 0x867b7a */
    c->eip = 0x867b4cu; recomp_jump(c, 0x867b4eu); return;
}
__attribute__((noinline)) void fn_00867b4e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00867b4e FLD float ptr [0x9eb4e0] */
    fset(c, 0, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));  /* 00867b54 FDIV ST1 */
    {   /* 00867b56 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00867b5a FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x50u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x54u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x58u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00867b74 FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x867b78u; recomp_jump(c, 0x867b90u); return;  /* 00867b78 JMP 0x867b90 */
}
__attribute__((noinline)) void fn_00867b7a(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00867b7a FSTP ST0 */
    wr32((c->r[4] + 0x58u), (uint32_t)(0x0u));  /* 00867b7c MOV dword ptr [ESP + 0x58],0x0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 00867b84 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 00867b8a FLD float ptr [0xa60f94] */
    c->eip = 0x867b8au; recomp_jump(c, 0x867b90u); return;
}
__attribute__((noinline)) void fn_00867b90(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00867b90 FLD float ptr [0x9eb4e0] */
    {   /* 00867b96 FSUB float ptr [ESI*0x4 + 0xb4f700] */
        double v_ = (double)rdf32((c->r[6] * 4u + 0xb4f700u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x6cu)));  /* 00867b9d FLD float ptr [ESP + 0x6c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00867ba1 FMUL ST1 */
    {   /* 00867ba3 FSTP float ptr [ESP + 0xb4] */
        wrf32((c->r[4] + 0xb4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x70u)));  /* 00867baa FLD float ptr [ESP + 0x70] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00867bae FMUL ST1 */
    {   /* 00867bb0 FSTP float ptr [ESP + 0xb8] */
        wrf32((c->r[4] + 0xb8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x74u)));  /* 00867bb7 FLD float ptr [ESP + 0x74] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00867bbb FMUL ST1 */
    {   /* 00867bbd FSTP float ptr [ESP + 0xbc] */
        wrf32((c->r[4] + 0xbcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00867bc4 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[6] * 4u + 0xb4f700u)));  /* 00867bc6 FLD float ptr [ESI*0x4 + 0xb4f700] */
    {   /* 00867bcd FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 00867bd1 FXCH ST0,ST1 */
    {   /* 00867bd3 FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00867bd7 FSTP float ptr [ESP + 0xe4] */
        wrf32((c->r[4] + 0xe4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00867bde FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x58u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xe4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xb4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00867bf8 FSTP float ptr [ESP + 0xc0] */
        wrf32((c->r[4] + 0xc0u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0xc0u));  /* 00867bff MOV EAX,dword ptr [ESP + 0xc0] */
    fxch(c, 1);  /* 00867c06 FXCH ST0,ST1 */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 00867c08 MOV dword ptr [ESP + 0x50],EAX */
    {   /* 00867c0c FADD float ptr [ESP + 0xb8] */
        double v_ = (double)rdf32((c->r[4] + 0xb8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[0] = (c->r[4] + 0xacu);  /* 00867c13 LEA EAX,dword ptr [ESP + 0xac] */
    {   /* 00867c1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867c1b FSTP float ptr [ESP + 0xc8] */
        wrf32((c->r[4] + 0xc8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0xc8u));  /* 00867c22 MOV ECX,dword ptr [ESP + 0xc8] */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[1]));  /* 00867c29 MOV dword ptr [ESP + 0x58],ECX */
    {   /* 00867c2d FADD float ptr [ESP + 0xc0] */
        double v_ = (double)rdf32((c->r[4] + 0xc0u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[1] = c->r[7];  /* 00867c34 MOV ECX,EDI */
    {   /* 00867c36 FSTP float ptr [ESP + 0xcc] */
        wrf32((c->r[4] + 0xccu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0xccu));  /* 00867c3d MOV EDX,dword ptr [ESP + 0xcc] */
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 00867c44 FLD float ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[2]));  /* 00867c48 MOV dword ptr [ESP + 0x5c],EDX */
    {   /* 00867c4c FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x58u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x5cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00867c60 FSTP float ptr [ESP + 0xe4] */
        wrf32((c->r[4] + 0xe4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 00867c67 FXCH ST0,ST1 */
    {   /* 00867c69 FADD float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00867c6d FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 00867c71 FLD float ptr [ESP + 0x24] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00867c75 FADD ST1 */
    {   /* 00867c77 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00867c7b FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0xe4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00867c88 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00867c8c CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x867c91u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x867c8cu; recomp_jump(c, 0x867c91u); return;
}
__attribute__((noinline)) void fn_00867c91(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x98u));  /* 00867c91 MOV ECX,dword ptr [ESP + 0x98] */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00867c98 FLD float ptr [0x9eb4e0] */
    {   /* 00867c9e FSUB float ptr [ESI*0x4 + 0xb4f700] */
        double v_ = (double)rdf32((c->r[6] * 4u + 0xb4f700u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00867ca5 ADD ECX,0x290 */
        uint32_t a_ = c->r[1], b_ = 0x290u;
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
    c->r[2] = rd32(c->r[1]);  /* 00867cab MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[2]));  /* 00867cad MOV dword ptr [ESP + 0x7c],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x7cu)));  /* 00867cb1 FLD float ptr [ESP + 0x7c] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 00867cb5 MOV EDX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00867cb8 MOV ECX,dword ptr [ECX + 0x8] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00867cbb FMUL ST1 */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[2]));  /* 00867cbd MOV dword ptr [ESP + 0x80],EDX */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[1]));  /* 00867cc4 MOV dword ptr [ESP + 0x84],ECX */
    {   /* 00867ccb FSTP float ptr [ESP + 0x7c] */
        wrf32((c->r[4] + 0x7cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x7cu));  /* 00867ccf MOV EDX,dword ptr [ESP + 0x7c] */
    fpush(c, (double)rdf32((c->r[4] + 0x80u)));  /* 00867cd3 FLD float ptr [ESP + 0x80] */
    wr32((c->r[4] + 0xccu), (uint32_t)(c->r[2]));  /* 00867cda MOV dword ptr [ESP + 0xcc],EDX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00867ce1 FMUL ST1 */
    {   /* 00867ce3 FSTP float ptr [ESP + 0x80] */
        wrf32((c->r[4] + 0x80u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x80u));  /* 00867cea MOV ECX,dword ptr [ESP + 0x80] */
    fpush(c, (double)rdf32((c->r[4] + 0x84u)));  /* 00867cf1 FLD float ptr [ESP + 0x84] */
    wr32((c->r[4] + 0xd0u), (uint32_t)(c->r[1]));  /* 00867cf8 MOV dword ptr [ESP + 0xd0],ECX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00867cff FMUL ST1 */
    {   /* 00867d01 FSTP float ptr [ESP + 0x84] */
        wrf32((c->r[4] + 0x84u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00867d08 FSTP ST0 */
    c->r[0] = rd32(c->r[0]);  /* 00867d0a MOV EAX,dword ptr [EAX] */
    fpush(c, (double)rdf32((c->r[6] * 4u + 0xb4f700u)));  /* 00867d0c FLD float ptr [ESI*0x4 + 0xb4f700] */
    c->r[2] = rd32((c->r[4] + 0x84u));  /* 00867d13 MOV EDX,dword ptr [ESP + 0x84] */
    {   /* 00867d1a ADD EAX,0x290 */
        uint32_t a_ = c->r[0], b_ = 0x290u;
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
    c->r[1] = rd32(c->r[0]);  /* 00867d1f MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[1]));  /* 00867d21 MOV dword ptr [ESP + 0x8c],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x8cu)));  /* 00867d28 FLD float ptr [ESP + 0x8c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00867d2f FMUL ST1 */
    wr32((c->r[4] + 0xd4u), (uint32_t)(c->r[2]));  /* 00867d31 MOV dword ptr [ESP + 0xd4],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00867d38 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00867d3b MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00867d3e FSTP float ptr [ESP + 0x8c] */
        wrf32((c->r[4] + 0x8cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x8cu));  /* 00867d45 MOV ECX,dword ptr [ESP + 0x8c] */
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[2]));  /* 00867d4c MOV dword ptr [ESP + 0x90],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x90u)));  /* 00867d53 FLD float ptr [ESP + 0x90] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00867d5a FMUL ST1 */
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[0]));  /* 00867d5c MOV dword ptr [ESP + 0x94],EAX */
    wr32((c->r[4] + 0x9cu), (uint32_t)(c->r[1]));  /* 00867d63 MOV dword ptr [ESP + 0x9c],ECX */
    {   /* 00867d6a FSTP float ptr [ESP + 0x90] */
        wrf32((c->r[4] + 0x90u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x90u));  /* 00867d71 MOV EDX,dword ptr [ESP + 0x90] */
    fpush(c, (double)rdf32((c->r[4] + 0x94u)));  /* 00867d78 FLD float ptr [ESP + 0x94] */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[2]));  /* 00867d7f MOV dword ptr [ESP + 0xa0],EDX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00867d86 FMUL ST1 */
    {   /* 00867d88 FSTP float ptr [ESP + 0x94] */
        wrf32((c->r[4] + 0x94u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x94u));  /* 00867d8f MOV EAX,dword ptr [ESP + 0x94] */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[0]));  /* 00867d96 MOV dword ptr [ESP + 0xa4],EAX */
    fdrop(c);  /* 00867d9d FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0xccu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x9cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00867dad FSTP float ptr [ESP + 0x9c] */
        wrf32((c->r[4] + 0x9cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x9cu));  /* 00867db4 MOV ECX,dword ptr [ESP + 0x9c] */
    fpush(c, (double)rdf32((c->r[4] + 0xd0u)));  /* 00867dbb FLD float ptr [ESP + 0xd0] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 00867dc2 MOV dword ptr [ESP + 0x60],ECX */
    {   /* 00867dc6 FADD float ptr [ESP + 0xa0] */
        double v_ = (double)rdf32((c->r[4] + 0xa0u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00867dcd FSTP float ptr [ESP + 0xa0] */
        wrf32((c->r[4] + 0xa0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0xa0u));  /* 00867dd4 MOV EDX,dword ptr [ESP + 0xa0] */
    fpush(c, (double)rdf32((c->r[4] + 0xd4u)));  /* 00867ddb FLD float ptr [ESP + 0xd4] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[2]));  /* 00867de2 MOV dword ptr [ESP + 0x64],EDX */
    {   /* 00867de6 FADD float ptr [ESP + 0xa4] */
        double v_ = (double)rdf32((c->r[4] + 0xa4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00867ded FSTP float ptr [ESP + 0xa4] */
        wrf32((c->r[4] + 0xa4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0xa4u));  /* 00867df4 MOV EAX,dword ptr [ESP + 0xa4] */
    fpush(c, (double)rdf32((c->r[4] + 0x60u)));  /* 00867dfb FLD float ptr [ESP + 0x60] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[0]));  /* 00867dff MOV dword ptr [ESP + 0x68],EAX */
    {   /* 00867e03 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00867e07 FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 00867e0b MOV ECX,dword ptr [ESP + 0x60] */
    fpush(c, (double)rdf32((c->r[4] + 0x64u)));  /* 00867e0f FLD float ptr [ESP + 0x64] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 00867e13 MOV dword ptr [ESP + 0x38],ECX */
    {   /* 00867e17 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00867e1b FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 00867e1f MOV EDX,dword ptr [ESP + 0x64] */
    fpush(c, (double)rdf32((c->r[4] + 0x68u)));  /* 00867e23 FLD float ptr [ESP + 0x68] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 00867e27 MOV dword ptr [ESP + 0x3c],EDX */
    {   /* 00867e2b FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00867e2f FSTP float ptr [ESP + 0x68] */
        wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x68u));  /* 00867e33 MOV EAX,dword ptr [ESP + 0x68] */
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 00867e37 FLD float ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 00867e3b MOV dword ptr [ESP + 0x40],EAX */
    {   /* 00867e3f FADD float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[0] = rd32((c->r[4] + 0xacu));  /* 00867e43 MOV EAX,dword ptr [ESP + 0xac] */
    {   /* 00867e4a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00867e4c FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00867e58 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x40u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00867e64 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x867e68u; recomp_jump(c, 0x867e82u); return; }  /* 00867e68 JE 0x867e82 */
    c->eip = 0x867e68u; recomp_jump(c, 0x867e6au); return;
}
__attribute__((noinline)) void fn_00867e6a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00867e6a MOV EDI,EAX */
    {   /* 00867e6c ADD EAX,0x4 */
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
    {   /* 00867e6f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867e70 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x867e72u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867e70u; recomp_jump(c, 0x867e72u); return;
}
__attribute__((noinline)) void fn_00867e72(X86 *RECOMP_CTX c) {
    {   /* 00867e72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867e74u; recomp_jump(c, 0x867e82u); return; }  /* 00867e74 JNE 0x867e82 */
    c->eip = 0x867e74u; recomp_jump(c, 0x867e76u); return;
}
__attribute__((noinline)) void fn_00867e76(X86 *RECOMP_CTX c) {
    {   /* 00867e76 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867e78u; recomp_jump(c, 0x867e82u); return; }  /* 00867e78 JE 0x867e82 */
    c->eip = 0x867e78u; recomp_jump(c, 0x867e7au); return;
}
__attribute__((noinline)) void fn_00867e7a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00867e7a MOV EDX,dword ptr [EDI] */
    {   /* 00867e7c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00867e7e MOV ECX,EDI */
    {   /* 00867e80 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x867e82u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x867e80u; recomp_jump(c, 0x867e82u); return;
}
__attribute__((noinline)) void fn_00867e82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x100u));  /* 00867e82 MOV ECX,dword ptr [ESP + 0x100] */
    {   /* 00867e89 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x867e8bu; recomp_jump(c, 0x867e94u); return; }  /* 00867e8b JE 0x867e94 */
    c->eip = 0x867e8bu; recomp_jump(c, 0x867e8du); return;
}
__attribute__((noinline)) void fn_00867e8d(X86 *RECOMP_CTX c) {
    {   /* 00867e8d CALL 0x87f5a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x867e92u);
        recomp_call(c, 0x87f5a0u);
    }
    c->eip = 0x867e8du; recomp_jump(c, 0x867e92u); return;
}
__attribute__((noinline)) void fn_00867e92(X86 *RECOMP_CTX c) {
    c->eip = 0x867e92u; recomp_jump(c, 0x867eafu); return;  /* 00867e92 JMP 0x867eaf */
}
__attribute__((noinline)) void fn_00867e94(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 00867e94 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 00867e98 INC EAX */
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
    {   /* 00867e99 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867e9a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 00867e9c MOV dword ptr [ESP + 0x54],EAX */
    {   /* 00867ea0 CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x867ea5u);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x867ea0u; recomp_jump(c, 0x867ea5u); return;
}
__attribute__((noinline)) void fn_00867ea5(X86 *RECOMP_CTX c) {
    {   /* 00867ea5 ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 00867ea8 MOV ECX,EAX */
    {   /* 00867eaa CALL 0x864bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x867eafu);
        recomp_call(c, 0x864bf0u);
    }
    c->eip = 0x867eaau; recomp_jump(c, 0x867eafu); return;
}
__attribute__((noinline)) void fn_00867eaf(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00867eaf MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 00867eb1 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 00867eb5 INC ESI */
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
    {   /* 00867eb6 CMP ESI,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x867eb8u; recomp_jump(c, 0x867a37u); return; }  /* 00867eb8 JL 0x867a37 */
    c->eip = 0x867eb8u; recomp_jump(c, 0x867ebeu); return;
}
__attribute__((noinline)) void fn_00867ebe(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00867ece FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00867ed8 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00867eda FSQRT */
    fcom(c, ST(c, 0), (double)rdf32(0x9f2e7cu));  /* 00867edc FCOM float ptr [0x9f2e7c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00867ee2 FNSTSW AX */
    {   /* 00867ee4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867ee7u; recomp_jump(c, 0x867f15u); return; }  /* 00867ee7 JNE 0x867f15 */
    c->eip = 0x867ee7u; recomp_jump(c, 0x867ee9u); return;
}
__attribute__((noinline)) void fn_00867ee9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00867ee9 FLD float ptr [0x9eb4e0] */
    fset(c, 0, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));  /* 00867eef FDIV ST1 */
    {   /* 00867ef1 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00867ef5 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00867f07 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->eip = 0x867f13u; recomp_jump(c, 0x867f2bu); return;  /* 00867f13 JMP 0x867f2b */
}
__attribute__((noinline)) void fn_00867f15(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00867f15 FSTP ST0 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00867f17 MOV dword ptr [ESP + 0x20],0x0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 00867f1f FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 00867f25 FLD float ptr [0xa60f94] */
    c->eip = 0x867f25u; recomp_jump(c, 0x867f2bu); return;
}
__attribute__((noinline)) void fn_00867f2b(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 00867f2b FLD ST0 */
    {   /* 00867f2d FCOMP double ptr [0xa12428] */
        fcom(c, ST(c, 0), rdf64(0xa12428u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00867f33 FNSTSW AX */
    {   /* 00867f35 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x867f38u; recomp_jump(c, 0x867f42u); return; }  /* 00867f38 JP 0x867f42 */
    c->eip = 0x867f38u; recomp_jump(c, 0x867f3au); return;
}
__attribute__((noinline)) void fn_00867f3a(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00867f3a FSTP ST0 */
    fpush(c, rdf64(0xa12428u));  /* 00867f3c FLD double ptr [0xa12428] */
    c->eip = 0x867f3cu; recomp_jump(c, 0x867f42u); return;
}
__attribute__((noinline)) void fn_00867f42(X86 *RECOMP_CTX c) {
    {   /* 00867f42 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00867f56 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 1);  /* 00867f58 FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 00867f5a FMUL ST2 */
    {   /* 00867f5c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00867f5e FSQRT */
    fcom(c, ST(c, 0), (double)rdf32(0x9f2e7cu));  /* 00867f60 FCOM float ptr [0x9f2e7c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00867f66 FNSTSW AX */
    {   /* 00867f68 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x867f6bu; recomp_jump(c, 0x867f95u); return; }  /* 00867f6b JNE 0x867f95 */
    c->eip = 0x867f6bu; recomp_jump(c, 0x867f6du); return;
}
__attribute__((noinline)) void fn_00867f6d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00867f6d FLD float ptr [0x9eb4e0] */
    fset(c, 0, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));  /* 00867f73 FDIV ST1 */
    {   /* 00867f75 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00867f79 FSTP ST0 */
    {   /* 00867f7b FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00867f8f FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x867f93u; recomp_jump(c, 0x867fadu); return;  /* 00867f93 JMP 0x867fad */
}
__attribute__((noinline)) void fn_00867f95(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00867f95 FSTP ST0 */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00867f97 MOV dword ptr [ESP + 0x24],0x0 */
    fdrop(c);  /* 00867f9f FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 00867fa1 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 00867fa7 FLD float ptr [0xa60f94] */
    c->eip = 0x867fa7u; recomp_jump(c, 0x867fadu); return;
}
__attribute__((noinline)) void fn_00867fad(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xb0u));  /* 00867fad MOV ESI,dword ptr [ESP + 0xb0] */
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 00867fb4 FLD float ptr [ESP + 0x48] */
    c->r[0] = rd32((c->r[6] + 0x130u));  /* 00867fb8 MOV EAX,dword ptr [ESI + 0x130] */
    {   /* 00867fbe FMUL float ptr [EAX + 0x17c] */
        double v_ = (double)rdf32((c->r[0] + 0x17cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32(0x9f7048u));  /* 00867fc4 FLD float ptr [0x9f7048] */
    {   /* 00867fca FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00867fcc FNSTSW AX */
    {   /* 00867fce TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x867fd1u; recomp_jump(c, 0x867fdbu); return; }  /* 00867fd1 JP 0x867fdb */
    c->eip = 0x867fd1u; recomp_jump(c, 0x867fd3u); return;
}
__attribute__((noinline)) void fn_00867fd3(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00867fd3 FSTP ST0 */
    fpush(c, (double)rdf32(0x9f7048u));  /* 00867fd5 FLD float ptr [0x9f7048] */
    c->eip = 0x867fd5u; recomp_jump(c, 0x867fdbu); return;
}
__attribute__((noinline)) void fn_00867fdb(X86 *RECOMP_CTX c) {
    {   /* 00867fdb FMUL double ptr [0xa58dd0] */
        double v_ = rdf64(0xa58dd0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[6] + 0x100u));  /* 00867fe1 MOV ECX,dword ptr [ESI + 0x100] */
    {   /* 00867fe7 ADD ECX,0x13c */
        uint32_t a_ = c->r[1], b_ = 0x13cu;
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
    {   /* 00867fed PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00867fef FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00867ff3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fxch(c, 1);  /* 00867ff5 FXCH ST0,ST1 */
    {   /* 00867ff7 FMUL float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00867ffb FSTP float ptr [ESP + 0xe0] */
        wrf32((c->r[4] + 0xe0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00868002 FMUL float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x2cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xe0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0086801c FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 00868020 MOV EDX,dword ptr [ESP + 0x40] */
    fxch(c, 1);  /* 00868024 FXCH ST0,ST1 */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00868026 MOV dword ptr [ECX],EDX */
    {   /* 00868028 FADD float ptr [ESP + 0x110] */
        double v_ = (double)rdf32((c->r[4] + 0x110u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0086802f FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 00868033 MOV EAX,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00868037 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 0086803a FADD float ptr [ESP + 0x114] */
        double v_ = (double)rdf32((c->r[4] + 0x114u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00868041 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x48u));  /* 00868045 MOV EDX,dword ptr [ESP + 0x48] */
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 00868049 FLD float ptr [ESP + 0x30] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0086804d MOV dword ptr [ECX + 0x8],EDX */
    {   /* 00868050 FMUL float ptr [0xa2fee0] */
        double v_ = (double)rdf32(0xa2fee0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[6] + 0x100u));  /* 00868056 MOV ECX,dword ptr [ESI + 0x100] */
    {   /* 0086805c FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00868060 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x868065u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x868060u; recomp_jump(c, 0x868065u); return;
}
__attribute__((noinline)) void fn_00868065(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0086806d FADD float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00868071 FMUL double ptr [0xa58dc8] */
        double v_ = rdf64(0xa58dc8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, rdf64(0xa58dc0u));  /* 00868077 FLD double ptr [0xa58dc0] */
    {   /* 0086807d FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086807f FNSTSW AX */
    {   /* 00868081 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x868084u; recomp_jump(c, 0x8680a3u); return; }  /* 00868084 JE 0x8680a3 */
    c->eip = 0x868084u; recomp_jump(c, 0x868086u); return;
}
__attribute__((noinline)) void fn_00868086(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 00868086 FLD ST0 */
    fpush(c, rdf64(0x9ebfb8u));  /* 00868088 FLD double ptr [0x9ebfb8] */
    {   /* 0086808e FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00868090 FNSTSW AX */
    fdrop(c);  /* 00868092 FSTP ST0 */
    {   /* 00868094 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x868097u; recomp_jump(c, 0x8680a3u); return; }  /* 00868097 JP 0x8680a3 */
    c->eip = 0x868097u; recomp_jump(c, 0x868099u); return;
}
__attribute__((noinline)) void fn_00868099(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00868099 FSTP ST0 */
    fpush(c, rdf64(0x9ebfb8u));  /* 0086809b FLD double ptr [0x9ebfb8] */
    c->eip = 0x8680a1u; recomp_jump(c, 0x8680bau); return;  /* 008680a1 JMP 0x8680ba */
}
__attribute__((noinline)) void fn_008680a3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa58dc0u));  /* 008680a3 FLD double ptr [0xa58dc0] */
    {   /* 008680a9 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008680ab FNSTSW AX */
    {   /* 008680ad TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8680b0u; recomp_jump(c, 0x8680bau); return; }  /* 008680b0 JNE 0x8680ba */
    c->eip = 0x8680b0u; recomp_jump(c, 0x8680b2u); return;
}
__attribute__((noinline)) void fn_008680b2(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008680b2 FSTP ST0 */
    fpush(c, rdf64(0xa58dc0u));  /* 008680b4 FLD double ptr [0xa58dc0] */
    c->eip = 0x8680b4u; recomp_jump(c, 0x8680bau); return;
}
__attribute__((noinline)) void fn_008680ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x100u));  /* 008680ba MOV EAX,dword ptr [ESI + 0x100] */
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 008680c0 FST float ptr [ESP + 0x38] */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 008680c4 MOV EDX,dword ptr [ESP + 0x38] */
    wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));  /* 008680c8 FST float ptr [ESP + 0x3c] */
    c->r[1] = (c->r[0] + 0x290u);  /* 008680cc LEA ECX,dword ptr [EAX + 0x290] */
    {   /* 008680d2 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008680d6 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 008680d8 MOV EDX,dword ptr [ESP + 0x3c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 008680dc MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 008680df MOV EDX,dword ptr [ESP + 0x40] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008680e3 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 008680e6 INC dword ptr [EAX + 0x20c] */
        uint32_t ad_ = (c->r[0] + 0x20cu);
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
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008680ec MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 008680f0 MOV dword ptr [ESP + 0x38],EAX */
    c->r[0] = rd32((c->r[6] + 0x100u));  /* 008680f4 MOV EAX,dword ptr [ESI + 0x100] */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 008680fa MOV EDX,dword ptr [ESP + 0x38] */
    c->r[1] = (c->r[0] + 0x29cu);  /* 008680fe LEA ECX,dword ptr [EAX + 0x29c] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00868104 MOV dword ptr [ECX],EDX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 00868106 MOV dword ptr [ESP + 0x3c],0x0 */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0086810e MOV EDX,dword ptr [ESP + 0x3c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 00868112 MOV dword ptr [ECX + 0x4],EDX */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 00868115 MOV dword ptr [ESP + 0x40],0x0 */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0086811d MOV EDX,dword ptr [ESP + 0x40] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 00868121 MOV dword ptr [ECX + 0x8],EDX */
    c->r[1] = rd32((c->r[0] + 0x20cu));  /* 00868124 MOV ECX,dword ptr [EAX + 0x20c] */
    {   /* 0086812a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0086812b INC ECX */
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
    {   /* 0086812c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x20cu), (uint32_t)(c->r[1]));  /* 0086812d MOV dword ptr [EAX + 0x20c],ECX */
    c->r[1] = rd32((c->r[4] + 0xe8u));  /* 00868133 MOV ECX,dword ptr [ESP + 0xe8] */
    {   /* 0086813a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0086813b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0086813c MOV dword ptr FS:[0x0],ECX */
    {   /* 00868143 ADD ESP,0xec */
        uint32_t a_ = c->r[4], b_ = 0xecu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00868149 RET 0x10 */
}
__attribute__((noinline)) void fn_00868150(X86 *RECOMP_CTX c) {
    {   /* 00868150 SUB ESP,0x10 */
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
    {   /* 00868153 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00868154 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 00868155 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 00868159 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 0086815b MOV EBX,ECX */
    if (!c->eflags_zf) { c->eip = 0x86815du; recomp_jump(c, 0x868169u); return; }  /* 0086815d JNE 0x868169 */
    c->eip = 0x86815du; recomp_jump(c, 0x86815fu); return;
}
__attribute__((noinline)) void fn_0086815f(X86 *RECOMP_CTX c) {
    {   /* 0086815f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00868160 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00868162 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00868163 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00868166 RET 0x8 */
}
__attribute__((noinline)) void fn_00868169(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00868169 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0086816b MOV ECX,ESI */
    {   /* 0086816d CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x868170u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86816du; recomp_jump(c, 0x868170u); return;
}
__attribute__((noinline)) void fn_00868170(X86 *RECOMP_CTX c) {
    {   /* 00868170 CMP EAX,0xb48ec0 */
        uint32_t a_ = c->r[0], b_ = 0xb48ec0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x868175u; recomp_jump(c, 0x868181u); return; }  /* 00868175 JNE 0x868181 */
    c->eip = 0x868175u; recomp_jump(c, 0x868177u); return;
}
__attribute__((noinline)) void fn_00868177(X86 *RECOMP_CTX c) {
    {   /* 00868177 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00868178 MOV AL,0x1 */
    {   /* 0086817a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0086817b ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0086817e RET 0x8 */
}
__attribute__((noinline)) void fn_00868181(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00868181 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[3] + 0x14cu));  /* 00868185 MOV EAX,dword ptr [EBX + 0x14c] */
    {   /* 0086818b ADD ECX,0x108 */
        uint32_t a_ = c->r[1], b_ = 0x108u;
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
    c->r[2] = rd32(c->r[1]);  /* 00868191 MOV EDX,dword ptr [ECX] */
    {   /* 00868193 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 00868195 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 00868198 MOV dword ptr [ESP + 0x8],EDX */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0086819c MOV EDX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0086819f MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 008681a3 MOV EAX,dword ptr [ECX + 0xc] */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 008681a6 MOV byte ptr [ESP + 0x20],0x1 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 008681ab MOV dword ptr [ESP + 0x10],EDX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 008681af MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x8681b3u; recomp_jump(c, 0x868215u); return; }  /* 008681b3 JE 0x868215 */
    c->eip = 0x8681b3u; recomp_jump(c, 0x8681b5u); return;
}
__attribute__((noinline)) void fn_008681b5(X86 *RECOMP_CTX c) {
    {   /* 008681b5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008681b6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008681b7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = (c->r[3] + 0x150u);  /* 008681b9 LEA EBP,dword ptr [EBX + 0x150] */
    ;  /* 008681bf NOP */
    c->eip = 0x8681bfu; recomp_jump(c, 0x8681c0u); return;
}
__attribute__((noinline)) void fn_008681c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x1b0u));  /* 008681c0 MOV EAX,dword ptr [EBX + 0x1b0] */
    c->r[6] = 0x1u;  /* 008681c6 MOV ESI,0x1 */
    c->r[1] = c->r[7];  /* 008681cb MOV ECX,EDI */
    c->r[6] = shl32_f(c, c->r[6], (uint32_t)(uint8_t)c->r[1]);  /* 008681cd SHL ESI,CL */
    {   /* 008681cf TEST ESI,EAX */
        uint32_t r_ = (c->r[6] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8681d1u; recomp_jump(c, 0x8681feu); return; }  /* 008681d1 JE 0x8681fe */
    c->eip = 0x8681d1u; recomp_jump(c, 0x8681d3u); return;
}
__attribute__((noinline)) void fn_008681d3(X86 *RECOMP_CTX c) {
    {   /* 008681d3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008681d4 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 008681d8 CALL 0x4763a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8681ddu);
        recomp_call(c, 0x4763a0u);
    }
    c->eip = 0x8681d8u; recomp_jump(c, 0x8681ddu); return;
}
__attribute__((noinline)) void fn_008681dd(X86 *RECOMP_CTX c) {
    {   /* 008681dd CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x8681e0u; recomp_jump(c, 0x8681e9u); return; }  /* 008681e0 JNE 0x8681e9 */
    c->eip = 0x8681e0u; recomp_jump(c, 0x8681e2u); return;
}
__attribute__((noinline)) void fn_008681e2(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x28u), (uint8_t)(0x0u));  /* 008681e2 MOV byte ptr [ESP + 0x28],0x0 */
    c->eip = 0x8681e7u; recomp_jump(c, 0x8681feu); return;  /* 008681e7 JMP 0x8681fe */
}
__attribute__((noinline)) void fn_008681e9(X86 *RECOMP_CTX c) {
    {   /* 008681e9 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x8681ecu; recomp_jump(c, 0x8681feu); return; }  /* 008681ec JNE 0x8681fe */
    c->eip = 0x8681ecu; recomp_jump(c, 0x8681eeu); return;
}
__attribute__((noinline)) void fn_008681ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x1b0u));  /* 008681ee MOV EAX,dword ptr [EBX + 0x1b0] */
    c->r[6] = ~c->r[6];  /* 008681f4 NOT ESI */
    {   /* 008681f6 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x1b0u), (uint32_t)(c->r[0]));  /* 008681f8 MOV dword ptr [EBX + 0x1b0],EAX */
    c->eip = 0x8681f8u; recomp_jump(c, 0x8681feu); return;
}
__attribute__((noinline)) void fn_008681fe(X86 *RECOMP_CTX c) {
    {   /* 008681fe INC EDI */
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
    {   /* 008681ff ADD EBP,0x10 */
        uint32_t a_ = c->r[5], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00868202 CMP EDI,0x6 */
        uint32_t a_ = c->r[7], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x868205u; recomp_jump(c, 0x8681c0u); return; }  /* 00868205 JB 0x8681c0 */
    c->eip = 0x868205u; recomp_jump(c, 0x868207u); return;
}
__attribute__((noinline)) void fn_00868207(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 00868207 MOV AL,byte ptr [ESP + 0x28] */
    {   /* 0086820b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0086820c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0086820d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0086820e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0086820f ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00868212 RET 0x8 */
}
__attribute__((noinline)) void fn_00868215(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x170u)));  /* 00868215 FLD float ptr [ESI + 0x170] */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 0086821b MOV byte ptr [ESP + 0x20],0x1 */
    {   /* 00868220 FSUB float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[6] + 0x174u)));  /* 00868224 FLD float ptr [ESI + 0x174] */
    {   /* 0086822a FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[6] + 0x178u)));  /* 0086822e FLD float ptr [ESI + 0x178] */
    {   /* 00868234 FSUB float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 00868238 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0086823a FMUL ST1 */
    fpush_st(c, 2);  /* 0086823c FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0086823e FMUL ST3 */
    {   /* 00868240 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 00868242 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 00868244 FMUL ST4 */
    {   /* 00868246 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00868248 FSQRT */
    {   /* 0086824a FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0086824c FSTP ST0 */
    fdrop(c);  /* 0086824e FSTP ST0 */
    {   /* 00868250 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00868254 FCOMP float ptr [ESI + 0x29c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x29cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086825a FNSTSW AX */
    {   /* 0086825c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x86825fu; recomp_jump(c, 0x868266u); return; }  /* 0086825f JNP 0x868266 */
    c->eip = 0x86825fu; recomp_jump(c, 0x868261u); return;
}
__attribute__((noinline)) void fn_00868261(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x20u), (uint8_t)(0x0u));  /* 00868261 MOV byte ptr [ESP + 0x20],0x0 */
    c->eip = 0x868261u; recomp_jump(c, 0x868266u); return;
}
__attribute__((noinline)) void fn_00868266(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x20u))) & 0xffu);  /* 00868266 MOV AL,byte ptr [ESP + 0x20] */
    {   /* 0086826a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0086826b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0086826c ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0086826f RET 0x8 */
}
__attribute__((noinline)) void fn_00868280(X86 *RECOMP_CTX c) {
    {   /* 00868280 SUB ESP,0x24 */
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
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00868283 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 00868287 ADD EAX,0x170 */
        uint32_t a_ = c->r[0], b_ = 0x170u;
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
    c->r[2] = rd32(c->r[0]);  /* 0086828c MOV EDX,dword ptr [EAX] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 0086828e MOV dword ptr [ESP + 0xc],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00868292 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00868295 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 00868298 MOV dword ptr [ESP + 0x10],EDX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0086829c MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[1] + 0x100u));  /* 008682a0 MOV EAX,dword ptr [ECX + 0x100] */
    fpush(c, (double)rdf32((c->r[0] + 0x29cu)));  /* 008682a6 FLD float ptr [EAX + 0x29c] */
    {   /* 008682ac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x170u);  /* 008682ad LEA EDX,dword ptr [EAX + 0x170] */
    c->r[6] = rd32(c->r[2]);  /* 008682b3 MOV ESI,dword ptr [EDX] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 008682b5 MOV dword ptr [ESP + 0x1c],ESI */
    c->r[6] = rd32((c->r[2] + 0x4u));  /* 008682b9 MOV ESI,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 008682bc MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 008682bf MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = (c->r[0] + 0x290u);  /* 008682c3 LEA EDX,dword ptr [EAX + 0x290] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0xfcu))) & 0xffu);  /* 008682c9 MOV AL,byte ptr [ECX + 0xfc] */
    {   /* 008682cf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 008682d1 MOV dword ptr [ESP + 0x20],ESI */
    c->r[6] = rd32(c->r[2]);  /* 008682d5 MOV ESI,dword ptr [EDX] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 008682d7 MOV dword ptr [ESP + 0x4],ESI */
    c->r[6] = rd32((c->r[2] + 0x4u));  /* 008682db MOV ESI,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 008682de MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 008682e1 MOV dword ptr [ESP + 0x8],ESI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 008682e5 MOV dword ptr [ESP + 0xc],EDX */
    wr32((c->r[1] + 0xd0u), (uint32_t)(0x3f800000u));  /* 008682e9 MOV dword ptr [ECX + 0xd0],0x3f800000 */
    {   /* 008682f3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x8682f4u; recomp_jump(c, 0x86837bu); return; }  /* 008682f4 JE 0x86837b */
    c->eip = 0x8682f4u; recomp_jump(c, 0x8682fau); return;
}
__attribute__((noinline)) void fn_008682fa(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 008682fa FLD float ptr [ESP + 0xc] */
    {   /* 008682fe FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00868302 FLD float ptr [ESP + 0x10] */
    {   /* 00868306 FSUB float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0086830a FLD float ptr [ESP + 0x14] */
    {   /* 0086830e FSUB float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 00868312 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00868314 FMUL ST1 */
    fpush_st(c, 2);  /* 00868316 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 00868318 FMUL ST3 */
    {   /* 0086831a FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 0086831c FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0086831e FMUL ST4 */
    {   /* 00868320 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00868322 FSQRT */
    {   /* 00868324 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00868326 FSTP ST0 */
    fdrop(c);  /* 00868328 FSTP ST0 */
    {   /* 0086832a FDIVRP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0086832c FLD float ptr [0xa60f94] */
    {   /* 00868332 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00868334 FNSTSW AX */
    {   /* 00868336 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x868339u; recomp_jump(c, 0x868363u); return; }  /* 00868339 JE 0x868363 */
    c->eip = 0x868339u; recomp_jump(c, 0x86833bu); return;
}
__attribute__((noinline)) void fn_0086833b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0086833b FLD float ptr [0x9eb4e0] */
    {   /* 00868341 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00868343 FNSTSW AX */
    {   /* 00868345 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x868348u; recomp_jump(c, 0x868354u); return; }  /* 00868348 JP 0x868354 */
    c->eip = 0x868348u; recomp_jump(c, 0x86834au); return;
}
__attribute__((noinline)) void fn_0086834a(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0086834a FSTP ST0 */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0086834c FLD float ptr [0x9eb4e0] */
    c->eip = 0x868352u; recomp_jump(c, 0x86836bu); return;  /* 00868352 JMP 0x86836b */
}
__attribute__((noinline)) void fn_00868354(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 00868354 FLD float ptr [0xa60f94] */
    {   /* 0086835a FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086835c FNSTSW AX */
    {   /* 0086835e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x868361u; recomp_jump(c, 0x86836bu); return; }  /* 00868361 JNE 0x86836b */
    c->eip = 0x868361u; recomp_jump(c, 0x868363u); return;
}
__attribute__((noinline)) void fn_00868363(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00868363 FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 00868365 FLD float ptr [0xa60f94] */
    c->eip = 0x868365u; recomp_jump(c, 0x86836bu); return;
}
__attribute__((noinline)) void fn_0086836b(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 0086836b FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0086836d FMUL ST1 */
    {   /* 0086836f FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 00868375 FSTP float ptr [ECX + 0xd0] */
        wrf32((c->r[1] + 0xd0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x868375u; recomp_jump(c, 0x86837bu); return;
}
__attribute__((noinline)) void fn_0086837b(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0086837b FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0086837d FLD float ptr [ESP + 0x4] */
    {   /* 00868381 FCOMP float ptr [ESP + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00868385 FNSTSW AX */
    {   /* 00868387 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86838au; recomp_jump(c, 0x868392u); return; }  /* 0086838a JNE 0x868392 */
    c->eip = 0x86838au; recomp_jump(c, 0x86838cu); return;
}
__attribute__((noinline)) void fn_0086838c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0086838c FLD float ptr [ESP + 0x4] */
    c->eip = 0x868390u; recomp_jump(c, 0x868396u); return;  /* 00868390 JMP 0x868396 */
}
__attribute__((noinline)) void fn_00868392(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 00868392 FLD float ptr [ESP + 0x8] */
    c->eip = 0x868392u; recomp_jump(c, 0x868396u); return;
}
__attribute__((noinline)) void fn_00868396(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[4]));  /* 00868396 FLD float ptr [ESP] */
    {   /* 00868399 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086839b FNSTSW AX */
    fdrop(c);  /* 0086839d FSTP ST0 */
    {   /* 0086839f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8683a2u; recomp_jump(c, 0x8683b9u); return; }  /* 008683a2 JNE 0x8683b9 */
    c->eip = 0x8683a2u; recomp_jump(c, 0x8683a4u); return;
}
__attribute__((noinline)) void fn_008683a4(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(c->r[4]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0xd0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[1] + 0xd0u), fto_float(c, ST(c, 0)));  /* 008683ad FST float ptr [ECX + 0xd0] */
    {   /* 008683b3 ADD ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008683b6 RET 0x4 */
}
__attribute__((noinline)) void fn_008683b9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 008683b9 FLD float ptr [ESP + 0x4] */
    {   /* 008683bd FCOMP float ptr [ESP + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008683c1 FNSTSW AX */
    {   /* 008683c3 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8683c6u; recomp_jump(c, 0x8683deu); return; }  /* 008683c6 JNE 0x8683de */
    c->eip = 0x8683c6u; recomp_jump(c, 0x8683c8u); return;
}
__attribute__((noinline)) void fn_008683c8(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0xd0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[1] + 0xd0u), fto_float(c, ST(c, 0)));  /* 008683d2 FST float ptr [ECX + 0xd0] */
    {   /* 008683d8 ADD ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008683db RET 0x4 */
}
__attribute__((noinline)) void fn_008683de(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0xd0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[1] + 0xd0u), fto_float(c, ST(c, 0)));  /* 008683e8 FST float ptr [ECX + 0xd0] */
    {   /* 008683ee ADD ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008683f1 RET 0x4 */
}
__attribute__((noinline)) void fn_00868400(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x100u));  /* 00868400 MOV EAX,dword ptr [ECX + 0x100] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00868406 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0086840a SUB ESP,0x18 */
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
    {   /* 0086840d CMP EAX,EDX */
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
    if (c->eflags_zf) { c->eip = 0x86840fu; recomp_jump(c, 0x868570u); return; }  /* 0086840f JE 0x868570 */
    c->eip = 0x86840fu; recomp_jump(c, 0x868415u); return;
}
__attribute__((noinline)) void fn_00868415(X86 *RECOMP_CTX c) {
    {   /* 00868415 CMP byte ptr [ECX + 0xf4],0x1 */
        uint32_t ad_ = (c->r[1] + 0xf4u);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86841cu; recomp_jump(c, 0x868570u); return; }  /* 0086841c JE 0x868570 */
    c->eip = 0x86841cu; recomp_jump(c, 0x868422u); return;
}
__attribute__((noinline)) void fn_00868422(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x29cu)));  /* 00868422 FLD float ptr [EAX + 0x29c] */
    {   /* 00868428 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[0] + 0x170u);  /* 00868429 LEA EDX,dword ptr [EAX + 0x170] */
    c->r[6] = rd32(c->r[2]);  /* 0086842f MOV ESI,dword ptr [EDX] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 00868431 MOV dword ptr [ESP + 0x10],ESI */
    c->r[6] = rd32((c->r[2] + 0x4u));  /* 00868435 MOV ESI,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 00868438 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0086843b MOV dword ptr [ESP + 0x18],EDX */
    c->r[2] = (c->r[0] + 0x290u);  /* 0086843f LEA EDX,dword ptr [EAX + 0x290] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0xfcu))) & 0xffu);  /* 00868445 MOV AL,byte ptr [ECX + 0xfc] */
    {   /* 0086844b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0086844d MOV dword ptr [ESP + 0x14],ESI */
    c->r[6] = rd32(c->r[2]);  /* 00868451 MOV ESI,dword ptr [EDX] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00868453 MOV dword ptr [ESP + 0x4],ESI */
    c->r[6] = rd32((c->r[2] + 0x4u));  /* 00868457 MOV ESI,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0086845a MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0086845d MOV dword ptr [ESP + 0x8],ESI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 00868461 MOV dword ptr [ESP + 0xc],EDX */
    wr32((c->r[1] + 0xd0u), (uint32_t)(0x3f800000u));  /* 00868465 MOV dword ptr [ECX + 0xd0],0x3f800000 */
    {   /* 0086846f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x868470u; recomp_jump(c, 0x8684f7u); return; }  /* 00868470 JE 0x8684f7 */
    c->eip = 0x868470u; recomp_jump(c, 0x868476u); return;
}
__attribute__((noinline)) void fn_00868476(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 00868476 FLD float ptr [ESP + 0x1c] */
    {   /* 0086847a FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0086847e FLD float ptr [ESP + 0x20] */
    {   /* 00868482 FSUB float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 00868486 FLD float ptr [ESP + 0x24] */
    {   /* 0086848a FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0086848e FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00868490 FMUL ST1 */
    fpush_st(c, 2);  /* 00868492 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 00868494 FMUL ST3 */
    {   /* 00868496 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 00868498 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0086849a FMUL ST4 */
    {   /* 0086849c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0086849e FSQRT */
    {   /* 008684a0 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 008684a2 FSTP ST0 */
    fdrop(c);  /* 008684a4 FSTP ST0 */
    {   /* 008684a6 FDIVRP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 008684a8 FLD float ptr [0xa60f94] */
    {   /* 008684ae FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008684b0 FNSTSW AX */
    {   /* 008684b2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8684b5u; recomp_jump(c, 0x8684dfu); return; }  /* 008684b5 JE 0x8684df */
    c->eip = 0x8684b5u; recomp_jump(c, 0x8684b7u); return;
}
__attribute__((noinline)) void fn_008684b7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008684b7 FLD float ptr [0x9eb4e0] */
    {   /* 008684bd FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008684bf FNSTSW AX */
    {   /* 008684c1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8684c4u; recomp_jump(c, 0x8684d0u); return; }  /* 008684c4 JP 0x8684d0 */
    c->eip = 0x8684c4u; recomp_jump(c, 0x8684c6u); return;
}
__attribute__((noinline)) void fn_008684c6(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008684c6 FSTP ST0 */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 008684c8 FLD float ptr [0x9eb4e0] */
    c->eip = 0x8684ceu; recomp_jump(c, 0x8684e7u); return;  /* 008684ce JMP 0x8684e7 */
}
__attribute__((noinline)) void fn_008684d0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 008684d0 FLD float ptr [0xa60f94] */
    {   /* 008684d6 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008684d8 FNSTSW AX */
    {   /* 008684da TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8684ddu; recomp_jump(c, 0x8684e7u); return; }  /* 008684dd JNE 0x8684e7 */
    c->eip = 0x8684ddu; recomp_jump(c, 0x8684dfu); return;
}
__attribute__((noinline)) void fn_008684df(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008684df FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 008684e1 FLD float ptr [0xa60f94] */
    c->eip = 0x8684e1u; recomp_jump(c, 0x8684e7u); return;
}
__attribute__((noinline)) void fn_008684e7(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 008684e7 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 008684e9 FMUL ST1 */
    {   /* 008684eb FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 008684f1 FSTP float ptr [ECX + 0xd0] */
        wrf32((c->r[1] + 0xd0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x8684f1u; recomp_jump(c, 0x8684f7u); return;
}
__attribute__((noinline)) void fn_008684f7(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008684f7 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 008684f9 FLD float ptr [ESP + 0x4] */
    {   /* 008684fd FCOMP float ptr [ESP + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00868501 FNSTSW AX */
    {   /* 00868503 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x868506u; recomp_jump(c, 0x86850eu); return; }  /* 00868506 JNE 0x86850e */
    c->eip = 0x868506u; recomp_jump(c, 0x868508u); return;
}
__attribute__((noinline)) void fn_00868508(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 00868508 FLD float ptr [ESP + 0x4] */
    c->eip = 0x86850cu; recomp_jump(c, 0x868512u); return;  /* 0086850c JMP 0x868512 */
}
__attribute__((noinline)) void fn_0086850e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0086850e FLD float ptr [ESP + 0x8] */
    c->eip = 0x86850eu; recomp_jump(c, 0x868512u); return;
}
__attribute__((noinline)) void fn_00868512(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[4]));  /* 00868512 FLD float ptr [ESP] */
    {   /* 00868515 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00868517 FNSTSW AX */
    fdrop(c);  /* 00868519 FSTP ST0 */
    {   /* 0086851b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86851eu; recomp_jump(c, 0x868535u); return; }  /* 0086851e JNE 0x868535 */
    c->eip = 0x86851eu; recomp_jump(c, 0x868520u); return;
}
__attribute__((noinline)) void fn_00868520(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(c->r[4]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0xd0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[1] + 0xd0u), fto_float(c, ST(c, 0)));  /* 00868529 FST float ptr [ECX + 0xd0] */
    {   /* 0086852f ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00868532 RET 0x10 */
}
__attribute__((noinline)) void fn_00868535(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 00868535 FLD float ptr [ESP + 0x4] */
    {   /* 00868539 FCOMP float ptr [ESP + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086853d FNSTSW AX */
    {   /* 0086853f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x868542u; recomp_jump(c, 0x86855au); return; }  /* 00868542 JNE 0x86855a */
    c->eip = 0x868542u; recomp_jump(c, 0x868544u); return;
}
__attribute__((noinline)) void fn_00868544(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0xd0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[1] + 0xd0u), fto_float(c, ST(c, 0)));  /* 0086854e FST float ptr [ECX + 0xd0] */
    {   /* 00868554 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00868557 RET 0x10 */
}
__attribute__((noinline)) void fn_0086855a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0xd0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[1] + 0xd0u), fto_float(c, ST(c, 0)));  /* 00868564 FST float ptr [ECX + 0xd0] */
    {   /* 0086856a ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0086856d RET 0x10 */
}
__attribute__((noinline)) void fn_00868570(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 00868570 FLD float ptr [0xa60f94] */
    {   /* 00868576 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00868579 RET 0x10 */
}
__attribute__((noinline)) void fn_00868580(X86 *RECOMP_CTX c) {
    {   /* 00868580 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 00868581 MOV BL,byte ptr [ESP + 0x8] */
    {   /* 00868585 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00868586 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0xf4u))) & 0xffu);  /* 00868588 MOV AL,byte ptr [ESI + 0xf4] */
    {   /* 0086858e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x868590u; recomp_jump(c, 0x868596u); return; }  /* 00868590 JE 0x868596 */
    c->eip = 0x868590u; recomp_jump(c, 0x868592u); return;
}
__attribute__((noinline)) void fn_00868592(X86 *RECOMP_CTX c) {
    {   /* 00868592 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x868594u; recomp_jump(c, 0x8685b2u); return; }  /* 00868594 JE 0x8685b2 */
    c->eip = 0x868594u; recomp_jump(c, 0x868596u); return;
}
__attribute__((noinline)) void fn_00868596(X86 *RECOMP_CTX c) {
    {   /* 00868596 CMP dword ptr [0xb4f240],0x3 */
        uint32_t ad_ = 0xb4f240u;
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x86859du; recomp_jump(c, 0x8685b2u); return; }  /* 0086859d JL 0x8685b2 */
    c->eip = 0x86859du; recomp_jump(c, 0x86859fu); return;
}
__attribute__((noinline)) void fn_0086859f(X86 *RECOMP_CTX c) {
    {   /* 0086859f TEST byte ptr [0xb4f234],0x10 */
        uint32_t r_ = (rd8(0xb4f234u) & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x0u;  /* 008685a6 MOV EAX,0x0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 008685ab SETG AL */
    {   /* 008685ae TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8685b0u; recomp_jump(c, 0x868603u); return; }  /* 008685b0 JNE 0x868603 */
    c->eip = 0x8685b0u; recomp_jump(c, 0x8685b2u); return;
}
__attribute__((noinline)) void fn_008685b2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x114u));  /* 008685b2 MOV EAX,dword ptr [ESI + 0x114] */
    {   /* 008685b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8685bau; recomp_jump(c, 0x868603u); return; }  /* 008685ba JE 0x868603 */
    c->eip = 0x8685bau; recomp_jump(c, 0x8685bcu); return;
}
__attribute__((noinline)) void fn_008685bc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f248u);  /* 008685bc MOV ECX,dword ptr [0xb4f248] */
    {   /* 008685c2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008685c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008685c4 CALL 0x86c7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8685c9u);
        recomp_call(c, 0x86c7a0u);
    }
    c->eip = 0x8685c4u; recomp_jump(c, 0x8685c9u); return;
}
__attribute__((noinline)) void fn_008685c9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x114u));  /* 008685c9 MOV EDI,dword ptr [ESI + 0x114] */
    {   /* 008685cf TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8685d1u; recomp_jump(c, 0x8685f7u); return; }  /* 008685d1 JE 0x8685f7 */
    c->eip = 0x8685d1u; recomp_jump(c, 0x8685d3u); return;
}
__attribute__((noinline)) void fn_008685d3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008685d3 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008685d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008685d7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8685ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8685d7u; recomp_jump(c, 0x8685ddu); return;
}
__attribute__((noinline)) void fn_008685dd(X86 *RECOMP_CTX c) {
    {   /* 008685dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8685dfu; recomp_jump(c, 0x8685edu); return; }  /* 008685df JNE 0x8685ed */
    c->eip = 0x8685dfu; recomp_jump(c, 0x8685e1u); return;
}
__attribute__((noinline)) void fn_008685e1(X86 *RECOMP_CTX c) {
    {   /* 008685e1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8685e3u; recomp_jump(c, 0x8685edu); return; }  /* 008685e3 JE 0x8685ed */
    c->eip = 0x8685e3u; recomp_jump(c, 0x8685e5u); return;
}
__attribute__((noinline)) void fn_008685e5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008685e5 MOV EDX,dword ptr [EDI] */
    {   /* 008685e7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008685e9 MOV ECX,EDI */
    {   /* 008685eb CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8685edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8685ebu; recomp_jump(c, 0x8685edu); return;
}
__attribute__((noinline)) void fn_008685ed(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x114u), (uint32_t)(0x0u));  /* 008685ed MOV dword ptr [ESI + 0x114],0x0 */
    c->eip = 0x8685edu; recomp_jump(c, 0x8685f7u); return;
}
__attribute__((noinline)) void fn_008685f7(X86 *RECOMP_CTX c) {
    {   /* 008685f7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + 0xf4u), (uint8_t)((uint8_t)c->r[3]));  /* 008685f8 MOV byte ptr [ESI + 0xf4],BL */
    {   /* 008685fe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008685ff POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00868600 RET 0x4 */
}
__attribute__((noinline)) void fn_00868603(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0xf4u), (uint8_t)((uint8_t)c->r[3]));  /* 00868603 MOV byte ptr [ESI + 0xf4],BL */
    {   /* 00868609 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0086860a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0086860b RET 0x4 */
}
__attribute__((noinline)) void fn_00868610(X86 *RECOMP_CTX c) {
    {   /* 00868610 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00868611 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00868612 MOV EBX,ECX */
    c->r[6] = rd32((c->r[3] + 0x100u));  /* 00868614 MOV ESI,dword ptr [EBX + 0x100] */
    {   /* 0086861a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0086861b MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0086861f CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x868621u; recomp_jump(c, 0x868655u); return; }  /* 00868621 JE 0x868655 */
    c->eip = 0x868621u; recomp_jump(c, 0x868623u); return;
}
__attribute__((noinline)) void fn_00868623(X86 *RECOMP_CTX c) {
    {   /* 00868623 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x868625u; recomp_jump(c, 0x868641u); return; }  /* 00868625 JE 0x868641 */
    c->eip = 0x868625u; recomp_jump(c, 0x868627u); return;
}
__attribute__((noinline)) void fn_00868627(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00868627 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0086862a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086862b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x868631u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86862bu; recomp_jump(c, 0x868631u); return;
}
__attribute__((noinline)) void fn_00868631(X86 *RECOMP_CTX c) {
    {   /* 00868631 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x868633u; recomp_jump(c, 0x868641u); return; }  /* 00868633 JNE 0x868641 */
    c->eip = 0x868633u; recomp_jump(c, 0x868635u); return;
}
__attribute__((noinline)) void fn_00868635(X86 *RECOMP_CTX c) {
    {   /* 00868635 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x868637u; recomp_jump(c, 0x868641u); return; }  /* 00868637 JE 0x868641 */
    c->eip = 0x868637u; recomp_jump(c, 0x868639u); return;
}
__attribute__((noinline)) void fn_00868639(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00868639 MOV EDX,dword ptr [ESI] */
    {   /* 0086863b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0086863d MOV ECX,ESI */
    {   /* 0086863f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x868641u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86863fu; recomp_jump(c, 0x868641u); return;
}
__attribute__((noinline)) void fn_00868641(X86 *RECOMP_CTX c) {
    {   /* 00868641 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x100u), (uint32_t)(c->r[7]));  /* 00868643 MOV dword ptr [EBX + 0x100],EDI */
    if (c->eflags_zf) { c->eip = 0x868649u; recomp_jump(c, 0x868672u); return; }  /* 00868649 JE 0x868672 */
    c->eip = 0x868649u; recomp_jump(c, 0x86864bu); return;
}
__attribute__((noinline)) void fn_0086864b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0086864b LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0086864e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086864f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x868655u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86864fu; recomp_jump(c, 0x868655u); return;
}
__attribute__((noinline)) void fn_00868655(X86 *RECOMP_CTX c) {
    {   /* 00868655 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x868657u; recomp_jump(c, 0x868672u); return; }  /* 00868657 JE 0x868672 */
    c->eip = 0x868657u; recomp_jump(c, 0x868659u); return;
}
__attribute__((noinline)) void fn_00868659(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00868659 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0086865b MOV ECX,EDI */
    {   /* 0086865d CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x868660u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86865du; recomp_jump(c, 0x868660u); return;
}
__attribute__((noinline)) void fn_00868660(X86 *RECOMP_CTX c) {
    {   /* 00868660 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x868662u; recomp_jump(c, 0x868672u); return; }  /* 00868662 JE 0x868672 */
    c->eip = 0x868662u; recomp_jump(c, 0x868664u); return;
}
__attribute__((noinline)) void fn_00868664(X86 *RECOMP_CTX c) {
    {   /* 00868664 CMP EAX,0xb49458 */
        uint32_t a_ = c->r[0], b_ = 0xb49458u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x868669u; recomp_jump(c, 0x8686aau); return; }  /* 00868669 JE 0x8686aa */
    c->eip = 0x868669u; recomp_jump(c, 0x86866bu); return;
}
__attribute__((noinline)) void fn_0086866b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0086866b MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0086866e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x868670u; recomp_jump(c, 0x868664u); return; }  /* 00868670 JNE 0x868664 */
    c->eip = 0x868670u; recomp_jump(c, 0x868672u); return;
}
__attribute__((noinline)) void fn_00868672(X86 *RECOMP_CTX c) {
    {   /* 00868672 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x868672u; recomp_jump(c, 0x868674u); return;
}
__attribute__((noinline)) void fn_00868674(X86 *RECOMP_CTX c) {
    {   /* 00868674 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0xfcu), (uint8_t)((uint8_t)c->r[0]));  /* 00868676 MOV byte ptr [EBX + 0xfc],AL */
    if (c->eflags_zf) { c->eip = 0x86867cu; recomp_jump(c, 0x8686aeu); return; }  /* 0086867c JE 0x8686ae */
    c->eip = 0x86867cu; recomp_jump(c, 0x86867eu); return;
}
__attribute__((noinline)) void fn_0086867e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x104u))) & 0xffu);  /* 0086867e MOV AL,byte ptr [EBX + 0x104] */
    {   /* 00868684 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x868686u; recomp_jump(c, 0x8686b8u); return; }  /* 00868686 JE 0x8686b8 */
    c->eip = 0x868686u; recomp_jump(c, 0x868688u); return;
}
__attribute__((noinline)) void fn_00868688(X86 *RECOMP_CTX c) {
    {   /* 00868688 ADD EDI,0x170 */
        uint32_t a_ = c->r[7], b_ = 0x170u;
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
    c->r[0] = rd32(c->r[7]);  /* 0086868e MOV EAX,dword ptr [EDI] */
    {   /* 00868690 ADD EBX,0x108 */
        uint32_t a_ = c->r[3], b_ = 0x108u;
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
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 00868696 MOV dword ptr [EBX],EAX */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 00868698 MOV ECX,dword ptr [EDI + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[1]));  /* 0086869b MOV dword ptr [EBX + 0x4],ECX */
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 0086869e MOV EDX,dword ptr [EDI + 0x8] */
    {   /* 008686a1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008686a2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[2]));  /* 008686a3 MOV dword ptr [EBX + 0x8],EDX */
    {   /* 008686a6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008686a7 RET 0x4 */
}
__attribute__((noinline)) void fn_008686aa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 008686aa MOV AL,0x1 */
    c->eip = 0x8686acu; recomp_jump(c, 0x868674u); return;  /* 008686ac JMP 0x868674 */
}
__attribute__((noinline)) void fn_008686ae(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0xd4u), (uint32_t)(0x3f800000u));  /* 008686ae MOV dword ptr [EBX + 0xd4],0x3f800000 */
    c->eip = 0x8686aeu; recomp_jump(c, 0x8686b8u); return;
}
__attribute__((noinline)) void fn_008686b8(X86 *RECOMP_CTX c) {
    {   /* 008686b8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008686b9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008686ba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008686bb RET 0x4 */
}
__attribute__((noinline)) void fn_008686c0(X86 *RECOMP_CTX c) {
    {   /* 008686c0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 008686c1 MOV EBP,ESP */
    {   /* 008686c3 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008686c6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008686c8 PUSH 0x98ebcb */
        uint32_t v_ = 0x98ebcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008686cd MOV EAX,dword ptr FS:[0x0] */
    {   /* 008686d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008686d4 MOV dword ptr FS:[0x0],ESP */
    {   /* 008686db SUB ESP,0x2f0 */
        uint32_t a_ = c->r[4], b_ = 0x2f0u;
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
    c->r[0] = rd32(0xad3404u);  /* 008686e1 MOV EAX,dword ptr [0xad3404] */
    {   /* 008686e6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008686e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((0x3u) & 0xffu);  /* 008686e8 MOV CL,0x3 */
    wr32((c->r[4] + 0x2f0u), (uint32_t)(c->r[0]));  /* 008686ea MOV dword ptr [ESP + 0x2f0],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x4u) & 0xffu);  /* 008686f1 MOV AL,0x4 */
    {   /* 008686f3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2e4u), (uint8_t)(0x0u));  /* 008686f4 MOV byte ptr [ESP + 0x2e4],0x0 */
    wr8((c->r[4] + 0x2e5u), (uint8_t)(0x1u));  /* 008686fc MOV byte ptr [ESP + 0x2e5],0x1 */
    wr8((c->r[4] + 0x2e6u), (uint8_t)(0x0u));  /* 00868704 MOV byte ptr [ESP + 0x2e6],0x0 */
    wr8((c->r[4] + 0x2e7u), (uint8_t)(0x2u));  /* 0086870c MOV byte ptr [ESP + 0x2e7],0x2 */
    wr8((c->r[4] + 0x2e8u), (uint8_t)(0x0u));  /* 00868714 MOV byte ptr [ESP + 0x2e8],0x0 */
    wr8((c->r[4] + 0x2e9u), (uint8_t)((uint8_t)c->r[1]));  /* 0086871c MOV byte ptr [ESP + 0x2e9],CL */
    wr8((c->r[4] + 0x2eau), (uint8_t)(0x0u));  /* 00868723 MOV byte ptr [ESP + 0x2ea],0x0 */
    wr8((c->r[4] + 0x2ebu), (uint8_t)((uint8_t)c->r[0]));  /* 0086872b MOV byte ptr [ESP + 0x2eb],AL */
    wr8((c->r[4] + 0x2ecu), (uint8_t)(0x1u));  /* 00868732 MOV byte ptr [ESP + 0x2ec],0x1 */
    wr8((c->r[4] + 0x2edu), (uint8_t)(0x2u));  /* 0086873a MOV byte ptr [ESP + 0x2ed],0x2 */
    wr8((c->r[4] + 0x2eeu), (uint8_t)(0x1u));  /* 00868742 MOV byte ptr [ESP + 0x2ee],0x1 */
    wr8((c->r[4] + 0x2efu), (uint8_t)((uint8_t)c->r[1]));  /* 0086874a MOV byte ptr [ESP + 0x2ef],CL */
    wr8((c->r[4] + 0x2f0u), (uint8_t)(0x2u));  /* 00868751 MOV byte ptr [ESP + 0x2f0],0x2 */
    wr8((c->r[4] + 0x2f1u), (uint8_t)((uint8_t)c->r[0]));  /* 00868759 MOV byte ptr [ESP + 0x2f1],AL */
    wr8((c->r[4] + 0x2f2u), (uint8_t)((uint8_t)c->r[1]));  /* 00868760 MOV byte ptr [ESP + 0x2f2],CL */
    wr8((c->r[4] + 0x2f3u), (uint8_t)((uint8_t)c->r[0]));  /* 00868767 MOV byte ptr [ESP + 0x2f3],AL */
    c->r[6] = (c->r[4] + 0x210u);  /* 0086876e LEA ESI,dword ptr [ESP + 0x210] */
    c->r[7] = 0x6u;  /* 00868775 MOV EDI,0x6 */
    c->r[3] = c->r[3];  /* 0086877a LEA EBX,dword ptr [EBX] */
    c->eip = 0x86877au; recomp_jump(c, 0x868780u); return;
}
__attribute__((noinline)) void fn_00868780(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00868780 MOV ECX,ESI */
    {   /* 00868782 CALL 0x72a390 */
        c->r[4] -= 4; wr32(c->r[4], 0x868787u);
        recomp_call(c, 0x72a390u);
    }
    c->eip = 0x868782u; recomp_jump(c, 0x868787u); return;
}
__attribute__((noinline)) void fn_00868787(X86 *RECOMP_CTX c) {
    {   /* 00868787 ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    {   /* 0086878a DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86878bu; recomp_jump(c, 0x868780u); return; }  /* 0086878b JNE 0x868780 */
    c->eip = 0x86878bu; recomp_jump(c, 0x86878du); return;
}
__attribute__((noinline)) void fn_0086878d(X86 *RECOMP_CTX c) {
    c->r[3] = 0x3fu;  /* 0086878d MOV EBX,0x3f */
    wr32((c->r[4] + 0x270u), (uint32_t)(c->r[3]));  /* 00868792 MOV dword ptr [ESP + 0x270],EBX */
    c->r[6] = (c->r[4] + 0x278u);  /* 00868799 LEA ESI,dword ptr [ESP + 0x278] */
    c->r[7] = 0x6u;  /* 008687a0 MOV EDI,0x6 */
    c->eip = 0x8687a0u; recomp_jump(c, 0x8687a5u); return;
}
__attribute__((noinline)) void fn_008687a5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008687a5 MOV ECX,ESI */
    {   /* 008687a7 CALL 0x72a390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8687acu);
        recomp_call(c, 0x72a390u);
    }
    c->eip = 0x8687a7u; recomp_jump(c, 0x8687acu); return;
}
__attribute__((noinline)) void fn_008687ac(X86 *RECOMP_CTX c) {
    {   /* 008687ac ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    {   /* 008687af DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8687b0u; recomp_jump(c, 0x8687a5u); return; }  /* 008687b0 JNE 0x8687a5 */
    c->eip = 0x8687b0u; recomp_jump(c, 0x8687b2u); return;
}
__attribute__((noinline)) void fn_008687b2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 008687b2 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[0] = (c->r[6] + 0x170u);  /* 008687b5 LEA EAX,dword ptr [ESI + 0x170] */
    c->r[1] = c->r[0];  /* 008687bb MOV ECX,EAX */
    c->r[2] = rd32(c->r[1]);  /* 008687bd MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[2]));  /* 008687bf MOV dword ptr [ESP + 0x48],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 008687c3 MOV EDX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 008687c6 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[2]));  /* 008687c9 MOV dword ptr [ESP + 0x4c],EDX */
    c->r[2] = rd32((c->r[6] + 0x14cu));  /* 008687cd MOV EDX,dword ptr [ESI + 0x14c] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[2]));  /* 008687d3 MOV dword ptr [ESP + 0x64],EDX */
    c->r[2] = rd32((c->r[6] + 0x164u));  /* 008687d7 MOV EDX,dword ptr [ESI + 0x164] */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[1]));  /* 008687dd MOV dword ptr [ESP + 0x50],ECX */
    c->r[1] = rd32((c->r[6] + 0x158u));  /* 008687e1 MOV ECX,dword ptr [ESI + 0x158] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[1]));  /* 008687e7 MOV dword ptr [ESP + 0x68],ECX */
    c->r[1] = rd32((c->r[4] + 0x64u));  /* 008687eb MOV ECX,dword ptr [ESP + 0x64] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[2]));  /* 008687ef MOV dword ptr [ESP + 0x6c],EDX */
    c->r[2] = rd32((c->r[4] + 0x68u));  /* 008687f3 MOV EDX,dword ptr [ESP + 0x68] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[1]));  /* 008687f7 MOV dword ptr [ESP + 0x7c],ECX */
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 008687fb MOV ECX,dword ptr [ESP + 0x6c] */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[2]));  /* 008687ff MOV dword ptr [ESP + 0x80],EDX */
    c->r[2] = rd32((c->r[6] + 0x150u));  /* 00868806 MOV EDX,dword ptr [ESI + 0x150] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[2]));  /* 0086880c MOV dword ptr [ESP + 0x64],EDX */
    c->r[2] = rd32((c->r[6] + 0x168u));  /* 00868810 MOV EDX,dword ptr [ESI + 0x168] */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[1]));  /* 00868816 MOV dword ptr [ESP + 0x84],ECX */
    c->r[1] = rd32((c->r[6] + 0x15cu));  /* 0086881d MOV ECX,dword ptr [ESI + 0x15c] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[1]));  /* 00868823 MOV dword ptr [ESP + 0x68],ECX */
    c->r[1] = rd32((c->r[4] + 0x64u));  /* 00868827 MOV ECX,dword ptr [ESP + 0x64] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[2]));  /* 0086882b MOV dword ptr [ESP + 0x6c],EDX */
    c->r[2] = rd32((c->r[4] + 0x68u));  /* 0086882f MOV EDX,dword ptr [ESP + 0x68] */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[1]));  /* 00868833 MOV dword ptr [ESP + 0x70],ECX */
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 00868837 MOV ECX,dword ptr [ESP + 0x6c] */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[2]));  /* 0086883b MOV dword ptr [ESP + 0x74],EDX */
    c->r[2] = rd32((c->r[6] + 0x248u));  /* 0086883f MOV EDX,dword ptr [ESI + 0x248] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 00868845 MOV dword ptr [ESP + 0x14],EDX */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[1]));  /* 00868849 MOV dword ptr [ESP + 0x78],ECX */
    { const uint32_t left_ = rd32((c->r[4] + 0x78u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32((c->r[4] + 0x2d8u), (uint32_t)(c->r[3]));  /* 00868855 MOV dword ptr [ESP + 0x2d8],EBX */
    { const uint32_t left_ = rd32((c->r[4] + 0x74u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x70u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0086886c FSTP float ptr [ESP + 0x70] */
        wrf32((c->r[4] + 0x70u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x70u));  /* 00868870 MOV ECX,dword ptr [ESP + 0x70] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[1]));  /* 00868874 MOV dword ptr [ESP + 0x64],ECX */
    {   /* 00868878 FSTP float ptr [ESP + 0x74] */
        wrf32((c->r[4] + 0x74u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x74u));  /* 0086887c MOV EDX,dword ptr [ESP + 0x74] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[2]));  /* 00868880 MOV dword ptr [ESP + 0x68],EDX */
    c->r[2] = rd32((c->r[6] + 0x154u));  /* 00868884 MOV EDX,dword ptr [ESI + 0x154] */
    {   /* 0086888a FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x78u));  /* 0086888e MOV ECX,dword ptr [ESP + 0x78] */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[2]));  /* 00868892 MOV dword ptr [ESP + 0x70],EDX */
    c->r[2] = rd32((c->r[6] + 0x16cu));  /* 00868896 MOV EDX,dword ptr [ESI + 0x16c] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[1]));  /* 0086889c MOV dword ptr [ESP + 0x6c],ECX */
    c->r[1] = rd32((c->r[6] + 0x160u));  /* 008688a0 MOV ECX,dword ptr [ESI + 0x160] */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[1]));  /* 008688a6 MOV dword ptr [ESP + 0x74],ECX */
    c->r[1] = rd32((c->r[4] + 0x70u));  /* 008688aa MOV ECX,dword ptr [ESP + 0x70] */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[2]));  /* 008688ae MOV dword ptr [ESP + 0x78],EDX */
    c->r[2] = rd32((c->r[4] + 0x74u));  /* 008688b2 MOV EDX,dword ptr [ESP + 0x74] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 008688b6 MOV dword ptr [ESP + 0x1c],ECX */
    c->r[1] = rd32((c->r[4] + 0x78u));  /* 008688ba MOV ECX,dword ptr [ESP + 0x78] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 008688be MOV dword ptr [ESP + 0x20],EDX */
    c->r[2] = rd32((c->r[6] + 0x244u));  /* 008688c2 MOV EDX,dword ptr [ESI + 0x244] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 008688c8 MOV dword ptr [ESP + 0x24],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 008688cc FLD float ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 008688d0 MOV dword ptr [ESP + 0x14],EDX */
    {   /* 008688d4 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008688e8 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008688ec MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[1]));  /* 008688f0 MOV dword ptr [ESP + 0x70],ECX */
    {   /* 008688f4 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008688f8 MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[2]));  /* 008688fc MOV dword ptr [ESP + 0x74],EDX */
    c->r[2] = rd32((c->r[6] + 0x254u));  /* 00868900 MOV EDX,dword ptr [ESI + 0x254] */
    {   /* 00868906 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0086890a MOV ECX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[1]));  /* 0086890e MOV dword ptr [ESP + 0x78],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x78u)));  /* 00868912 FLD float ptr [ESP + 0x78] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 00868916 MOV dword ptr [ESP + 0x34],EDX */
    {   /* 0086891a FMUL float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32(c->r[0]);  /* 0086891e MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00868920 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00868923 MOV EAX,dword ptr [EAX + 0x8] */
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 00868926 FST float ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[1]));  /* 0086892a MOV dword ptr [ESP + 0x94],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x74u)));  /* 00868931 FLD float ptr [ESP + 0x74] */
    wr32((c->r[4] + 0x98u), (uint32_t)(c->r[2]));  /* 00868935 MOV dword ptr [ESP + 0x98],EDX */
    {   /* 0086893c FMUL float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x9cu), (uint32_t)(c->r[0]));  /* 00868940 MOV dword ptr [ESP + 0x9c],EAX */
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 00868947 FST float ptr [ESP + 0x10] */
    { const uint32_t left_ = rd32((c->r[4] + 0x70u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x90u), fto_float(c, ST(c, 0)));  /* 00868953 FST float ptr [ESP + 0x90] */
    {   /* 0086895a FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x6cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x88u), fto_float(c, ST(c, 0)));  /* 00868966 FST float ptr [ESP + 0x88] */
    { const uint32_t left_ = rd32((c->r[4] + 0x68u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x8cu), fto_float(c, ST(c, 0)));  /* 00868975 FST float ptr [ESP + 0x8c] */
    { const uint32_t left_ = rd32((c->r[4] + 0x64u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));  /* 00868984 FST float ptr [ESP + 0x60] */
    {   /* 00868988 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x84u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));  /* 00868997 FST float ptr [ESP + 0x58] */
    { const uint32_t left_ = rd32((c->r[4] + 0x80u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));  /* 008689a6 FST float ptr [ESP + 0x54] */
    { const uint32_t left_ = rd32((c->r[4] + 0x7cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));  /* 008689b2 FST float ptr [ESP + 0x14] */
    {   /* 008689b6 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 008689ba FLD float ptr [ESP + 0x50] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 008689be FADD ST2 */
    {   /* 008689c0 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 008689c4 FLD float ptr [ESP + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 008689c8 FADD ST1 */
    {   /* 008689ca FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 008689cc FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 008689d6 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 008689da FLD float ptr [ESP + 0x5c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 3)));  /* 008689de FADD ST3 */
    {   /* 008689e0 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 008689e4 FADD ST1 */
    {   /* 008689e6 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 008689ea FSTP ST0 */
    fdrop(c);  /* 008689ec FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 008689f6 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x5cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x38u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x3cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00868a12 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00868a16 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[1]));  /* 00868a1a MOV dword ptr [ESP + 0xa0],ECX */
    c->r[1] = rd32((c->r[4] + 0x90u));  /* 00868a21 MOV ECX,dword ptr [ESP + 0x90] */
    {   /* 00868a28 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00868a2c MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00868a30 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00868a34 MOV EAX,dword ptr [ESP + 0x24] */
    fpush_st(c, 1);  /* 00868a38 FLD ST1 */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[2]));  /* 00868a3a MOV dword ptr [ESP + 0xa4],EDX */
    c->r[2] = rd32((c->r[4] + 0x60u));  /* 00868a41 MOV EDX,dword ptr [ESP + 0x60] */
    fpush_st(c, 1);  /* 00868a45 FLD ST1 */
    {   /* 00868a47 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[0]));  /* 00868a4b MOV dword ptr [ESP + 0xa8],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x88u)));  /* 00868a52 FLD float ptr [ESP + 0x88] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 00868a59 MOV dword ptr [ESP + 0x1c],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x8cu)));  /* 00868a5d FLD float ptr [ESP + 0x8c] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 00868a64 MOV dword ptr [ESP + 0x28],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 00868a68 FLD float ptr [ESP + 0x58] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00868a6c MOV EAX,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 00868a70 FLD float ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 00868a74 MOV dword ptr [ESP + 0x3c],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 00868a78 FLD float ptr [ESP + 0x50] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 00868a7c FADD ST2 */
    {   /* 00868a7e FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 00868a82 FLD float ptr [ESP + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00868a86 FADD ST1 */
    {   /* 00868a88 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00868a8c FSTP ST0 */
    fdrop(c);  /* 00868a8e FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00868a98 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00868a9c FLD float ptr [ESP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 00868aa0 FADD ST2 */
    {   /* 00868aa2 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00868aa6 FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00868aaa FADD ST1 */
    {   /* 00868aac FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00868ab0 FSTP ST0 */
    fdrop(c);  /* 00868ab2 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00868abc FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00868ac0 FSUBR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00868ac4 FLD float ptr [ESP + 0x18] */
    {   /* 00868ac8 FSUB float ptr [ESP + 0x38] */
        double v_ = (double)rdf32((c->r[4] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 00868acc FLD float ptr [ESP + 0x3c] */
    {   /* 00868ad0 FSUB float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00868ad4 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00868ad8 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0xacu), (uint32_t)(c->r[1]));  /* 00868adc MOV dword ptr [ESP + 0xac],ECX */
    {   /* 00868ae3 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00868ae7 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x90u));  /* 00868aeb MOV ECX,dword ptr [ESP + 0x90] */
    {   /* 00868af2 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00868af6 MOV EAX,dword ptr [ESP + 0x24] */
    fpush_st(c, 1);  /* 00868afa FLD ST1 */
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[0]));  /* 00868afc MOV dword ptr [ESP + 0xb4],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00868b03 MOV EAX,dword ptr [ESP + 0x14] */
    fpush_st(c, 1);  /* 00868b07 FLD ST1 */
    {   /* 00868b09 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 00868b0d MOV dword ptr [ESP + 0x3c],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x88u)));  /* 00868b11 FLD float ptr [ESP + 0x88] */
    wr32((c->r[4] + 0xb0u), (uint32_t)(c->r[2]));  /* 00868b18 MOV dword ptr [ESP + 0xb0],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x8cu)));  /* 00868b1f FLD float ptr [ESP + 0x8c] */
    c->r[2] = rd32((c->r[4] + 0x60u));  /* 00868b26 MOV EDX,dword ptr [ESP + 0x60] */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 00868b2a FLD float ptr [ESP + 0x58] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 00868b2e MOV dword ptr [ESP + 0x28],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 00868b32 FLD float ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 00868b36 MOV dword ptr [ESP + 0x1c],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 00868b3a FLD float ptr [ESP + 0x50] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 00868b3e FADD ST2 */
    {   /* 00868b40 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 00868b44 FLD float ptr [ESP + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00868b48 FADD ST1 */
    {   /* 00868b4a FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00868b4e FSTP ST0 */
    fdrop(c);  /* 00868b50 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00868b5a FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00868b5e FLD float ptr [ESP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 2)));  /* 00868b62 FSUB ST2 */
    {   /* 00868b64 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00868b68 FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 00868b6c FSUB ST1 */
    {   /* 00868b6e FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00868b72 FSTP ST0 */
    fdrop(c);  /* 00868b74 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 00868b76 FLD float ptr [ESP + 0x3c] */
    {   /* 00868b7a FSUB float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00868b7e FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00868b82 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x38u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00868b96 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00868b9a FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00868b9e MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00868ba2 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00868ba6 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00868baa MOV EAX,dword ptr [ESP + 0x24] */
    fxch(c, 1);  /* 00868bae FXCH ST0,ST1 */
    wr32((c->r[4] + 0xc0u), (uint32_t)(c->r[0]));  /* 00868bb0 MOV dword ptr [ESP + 0xc0],EAX */
    {   /* 00868bb7 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00868bbb MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 00868bbf MOV dword ptr [ESP + 0x3c],EAX */
    {   /* 00868bc3 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 00868bc7 MOV EBX,dword ptr [EBP + 0xc] */
    fpush(c, (double)rdf32((c->r[4] + 0x88u)));  /* 00868bca FLD float ptr [ESP + 0x88] */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[2]));  /* 00868bd1 MOV dword ptr [ESP + 0xbc],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x8cu)));  /* 00868bd8 FLD float ptr [ESP + 0x8c] */
    c->r[2] = rd32((c->r[4] + 0x60u));  /* 00868bdf MOV EDX,dword ptr [ESP + 0x60] */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 00868be3 FLD float ptr [ESP + 0x58] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 00868be7 MOV dword ptr [ESP + 0x28],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 00868beb FLD float ptr [ESP + 0x54] */
    wr32((c->r[4] + 0xb8u), (uint32_t)(c->r[1]));  /* 00868bef MOV dword ptr [ESP + 0xb8],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 00868bf6 FLD float ptr [ESP + 0x50] */
    c->r[1] = rd32((c->r[4] + 0x90u));  /* 00868bfa MOV ECX,dword ptr [ESP + 0x90] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 00868c01 FADD ST2 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 00868c03 MOV dword ptr [ESP + 0x1c],ECX */
    {   /* 00868c07 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 00868c0b FLD float ptr [ESP + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00868c0f FADD ST1 */
    {   /* 00868c11 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00868c13 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00868c1d FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00868c21 FLD float ptr [ESP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 3)));  /* 00868c25 FSUB ST3 */
    {   /* 00868c27 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 00868c2b FSUB ST1 */
    {   /* 00868c2d FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00868c31 FSTP ST0 */
    fdrop(c);  /* 00868c33 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 00868c35 FLD float ptr [ESP + 0x3c] */
    {   /* 00868c39 FSUB float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00868c3d FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00868c41 FLD float ptr [ESP + 0x10] */
    {   /* 00868c45 FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 00868c49 FLD float ptr [ESP + 0x38] */
    {   /* 00868c4d FSUB float ptr [ESP + 0x5c] */
        double v_ = (double)rdf32((c->r[4] + 0x5cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 00868c51 FLD float ptr [ESP + 0x3c] */
    {   /* 00868c55 FSUB float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00868c59 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00868c5d MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0xc4u), (uint32_t)(c->r[1]));  /* 00868c61 MOV dword ptr [ESP + 0xc4],ECX */
    {   /* 00868c68 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00868c6c MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0xc8u), (uint32_t)(c->r[2]));  /* 00868c70 MOV dword ptr [ESP + 0xc8],EDX */
    {   /* 00868c77 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00868c7b MOV EAX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0xccu), (uint32_t)(c->r[0]));  /* 00868c7f MOV dword ptr [ESP + 0xcc],EAX */
    c->r[0] = (c->r[3] + 0x170u);  /* 00868c86 LEA EAX,dword ptr [EBX + 0x170] */
    c->r[1] = c->r[0];  /* 00868c8c MOV ECX,EAX */
    c->r[2] = rd32(c->r[1]);  /* 00868c8e MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[2]));  /* 00868c90 MOV dword ptr [ESP + 0x48],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 00868c94 MOV EDX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00868c97 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[2]));  /* 00868c9a MOV dword ptr [ESP + 0x4c],EDX */
    c->r[2] = rd32((c->r[3] + 0x14cu));  /* 00868c9e MOV EDX,dword ptr [EBX + 0x14c] */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[1]));  /* 00868ca4 MOV dword ptr [ESP + 0x50],ECX */
    c->r[1] = rd32((c->r[3] + 0x158u));  /* 00868ca8 MOV ECX,dword ptr [EBX + 0x158] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 00868cae MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[3] + 0x164u));  /* 00868cb2 MOV EDX,dword ptr [EBX + 0x164] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 00868cb8 MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00868cbc MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 00868cc0 MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00868cc4 MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[1]));  /* 00868cc8 MOV dword ptr [ESP + 0x7c],ECX */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00868ccc MOV ECX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[2]));  /* 00868cd0 MOV dword ptr [ESP + 0x80],EDX */
    c->r[2] = rd32((c->r[3] + 0x150u));  /* 00868cd7 MOV EDX,dword ptr [EBX + 0x150] */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[1]));  /* 00868cdd MOV dword ptr [ESP + 0x84],ECX */
    c->r[1] = rd32((c->r[3] + 0x15cu));  /* 00868ce4 MOV ECX,dword ptr [EBX + 0x15c] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 00868cea MOV dword ptr [ESP + 0x1c],EDX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 00868cee MOV dword ptr [ESP + 0x20],ECX */
    c->r[2] = rd32((c->r[3] + 0x168u));  /* 00868cf2 MOV EDX,dword ptr [EBX + 0x168] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00868cf8 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 00868cfc MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00868d00 MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 00868d04 MOV dword ptr [ESP + 0x28],ECX */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00868d08 MOV ECX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 00868d0c MOV dword ptr [ESP + 0x2c],EDX */
    c->r[2] = rd32((c->r[3] + 0x248u));  /* 00868d10 MOV EDX,dword ptr [EBX + 0x248] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 00868d16 MOV dword ptr [ESP + 0x14],EDX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 00868d1a MOV dword ptr [ESP + 0x30],ECX */
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00868d36 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00868d3a MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[1]));  /* 00868d3e MOV dword ptr [ESP + 0x64],ECX */
    {   /* 00868d42 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00868d46 MOV EDX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[2]));  /* 00868d4a MOV dword ptr [ESP + 0x68],EDX */
    c->r[2] = rd32((c->r[3] + 0x154u));  /* 00868d4e MOV EDX,dword ptr [EBX + 0x154] */
    {   /* 00868d54 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00868d58 MOV ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[1]));  /* 00868d5c MOV dword ptr [ESP + 0x6c],ECX */
    c->r[1] = rd32((c->r[3] + 0x160u));  /* 00868d60 MOV ECX,dword ptr [EBX + 0x160] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 00868d66 MOV dword ptr [ESP + 0x28],EDX */
    c->r[2] = rd32((c->r[3] + 0x16cu));  /* 00868d6a MOV EDX,dword ptr [EBX + 0x16c] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 00868d70 MOV dword ptr [ESP + 0x2c],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00868d74 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 00868d78 MOV dword ptr [ESP + 0x30],EDX */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00868d7c MOV EDX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 00868d80 MOV dword ptr [ESP + 0x1c],ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00868d84 MOV ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 00868d88 MOV dword ptr [ESP + 0x20],EDX */
    c->r[2] = rd32((c->r[3] + 0x244u));  /* 00868d8c MOV EDX,dword ptr [EBX + 0x244] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 00868d92 MOV dword ptr [ESP + 0x14],EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 00868d96 MOV dword ptr [ESP + 0x24],ECX */
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00868db2 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00868db6 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[1]));  /* 00868dba MOV dword ptr [ESP + 0x70],ECX */
    {   /* 00868dbe FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00868dc2 MOV EDX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[2]));  /* 00868dc6 MOV dword ptr [ESP + 0x74],EDX */
    c->r[2] = rd32((c->r[3] + 0x254u));  /* 00868dca MOV EDX,dword ptr [EBX + 0x254] */
    {   /* 00868dd0 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00868dd4 MOV ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 00868dd8 MOV dword ptr [ESP + 0x34],EDX */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[1]));  /* 00868ddc MOV dword ptr [ESP + 0x78],ECX */
    { const uint32_t left_ = rd32((c->r[4] + 0x78u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[1] = rd32(c->r[0]);  /* 00868de8 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00868dea MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00868ded MOV EAX,dword ptr [EAX + 0x8] */
    wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));  /* 00868df0 FST float ptr [ESP + 0x18] */
    wr32((c->r[4] + 0xd0u), (uint32_t)(c->r[1]));  /* 00868df4 MOV dword ptr [ESP + 0xd0],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x74u)));  /* 00868dfb FLD float ptr [ESP + 0x74] */
    wr32((c->r[4] + 0xd4u), (uint32_t)(c->r[2]));  /* 00868dff MOV dword ptr [ESP + 0xd4],EDX */
    {   /* 00868e06 FMUL float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0xd8u), (uint32_t)(c->r[0]));  /* 00868e0a MOV dword ptr [ESP + 0xd8],EAX */
    wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));  /* 00868e11 FST float ptr [ESP + 0x5c] */
    { const uint32_t left_ = rd32((c->r[4] + 0x70u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x90u), fto_float(c, ST(c, 0)));  /* 00868e1d FST float ptr [ESP + 0x90] */
    {   /* 00868e24 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x6cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x88u), fto_float(c, ST(c, 0)));  /* 00868e30 FST float ptr [ESP + 0x88] */
    { const uint32_t left_ = rd32((c->r[4] + 0x68u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x8cu), fto_float(c, ST(c, 0)));  /* 00868e3f FST float ptr [ESP + 0x8c] */
    { const uint32_t left_ = rd32((c->r[4] + 0x64u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));  /* 00868e4e FST float ptr [ESP + 0x60] */
    {   /* 00868e52 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x84u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));  /* 00868e61 FST float ptr [ESP + 0x58] */
    { const uint32_t left_ = rd32((c->r[4] + 0x80u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));  /* 00868e70 FST float ptr [ESP + 0x54] */
    { const uint32_t left_ = rd32((c->r[4] + 0x7cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));  /* 00868e7c FST float ptr [ESP + 0x14] */
    {   /* 00868e80 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 00868e84 FLD float ptr [ESP + 0x50] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 00868e88 FADD ST2 */
    {   /* 00868e8a FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 00868e8e FLD float ptr [ESP + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00868e92 FADD ST1 */
    {   /* 00868e94 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00868e96 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00868ea0 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00868ea4 FLD float ptr [ESP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 3)));  /* 00868ea8 FADD ST3 */
    {   /* 00868eaa FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00868eae FADD ST1 */
    {   /* 00868eb0 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00868eb4 FSTP ST0 */
    fdrop(c);  /* 00868eb6 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00868ec0 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x5cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00868edc FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00868ee0 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0xdcu), (uint32_t)(c->r[1]));  /* 00868ee4 MOV dword ptr [ESP + 0xdc],ECX */
    {   /* 00868eeb FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00868eef MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[4] + 0x90u));  /* 00868ef3 MOV ECX,dword ptr [ESP + 0x90] */
    {   /* 00868efa FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00868efe MOV EAX,dword ptr [ESP + 0x30] */
    fpush_st(c, 1);  /* 00868f02 FLD ST1 */
    wr32((c->r[4] + 0xe4u), (uint32_t)(c->r[0]));  /* 00868f04 MOV dword ptr [ESP + 0xe4],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00868f0b MOV EAX,dword ptr [ESP + 0x14] */
    fpush_st(c, 1);  /* 00868f0f FLD ST1 */
    {   /* 00868f11 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 00868f15 MOV dword ptr [ESP + 0x3c],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x88u)));  /* 00868f19 FLD float ptr [ESP + 0x88] */
    wr32((c->r[4] + 0xe0u), (uint32_t)(c->r[2]));  /* 00868f20 MOV dword ptr [ESP + 0xe0],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x8cu)));  /* 00868f27 FLD float ptr [ESP + 0x8c] */
    c->r[2] = rd32((c->r[4] + 0x60u));  /* 00868f2e MOV EDX,dword ptr [ESP + 0x60] */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 00868f32 FLD float ptr [ESP + 0x58] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 00868f36 MOV dword ptr [ESP + 0x28],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 00868f3a FLD float ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 00868f3e MOV dword ptr [ESP + 0x1c],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 00868f42 FLD float ptr [ESP + 0x50] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 00868f46 FADD ST2 */
    {   /* 00868f48 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 00868f4c FLD float ptr [ESP + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00868f50 FADD ST1 */
    {   /* 00868f52 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00868f56 FSTP ST0 */
    fdrop(c);  /* 00868f58 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00868f62 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00868f66 FLD float ptr [ESP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 00868f6a FADD ST2 */
    {   /* 00868f6c FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00868f70 FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00868f74 FADD ST1 */
    {   /* 00868f76 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00868f7a FSTP ST0 */
    fdrop(c);  /* 00868f7c FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00868f86 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00868f8a FSUBR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00868f8e FLD float ptr [ESP + 0x18] */
    {   /* 00868f92 FSUB float ptr [ESP + 0x38] */
        double v_ = (double)rdf32((c->r[4] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 00868f96 FLD float ptr [ESP + 0x3c] */
    {   /* 00868f9a FSUB float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00868f9e FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00868fa2 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0xe8u), (uint32_t)(c->r[1]));  /* 00868fa6 MOV dword ptr [ESP + 0xe8],ECX */
    {   /* 00868fad FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00868fb1 MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[4] + 0x90u));  /* 00868fb5 MOV ECX,dword ptr [ESP + 0x90] */
    {   /* 00868fbc FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00868fc0 MOV EAX,dword ptr [ESP + 0x30] */
    fpush_st(c, 1);  /* 00868fc4 FLD ST1 */
    wr32((c->r[4] + 0xf0u), (uint32_t)(c->r[0]));  /* 00868fc6 MOV dword ptr [ESP + 0xf0],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00868fcd MOV EAX,dword ptr [ESP + 0x14] */
    fpush_st(c, 1);  /* 00868fd1 FLD ST1 */
    {   /* 00868fd3 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 00868fd7 MOV dword ptr [ESP + 0x3c],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x88u)));  /* 00868fdb FLD float ptr [ESP + 0x88] */
    wr32((c->r[4] + 0xecu), (uint32_t)(c->r[2]));  /* 00868fe2 MOV dword ptr [ESP + 0xec],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x8cu)));  /* 00868fe9 FLD float ptr [ESP + 0x8c] */
    c->r[2] = rd32((c->r[4] + 0x60u));  /* 00868ff0 MOV EDX,dword ptr [ESP + 0x60] */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 00868ff4 FLD float ptr [ESP + 0x58] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 00868ff8 MOV dword ptr [ESP + 0x28],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 00868ffc FLD float ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 00869000 MOV dword ptr [ESP + 0x1c],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 00869004 FLD float ptr [ESP + 0x50] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 00869008 FADD ST2 */
    {   /* 0086900a FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 0086900e FLD float ptr [ESP + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00869012 FADD ST1 */
    {   /* 00869014 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00869018 FSTP ST0 */
    fdrop(c);  /* 0086901a FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00869024 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00869028 FLD float ptr [ESP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 2)));  /* 0086902c FSUB ST2 */
    {   /* 0086902e FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00869032 FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 00869036 FSUB ST1 */
    {   /* 00869038 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0086903c FSTP ST0 */
    fdrop(c);  /* 0086903e FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 00869040 FLD float ptr [ESP + 0x3c] */
    {   /* 00869044 FSUB float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00869048 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0086904c FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x38u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00869060 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00869064 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0xf4u), (uint32_t)(c->r[1]));  /* 00869068 MOV dword ptr [ESP + 0xf4],ECX */
    {   /* 0086906f FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00869073 MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[4] + 0x90u));  /* 00869077 MOV ECX,dword ptr [ESP + 0x90] */
    {   /* 0086907e FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00869082 MOV EAX,dword ptr [ESP + 0x30] */
    fxch(c, 1);  /* 00869086 FXCH ST0,ST1 */
    wr32((c->r[4] + 0xf8u), (uint32_t)(c->r[2]));  /* 00869088 MOV dword ptr [ESP + 0xf8],EDX */
    c->r[2] = rd32((c->r[4] + 0x60u));  /* 0086908f MOV EDX,dword ptr [ESP + 0x60] */
    {   /* 00869093 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0xfcu), (uint32_t)(c->r[0]));  /* 00869097 MOV dword ptr [ESP + 0xfc],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0086909e MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 008690a2 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x88u)));  /* 008690a6 FLD float ptr [ESP + 0x88] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 008690ad MOV dword ptr [ESP + 0x1c],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x8cu)));  /* 008690b1 FLD float ptr [ESP + 0x8c] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 008690b8 MOV dword ptr [ESP + 0x28],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 008690bc FLD float ptr [ESP + 0x58] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 008690c0 MOV dword ptr [ESP + 0x3c],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 008690c4 FLD float ptr [ESP + 0x54] */
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 008690c8 FLD float ptr [ESP + 0x50] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 008690cc FADD ST2 */
    {   /* 008690ce FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 008690d2 FLD float ptr [ESP + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 008690d6 FADD ST1 */
    {   /* 008690d8 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    {   /* 008690da PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 008690dc FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x40u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x4cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 008690e6 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 008690ea FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 3)));  /* 008690ee FSUB ST3 */
    {   /* 008690f0 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 008690f4 FSUB ST1 */
    {   /* 008690f6 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 008690fa FSTP ST0 */
    fdrop(c);  /* 008690fc FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 008690fe FLD float ptr [ESP + 0x40] */
    {   /* 00869102 FSUB float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00869106 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0086910a FLD float ptr [ESP + 0x14] */
    {   /* 0086910e FSUB float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 00869112 FLD float ptr [ESP + 0x3c] */
    {   /* 00869116 FSUB float ptr [ESP + 0x60] */
        double v_ = (double)rdf32((c->r[4] + 0x60u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 0086911a FLD float ptr [ESP + 0x40] */
    {   /* 0086911e FSUB float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00869122 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00869126 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[1]));  /* 0086912a MOV dword ptr [ESP + 0x104],ECX */
    {   /* 00869131 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00869135 MOV EDX,dword ptr [ESP + 0x30] */
    c->r[1] = (c->r[4] + 0x184u);  /* 00869139 LEA ECX,dword ptr [ESP + 0x184] */
    {   /* 00869140 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 00869144 MOV EAX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[2]));  /* 00869148 MOV dword ptr [ESP + 0x108],EDX */
    wr32((c->r[4] + 0x10cu), (uint32_t)(c->r[0]));  /* 0086914f MOV dword ptr [ESP + 0x10c],EAX */
    {   /* 00869156 CALL 0x708850 */
        c->r[4] -= 4; wr32(c->r[4], 0x86915bu);
        recomp_call(c, 0x708850u);
    }
    c->eip = 0x869156u; recomp_jump(c, 0x86915bu); return;
}
__attribute__((noinline)) void fn_0086915b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18cu), (uint32_t)(c->r[6]));  /* 0086915b MOV dword ptr [ESP + 0x18c],ESI */
    {   /* 00869162 ADD ESI,0x240 */
        uint32_t a_ = c->r[6], b_ = 0x240u;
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
    {   /* 00869168 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x184u);  /* 00869169 LEA ECX,dword ptr [ESP + 0x184] */
    wr32((c->r[4] + 0x308u), (uint32_t)(0x0u));  /* 00869170 MOV dword ptr [ESP + 0x308],0x0 */
    {   /* 0086917b CALL 0x708980 */
        c->r[4] -= 4; wr32(c->r[4], 0x869180u);
        recomp_call(c, 0x708980u);
    }
    c->eip = 0x86917bu; recomp_jump(c, 0x869180u); return;
}
__attribute__((noinline)) void fn_00869180(X86 *RECOMP_CTX c) {
    c->r[1] = 0x19u;  /* 00869180 MOV ECX,0x19 */
    c->r[6] = (c->r[4] + 0x1acu);  /* 00869185 LEA ESI,dword ptr [ESP + 0x1ac] */
    c->r[7] = (c->r[4] + 0x210u);  /* 0086918c LEA EDI,dword ptr [ESP + 0x210] */
    rep_movsd(c);  /* 00869193 MOVSD.REP */
    wr32((c->r[4] + 0x18cu), (uint32_t)(c->r[3]));  /* 00869195 MOV dword ptr [ESP + 0x18c],EBX */
    {   /* 0086919c ADD EBX,0x240 */
        uint32_t a_ = c->r[3], b_ = 0x240u;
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
    {   /* 008691a2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x184u);  /* 008691a3 LEA ECX,dword ptr [ESP + 0x184] */
    {   /* 008691aa CALL 0x708980 */
        c->r[4] -= 4; wr32(c->r[4], 0x8691afu);
        recomp_call(c, 0x708980u);
    }
    c->eip = 0x8691aau; recomp_jump(c, 0x8691afu); return;
}
__attribute__((noinline)) void fn_008691af(X86 *RECOMP_CTX c) {
    c->r[1] = 0x19u;  /* 008691af MOV ECX,0x19 */
    c->r[6] = (c->r[4] + 0x1acu);  /* 008691b4 LEA ESI,dword ptr [ESP + 0x1ac] */
    c->r[7] = (c->r[4] + 0x278u);  /* 008691bb LEA EDI,dword ptr [ESP + 0x278] */
    rep_movsd(c);  /* 008691c2 MOVSD.REP */
    c->r[6] = (c->r[4] + 0x118u);  /* 008691c4 LEA ESI,dword ptr [ESP + 0x118] */
    c->r[7] = 0x6u;  /* 008691cb MOV EDI,0x6 */
    c->eip = 0x8691cbu; recomp_jump(c, 0x8691d0u); return;
}
__attribute__((noinline)) void fn_008691d0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008691d0 MOV ECX,ESI */
    {   /* 008691d2 CALL 0x72a390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8691d7u);
        recomp_call(c, 0x72a390u);
    }
    c->eip = 0x8691d2u; recomp_jump(c, 0x8691d7u); return;
}
__attribute__((noinline)) void fn_008691d7(X86 *RECOMP_CTX c) {
    {   /* 008691d7 ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    {   /* 008691da DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8691dbu; recomp_jump(c, 0x8691d0u); return; }  /* 008691db JNE 0x8691d0 */
    c->eip = 0x8691dbu; recomp_jump(c, 0x8691ddu); return;
}
__attribute__((noinline)) void fn_008691dd(X86 *RECOMP_CTX c) {
    {   /* 008691dd XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x178u), (uint32_t)(0x3fu));  /* 008691df MOV dword ptr [ESP + 0x178],0x3f */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 008691ea MOV dword ptr [ESP + 0x14],EBX */
    c->r[7] = c->r[7];  /* 008691ee MOV EDI,EDI */
    c->eip = 0x8691eeu; recomp_jump(c, 0x8691f0u); return;
}
__attribute__((noinline)) void fn_008691f0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 008691f0 MOV EAX,EBX */
    {   /* 008691f2 SUB EAX,0x0 */
        uint32_t a_ = c->r[0], b_ = 0x0u;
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
    if (c->eflags_zf) { c->eip = 0x8691f5u; recomp_jump(c, 0x86920eu); return; }  /* 008691f5 JE 0x86920e */
    c->eip = 0x8691f5u; recomp_jump(c, 0x8691f7u); return;
}
__attribute__((noinline)) void fn_008691f7(X86 *RECOMP_CTX c) {
    {   /* 008691f7 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x8691f8u; recomp_jump(c, 0x86922eu); return; }  /* 008691f8 JNE 0x86922e */
    c->eip = 0x8691f8u; recomp_jump(c, 0x8691fau); return;
}
__attribute__((noinline)) void fn_008691fa(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xd0u);  /* 008691fa LEA ECX,dword ptr [ESP + 0xd0] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 00869201 MOV dword ptr [ESP + 0x14],ECX */
    c->r[6] = (c->r[4] + 0x210u);  /* 00869205 LEA ESI,dword ptr [ESP + 0x210] */
    c->eip = 0x86920cu; recomp_jump(c, 0x869220u); return;  /* 0086920c JMP 0x869220 */
}
__attribute__((noinline)) void fn_0086920e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x94u);  /* 0086920e LEA EDX,dword ptr [ESP + 0x94] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 00869215 MOV dword ptr [ESP + 0x14],EDX */
    c->r[6] = (c->r[4] + 0x278u);  /* 00869219 LEA ESI,dword ptr [ESP + 0x278] */
    c->eip = 0x869219u; recomp_jump(c, 0x869220u); return;
}
__attribute__((noinline)) void fn_00869220(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0x118u);  /* 00869220 LEA EDI,dword ptr [ESP + 0x118] */
    c->r[1] = 0x19u;  /* 00869227 MOV ECX,0x19 */
    rep_movsd(c);  /* 0086922c MOVSD.REP */
    c->eip = 0x86922cu; recomp_jump(c, 0x86922eu); return;
}
__attribute__((noinline)) void fn_0086922e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0086922e MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 00869232 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00869234 ADD ESI,0x4 */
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
    c->eip = 0x869237u; recomp_jump(c, 0x869240u); return;  /* 00869237 JMP 0x869240 */
}
__attribute__((noinline)) void fn_00869240(X86 *RECOMP_CTX c) {
    {   /* 00869240 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x11cu);  /* 00869242 LEA ECX,dword ptr [ESP + 0x11c] */
    c->r[4] = c->r[4];  /* 00869249 LEA ESP,dword ptr [ESP] */
    c->eip = 0x869249u; recomp_jump(c, 0x869250u); return;
}
__attribute__((noinline)) void fn_00869250(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[1] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[1] + 0xfffffffcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0xfffffffcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0086925c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32(c->r[6]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[1]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00869262 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 00869264 FSUB float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 00869267 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086926d FNSTSW AX */
    {   /* 0086926f TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x869272u; recomp_jump(c, 0x8692a8u); return; }  /* 00869272 JNP 0x8692a8 */
    c->eip = 0x869272u; recomp_jump(c, 0x869274u); return;
}
__attribute__((noinline)) void fn_00869274(X86 *RECOMP_CTX c) {
    {   /* 00869274 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086927a FNSTSW AX */
    {   /* 0086927c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86927fu; recomp_jump(c, 0x8692aau); return; }  /* 0086927f JNE 0x8692aa */
    c->eip = 0x86927fu; recomp_jump(c, 0x869281u); return;
}
__attribute__((noinline)) void fn_00869281(X86 *RECOMP_CTX c) {
    {   /* 00869281 INC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00869282 ADD ECX,0x10 */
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
    {   /* 00869285 CMP EDX,0x6 */
        uint32_t a_ = c->r[2], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x869288u; recomp_jump(c, 0x869250u); return; }  /* 00869288 JL 0x869250 */
    c->eip = 0x869288u; recomp_jump(c, 0x86928au); return;
}
__attribute__((noinline)) void fn_0086928a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x180u);  /* 0086928a LEA ECX,dword ptr [ESP + 0x180] */
    wr32((c->r[4] + 0x304u), (uint32_t)(0xffffffffu));  /* 00869291 MOV dword ptr [ESP + 0x304],0xffffffff */
    {   /* 0086929c CALL 0x7088b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8692a1u);
        recomp_call(c, 0x7088b0u);
    }
    c->eip = 0x86929cu; recomp_jump(c, 0x8692a1u); return;
}
__attribute__((noinline)) void fn_008692a1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 008692a1 MOV AL,0x1 */
    c->eip = 0x8692a3u; recomp_jump(c, 0x8695f6u); return;  /* 008692a3 JMP 0x8695f6 */
}
__attribute__((noinline)) void fn_008692a8(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008692a8 FSTP ST0 */
    c->eip = 0x8692a8u; recomp_jump(c, 0x8692aau); return;
}
__attribute__((noinline)) void fn_008692aa(X86 *RECOMP_CTX c) {
    {   /* 008692aa INC EDI */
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
    {   /* 008692ab ADD ESI,0xc */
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
    {   /* 008692ae CMP EDI,0x5 */
        uint32_t a_ = c->r[7], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8692b1u; recomp_jump(c, 0x869240u); return; }  /* 008692b1 JL 0x869240 */
    c->eip = 0x8692b1u; recomp_jump(c, 0x8692b3u); return;
}
__attribute__((noinline)) void fn_008692b3(X86 *RECOMP_CTX c) {
    {   /* 008692b3 INC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008692b4 CMP EBX,0x2 */
        uint32_t a_ = c->r[3], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8692b7u; recomp_jump(c, 0x8691f0u); return; }  /* 008692b7 JL 0x8691f0 */
    c->eip = 0x8692b7u; recomp_jump(c, 0x8692bdu); return;
}
__attribute__((noinline)) void fn_008692bd(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x58u), (uint32_t)(0x0u));  /* 008692bd MOV dword ptr [ESP + 0x58],0x0 */
    c->eip = 0x8692bdu; recomp_jump(c, 0x8692c5u); return;
}
__attribute__((noinline)) void fn_008692c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x58u));  /* 008692c5 MOV EAX,dword ptr [ESP + 0x58] */
    {   /* 008692c9 SUB EAX,0x0 */
        uint32_t a_ = c->r[0], b_ = 0x0u;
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
    if (c->eflags_zf) { c->eip = 0x8692ccu; recomp_jump(c, 0x8692f3u); return; }  /* 008692cc JE 0x8692f3 */
    c->eip = 0x8692ccu; recomp_jump(c, 0x8692ceu); return;
}
__attribute__((noinline)) void fn_008692ce(X86 *RECOMP_CTX c) {
    {   /* 008692ce DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x8692cfu; recomp_jump(c, 0x869313u); return; }  /* 008692cf JNE 0x869313 */
    c->eip = 0x8692cfu; recomp_jump(c, 0x8692d1u); return;
}
__attribute__((noinline)) void fn_008692d1(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[4] + 0xd0u);  /* 008692d1 LEA EBX,dword ptr [ESP + 0xd0] */
    c->r[1] = 0x19u;  /* 008692d8 MOV ECX,0x19 */
    c->r[6] = (c->r[4] + 0x210u);  /* 008692dd LEA ESI,dword ptr [ESP + 0x210] */
    c->r[7] = (c->r[4] + 0x118u);  /* 008692e4 LEA EDI,dword ptr [ESP + 0x118] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 008692eb MOV dword ptr [ESP + 0x14],EBX */
    rep_movsd(c);  /* 008692ef MOVSD.REP */
    c->eip = 0x8692f1u; recomp_jump(c, 0x869317u); return;  /* 008692f1 JMP 0x869317 */
}
__attribute__((noinline)) void fn_008692f3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x94u);  /* 008692f3 LEA EAX,dword ptr [ESP + 0x94] */
    c->r[1] = 0x19u;  /* 008692fa MOV ECX,0x19 */
    c->r[6] = (c->r[4] + 0x278u);  /* 008692ff LEA ESI,dword ptr [ESP + 0x278] */
    c->r[7] = (c->r[4] + 0x118u);  /* 00869306 LEA EDI,dword ptr [ESP + 0x118] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0086930d MOV dword ptr [ESP + 0x14],EAX */
    rep_movsd(c);  /* 00869311 MOVSD.REP */
    c->eip = 0x869311u; recomp_jump(c, 0x869313u); return;
}
__attribute__((noinline)) void fn_00869313(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00869313 MOV EBX,dword ptr [ESP + 0x14] */
    c->eip = 0x869313u; recomp_jump(c, 0x869317u); return;
}
__attribute__((noinline)) void fn_00869317(X86 *RECOMP_CTX c) {
    {   /* 00869317 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[2]));  /* 00869319 MOV dword ptr [ESP + 0x60],EDX */
    c->r[1] = c->r[1];  /* 0086931d LEA ECX,dword ptr [ECX] */
    c->eip = 0x86931du; recomp_jump(c, 0x869320u); return;
}
__attribute__((noinline)) void fn_00869320(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[4] + c->r[2] * 2u + 0x2e4u)));  /* 00869320 MOVZX EAX,byte ptr [ESP + EDX*0x2 + 0x2e4] */
    c->r[1] = (c->r[0] + c->r[0] * 2u);  /* 00869328 LEA ECX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[3] + c->r[1] * 4u);  /* 0086932b LEA EAX,dword ptr [EBX + ECX*0x4] */
    c->r[1] = rd32(c->r[0]);  /* 0086932e MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 00869330 MOV dword ptr [ESP + 0x48],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00869334 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00869337 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 0086933a MOV dword ptr [ESP + 0x50],EAX */
    c->r[0] = (uint32_t)(rd8((c->r[4] + c->r[2] * 2u + 0x2e5u)));  /* 0086933e MOVZX EAX,byte ptr [ESP + EDX*0x2 + 0x2e5] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[1]));  /* 00869346 MOV dword ptr [ESP + 0x4c],ECX */
    c->r[1] = (c->r[0] + c->r[0] * 2u);  /* 0086934a LEA ECX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[3] + c->r[1] * 4u);  /* 0086934d LEA EAX,dword ptr [EBX + ECX*0x4] */
    c->r[1] = rd32(c->r[0]);  /* 00869350 MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[1]));  /* 00869352 MOV dword ptr [ESP + 0x64],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00869356 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00869359 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[1]));  /* 0086935c MOV dword ptr [ESP + 0x68],ECX */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[0]));  /* 00869360 MOV dword ptr [ESP + 0x6c],EAX */
    {   /* 00869364 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = (c->r[4] + 0x120u);  /* 00869366 LEA ESI,dword ptr [ESP + 0x120] */
    c->r[1] = c->r[1];  /* 0086936d LEA ECX,dword ptr [ECX] */
    c->eip = 0x86936du; recomp_jump(c, 0x869370u); return;
}
__attribute__((noinline)) void fn_00869370(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x4cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0xfffffffcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x48u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0xfffffff8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0086937e FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x50u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00869386 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 00869388 FSUB float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0086938b FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00869391 FNSTSW AX */
    {   /* 00869393 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x869396u; recomp_jump(c, 0x8693a1u); return; }  /* 00869396 JP 0x8693a1 */
    c->eip = 0x869396u; recomp_jump(c, 0x869398u); return;
}
__attribute__((noinline)) void fn_00869398(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00869398 FSTP ST0 */
    c->r[1] = 0x2u;  /* 0086939a MOV ECX,0x2 */
    c->eip = 0x86939fu; recomp_jump(c, 0x8693b7u); return;  /* 0086939f JMP 0x8693b7 */
}
__attribute__((noinline)) void fn_008693a1(X86 *RECOMP_CTX c) {
    {   /* 008693a1 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008693a7 FNSTSW AX */
    {   /* 008693a9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8693acu; recomp_jump(c, 0x8693b5u); return; }  /* 008693ac JNE 0x8693b5 */
    c->eip = 0x8693acu; recomp_jump(c, 0x8693aeu); return;
}
__attribute__((noinline)) void fn_008693ae(X86 *RECOMP_CTX c) {
    c->r[1] = 0x1u;  /* 008693ae MOV ECX,0x1 */
    c->eip = 0x8693b3u; recomp_jump(c, 0x8693b7u); return;  /* 008693b3 JMP 0x8693b7 */
}
__attribute__((noinline)) void fn_008693b5(X86 *RECOMP_CTX c) {
    {   /* 008693b5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8693b5u; recomp_jump(c, 0x8693b7u); return;
}
__attribute__((noinline)) void fn_008693b7(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x68u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0xfffffffcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x64u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0xfffffff8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008693c5 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x6cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008693cd FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 008693cf FSUB float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 008693d2 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008693d8 FNSTSW AX */
    {   /* 008693da TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8693ddu; recomp_jump(c, 0x8693e8u); return; }  /* 008693dd JP 0x8693e8 */
    c->eip = 0x8693ddu; recomp_jump(c, 0x8693dfu); return;
}
__attribute__((noinline)) void fn_008693df(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008693df FSTP ST0 */
    c->r[0] = 0x2u;  /* 008693e1 MOV EAX,0x2 */
    c->eip = 0x8693e6u; recomp_jump(c, 0x8693feu); return;  /* 008693e6 JMP 0x8693fe */
}
__attribute__((noinline)) void fn_008693e8(X86 *RECOMP_CTX c) {
    {   /* 008693e8 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008693ee FNSTSW AX */
    {   /* 008693f0 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8693f3u; recomp_jump(c, 0x8693fcu); return; }  /* 008693f3 JNE 0x8693fc */
    c->eip = 0x8693f3u; recomp_jump(c, 0x8693f5u); return;
}
__attribute__((noinline)) void fn_008693f5(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 008693f5 MOV EAX,0x1 */
    c->eip = 0x8693fau; recomp_jump(c, 0x8693feu); return;  /* 008693fa JMP 0x8693fe */
}
__attribute__((noinline)) void fn_008693fc(X86 *RECOMP_CTX c) {
    {   /* 008693fc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8693fcu; recomp_jump(c, 0x8693feu); return;
}
__attribute__((noinline)) void fn_008693fe(X86 *RECOMP_CTX c) {
    {   /* 008693fe CMP ECX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x869400u; recomp_jump(c, 0x86959eu); return; }  /* 00869400 JE 0x86959e */
    c->eip = 0x869400u; recomp_jump(c, 0x869406u); return;
}
__attribute__((noinline)) void fn_00869406(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xfffffff8u));  /* 00869406 MOV ECX,dword ptr [ESI + -0x8] */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 00869409 FLD float ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[6] + 0xfffffffcu));  /* 0086940c MOV EAX,dword ptr [ESI + -0x4] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[1]));  /* 0086940f MOV dword ptr [ESP + 0x7c],ECX */
    c->r[1] = rd32(c->r[6]);  /* 00869413 MOV ECX,dword ptr [ESI] */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[1]));  /* 00869415 MOV dword ptr [ESP + 0x84],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x84u)));  /* 0086941c FLD float ptr [ESP + 0x84] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00869423 FMUL ST1 */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[0]));  /* 00869425 MOV dword ptr [ESP + 0x80],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x80u)));  /* 0086942c FLD float ptr [ESP + 0x80] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 00869433 FMUL ST2 */
    {   /* 00869435 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x7cu)));  /* 00869439 FLD float ptr [ESP + 0x7c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0086943d FMUL ST2 */
    {   /* 0086943f FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00869443 FSUB float ptr [ESP + 0x50] */
        double v_ = (double)rdf32((c->r[4] + 0x50u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00869447 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0086944b FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0086944d FLD float ptr [ESP + 0x10] */
    {   /* 00869451 FSUB float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00869455 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 00869459 FLD float ptr [ESP + 0x3c] */
    {   /* 0086945d FSUB float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00869461 FSTP float ptr [ESP + 0x70] */
        wrf32((c->r[4] + 0x70u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x6cu)));  /* 00869465 FLD float ptr [ESP + 0x6c] */
    {   /* 00869469 FSUB float ptr [ESP + 0x50] */
        double v_ = (double)rdf32((c->r[4] + 0x50u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 0086946d FST float ptr [ESP + 0x38] */
    fpush(c, (double)rdf32((c->r[4] + 0x68u)));  /* 00869471 FLD float ptr [ESP + 0x68] */
    {   /* 00869475 FSUB float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 00869479 FLD ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x64u)));  /* 0086947b FLD float ptr [ESP + 0x64] */
    {   /* 0086947f FSUB float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));  /* 00869483 FST float ptr [ESP + 0x5c] */
    { const uint32_t left_ = rd32((c->r[4] + 0x70u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x7cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x80u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0086949a FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x84u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008694a7 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 008694a9 FXCH ST0,ST1 */
    {   /* 008694ab FMUL float ptr [ESP + 0x7c] */
        double v_ = (double)rdf32((c->r[4] + 0x7cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x80u)));  /* 008694af FLD float ptr [ESP + 0x80] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 008694b6 FMUL ST3 */
    {   /* 008694b8 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x84u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x38u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008694c5 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 008694c7 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 008694c9 FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 008694cd FSTP ST0 */
    fxch(c, 1);  /* 008694cf FXCH ST0,ST1 */
    {   /* 008694d1 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 008694d5 FLD float ptr [ESP + 0x5c] */
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x54u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008694e1 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 008694e5 FXCH ST0,ST1 */
    {   /* 008694e7 FMUL float ptr [ESP + 0x54] */
        double v_ = (double)rdf32((c->r[4] + 0x54u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 008694eb FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 008694ef FMUL float ptr [ESP + 0x54] */
        double v_ = (double)rdf32((c->r[4] + 0x54u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 008694f3 FSTP float ptr [ESP + 0x10c] */
        wrf32((c->r[4] + 0x10cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x50u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x4cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00869515 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00869519 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0086951d MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 00869521 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00869525 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 00869529 MOV dword ptr [ESP + 0x20],ECX */
    {   /* 0086952d FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00869531 MOV EAX,dword ptr [ESP + 0x30] */
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 00869535 FLD float ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00869539 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 0086953d FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00869543 FNSTSW AX */
    {   /* 00869545 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x869548u; recomp_jump(c, 0x8695b0u); return; }  /* 00869548 JNE 0x8695b0 */
    c->eip = 0x869548u; recomp_jump(c, 0x86954au); return;
}
__attribute__((noinline)) void fn_0086954a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x54u)));  /* 0086954a FLD float ptr [ESP + 0x54] */
    {   /* 0086954e FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00869554 FNSTSW AX */
    {   /* 00869556 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x869559u; recomp_jump(c, 0x8695b0u); return; }  /* 00869559 JP 0x8695b0 */
    c->eip = 0x869559u; recomp_jump(c, 0x86955bu); return;
}
__attribute__((noinline)) void fn_0086955b(X86 *RECOMP_CTX c) {
    {   /* 0086955b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[4] + 0x120u);  /* 0086955d LEA EDX,dword ptr [ESP + 0x120] */
    c->eip = 0x86955du; recomp_jump(c, 0x869564u); return;
}
__attribute__((noinline)) void fn_00869564(X86 *RECOMP_CTX c) {
    {   /* 00869564 CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x869566u; recomp_jump(c, 0x869590u); return; }  /* 00869566 JE 0x869590 */
    c->eip = 0x869566u; recomp_jump(c, 0x869568u); return;
}
__attribute__((noinline)) void fn_00869568(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0xfffffffcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0xfffffff8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00869576 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[2]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0086957e FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 00869580 FSUB float ptr [EDX + 0x4] */
        double v_ = (double)rdf32((c->r[2] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00869583 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00869589 FNSTSW AX */
    {   /* 0086958b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x86958eu; recomp_jump(c, 0x8695acu); return; }  /* 0086958e JNP 0x8695ac */
    c->eip = 0x86958eu; recomp_jump(c, 0x869590u); return;
}
__attribute__((noinline)) void fn_00869590(X86 *RECOMP_CTX c) {
    {   /* 00869590 INC ECX */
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
    {   /* 00869591 ADD EDX,0x10 */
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
    {   /* 00869594 CMP ECX,0x6 */
        uint32_t a_ = c->r[1], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x869597u; recomp_jump(c, 0x869564u); return; }  /* 00869597 JL 0x869564 */
    c->eip = 0x869597u; recomp_jump(c, 0x869599u); return;
}
__attribute__((noinline)) void fn_00869599(X86 *RECOMP_CTX c) {
    c->eip = 0x869599u; recomp_jump(c, 0x86928au); return;  /* 00869599 JMP 0x86928a */
}
__attribute__((noinline)) void fn_0086959e(X86 *RECOMP_CTX c) {
    {   /* 0086959e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8695a0u; recomp_jump(c, 0x8695b0u); return; }  /* 008695a0 JNE 0x8695b0 */
    c->eip = 0x8695a0u; recomp_jump(c, 0x8695a2u); return;
}
__attribute__((noinline)) void fn_008695a2(X86 *RECOMP_CTX c) {
    {   /* 008695a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8695a4u; recomp_jump(c, 0x86928au); return; }  /* 008695a4 JE 0x86928a */
    c->eip = 0x8695a4u; recomp_jump(c, 0x8695aau); return;
}
__attribute__((noinline)) void fn_008695aa(X86 *RECOMP_CTX c) {
    c->eip = 0x8695aau; recomp_jump(c, 0x8695b0u); return;  /* 008695aa JMP 0x8695b0 */
}
__attribute__((noinline)) void fn_008695ac(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x60u));  /* 008695ac MOV EDX,dword ptr [ESP + 0x60] */
    c->eip = 0x8695acu; recomp_jump(c, 0x8695b0u); return;
}
__attribute__((noinline)) void fn_008695b0(X86 *RECOMP_CTX c) {
    {   /* 008695b0 INC EDI */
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
    {   /* 008695b1 ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    {   /* 008695b4 CMP EDI,0x6 */
        uint32_t a_ = c->r[7], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8695b7u; recomp_jump(c, 0x869370u); return; }  /* 008695b7 JL 0x869370 */
    c->eip = 0x8695b7u; recomp_jump(c, 0x8695bdu); return;
}
__attribute__((noinline)) void fn_008695bd(X86 *RECOMP_CTX c) {
    {   /* 008695bd INC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008695be CMP EDX,0x8 */
        uint32_t a_ = c->r[2], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[2]));  /* 008695c1 MOV dword ptr [ESP + 0x60],EDX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8695c5u; recomp_jump(c, 0x869320u); return; }  /* 008695c5 JL 0x869320 */
    c->eip = 0x8695c5u; recomp_jump(c, 0x8695cbu); return;
}
__attribute__((noinline)) void fn_008695cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x58u));  /* 008695cb MOV EAX,dword ptr [ESP + 0x58] */
    {   /* 008695cf INC EAX */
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
    {   /* 008695d0 CMP EAX,0x2 */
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
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[0]));  /* 008695d3 MOV dword ptr [ESP + 0x58],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8695d7u; recomp_jump(c, 0x8692c5u); return; }  /* 008695d7 JL 0x8692c5 */
    c->eip = 0x8695d7u; recomp_jump(c, 0x8695ddu); return;
}
__attribute__((noinline)) void fn_008695dd(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x180u);  /* 008695dd LEA ECX,dword ptr [ESP + 0x180] */
    wr32((c->r[4] + 0x304u), (uint32_t)(0xffffffffu));  /* 008695e4 MOV dword ptr [ESP + 0x304],0xffffffff */
    {   /* 008695ef CALL 0x7088b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8695f4u);
        recomp_call(c, 0x7088b0u);
    }
    c->eip = 0x8695efu; recomp_jump(c, 0x8695f4u); return;
}
__attribute__((noinline)) void fn_008695f4(X86 *RECOMP_CTX c) {
    {   /* 008695f4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8695f4u; recomp_jump(c, 0x8695f6u); return;
}
__attribute__((noinline)) void fn_008695f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2fcu));  /* 008695f6 MOV ECX,dword ptr [ESP + 0x2fc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008695fd MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x2f4u));  /* 00869604 MOV ECX,dword ptr [ESP + 0x2f4] */
    {   /* 0086960b CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x869610u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x86960bu; recomp_jump(c, 0x869610u); return;
}
__attribute__((noinline)) void fn_00869610(X86 *RECOMP_CTX c) {
    {   /* 00869610 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00869611 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00869612 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00869613 MOV ESP,EBP */
    {   /* 00869615 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00869616 RET 0x8 */
}
__attribute__((noinline)) void fn_00869620(X86 *RECOMP_CTX c) {
    {   /* 00869620 SUB ESP,0x1c */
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
    {   /* 00869623 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869624 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 00869625 MOV EBP,dword ptr [ESP + 0x28] */
    {   /* 00869629 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 0086962b MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x86962du; recomp_jump(c, 0x86975bu); return; }  /* 0086962d JE 0x86975b */
    c->eip = 0x86962du; recomp_jump(c, 0x869633u); return;
}
__attribute__((noinline)) void fn_00869633(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0xd8u)));  /* 00869633 FLD float ptr [EBX + 0xd8] */
    {   /* 00869639 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086963f FNSTSW AX */
    {   /* 00869641 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x869644u; recomp_jump(c, 0x86975bu); return; }  /* 00869644 JNE 0x86975b */
    c->eip = 0x869644u; recomp_jump(c, 0x86964au); return;
}
__attribute__((noinline)) void fn_0086964a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x114u));  /* 0086964a MOV EAX,dword ptr [EBX + 0x114] */
    {   /* 00869650 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00869652 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869653 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x869654u; recomp_jump(c, 0x869693u); return; }  /* 00869654 JNE 0x869693 */
    c->eip = 0x869654u; recomp_jump(c, 0x869656u); return;
}
__attribute__((noinline)) void fn_00869656(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f410u);  /* 00869656 MOV EAX,dword ptr [0xb4f410] */
    c->r[1] = rd32(0xb4f248u);  /* 0086965b MOV ECX,dword ptr [0xb4f248] */
    {   /* 00869661 PUSH 0x16 */
        uint32_t v_ = 0x16u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869663 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869664 CALL 0x86d150 */
        c->r[4] -= 4; wr32(c->r[4], 0x869669u);
        recomp_call(c, 0x86d150u);
    }
    c->eip = 0x869664u; recomp_jump(c, 0x869669u); return;
}
__attribute__((noinline)) void fn_00869669(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00869669 MOV ESI,EAX */
    c->r[1] = c->r[6];  /* 0086966b MOV ECX,ESI */
    {   /* 0086966d CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x869672u);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x86966du; recomp_jump(c, 0x869672u); return;
}
__attribute__((noinline)) void fn_00869672(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f248u);  /* 00869672 MOV ECX,dword ptr [0xb4f248] */
    c->r[7] = rd32(c->r[0]);  /* 00869678 MOV EDI,dword ptr [EAX] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0086967a MOV dword ptr [ESP + 0x30],EAX */
    {   /* 0086967e CALL 0x86c1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x869683u);
        recomp_call(c, 0x86c1b0u);
    }
    c->eip = 0x86967eu; recomp_jump(c, 0x869683u); return;
}
__attribute__((noinline)) void fn_00869683(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00869683 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00869687 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869688 CALL dword ptr [EDI + 0x6c] */
        uint32_t t_ = rd32((c->r[7] + 0x6cu));
        c->r[4] -= 4; wr32(c->r[4], 0x86968bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x869688u; recomp_jump(c, 0x86968bu); return;
}
__attribute__((noinline)) void fn_0086968b(X86 *RECOMP_CTX c) {
    {   /* 0086968b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0086968c MOV ECX,EBX */
    {   /* 0086968e CALL 0x4925a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x869693u);
        recomp_call(c, 0x4925a0u);
    }
    c->eip = 0x86968eu; recomp_jump(c, 0x869693u); return;
}
__attribute__((noinline)) void fn_00869693(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x114u));  /* 00869693 MOV ECX,dword ptr [EBX + 0x114] */
    {   /* 00869699 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0086969a MOV ECX,EBP */
    {   /* 0086969c CALL 0x864380 */
        c->r[4] -= 4; wr32(c->r[4], 0x8696a1u);
        recomp_call(c, 0x864380u);
    }
    c->eip = 0x86969cu; recomp_jump(c, 0x8696a1u); return;
}
__attribute__((noinline)) void fn_008696a1(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0x240u);  /* 008696a1 LEA ESI,dword ptr [EBP + 0x240] */
    c->r[1] = 0x7u;  /* 008696a7 MOV ECX,0x7 */
    c->r[7] = (c->r[4] + 0x10u);  /* 008696ac LEA EDI,dword ptr [ESP + 0x10] */
    c->r[2] = (c->r[4] + 0x30u);  /* 008696b0 LEA EDX,dword ptr [ESP + 0x30] */
    rep_movsd(c);  /* 008696b4 MOVSD.REP */
    {   /* 008696b6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008696b7 MOV ECX,EBX */
    {   /* 008696b9 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x8696beu);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x8696b9u; recomp_jump(c, 0x8696beu); return;
}
__attribute__((noinline)) void fn_008696be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 008696be MOV EAX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[0] + 0x29cu));  /* 008696c0 MOV ECX,dword ptr [EAX + 0x29c] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008696c6 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 008696ca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(0x9eb07cu);  /* 008696cc MOV EDI,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 008696d2 MOV dword ptr [ESP + 0x24],ECX */
    if (c->eflags_zf) { c->eip = 0x8696d6u; recomp_jump(c, 0x8696f0u); return; }  /* 008696d6 JE 0x8696f0 */
    c->eip = 0x8696d6u; recomp_jump(c, 0x8696d8u); return;
}
__attribute__((noinline)) void fn_008696d8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008696d8 MOV ESI,EAX */
    {   /* 008696da ADD EAX,0x4 */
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
    {   /* 008696dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008696de CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x8696e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8696deu; recomp_jump(c, 0x8696e0u); return;
}
__attribute__((noinline)) void fn_008696e0(X86 *RECOMP_CTX c) {
    {   /* 008696e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8696e2u; recomp_jump(c, 0x8696f0u); return; }  /* 008696e2 JNE 0x8696f0 */
    c->eip = 0x8696e2u; recomp_jump(c, 0x8696e4u); return;
}
__attribute__((noinline)) void fn_008696e4(X86 *RECOMP_CTX c) {
    {   /* 008696e4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8696e6u; recomp_jump(c, 0x8696f0u); return; }  /* 008696e6 JE 0x8696f0 */
    c->eip = 0x8696e6u; recomp_jump(c, 0x8696e8u); return;
}
__attribute__((noinline)) void fn_008696e8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008696e8 MOV EDX,dword ptr [ESI] */
    {   /* 008696ea PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008696ec MOV ECX,ESI */
    {   /* 008696ee CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8696f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8696eeu; recomp_jump(c, 0x8696f0u); return;
}
__attribute__((noinline)) void fn_008696f0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 008696f0 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 008696f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008696f5 MOV ECX,EBP */
    {   /* 008696f7 CALL 0x706b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x8696fcu);
        recomp_call(c, 0x706b30u);
    }
    c->eip = 0x8696f7u; recomp_jump(c, 0x8696fcu); return;
}
__attribute__((noinline)) void fn_008696fc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x30u);  /* 008696fc LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 00869700 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00869701 MOV ECX,EBX */
    {   /* 00869703 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x869708u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x869703u; recomp_jump(c, 0x869708u); return;
}
__attribute__((noinline)) void fn_00869708(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00869708 MOV EDX,dword ptr [EAX] */
    {   /* 0086970a ADD EDX,0x170 */
        uint32_t a_ = c->r[2], b_ = 0x170u;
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
    c->r[1] = rd32(c->r[2]);  /* 00869710 MOV ECX,dword ptr [EDX] */
    c->r[0] = (c->r[5] + 0x13cu);  /* 00869712 LEA EAX,dword ptr [EBP + 0x13c] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00869718 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0086971a MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0086971d MOV dword ptr [EAX + 0x4],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 00869720 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 00869723 MOV dword ptr [EAX + 0x8],EDX */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00869726 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0086972a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86972cu; recomp_jump(c, 0x869746u); return; }  /* 0086972c JE 0x869746 */
    c->eip = 0x86972cu; recomp_jump(c, 0x86972eu); return;
}
__attribute__((noinline)) void fn_0086972e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0086972e MOV ESI,EAX */
    {   /* 00869730 ADD EAX,0x4 */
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
    {   /* 00869733 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869734 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x869736u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x869734u; recomp_jump(c, 0x869736u); return;
}
__attribute__((noinline)) void fn_00869736(X86 *RECOMP_CTX c) {
    {   /* 00869736 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x869738u; recomp_jump(c, 0x869746u); return; }  /* 00869738 JNE 0x869746 */
    c->eip = 0x869738u; recomp_jump(c, 0x86973au); return;
}
__attribute__((noinline)) void fn_0086973a(X86 *RECOMP_CTX c) {
    {   /* 0086973a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86973cu; recomp_jump(c, 0x869746u); return; }  /* 0086973c JE 0x869746 */
    c->eip = 0x86973cu; recomp_jump(c, 0x86973eu); return;
}
__attribute__((noinline)) void fn_0086973e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0086973e MOV EAX,dword ptr [ESI] */
    {   /* 00869740 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00869742 MOV ECX,ESI */
    {   /* 00869744 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x869746u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x869744u; recomp_jump(c, 0x869746u); return;
}
__attribute__((noinline)) void fn_00869746(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00869746 MOV EDX,dword ptr [EBP] */
    {   /* 00869749 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0086974b MOV ECX,EBP */
    wr32((c->r[5] + 0x2a0u), (uint32_t)(c->r[3]));  /* 0086974d MOV dword ptr [EBP + 0x2a0],EBX */
    {   /* 00869753 CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x869759u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x869753u; recomp_jump(c, 0x869759u); return;
}
__attribute__((noinline)) void fn_00869759(X86 *RECOMP_CTX c) {
    {   /* 00869759 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0086975a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x86975au; recomp_jump(c, 0x86975bu); return;
}
__attribute__((noinline)) void fn_0086975b(X86 *RECOMP_CTX c) {
    {   /* 0086975b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0086975c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0086975d ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00869760 RET 0x8 */
}
__attribute__((noinline)) void fn_00869770(X86 *RECOMP_CTX c) {
    {   /* 00869770 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00869771 MOV EBP,ESP */
    {   /* 00869773 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00869776 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869778 PUSH 0x98ec0f */
        uint32_t v_ = 0x98ec0fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0086977d MOV EAX,dword ptr FS:[0x0] */
    {   /* 00869783 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00869784 MOV dword ptr FS:[0x0],ESP */
    {   /* 0086978b SUB ESP,0x1f8 */
        uint32_t a_ = c->r[4], b_ = 0x1f8u;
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
    {   /* 00869791 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00869792 MOV EBX,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0xf4u))) & 0xffu);  /* 00869794 MOV AL,byte ptr [EBX + 0xf4] */
    {   /* 0086979a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0086979c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086979d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[3]));  /* 0086979e MOV dword ptr [ESP + 0x54],EBX */
    if (c->eflags_zf) { c->eip = 0x8697a2u; recomp_jump(c, 0x8697c0u); return; }  /* 008697a2 JE 0x8697c0 */
    c->eip = 0x8697a2u; recomp_jump(c, 0x8697a4u); return;
}
__attribute__((noinline)) void fn_008697a4(X86 *RECOMP_CTX c) {
    {   /* 008697a4 CMP dword ptr [0xb4f240],0x3 */
        uint32_t ad_ = 0xb4f240u;
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8697abu; recomp_jump(c, 0x8697c0u); return; }  /* 008697ab JL 0x8697c0 */
    c->eip = 0x8697abu; recomp_jump(c, 0x8697adu); return;
}
__attribute__((noinline)) void fn_008697ad(X86 *RECOMP_CTX c) {
    {   /* 008697ad TEST byte ptr [0xb4f234],0x10 */
        uint32_t r_ = (rd8(0xb4f234u) & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x0u;  /* 008697b4 MOV EAX,0x0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 008697b9 SETG AL */
    {   /* 008697bc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8697beu; recomp_jump(c, 0x8697ceu); return; }  /* 008697be JNE 0x8697ce */
    c->eip = 0x8697beu; recomp_jump(c, 0x8697c0u); return;
}
__attribute__((noinline)) void fn_008697c0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x120u))) & 0xffu);  /* 008697c0 MOV AL,byte ptr [EBX + 0x120] */
    {   /* 008697c6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8697c8u; recomp_jump(c, 0x86a2d4u); return; }  /* 008697c8 JE 0x86a2d4 */
    c->eip = 0x8697c8u; recomp_jump(c, 0x8697ceu); return;
}
__attribute__((noinline)) void fn_008697ce(X86 *RECOMP_CTX c) {
    {   /* 008697ce CMP word ptr [EBX + 0x118],0xff */
        uint32_t ad_ = (c->r[3] + 0x118u);
        uint32_t a_ = rd16(ad_), b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8697d7u; recomp_jump(c, 0x86a2d4u); return; }  /* 008697d7 JE 0x86a2d4 */
    c->eip = 0x8697d7u; recomp_jump(c, 0x8697ddu); return;
}
__attribute__((noinline)) void fn_008697dd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0xd8u)));  /* 008697dd FLD float ptr [EBX + 0xd8] */
    {   /* 008697e3 FCOMP double ptr [0x9ebf28] */
        fcom(c, ST(c, 0), rdf64(0x9ebf28u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008697e9 FNSTSW AX */
    {   /* 008697eb TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x8697eeu; recomp_jump(c, 0x86a2d4u); return; }  /* 008697ee JNP 0x86a2d4 */
    c->eip = 0x8697eeu; recomp_jump(c, 0x8697f4u); return;
}
__attribute__((noinline)) void fn_008697f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x114u));  /* 008697f4 MOV EAX,dword ptr [EBX + 0x114] */
    {   /* 008697fa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8697fcu; recomp_jump(c, 0x869848u); return; }  /* 008697fc JNE 0x869848 */
    c->eip = 0x8697fcu; recomp_jump(c, 0x8697feu); return;
}
__attribute__((noinline)) void fn_008697fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f248u);  /* 008697fe MOV ECX,dword ptr [0xb4f248] */
    {   /* 00869804 CALL 0x86c6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x869809u);
        recomp_call(c, 0x86c6e0u);
    }
    c->eip = 0x869804u; recomp_jump(c, 0x869809u); return;
}
__attribute__((noinline)) void fn_00869809(X86 *RECOMP_CTX c) {
    {   /* 00869809 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[3];  /* 0086980b MOV ECX,EBX */
    if (!c->eflags_zf) { c->eip = 0x86980du; recomp_jump(c, 0x869842u); return; }  /* 0086980d JNE 0x869842 */
    c->eip = 0x86980du; recomp_jump(c, 0x86980fu); return;
}
__attribute__((noinline)) void fn_0086980f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0086980f LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00869813 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869814 CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x869819u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x869814u; recomp_jump(c, 0x869819u); return;
}
__attribute__((noinline)) void fn_00869819(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 00869819 MOV EAX,dword ptr [EAX] */
    {   /* 0086981b OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 00869822 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00869826 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x86982bu);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x869826u; recomp_jump(c, 0x86982bu); return;
}
__attribute__((noinline)) void fn_0086982b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x204u));  /* 0086982b MOV ECX,dword ptr [ESP + 0x204] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00869832 MOV dword ptr FS:[0x0],ECX */
    {   /* 00869839 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0086983a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0086983b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0086983c MOV ESP,EBP */
    {   /* 0086983e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0086983f RET 0x4 */
}
__attribute__((noinline)) void fn_00869842(X86 *RECOMP_CTX c) {
    {   /* 00869842 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869843 CALL 0x4925a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x869848u);
        recomp_call(c, 0x4925a0u);
    }
    c->eip = 0x869843u; recomp_jump(c, 0x869848u); return;
}
__attribute__((noinline)) void fn_00869848(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x100u));  /* 00869848 MOV EAX,dword ptr [EBX + 0x100] */
    c->r[6] = (c->r[0] + 0x14cu);  /* 0086984e LEA ESI,dword ptr [EAX + 0x14c] */
    c->r[0] = rd32((c->r[3] + 0x130u));  /* 00869854 MOV EAX,dword ptr [EBX + 0x130] */
    c->r[1] = 0xdu;  /* 0086985a MOV ECX,0xd */
    c->r[7] = (c->r[4] + 0xbcu);  /* 0086985f LEA EDI,dword ptr [ESP + 0xbc] */
    rep_movsd(c);  /* 00869866 MOVSD.REP */
    fpush(c, (double)rdf32((c->r[0] + 0x110u)));  /* 00869868 FLD float ptr [EAX + 0x110] */
    {   /* 0086986e FSUB float ptr [ESP + 0xe8] */
        double v_ = (double)rdf32((c->r[4] + 0xe8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x10cu)));  /* 00869875 FLD float ptr [EAX + 0x10c] */
    {   /* 0086987b FSUB float ptr [ESP + 0xe4] */
        double v_ = (double)rdf32((c->r[4] + 0xe4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x108u)));  /* 00869882 FLD float ptr [EAX + 0x108] */
    {   /* 00869888 FSUB float ptr [ESP + 0xe0] */
        double v_ = (double)rdf32((c->r[4] + 0xe0u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0086988f FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00869893 FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 00869897 LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 0086989b FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0086989f CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x8698a4u);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x86989fu; recomp_jump(c, 0x8698a4u); return;
}
__attribute__((noinline)) void fn_008698a4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x2cu);  /* 008698a4 LEA ECX,dword ptr [ESP + 0x2c] */
    fdrop(c);  /* 008698a8 FSTP ST0 */
    {   /* 008698aa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(0xacf800u));  /* 008698ab FLD float ptr [0xacf800] */
    c->r[2] = (c->r[4] + 0x24u);  /* 008698b1 LEA EDX,dword ptr [ESP + 0x24] */
    fset(c, 0, -(ST(c, 0)));  /* 008698b5 FCHS */
    {   /* 008698b7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(0xacf7fcu));  /* 008698b8 FLD float ptr [0xacf7fc] */
    c->r[1] = (c->r[4] + 0x64u);  /* 008698be LEA ECX,dword ptr [ESP + 0x64] */
    fset(c, 0, -(ST(c, 0)));  /* 008698c2 FCHS */
    fpush(c, (double)rdf32(0xacf7f8u));  /* 008698c4 FLD float ptr [0xacf7f8] */
    fset(c, 0, -(ST(c, 0)));  /* 008698ca FCHS */
    {   /* 008698cc FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 008698d0 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 008698d4 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 008698d8 CALL 0x4b5e20 */
        c->r[4] -= 4; wr32(c->r[4], 0x8698ddu);
        recomp_call(c, 0x4b5e20u);
    }
    c->eip = 0x8698d8u; recomp_jump(c, 0x8698ddu); return;
}
__attribute__((noinline)) void fn_008698dd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 008698dd FLD float ptr [ESP + 0x20] */
    {   /* 008698e1 FCOMP double ptr [0x9f95c0] */
        fcom(c, ST(c, 0), rdf64(0x9f95c0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008698e7 FNSTSW AX */
    {   /* 008698e9 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x8698ecu; recomp_jump(c, 0x869960u); return; }  /* 008698ec JP 0x869960 */
    c->eip = 0x8698ecu; recomp_jump(c, 0x8698eeu); return;
}
__attribute__((noinline)) void fn_008698ee(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 008698ee FLD float ptr [ESP + 0x20] */
    {   /* 008698f2 FCOMP double ptr [0xa58de0] */
        fcom(c, ST(c, 0), rdf64(0xa58de0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 008698f8 FNSTSW AX */
    {   /* 008698fa TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8698fdu; recomp_jump(c, 0x869960u); return; }  /* 008698fd JNE 0x869960 */
    c->eip = 0x8698fdu; recomp_jump(c, 0x8698ffu); return;
}
__attribute__((noinline)) void fn_008698ff(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 008698ff FLD float ptr [ESP + 0x24] */
    {   /* 00869903 FCOMP double ptr [0x9f95c0] */
        fcom(c, ST(c, 0), rdf64(0x9f95c0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00869909 FNSTSW AX */
    {   /* 0086990b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x86990eu; recomp_jump(c, 0x869960u); return; }  /* 0086990e JP 0x869960 */
    c->eip = 0x86990eu; recomp_jump(c, 0x869910u); return;
}
__attribute__((noinline)) void fn_00869910(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 00869910 FLD float ptr [ESP + 0x24] */
    {   /* 00869914 FCOMP double ptr [0xa58de0] */
        fcom(c, ST(c, 0), rdf64(0xa58de0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086991a FNSTSW AX */
    {   /* 0086991c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x86991fu; recomp_jump(c, 0x869960u); return; }  /* 0086991f JNE 0x869960 */
    c->eip = 0x86991fu; recomp_jump(c, 0x869921u); return;
}
__attribute__((noinline)) void fn_00869921(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 00869921 FLD float ptr [ESP + 0x28] */
    {   /* 00869925 FCOMP double ptr [0x9f95c0] */
        fcom(c, ST(c, 0), rdf64(0x9f95c0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086992b FNSTSW AX */
    {   /* 0086992d TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x869930u; recomp_jump(c, 0x869960u); return; }  /* 00869930 JP 0x869960 */
    c->eip = 0x869930u; recomp_jump(c, 0x869932u); return;
}
__attribute__((noinline)) void fn_00869932(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 00869932 FLD float ptr [ESP + 0x28] */
    {   /* 00869936 FCOMP double ptr [0xa58de0] */
        fcom(c, ST(c, 0), rdf64(0xa58de0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0086993c FNSTSW AX */
    {   /* 0086993e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x869941u; recomp_jump(c, 0x869960u); return; }  /* 00869941 JNE 0x869960 */
    c->eip = 0x869941u; recomp_jump(c, 0x869943u); return;
}
__attribute__((noinline)) void fn_00869943(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xacf7e0u);  /* 00869943 MOV EAX,dword ptr [0xacf7e0] */
    c->r[1] = rd32(0xacf7e4u);  /* 00869948 MOV ECX,dword ptr [0xacf7e4] */
    c->r[2] = rd32(0xacf7e8u);  /* 0086994e MOV EDX,dword ptr [0xacf7e8] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 00869954 MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 00869958 MOV dword ptr [ESP + 0x30],ECX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 0086995c MOV dword ptr [ESP + 0x34],EDX */
    c->eip = 0x86995cu; recomp_jump(c, 0x869960u); return;
}
__attribute__((noinline)) void fn_00869960(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 00869960 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 00869964 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x3cu);  /* 00869965 LEA ECX,dword ptr [ESP + 0x3c] */
    {   /* 00869969 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x64u);  /* 0086996a LEA ECX,dword ptr [ESP + 0x64] */
    {   /* 0086996e CALL 0x4b5e20 */
        c->r[4] -= 4; wr32(c->r[4], 0x869973u);
        recomp_call(c, 0x4b5e20u);
    }
    c->eip = 0x86996eu; recomp_jump(c, 0x869973u); return;
}
__attribute__((noinline)) void fn_00869973(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 00869973 FLD float ptr [ESP + 0x28] */
    c->r[2] = rd32(c->r[0]);  /* 00869977 MOV EDX,dword ptr [EAX] */
    fset(c, 0, -(ST(c, 0)));  /* 00869979 FCHS */
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0086997b FLD float ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 0086997f MOV dword ptr [ESP + 0x2c],EDX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00869983 MOV ECX,dword ptr [EAX + 0x4] */
    fset(c, 0, -(ST(c, 0)));  /* 00869986 FCHS */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 00869988 FLD float ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 0086998c MOV dword ptr [ESP + 0x30],ECX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 00869990 MOV EDX,dword ptr [EAX + 0x8] */
    fset(c, 0, -(ST(c, 0)));  /* 00869993 FCHS */
    {   /* 00869995 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 00869999 MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 0086999d MOV dword ptr [ESP + 0x34],EDX */
    {   /* 008699a1 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 008699a5 MOV ECX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 008699a9 MOV dword ptr [ESP + 0x24],ECX */
    {   /* 008699ad FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 008699b1 MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 008699b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x80u);  /* 008699b7 LEA ECX,dword ptr [ESP + 0x80] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 008699be MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 008699c2 MOV dword ptr [ESP + 0x2c],EDX */
    {   /* 008699c6 CALL 0x708780 */
        c->r[4] -= 4; wr32(c->r[4], 0x8699cbu);
        recomp_call(c, 0x708780u);
    }
    c->eip = 0x8699c6u; recomp_jump(c, 0x8699cbu); return;
}
__attribute__((noinline)) void fn_008699cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x130u));  /* 008699cb MOV EAX,dword ptr [EBX + 0x130] */
    c->r[1] = rd32((c->r[3] + 0x100u));  /* 008699d1 MOV ECX,dword ptr [EBX + 0x100] */
    wr8((c->r[4] + 0x94u), (uint8_t)(0x0u));  /* 008699d7 MOV byte ptr [ESP + 0x94],0x0 */
    fpush(c, (double)rdf32((c->r[0] + 0x114u)));  /* 008699df FLD float ptr [EAX + 0x114] */
    fpush(c, (double)rdf32((c->r[1] + 0x178u)));  /* 008699e5 FLD float ptr [ECX + 0x178] */
    {   /* 008699eb FSUB float ptr [EAX + 0x110] */
        double v_ = (double)rdf32((c->r[0] + 0x110u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0x174u)));  /* 008699f1 FLD float ptr [ECX + 0x174] */
    {   /* 008699f7 FSUB float ptr [EAX + 0x10c] */
        double v_ = (double)rdf32((c->r[0] + 0x10cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0x170u)));  /* 008699fd FLD float ptr [ECX + 0x170] */
    {   /* 00869a03 FSUB float ptr [EAX + 0x108] */
        double v_ = (double)rdf32((c->r[0] + 0x108u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[4] + 0x8cu), (uint32_t)(0x3f800000u));  /* 00869a09 MOV dword ptr [ESP + 0x8c],0x3f800000 */
    fpush_st(c, 0);  /* 00869a14 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00869a16 FMUL ST1 */
    fpush_st(c, 2);  /* 00869a18 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 00869a1a FMUL ST3 */
    {   /* 00869a1c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 00869a1e FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 00869a20 FMUL ST4 */
    {   /* 00869a22 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 00869a24 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00869a26 FSTP ST0 */
    fdrop(c);  /* 00869a28 FSTP ST0 */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00869a2a FSQRT */
    fxch(c, 1);  /* 00869a2c FXCH ST0,ST1 */
    fset(c, 0, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));  /* 00869a2e FDIV ST1 */
    {   /* 00869a30 FMUL float ptr [0xa58ddc] */
        double v_ = (double)rdf32(0xa58ddcu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00869a36 FSTP ST1 */
        fcopy(c, 1, 0);
        fdrop(c);
    }
    wrf32((c->r[3] + 0x124u), fto_float(c, ST(c, 0)));  /* 00869a38 FST float ptr [EBX + 0x124] */
    c->r[6] = rd32(0xb4f410u);  /* 00869a3e MOV ESI,dword ptr [0xb4f410] */
    {   /* 00869a44 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00869a4a FMUL float ptr [0xa58dd8] */
        double v_ = (double)rdf32(0xa58dd8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00869a50 FPTAN */
        double v_ = ST(c, 0);
        fset(c, 0, fx87_exact(c, tan(v_)));
        fpush(c, 1.0);
    }
    fdrop(c);  /* 00869a52 FSTP ST0 */
    fpush_st(c, 0);  /* 00869a54 FLD ST0 */
    fset(c, 0, -(ST(c, 0)));  /* 00869a56 FCHS */
    wrf32((c->r[4] + 0x7cu), fto_float(c, ST(c, 0)));  /* 00869a58 FST float ptr [ESP + 0x7c] */
    fpush_st(c, 1);  /* 00869a5c FLD ST1 */
    {   /* 00869a5e FSTP float ptr [ESP + 0x80] */
        wrf32((c->r[4] + 0x80u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00869a65 FSTP float ptr [ESP + 0x88] */
        wrf32((c->r[4] + 0x88u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00869a6c FSTP float ptr [ESP + 0x84] */
        wrf32((c->r[4] + 0x84u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[1] + 0x29cu));  /* 00869a73 MOV EAX,dword ptr [ECX + 0x29c] */
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[0]));  /* 00869a79 MOV dword ptr [ESP + 0x90],EAX */
    wr32((c->r[4] + 0xacu), (uint32_t)(0x0u));  /* 00869a80 MOV dword ptr [ESP + 0xac],0x0 */
    wr32((c->r[4] + 0xb0u), (uint32_t)(0x3f800000u));  /* 00869a8b MOV dword ptr [ESP + 0xb0],0x3f800000 */
    wr32((c->r[4] + 0xb8u), (uint32_t)(0x0u));  /* 00869a96 MOV dword ptr [ESP + 0xb8],0x0 */
    wr32((c->r[4] + 0xb4u), (uint32_t)(0x3f800000u));  /* 00869aa1 MOV dword ptr [ESP + 0xb4],0x3f800000 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0xf4u))) & 0xffu);  /* 00869aac MOV AL,byte ptr [EBX + 0xf4] */
    {   /* 00869ab2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[6]));  /* 00869ab4 MOV dword ptr [ESP + 0x68],ESI */
    if (c->eflags_zf) { c->eip = 0x869ab8u; recomp_jump(c, 0x869f58u); return; }  /* 00869ab8 JE 0x869f58 */
    c->eip = 0x869ab8u; recomp_jump(c, 0x869abeu); return;
}
__attribute__((noinline)) void fn_00869abe(X86 *RECOMP_CTX c) {
    {   /* 00869abe CALL 0x4053f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x869ac3u);
        recomp_call(c, 0x4053f0u);
    }
    c->eip = 0x869abeu; recomp_jump(c, 0x869ac3u); return;
}
__attribute__((noinline)) void fn_00869ac3(X86 *RECOMP_CTX c) {
    {   /* 00869ac3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x869ac5u; recomp_jump(c, 0x869f58u); return; }  /* 00869ac5 JE 0x869f58 */
    c->eip = 0x869ac5u; recomp_jump(c, 0x869acbu); return;
}
__attribute__((noinline)) void fn_00869acb(X86 *RECOMP_CTX c) {
    {   /* 00869acb CALL 0x84fc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x869ad0u);
        recomp_call(c, 0x84fc40u);
    }
    c->eip = 0x869acbu; recomp_jump(c, 0x869ad0u); return;
}
__attribute__((noinline)) void fn_00869ad0(X86 *RECOMP_CTX c) {
    {   /* 00869ad0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 00869ad1 LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 00869ad5 CALL 0x4924e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x869adau);
        recomp_call(c, 0x4924e0u);
    }
    c->eip = 0x869ad5u; recomp_jump(c, 0x869adau); return;
}
__attribute__((noinline)) void fn_00869ada(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00869ada MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00869add PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00869ade LEA ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x210u), (uint32_t)(0x0u));  /* 00869ae2 MOV dword ptr [ESP + 0x210],0x0 */
    {   /* 00869aed CALL 0x4924e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x869af2u);
        recomp_call(c, 0x4924e0u);
    }
    c->eip = 0x869aedu; recomp_jump(c, 0x869af2u); return;
}
__attribute__((noinline)) void fn_00869af2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 00869af2 MOV ECX,dword ptr [ESP + 0x58] */
    {   /* 00869af6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00869af7 MOV ECX,ESI */
    wr8((c->r[4] + 0x210u), (uint8_t)(0x1u));  /* 00869af9 MOV byte ptr [ESP + 0x210],0x1 */
    {   /* 00869b01 CALL 0x4050e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x869b06u);
        recomp_call(c, 0x4050e0u);
    }
    c->eip = 0x869b01u; recomp_jump(c, 0x869b06u); return;
}
__attribute__((noinline)) void fn_00869b06(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x14cu));  /* 00869b06 MOV EAX,dword ptr [EBX + 0x14c] */
    {   /* 00869b0c ADD EBX,0x14c */
        uint32_t a_ = c->r[3], b_ = 0x14cu;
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
    {   /* 00869b12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x869b14u; recomp_jump(c, 0x869b51u); return; }  /* 00869b14 JNE 0x869b51 */
    c->eip = 0x869b14u; recomp_jump(c, 0x869b16u); return;
}
__attribute__((noinline)) void fn_00869b16(X86 *RECOMP_CTX c) {
    {   /* 00869b16 PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869b1b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x869b20u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x869b1bu; recomp_jump(c, 0x869b20u); return;
}
__attribute__((noinline)) void fn_00869b20(X86 *RECOMP_CTX c) {
    {   /* 00869b20 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[0]));  /* 00869b23 MOV dword ptr [ESP + 0xa4],EAX */
    {   /* 00869b2a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20cu), (uint8_t)(0x2u));  /* 00869b2c MOV byte ptr [ESP + 0x20c],0x2 */
    if (c->eflags_zf) { c->eip = 0x869b34u; recomp_jump(c, 0x869b3fu); return; }  /* 00869b34 JE 0x869b3f */
    c->eip = 0x869b34u; recomp_jump(c, 0x869b36u); return;
}
__attribute__((noinline)) void fn_00869b36(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00869b36 MOV ECX,EAX */
    {   /* 00869b38 CALL 0x707ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x869b3du);
        recomp_call(c, 0x707ee0u);
    }
    c->eip = 0x869b38u; recomp_jump(c, 0x869b3du); return;
}
__attribute__((noinline)) void fn_00869b3d(X86 *RECOMP_CTX c) {
    c->eip = 0x869b3du; recomp_jump(c, 0x869b41u); return;  /* 00869b3d JMP 0x869b41 */
}
__attribute__((noinline)) void fn_00869b3f(X86 *RECOMP_CTX c) {
    {   /* 00869b3f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x869b3fu; recomp_jump(c, 0x869b41u); return;
}
__attribute__((noinline)) void fn_00869b41(X86 *RECOMP_CTX c) {
    {   /* 00869b41 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00869b42 MOV ECX,EBX */
    wr8((c->r[4] + 0x210u), (uint8_t)(0x1u));  /* 00869b44 MOV byte ptr [ESP + 0x210],0x1 */
    {   /* 00869b4c CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x869b51u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x869b4cu; recomp_jump(c, 0x869b51u); return;
}
__attribute__((noinline)) void fn_00869b51(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 00869b51 MOV EAX,dword ptr [EBX] */
    c->r[2] = rd32((c->r[4] + 0xe0u));  /* 00869b53 MOV EDX,dword ptr [ESP + 0xe0] */
    {   /* 00869b5a ADD EAX,0x13c */
        uint32_t a_ = c->r[0], b_ = 0x13cu;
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
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 00869b5f MOV dword ptr [EAX],EDX */
    c->r[1] = rd32((c->r[4] + 0xe4u));  /* 00869b61 MOV ECX,dword ptr [ESP + 0xe4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 00869b68 MOV dword ptr [EAX + 0x4],ECX */
    c->r[2] = rd32((c->r[4] + 0xe8u));  /* 00869b6b MOV EDX,dword ptr [ESP + 0xe8] */
    {   /* 00869b72 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 00869b74 MOV dword ptr [EAX + 0x8],EDX */
    c->r[1] = rd32(c->r[3]);  /* 00869b77 MOV ECX,dword ptr [EBX] */
    {   /* 00869b79 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869b7b CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x869b80u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x869b7bu; recomp_jump(c, 0x869b80u); return;
}
__attribute__((noinline)) void fn_00869b80(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x54u));  /* 00869b80 MOV ESI,dword ptr [ESP + 0x54] */
    c->r[1] = rd32((c->r[6] + 0x130u));  /* 00869b84 MOV ECX,dword ptr [ESI + 0x130] */
    c->r[0] = (c->r[1] + 0x108u);  /* 00869b8a LEA EAX,dword ptr [ECX + 0x108] */
    c->r[2] = rd32(c->r[0]);  /* 00869b90 MOV EDX,dword ptr [EAX] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 00869b92 MOV dword ptr [ESP + 0x14],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00869b96 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 00869b99 MOV dword ptr [ESP + 0x18],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00869b9d MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00869ba0 PUSH 0xa407b4 */
        uint32_t v_ = 0xa407b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00869ba5 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 00869ba9 CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x869baeu);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x869ba9u; recomp_jump(c, 0x869baeu); return;
}
__attribute__((noinline)) void fn_00869bae(X86 *RECOMP_CTX c) {
    {   /* 00869bae ADD EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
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
    c->r[1] = rd32(c->r[0]);  /* 00869bb1 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00869bb3 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00869bb6 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 00869bb9 MOV dword ptr [ESP + 0x3c],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 00869bbd FLD float ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 00869bc1 MOV dword ptr [ESP + 0x38],ECX */
    {   /* 00869bc5 FADD float ptr [ESP + 0x38] */
        double v_ = (double)rdf32((c->r[4] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 00869bc9 MOV dword ptr [ESP + 0x40],EAX */
    {   /* 00869bcd FCOMP float ptr [ESP + 0x40] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x40u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00869bd1 FNSTSW AX */
    {   /* 00869bd3 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x869bd6u; recomp_jump(c, 0x869c1cu); return; }  /* 00869bd6 JP 0x869c1c */
    c->eip = 0x869bd6u; recomp_jump(c, 0x869bd8u); return;
}
__attribute__((noinline)) void fn_00869bd8(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xacf800u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9edc00u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32(0xacf7fcu);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9edc00u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32(0xacf7f8u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9edc00u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00869bfc FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00869c00 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00869c04 FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00869c08 FADD ST1 */
    {   /* 00869c0a FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00869c0e FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 00869c10 FLD float ptr [ESP + 0x1c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00869c14 FADD ST1 */
    {   /* 00869c16 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00869c1a FSTP ST0 */
    c->eip = 0x869c1au; recomp_jump(c, 0x869c1cu); return;
}
__attribute__((noinline)) void fn_00869c1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 00869c1c MOV ECX,dword ptr [EBX] */
    c->r[2] = (c->r[4] + 0x2cu);  /* 00869c1e LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 00869c22 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 00869c23 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00869c27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869c28 CALL 0x706cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x869c2du);
        recomp_call(c, 0x706cc0u);
    }
    c->eip = 0x869c28u; recomp_jump(c, 0x869c2du); return;
}
__attribute__((noinline)) void fn_00869c2d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 00869c2d MOV ECX,dword ptr [EBX] */
    c->r[2] = (c->r[4] + 0x7cu);  /* 00869c2f LEA EDX,dword ptr [ESP + 0x7c] */
    {   /* 00869c33 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869c34 CALL 0x706b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x869c39u);
        recomp_call(c, 0x706b30u);
    }
    c->eip = 0x869c34u; recomp_jump(c, 0x869c39u); return;
}
__attribute__((noinline)) void fn_00869c39(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 00869c39 MOV ECX,dword ptr [EBX] */
    c->r[0] = (c->r[4] + 0xacu);  /* 00869c3b LEA EAX,dword ptr [ESP + 0xac] */
    {   /* 00869c42 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869c43 CALL 0x404470 */
        c->r[4] -= 4; wr32(c->r[4], 0x869c48u);
        recomp_call(c, 0x404470u);
    }
    c->eip = 0x869c43u; recomp_jump(c, 0x869c48u); return;
}
__attribute__((noinline)) void fn_00869c48(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 00869c48 MOV ECX,dword ptr [EBX] */
    {   /* 00869c4a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869c4c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00869c4e CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x869c53u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x869c4eu; recomp_jump(c, 0x869c53u); return;
}
bool unit_00866982(X86* c, uint32_t va) {
    switch (va) {
    case 0x866982: fn_00866982(c); return true;
    case 0x866991: fn_00866991(c); return true;
    case 0x8669e6: fn_008669e6(c); return true;
    case 0x866a4b: fn_00866a4b(c); return true;
    case 0x866ab0: fn_00866ab0(c); return true;
    case 0x866abc: fn_00866abc(c); return true;
    case 0x866ac4: fn_00866ac4(c); return true;
    case 0x866b6f: fn_00866b6f(c); return true;
    case 0x866b92: fn_00866b92(c); return true;
    case 0x866b9c: fn_00866b9c(c); return true;
    case 0x866ba2: fn_00866ba2(c); return true;
    case 0x866bb5: fn_00866bb5(c); return true;
    case 0x866bb8: fn_00866bb8(c); return true;
    case 0x866bc9: fn_00866bc9(c); return true;
    case 0x866bcf: fn_00866bcf(c); return true;
    case 0x866be4: fn_00866be4(c); return true;
    case 0x866be8: fn_00866be8(c); return true;
    case 0x866bf2: fn_00866bf2(c); return true;
    case 0x866bf6: fn_00866bf6(c); return true;
    case 0x866bfa: fn_00866bfa(c); return true;
    case 0x866c02: fn_00866c02(c); return true;
    case 0x866c0e: fn_00866c0e(c); return true;
    case 0x866c1a: fn_00866c1a(c); return true;
    case 0x866c2f: fn_00866c2f(c); return true;
    case 0x866c3d: fn_00866c3d(c); return true;
    case 0x866c4d: fn_00866c4d(c); return true;
    case 0x866c51: fn_00866c51(c); return true;
    case 0x866c5b: fn_00866c5b(c); return true;
    case 0x866c5f: fn_00866c5f(c); return true;
    case 0x866c63: fn_00866c63(c); return true;
    case 0x866c6b: fn_00866c6b(c); return true;
    case 0x866c71: fn_00866c71(c); return true;
    case 0x866c7b: fn_00866c7b(c); return true;
    case 0x866c84: fn_00866c84(c); return true;
    case 0x866c8e: fn_00866c8e(c); return true;
    case 0x866c92: fn_00866c92(c); return true;
    case 0x866c9b: fn_00866c9b(c); return true;
    case 0x866cad: fn_00866cad(c); return true;
    case 0x866cb1: fn_00866cb1(c); return true;
    case 0x866cb9: fn_00866cb9(c); return true;
    case 0x866cd0: fn_00866cd0(c); return true;
    case 0x866cdf: fn_00866cdf(c); return true;
    case 0x866cea: fn_00866cea(c); return true;
    case 0x866cf0: fn_00866cf0(c); return true;
    case 0x866cfd: fn_00866cfd(c); return true;
    case 0x866d09: fn_00866d09(c); return true;
    case 0x866d1c: fn_00866d1c(c); return true;
    case 0x866d28: fn_00866d28(c); return true;
    case 0x866d2c: fn_00866d2c(c); return true;
    case 0x866d30: fn_00866d30(c); return true;
    case 0x866d38: fn_00866d38(c); return true;
    case 0x866d3c: fn_00866d3c(c); return true;
    case 0x866d40: fn_00866d40(c); return true;
    case 0x866d4a: fn_00866d4a(c); return true;
    case 0x866d54: fn_00866d54(c); return true;
    case 0x866d57: fn_00866d57(c); return true;
    case 0x866d58: fn_00866d58(c); return true;
    case 0x866d60: fn_00866d60(c); return true;
    case 0x866d7a: fn_00866d7a(c); return true;
    case 0x866d80: fn_00866d80(c); return true;
    case 0x866d8b: fn_00866d8b(c); return true;
    case 0x866d98: fn_00866d98(c); return true;
    case 0x866d9f: fn_00866d9f(c); return true;
    case 0x866da3: fn_00866da3(c); return true;
    case 0x866daa: fn_00866daa(c); return true;
    case 0x866db1: fn_00866db1(c); return true;
    case 0x866db8: fn_00866db8(c); return true;
    case 0x866dbc: fn_00866dbc(c); return true;
    case 0x866dc9: fn_00866dc9(c); return true;
    case 0x866dd2: fn_00866dd2(c); return true;
    case 0x866dd3: fn_00866dd3(c); return true;
    case 0x866dd9: fn_00866dd9(c); return true;
    case 0x866de3: fn_00866de3(c); return true;
    case 0x866de9: fn_00866de9(c); return true;
    case 0x866deb: fn_00866deb(c); return true;
    case 0x866df3: fn_00866df3(c); return true;
    case 0x866e00: fn_00866e00(c); return true;
    case 0x866e0c: fn_00866e0c(c); return true;
    case 0x866e18: fn_00866e18(c); return true;
    case 0x866e23: fn_00866e23(c); return true;
    case 0x866e29: fn_00866e29(c); return true;
    case 0x866e36: fn_00866e36(c); return true;
    case 0x866e43: fn_00866e43(c); return true;
    case 0x866e48: fn_00866e48(c); return true;
    case 0x866e50: fn_00866e50(c); return true;
    case 0x866e5a: fn_00866e5a(c); return true;
    case 0x866e65: fn_00866e65(c); return true;
    case 0x866e70: fn_00866e70(c); return true;
    case 0x866e78: fn_00866e78(c); return true;
    case 0x866e7f: fn_00866e7f(c); return true;
    case 0x866e85: fn_00866e85(c); return true;
    case 0x866e88: fn_00866e88(c); return true;
    case 0x866e90: fn_00866e90(c); return true;
    case 0x866ea7: fn_00866ea7(c); return true;
    case 0x866eaf: fn_00866eaf(c); return true;
    case 0x866ec6: fn_00866ec6(c); return true;
    case 0x866ee1: fn_00866ee1(c); return true;
    case 0x866ef4: fn_00866ef4(c); return true;
    case 0x866efe: fn_00866efe(c); return true;
    case 0x866f0d: fn_00866f0d(c); return true;
    case 0x866f15: fn_00866f15(c); return true;
    case 0x866f31: fn_00866f31(c); return true;
    case 0x866f50: fn_00866f50(c); return true;
    case 0x866f80: fn_00866f80(c); return true;
    case 0x866fb0: fn_00866fb0(c); return true;
    case 0x866fe0: fn_00866fe0(c); return true;
    case 0x867040: fn_00867040(c); return true;
    case 0x867071: fn_00867071(c); return true;
    case 0x867076: fn_00867076(c); return true;
    case 0x867079: fn_00867079(c); return true;
    case 0x867084: fn_00867084(c); return true;
    case 0x86708e: fn_0086708e(c); return true;
    case 0x86709e: fn_0086709e(c); return true;
    case 0x8670af: fn_008670af(c); return true;
    case 0x8670b9: fn_008670b9(c); return true;
    case 0x8670c9: fn_008670c9(c); return true;
    case 0x8670d3: fn_008670d3(c); return true;
    case 0x8670d7: fn_008670d7(c); return true;
    case 0x8670df: fn_008670df(c); return true;
    case 0x867100: fn_00867100(c); return true;
    case 0x867130: fn_00867130(c); return true;
    case 0x867134: fn_00867134(c); return true;
    case 0x867137: fn_00867137(c); return true;
    case 0x867142: fn_00867142(c); return true;
    case 0x86714c: fn_0086714c(c); return true;
    case 0x86715c: fn_0086715c(c); return true;
    case 0x86716d: fn_0086716d(c); return true;
    case 0x867177: fn_00867177(c); return true;
    case 0x867188: fn_00867188(c); return true;
    case 0x867192: fn_00867192(c); return true;
    case 0x867196: fn_00867196(c); return true;
    case 0x86719e: fn_0086719e(c); return true;
    case 0x8671c0: fn_008671c0(c); return true;
    case 0x8671c8: fn_008671c8(c); return true;
    case 0x8671cf: fn_008671cf(c); return true;
    case 0x8671d5: fn_008671d5(c); return true;
    case 0x8671d8: fn_008671d8(c); return true;
    case 0x8671e0: fn_008671e0(c); return true;
    case 0x8671e8: fn_008671e8(c); return true;
    case 0x8671ef: fn_008671ef(c); return true;
    case 0x8671f5: fn_008671f5(c); return true;
    case 0x8671f8: fn_008671f8(c); return true;
    case 0x867200: fn_00867200(c); return true;
    case 0x867214: fn_00867214(c); return true;
    case 0x867222: fn_00867222(c); return true;
    case 0x867228: fn_00867228(c); return true;
    case 0x867230: fn_00867230(c); return true;
    case 0x867244: fn_00867244(c); return true;
    case 0x867252: fn_00867252(c); return true;
    case 0x86725b: fn_0086725b(c); return true;
    case 0x867267: fn_00867267(c); return true;
    case 0x867270: fn_00867270(c); return true;
    case 0x867273: fn_00867273(c); return true;
    case 0x867278: fn_00867278(c); return true;
    case 0x86727a: fn_0086727a(c); return true;
    case 0x867280: fn_00867280(c); return true;
    case 0x86729a: fn_0086729a(c); return true;
    case 0x8672a2: fn_008672a2(c); return true;
    case 0x8672af: fn_008672af(c); return true;
    case 0x8672b8: fn_008672b8(c); return true;
    case 0x8672bd: fn_008672bd(c); return true;
    case 0x8672c4: fn_008672c4(c); return true;
    case 0x8672c9: fn_008672c9(c); return true;
    case 0x8672d1: fn_008672d1(c); return true;
    case 0x8672e3: fn_008672e3(c); return true;
    case 0x8672f1: fn_008672f1(c); return true;
    case 0x8672fd: fn_008672fd(c); return true;
    case 0x867302: fn_00867302(c); return true;
    case 0x86730d: fn_0086730d(c); return true;
    case 0x867315: fn_00867315(c); return true;
    case 0x867317: fn_00867317(c); return true;
    case 0x86731e: fn_0086731e(c); return true;
    case 0x867323: fn_00867323(c); return true;
    case 0x867327: fn_00867327(c); return true;
    case 0x867339: fn_00867339(c); return true;
    case 0x86734a: fn_0086734a(c); return true;
    case 0x867359: fn_00867359(c); return true;
    case 0x86735e: fn_0086735e(c); return true;
    case 0x867369: fn_00867369(c); return true;
    case 0x867371: fn_00867371(c); return true;
    case 0x86737d: fn_0086737d(c); return true;
    case 0x867389: fn_00867389(c); return true;
    case 0x86738d: fn_0086738d(c); return true;
    case 0x8673a0: fn_008673a0(c); return true;
    case 0x8673ae: fn_008673ae(c); return true;
    case 0x8673b0: fn_008673b0(c); return true;
    case 0x8673c0: fn_008673c0(c); return true;
    case 0x8673c6: fn_008673c6(c); return true;
    case 0x8673cd: fn_008673cd(c); return true;
    case 0x8673d2: fn_008673d2(c); return true;
    case 0x8673d9: fn_008673d9(c); return true;
    case 0x8673de: fn_008673de(c); return true;
    case 0x8673e5: fn_008673e5(c); return true;
    case 0x8673e7: fn_008673e7(c); return true;
    case 0x8673ef: fn_008673ef(c); return true;
    case 0x8673f7: fn_008673f7(c); return true;
    case 0x8673fb: fn_008673fb(c); return true;
    case 0x8673fc: fn_008673fc(c); return true;
    case 0x86741b: fn_0086741b(c); return true;
    case 0x867430: fn_00867430(c); return true;
    case 0x86746e: fn_0086746e(c); return true;
    case 0x8674e2: fn_008674e2(c); return true;
    case 0x8674e8: fn_008674e8(c); return true;
    case 0x8674ec: fn_008674ec(c); return true;
    case 0x8674f7: fn_008674f7(c); return true;
    case 0x867506: fn_00867506(c); return true;
    case 0x867510: fn_00867510(c); return true;
    case 0x86751a: fn_0086751a(c); return true;
    case 0x867522: fn_00867522(c); return true;
    case 0x867537: fn_00867537(c); return true;
    case 0x86753e: fn_0086753e(c); return true;
    case 0x867547: fn_00867547(c); return true;
    case 0x867550: fn_00867550(c); return true;
    case 0x867557: fn_00867557(c); return true;
    case 0x867561: fn_00867561(c); return true;
    case 0x867565: fn_00867565(c); return true;
    case 0x86756f: fn_0086756f(c); return true;
    case 0x867570: fn_00867570(c); return true;
    case 0x867577: fn_00867577(c); return true;
    case 0x867581: fn_00867581(c); return true;
    case 0x867585: fn_00867585(c); return true;
    case 0x867589: fn_00867589(c); return true;
    case 0x867594: fn_00867594(c); return true;
    case 0x86759e: fn_0086759e(c); return true;
    case 0x8675a0: fn_008675a0(c); return true;
    case 0x8675a5: fn_008675a5(c); return true;
    case 0x8675ae: fn_008675ae(c); return true;
    case 0x8675cc: fn_008675cc(c); return true;
    case 0x8675d0: fn_008675d0(c); return true;
    case 0x8675d8: fn_008675d8(c); return true;
    case 0x8675e7: fn_008675e7(c); return true;
    case 0x867627: fn_00867627(c); return true;
    case 0x86762f: fn_0086762f(c); return true;
    case 0x867633: fn_00867633(c); return true;
    case 0x867637: fn_00867637(c); return true;
    case 0x86763f: fn_0086763f(c); return true;
    case 0x867643: fn_00867643(c); return true;
    case 0x867652: fn_00867652(c); return true;
    case 0x8676a4: fn_008676a4(c); return true;
    case 0x8676b3: fn_008676b3(c); return true;
    case 0x8676e7: fn_008676e7(c); return true;
    case 0x8676f1: fn_008676f1(c); return true;
    case 0x8676fd: fn_008676fd(c); return true;
    case 0x867736: fn_00867736(c); return true;
    case 0x867740: fn_00867740(c); return true;
    case 0x86774f: fn_0086774f(c); return true;
    case 0x86776e: fn_0086776e(c); return true;
    case 0x867773: fn_00867773(c); return true;
    case 0x867785: fn_00867785(c); return true;
    case 0x86778d: fn_0086778d(c); return true;
    case 0x867791: fn_00867791(c); return true;
    case 0x867795: fn_00867795(c); return true;
    case 0x86779d: fn_0086779d(c); return true;
    case 0x8677ad: fn_008677ad(c); return true;
    case 0x8677bc: fn_008677bc(c); return true;
    case 0x8677c4: fn_008677c4(c); return true;
    case 0x8677c8: fn_008677c8(c); return true;
    case 0x8677cc: fn_008677cc(c); return true;
    case 0x8677d4: fn_008677d4(c); return true;
    case 0x8677e4: fn_008677e4(c); return true;
    case 0x8677f2: fn_008677f2(c); return true;
    case 0x8677fa: fn_008677fa(c); return true;
    case 0x8677fe: fn_008677fe(c); return true;
    case 0x867802: fn_00867802(c); return true;
    case 0x86780a: fn_0086780a(c); return true;
    case 0x867820: fn_00867820(c); return true;
    case 0x867826: fn_00867826(c); return true;
    case 0x86782a: fn_0086782a(c); return true;
    case 0x86782e: fn_0086782e(c); return true;
    case 0x867836: fn_00867836(c); return true;
    case 0x86785c: fn_0086785c(c); return true;
    case 0x867867: fn_00867867(c); return true;
    case 0x86786e: fn_0086786e(c); return true;
    case 0x867870: fn_00867870(c); return true;
    case 0x867881: fn_00867881(c); return true;
    case 0x86788b: fn_0086788b(c); return true;
    case 0x86789e: fn_0086789e(c); return true;
    case 0x8678eb: fn_008678eb(c); return true;
    case 0x8678f2: fn_008678f2(c); return true;
    case 0x8678f4: fn_008678f4(c); return true;
    case 0x867905: fn_00867905(c); return true;
    case 0x86790f: fn_0086790f(c); return true;
    case 0x867918: fn_00867918(c); return true;
    case 0x86792e: fn_0086792e(c); return true;
    case 0x867942: fn_00867942(c); return true;
    case 0x86794a: fn_0086794a(c); return true;
    case 0x86794e: fn_0086794e(c); return true;
    case 0x867952: fn_00867952(c); return true;
    case 0x86795a: fn_0086795a(c); return true;
    case 0x867999: fn_00867999(c); return true;
    case 0x8679bb: fn_008679bb(c); return true;
    case 0x8679d5: fn_008679d5(c); return true;
    case 0x8679ec: fn_008679ec(c); return true;
    case 0x867a23: fn_00867a23(c); return true;
    case 0x867a31: fn_00867a31(c); return true;
    case 0x867a37: fn_00867a37(c); return true;
    case 0x867a3f: fn_00867a3f(c); return true;
    case 0x867a5f: fn_00867a5f(c); return true;
    case 0x867a6e: fn_00867a6e(c); return true;
    case 0x867aa9: fn_00867aa9(c); return true;
    case 0x867ab1: fn_00867ab1(c); return true;
    case 0x867ab5: fn_00867ab5(c); return true;
    case 0x867ab9: fn_00867ab9(c); return true;
    case 0x867ac2: fn_00867ac2(c); return true;
    case 0x867ace: fn_00867ace(c); return true;
    case 0x867b0a: fn_00867b0a(c); return true;
    case 0x867b12: fn_00867b12(c); return true;
    case 0x867b16: fn_00867b16(c); return true;
    case 0x867b1a: fn_00867b1a(c); return true;
    case 0x867b23: fn_00867b23(c); return true;
    case 0x867b4e: fn_00867b4e(c); return true;
    case 0x867b7a: fn_00867b7a(c); return true;
    case 0x867b90: fn_00867b90(c); return true;
    case 0x867c91: fn_00867c91(c); return true;
    case 0x867e6a: fn_00867e6a(c); return true;
    case 0x867e72: fn_00867e72(c); return true;
    case 0x867e76: fn_00867e76(c); return true;
    case 0x867e7a: fn_00867e7a(c); return true;
    case 0x867e82: fn_00867e82(c); return true;
    case 0x867e8d: fn_00867e8d(c); return true;
    case 0x867e92: fn_00867e92(c); return true;
    case 0x867e94: fn_00867e94(c); return true;
    case 0x867ea5: fn_00867ea5(c); return true;
    case 0x867eaf: fn_00867eaf(c); return true;
    case 0x867ebe: fn_00867ebe(c); return true;
    case 0x867ee9: fn_00867ee9(c); return true;
    case 0x867f15: fn_00867f15(c); return true;
    case 0x867f2b: fn_00867f2b(c); return true;
    case 0x867f3a: fn_00867f3a(c); return true;
    case 0x867f42: fn_00867f42(c); return true;
    case 0x867f6d: fn_00867f6d(c); return true;
    case 0x867f95: fn_00867f95(c); return true;
    case 0x867fad: fn_00867fad(c); return true;
    case 0x867fd3: fn_00867fd3(c); return true;
    case 0x867fdb: fn_00867fdb(c); return true;
    case 0x868065: fn_00868065(c); return true;
    case 0x868086: fn_00868086(c); return true;
    case 0x868099: fn_00868099(c); return true;
    case 0x8680a3: fn_008680a3(c); return true;
    case 0x8680b2: fn_008680b2(c); return true;
    case 0x8680ba: fn_008680ba(c); return true;
    case 0x868150: fn_00868150(c); return true;
    case 0x86815f: fn_0086815f(c); return true;
    case 0x868169: fn_00868169(c); return true;
    case 0x868170: fn_00868170(c); return true;
    case 0x868177: fn_00868177(c); return true;
    case 0x868181: fn_00868181(c); return true;
    case 0x8681b5: fn_008681b5(c); return true;
    case 0x8681c0: fn_008681c0(c); return true;
    case 0x8681d3: fn_008681d3(c); return true;
    case 0x8681dd: fn_008681dd(c); return true;
    case 0x8681e2: fn_008681e2(c); return true;
    case 0x8681e9: fn_008681e9(c); return true;
    case 0x8681ee: fn_008681ee(c); return true;
    case 0x8681fe: fn_008681fe(c); return true;
    case 0x868207: fn_00868207(c); return true;
    case 0x868215: fn_00868215(c); return true;
    case 0x868261: fn_00868261(c); return true;
    case 0x868266: fn_00868266(c); return true;
    case 0x868280: fn_00868280(c); return true;
    case 0x8682fa: fn_008682fa(c); return true;
    case 0x86833b: fn_0086833b(c); return true;
    case 0x86834a: fn_0086834a(c); return true;
    case 0x868354: fn_00868354(c); return true;
    case 0x868363: fn_00868363(c); return true;
    case 0x86836b: fn_0086836b(c); return true;
    case 0x86837b: fn_0086837b(c); return true;
    case 0x86838c: fn_0086838c(c); return true;
    case 0x868392: fn_00868392(c); return true;
    case 0x868396: fn_00868396(c); return true;
    case 0x8683a4: fn_008683a4(c); return true;
    case 0x8683b9: fn_008683b9(c); return true;
    case 0x8683c8: fn_008683c8(c); return true;
    case 0x8683de: fn_008683de(c); return true;
    case 0x868400: fn_00868400(c); return true;
    case 0x868415: fn_00868415(c); return true;
    case 0x868422: fn_00868422(c); return true;
    case 0x868476: fn_00868476(c); return true;
    case 0x8684b7: fn_008684b7(c); return true;
    case 0x8684c6: fn_008684c6(c); return true;
    case 0x8684d0: fn_008684d0(c); return true;
    case 0x8684df: fn_008684df(c); return true;
    case 0x8684e7: fn_008684e7(c); return true;
    case 0x8684f7: fn_008684f7(c); return true;
    case 0x868508: fn_00868508(c); return true;
    case 0x86850e: fn_0086850e(c); return true;
    case 0x868512: fn_00868512(c); return true;
    case 0x868520: fn_00868520(c); return true;
    case 0x868535: fn_00868535(c); return true;
    case 0x868544: fn_00868544(c); return true;
    case 0x86855a: fn_0086855a(c); return true;
    case 0x868570: fn_00868570(c); return true;
    case 0x868580: fn_00868580(c); return true;
    case 0x868592: fn_00868592(c); return true;
    case 0x868596: fn_00868596(c); return true;
    case 0x86859f: fn_0086859f(c); return true;
    case 0x8685b2: fn_008685b2(c); return true;
    case 0x8685bc: fn_008685bc(c); return true;
    case 0x8685c9: fn_008685c9(c); return true;
    case 0x8685d3: fn_008685d3(c); return true;
    case 0x8685dd: fn_008685dd(c); return true;
    case 0x8685e1: fn_008685e1(c); return true;
    case 0x8685e5: fn_008685e5(c); return true;
    case 0x8685ed: fn_008685ed(c); return true;
    case 0x8685f7: fn_008685f7(c); return true;
    case 0x868603: fn_00868603(c); return true;
    case 0x868610: fn_00868610(c); return true;
    case 0x868623: fn_00868623(c); return true;
    case 0x868627: fn_00868627(c); return true;
    case 0x868631: fn_00868631(c); return true;
    case 0x868635: fn_00868635(c); return true;
    case 0x868639: fn_00868639(c); return true;
    case 0x868641: fn_00868641(c); return true;
    case 0x86864b: fn_0086864b(c); return true;
    case 0x868655: fn_00868655(c); return true;
    case 0x868659: fn_00868659(c); return true;
    case 0x868660: fn_00868660(c); return true;
    case 0x868664: fn_00868664(c); return true;
    case 0x86866b: fn_0086866b(c); return true;
    case 0x868672: fn_00868672(c); return true;
    case 0x868674: fn_00868674(c); return true;
    case 0x86867e: fn_0086867e(c); return true;
    case 0x868688: fn_00868688(c); return true;
    case 0x8686aa: fn_008686aa(c); return true;
    case 0x8686ae: fn_008686ae(c); return true;
    case 0x8686b8: fn_008686b8(c); return true;
    case 0x8686c0: fn_008686c0(c); return true;
    case 0x868780: fn_00868780(c); return true;
    case 0x868787: fn_00868787(c); return true;
    case 0x86878d: fn_0086878d(c); return true;
    case 0x8687a5: fn_008687a5(c); return true;
    case 0x8687ac: fn_008687ac(c); return true;
    case 0x8687b2: fn_008687b2(c); return true;
    case 0x86915b: fn_0086915b(c); return true;
    case 0x869180: fn_00869180(c); return true;
    case 0x8691af: fn_008691af(c); return true;
    case 0x8691d0: fn_008691d0(c); return true;
    case 0x8691d7: fn_008691d7(c); return true;
    case 0x8691dd: fn_008691dd(c); return true;
    case 0x8691f0: fn_008691f0(c); return true;
    case 0x8691f7: fn_008691f7(c); return true;
    case 0x8691fa: fn_008691fa(c); return true;
    case 0x86920e: fn_0086920e(c); return true;
    case 0x869220: fn_00869220(c); return true;
    case 0x86922e: fn_0086922e(c); return true;
    case 0x869240: fn_00869240(c); return true;
    case 0x869250: fn_00869250(c); return true;
    case 0x869274: fn_00869274(c); return true;
    case 0x869281: fn_00869281(c); return true;
    case 0x86928a: fn_0086928a(c); return true;
    case 0x8692a1: fn_008692a1(c); return true;
    case 0x8692a8: fn_008692a8(c); return true;
    case 0x8692aa: fn_008692aa(c); return true;
    case 0x8692b3: fn_008692b3(c); return true;
    case 0x8692bd: fn_008692bd(c); return true;
    case 0x8692c5: fn_008692c5(c); return true;
    case 0x8692ce: fn_008692ce(c); return true;
    case 0x8692d1: fn_008692d1(c); return true;
    case 0x8692f3: fn_008692f3(c); return true;
    case 0x869313: fn_00869313(c); return true;
    case 0x869317: fn_00869317(c); return true;
    case 0x869320: fn_00869320(c); return true;
    case 0x869370: fn_00869370(c); return true;
    case 0x869398: fn_00869398(c); return true;
    case 0x8693a1: fn_008693a1(c); return true;
    case 0x8693ae: fn_008693ae(c); return true;
    case 0x8693b5: fn_008693b5(c); return true;
    case 0x8693b7: fn_008693b7(c); return true;
    case 0x8693df: fn_008693df(c); return true;
    case 0x8693e8: fn_008693e8(c); return true;
    case 0x8693f5: fn_008693f5(c); return true;
    case 0x8693fc: fn_008693fc(c); return true;
    case 0x8693fe: fn_008693fe(c); return true;
    case 0x869406: fn_00869406(c); return true;
    case 0x86954a: fn_0086954a(c); return true;
    case 0x86955b: fn_0086955b(c); return true;
    case 0x869564: fn_00869564(c); return true;
    case 0x869568: fn_00869568(c); return true;
    case 0x869590: fn_00869590(c); return true;
    case 0x869599: fn_00869599(c); return true;
    case 0x86959e: fn_0086959e(c); return true;
    case 0x8695a2: fn_008695a2(c); return true;
    case 0x8695aa: fn_008695aa(c); return true;
    case 0x8695ac: fn_008695ac(c); return true;
    case 0x8695b0: fn_008695b0(c); return true;
    case 0x8695bd: fn_008695bd(c); return true;
    case 0x8695cb: fn_008695cb(c); return true;
    case 0x8695dd: fn_008695dd(c); return true;
    case 0x8695f4: fn_008695f4(c); return true;
    case 0x8695f6: fn_008695f6(c); return true;
    case 0x869610: fn_00869610(c); return true;
    case 0x869620: fn_00869620(c); return true;
    case 0x869633: fn_00869633(c); return true;
    case 0x86964a: fn_0086964a(c); return true;
    case 0x869656: fn_00869656(c); return true;
    case 0x869669: fn_00869669(c); return true;
    case 0x869672: fn_00869672(c); return true;
    case 0x869683: fn_00869683(c); return true;
    case 0x86968b: fn_0086968b(c); return true;
    case 0x869693: fn_00869693(c); return true;
    case 0x8696a1: fn_008696a1(c); return true;
    case 0x8696be: fn_008696be(c); return true;
    case 0x8696d8: fn_008696d8(c); return true;
    case 0x8696e0: fn_008696e0(c); return true;
    case 0x8696e4: fn_008696e4(c); return true;
    case 0x8696e8: fn_008696e8(c); return true;
    case 0x8696f0: fn_008696f0(c); return true;
    case 0x8696fc: fn_008696fc(c); return true;
    case 0x869708: fn_00869708(c); return true;
    case 0x86972e: fn_0086972e(c); return true;
    case 0x869736: fn_00869736(c); return true;
    case 0x86973a: fn_0086973a(c); return true;
    case 0x86973e: fn_0086973e(c); return true;
    case 0x869746: fn_00869746(c); return true;
    case 0x869759: fn_00869759(c); return true;
    case 0x86975b: fn_0086975b(c); return true;
    case 0x869770: fn_00869770(c); return true;
    case 0x8697a4: fn_008697a4(c); return true;
    case 0x8697ad: fn_008697ad(c); return true;
    case 0x8697c0: fn_008697c0(c); return true;
    case 0x8697ce: fn_008697ce(c); return true;
    case 0x8697dd: fn_008697dd(c); return true;
    case 0x8697f4: fn_008697f4(c); return true;
    case 0x8697fe: fn_008697fe(c); return true;
    case 0x869809: fn_00869809(c); return true;
    case 0x86980f: fn_0086980f(c); return true;
    case 0x869819: fn_00869819(c); return true;
    case 0x86982b: fn_0086982b(c); return true;
    case 0x869842: fn_00869842(c); return true;
    case 0x869848: fn_00869848(c); return true;
    case 0x8698a4: fn_008698a4(c); return true;
    case 0x8698dd: fn_008698dd(c); return true;
    case 0x8698ee: fn_008698ee(c); return true;
    case 0x8698ff: fn_008698ff(c); return true;
    case 0x869910: fn_00869910(c); return true;
    case 0x869921: fn_00869921(c); return true;
    case 0x869932: fn_00869932(c); return true;
    case 0x869943: fn_00869943(c); return true;
    case 0x869960: fn_00869960(c); return true;
    case 0x869973: fn_00869973(c); return true;
    case 0x8699cb: fn_008699cb(c); return true;
    case 0x869abe: fn_00869abe(c); return true;
    case 0x869ac3: fn_00869ac3(c); return true;
    case 0x869acb: fn_00869acb(c); return true;
    case 0x869ad0: fn_00869ad0(c); return true;
    case 0x869ada: fn_00869ada(c); return true;
    case 0x869af2: fn_00869af2(c); return true;
    case 0x869b06: fn_00869b06(c); return true;
    case 0x869b16: fn_00869b16(c); return true;
    case 0x869b20: fn_00869b20(c); return true;
    case 0x869b36: fn_00869b36(c); return true;
    case 0x869b3d: fn_00869b3d(c); return true;
    case 0x869b3f: fn_00869b3f(c); return true;
    case 0x869b41: fn_00869b41(c); return true;
    case 0x869b51: fn_00869b51(c); return true;
    case 0x869b80: fn_00869b80(c); return true;
    case 0x869bae: fn_00869bae(c); return true;
    case 0x869bd8: fn_00869bd8(c); return true;
    case 0x869c1c: fn_00869c1c(c); return true;
    case 0x869c2d: fn_00869c2d(c); return true;
    case 0x869c39: fn_00869c39(c); return true;
    case 0x869c48: fn_00869c48(c); return true;
    default: return false;
    }
}
