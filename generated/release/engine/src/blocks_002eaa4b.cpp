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
__attribute__((noinline)) void fn_006eaa4b(X86 *RECOMP_CTX c) {
    {   /* 006eaa4b INC EDI */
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
    wrf32((c->r[4] + 0x50u), fto_float(c, ST(c, 0)));  /* 006eaa4c FST float ptr [ESP + 0x50] */
    {   /* 006eaa50 INC ECX */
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
    {   /* 006eaa51 ADD ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    {   /* 006eaa53 CMP ECX,EBP */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6eaa55u; recomp_jump(c, 0x6eaa3au); return; }  /* 006eaa55 JBE 0x6eaa3a */
    c->eip = 0x6eaa55u; recomp_jump(c, 0x6eaa57u); return;
}
__attribute__((noinline)) void fn_006eaa57(X86 *RECOMP_CTX c) {
    c->eip = 0x6eaa57u; recomp_jump(c, 0x6eaa6eu); return;  /* 006eaa57 JMP 0x6eaa6e */
}
__attribute__((noinline)) void fn_006eaa59(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 006eaa59 FLD float ptr [ESP + 0x50] */
    c->eip = 0x6eaa5du; recomp_jump(c, 0x6eaa2fu); return;  /* 006eaa5d JMP 0x6eaa2f */
}
__attribute__((noinline)) void fn_006eaa5f(X86 *RECOMP_CTX c) {
    {   /* 006eaa5f INC ECX */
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
    c->eip = 0x6eaa60u; recomp_jump(c, 0x6eaa6au); return;  /* 006eaa60 JMP 0x6eaa6a */
}
__attribute__((noinline)) void fn_006eaa62(X86 *RECOMP_CTX c) {
    {   /* 006eaa62 ADD ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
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
    c->eip = 0x6eaa65u; recomp_jump(c, 0x6eaa6au); return;  /* 006eaa65 JMP 0x6eaa6a */
}
__attribute__((noinline)) void fn_006eaa67(X86 *RECOMP_CTX c) {
    {   /* 006eaa67 ADD ECX,0x3 */
        uint32_t a_ = c->r[1], b_ = 0x3u;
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
    c->eip = 0x6eaa67u; recomp_jump(c, 0x6eaa6au); return;
}
__attribute__((noinline)) void fn_006eaa6a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x48u));  /* 006eaa6a MOV EBX,dword ptr [ESP + 0x48] */
    c->eip = 0x6eaa6au; recomp_jump(c, 0x6eaa6eu); return;
}
__attribute__((noinline)) void fn_006eaa6e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 006eaa6e FLD float ptr [ESP + 0x44] */
    c->r[0] = (c->r[4] + 0x2cu);  /* 006eaa72 LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 006eaa76 FSUB float ptr [ESP + 0x50] */
        double v_ = (double)rdf32((c->r[4] + 0x50u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006eaa7a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fxch(c, 1);  /* 006eaa7b FXCH ST0,ST1 */
    c->r[0] = c->r[2];  /* 006eaa7d MOV EAX,EDX */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[7]);  /* 006eaa7f IMUL EDX,EDI */
    {   /* 006eaa82 FSUB float ptr [ESP + 0x54] */
        double v_ = (double)rdf32((c->r[4] + 0x54u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 006eaa86 IMUL EAX,ECX */
    {   /* 006eaa89 ADD EAX,EBX */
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
    {   /* 006eaa8b FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 006eaa8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eaa8e ADD EDX,EBX */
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
    {   /* 006eaa90 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eaa91 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 006eaa92 MOV ECX,dword ptr [ESP + 0x5c] */
    {   /* 006eaa96 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eaa99 CALL dword ptr [ECX*0x4 + 0xb49f30] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0xb49f30u));
        c->r[4] -= 4; wr32(c->r[4], 0x6eaaa0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6eaa99u; recomp_jump(c, 0x6eaaa0u); return;
}
__attribute__((noinline)) void fn_006eaaa0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 006eaaa0 MOV EDX,dword ptr [ESP + 0x64] */
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 006eaaa4 MOV EAX,dword ptr [ESP + 0x50] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 006eaaa8 MOV dword ptr [EDX],EDI */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 006eaaaa MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 006eaaae ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 006eaab1 MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006eaab3 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 006eaab5 MOV EDX,dword ptr [ESP + 0x30] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006eaab9 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 006eaabc MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 006eaac0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006eaac1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006eaac2 MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 006eaac5 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 006eaac9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 006eaaca MOV dword ptr [ECX + 0xc],EDX */
    {   /* 006eaacd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006eaace ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eaad1 RET */
}
__attribute__((noinline)) void fn_006eac30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006eac30 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 006eac34 SUB ESP,0x18 */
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
    {   /* 006eac37 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eac38 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 006eac39 MOV EBP,dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[1] + 0xffffffffu);  /* 006eac3d LEA EAX,dword ptr [ECX + -0x1] */
    {   /* 006eac40 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006eac42 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eac43 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6eac44u; recomp_jump(c, 0x6eacb6u); return; }  /* 006eac44 JBE 0x6eacb6 */
    c->eip = 0x6eac44u; recomp_jump(c, 0x6eac46u); return;
}
__attribute__((noinline)) void fn_006eac46(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd8((c->r[4] + 0x34u)));  /* 006eac46 MOVZX EBX,byte ptr [ESP + 0x34] */
    c->r[6] = (c->r[3] + c->r[5] + 0x4u);  /* 006eac4b LEA ESI,dword ptr [EBX + EBP*0x1 + 0x4] */
    c->r[7] = (c->r[5] + 0xcu);  /* 006eac4f LEA EDI,dword ptr [EBP + 0xc] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006eac52 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x6eac52u; recomp_jump(c, 0x6eac56u); return;
}
__attribute__((noinline)) void fn_006eac56(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[6] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[7] + 0xfffffffcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[6] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[7] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006eac62 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[7] + 0xfffffff8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006eac69 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32(c->r[7]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006eac70 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eac72 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eac78 FNSTSW AX */
    {   /* 006eac7a TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6eac7du; recomp_jump(c, 0x6eaca7u); return; }  /* 006eac7d JP 0x6eaca7 */
    c->eip = 0x6eac7du; recomp_jump(c, 0x6eac7fu); return;
}
__attribute__((noinline)) void fn_006eac7f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 006eac7f LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 006eac83 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006eac84 MOV ECX,ESI */
    {   /* 006eac86 CALL 0x724510 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eac8bu);
        recomp_call(c, 0x724510u);
    }
    c->eip = 0x6eac86u; recomp_jump(c, 0x6eac8bu); return;
}
__attribute__((noinline)) void fn_006eac8b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006eac8b MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[6];  /* 006eac8d MOV ECX,ESI */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006eac8f MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006eac91 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006eac94 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 006eac97 MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006eac9a MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 006eac9d MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 006eaca0 MOV dword ptr [ECX + 0xc],EAX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 006eaca3 MOV ECX,dword ptr [ESP + 0x30] */
    c->eip = 0x6eaca3u; recomp_jump(c, 0x6eaca7u); return;
}
__attribute__((noinline)) void fn_006eaca7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006eaca7 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 006eacab ADD ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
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
    {   /* 006eacad ADD EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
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
    {   /* 006eacaf DEC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006eacb0 MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x6eacb4u; recomp_jump(c, 0x6eac56u); return; }  /* 006eacb4 JNE 0x6eac56 */
    c->eip = 0x6eacb4u; recomp_jump(c, 0x6eacb6u); return;
}
__attribute__((noinline)) void fn_006eacb6(X86 *RECOMP_CTX c) {
    {   /* 006eacb6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006eacb8 CMP ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6eacbbu; recomp_jump(c, 0x6eadd1u); return; }  /* 006eacbb JL 0x6eadd1 */
    c->eip = 0x6eacbbu; recomp_jump(c, 0x6eacc1u); return;
}
__attribute__((noinline)) void fn_006eacc1(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[4] + 0x34u)));  /* 006eacc1 MOVZX EAX,byte ptr [ESP + 0x34] */
    c->r[7] = (c->r[5] + c->r[0] * 2u);  /* 006eacc6 LEA EDI,dword ptr [EBP + EAX*0x2] */
    {   /* 006eacca ADD ECX,-0x4 */
        uint32_t a_ = c->r[1], b_ = 0xfffffffcu;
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
    c->r[7] = (c->r[0] + c->r[7] + 0x4u);  /* 006eaccd LEA EDI,dword ptr [EAX + EDI*0x1 + 0x4] */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 006eacd1 SHR ECX,0x2 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 006eacd4 MOV dword ptr [ESP + 0x10],EDI */
    {   /* 006eacd8 INC ECX */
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
    c->r[2] = c->r[0] * 4u;  /* 006eacd9 LEA EDX,dword ptr [EAX*0x4] */
    c->r[3] = (c->r[5] + c->r[0] * 2u + 0x4u);  /* 006eace0 LEA EBX,dword ptr [EBP + EAX*0x2 + 0x4] */
    c->r[7] = (c->r[0] + c->r[5] + 0x4u);  /* 006eace4 LEA EDI,dword ptr [EAX + EBP*0x1 + 0x4] */
    c->r[0] = c->r[1] * 4u;  /* 006eace8 LEA EAX,dword ptr [ECX*0x4] */
    c->r[6] = (c->r[5] + 0x4u);  /* 006eacef LEA ESI,dword ptr [EBP + 0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006eacf2 MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x6eacf2u; recomp_jump(c, 0x6eacf6u); return;
}
__attribute__((noinline)) void fn_006eacf6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[6]));  /* 006eacf6 FLD float ptr [ESI] */
    fcom(c, ST(c, 0), (double)rdf32(0x9f0cd8u));  /* 006eacf8 FCOM float ptr [0x9f0cd8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eacfe FNSTSW AX */
    {   /* 006ead00 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6ead03u; recomp_jump(c, 0x6ead0fu); return; }  /* 006ead03 JP 0x6ead0f */
    c->eip = 0x6ead03u; recomp_jump(c, 0x6ead05u); return;
}
__attribute__((noinline)) void fn_006ead05(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006ead05 FSTP ST0 */
    wr32(c->r[6], (uint32_t)(0xbf800000u));  /* 006ead07 MOV dword ptr [ESI],0xbf800000 */
    c->eip = 0x6ead0du; recomp_jump(c, 0x6ead22u); return;  /* 006ead0d JMP 0x6ead22 */
}
__attribute__((noinline)) void fn_006ead0f(X86 *RECOMP_CTX c) {
    {   /* 006ead0f FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ead15 FNSTSW AX */
    {   /* 006ead17 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ead1au; recomp_jump(c, 0x6ead22u); return; }  /* 006ead1a JNE 0x6ead22 */
    c->eip = 0x6ead1au; recomp_jump(c, 0x6ead1cu); return;
}
__attribute__((noinline)) void fn_006ead1c(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x3f800000u));  /* 006ead1c MOV dword ptr [ESI],0x3f800000 */
    c->eip = 0x6ead1cu; recomp_jump(c, 0x6ead22u); return;
}
__attribute__((noinline)) void fn_006ead22(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[7]));  /* 006ead22 FLD float ptr [EDI] */
    fcom(c, ST(c, 0), (double)rdf32(0x9f0cd8u));  /* 006ead24 FCOM float ptr [0x9f0cd8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ead2a FNSTSW AX */
    {   /* 006ead2c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6ead2fu; recomp_jump(c, 0x6ead3bu); return; }  /* 006ead2f JP 0x6ead3b */
    c->eip = 0x6ead2fu; recomp_jump(c, 0x6ead31u); return;
}
__attribute__((noinline)) void fn_006ead31(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006ead31 FSTP ST0 */
    wr32(c->r[7], (uint32_t)(0xbf800000u));  /* 006ead33 MOV dword ptr [EDI],0xbf800000 */
    c->eip = 0x6ead39u; recomp_jump(c, 0x6ead4eu); return;  /* 006ead39 JMP 0x6ead4e */
}
__attribute__((noinline)) void fn_006ead3b(X86 *RECOMP_CTX c) {
    {   /* 006ead3b FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ead41 FNSTSW AX */
    {   /* 006ead43 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ead46u; recomp_jump(c, 0x6ead4eu); return; }  /* 006ead46 JNE 0x6ead4e */
    c->eip = 0x6ead46u; recomp_jump(c, 0x6ead48u); return;
}
__attribute__((noinline)) void fn_006ead48(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x3f800000u));  /* 006ead48 MOV dword ptr [EDI],0x3f800000 */
    c->eip = 0x6ead48u; recomp_jump(c, 0x6ead4eu); return;
}
__attribute__((noinline)) void fn_006ead4e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[3]));  /* 006ead4e FLD float ptr [EBX] */
    fcom(c, ST(c, 0), (double)rdf32(0x9f0cd8u));  /* 006ead50 FCOM float ptr [0x9f0cd8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ead56 FNSTSW AX */
    {   /* 006ead58 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6ead5bu; recomp_jump(c, 0x6ead67u); return; }  /* 006ead5b JP 0x6ead67 */
    c->eip = 0x6ead5bu; recomp_jump(c, 0x6ead5du); return;
}
__attribute__((noinline)) void fn_006ead5d(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006ead5d FSTP ST0 */
    wr32(c->r[3], (uint32_t)(0xbf800000u));  /* 006ead5f MOV dword ptr [EBX],0xbf800000 */
    c->eip = 0x6ead65u; recomp_jump(c, 0x6ead7au); return;  /* 006ead65 JMP 0x6ead7a */
}
__attribute__((noinline)) void fn_006ead67(X86 *RECOMP_CTX c) {
    {   /* 006ead67 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ead6d FNSTSW AX */
    {   /* 006ead6f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ead72u; recomp_jump(c, 0x6ead7au); return; }  /* 006ead72 JNE 0x6ead7a */
    c->eip = 0x6ead72u; recomp_jump(c, 0x6ead74u); return;
}
__attribute__((noinline)) void fn_006ead74(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(0x3f800000u));  /* 006ead74 MOV dword ptr [EBX],0x3f800000 */
    c->eip = 0x6ead74u; recomp_jump(c, 0x6ead7au); return;
}
__attribute__((noinline)) void fn_006ead7a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006ead7a MOV EAX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32(c->r[0]));  /* 006ead7e FLD float ptr [EAX] */
    fcom(c, ST(c, 0), (double)rdf32(0x9f0cd8u));  /* 006ead80 FCOM float ptr [0x9f0cd8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ead86 FNSTSW AX */
    {   /* 006ead88 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6ead8bu; recomp_jump(c, 0x6ead9bu); return; }  /* 006ead8b JP 0x6ead9b */
    c->eip = 0x6ead8bu; recomp_jump(c, 0x6ead8du); return;
}
__attribute__((noinline)) void fn_006ead8d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006ead8d MOV EAX,dword ptr [ESP + 0x10] */
    fdrop(c);  /* 006ead91 FSTP ST0 */
    wr32(c->r[0], (uint32_t)(0xbf800000u));  /* 006ead93 MOV dword ptr [EAX],0xbf800000 */
    c->eip = 0x6ead99u; recomp_jump(c, 0x6eadb2u); return;  /* 006ead99 JMP 0x6eadb2 */
}
__attribute__((noinline)) void fn_006ead9b(X86 *RECOMP_CTX c) {
    {   /* 006ead9b FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eada1 FNSTSW AX */
    {   /* 006eada3 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6eada6u; recomp_jump(c, 0x6eadb2u); return; }  /* 006eada6 JNE 0x6eadb2 */
    c->eip = 0x6eada6u; recomp_jump(c, 0x6eada8u); return;
}
__attribute__((noinline)) void fn_006eada8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006eada8 MOV EAX,dword ptr [ESP + 0x10] */
    wr32(c->r[0], (uint32_t)(0x3f800000u));  /* 006eadac MOV dword ptr [EAX],0x3f800000 */
    c->eip = 0x6eadacu; recomp_jump(c, 0x6eadb2u); return;
}
__attribute__((noinline)) void fn_006eadb2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006eadb2 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 006eadb6 ADD EAX,EDX */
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
    {   /* 006eadb8 ADD ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    {   /* 006eadba ADD EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    {   /* 006eadbc ADD EBX,EDX */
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
    {   /* 006eadbe DEC ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006eadbf MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x6eadc3u; recomp_jump(c, 0x6eacf6u); return; }  /* 006eadc3 JNE 0x6eacf6 */
    c->eip = 0x6eadc3u; recomp_jump(c, 0x6eadc9u); return;
}
__attribute__((noinline)) void fn_006eadc9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 006eadc9 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006eadcd MOV EAX,dword ptr [ESP + 0x14] */
    c->eip = 0x6eadcdu; recomp_jump(c, 0x6eadd1u); return;
}
__attribute__((noinline)) void fn_006eadd1(X86 *RECOMP_CTX c) {
    {   /* 006eadd1 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x6eadd3u; recomp_jump(c, 0x6eae19u); return; }  /* 006eadd3 JAE 0x6eae19 */
    c->eip = 0x6eadd3u; recomp_jump(c, 0x6eadd5u); return;
}
__attribute__((noinline)) void fn_006eadd5(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x34u)));  /* 006eadd5 MOVZX EDX,byte ptr [ESP + 0x34] */
    c->r[6] = c->r[2];  /* 006eadda MOV ESI,EDX */
    c->r[6] = imul2_32_f(c, c->r[6], c->r[0]);  /* 006eaddc IMUL ESI,EAX */
    c->r[5] = (c->r[6] + c->r[5] + 0x4u);  /* 006eaddf LEA EBP,dword ptr [ESI + EBP*0x1 + 0x4] */
    {   /* 006eade3 SUB ECX,EAX */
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
    c->eip = 0x6eade3u; recomp_jump(c, 0x6eade5u); return;
}
__attribute__((noinline)) void fn_006eade5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[5]));  /* 006eade5 FLD float ptr [EBP] */
    fcom(c, ST(c, 0), (double)rdf32(0x9f0cd8u));  /* 006eade8 FCOM float ptr [0x9f0cd8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eadee FNSTSW AX */
    {   /* 006eadf0 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6eadf3u; recomp_jump(c, 0x6eae00u); return; }  /* 006eadf3 JP 0x6eae00 */
    c->eip = 0x6eadf3u; recomp_jump(c, 0x6eadf5u); return;
}
__attribute__((noinline)) void fn_006eadf5(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006eadf5 FSTP ST0 */
    wr32(c->r[5], (uint32_t)(0xbf800000u));  /* 006eadf7 MOV dword ptr [EBP],0xbf800000 */
    c->eip = 0x6eadfeu; recomp_jump(c, 0x6eae14u); return;  /* 006eadfe JMP 0x6eae14 */
}
__attribute__((noinline)) void fn_006eae00(X86 *RECOMP_CTX c) {
    {   /* 006eae00 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eae06 FNSTSW AX */
    {   /* 006eae08 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6eae0bu; recomp_jump(c, 0x6eae14u); return; }  /* 006eae0b JNE 0x6eae14 */
    c->eip = 0x6eae0bu; recomp_jump(c, 0x6eae0du); return;
}
__attribute__((noinline)) void fn_006eae0d(X86 *RECOMP_CTX c) {
    wr32(c->r[5], (uint32_t)(0x3f800000u));  /* 006eae0d MOV dword ptr [EBP],0x3f800000 */
    c->eip = 0x6eae0du; recomp_jump(c, 0x6eae14u); return;
}
__attribute__((noinline)) void fn_006eae14(X86 *RECOMP_CTX c) {
    {   /* 006eae14 ADD EBP,EDX */
        uint32_t a_ = c->r[5], b_ = c->r[2];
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
    {   /* 006eae16 DEC ECX */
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
    if (!c->eflags_zf) { c->eip = 0x6eae17u; recomp_jump(c, 0x6eade5u); return; }  /* 006eae17 JNE 0x6eade5 */
    c->eip = 0x6eae17u; recomp_jump(c, 0x6eae19u); return;
}
__attribute__((noinline)) void fn_006eae19(X86 *RECOMP_CTX c) {
    {   /* 006eae19 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006eae1a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006eae1b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006eae1c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006eae1d ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eae20 RET */
}
__attribute__((noinline)) void fn_006eae50(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae7480u)) & 0xffu);  /* 006eae50 MOV CL,byte ptr [0xae7480] */
    {   /* 006eae56 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006eae58 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6eae5au; recomp_jump(c, 0x6eae5du); return; }  /* 006eae5a JE 0x6eae5d */
    c->eip = 0x6eae5au; recomp_jump(c, 0x6eae5cu); return;
}
__attribute__((noinline)) void fn_006eae5c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eae5c RET */
}
__attribute__((noinline)) void fn_006eae5d(X86 *RECOMP_CTX c) {
    wr32(0xb4a050u, (uint32_t)(c->r[0]));  /* 006eae5d MOV dword ptr [0xb4a050],EAX */
    wr32(0xb4a170u, (uint32_t)(c->r[0]));  /* 006eae62 MOV dword ptr [0xb4a170],EAX */
    wr32(0xb4a588u, (uint32_t)(c->r[0]));  /* 006eae67 MOV dword ptr [0xb4a588],EAX */
    wr32(0xb4a0e0u, (uint32_t)(c->r[0]));  /* 006eae6c MOV dword ptr [0xb4a0e0],EAX */
    wr8(0xae7480u, (uint8_t)(0x1u));  /* 006eae71 MOV byte ptr [0xae7480],0x1 */
    wr32(0xb49fc0u, (uint32_t)(0x818730u));  /* 006eae78 MOV dword ptr [0xb49fc0],0x818730 */
    wr32(0xb4a4f8u, (uint32_t)(0x463110u));  /* 006eae82 MOV dword ptr [0xb4a4f8],0x463110 */
    wr32(0xb4a468u, (uint32_t)(0x463110u));  /* 006eae8c MOV dword ptr [0xb4a468],0x463110 */
    wr32(0xb4a290u, (uint32_t)(0x818730u));  /* 006eae96 MOV dword ptr [0xb4a290],0x818730 */
    wr32(0xb4a200u, (uint32_t)(0x463110u));  /* 006eaea0 MOV dword ptr [0xb4a200],0x463110 */
    wr8(0xb4a2fcu, (uint8_t)(0x14u));  /* 006eaeaa MOV byte ptr [0xb4a2fc],0x14 */
    wr32(0xb49f30u, (uint32_t)(0x6eabc0u));  /* 006eaeb1 MOV dword ptr [0xb49f30],0x6eabc0 */
    wr32(0xb4a3d8u, (uint32_t)(0x6eac00u));  /* 006eaebb MOV dword ptr [0xb4a3d8],0x6eac00 */
    wr32(0xb4a348u, (uint32_t)(0x6eac30u));  /* 006eaec5 MOV dword ptr [0xb4a348],0x6eac30 */
    c->r[0] = 0x1u;  /* 006eaecf MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eaed4 RET */
}
__attribute__((noinline)) void fn_006eaee0(X86 *RECOMP_CTX c) {
    {   /* 006eaee0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eaee1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eaee3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006eaee5 MOV ESI,ECX */
    {   /* 006eaee7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eaee9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 006eaeeb LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006eaeee CALL 0x724490 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eaef3u);
        recomp_call(c, 0x724490u);
    }
    c->eip = 0x6eaeeeu; recomp_jump(c, 0x6eaef3u); return;
}
__attribute__((noinline)) void fn_006eaef3(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006eaef3 MOV EAX,ESI */
    {   /* 006eaef5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eaef6 RET */
}
__attribute__((noinline)) void fn_006eaf80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006eaf80 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 006eaf84 SUB ESP,0x10 */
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
    c->r[1] = (c->r[0] + 0x4u);  /* 006eaf87 LEA ECX,dword ptr [EAX + 0x4] */
    {   /* 006eaf8a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eaf8b ADD EAX,0x14 */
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
    {   /* 006eaf8e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 006eaf8f MOV EAX,dword ptr [ESP + 0x20] */
    c->r[2] = (c->r[0] + 0x14u);  /* 006eaf93 LEA EDX,dword ptr [EAX + 0x14] */
    {   /* 006eaf96 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eaf97 ADD EAX,0x4 */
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
    {   /* 006eaf9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 006eaf9b MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 006eaf9f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 006eafa0 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006eafa4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eafa5 CALL 0x724780 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eafaau);
        recomp_call(c, 0x724780u);
    }
    c->eip = 0x6eafa5u; recomp_jump(c, 0x6eafaau); return;
}
__attribute__((noinline)) void fn_006eafaa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006eafaa MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 006eafac MOV EDX,dword ptr [ESP + 0x38] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 006eafb0 MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006eafb2 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006eafb5 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 006eafb8 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 006eafbb MOV dword ptr [EDX + 0x8],ECX */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 006eafbe MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[0]));  /* 006eafc1 MOV dword ptr [EDX + 0xc],EAX */
    {   /* 006eafc4 ADD ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eafc7 RET */
}
__attribute__((noinline)) void fn_006eafd0(X86 *RECOMP_CTX c) {
    {   /* 006eafd0 SUB ESP,0x14 */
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
    {   /* 006eafd3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006eafd4 MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 006eafd8 CMP EBX,0x2 */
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
    if (c->eflags_cf) { c->eip = 0x6eafdbu; recomp_jump(c, 0x6eb0afu); return; }  /* 006eafdb JB 0x6eb0af */
    c->eip = 0x6eafdbu; recomp_jump(c, 0x6eafe1u); return;
}
__attribute__((noinline)) void fn_006eafe1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 006eafe1 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 006eafe5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eafe6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eafe7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 006eafe8 MOV EDI,dword ptr [ESP + 0x28] */
    {   /* 006eafec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eafed PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eafee PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eafef CALL 0x6eac30 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eaff4u);
        recomp_call(c, 0x6eac30u);
    }
    c->eip = 0x6eafefu; recomp_jump(c, 0x6eaff4u); return;
}
__attribute__((noinline)) void fn_006eaff4(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x28u);  /* 006eaff4 LEA ESI,dword ptr [EDI + 0x28] */
    c->r[0] = (c->r[7] + 0x4u);  /* 006eaff7 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 006eaffa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eaffb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eaffc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 006eaffd LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 006eb001 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb002 CALL 0x724690 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eb007u);
        recomp_call(c, 0x724690u);
    }
    c->eip = 0x6eb002u; recomp_jump(c, 0x6eb007u); return;
}
__attribute__((noinline)) void fn_006eb007(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006eb007 MOV ECX,dword ptr [EAX] */
    c->r[2] = (c->r[7] + 0x14u);  /* 006eb009 LEA EDX,dword ptr [EDI + 0x14] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 006eb00c MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006eb00e MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006eb011 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 006eb014 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 006eb017 MOV dword ptr [EDX + 0x8],ECX */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 006eb01a MOV EAX,dword ptr [EAX + 0xc] */
    c->r[5] = (c->r[3] + 0xffffffffu);  /* 006eb01d LEA EBP,dword ptr [EBX + -0x1] */
    {   /* 006eb020 ADD ESP,0x1c */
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
    {   /* 006eb023 CMP EBP,0x1 */
        uint32_t a_ = c->r[5], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[0]));  /* 006eb026 MOV dword ptr [EDX + 0xc],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6eb029u; recomp_jump(c, 0x6eb072u); return; }  /* 006eb029 JBE 0x6eb072 */
    c->eip = 0x6eb029u; recomp_jump(c, 0x6eb02bu); return;
}
__attribute__((noinline)) void fn_006eb02b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffffu);  /* 006eb02b LEA ECX,dword ptr [EBP + -0x1] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 006eb02e MOV dword ptr [ESP + 0x10],ECX */
    c->eip = 0x6eb02eu; recomp_jump(c, 0x6eb032u); return;
}
__attribute__((noinline)) void fn_006eb032(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[6] + 0x24u);  /* 006eb032 LEA EBX,dword ptr [ESI + 0x24] */
    {   /* 006eb035 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb036 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0xffffffdcu);  /* 006eb037 LEA EDX,dword ptr [ESI + -0x24] */
    {   /* 006eb03a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 006eb03b LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 006eb03f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb040 CALL 0x724690 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eb045u);
        recomp_call(c, 0x724690u);
    }
    c->eip = 0x6eb040u; recomp_jump(c, 0x6eb045u); return;
}
__attribute__((noinline)) void fn_006eb045(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006eb045 MOV ECX,dword ptr [EAX] */
    {   /* 006eb047 ADD ESI,0x10 */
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
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 006eb04a MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006eb04c MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 006eb04f MOV dword ptr [ESI + 0x4],EDX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 006eb052 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 006eb055 MOV dword ptr [ESI + 0x8],ECX */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 006eb058 MOV EDX,dword ptr [EAX + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 006eb05b MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 006eb05f ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006eb062 DEC EAX */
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
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 006eb063 MOV dword ptr [ESI + 0xc],EDX */
    c->r[6] = c->r[3];  /* 006eb066 MOV ESI,EBX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006eb068 MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x6eb06cu; recomp_jump(c, 0x6eb032u); return; }  /* 006eb06c JNE 0x6eb032 */
    c->eip = 0x6eb06cu; recomp_jump(c, 0x6eb06eu); return;
}
__attribute__((noinline)) void fn_006eb06e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 006eb06e MOV EBX,dword ptr [ESP + 0x2c] */
    c->eip = 0x6eb06eu; recomp_jump(c, 0x6eb072u); return;
}
__attribute__((noinline)) void fn_006eb072(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + c->r[5] * 8u);  /* 006eb072 LEA EAX,dword ptr [EBP + EBP*0x8] */
    c->r[6] = (c->r[7] + c->r[0] * 4u);  /* 006eb076 LEA ESI,dword ptr [EDI + EAX*0x4] */
    c->r[0] = (c->r[6] + 0x4u);  /* 006eb079 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006eb07c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb07d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + c->r[3] * 8u);  /* 006eb07e LEA ECX,dword ptr [EBX + EBX*0x8] */
    c->r[2] = (c->r[7] + c->r[1] * 4u + 0xffffffbcu);  /* 006eb081 LEA EDX,dword ptr [EDI + ECX*0x4 + -0x44] */
    {   /* 006eb085 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 006eb086 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 006eb08a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb08b CALL 0x724690 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eb090u);
        recomp_call(c, 0x724690u);
    }
    c->eip = 0x6eb08bu; recomp_jump(c, 0x6eb090u); return;
}
__attribute__((noinline)) void fn_006eb090(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006eb090 MOV ECX,dword ptr [EAX] */
    {   /* 006eb092 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006eb095 ADD ESI,0x14 */
        uint32_t a_ = c->r[6], b_ = 0x14u;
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
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 006eb098 MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006eb09a MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 006eb09d MOV dword ptr [ESI + 0x4],EDX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 006eb0a0 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 006eb0a3 MOV dword ptr [ESI + 0x8],ECX */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 006eb0a6 MOV EDX,dword ptr [EAX + 0xc] */
    {   /* 006eb0a9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 006eb0aa MOV dword ptr [ESI + 0xc],EDX */
    {   /* 006eb0ad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006eb0ae POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6eb0aeu; recomp_jump(c, 0x6eb0afu); return;
}
__attribute__((noinline)) void fn_006eb0af(X86 *RECOMP_CTX c) {
    {   /* 006eb0af POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006eb0b0 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eb0b3 RET */
}
__attribute__((noinline)) void fn_006eb140(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006eb140 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006eb144 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6eb146u; recomp_jump(c, 0x6eb167u); return; }  /* 006eb146 JE 0x6eb167 */
    c->eip = 0x6eb146u; recomp_jump(c, 0x6eb148u); return;
}
__attribute__((noinline)) void fn_006eb148(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 006eb148 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 006eb14b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0xfffffffcu);  /* 006eb14c LEA ESI,dword ptr [EAX + -0x4] */
    {   /* 006eb14f PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb154 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb155 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb157 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb158 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x6eb15du);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x6eb158u; recomp_jump(c, 0x6eb15du); return;
}
__attribute__((noinline)) void fn_006eb15d(X86 *RECOMP_CTX c) {
    {   /* 006eb15d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb15e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eb163u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6eb15eu; recomp_jump(c, 0x6eb163u); return;
}
__attribute__((noinline)) void fn_006eb163(X86 *RECOMP_CTX c) {
    {   /* 006eb163 ADD ESP,0x4 */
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
    {   /* 006eb166 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6eb166u; recomp_jump(c, 0x6eb167u); return;
}
__attribute__((noinline)) void fn_006eb167(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eb167 RET */
}
__attribute__((noinline)) void fn_006eb320(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006eb320 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006eb326 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb328 PUSH 0x986dcb */
        uint32_t v_ = 0x986dcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb32d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006eb32e MOV dword ptr FS:[0x0],ESP */
    {   /* 006eb335 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb336 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb337 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 006eb338 MOV ESI,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[6] + c->r[6] * 8u);  /* 006eb33c LEA EAX,dword ptr [ESI + ESI*0x8] */
    c->r[1] = (c->r[0] * 4u + 0x4u);  /* 006eb33f LEA ECX,dword ptr [EAX*0x4 + 0x4] */
    {   /* 006eb346 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb347 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb348 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eb34du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6eb348u; recomp_jump(c, 0x6eb34du); return;
}
__attribute__((noinline)) void fn_006eb34d(X86 *RECOMP_CTX c) {
    {   /* 006eb34d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006eb350 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006eb354 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006eb356 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6eb35eu; recomp_jump(c, 0x6eb37cu); return; }  /* 006eb35e JE 0x6eb37c */
    c->eip = 0x6eb35eu; recomp_jump(c, 0x6eb360u); return;
}
__attribute__((noinline)) void fn_006eb360(X86 *RECOMP_CTX c) {
    {   /* 006eb360 PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb365 PUSH 0x6ee1f0 */
        uint32_t v_ = 0x6ee1f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb36a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x4u);  /* 006eb36b LEA EDI,dword ptr [EAX + 0x4] */
    {   /* 006eb36e PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb370 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 006eb371 MOV dword ptr [EAX],ESI */
    {   /* 006eb373 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6eb378u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6eb373u; recomp_jump(c, 0x6eb378u); return;
}
__attribute__((noinline)) void fn_006eb378(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[7];  /* 006eb378 MOV EBP,EDI */
    c->eip = 0x6eb37au; recomp_jump(c, 0x6eb37eu); return;  /* 006eb37a JMP 0x6eb37e */
}
__attribute__((noinline)) void fn_006eb37c(X86 *RECOMP_CTX c) {
    {   /* 006eb37c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6eb37cu; recomp_jump(c, 0x6eb37eu); return;
}
__attribute__((noinline)) void fn_006eb37e(X86 *RECOMP_CTX c) {
    {   /* 006eb37e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006eb380 MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6eb388u; recomp_jump(c, 0x6eb39eu); return; }  /* 006eb388 JBE 0x6eb39e */
    c->eip = 0x6eb388u; recomp_jump(c, 0x6eb38au); return;
}
__attribute__((noinline)) void fn_006eb38a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006eb38a MOV EBX,dword ptr [ESP + 0x20] */
    c->r[7] = c->r[5];  /* 006eb38e MOV EDI,EBP */
    c->eip = 0x6eb38eu; recomp_jump(c, 0x6eb390u); return;
}
__attribute__((noinline)) void fn_006eb390(X86 *RECOMP_CTX c) {
    {   /* 006eb390 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006eb391 MOV ECX,EDI */
    {   /* 006eb393 CALL 0x6ebbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eb398u);
        recomp_call(c, 0x6ebbe0u);
    }
    c->eip = 0x6eb393u; recomp_jump(c, 0x6eb398u); return;
}
__attribute__((noinline)) void fn_006eb398(X86 *RECOMP_CTX c) {
    {   /* 006eb398 ADD EDI,0x24 */
        uint32_t a_ = c->r[7], b_ = 0x24u;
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
    {   /* 006eb39b DEC ESI */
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
    if (!c->eflags_zf) { c->eip = 0x6eb39cu; recomp_jump(c, 0x6eb390u); return; }  /* 006eb39c JNE 0x6eb390 */
    c->eip = 0x6eb39cu; recomp_jump(c, 0x6eb39eu); return;
}
__attribute__((noinline)) void fn_006eb39e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006eb39e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006eb3a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006eb3a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006eb3a4 MOV EAX,EBP */
    {   /* 006eb3a6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006eb3a7 MOV dword ptr FS:[0x0],ECX */
    {   /* 006eb3ae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006eb3af ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eb3b2 RET */
}
__attribute__((noinline)) void fn_006eb3f0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae74ecu)) & 0xffu);  /* 006eb3f0 MOV CL,byte ptr [0xae74ec] */
    {   /* 006eb3f6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006eb3f8 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6eb3fau; recomp_jump(c, 0x6eb3fdu); return; }  /* 006eb3fa JE 0x6eb3fd */
    c->eip = 0x6eb3fau; recomp_jump(c, 0x6eb3fcu); return;
}
__attribute__((noinline)) void fn_006eb3fc(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eb3fc RET */
}
__attribute__((noinline)) void fn_006eb3fd(X86 *RECOMP_CTX c) {
    wr32(0xb4a058u, (uint32_t)(c->r[0]));  /* 006eb3fd MOV dword ptr [0xb4a058],EAX */
    wr32(0xb4a178u, (uint32_t)(c->r[0]));  /* 006eb402 MOV dword ptr [0xb4a178],EAX */
    wr32(0xb4a590u, (uint32_t)(c->r[0]));  /* 006eb407 MOV dword ptr [0xb4a590],EAX */
    wr8(0xae74ecu, (uint8_t)(0x1u));  /* 006eb40c MOV byte ptr [0xae74ec],0x1 */
    wr32(0xb49fc8u, (uint32_t)(0x6eb320u));  /* 006eb413 MOV dword ptr [0xb49fc8],0x6eb320 */
    wr32(0xb4a500u, (uint32_t)(0x6eb3c0u));  /* 006eb41d MOV dword ptr [0xb4a500],0x6eb3c0 */
    wr32(0xb4a470u, (uint32_t)(0x6eaf30u));  /* 006eb427 MOV dword ptr [0xb4a470],0x6eaf30 */
    wr32(0xb4a298u, (uint32_t)(0x6eb0c0u));  /* 006eb431 MOV dword ptr [0xb4a298],0x6eb0c0 */
    wr32(0xb4a208u, (uint32_t)(0x6eb140u));  /* 006eb43b MOV dword ptr [0xb4a208],0x6eb140 */
    wr8(0xb4a2feu, (uint8_t)(0x24u));  /* 006eb445 MOV byte ptr [0xb4a2fe],0x24 */
    wr32(0xb49f38u, (uint32_t)(0x6eaf80u));  /* 006eb44c MOV dword ptr [0xb49f38],0x6eaf80 */
    wr32(0xb4a3e0u, (uint32_t)(0x6eaf00u));  /* 006eb456 MOV dword ptr [0xb4a3e0],0x6eaf00 */
    wr32(0xb4a350u, (uint32_t)(0x6eafd0u));  /* 006eb460 MOV dword ptr [0xb4a350],0x6eafd0 */
    wr32(0xb4a0e8u, (uint32_t)(0x6eb170u));  /* 006eb46a MOV dword ptr [0xb4a0e8],0x6eb170 */
    c->r[0] = 0x1u;  /* 006eb474 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eb479 RET */
}
__attribute__((noinline)) void fn_006eb490(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006eb490 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006eb494 SUB ESP,0xc */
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
    {   /* 006eb497 CMP ECX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x6eb49au; recomp_jump(c, 0x6eb653u); return; }  /* 006eb49a JE 0x6eb653 */
    c->eip = 0x6eb49au; recomp_jump(c, 0x6eb4a0u); return;
}
__attribute__((noinline)) void fn_006eb4a0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006eb4a0 FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006eb4a6 FCHS */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 006eb4a8 FLD float ptr [ESP + 0x10] */
    {   /* 006eb4ac FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb4ae FNSTSW AX */
    {   /* 006eb4b0 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eb4b3u; recomp_jump(c, 0x6eb653u); return; }  /* 006eb4b3 JNP 0x6eb653 */
    c->eip = 0x6eb4b3u; recomp_jump(c, 0x6eb4b9u); return;
}
__attribute__((noinline)) void fn_006eb4b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 006eb4b9 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 006eb4bd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 006eb4be MOV EBX,dword ptr [ESP + 0x18] */
    {   /* 006eb4c2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb4c3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd8((c->r[4] + 0x30u)));  /* 006eb4c4 MOVZX ESI,byte ptr [ESP + 0x30] */
    c->r[5] = (c->r[1] + 0xffffffffu);  /* 006eb4c9 LEA EBP,dword ptr [ECX + -0x1] */
    {   /* 006eb4cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[0]);  /* 006eb4cd MOV EDI,dword ptr [EAX] */
    c->r[1] = c->r[6];  /* 006eb4cf MOV ECX,ESI */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[7]);  /* 006eb4d1 IMUL ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 006eb4d4 MOV dword ptr [ESP + 0x18],EBP */
    fpush(c, (double)rdf32((c->r[1] + c->r[3])));  /* 006eb4d8 FLD float ptr [ECX + EBX*0x1] */
    {   /* 006eb4db FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006eb4df FLD float ptr [ESP + 0x20] */
    {   /* 006eb4e3 FCOMP float ptr [ESP + 0x2c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x2cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb4e7 FNSTSW AX */
    {   /* 006eb4e9 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6eb4ecu; recomp_jump(c, 0x6eb4f6u); return; }  /* 006eb4ec JP 0x6eb4f6 */
    c->eip = 0x6eb4ecu; recomp_jump(c, 0x6eb4eeu); return;
}
__attribute__((noinline)) void fn_006eb4ee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 006eb4ee MOV EDX,dword ptr [EBX] */
    {   /* 006eb4f0 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 006eb4f2 MOV dword ptr [ESP + 0x2c],EDX */
    c->eip = 0x6eb4f2u; recomp_jump(c, 0x6eb4f6u); return;
}
__attribute__((noinline)) void fn_006eb4f6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x1u);  /* 006eb4f6 LEA ECX,dword ptr [EDI + 0x1] */
    c->r[0] = c->r[5];  /* 006eb4f9 MOV EAX,EBP */
    {   /* 006eb4fb SUB EAX,ECX */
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
    {   /* 006eb4fd INC EAX */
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
    {   /* 006eb4fe CMP EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6eb501u; recomp_jump(c, 0x6eb5f7u); return; }  /* 006eb501 JL 0x6eb5f7 */
    c->eip = 0x6eb501u; recomp_jump(c, 0x6eb507u); return;
}
__attribute__((noinline)) void fn_006eb507(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006eb507 MOV EAX,ESI */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 006eb509 IMUL EAX,ECX */
    {   /* 006eb50c ADD EAX,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006eb50e MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = (c->r[1] + 0x3u);  /* 006eb512 LEA EAX,dword ptr [ECX + 0x3] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[6]);  /* 006eb515 IMUL EAX,ESI */
    c->r[5] = (c->r[1] + 0x2u);  /* 006eb518 LEA EBP,dword ptr [ECX + 0x2] */
    c->r[5] = imul2_32_f(c, c->r[5], c->r[6]);  /* 006eb51b IMUL EBP,ESI */
    {   /* 006eb51e ADD EAX,EBX */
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
    {   /* 006eb520 ADD EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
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
    c->r[3] = (c->r[1] + 0x1u);  /* 006eb522 LEA EBX,dword ptr [ECX + 0x1] */
    c->r[3] = imul2_32_f(c, c->r[3], c->r[6]);  /* 006eb525 IMUL EBX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006eb528 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 006eb52c MOV EAX,dword ptr [ESP + 0x24] */
    c->r[2] = c->r[6] * 4u;  /* 006eb530 LEA EDX,dword ptr [ESI*0x4] */
    {   /* 006eb537 ADD EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    c->eip = 0x6eb539u; recomp_jump(c, 0x6eb540u); return;  /* 006eb539 JMP 0x6eb540 */
}
__attribute__((noinline)) void fn_006eb53b(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006eb53b FSTP ST0 */
    c->r[1] = c->r[1];  /* 006eb53d LEA ECX,dword ptr [ECX] */
    c->eip = 0x6eb53du; recomp_jump(c, 0x6eb540u); return;
}
__attribute__((noinline)) void fn_006eb540(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006eb540 MOV EAX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32(c->r[0]));  /* 006eb544 FLD float ptr [EAX] */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006eb546 FLD float ptr [ESP + 0x20] */
    {   /* 006eb54a FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb54c FNSTSW AX */
    {   /* 006eb54e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eb551u; recomp_jump(c, 0x6eb608u); return; }  /* 006eb551 JNP 0x6eb608 */
    c->eip = 0x6eb551u; recomp_jump(c, 0x6eb557u); return;
}
__attribute__((noinline)) void fn_006eb557(X86 *RECOMP_CTX c) {
    {   /* 006eb557 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eb55b INC EDI */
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
    fpush(c, (double)rdf32(c->r[3]));  /* 006eb55c FLD float ptr [EBX] */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006eb55e FLD float ptr [ESP + 0x20] */
    {   /* 006eb562 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb564 FNSTSW AX */
    {   /* 006eb566 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eb569u; recomp_jump(c, 0x6eb5fdu); return; }  /* 006eb569 JNP 0x6eb5fd */
    c->eip = 0x6eb569u; recomp_jump(c, 0x6eb56fu); return;
}
__attribute__((noinline)) void fn_006eb56f(X86 *RECOMP_CTX c) {
    {   /* 006eb56f FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eb573 INC EDI */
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
    fpush(c, (double)rdf32(c->r[5]));  /* 006eb574 FLD float ptr [EBP] */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006eb577 FLD float ptr [ESP + 0x20] */
    {   /* 006eb57b FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb57d FNSTSW AX */
    {   /* 006eb57f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eb582u; recomp_jump(c, 0x6eb600u); return; }  /* 006eb582 JNP 0x6eb600 */
    c->eip = 0x6eb582u; recomp_jump(c, 0x6eb584u); return;
}
__attribute__((noinline)) void fn_006eb584(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006eb584 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 006eb588 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 006eb58c FLD float ptr [EAX] */
    {   /* 006eb58e INC EDI */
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
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006eb58f FLD float ptr [ESP + 0x20] */
    {   /* 006eb593 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb595 FNSTSW AX */
    {   /* 006eb597 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eb59au; recomp_jump(c, 0x6eb605u); return; }  /* 006eb59a JNP 0x6eb605 */
    c->eip = 0x6eb59au; recomp_jump(c, 0x6eb59cu); return;
}
__attribute__((noinline)) void fn_006eb59c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006eb59c MOV EAX,dword ptr [ESP + 0x10] */
    wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));  /* 006eb5a0 FST float ptr [ESP + 0x2c] */
    {   /* 006eb5a4 ADD EAX,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006eb5a6 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 006eb5aa ADD dword ptr [ESP + 0x14],EDX */
        uint32_t ad_ = (c->r[4] + 0x14u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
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
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 006eb5ae MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 006eb5b2 ADD ECX,0x4 */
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
    {   /* 006eb5b5 ADD EAX,-0x3 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffdu;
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
    {   /* 006eb5b8 INC EDI */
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
    {   /* 006eb5b9 ADD EBX,EDX */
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
    {   /* 006eb5bb ADD EBP,EDX */
        uint32_t a_ = c->r[5], b_ = c->r[2];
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
    {   /* 006eb5bd CMP ECX,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6eb5bfu; recomp_jump(c, 0x6eb53bu); return; }  /* 006eb5bf JBE 0x6eb53b */
    c->eip = 0x6eb5bfu; recomp_jump(c, 0x6eb5c5u); return;
}
__attribute__((noinline)) void fn_006eb5c5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 006eb5c5 MOV EBX,dword ptr [ESP + 0x24] */
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 006eb5c9 MOV EBP,dword ptr [ESP + 0x18] */
    c->eip = 0x6eb5c9u; recomp_jump(c, 0x6eb5cdu); return;
}
__attribute__((noinline)) void fn_006eb5cd(X86 *RECOMP_CTX c) {
    {   /* 006eb5cd CMP ECX,EBP */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x6eb5cfu; recomp_jump(c, 0x6eb60cu); return; }  /* 006eb5cf JA 0x6eb60c */
    c->eip = 0x6eb5cfu; recomp_jump(c, 0x6eb5d1u); return;
}
__attribute__((noinline)) void fn_006eb5d1(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[6];  /* 006eb5d1 MOV EDX,ESI */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[1]);  /* 006eb5d3 IMUL EDX,ECX */
    {   /* 006eb5d6 ADD EDX,EBX */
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
    c->eip = 0x6eb5d6u; recomp_jump(c, 0x6eb5d8u); return;
}
__attribute__((noinline)) void fn_006eb5d8(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006eb5d8 FSTP ST0 */
    fpush(c, (double)rdf32(c->r[2]));  /* 006eb5da FLD float ptr [EDX] */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006eb5dc FLD float ptr [ESP + 0x20] */
    {   /* 006eb5e0 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb5e2 FNSTSW AX */
    {   /* 006eb5e4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eb5e7u; recomp_jump(c, 0x6eb60cu); return; }  /* 006eb5e7 JNP 0x6eb60c */
    c->eip = 0x6eb5e7u; recomp_jump(c, 0x6eb5e9u); return;
}
__attribute__((noinline)) void fn_006eb5e9(X86 *RECOMP_CTX c) {
    {   /* 006eb5e9 INC EDI */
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
    wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));  /* 006eb5ea FST float ptr [ESP + 0x2c] */
    {   /* 006eb5ee INC ECX */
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
    {   /* 006eb5ef ADD EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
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
    {   /* 006eb5f1 CMP ECX,EBP */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6eb5f3u; recomp_jump(c, 0x6eb5d8u); return; }  /* 006eb5f3 JBE 0x6eb5d8 */
    c->eip = 0x6eb5f3u; recomp_jump(c, 0x6eb5f5u); return;
}
__attribute__((noinline)) void fn_006eb5f5(X86 *RECOMP_CTX c) {
    c->eip = 0x6eb5f5u; recomp_jump(c, 0x6eb60cu); return;  /* 006eb5f5 JMP 0x6eb60c */
}
__attribute__((noinline)) void fn_006eb5f7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 006eb5f7 FLD float ptr [ESP + 0x2c] */
    c->eip = 0x6eb5fbu; recomp_jump(c, 0x6eb5cdu); return;  /* 006eb5fb JMP 0x6eb5cd */
}
__attribute__((noinline)) void fn_006eb5fd(X86 *RECOMP_CTX c) {
    {   /* 006eb5fd INC ECX */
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
    c->eip = 0x6eb5feu; recomp_jump(c, 0x6eb608u); return;  /* 006eb5fe JMP 0x6eb608 */
}
__attribute__((noinline)) void fn_006eb600(X86 *RECOMP_CTX c) {
    {   /* 006eb600 ADD ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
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
    c->eip = 0x6eb603u; recomp_jump(c, 0x6eb608u); return;  /* 006eb603 JMP 0x6eb608 */
}
__attribute__((noinline)) void fn_006eb605(X86 *RECOMP_CTX c) {
    {   /* 006eb605 ADD ECX,0x3 */
        uint32_t a_ = c->r[1], b_ = 0x3u;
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
    c->eip = 0x6eb605u; recomp_jump(c, 0x6eb608u); return;
}
__attribute__((noinline)) void fn_006eb608(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 006eb608 MOV EBX,dword ptr [ESP + 0x24] */
    c->eip = 0x6eb608u; recomp_jump(c, 0x6eb60cu); return;
}
__attribute__((noinline)) void fn_006eb60c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006eb60c FLD float ptr [ESP + 0x20] */
    c->r[0] = c->r[6];  /* 006eb610 MOV EAX,ESI */
    c->r[6] = imul2_32_f(c, c->r[6], c->r[7]);  /* 006eb612 IMUL ESI,EDI */
    {   /* 006eb615 FSUB float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fxch(c, 1);  /* 006eb619 FXCH ST0,ST1 */
    {   /* 006eb61b FSUB float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 006eb61f IMUL EAX,ECX */
    c->r[2] = (c->r[4] + 0x2cu);  /* 006eb622 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 006eb626 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 006eb628 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb629 ADD EAX,EBX */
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
    {   /* 006eb62b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb62c ADD ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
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
    {   /* 006eb62e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb62f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 006eb630 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 006eb634 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eb637 CALL dword ptr [ECX*0x4 + 0xb49f78] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0xb49f78u));
        c->r[4] -= 4; wr32(c->r[4], 0x6eb63eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6eb637u; recomp_jump(c, 0x6eb63eu); return;
}
__attribute__((noinline)) void fn_006eb63e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 006eb63e MOV EDX,dword ptr [ESP + 0x40] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x3cu))) & 0xffu);  /* 006eb642 MOV AL,byte ptr [ESP + 0x3c] */
    {   /* 006eb646 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 006eb649 MOV dword ptr [EDX],EDI */
    {   /* 006eb64b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006eb64c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006eb64d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006eb64e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006eb64f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eb652 RET */
}
__attribute__((noinline)) void fn_006eb653(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006eb653 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x4u))) & 0xffu);  /* 006eb657 MOV AL,byte ptr [EAX + 0x4] */
    {   /* 006eb65a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eb65d RET */
}
__attribute__((noinline)) void fn_006eb700(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006eb700 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006eb704 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 006eb708 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[1] + c->r[0] * 2u);  /* 006eb70b LEA EAX,dword ptr [ECX + EAX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 006eb70e SHL EAX,0x2 */
    wr32((c->r[0] + 0xb4a020u), (uint32_t)(0x8155c0u));  /* 006eb711 MOV dword ptr [EAX + 0xb4a020],0x8155c0 */
    wr32((c->r[0] + 0xb49f00u), (uint32_t)(0x6eb480u));  /* 006eb71b MOV dword ptr [EAX + 0xb49f00],0x6eb480 */
    wr32((c->r[0] + 0xb4a140u), (uint32_t)(0x6eb480u));  /* 006eb725 MOV dword ptr [EAX + 0xb4a140],0x6eb480 */
    wr32((c->r[0] + 0xb4a558u), (uint32_t)(0x6eb480u));  /* 006eb72f MOV dword ptr [EAX + 0xb4a558],0x6eb480 */
    wr32((c->r[0] + 0xb4a3a8u), (uint32_t)(0x6eb6d0u));  /* 006eb739 MOV dword ptr [EAX + 0xb4a3a8],0x6eb6d0 */
    wr32((c->r[0] + 0xb4a318u), (uint32_t)(0x463110u));  /* 006eb743 MOV dword ptr [EAX + 0xb4a318],0x463110 */
    wr32((c->r[0] + 0xb4a0b0u), (uint32_t)(0x0u));  /* 006eb74d MOV dword ptr [EAX + 0xb4a0b0],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eb757 RET */
}
__attribute__((noinline)) void fn_006eb760(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006eb760 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 006eb764 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[0] + 0x220u));  /* 006eb768 MOV EAX,dword ptr [EAX + 0x220] */
    {   /* 006eb76e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 006eb770 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 006eb774 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb775 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb777 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb778 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 006eb779 MOV dword ptr [ESP + 0x18],0x1 */
    {   /* 006eb781 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6eb784u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6eb781u; recomp_jump(c, 0x6eb784u); return;
}
__attribute__((noinline)) void fn_006eb784(X86 *RECOMP_CTX c) {
    {   /* 006eb784 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eb787 RET */
}
__attribute__((noinline)) void fn_006eb790(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae75a4u)) & 0xffu);  /* 006eb790 MOV AL,byte ptr [0xae75a4] */
    {   /* 006eb795 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6eb797u; recomp_jump(c, 0x6eb79cu); return; }  /* 006eb797 JE 0x6eb79c */
    c->eip = 0x6eb797u; recomp_jump(c, 0x6eb799u); return;
}
__attribute__((noinline)) void fn_006eb799(X86 *RECOMP_CTX c) {
    {   /* 006eb799 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eb79b RET */
}
__attribute__((noinline)) void fn_006eb79c(X86 *RECOMP_CTX c) {
    {   /* 006eb79c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb79e PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0xae75a4u, (uint8_t)(0x1u));  /* 006eb7a0 MOV byte ptr [0xae75a4],0x1 */
    wr32(0xb4a008u, (uint32_t)(0x818730u));  /* 006eb7a7 MOV dword ptr [0xb4a008],0x818730 */
    wr32(0xb4a540u, (uint32_t)(0x463110u));  /* 006eb7b1 MOV dword ptr [0xb4a540],0x463110 */
    wr32(0xb4a4b0u, (uint32_t)(0x463110u));  /* 006eb7bb MOV dword ptr [0xb4a4b0],0x463110 */
    wr32(0xb4a2d8u, (uint32_t)(0x818730u));  /* 006eb7c5 MOV dword ptr [0xb4a2d8],0x818730 */
    wr32(0xb4a248u, (uint32_t)(0x463110u));  /* 006eb7cf MOV dword ptr [0xb4a248],0x463110 */
    wr8(0xb4a30eu, (uint8_t)(0x8u));  /* 006eb7d9 MOV byte ptr [0xb4a30e],0x8 */
    {   /* 006eb7e0 CALL 0x6eb700 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eb7e5u);
        recomp_call(c, 0x6eb700u);
    }
    c->eip = 0x6eb7e0u; recomp_jump(c, 0x6eb7e5u); return;
}
__attribute__((noinline)) void fn_006eb7e5(X86 *RECOMP_CTX c) {
    {   /* 006eb7e5 ADD ESP,0x8 */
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
    c->r[0] = 0x1u;  /* 006eb7e8 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eb7ed RET */
}
__attribute__((noinline)) void fn_006eb7f0(X86 *RECOMP_CTX c) {
    {   /* 006eb7f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb7f1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb7f2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 006eb7f3 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006eb7f7 MOV EAX,dword ptr [EDI + 0x21c] */
    c->r[6] = c->r[1];  /* 006eb7fd MOV ESI,ECX */
    {   /* 006eb7ff PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 006eb801 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 006eb805 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb806 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb808 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb809 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4u));  /* 006eb80a MOV dword ptr [ESP + 0x1c],0x4 */
    {   /* 006eb812 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6eb815u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6eb812u; recomp_jump(c, 0x6eb815u); return;
}
__attribute__((noinline)) void fn_006eb815(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006eb815 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006eb81b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 006eb81d LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 006eb821 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb822 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 006eb824 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 006eb828 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eb829 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0x1u));  /* 006eb82a MOV dword ptr [ESP + 0x30],0x1 */
    {   /* 006eb832 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6eb835u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6eb832u; recomp_jump(c, 0x6eb835u); return;
}
__attribute__((noinline)) void fn_006eb835(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 006eb835 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 006eb839 ADD ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006eb83c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 006eb83e SETNE DL */
    {   /* 006eb841 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[2]));  /* 006eb842 MOV byte ptr [ESI + 0x4],DL */
    {   /* 006eb845 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006eb846 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006eb847 RET 0x4 */
}
__attribute__((noinline)) void fn_006eb8d0(X86 *RECOMP_CTX c) {
    {   /* 006eb8d0 SUB ESP,0x1c */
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
    {   /* 006eb8d3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x34u));  /* 006eb8d4 MOV EBP,dword ptr [ESP + 0x34] */
    {   /* 006eb8d8 CMP EBP,0x1 */
        uint32_t a_ = c->r[5], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006eb8db PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x6eb8dcu; recomp_jump(c, 0x6ebad0u); return; }  /* 006eb8dc JE 0x6ebad0 */
    c->eip = 0x6eb8dcu; recomp_jump(c, 0x6eb8e2u); return;
}
__attribute__((noinline)) void fn_006eb8e2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 006eb8e2 FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 006eb8e8 FCHS */
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 006eb8ea FLD float ptr [ESP + 0x2c] */
    {   /* 006eb8ee FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb8f0 FNSTSW AX */
    {   /* 006eb8f2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eb8f5u; recomp_jump(c, 0x6ebad0u); return; }  /* 006eb8f5 JNP 0x6ebad0 */
    c->eip = 0x6eb8f5u; recomp_jump(c, 0x6eb8fbu); return;
}
__attribute__((noinline)) void fn_006eb8fb(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x40u)));  /* 006eb8fb MOVZX EDX,byte ptr [ESP + 0x40] */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 006eb900 MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 006eb904 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x34u));  /* 006eb905 MOV EBX,dword ptr [ESP + 0x34] */
    {   /* 006eb909 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[0]);  /* 006eb90a MOV EDI,dword ptr [EAX] */
    c->r[1] = c->r[2];  /* 006eb90c MOV ECX,EDX */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[7]);  /* 006eb90e IMUL ECX,EDI */
    {   /* 006eb911 DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 006eb912 MOV dword ptr [ESP + 0x18],EBP */
    fpush(c, (double)rdf32((c->r[1] + c->r[3])));  /* 006eb916 FLD float ptr [ECX + EBX*0x1] */
    {   /* 006eb919 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 006eb91d FLD float ptr [ESP + 0x34] */
    {   /* 006eb921 FCOMP float ptr [ESP + 0x40] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x40u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb925 FNSTSW AX */
    {   /* 006eb927 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6eb92au; recomp_jump(c, 0x6eb934u); return; }  /* 006eb92a JP 0x6eb934 */
    c->eip = 0x6eb92au; recomp_jump(c, 0x6eb92cu); return;
}
__attribute__((noinline)) void fn_006eb92c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 006eb92c MOV EAX,dword ptr [EBX] */
    {   /* 006eb92e XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 006eb930 MOV dword ptr [ESP + 0x40],EAX */
    c->eip = 0x6eb930u; recomp_jump(c, 0x6eb934u); return;
}
__attribute__((noinline)) void fn_006eb934(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x1u);  /* 006eb934 LEA ECX,dword ptr [EDI + 0x1] */
    c->r[0] = c->r[5];  /* 006eb937 MOV EAX,EBP */
    {   /* 006eb939 SUB EAX,ECX */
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
    {   /* 006eb93b INC EAX */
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
    {   /* 006eb93c CMP EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6eb93fu; recomp_jump(c, 0x6eba37u); return; }  /* 006eb93f JL 0x6eba37 */
    c->eip = 0x6eb93fu; recomp_jump(c, 0x6eb945u); return;
}
__attribute__((noinline)) void fn_006eb945(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 006eb945 MOV EAX,EDX */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 006eb947 IMUL EAX,ECX */
    {   /* 006eb94a ADD EAX,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006eb94c MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = (c->r[1] + 0x3u);  /* 006eb950 LEA EAX,dword ptr [ECX + 0x3] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[2]);  /* 006eb953 IMUL EAX,EDX */
    c->r[5] = (c->r[1] + 0x2u);  /* 006eb956 LEA EBP,dword ptr [ECX + 0x2] */
    c->r[5] = imul2_32_f(c, c->r[5], c->r[2]);  /* 006eb959 IMUL EBP,EDX */
    {   /* 006eb95c ADD EAX,EBX */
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
    {   /* 006eb95e ADD EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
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
    c->r[3] = (c->r[1] + 0x1u);  /* 006eb960 LEA EBX,dword ptr [ECX + 0x1] */
    c->r[3] = imul2_32_f(c, c->r[3], c->r[2]);  /* 006eb963 IMUL EBX,EDX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006eb966 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 006eb96a MOV EAX,dword ptr [ESP + 0x38] */
    c->r[6] = c->r[2] * 4u;  /* 006eb96e LEA ESI,dword ptr [EDX*0x4] */
    {   /* 006eb975 ADD EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    c->eip = 0x6eb977u; recomp_jump(c, 0x6eb980u); return;  /* 006eb977 JMP 0x6eb980 */
}
__attribute__((noinline)) void fn_006eb979(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006eb979 FSTP ST0 */
    c->eip = 0x6eb97bu; recomp_jump(c, 0x6eb980u); return;  /* 006eb97b JMP 0x6eb980 */
}
__attribute__((noinline)) void fn_006eb980(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006eb980 MOV EAX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32(c->r[0]));  /* 006eb984 FLD float ptr [EAX] */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 006eb986 FLD float ptr [ESP + 0x34] */
    {   /* 006eb98a FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb98c FNSTSW AX */
    {   /* 006eb98e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eb991u; recomp_jump(c, 0x6eba48u); return; }  /* 006eb991 JNP 0x6eba48 */
    c->eip = 0x6eb991u; recomp_jump(c, 0x6eb997u); return;
}
__attribute__((noinline)) void fn_006eb997(X86 *RECOMP_CTX c) {
    {   /* 006eb997 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eb99b INC EDI */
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
    fpush(c, (double)rdf32(c->r[3]));  /* 006eb99c FLD float ptr [EBX] */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 006eb99e FLD float ptr [ESP + 0x34] */
    {   /* 006eb9a2 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb9a4 FNSTSW AX */
    {   /* 006eb9a6 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eb9a9u; recomp_jump(c, 0x6eba3du); return; }  /* 006eb9a9 JNP 0x6eba3d */
    c->eip = 0x6eb9a9u; recomp_jump(c, 0x6eb9afu); return;
}
__attribute__((noinline)) void fn_006eb9af(X86 *RECOMP_CTX c) {
    {   /* 006eb9af FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eb9b3 INC EDI */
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
    fpush(c, (double)rdf32(c->r[5]));  /* 006eb9b4 FLD float ptr [EBP] */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 006eb9b7 FLD float ptr [ESP + 0x34] */
    {   /* 006eb9bb FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb9bd FNSTSW AX */
    {   /* 006eb9bf TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eb9c2u; recomp_jump(c, 0x6eba40u); return; }  /* 006eb9c2 JNP 0x6eba40 */
    c->eip = 0x6eb9c2u; recomp_jump(c, 0x6eb9c4u); return;
}
__attribute__((noinline)) void fn_006eb9c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006eb9c4 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 006eb9c8 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 006eb9cc FLD float ptr [EAX] */
    {   /* 006eb9ce INC EDI */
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
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 006eb9cf FLD float ptr [ESP + 0x34] */
    {   /* 006eb9d3 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eb9d5 FNSTSW AX */
    {   /* 006eb9d7 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eb9dau; recomp_jump(c, 0x6eba45u); return; }  /* 006eb9da JNP 0x6eba45 */
    c->eip = 0x6eb9dau; recomp_jump(c, 0x6eb9dcu); return;
}
__attribute__((noinline)) void fn_006eb9dc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006eb9dc MOV EAX,dword ptr [ESP + 0x10] */
    wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));  /* 006eb9e0 FST float ptr [ESP + 0x40] */
    {   /* 006eb9e4 ADD EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006eb9e6 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 006eb9ea ADD dword ptr [ESP + 0x14],ESI */
        uint32_t ad_ = (c->r[4] + 0x14u);
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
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
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 006eb9ee MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 006eb9f2 ADD ECX,0x4 */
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
    {   /* 006eb9f5 ADD EAX,-0x3 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffdu;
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
    {   /* 006eb9f8 INC EDI */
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
    {   /* 006eb9f9 ADD EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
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
    {   /* 006eb9fb ADD EBP,ESI */
        uint32_t a_ = c->r[5], b_ = c->r[6];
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
    {   /* 006eb9fd CMP ECX,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6eb9ffu; recomp_jump(c, 0x6eb979u); return; }  /* 006eb9ff JBE 0x6eb979 */
    c->eip = 0x6eb9ffu; recomp_jump(c, 0x6eba05u); return;
}
__attribute__((noinline)) void fn_006eba05(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x38u));  /* 006eba05 MOV EBX,dword ptr [ESP + 0x38] */
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 006eba09 MOV EBP,dword ptr [ESP + 0x18] */
    c->eip = 0x6eba09u; recomp_jump(c, 0x6eba0du); return;
}
__attribute__((noinline)) void fn_006eba0d(X86 *RECOMP_CTX c) {
    {   /* 006eba0d CMP ECX,EBP */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x6eba0fu; recomp_jump(c, 0x6eba4cu); return; }  /* 006eba0f JA 0x6eba4c */
    c->eip = 0x6eba0fu; recomp_jump(c, 0x6eba11u); return;
}
__attribute__((noinline)) void fn_006eba11(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[2];  /* 006eba11 MOV ESI,EDX */
    c->r[6] = imul2_32_f(c, c->r[6], c->r[1]);  /* 006eba13 IMUL ESI,ECX */
    {   /* 006eba16 ADD ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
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
    c->eip = 0x6eba16u; recomp_jump(c, 0x6eba18u); return;
}
__attribute__((noinline)) void fn_006eba18(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006eba18 FSTP ST0 */
    fpush(c, (double)rdf32(c->r[6]));  /* 006eba1a FLD float ptr [ESI] */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 006eba1c FLD float ptr [ESP + 0x34] */
    {   /* 006eba20 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006eba22 FNSTSW AX */
    {   /* 006eba24 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6eba27u; recomp_jump(c, 0x6eba4cu); return; }  /* 006eba27 JNP 0x6eba4c */
    c->eip = 0x6eba27u; recomp_jump(c, 0x6eba29u); return;
}
__attribute__((noinline)) void fn_006eba29(X86 *RECOMP_CTX c) {
    {   /* 006eba29 INC EDI */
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
    wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));  /* 006eba2a FST float ptr [ESP + 0x40] */
    {   /* 006eba2e INC ECX */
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
    {   /* 006eba2f ADD ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    {   /* 006eba31 CMP ECX,EBP */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6eba33u; recomp_jump(c, 0x6eba18u); return; }  /* 006eba33 JBE 0x6eba18 */
    c->eip = 0x6eba33u; recomp_jump(c, 0x6eba35u); return;
}
__attribute__((noinline)) void fn_006eba35(X86 *RECOMP_CTX c) {
    c->eip = 0x6eba35u; recomp_jump(c, 0x6eba4cu); return;  /* 006eba35 JMP 0x6eba4c */
}
__attribute__((noinline)) void fn_006eba37(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 006eba37 FLD float ptr [ESP + 0x40] */
    c->eip = 0x6eba3bu; recomp_jump(c, 0x6eba0du); return;  /* 006eba3b JMP 0x6eba0d */
}
__attribute__((noinline)) void fn_006eba3d(X86 *RECOMP_CTX c) {
    {   /* 006eba3d INC ECX */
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
    c->eip = 0x6eba3eu; recomp_jump(c, 0x6eba48u); return;  /* 006eba3e JMP 0x6eba48 */
}
__attribute__((noinline)) void fn_006eba40(X86 *RECOMP_CTX c) {
    {   /* 006eba40 ADD ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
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
    c->eip = 0x6eba43u; recomp_jump(c, 0x6eba48u); return;  /* 006eba43 JMP 0x6eba48 */
}
__attribute__((noinline)) void fn_006eba45(X86 *RECOMP_CTX c) {
    {   /* 006eba45 ADD ECX,0x3 */
        uint32_t a_ = c->r[1], b_ = 0x3u;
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
    c->eip = 0x6eba45u; recomp_jump(c, 0x6eba48u); return;
}
__attribute__((noinline)) void fn_006eba48(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x38u));  /* 006eba48 MOV EBX,dword ptr [ESP + 0x38] */
    c->eip = 0x6eba48u; recomp_jump(c, 0x6eba4cu); return;
}
__attribute__((noinline)) void fn_006eba4c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 006eba4c FLD float ptr [ESP + 0x34] */
    c->r[0] = (c->r[4] + 0x1cu);  /* 006eba50 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 006eba54 FSUB float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006eba58 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fxch(c, 1);  /* 006eba59 FXCH ST0,ST1 */
    c->r[0] = c->r[2];  /* 006eba5b MOV EAX,EDX */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[7]);  /* 006eba5d IMUL EDX,EDI */
    {   /* 006eba60 FSUB float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 006eba64 IMUL EAX,ECX */
    {   /* 006eba67 ADD EAX,EBX */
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
    {   /* 006eba69 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 006eba6b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eba6c ADD EDX,EBX */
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
    {   /* 006eba6e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eba6f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 006eba70 MOV ECX,dword ptr [ESP + 0x4c] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 006eba74 MOV dword ptr [ESP + 0x2c],0x0 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 006eba7c MOV dword ptr [ESP + 0x30],0x0 */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 006eba84 MOV dword ptr [ESP + 0x34],0x0 */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 006eba8c MOV dword ptr [ESP + 0x38],0x0 */
    {   /* 006eba94 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eba97 CALL dword ptr [ECX*0x4 + 0xb49f48] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0xb49f48u));
        c->r[4] -= 4; wr32(c->r[4], 0x6eba9eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6eba97u; recomp_jump(c, 0x6eba9eu); return;
}
__attribute__((noinline)) void fn_006eba9e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x54u));  /* 006eba9e MOV EDX,dword ptr [ESP + 0x54] */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 006ebaa2 MOV EAX,dword ptr [ESP + 0x40] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 006ebaa6 MOV dword ptr [EDX],EDI */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 006ebaa8 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 006ebaac ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 006ebaaf MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006ebab1 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006ebab3 MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006ebab7 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 006ebaba MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 006ebabe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ebabf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006ebac0 MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006ebac3 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 006ebac7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 006ebac8 MOV dword ptr [ECX + 0xc],EDX */
    {   /* 006ebacb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006ebacc ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ebacf RET */
}
__attribute__((noinline)) void fn_006ebad0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 006ebad0 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 006ebad4 ADD EAX,0x4 */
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
    c->r[1] = c->r[0];  /* 006ebad7 MOV ECX,EAX */
    c->r[6] = rd32(c->r[1]);  /* 006ebad9 MOV ESI,dword ptr [ECX] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 006ebadb MOV EAX,dword ptr [ESP + 0x28] */
    c->r[2] = c->r[0];  /* 006ebadf MOV EDX,EAX */
    wr32(c->r[2], (uint32_t)(c->r[6]));  /* 006ebae1 MOV dword ptr [EDX],ESI */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 006ebae3 MOV ESI,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[6]));  /* 006ebae6 MOV dword ptr [EDX + 0x4],ESI */
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 006ebae9 MOV ESI,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[6]));  /* 006ebaec MOV dword ptr [EDX + 0x8],ESI */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 006ebaef MOV ECX,dword ptr [ECX + 0xc] */
    {   /* 006ebaf2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 006ebaf3 MOV dword ptr [EDX + 0xc],ECX */
    {   /* 006ebaf6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006ebaf7 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ebafa RET */
}
__attribute__((noinline)) void fn_006ebbe0(X86 *RECOMP_CTX c) {
    {   /* 006ebbe0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ebbe1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006ebbe2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006ebbe6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ebbe7 MOV ESI,ECX */
    {   /* 006ebbe9 CALL 0x7737e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ebbeeu);
        recomp_call(c, 0x7737e0u);
    }
    c->eip = 0x6ebbe9u; recomp_jump(c, 0x6ebbeeu); return;
}
__attribute__((noinline)) void fn_006ebbee(X86 *RECOMP_CTX c) {
    {   /* 006ebbee PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 006ebbef LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006ebbf2 CALL 0x724b70 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ebbf7u);
        recomp_call(c, 0x724b70u);
    }
    c->eip = 0x6ebbf2u; recomp_jump(c, 0x6ebbf7u); return;
}
__attribute__((noinline)) void fn_006ebbf7(X86 *RECOMP_CTX c) {
    {   /* 006ebbf7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ebbf8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ebbf9 RET 0x4 */
}
__attribute__((noinline)) void fn_006ebc20(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae75a5u)) & 0xffu);  /* 006ebc20 MOV CL,byte ptr [0xae75a5] */
    {   /* 006ebc26 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ebc28 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ebc2au; recomp_jump(c, 0x6ebc2du); return; }  /* 006ebc2a JE 0x6ebc2d */
    c->eip = 0x6ebc2au; recomp_jump(c, 0x6ebc2cu); return;
}
__attribute__((noinline)) void fn_006ebc2c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ebc2c RET */
}
__attribute__((noinline)) void fn_006ebc2d(X86 *RECOMP_CTX c) {
    wr32(0xb4a068u, (uint32_t)(c->r[0]));  /* 006ebc2d MOV dword ptr [0xb4a068],EAX */
    wr32(0xb4a188u, (uint32_t)(c->r[0]));  /* 006ebc32 MOV dword ptr [0xb4a188],EAX */
    wr32(0xb4a5a0u, (uint32_t)(c->r[0]));  /* 006ebc37 MOV dword ptr [0xb4a5a0],EAX */
    wr32(0xb4a360u, (uint32_t)(c->r[0]));  /* 006ebc3c MOV dword ptr [0xb4a360],EAX */
    wr32(0xb4a0f8u, (uint32_t)(c->r[0]));  /* 006ebc41 MOV dword ptr [0xb4a0f8],EAX */
    wr8(0xae75a5u, (uint8_t)(0x1u));  /* 006ebc46 MOV byte ptr [0xae75a5],0x1 */
    wr32(0xb49fd8u, (uint32_t)(0x818730u));  /* 006ebc4d MOV dword ptr [0xb49fd8],0x818730 */
    wr32(0xb4a510u, (uint32_t)(0x463110u));  /* 006ebc57 MOV dword ptr [0xb4a510],0x463110 */
    wr32(0xb4a480u, (uint32_t)(0x463110u));  /* 006ebc61 MOV dword ptr [0xb4a480],0x463110 */
    wr32(0xb4a2a8u, (uint32_t)(0x818730u));  /* 006ebc6b MOV dword ptr [0xb4a2a8],0x818730 */
    wr32(0xb4a218u, (uint32_t)(0x463110u));  /* 006ebc75 MOV dword ptr [0xb4a218],0x463110 */
    wr8(0xb4a302u, (uint8_t)(0x14u));  /* 006ebc7f MOV byte ptr [0xb4a302],0x14 */
    wr32(0xb49f48u, (uint32_t)(0x6eb8a0u));  /* 006ebc86 MOV dword ptr [0xb49f48],0x6eb8a0 */
    wr32(0xb4a3f0u, (uint32_t)(0x6eac00u));  /* 006ebc90 MOV dword ptr [0xb4a3f0],0x6eac00 */
    c->r[0] = 0x1u;  /* 006ebc9a MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ebc9f RET */
}
__attribute__((noinline)) void fn_006ebca0(X86 *RECOMP_CTX c) {
    {   /* 006ebca0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ebca1 MOV ESI,ECX */
    {   /* 006ebca3 CALL 0x6eaee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ebca8u);
        recomp_call(c, 0x6eaee0u);
    }
    c->eip = 0x6ebca3u; recomp_jump(c, 0x6ebca8u); return;
}
__attribute__((noinline)) void fn_006ebca8(X86 *RECOMP_CTX c) {
    {   /* 006ebca8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 006ebcaa MOV dword ptr [ESI + 0x14],EAX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 006ebcad MOV dword ptr [ESI + 0x18],EAX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 006ebcb0 MOV dword ptr [ESI + 0x1c],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 006ebcb3 MOV dword ptr [ESI + 0x30],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 006ebcb6 MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 006ebcb9 MOV dword ptr [ESI + 0x38],EAX */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[0]));  /* 006ebcbc MOV dword ptr [ESI + 0x20],EAX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 006ebcbf MOV dword ptr [ESI + 0x24],EAX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 006ebcc2 MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 006ebcc5 MOV dword ptr [ESI + 0x3c],EAX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 006ebcc8 MOV dword ptr [ESI + 0x40],EAX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[0]));  /* 006ebccb MOV dword ptr [ESI + 0x44],EAX */
    wr8((c->r[6] + 0x2cu), (uint8_t)((uint8_t)c->r[0]));  /* 006ebcce MOV byte ptr [ESI + 0x2c],AL */
    wr8((c->r[6] + 0x2du), (uint8_t)((uint8_t)c->r[0]));  /* 006ebcd1 MOV byte ptr [ESI + 0x2d],AL */
    wr8((c->r[6] + 0x2eu), (uint8_t)((uint8_t)c->r[0]));  /* 006ebcd4 MOV byte ptr [ESI + 0x2e],AL */
    c->r[0] = c->r[6];  /* 006ebcd7 MOV EAX,ESI */
    {   /* 006ebcd9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ebcda RET */
}
__attribute__((noinline)) void fn_006ebce0(X86 *RECOMP_CTX c) {
    {   /* 006ebce0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ebce1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ebce2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0x30u);  /* 006ebce3 LEA ESI,dword ptr [ECX + 0x30] */
    c->r[3] = 0x3u;  /* 006ebce6 MOV EBX,0x3 */
    {   /* 006ebceb XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[1];  /* 006ebced LEA ECX,dword ptr [ECX] */
    c->eip = 0x6ebcedu; recomp_jump(c, 0x6ebcf0u); return;
}
__attribute__((noinline)) void fn_006ebcf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006ebcf0 MOV EAX,dword ptr [ESI] */
    {   /* 006ebcf2 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x6ebcf4u; recomp_jump(c, 0x6ebd04u); return; }  /* 006ebcf4 JE 0x6ebd04 */
    c->eip = 0x6ebcf4u; recomp_jump(c, 0x6ebcf6u); return;
}
__attribute__((noinline)) void fn_006ebcf6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xfffffff0u));  /* 006ebcf6 MOV ECX,dword ptr [ESI + -0x10] */
    {   /* 006ebcf9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ebcfa CALL dword ptr [ECX*0x4 + 0xb4a1d0] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0xb4a1d0u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ebd01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ebcfau; recomp_jump(c, 0x6ebd01u); return;
}
__attribute__((noinline)) void fn_006ebd01(X86 *RECOMP_CTX c) {
    {   /* 006ebd01 ADD ESP,0x4 */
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
    c->eip = 0x6ebd01u; recomp_jump(c, 0x6ebd04u); return;
}
__attribute__((noinline)) void fn_006ebd04(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 006ebd04 MOV dword ptr [ESI],EDI */
    wr32((c->r[6] + 0xffffffe4u), (uint32_t)(c->r[7]));  /* 006ebd06 MOV dword ptr [ESI + -0x1c],EDI */
    wr32((c->r[6] + 0xfffffff0u), (uint32_t)(c->r[7]));  /* 006ebd09 MOV dword ptr [ESI + -0x10],EDI */
    {   /* 006ebd0c ADD ESI,0x4 */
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
    {   /* 006ebd0f DEC EBX */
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
    if (!c->eflags_zf) { c->eip = 0x6ebd10u; recomp_jump(c, 0x6ebcf0u); return; }  /* 006ebd10 JNE 0x6ebcf0 */
    c->eip = 0x6ebd10u; recomp_jump(c, 0x6ebd12u); return;
}
__attribute__((noinline)) void fn_006ebd12(X86 *RECOMP_CTX c) {
    {   /* 006ebd12 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ebd13 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ebd14 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ebd15 RET */
}
__attribute__((noinline)) void fn_006ebd20(X86 *RECOMP_CTX c) {
    {   /* 006ebd20 SUB ESP,0x24 */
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
    {   /* 006ebd23 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x30u));  /* 006ebd24 MOV EBX,dword ptr [ESP + 0x30] */
    {   /* 006ebd28 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x30u));  /* 006ebd29 MOV EBP,dword ptr [ESP + 0x30] */
    {   /* 006ebd2d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ebd2e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ebd2f XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = (c->r[3] + 0x14u);  /* 006ebd31 LEA ESI,dword ptr [EBX + 0x14] */
    c->eip = 0x6ebd31u; recomp_jump(c, 0x6ebd34u); return;
}
__attribute__((noinline)) void fn_006ebd34(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006ebd34 MOV EAX,dword ptr [ESI] */
    {   /* 006ebd36 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ebd38u; recomp_jump(c, 0x6ebd40u); return; }  /* 006ebd38 JNE 0x6ebd40 */
    c->eip = 0x6ebd38u; recomp_jump(c, 0x6ebd3au); return;
}
__attribute__((noinline)) void fn_006ebd3a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + c->r[7] * 4u + 0x28u), (uint32_t)(c->r[0]));  /* 006ebd3a MOV dword ptr [ESP + EDI*0x4 + 0x28],EAX */
    c->eip = 0x6ebd3eu; recomp_jump(c, 0x6ebd61u); return;  /* 006ebd3e JMP 0x6ebd61 */
}
__attribute__((noinline)) void fn_006ebd40(X86 *RECOMP_CTX c) {
    {   /* 006ebd40 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + c->r[3] + 0x2cu))) & 0xffu);  /* 006ebd42 MOV CL,byte ptr [EDI + EBX*0x1 + 0x2c] */
    c->r[2] = (c->r[6] + 0x28u);  /* 006ebd46 LEA EDX,dword ptr [ESI + 0x28] */
    {   /* 006ebd49 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 006ebd4a MOV ECX,dword ptr [ESI + 0x1c] */
    {   /* 006ebd4d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ebd4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 006ebd4f MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 006ebd52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ebd53 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ebd54 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ebd55 CALL 0x6e8d30 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ebd5au);
        recomp_call(c, 0x6e8d30u);
    }
    c->eip = 0x6ebd55u; recomp_jump(c, 0x6ebd5au); return;
}
__attribute__((noinline)) void fn_006ebd5a(X86 *RECOMP_CTX c) {
    {   /* 006ebd5a FSTP float ptr [ESP + EDI*0x4 + 0x40] */
        wrf32((c->r[4] + c->r[7] * 4u + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ebd5e ADD ESP,0x18 */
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
    c->eip = 0x6ebd5eu; recomp_jump(c, 0x6ebd61u); return;
}
__attribute__((noinline)) void fn_006ebd61(X86 *RECOMP_CTX c) {
    {   /* 006ebd61 INC EDI */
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
    {   /* 006ebd62 ADD ESI,0x4 */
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
    {   /* 006ebd65 CMP EDI,0x3 */
        uint32_t a_ = c->r[7], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6ebd68u; recomp_jump(c, 0x6ebd34u); return; }  /* 006ebd68 JB 0x6ebd34 */
    c->eip = 0x6ebd68u; recomp_jump(c, 0x6ebd6au); return;
}
__attribute__((noinline)) void fn_006ebd6a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006ebd74 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006ebd78 FLD float ptr [ESP + 0x20] */
    {   /* 006ebd7c FSINCOS */
        double v_ = ST(c, 0);
        fset(c, 0, fx87_exact(c, sin(v_)));
        fpush(c, fx87_exact(c, cos(v_)));
    }
    {   /* 006ebd7e FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ebd82 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006ebd90 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 006ebd94 FLD float ptr [ESP + 0x1c] */
    {   /* 006ebd98 FSINCOS */
        double v_ = ST(c, 0);
        fset(c, 0, fx87_exact(c, sin(v_)));
        fpush(c, fx87_exact(c, cos(v_)));
    }
    {   /* 006ebd9a FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ebd9e FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006ebdac FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 006ebdb0 FLD float ptr [ESP + 0x24] */
    {   /* 006ebdb4 FSINCOS */
        double v_ = ST(c, 0);
        fset(c, 0, fx87_exact(c, sin(v_)));
        fpush(c, fx87_exact(c, cos(v_)));
    }
    {   /* 006ebdb6 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ebdba FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 006ebdbe FLD float ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 006ebdc2 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 006ebdc6 FMUL float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ebdca POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 006ebdcb FLD float ptr [ESP + 0x18] */
    {   /* 006ebdcf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ebdd0 FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ebdd4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 006ebdd5 FLD float ptr [ESP + 0x30] */
    {   /* 006ebdd9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ebdda FMUL ST1 */
    fpush_st(c, 2);  /* 006ebddc FLD ST2 */
    {   /* 006ebdde FMUL float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ebde1 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ebde3 FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ebde5 FMUL float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fxch(c, 1);  /* 006ebde8 FXCH ST0,ST1 */
    {   /* 006ebdea FMUL float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ebdee FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ebdf0 FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 006ebe03 FLD float ptr [ESP + 0x2c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ebe07 FMUL ST1 */
    fpush_st(c, 2);  /* 006ebe09 FLD ST2 */
    {   /* 006ebe0b FMUL float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ebe0e FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ebe10 FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006ebe13 FXCH ST0,ST1 */
    {   /* 006ebe15 FMUL float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fxch(c, 1);  /* 006ebe19 FXCH ST0,ST1 */
    {   /* 006ebe1b FMUL float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ebe1e FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ebe20 FSTP float ptr [EAX + 0xc] */
        wrf32((c->r[0] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ebe23 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ebe26 RET */
}
__attribute__((noinline)) void fn_006ec060(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006ec060 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006ec064 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ec066u; recomp_jump(c, 0x6ec087u); return; }  /* 006ec066 JE 0x6ec087 */
    c->eip = 0x6ec066u; recomp_jump(c, 0x6ec068u); return;
}
__attribute__((noinline)) void fn_006ec068(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 006ec068 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 006ec06b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0xfffffffcu);  /* 006ec06c LEA ESI,dword ptr [EAX + -0x4] */
    {   /* 006ec06f PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec074 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec075 PUSH 0x48 */
        uint32_t v_ = 0x48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec077 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec078 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec07du);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x6ec078u; recomp_jump(c, 0x6ec07du); return;
}
__attribute__((noinline)) void fn_006ec07d(X86 *RECOMP_CTX c) {
    {   /* 006ec07d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec07e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec083u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6ec07eu; recomp_jump(c, 0x6ec083u); return;
}
__attribute__((noinline)) void fn_006ec083(X86 *RECOMP_CTX c) {
    {   /* 006ec083 ADD ESP,0x4 */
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
    {   /* 006ec086 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6ec086u; recomp_jump(c, 0x6ec087u); return;
}
__attribute__((noinline)) void fn_006ec087(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec087 RET */
}
__attribute__((noinline)) void fn_006ec090(X86 *RECOMP_CTX c) {
    {   /* 006ec090 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 006ec091 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 006ec095 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec096 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec097 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = (c->r[3] + 0x30u);  /* 006ec099 LEA ESI,dword ptr [EBX + 0x30] */
    c->r[4] = c->r[4];  /* 006ec09c LEA ESP,dword ptr [ESP] */
    c->eip = 0x6ec09cu; recomp_jump(c, 0x6ec0a0u); return;
}
__attribute__((noinline)) void fn_006ec0a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006ec0a0 MOV EAX,dword ptr [ESI] */
    {   /* 006ec0a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ec0a4u; recomp_jump(c, 0x6ec0bfu); return; }  /* 006ec0a4 JE 0x6ec0bf */
    c->eip = 0x6ec0a4u; recomp_jump(c, 0x6ec0a6u); return;
}
__attribute__((noinline)) void fn_006ec0a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xfffffff0u));  /* 006ec0a6 MOV ECX,dword ptr [ESI + -0x10] */
    {   /* 006ec0a9 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[7] + c->r[3] + 0x2cu))) & 0xffu);  /* 006ec0ab MOV DL,byte ptr [EDI + EBX*0x1 + 0x2c] */
    {   /* 006ec0af PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[6] + 0xffffffe4u));  /* 006ec0b0 MOV EDX,dword ptr [ESI + -0x1c] */
    {   /* 006ec0b3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec0b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec0b5 CALL dword ptr [ECX*0x4 + 0xb4a318] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0xb4a318u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ec0bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ec0b5u; recomp_jump(c, 0x6ec0bcu); return;
}
__attribute__((noinline)) void fn_006ec0bc(X86 *RECOMP_CTX c) {
    {   /* 006ec0bc ADD ESP,0xc */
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
    c->eip = 0x6ec0bcu; recomp_jump(c, 0x6ec0bfu); return;
}
__attribute__((noinline)) void fn_006ec0bf(X86 *RECOMP_CTX c) {
    {   /* 006ec0bf INC EDI */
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
    {   /* 006ec0c0 ADD ESI,0x4 */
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
    {   /* 006ec0c3 CMP EDI,0x3 */
        uint32_t a_ = c->r[7], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6ec0c6u; recomp_jump(c, 0x6ec0a0u); return; }  /* 006ec0c6 JB 0x6ec0a0 */
    c->eip = 0x6ec0c6u; recomp_jump(c, 0x6ec0c8u); return;
}
__attribute__((noinline)) void fn_006ec0c8(X86 *RECOMP_CTX c) {
    {   /* 006ec0c8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ec0c9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ec0ca POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec0cb RET */
}
__attribute__((noinline)) void fn_006ec1d0(X86 *RECOMP_CTX c) {
    {   /* 006ec1d0 SUB ESP,0x8 */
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
    {   /* 006ec1d3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec1d4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec1d5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec1d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 006ec1d7 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 006ec1db CMP dword ptr [EDI + 0xd8],0xa010068 */
        uint32_t ad_ = (c->r[7] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa010068u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 006ec1e5 MOV ESI,ECX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 006ec1e7 MOV dword ptr [ESP + 0x14],ESI */
    c->r[5] = 0x4u;  /* 006ec1eb MOV EBP,0x4 */
    if (!c->eflags_cf) { c->eip = 0x6ec1f0u; recomp_jump(c, 0x6ec210u); return; }  /* 006ec1f0 JAE 0x6ec210 */
    c->eip = 0x6ec1f0u; recomp_jump(c, 0x6ec1f2u); return;
}
__attribute__((noinline)) void fn_006ec1f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006ec1f2 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006ec1f8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 006ec1fa LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 006ec1fe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec1ff PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 006ec200 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 006ec204 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec205 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 006ec206 MOV dword ptr [ESP + 0x30],EBP */
    {   /* 006ec20a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ec20du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ec20au; recomp_jump(c, 0x6ec20du); return;
}
__attribute__((noinline)) void fn_006ec20d(X86 *RECOMP_CTX c) {
    {   /* 006ec20d ADD ESP,0x14 */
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
    c->eip = 0x6ec20du; recomp_jump(c, 0x6ec210u); return;
}
__attribute__((noinline)) void fn_006ec210(X86 *RECOMP_CTX c) {
    {   /* 006ec210 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ec212 ADD ESI,0x14 */
        uint32_t a_ = c->r[6], b_ = 0x14u;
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
    c->eip = 0x6ec215u; recomp_jump(c, 0x6ec220u); return;  /* 006ec215 JMP 0x6ec220 */
}
__attribute__((noinline)) void fn_006ec220(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006ec220 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006ec226 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 006ec228 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 006ec22c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec22d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec22e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec22f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 006ec230 MOV dword ptr [ESP + 0x30],EBP */
    {   /* 006ec234 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ec237u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ec234u; recomp_jump(c, 0x6ec237u); return;
}
__attribute__((noinline)) void fn_006ec237(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006ec237 MOV EAX,dword ptr [ESI] */
    {   /* 006ec239 ADD ESP,0x14 */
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
    {   /* 006ec23c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ec23eu; recomp_jump(c, 0x6ec283u); return; }  /* 006ec23e JBE 0x6ec283 */
    c->eip = 0x6ec23eu; recomp_jump(c, 0x6ec240u); return;
}
__attribute__((noinline)) void fn_006ec240(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006ec240 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006ec246 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 006ec248 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 006ec24c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec24d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 006ec24e LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 006ec252 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec253 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 006ec254 MOV dword ptr [ESP + 0x30],EBP */
    {   /* 006ec258 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ec25bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ec258u; recomp_jump(c, 0x6ec25bu); return;
}
__attribute__((noinline)) void fn_006ec25b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 006ec25b MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 006ec25f MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 006ec263 MOV dword ptr [ESI + 0xc],EAX */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0xb4a2f0u))) & 0xffu);  /* 006ec266 MOV DL,byte ptr [EAX + 0xb4a2f0] */
    wr8((c->r[3] + c->r[1] + 0x2cu), (uint8_t)((uint8_t)c->r[2]));  /* 006ec26c MOV byte ptr [EBX + ECX*0x1 + 0x2c],DL */
    c->r[2] = rd32(c->r[6]);  /* 006ec270 MOV EDX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[0] * 4u + 0xb49f90u));  /* 006ec272 MOV EAX,dword ptr [EAX*0x4 + 0xb49f90] */
    {   /* 006ec279 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec27a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec27b CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x6ec27du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ec27bu; recomp_jump(c, 0x6ec27du); return;
}
__attribute__((noinline)) void fn_006ec27d(X86 *RECOMP_CTX c) {
    {   /* 006ec27d ADD ESP,0x1c */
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
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 006ec280 MOV dword ptr [ESI + 0x1c],EAX */
    c->eip = 0x6ec280u; recomp_jump(c, 0x6ec283u); return;
}
__attribute__((noinline)) void fn_006ec283(X86 *RECOMP_CTX c) {
    {   /* 006ec283 INC EBX */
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
    {   /* 006ec284 ADD ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 006ec286 CMP EBX,0x3 */
        uint32_t a_ = c->r[3], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6ec289u; recomp_jump(c, 0x6ec220u); return; }  /* 006ec289 JB 0x6ec220 */
    c->eip = 0x6ec289u; recomp_jump(c, 0x6ec28bu); return;
}
__attribute__((noinline)) void fn_006ec28b(X86 *RECOMP_CTX c) {
    {   /* 006ec28b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ec28c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ec28d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006ec28e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ec28f ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ec292 RET 0x4 */
}
__attribute__((noinline)) void fn_006ec330(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ec330 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ec336 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec338 PUSH 0x986e2b */
        uint32_t v_ = 0x986e2bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec33d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ec33e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ec345 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec346 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec347 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 006ec348 MOV ESI,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[6] + c->r[6] * 8u);  /* 006ec34c LEA EAX,dword ptr [ESI + ESI*0x8] */
    c->r[1] = (c->r[0] * 8u + 0x4u);  /* 006ec34f LEA ECX,dword ptr [EAX*0x8 + 0x4] */
    {   /* 006ec356 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec357 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec358 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec35du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ec358u; recomp_jump(c, 0x6ec35du); return;
}
__attribute__((noinline)) void fn_006ec35d(X86 *RECOMP_CTX c) {
    {   /* 006ec35d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006ec360 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006ec364 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006ec366 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ec36eu; recomp_jump(c, 0x6ec38cu); return; }  /* 006ec36e JE 0x6ec38c */
    c->eip = 0x6ec36eu; recomp_jump(c, 0x6ec370u); return;
}
__attribute__((noinline)) void fn_006ec370(X86 *RECOMP_CTX c) {
    {   /* 006ec370 PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec375 PUSH 0x6ebca0 */
        uint32_t v_ = 0x6ebca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec37a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x4u);  /* 006ec37b LEA EDI,dword ptr [EAX + 0x4] */
    {   /* 006ec37e PUSH 0x48 */
        uint32_t v_ = 0x48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec380 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 006ec381 MOV dword ptr [EAX],ESI */
    {   /* 006ec383 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec388u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6ec383u; recomp_jump(c, 0x6ec388u); return;
}
__attribute__((noinline)) void fn_006ec388(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[7];  /* 006ec388 MOV EBP,EDI */
    c->eip = 0x6ec38au; recomp_jump(c, 0x6ec38eu); return;  /* 006ec38a JMP 0x6ec38e */
}
__attribute__((noinline)) void fn_006ec38c(X86 *RECOMP_CTX c) {
    {   /* 006ec38c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ec38cu; recomp_jump(c, 0x6ec38eu); return;
}
__attribute__((noinline)) void fn_006ec38e(X86 *RECOMP_CTX c) {
    {   /* 006ec38e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006ec390 MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ec398u; recomp_jump(c, 0x6ec3aeu); return; }  /* 006ec398 JBE 0x6ec3ae */
    c->eip = 0x6ec398u; recomp_jump(c, 0x6ec39au); return;
}
__attribute__((noinline)) void fn_006ec39a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006ec39a MOV EBX,dword ptr [ESP + 0x20] */
    c->r[7] = c->r[5];  /* 006ec39e MOV EDI,EBP */
    c->eip = 0x6ec39eu; recomp_jump(c, 0x6ec3a0u); return;
}
__attribute__((noinline)) void fn_006ec3a0(X86 *RECOMP_CTX c) {
    {   /* 006ec3a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006ec3a1 MOV ECX,EDI */
    {   /* 006ec3a3 CALL 0x6ec1d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec3a8u);
        recomp_call(c, 0x6ec1d0u);
    }
    c->eip = 0x6ec3a3u; recomp_jump(c, 0x6ec3a8u); return;
}
__attribute__((noinline)) void fn_006ec3a8(X86 *RECOMP_CTX c) {
    {   /* 006ec3a8 ADD EDI,0x48 */
        uint32_t a_ = c->r[7], b_ = 0x48u;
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
    {   /* 006ec3ab DEC ESI */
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
    if (!c->eflags_zf) { c->eip = 0x6ec3acu; recomp_jump(c, 0x6ec3a0u); return; }  /* 006ec3ac JNE 0x6ec3a0 */
    c->eip = 0x6ec3acu; recomp_jump(c, 0x6ec3aeu); return;
}
__attribute__((noinline)) void fn_006ec3ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006ec3ae MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006ec3b2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ec3b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006ec3b4 MOV EAX,EBP */
    {   /* 006ec3b6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ec3b7 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ec3be POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ec3bf ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec3c2 RET */
}
__attribute__((noinline)) void fn_006ec400(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae7610u)) & 0xffu);  /* 006ec400 MOV CL,byte ptr [0xae7610] */
    {   /* 006ec406 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ec408 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ec40au; recomp_jump(c, 0x6ec40du); return; }  /* 006ec40a JE 0x6ec40d */
    c->eip = 0x6ec40au; recomp_jump(c, 0x6ec40cu); return;
}
__attribute__((noinline)) void fn_006ec40c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec40c RET */
}
__attribute__((noinline)) void fn_006ec40d(X86 *RECOMP_CTX c) {
    wr32(0xb4a060u, (uint32_t)(c->r[0]));  /* 006ec40d MOV dword ptr [0xb4a060],EAX */
    wr32(0xb4a180u, (uint32_t)(c->r[0]));  /* 006ec412 MOV dword ptr [0xb4a180],EAX */
    wr32(0xb4a598u, (uint32_t)(c->r[0]));  /* 006ec417 MOV dword ptr [0xb4a598],EAX */
    wr8(0xae7610u, (uint8_t)(0x1u));  /* 006ec41c MOV byte ptr [0xae7610],0x1 */
    wr32(0xb49fd0u, (uint32_t)(0x6ec330u));  /* 006ec423 MOV dword ptr [0xb49fd0],0x6ec330 */
    wr32(0xb4a508u, (uint32_t)(0x6ec3d0u));  /* 006ec42d MOV dword ptr [0xb4a508],0x6ec3d0 */
    wr32(0xb4a478u, (uint32_t)(0x6ebf10u));  /* 006ec437 MOV dword ptr [0xb4a478],0x6ebf10 */
    wr32(0xb4a2a0u, (uint32_t)(0x6ebfe0u));  /* 006ec441 MOV dword ptr [0xb4a2a0],0x6ebfe0 */
    wr32(0xb4a210u, (uint32_t)(0x6ec060u));  /* 006ec44b MOV dword ptr [0xb4a210],0x6ec060 */
    wr8(0xb4a300u, (uint8_t)(0x48u));  /* 006ec455 MOV byte ptr [0xb4a300],0x48 */
    wr32(0xb49f40u, (uint32_t)(0x6ebd20u));  /* 006ec45c MOV dword ptr [0xb49f40],0x6ebd20 */
    wr32(0xb4a3e8u, (uint32_t)(0x6ebe30u));  /* 006ec466 MOV dword ptr [0xb4a3e8],0x6ebe30 */
    wr32(0xb4a358u, (uint32_t)(0x6ec090u));  /* 006ec470 MOV dword ptr [0xb4a358],0x6ec090 */
    wr32(0xb4a0f0u, (uint32_t)(0x6ec0d0u));  /* 006ec47a MOV dword ptr [0xb4a0f0],0x6ec0d0 */
    c->r[0] = 0x1u;  /* 006ec484 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec489 RET */
}
__attribute__((noinline)) void fn_006ec490(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 006ec490 MOV EAX,ECX */
    {   /* 006ec492 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 006ec494 MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006ec497 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 006ec49a MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 006ec49d MOV dword ptr [EAX + 0x10],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec4a0 RET */
}
__attribute__((noinline)) void fn_006ec4e0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006ec4e0 FLD float ptr [0x9eb4e0] */
    {   /* 006ec4e6 SUB ESP,0x30 */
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
    {   /* 006ec4e9 FSUB float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ec4ed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 006ec4ee MOV ECX,dword ptr [ESP + 0x3c] */
    c->r[0] = (c->r[4] + 0x4u);  /* 006ec4f2 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 006ec4f6 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ec4f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec4fa ADD ECX,0x4 */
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
    {   /* 006ec4fd CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec502u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6ec4fdu; recomp_jump(c, 0x6ec502u); return;
}
__attribute__((noinline)) void fn_006ec502(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 006ec502 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 006ec506 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 006ec507 MOV ECX,dword ptr [ESP + 0x40] */
    c->r[2] = (c->r[4] + 0x14u);  /* 006ec50b LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 006ec50f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec510 ADD ECX,0x4 */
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
    {   /* 006ec513 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec518u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6ec513u; recomp_jump(c, 0x6ec518u); return;
}
__attribute__((noinline)) void fn_006ec518(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[4];  /* 006ec518 LEA EAX,dword ptr [ESP] */
    {   /* 006ec51b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 006ec51c LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 006ec520 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 006ec521 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 006ec525 CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec52au);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6ec525u; recomp_jump(c, 0x6ec52au); return;
}
__attribute__((noinline)) void fn_006ec52a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006ec52a MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 006ec52c MOV EDX,dword ptr [ESP + 0x40] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 006ec530 MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006ec532 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006ec535 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 006ec538 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 006ec53b MOV dword ptr [EDX + 0x8],ECX */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 006ec53e MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[0]));  /* 006ec541 MOV dword ptr [EDX + 0xc],EAX */
    {   /* 006ec544 ADD ESP,0x30 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec547 RET */
}
__attribute__((noinline)) void fn_006ec5d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006ec5d0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006ec5d4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ec5d6u; recomp_jump(c, 0x6ec5f7u); return; }  /* 006ec5d6 JE 0x6ec5f7 */
    c->eip = 0x6ec5d6u; recomp_jump(c, 0x6ec5d8u); return;
}
__attribute__((noinline)) void fn_006ec5d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 006ec5d8 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 006ec5db PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0xfffffffcu);  /* 006ec5dc LEA ESI,dword ptr [EAX + -0x4] */
    {   /* 006ec5df PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec5e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec5e5 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec5e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec5e8 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec5edu);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x6ec5e8u; recomp_jump(c, 0x6ec5edu); return;
}
__attribute__((noinline)) void fn_006ec5ed(X86 *RECOMP_CTX c) {
    {   /* 006ec5ed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec5ee CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec5f3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6ec5eeu; recomp_jump(c, 0x6ec5f3u); return;
}
__attribute__((noinline)) void fn_006ec5f3(X86 *RECOMP_CTX c) {
    {   /* 006ec5f3 ADD ESP,0x4 */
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
    {   /* 006ec5f6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6ec5f6u; recomp_jump(c, 0x6ec5f7u); return;
}
__attribute__((noinline)) void fn_006ec5f7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec5f7 RET */
}
__attribute__((noinline)) void fn_006ec7a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ec7a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ec7a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec7a8 PUSH 0x986e8b */
        uint32_t v_ = 0x986e8bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec7ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ec7ae MOV dword ptr FS:[0x0],ESP */
    {   /* 006ec7b5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec7b6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec7b7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 006ec7b8 MOV ESI,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[6] + c->r[6] * 4u);  /* 006ec7bc LEA EAX,dword ptr [ESI + ESI*0x4] */
    c->r[1] = (c->r[0] * 4u + 0x4u);  /* 006ec7bf LEA ECX,dword ptr [EAX*0x4 + 0x4] */
    {   /* 006ec7c6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec7c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec7c8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec7cdu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ec7c8u; recomp_jump(c, 0x6ec7cdu); return;
}
__attribute__((noinline)) void fn_006ec7cd(X86 *RECOMP_CTX c) {
    {   /* 006ec7cd ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006ec7d0 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006ec7d4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006ec7d6 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ec7deu; recomp_jump(c, 0x6ec7fcu); return; }  /* 006ec7de JE 0x6ec7fc */
    c->eip = 0x6ec7deu; recomp_jump(c, 0x6ec7e0u); return;
}
__attribute__((noinline)) void fn_006ec7e0(X86 *RECOMP_CTX c) {
    {   /* 006ec7e0 PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec7e5 PUSH 0x6ef560 */
        uint32_t v_ = 0x6ef560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec7ea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x4u);  /* 006ec7eb LEA EDI,dword ptr [EAX + 0x4] */
    {   /* 006ec7ee PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec7f0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 006ec7f1 MOV dword ptr [EAX],ESI */
    {   /* 006ec7f3 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec7f8u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6ec7f3u; recomp_jump(c, 0x6ec7f8u); return;
}
__attribute__((noinline)) void fn_006ec7f8(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[7];  /* 006ec7f8 MOV EBP,EDI */
    c->eip = 0x6ec7fau; recomp_jump(c, 0x6ec7feu); return;  /* 006ec7fa JMP 0x6ec7fe */
}
__attribute__((noinline)) void fn_006ec7fc(X86 *RECOMP_CTX c) {
    {   /* 006ec7fc XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ec7fcu; recomp_jump(c, 0x6ec7feu); return;
}
__attribute__((noinline)) void fn_006ec7fe(X86 *RECOMP_CTX c) {
    {   /* 006ec7fe TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006ec800 MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ec808u; recomp_jump(c, 0x6ec81eu); return; }  /* 006ec808 JBE 0x6ec81e */
    c->eip = 0x6ec808u; recomp_jump(c, 0x6ec80au); return;
}
__attribute__((noinline)) void fn_006ec80a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006ec80a MOV EBX,dword ptr [ESP + 0x20] */
    c->r[7] = c->r[5];  /* 006ec80e MOV EDI,EBP */
    c->eip = 0x6ec80eu; recomp_jump(c, 0x6ec810u); return;
}
__attribute__((noinline)) void fn_006ec810(X86 *RECOMP_CTX c) {
    {   /* 006ec810 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006ec811 MOV ECX,EDI */
    {   /* 006ec813 CALL 0x6ebbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec818u);
        recomp_call(c, 0x6ebbe0u);
    }
    c->eip = 0x6ec813u; recomp_jump(c, 0x6ec818u); return;
}
__attribute__((noinline)) void fn_006ec818(X86 *RECOMP_CTX c) {
    {   /* 006ec818 ADD EDI,0x14 */
        uint32_t a_ = c->r[7], b_ = 0x14u;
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
    {   /* 006ec81b DEC ESI */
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
    if (!c->eflags_zf) { c->eip = 0x6ec81cu; recomp_jump(c, 0x6ec810u); return; }  /* 006ec81c JNE 0x6ec810 */
    c->eip = 0x6ec81cu; recomp_jump(c, 0x6ec81eu); return;
}
__attribute__((noinline)) void fn_006ec81e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006ec81e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006ec822 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ec823 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006ec824 MOV EAX,EBP */
    {   /* 006ec826 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ec827 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ec82e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ec82f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec832 RET */
}
__attribute__((noinline)) void fn_006ec870(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae766cu)) & 0xffu);  /* 006ec870 MOV CL,byte ptr [0xae766c] */
    {   /* 006ec876 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ec878 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ec87au; recomp_jump(c, 0x6ec87du); return; }  /* 006ec87a JE 0x6ec87d */
    c->eip = 0x6ec87au; recomp_jump(c, 0x6ec87cu); return;
}
__attribute__((noinline)) void fn_006ec87c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec87c RET */
}
__attribute__((noinline)) void fn_006ec87d(X86 *RECOMP_CTX c) {
    wr32(0xb4a06cu, (uint32_t)(c->r[0]));  /* 006ec87d MOV dword ptr [0xb4a06c],EAX */
    wr32(0xb4a18cu, (uint32_t)(c->r[0]));  /* 006ec882 MOV dword ptr [0xb4a18c],EAX */
    wr32(0xb4a5a4u, (uint32_t)(c->r[0]));  /* 006ec887 MOV dword ptr [0xb4a5a4],EAX */
    wr32(0xb4a364u, (uint32_t)(c->r[0]));  /* 006ec88c MOV dword ptr [0xb4a364],EAX */
    wr8(0xae766cu, (uint8_t)(0x1u));  /* 006ec891 MOV byte ptr [0xae766c],0x1 */
    wr32(0xb49fdcu, (uint32_t)(0x6ec7a0u));  /* 006ec898 MOV dword ptr [0xb49fdc],0x6ec7a0 */
    wr32(0xb4a514u, (uint32_t)(0x6ec840u));  /* 006ec8a2 MOV dword ptr [0xb4a514],0x6ec840 */
    wr32(0xb4a484u, (uint32_t)(0x6ec4b0u));  /* 006ec8ac MOV dword ptr [0xb4a484],0x6ec4b0 */
    wr32(0xb4a2acu, (uint32_t)(0x6ec550u));  /* 006ec8b6 MOV dword ptr [0xb4a2ac],0x6ec550 */
    wr32(0xb4a21cu, (uint32_t)(0x6ec5d0u));  /* 006ec8c0 MOV dword ptr [0xb4a21c],0x6ec5d0 */
    wr8(0xb4a303u, (uint8_t)(0x14u));  /* 006ec8ca MOV byte ptr [0xb4a303],0x14 */
    wr32(0xb49f4cu, (uint32_t)(0x6ec4e0u));  /* 006ec8d1 MOV dword ptr [0xb49f4c],0x6ec4e0 */
    wr32(0xb4a3f4u, (uint32_t)(0x6f0180u));  /* 006ec8db MOV dword ptr [0xb4a3f4],0x6f0180 */
    wr32(0xb4a0fcu, (uint32_t)(0x6ec600u));  /* 006ec8e5 MOV dword ptr [0xb4a0fc],0x6ec600 */
    c->r[0] = 0x1u;  /* 006ec8ef MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec8f4 RET */
}
__attribute__((noinline)) void fn_006ec900(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006ec900 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006ec904 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 006ec907 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 006ec90b MOV EAX,dword ptr [EDX + 0x4] */
    {   /* 006ec90e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[0];  /* 006ec90f MOV EDX,EAX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 006ec911 MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006ec915 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 006ec919 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ec91a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 006ec91b MOV dword ptr [ESP + 0x18],ECX */
    {   /* 006ec91f CALL 0x773840 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ec924u);
        recomp_call(c, 0x773840u);
    }
    c->eip = 0x6ec91fu; recomp_jump(c, 0x6ec924u); return;
}
__attribute__((noinline)) void fn_006ec924(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 006ec924 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 006ec928 FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ec92a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ec92d RET */
}
__attribute__((noinline)) void fn_006ecb20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ecb20 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ecb26 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecb28 PUSH 0x986eeb */
        uint32_t v_ = 0x986eebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecb2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ecb2e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ecb35 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecb36 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecb37 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecb38 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 006ecb39 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[7] * 8u + 0x4u);  /* 006ecb3d LEA EAX,dword ptr [EDI*0x8 + 0x4] */
    {   /* 006ecb44 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecb45 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ecb4au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ecb45u; recomp_jump(c, 0x6ecb4au); return;
}
__attribute__((noinline)) void fn_006ecb4a(X86 *RECOMP_CTX c) {
    {   /* 006ecb4a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006ecb4d MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006ecb51 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006ecb53 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ecb5bu; recomp_jump(c, 0x6ecb79u); return; }  /* 006ecb5b JE 0x6ecb79 */
    c->eip = 0x6ecb5bu; recomp_jump(c, 0x6ecb5du); return;
}
__attribute__((noinline)) void fn_006ecb5d(X86 *RECOMP_CTX c) {
    {   /* 006ecb5d PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecb62 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecb67 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x4u);  /* 006ecb68 LEA ESI,dword ptr [EAX + 0x4] */
    {   /* 006ecb6b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecb6d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 006ecb6e MOV dword ptr [EAX],EDI */
    {   /* 006ecb70 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6ecb75u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6ecb70u; recomp_jump(c, 0x6ecb75u); return;
}
__attribute__((noinline)) void fn_006ecb75(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[6];  /* 006ecb75 MOV EBP,ESI */
    c->eip = 0x6ecb77u; recomp_jump(c, 0x6ecb7bu); return;  /* 006ecb77 JMP 0x6ecb7b */
}
__attribute__((noinline)) void fn_006ecb79(X86 *RECOMP_CTX c) {
    {   /* 006ecb79 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ecb79u; recomp_jump(c, 0x6ecb7bu); return;
}
__attribute__((noinline)) void fn_006ecb7b(X86 *RECOMP_CTX c) {
    {   /* 006ecb7b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006ecb7d MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ecb85u; recomp_jump(c, 0x6ecb9eu); return; }  /* 006ecb85 JBE 0x6ecb9e */
    c->eip = 0x6ecb85u; recomp_jump(c, 0x6ecb87u); return;
}
__attribute__((noinline)) void fn_006ecb87(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006ecb87 MOV EBX,dword ptr [ESP + 0x20] */
    c->r[6] = c->r[5];  /* 006ecb8b MOV ESI,EBP */
    c->r[1] = c->r[1];  /* 006ecb8d LEA ECX,dword ptr [ECX] */
    c->eip = 0x6ecb8du; recomp_jump(c, 0x6ecb90u); return;
}
__attribute__((noinline)) void fn_006ecb90(X86 *RECOMP_CTX c) {
    {   /* 006ecb90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ecb91 MOV ECX,ESI */
    {   /* 006ecb93 CALL 0x6e9050 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ecb98u);
        recomp_call(c, 0x6e9050u);
    }
    c->eip = 0x6ecb93u; recomp_jump(c, 0x6ecb98u); return;
}
__attribute__((noinline)) void fn_006ecb98(X86 *RECOMP_CTX c) {
    {   /* 006ecb98 ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 006ecb9b DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6ecb9cu; recomp_jump(c, 0x6ecb90u); return; }  /* 006ecb9c JNE 0x6ecb90 */
    c->eip = 0x6ecb9cu; recomp_jump(c, 0x6ecb9eu); return;
}
__attribute__((noinline)) void fn_006ecb9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006ecb9e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006ecba2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ecba3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006ecba4 MOV EAX,EBP */
    {   /* 006ecba6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ecba7 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ecbae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ecbaf ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ecbb2 RET */
}
__attribute__((noinline)) void fn_006ecbc0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae76c8u)) & 0xffu);  /* 006ecbc0 MOV CL,byte ptr [0xae76c8] */
    {   /* 006ecbc6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ecbc8 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ecbcau; recomp_jump(c, 0x6ecbcdu); return; }  /* 006ecbca JE 0x6ecbcd */
    c->eip = 0x6ecbcau; recomp_jump(c, 0x6ecbccu); return;
}
__attribute__((noinline)) void fn_006ecbcc(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ecbcc RET */
}
__attribute__((noinline)) void fn_006ecbcd(X86 *RECOMP_CTX c) {
    wr32(0xb4a024u, (uint32_t)(c->r[0]));  /* 006ecbcd MOV dword ptr [0xb4a024],EAX */
    wr32(0xb4a144u, (uint32_t)(c->r[0]));  /* 006ecbd2 MOV dword ptr [0xb4a144],EAX */
    wr32(0xb4a55cu, (uint32_t)(c->r[0]));  /* 006ecbd7 MOV dword ptr [0xb4a55c],EAX */
    wr8(0xae76c8u, (uint8_t)(0x1u));  /* 006ecbdc MOV byte ptr [0xae76c8],0x1 */
    wr32(0xb49f94u, (uint32_t)(0x6ecb20u));  /* 006ecbe3 MOV dword ptr [0xb49f94],0x6ecb20 */
    wr32(0xb4a4ccu, (uint32_t)(0x6efc40u));  /* 006ecbed MOV dword ptr [0xb4a4cc],0x6efc40 */
    wr32(0xb4a43cu, (uint32_t)(0x6ef960u));  /* 006ecbf7 MOV dword ptr [0xb4a43c],0x6ef960 */
    wr32(0xb4a264u, (uint32_t)(0x6ec930u));  /* 006ecc01 MOV dword ptr [0xb4a264],0x6ec930 */
    wr32(0xb4a1d4u, (uint32_t)(0x6efa00u));  /* 006ecc0b MOV dword ptr [0xb4a1d4],0x6efa00 */
    wr8(0xb4a2f1u, (uint8_t)(0x8u));  /* 006ecc15 MOV byte ptr [0xb4a2f1],0x8 */
    wr32(0xb49f04u, (uint32_t)(0x6ec900u));  /* 006ecc1c MOV dword ptr [0xb49f04],0x6ec900 */
    wr32(0xb4a3acu, (uint32_t)(0x6ef920u));  /* 006ecc26 MOV dword ptr [0xb4a3ac],0x6ef920 */
    wr32(0xb4a31cu, (uint32_t)(0x463110u));  /* 006ecc30 MOV dword ptr [0xb4a31c],0x463110 */
    wr32(0xb4a0b4u, (uint32_t)(0x6ec9b0u));  /* 006ecc3a MOV dword ptr [0xb4a0b4],0x6ec9b0 */
    c->r[0] = 0x1u;  /* 006ecc44 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ecc49 RET */
}
__attribute__((noinline)) void fn_006ecc80(X86 *RECOMP_CTX c) {
    {   /* 006ecc80 SUB ESP,0x24 */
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
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006ecc83 FLD float ptr [0x9eb4e0] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 006ecc89 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 006ecc8d FSUB float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 006ecc91 FLD ST0 */
    {   /* 006ecc93 FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 006ecc96 FLD ST1 */
    {   /* 006ecc98 FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ecc9b FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006ecc9f FXCH ST0,ST1 */
    {   /* 006ecca1 FMUL float ptr [EAX + 0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 006ecca4 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 006ecca8 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006eccba FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 006eccc5 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 006eccc9 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 006ecccd FADD ST1 */
    {   /* 006ecccf FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(c->r[4]);  /* 006eccd2 MOV ECX,dword ptr [ESP] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006eccd5 MOV dword ptr [EAX],ECX */
    fdrop(c);  /* 006eccd7 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006ecce1 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006ecce5 MOV EDX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 006ecce9 FLD float ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006ecced MOV dword ptr [EAX + 0x4],EDX */
    {   /* 006eccf0 FADD float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006eccf4 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006eccf8 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006eccfc MOV dword ptr [EAX + 0x8],ECX */
    {   /* 006eccff ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ecd02 RET */
}
__attribute__((noinline)) void fn_006ecd10(X86 *RECOMP_CTX c) {
    {   /* 006ecd10 SUB ESP,0xc */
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
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006ecd13 MOV ECX,dword ptr [ESP + 0x18] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 006ecd17 FLD float ptr [ECX + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006ecd1a MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 006ecd1e FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ecd21 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 006ecd24 FLD float ptr [ECX + 0x8] */
    {   /* 006ecd27 FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ecd2a FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006ecd2e MOV EDX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 006ecd32 FLD float ptr [ECX + 0xc] */
    c->r[1] = rd32(c->r[4]);  /* 006ecd35 MOV ECX,dword ptr [ESP] */
    {   /* 006ecd38 FSUB float ptr [EAX + 0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006ecd3b MOV EAX,dword ptr [ESP + 0x1c] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006ecd3f MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006ecd41 MOV dword ptr [EAX + 0x4],EDX */
    {   /* 006ecd44 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006ecd48 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006ecd4c MOV dword ptr [EAX + 0x8],ECX */
    {   /* 006ecd4f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ecd52 RET */
}
__attribute__((noinline)) void fn_006ecf70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ecf70 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ecf76 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecf78 PUSH 0x986f4b */
        uint32_t v_ = 0x986f4bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecf7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ecf7e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ecf85 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecf86 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecf87 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecf88 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 006ecf89 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[0] = c->r[7];  /* 006ecf8d MOV EAX,EDI */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 006ecf8f SHL EAX,0x4 */
    {   /* 006ecf92 ADD EAX,0x4 */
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
    {   /* 006ecf95 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecf96 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ecf9bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ecf96u; recomp_jump(c, 0x6ecf9bu); return;
}
__attribute__((noinline)) void fn_006ecf9b(X86 *RECOMP_CTX c) {
    {   /* 006ecf9b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006ecf9e MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006ecfa2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006ecfa4 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ecfacu; recomp_jump(c, 0x6ecfcau); return; }  /* 006ecfac JE 0x6ecfca */
    c->eip = 0x6ecfacu; recomp_jump(c, 0x6ecfaeu); return;
}
__attribute__((noinline)) void fn_006ecfae(X86 *RECOMP_CTX c) {
    {   /* 006ecfae PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecfb3 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecfb8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x4u);  /* 006ecfb9 LEA ESI,dword ptr [EAX + 0x4] */
    {   /* 006ecfbc PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ecfbe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 006ecfbf MOV dword ptr [EAX],EDI */
    {   /* 006ecfc1 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6ecfc6u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6ecfc1u; recomp_jump(c, 0x6ecfc6u); return;
}
__attribute__((noinline)) void fn_006ecfc6(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[6];  /* 006ecfc6 MOV EBP,ESI */
    c->eip = 0x6ecfc8u; recomp_jump(c, 0x6ecfccu); return;  /* 006ecfc8 JMP 0x6ecfcc */
}
__attribute__((noinline)) void fn_006ecfca(X86 *RECOMP_CTX c) {
    {   /* 006ecfca XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ecfcau; recomp_jump(c, 0x6ecfccu); return;
}
__attribute__((noinline)) void fn_006ecfcc(X86 *RECOMP_CTX c) {
    {   /* 006ecfcc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006ecfce MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ecfd6u; recomp_jump(c, 0x6ecfeeu); return; }  /* 006ecfd6 JBE 0x6ecfee */
    c->eip = 0x6ecfd6u; recomp_jump(c, 0x6ecfd8u); return;
}
__attribute__((noinline)) void fn_006ecfd8(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006ecfd8 MOV EBX,dword ptr [ESP + 0x20] */
    c->r[6] = c->r[5];  /* 006ecfdc MOV ESI,EBP */
    c->r[7] = c->r[7];  /* 006ecfde MOV EDI,EDI */
    c->eip = 0x6ecfdeu; recomp_jump(c, 0x6ecfe0u); return;
}
__attribute__((noinline)) void fn_006ecfe0(X86 *RECOMP_CTX c) {
    {   /* 006ecfe0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ecfe1 MOV ECX,ESI */
    {   /* 006ecfe3 CALL 0x6e9bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ecfe8u);
        recomp_call(c, 0x6e9bb0u);
    }
    c->eip = 0x6ecfe3u; recomp_jump(c, 0x6ecfe8u); return;
}
__attribute__((noinline)) void fn_006ecfe8(X86 *RECOMP_CTX c) {
    {   /* 006ecfe8 ADD ESI,0x10 */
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
    {   /* 006ecfeb DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6ecfecu; recomp_jump(c, 0x6ecfe0u); return; }  /* 006ecfec JNE 0x6ecfe0 */
    c->eip = 0x6ecfecu; recomp_jump(c, 0x6ecfeeu); return;
}
__attribute__((noinline)) void fn_006ecfee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006ecfee MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006ecff2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ecff3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006ecff4 MOV EAX,EBP */
    {   /* 006ecff6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ecff7 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ecffe POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ecfff ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ed002 RET */
}
__attribute__((noinline)) void fn_006ed010(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006ed010 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006ed014 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 006ed018 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[1] + c->r[0] * 2u);  /* 006ed01b LEA EAX,dword ptr [ECX + EAX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 006ed01e SHL EAX,0x2 */
    wr32((c->r[0] + 0xb4a020u), (uint32_t)(0x8155c0u));  /* 006ed021 MOV dword ptr [EAX + 0xb4a020],0x8155c0 */
    wr32((c->r[0] + 0xb49f00u), (uint32_t)(0x6ecc80u));  /* 006ed02b MOV dword ptr [EAX + 0xb49f00],0x6ecc80 */
    wr32((c->r[0] + 0xb4a140u), (uint32_t)(0x6ecd10u));  /* 006ed035 MOV dword ptr [EAX + 0xb4a140],0x6ecd10 */
    wr32((c->r[0] + 0xb4a558u), (uint32_t)(0x6e9610u));  /* 006ed03f MOV dword ptr [EAX + 0xb4a558],0x6e9610 */
    wr32((c->r[0] + 0xb4a3a8u), (uint32_t)(0x6efd00u));  /* 006ed049 MOV dword ptr [EAX + 0xb4a3a8],0x6efd00 */
    wr32((c->r[0] + 0xb4a318u), (uint32_t)(0x463110u));  /* 006ed053 MOV dword ptr [EAX + 0xb4a318],0x463110 */
    wr32((c->r[0] + 0xb4a0b0u), (uint32_t)(0x6ecde0u));  /* 006ed05d MOV dword ptr [EAX + 0xb4a0b0],0x6ecde0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ed067 RET */
}
__attribute__((noinline)) void fn_006ed070(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae7724u)) & 0xffu);  /* 006ed070 MOV AL,byte ptr [0xae7724] */
    {   /* 006ed075 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ed077u; recomp_jump(c, 0x6ed07cu); return; }  /* 006ed077 JE 0x6ed07c */
    c->eip = 0x6ed077u; recomp_jump(c, 0x6ed079u); return;
}
__attribute__((noinline)) void fn_006ed079(X86 *RECOMP_CTX c) {
    {   /* 006ed079 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ed07b RET */
}
__attribute__((noinline)) void fn_006ed07c(X86 *RECOMP_CTX c) {
    {   /* 006ed07c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed07e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0xae7724u, (uint8_t)(0x1u));  /* 006ed080 MOV byte ptr [0xae7724],0x1 */
    wr32(0xb49facu, (uint32_t)(0x6ecf70u));  /* 006ed087 MOV dword ptr [0xb49fac],0x6ecf70 */
    wr32(0xb4a4e4u, (uint32_t)(0x6f0090u));  /* 006ed091 MOV dword ptr [0xb4a4e4],0x6f0090 */
    wr32(0xb4a454u, (uint32_t)(0x6ecc50u));  /* 006ed09b MOV dword ptr [0xb4a454],0x6ecc50 */
    wr32(0xb4a27cu, (uint32_t)(0x6ecd60u));  /* 006ed0a5 MOV dword ptr [0xb4a27c],0x6ecd60 */
    wr32(0xb4a1ecu, (uint32_t)(0x6efe30u));  /* 006ed0af MOV dword ptr [0xb4a1ec],0x6efe30 */
    wr8(0xb4a2f7u, (uint8_t)(0x10u));  /* 006ed0b9 MOV byte ptr [0xb4a2f7],0x10 */
    {   /* 006ed0c0 CALL 0x6ed010 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ed0c5u);
        recomp_call(c, 0x6ed010u);
    }
    c->eip = 0x6ed0c0u; recomp_jump(c, 0x6ed0c5u); return;
}
__attribute__((noinline)) void fn_006ed0c5(X86 *RECOMP_CTX c) {
    {   /* 006ed0c5 ADD ESP,0x8 */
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
    c->r[0] = 0x1u;  /* 006ed0c8 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ed0cd RET */
}
__attribute__((noinline)) void fn_006ed0d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006ed0d0 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006ed0d4 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006ed0d8 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 006ed0dc SUB ESP,0x10 */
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
    {   /* 006ed0df ADD EAX,0x4 */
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
    {   /* 006ed0e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed0e3 ADD ECX,0x4 */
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
    {   /* 006ed0e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed0e7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 006ed0e8 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 006ed0ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed0ed CALL 0x773b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ed0f2u);
        recomp_call(c, 0x773b50u);
    }
    c->eip = 0x6ed0edu; recomp_jump(c, 0x6ed0f2u); return;
}
__attribute__((noinline)) void fn_006ed0f2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006ed0f2 MOV EDX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 006ed0f4 MOV ECX,dword ptr [ESP + 0x30] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006ed0f8 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006ed0fa MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006ed0fd MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 006ed100 MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006ed103 MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 006ed106 MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 006ed109 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 006ed10c ADD ESP,0x20 */
        uint32_t a_ = c->r[4], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ed10f RET */
}
__attribute__((noinline)) void fn_006ed330(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ed330 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ed336 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed338 PUSH 0x986fab */
        uint32_t v_ = 0x986fabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed33d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ed33e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ed345 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed346 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed347 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 006ed348 MOV ESI,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[6] + c->r[6] * 4u);  /* 006ed34c LEA EAX,dword ptr [ESI + ESI*0x4] */
    c->r[1] = (c->r[0] * 4u + 0x4u);  /* 006ed34f LEA ECX,dword ptr [EAX*0x4 + 0x4] */
    {   /* 006ed356 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed357 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed358 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ed35du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ed358u; recomp_jump(c, 0x6ed35du); return;
}
__attribute__((noinline)) void fn_006ed35d(X86 *RECOMP_CTX c) {
    {   /* 006ed35d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006ed360 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006ed364 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006ed366 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ed36eu; recomp_jump(c, 0x6ed38cu); return; }  /* 006ed36e JE 0x6ed38c */
    c->eip = 0x6ed36eu; recomp_jump(c, 0x6ed370u); return;
}
__attribute__((noinline)) void fn_006ed370(X86 *RECOMP_CTX c) {
    {   /* 006ed370 PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed375 PUSH 0x6ee1f0 */
        uint32_t v_ = 0x6ee1f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed37a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x4u);  /* 006ed37b LEA EDI,dword ptr [EAX + 0x4] */
    {   /* 006ed37e PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed380 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 006ed381 MOV dword ptr [EAX],ESI */
    {   /* 006ed383 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6ed388u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6ed383u; recomp_jump(c, 0x6ed388u); return;
}
__attribute__((noinline)) void fn_006ed388(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[7];  /* 006ed388 MOV EBP,EDI */
    c->eip = 0x6ed38au; recomp_jump(c, 0x6ed38eu); return;  /* 006ed38a JMP 0x6ed38e */
}
__attribute__((noinline)) void fn_006ed38c(X86 *RECOMP_CTX c) {
    {   /* 006ed38c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ed38cu; recomp_jump(c, 0x6ed38eu); return;
}
__attribute__((noinline)) void fn_006ed38e(X86 *RECOMP_CTX c) {
    {   /* 006ed38e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006ed390 MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ed398u; recomp_jump(c, 0x6ed3aeu); return; }  /* 006ed398 JBE 0x6ed3ae */
    c->eip = 0x6ed398u; recomp_jump(c, 0x6ed39au); return;
}
__attribute__((noinline)) void fn_006ed39a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006ed39a MOV EBX,dword ptr [ESP + 0x20] */
    c->r[7] = c->r[5];  /* 006ed39e MOV EDI,EBP */
    c->eip = 0x6ed39eu; recomp_jump(c, 0x6ed3a0u); return;
}
__attribute__((noinline)) void fn_006ed3a0(X86 *RECOMP_CTX c) {
    {   /* 006ed3a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006ed3a1 MOV ECX,EDI */
    {   /* 006ed3a3 CALL 0x6ebbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ed3a8u);
        recomp_call(c, 0x6ebbe0u);
    }
    c->eip = 0x6ed3a3u; recomp_jump(c, 0x6ed3a8u); return;
}
__attribute__((noinline)) void fn_006ed3a8(X86 *RECOMP_CTX c) {
    {   /* 006ed3a8 ADD EDI,0x14 */
        uint32_t a_ = c->r[7], b_ = 0x14u;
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
    {   /* 006ed3ab DEC ESI */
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
    if (!c->eflags_zf) { c->eip = 0x6ed3acu; recomp_jump(c, 0x6ed3a0u); return; }  /* 006ed3ac JNE 0x6ed3a0 */
    c->eip = 0x6ed3acu; recomp_jump(c, 0x6ed3aeu); return;
}
__attribute__((noinline)) void fn_006ed3ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006ed3ae MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006ed3b2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ed3b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006ed3b4 MOV EAX,EBP */
    {   /* 006ed3b6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ed3b7 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ed3be POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ed3bf ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ed3c2 RET */
}
__attribute__((noinline)) void fn_006ed3d0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae7780u)) & 0xffu);  /* 006ed3d0 MOV CL,byte ptr [0xae7780] */
    {   /* 006ed3d6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ed3d8 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ed3dau; recomp_jump(c, 0x6ed3ddu); return; }  /* 006ed3da JE 0x6ed3dd */
    c->eip = 0x6ed3dau; recomp_jump(c, 0x6ed3dcu); return;
}
__attribute__((noinline)) void fn_006ed3dc(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ed3dc RET */
}
__attribute__((noinline)) void fn_006ed3dd(X86 *RECOMP_CTX c) {
    wr32(0xb4a054u, (uint32_t)(c->r[0]));  /* 006ed3dd MOV dword ptr [0xb4a054],EAX */
    wr32(0xb4a174u, (uint32_t)(c->r[0]));  /* 006ed3e2 MOV dword ptr [0xb4a174],EAX */
    wr32(0xb4a58cu, (uint32_t)(c->r[0]));  /* 006ed3e7 MOV dword ptr [0xb4a58c],EAX */
    wr8(0xae7780u, (uint8_t)(0x1u));  /* 006ed3ec MOV byte ptr [0xae7780],0x1 */
    wr32(0xb49fc4u, (uint32_t)(0x6ed330u));  /* 006ed3f3 MOV dword ptr [0xb49fc4],0x6ed330 */
    wr32(0xb4a4fcu, (uint32_t)(0x6f0470u));  /* 006ed3fd MOV dword ptr [0xb4a4fc],0x6f0470 */
    wr32(0xb4a46cu, (uint32_t)(0x6ec4b0u));  /* 006ed407 MOV dword ptr [0xb4a46c],0x6ec4b0 */
    wr32(0xb4a294u, (uint32_t)(0x6ed110u));  /* 006ed411 MOV dword ptr [0xb4a294],0x6ed110 */
    wr32(0xb4a204u, (uint32_t)(0x6ec5d0u));  /* 006ed41b MOV dword ptr [0xb4a204],0x6ec5d0 */
    wr8(0xb4a2fdu, (uint8_t)(0x14u));  /* 006ed425 MOV byte ptr [0xb4a2fd],0x14 */
    wr32(0xb49f34u, (uint32_t)(0x6ed0d0u));  /* 006ed42c MOV dword ptr [0xb49f34],0x6ed0d0 */
    wr32(0xb4a3dcu, (uint32_t)(0x6f0180u));  /* 006ed436 MOV dword ptr [0xb4a3dc],0x6f0180 */
    wr32(0xb4a34cu, (uint32_t)(0x6f0190u));  /* 006ed440 MOV dword ptr [0xb4a34c],0x6f0190 */
    wr32(0xb4a0e4u, (uint32_t)(0x6ed190u));  /* 006ed44a MOV dword ptr [0xb4a0e4],0x6ed190 */
    c->r[0] = 0x1u;  /* 006ed454 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ed459 RET */
}
__attribute__((noinline)) void fn_006ed5a0(X86 *RECOMP_CTX c) {
    {   /* 006ed5a0 SUB ESP,0x18 */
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
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 006ed5a3 MOV EAX,dword ptr [ESP + 0x20] */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x40u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x44u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x48u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006ed5bc FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006ed5c0 FXCH ST0,ST1 */
    {   /* 006ed5c2 FADD float ptr [EAX + 0x34] */
        double v_ = (double)rdf32((c->r[0] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006ed5c5 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed5c9 FADD float ptr [EAX + 0x38] */
        double v_ = (double)rdf32((c->r[0] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x3cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006ed5db FSTP float ptr [ESP] */
        wrf32(c->r[4], reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006ed5de FXCH ST0,ST1 */
    {   /* 006ed5e0 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed5e4 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed5e8 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32(c->r[4]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x2cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006ed5f9 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006ed5fd FXCH ST0,ST1 */
    {   /* 006ed5ff FADD float ptr [EAX + 0x30] */
        double v_ = (double)rdf32((c->r[0] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006ed602 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed606 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006ed61a FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006ed61e FXCH ST0,ST1 */
    {   /* 006ed620 FADD float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006ed623 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(c->r[4]);  /* 006ed626 MOV ECX,dword ptr [ESP] */
    {   /* 006ed629 FADD float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006ed62c FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006ed630 MOV EDX,dword ptr [ESP + 0x4] */
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 006ed63b MOV EAX,dword ptr [ESP + 0x28] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006ed63f MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006ed641 MOV dword ptr [EAX + 0x4],EDX */
    {   /* 006ed644 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006ed648 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006ed64c MOV dword ptr [EAX + 0x8],ECX */
    {   /* 006ed64f ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ed652 RET */
}
__attribute__((noinline)) void fn_006ed660(X86 *RECOMP_CTX c) {
    {   /* 006ed660 SUB ESP,0x18 */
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
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 006ed663 MOV EAX,dword ptr [ESP + 0x20] */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ecd9cu);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush_st(c, 0);  /* 006ed671 FLD ST0 */
    {   /* 006ed673 FMUL float ptr [EAX + 0x40] */
        double v_ = (double)rdf32((c->r[0] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 006ed676 FLD ST1 */
    {   /* 006ed678 FMUL float ptr [EAX + 0x44] */
        double v_ = (double)rdf32((c->r[0] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed67b FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006ed67f FXCH ST0,ST1 */
    {   /* 006ed681 FMUL float ptr [EAX + 0x48] */
        double v_ = (double)rdf32((c->r[0] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed684 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x34u)));  /* 006ed688 FLD float ptr [EAX + 0x34] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed68b FADD ST0,ST0 */
    fpush(c, (double)rdf32((c->r[0] + 0x38u)));  /* 006ed68d FLD float ptr [EAX + 0x38] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed690 FADD ST0,ST0 */
    {   /* 006ed692 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x3cu)));  /* 006ed696 FLD float ptr [EAX + 0x3c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed699 FADD ST0,ST0 */
    {   /* 006ed69b FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed69f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006ed6b1 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006ed6b5 FXCH ST0,ST1 */
    {   /* 006ed6b7 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed6bb FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed6be FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32(c->r[4]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006ed6d0 FSTP float ptr [ESP] */
        wrf32(c->r[4], reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(c->r[4]);  /* 006ed6d3 MOV ECX,dword ptr [ESP] */
    fxch(c, 1);  /* 006ed6d6 FXCH ST0,ST1 */
    {   /* 006ed6d8 FADD float ptr [EAX + 0x2c] */
        double v_ = (double)rdf32((c->r[0] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006ed6db FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006ed6df MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 006ed6e3 FADD float ptr [EAX + 0x30] */
        double v_ = (double)rdf32((c->r[0] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 006ed6e6 MOV EAX,dword ptr [ESP + 0x28] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006ed6ea MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006ed6ec MOV dword ptr [EAX + 0x4],EDX */
    {   /* 006ed6ef FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006ed6f3 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006ed6f7 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 006ed6fa ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ed6fd RET */
}
__attribute__((noinline)) void fn_006ed700(X86 *RECOMP_CTX c) {
    {   /* 006ed700 SUB ESP,0x24 */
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
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 006ed703 FLD float ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 006ed707 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 006ed70b FMUL float ptr [0xa2fee0] */
        double v_ = (double)rdf32(0xa2fee0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 0);  /* 006ed711 FLD ST0 */
    {   /* 006ed713 FMUL float ptr [EAX + 0x40] */
        double v_ = (double)rdf32((c->r[0] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 006ed716 FLD ST1 */
    {   /* 006ed718 FMUL float ptr [EAX + 0x44] */
        double v_ = (double)rdf32((c->r[0] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed71b FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006ed71f FXCH ST0,ST1 */
    {   /* 006ed721 FMUL float ptr [EAX + 0x48] */
        double v_ = (double)rdf32((c->r[0] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed724 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x34u)));  /* 006ed728 FLD float ptr [EAX + 0x34] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed72b FADD ST0,ST0 */
    fpush(c, (double)rdf32((c->r[0] + 0x38u)));  /* 006ed72d FLD float ptr [EAX + 0x38] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed730 FADD ST0,ST0 */
    {   /* 006ed732 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x3cu)));  /* 006ed736 FLD float ptr [EAX + 0x3c] */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 006ed739 MOV EAX,dword ptr [ESP + 0x34] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed73d FADD ST0,ST0 */
    {   /* 006ed73f FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 006ed743 FADD ST1 */
    {   /* 006ed745 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(c->r[4]);  /* 006ed748 MOV ECX,dword ptr [ESP] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006ed74b MOV dword ptr [EAX],ECX */
    fdrop(c);  /* 006ed74d FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006ed757 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006ed75b MOV EDX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 006ed75f FLD float ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006ed763 MOV dword ptr [EAX + 0x4],EDX */
    {   /* 006ed766 FADD float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006ed76a FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006ed76e MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006ed772 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 006ed775 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ed778 RET */
}
__attribute__((noinline)) void fn_006ed780(X86 *RECOMP_CTX c) {
    {   /* 006ed780 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 006ed783 MOV EAX,dword ptr [ESP + 0x44] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 006ed787 FLD float ptr [ECX + 0x4] */
    {   /* 006ed78a FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ed78c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 006ed78d FLD float ptr [ECX + 0x8] */
    {   /* 006ed790 FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 006ed793 FLD float ptr [ECX + 0xc] */
    {   /* 006ed796 FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 006ed799 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 006ed79d FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 006ed7a1 FLD float ptr [EAX] */
    {   /* 006ed7a3 FSUB float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 006ed7a6 FLD float ptr [EAX + 0x4] */
    {   /* 006ed7a9 FSUB float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 006ed7ac FLD float ptr [EAX + 0x8] */
    c->r[0] = (c->r[1] + 0x1cu);  /* 006ed7af LEA EAX,dword ptr [ECX + 0x1c] */
    {   /* 006ed7b2 FSUB float ptr [ECX + 0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = c->r[0];  /* 006ed7b5 MOV EDX,EAX */
    {   /* 006ed7b7 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb4e0u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006ed7c4 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006ed7c8 FLD float ptr [0x9eb4e0] */
    {   /* 006ed7ce FSUB float ptr [ECX + 0x18] */
        double v_ = (double)rdf32((c->r[1] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006ed7d1 FLD float ptr [0x9eb4e0] */
    {   /* 006ed7d7 FSUB float ptr [ECX + 0x10] */
        double v_ = (double)rdf32((c->r[1] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ed7da FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb4e0u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ed7e9 FMUL ST1 */
    {   /* 006ed7eb FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006ed7ef FLD float ptr [0x9eb4e0] */
    {   /* 006ed7f5 FSUB float ptr [ECX + 0x14] */
        double v_ = (double)rdf32((c->r[1] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ed7f8 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 006ed7fa FLD float ptr [ESP + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 006ed7fe FMUL ST2 */
    fpush_st(c, 4);  /* 006ed800 FLD ST4 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ed802 FMUL ST1 */
    {   /* 006ed804 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 006ed808 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ed80a FMUL ST1 */
    {   /* 006ed80c FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 006ed810 FLD float ptr [ESP + 0x34] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ed814 FMUL ST1 */
    {   /* 006ed816 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 006ed81a FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 006ed81c FLD float ptr [ESP + 0x4] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ed820 FMUL ST1 */
    fpush_st(c, 6);  /* 006ed822 FLD ST6 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ed824 FMUL ST1 */
    {   /* 006ed826 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 5);  /* 006ed82a FLD ST5 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ed82c FMUL ST1 */
    {   /* 006ed82e FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 006ed832 FLD float ptr [ESP + 0x40] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ed836 FMUL ST1 */
    {   /* 006ed838 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 006ed83c FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006ed846 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 006ed84a MOV ESI,dword ptr [ESP + 0x20] */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 006ed84e FLD float ptr [ESP + 0xc] */
    wr32(c->r[2], (uint32_t)(c->r[6]));  /* 006ed852 MOV dword ptr [EDX],ESI */
    {   /* 006ed854 FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006ed858 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 006ed85c MOV ESI,dword ptr [ESP + 0x24] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 006ed860 FLD float ptr [ESP + 0x10] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[6]));  /* 006ed864 MOV dword ptr [EDX + 0x4],ESI */
    {   /* 006ed867 FADD float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006ed86b FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 006ed86f MOV ESI,dword ptr [ESP + 0x28] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[6]));  /* 006ed873 MOV dword ptr [EDX + 0x8],ESI */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ed876 FMUL ST1 */
    {   /* 006ed878 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 006ed87c FSTP ST0 */
    {   /* 006ed87e ADD ECX,0x28 */
        uint32_t a_ = c->r[1], b_ = 0x28u;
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
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 006ed881 FLD float ptr [ESP + 0x48] */
    c->r[2] = c->r[1];  /* 006ed885 MOV EDX,ECX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 006ed887 FMUL ST2 */
    {   /* 006ed889 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed88d FMUL float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed891 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 006ed895 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006ed89f FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x4cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));  /* 006ed8ab FST float ptr [ESP + 0x48] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 006ed8af FMUL ST2 */
    {   /* 006ed8b1 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed8b5 FMUL float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed8b9 FSTP ST1 */
        fcopy(c, 1, 0);
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x40u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006ed8cb FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 006ed8cf MOV ESI,dword ptr [ESP + 0x14] */
    fxch(c, 1);  /* 006ed8d3 FXCH ST0,ST1 */
    wr32(c->r[2], (uint32_t)(c->r[6]));  /* 006ed8d5 MOV dword ptr [EDX],ESI */
    {   /* 006ed8d7 FADD float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006ed8db FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 006ed8df MOV ESI,dword ptr [ESP + 0x18] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[6]));  /* 006ed8e3 MOV dword ptr [EDX + 0x4],ESI */
    {   /* 006ed8e6 FADD float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006ed8ea FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 006ed8ee MOV ESI,dword ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 006ed8f2 FLD float ptr [ESP + 0x50] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[6]));  /* 006ed8f6 MOV dword ptr [EDX + 0x8],ESI */
    {   /* 006ed8f9 FADD float ptr [ESP + 0x54] */
        double v_ = (double)rdf32((c->r[4] + 0x54u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006ed8fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ed8fe FDIVR float ptr [0x9f5b50] */
        double v_ = (double)rdf32(0x9f5b50u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 006ed904 FLD float ptr [ESP + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006ed908 FMUL ST1 */
    fpush_st(c, 0);  /* 006ed90a FLD ST0 */
    {   /* 006ed90c FMUL float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed90e FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 006ed910 FLD ST0 */
    {   /* 006ed912 FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed915 FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed918 FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed91b FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed91e FMUL float ptr [ESP + 0x50] */
        double v_ = (double)rdf32((c->r[4] + 0x50u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 0);  /* 006ed922 FLD ST0 */
    {   /* 006ed924 FMUL float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed926 FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 006ed928 FLD ST0 */
    {   /* 006ed92a FMUL float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed92d FSTP float ptr [ECX + 0x4] */
        wrf32((c->r[1] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed930 FMUL float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ed933 FSTP float ptr [ECX + 0x8] */
        wrf32((c->r[1] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed936 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 006ed939 RET 0x10 */
}
__attribute__((noinline)) void fn_006ed940(X86 *RECOMP_CTX c) {
    {   /* 006ed940 SUB ESP,0x6c */
        uint32_t a_ = c->r[4], b_ = 0x6cu;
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
    {   /* 006ed943 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed944 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x7cu));  /* 006ed945 MOV EBP,dword ptr [ESP + 0x7c] */
    {   /* 006ed949 CMP EBP,0x2 */
        uint32_t a_ = c->r[5], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ed94c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x7cu));  /* 006ed94d MOV EDI,dword ptr [ESP + 0x7c] */
    c->r[3] = (c->r[5] + 0xffffffffu);  /* 006ed951 LEA EBX,dword ptr [EBP + -0x1] */
    if (c->eflags_cf) { c->eip = 0x6ed954u; recomp_jump(c, 0x6eda3eu); return; }  /* 006ed954 JB 0x6eda3e */
    c->eip = 0x6ed954u; recomp_jump(c, 0x6ed95au); return;
}
__attribute__((noinline)) void fn_006ed95a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x4u)));  /* 006ed95a FLD float ptr [EDI + 0x4] */
    {   /* 006ed95d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed95e FADD ST0,ST0 */
    c->r[6] = (c->r[7] + 0x4u);  /* 006ed960 LEA ESI,dword ptr [EDI + 0x4] */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 006ed963 FLD float ptr [ESI + 0x4] */
    c->r[0] = (c->r[7] + 0x50u);  /* 006ed966 LEA EAX,dword ptr [EDI + 0x50] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed969 FADD ST0,ST0 */
    {   /* 006ed96b PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[6] + 0x8u)));  /* 006ed970 FLD float ptr [ESI + 0x8] */
    {   /* 006ed973 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed978 FADD ST0,ST0 */
    {   /* 006ed97a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006ed97b MOV ECX,EDI */
    {   /* 006ed97d FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006ed981 FXCH ST0,ST1 */
    {   /* 006ed983 FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ed985 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed989 FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ed98c FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 006ed990 FLD float ptr [ESP + 0x3c] */
    {   /* 006ed994 FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 006ed997 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 006ed99b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed99c FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed9a0 CALL 0x6ed780 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ed9a5u);
        recomp_call(c, 0x6ed780u);
    }
    c->eip = 0x6ed9a0u; recomp_jump(c, 0x6ed9a5u); return;
}
__attribute__((noinline)) void fn_006ed9a5(X86 *RECOMP_CTX c) {
    {   /* 006ed9a5 CMP EBX,0x1 */
        uint32_t a_ = c->r[3], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ed9a8u; recomp_jump(c, 0x6ed9e4u); return; }  /* 006ed9a8 JBE 0x6ed9e4 */
    c->eip = 0x6ed9a8u; recomp_jump(c, 0x6ed9aau); return;
}
__attribute__((noinline)) void fn_006ed9aa(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[3] + 0xffffffffu);  /* 006ed9aa LEA EBP,dword ptr [EBX + -0x1] */
    c->r[1] = c->r[1];  /* 006ed9ad LEA ECX,dword ptr [ECX] */
    c->eip = 0x6ed9adu; recomp_jump(c, 0x6ed9b0u); return;
}
__attribute__((noinline)) void fn_006ed9b0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x94u)));  /* 006ed9b0 FLD float ptr [ESI + 0x94] */
    c->r[1] = (c->r[6] + 0x48u);  /* 006ed9b6 LEA ECX,dword ptr [ESI + 0x48] */
    {   /* 006ed9b9 FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ed9bb SUB ESP,0x8 */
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
    c->r[2] = (c->r[6] + 0x98u);  /* 006ed9be LEA EDX,dword ptr [ESI + 0x98] */
    {   /* 006ed9c4 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[1]));  /* 006ed9c8 FLD float ptr [ECX] */
    {   /* 006ed9ca FSUB float ptr [ESI + -0x4] */
        double v_ = (double)rdf32((c->r[6] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ed9cd FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ed9d0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed9d1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ed9d2 CALL 0x6ed780 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ed9d7u);
        recomp_call(c, 0x6ed780u);
    }
    c->eip = 0x6ed9d2u; recomp_jump(c, 0x6ed9d7u); return;
}
__attribute__((noinline)) void fn_006ed9d7(X86 *RECOMP_CTX c) {
    {   /* 006ed9d7 ADD ESI,0x4c */
        uint32_t a_ = c->r[6], b_ = 0x4cu;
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
    {   /* 006ed9da DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ed9dbu; recomp_jump(c, 0x6ed9b0u); return; }  /* 006ed9db JNE 0x6ed9b0 */
    c->eip = 0x6ed9dbu; recomp_jump(c, 0x6ed9ddu); return;
}
__attribute__((noinline)) void fn_006ed9dd(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x84u));  /* 006ed9dd MOV EBP,dword ptr [ESP + 0x84] */
    c->eip = 0x6ed9ddu; recomp_jump(c, 0x6ed9e4u); return;
}
__attribute__((noinline)) void fn_006ed9e4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 006ed9e4 MOV ECX,EBX */
    c->r[1] = imul2_32_f(c, c->r[1], 0x4cu);  /* 006ed9e6 IMUL ECX,ECX,0x4c */
    fpush(c, (double)rdf32((c->r[1] + c->r[7] + 0x4u)));  /* 006ed9e9 FLD float ptr [ECX + EDI*0x1 + 0x4] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed9ed FADD ST0,ST0 */
    fpush(c, (double)rdf32((c->r[1] + c->r[7] + 0x8u)));  /* 006ed9ef FLD float ptr [ECX + EDI*0x1 + 0x8] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed9f3 FADD ST0,ST0 */
    fpush(c, (double)rdf32((c->r[1] + c->r[7] + 0xcu)));  /* 006ed9f5 FLD float ptr [ECX + EDI*0x1 + 0xc] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006ed9f9 FADD ST0,ST0 */
    {   /* 006ed9fb ADD ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    c->r[0] = (c->r[5] + 0xfffffffeu);  /* 006ed9fd LEA EAX,dword ptr [EBP + -0x2] */
    {   /* 006eda00 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = imul2_32_f(c, c->r[0], 0x4cu);  /* 006eda04 IMUL EAX,EAX,0x4c */
    fxch(c, 1);  /* 006eda07 FXCH ST0,ST1 */
    {   /* 006eda09 FSUB float ptr [EAX + EDI*0x1 + 0x4] */
        double v_ = (double)rdf32((c->r[0] + c->r[7] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006eda0d FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eda11 FSUB float ptr [EAX + EDI*0x1 + 0x8] */
        double v_ = (double)rdf32((c->r[0] + c->r[7] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = (c->r[0] + c->r[7] + 0x4u);  /* 006eda15 LEA EAX,dword ptr [EAX + EDI*0x1 + 0x4] */
    {   /* 006eda19 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eda1d PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 006eda22 FLD float ptr [ESP + 0x34] */
    {   /* 006eda26 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eda2b FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 006eda2e LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 006eda32 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eda33 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eda34 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eda38 CALL 0x6ed780 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eda3du);
        recomp_call(c, 0x6ed780u);
    }
    c->eip = 0x6eda38u; recomp_jump(c, 0x6eda3du); return;
}
__attribute__((noinline)) void fn_006eda3d(X86 *RECOMP_CTX c) {
    {   /* 006eda3d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6eda3du; recomp_jump(c, 0x6eda3eu); return;
}
__attribute__((noinline)) void fn_006eda3e(X86 *RECOMP_CTX c) {
    {   /* 006eda3e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6eda40u; recomp_jump(c, 0x6edb5cu); return; }  /* 006eda40 JBE 0x6edb5c */
    c->eip = 0x6eda40u; recomp_jump(c, 0x6eda46u); return;
}
__attribute__((noinline)) void fn_006eda46(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x58u);  /* 006eda46 LEA EAX,dword ptr [EDI + 0x58] */
    c->r[4] = c->r[4];  /* 006eda49 LEA ESP,dword ptr [ESP] */
    c->eip = 0x6eda49u; recomp_jump(c, 0x6eda50u); return;
}
__attribute__((noinline)) void fn_006eda50(X86 *RECOMP_CTX c) {
L_006eda50: ;
    fpush(c, (double)rdf32((c->r[0] + 0xffffffd0u)));  /* 006eda50 FLD float ptr [EAX + -0x30] */
    c->r[1] = (c->r[0] + 0xffffffdcu);  /* 006eda53 LEA ECX,dword ptr [EAX + -0x24] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006eda56 FADD ST0,ST0 */
    fpush(c, (double)rdf32((c->r[0] + 0xffffffd4u)));  /* 006eda58 FLD float ptr [EAX + -0x2c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006eda5b FADD ST0,ST0 */
    fpush(c, (double)rdf32((c->r[0] + 0xffffffd8u)));  /* 006eda5d FLD float ptr [EAX + -0x28] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006eda60 FADD ST0,ST0 */
    {   /* 006eda62 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006eda66 FXCH ST0,ST1 */
    {   /* 006eda68 FADD float ptr [EAX + 0x10] */
        double v_ = (double)rdf32((c->r[0] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006eda6b FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eda6f FADD float ptr [EAX + 0x14] */
        double v_ = (double)rdf32((c->r[0] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x18u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0xfffffff8u)));  /* 006eda79 FLD float ptr [EAX + -0x8] */
    {   /* 006eda7c FSUB float ptr [EAX + -0x54] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffacu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0xfffffffcu)));  /* 006eda7f FLD float ptr [EAX + -0x4] */
    {   /* 006eda82 FSUB float ptr [EAX + -0x50] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffb0u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 006eda85 FLD float ptr [EAX] */
    {   /* 006eda87 FSUB float ptr [EAX + -0x4c] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffb4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006eda8a FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006eda8e FXCH ST0,ST1 */
    {   /* 006eda90 FMUL float ptr [0x9ecd9c] */
        double v_ = (double)rdf32(0x9ecd9cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006eda96 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eda9a FMUL float ptr [0x9ecd9c] */
        double v_ = (double)rdf32(0x9ecd9cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x44u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ecd9cu);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006edaaa FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 006edaae FLD float ptr [ESP + 0x24] */
    {   /* 006edab2 FSUB float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006edab6 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 006edaba MOV EDX,dword ptr [ESP + 0xc] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006edabe MOV dword ptr [ECX],EDX */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 2)));  /* 006edac0 FSUB ST2 */
    {   /* 006edac2 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006edac6 MOV EDX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 006edaca FLD float ptr [ESP + 0x2c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006edace MOV dword ptr [ECX + 0x4],EDX */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 006edad1 FSUB ST1 */
    {   /* 006edad3 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 006edad7 MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006edadb MOV dword ptr [ECX + 0x8],EDX */
    fdrop(c);  /* 006edade FSTP ST0 */
    c->r[1] = (c->r[0] + 0xffffffe8u);  /* 006edae0 LEA ECX,dword ptr [EAX + -0x18] */
    fdrop(c);  /* 006edae3 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[0] + 0xfffffff8u)));  /* 006edae5 FLD float ptr [EAX + -0x8] */
    {   /* 006edae8 FSUB float ptr [EAX + -0x54] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffacu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0xfffffffcu)));  /* 006edaeb FLD float ptr [EAX + -0x4] */
    {   /* 006edaee FSUB float ptr [EAX + -0x50] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffb0u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 006edaf1 FLD float ptr [EAX] */
    {   /* 006edaf3 FSUB float ptr [EAX + -0x4c] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffb4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006edaf6 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006edafa FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006edafc FADD ST0,ST0 */
    {   /* 006edafe FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006edb02 FADD ST0,ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 006edb04 FLD float ptr [ESP + 0x5c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006edb08 FADD ST0,ST0 */
    { const uint32_t left_ = rd32((c->r[0] + 0xffffffd0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x10u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0xffffffd4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x14u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0xffffffd8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x18u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006edb1c FSTP float ptr [ESP + 0x74] */
        wrf32((c->r[4] + 0x74u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006edb20 FXCH ST0,ST1 */
    {   /* 006edb22 FSUB float ptr [ESP + 0x60] */
        double v_ = (double)rdf32((c->r[4] + 0x60u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006edb26 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 006edb2a MOV EDX,dword ptr [ESP + 0x18] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006edb2e MOV dword ptr [ECX],EDX */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 2)));  /* 006edb30 FSUB ST2 */
    {   /* 006edb32 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 006edb36 MOV EDX,dword ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32((c->r[4] + 0x74u)));  /* 006edb3a FLD float ptr [ESP + 0x74] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006edb3e MOV dword ptr [ECX + 0x4],EDX */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 006edb41 FSUB ST1 */
    {   /* 006edb43 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006edb47 MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006edb4b MOV dword ptr [ECX + 0x8],EDX */
    fdrop(c);  /* 006edb4e FSTP ST0 */
    fdrop(c);  /* 006edb50 FSTP ST0 */
    {   /* 006edb52 ADD EAX,0x4c */
        uint32_t a_ = c->r[0], b_ = 0x4cu;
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
    {   /* 006edb55 DEC EBX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x006eda50u); }  /* 006edb56 JNE 0x6eda50 */
    c->eip = 0x6edb56u; recomp_jump(c, 0x6edb5cu); return;
}
__attribute__((noinline)) void fn_006edb5c(X86 *RECOMP_CTX c) {
    {   /* 006edb5c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006edb5d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006edb5e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006edb5f ADD ESP,0x6c */
        uint32_t a_ = c->r[4], b_ = 0x6cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006edb62 RET */
}
__attribute__((noinline)) void fn_006edb70(X86 *RECOMP_CTX c) {
    {   /* 006edb70 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 006edb73 MOV EAX,dword ptr [ESP + 0x48] */
    {   /* 006edb77 DEC EAX */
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
    wr32(c->r[4], (uint32_t)(0x0u));  /* 006edb78 MOV dword ptr [ESP],0x0 */
    if (c->eflags_zf) { c->eip = 0x6edb7fu; recomp_jump(c, 0x6edcecu); return; }  /* 006edb7f JE 0x6edcec */
    c->eip = 0x6edb7fu; recomp_jump(c, 0x6edb85u); return;
}
__attribute__((noinline)) void fn_006edb85(X86 *RECOMP_CTX c) {
    {   /* 006edb85 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edb86 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edb87 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x50u));  /* 006edb88 MOV ESI,dword ptr [ESP + 0x50] */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 006edb8c MOV dword ptr [ESP + 0x50],EAX */
    c->r[0] = rd32(0xacf710u);  /* 006edb90 MOV EAX,dword ptr [0xacf710] */
    {   /* 006edb95 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edb96 ADD ESI,0x48 */
        uint32_t a_ = c->r[6], b_ = 0x48u;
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
    c->r[4] = c->r[4];  /* 006edb99 LEA ESP,dword ptr [ESP] */
    c->eip = 0x6edb99u; recomp_jump(c, 0x6edba0u); return;
}
__attribute__((noinline)) void fn_006edba0(X86 *RECOMP_CTX c) {
    {   /* 006edba0 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006edba2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[6] + 0xffffffb8u);  /* 006edba4 LEA EBX,dword ptr [ESI + -0x48] */
    c->r[5] = (c->r[6] + 0x4u);  /* 006edba7 LEA EBP,dword ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[7]));  /* 006edbaa MOV dword ptr [ESP + 0x58],EDI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6edbaeu; recomp_jump(c, 0x6edcd6u); return; }  /* 006edbae JL 0x6edcd6 */
    c->eip = 0x6edbaeu; recomp_jump(c, 0x6edbb4u); return;
}
__attribute__((noinline)) void fn_006edbb4(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x58u)));  /* 006edbb4 FILD dword ptr [ESP + 0x58] */
    c->r[0] = (c->r[4] + 0x14u);  /* 006edbb8 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 006edbbc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edbbd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edbbe FMUL float ptr [0xae73c0] */
        double v_ = (double)rdf32(0xae73c0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006edbc4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edbc5 FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x64u));  /* 006edbc9 MOV ECX,dword ptr [ESP + 0x64] */
    {   /* 006edbcd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edbce CALL 0x6ed660 */
        c->r[4] -= 4; wr32(c->r[4], 0x6edbd3u);
        recomp_call(c, 0x6ed660u);
    }
    c->eip = 0x6edbceu; recomp_jump(c, 0x6edbd3u); return;
}
__attribute__((noinline)) void fn_006edbd3(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x68u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa2fee0u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006edbdd ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush_st(c, 0);  /* 006edbe0 FLD ST0 */
    {   /* 006edbe2 FMUL float ptr [ESI + -0x8] */
        double v_ = (double)rdf32((c->r[6] + 0xfffffff8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 006edbe5 FLD ST1 */
    {   /* 006edbe7 FMUL float ptr [ESI + -0x4] */
        double v_ = (double)rdf32((c->r[6] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006edbea FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006edbee FXCH ST0,ST1 */
    {   /* 006edbf0 FMUL float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006edbf2 FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[6] + 0xffffffecu)));  /* 006edbf6 FLD float ptr [ESI + -0x14] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006edbf9 FADD ST0,ST0 */
    fpush(c, (double)rdf32((c->r[6] + 0xfffffff0u)));  /* 006edbfb FLD float ptr [ESI + -0x10] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006edbfe FADD ST0,ST0 */
    {   /* 006edc00 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[6] + 0xfffffff4u)));  /* 006edc04 FLD float ptr [ESI + -0xc] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006edc07 FADD ST0,ST0 */
    {   /* 006edc09 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 006edc0d FADD ST1 */
    {   /* 006edc0f FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 006edc13 MOV EDX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 006edc17 MOV dword ptr [ESP + 0x20],EDX */
    fdrop(c);  /* 006edc1b FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006edc25 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 006edc29 MOV EAX,dword ptr [ESP + 0x30] */
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 006edc2d FLD float ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006edc31 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006edc35 FADD float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006edc39 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 006edc3d MOV ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 006edc41 MOV dword ptr [ESP + 0x28],ECX */
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006edc55 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006edc67 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006edc79 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 006edc7b FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006edc7d FMUL ST1 */
    fpush_st(c, 2);  /* 006edc7f FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 006edc81 FMUL ST3 */
    {   /* 006edc83 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 006edc85 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 006edc87 FMUL ST4 */
    {   /* 006edc89 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 006edc8b FSQRT */
    {   /* 006edc8d FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 006edc8f FSTP ST0 */
    fdrop(c);  /* 006edc91 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006edca3 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006edcad FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 006edcaf FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));  /* 006edcb1 FCOM float ptr [ESP + 0x10] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006edcb5 FNSTSW AX */
    {   /* 006edcb7 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6edcbau; recomp_jump(c, 0x6edcc2u); return; }  /* 006edcba JNE 0x6edcc2 */
    c->eip = 0x6edcbau; recomp_jump(c, 0x6edcbcu); return;
}
__attribute__((noinline)) void fn_006edcbc(X86 *RECOMP_CTX c) {
    {   /* 006edcbc FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x6edcc0u; recomp_jump(c, 0x6edcc4u); return;  /* 006edcc0 JMP 0x6edcc4 */
}
__attribute__((noinline)) void fn_006edcc2(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006edcc2 FSTP ST0 */
    c->eip = 0x6edcc2u; recomp_jump(c, 0x6edcc4u); return;
}
__attribute__((noinline)) void fn_006edcc4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xacf710u);  /* 006edcc4 MOV EAX,dword ptr [0xacf710] */
    {   /* 006edcc9 INC EDI */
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
    {   /* 006edcca CMP EDI,EAX */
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
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[7]));  /* 006edccc MOV dword ptr [ESP + 0x58],EDI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x6edcd0u; recomp_jump(c, 0x6edbb4u); return; }  /* 006edcd0 JLE 0x6edbb4 */
    c->eip = 0x6edcd0u; recomp_jump(c, 0x6edcd6u); return;
}
__attribute__((noinline)) void fn_006edcd6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 006edcd6 MOV ECX,dword ptr [ESP + 0x54] */
    {   /* 006edcda ADD ESI,0x4c */
        uint32_t a_ = c->r[6], b_ = 0x4cu;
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
    {   /* 006edcdd DEC ECX */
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
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[1]));  /* 006edcde MOV dword ptr [ESP + 0x54],ECX */
    if (!c->eflags_zf) { c->eip = 0x6edce2u; recomp_jump(c, 0x6edba0u); return; }  /* 006edce2 JNE 0x6edba0 */
    c->eip = 0x6edce2u; recomp_jump(c, 0x6edce8u); return;
}
__attribute__((noinline)) void fn_006edce8(X86 *RECOMP_CTX c) {
    {   /* 006edce8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006edce9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006edcea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006edceb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6edcebu; recomp_jump(c, 0x6edcecu); return;
}
__attribute__((noinline)) void fn_006edcec(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[4]));  /* 006edcec FLD float ptr [ESP] */
    {   /* 006edcef ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006edcf2 RET */
}
__attribute__((noinline)) void fn_006edd80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006edd80 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006edd84 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6edd86u; recomp_jump(c, 0x6edda7u); return; }  /* 006edd86 JE 0x6edda7 */
    c->eip = 0x6edd86u; recomp_jump(c, 0x6edd88u); return;
}
__attribute__((noinline)) void fn_006edd88(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 006edd88 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 006edd8b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0xfffffffcu);  /* 006edd8c LEA ESI,dword ptr [EAX + -0x4] */
    {   /* 006edd8f PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edd94 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edd95 PUSH 0x4c */
        uint32_t v_ = 0x4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edd97 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edd98 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x6edd9du);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x6edd98u; recomp_jump(c, 0x6edd9du); return;
}
__attribute__((noinline)) void fn_006edd9d(X86 *RECOMP_CTX c) {
    {   /* 006edd9d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edd9e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6edda3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6edd9eu; recomp_jump(c, 0x6edda3u); return;
}
__attribute__((noinline)) void fn_006edda3(X86 *RECOMP_CTX c) {
    {   /* 006edda3 ADD ESP,0x4 */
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
    {   /* 006edda6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6edda6u; recomp_jump(c, 0x6edda7u); return;
}
__attribute__((noinline)) void fn_006edda7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006edda7 RET */
}
__attribute__((noinline)) void fn_006edf60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006edf60 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006edf64 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 006edf68 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[1] + c->r[0] * 2u);  /* 006edf6b LEA EAX,dword ptr [ECX + EAX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 006edf6e SHL EAX,0x2 */
    wr32((c->r[0] + 0xb4a020u), (uint32_t)(0x6edb70u));  /* 006edf71 MOV dword ptr [EAX + 0xb4a020],0x6edb70 */
    wr32((c->r[0] + 0xb49f00u), (uint32_t)(0x6ed5a0u));  /* 006edf7b MOV dword ptr [EAX + 0xb49f00],0x6ed5a0 */
    wr32((c->r[0] + 0xb4a140u), (uint32_t)(0x6ed660u));  /* 006edf85 MOV dword ptr [EAX + 0xb4a140],0x6ed660 */
    wr32((c->r[0] + 0xb4a558u), (uint32_t)(0x6ed700u));  /* 006edf8f MOV dword ptr [EAX + 0xb4a558],0x6ed700 */
    wr32((c->r[0] + 0xb4a3a8u), (uint32_t)(0x6ed460u));  /* 006edf99 MOV dword ptr [EAX + 0xb4a3a8],0x6ed460 */
    wr32((c->r[0] + 0xb4a318u), (uint32_t)(0x6ed940u));  /* 006edfa3 MOV dword ptr [EAX + 0xb4a318],0x6ed940 */
    wr32((c->r[0] + 0xb4a0b0u), (uint32_t)(0x6eddb0u));  /* 006edfad MOV dword ptr [EAX + 0xb4a0b0],0x6eddb0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006edfb7 RET */
}
__attribute__((noinline)) void fn_006edfc0(X86 *RECOMP_CTX c) {
    {   /* 006edfc0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edfc1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006edfc2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006edfc6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006edfc7 MOV ESI,ECX */
    {   /* 006edfc9 CALL 0x6e9bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6edfceu);
        recomp_call(c, 0x6e9bb0u);
    }
    c->eip = 0x6edfc9u; recomp_jump(c, 0x6edfceu); return;
}
__attribute__((noinline)) void fn_006edfce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006edfce MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006edfd4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 006edfd6 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006edfda PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edfdb PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x10u);  /* 006edfdd LEA EDX,dword ptr [ESI + 0x10] */
    {   /* 006edfe0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edfe1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 006edfe2 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 006edfea CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6edfedu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6edfeau; recomp_jump(c, 0x6edfedu); return;
}
__attribute__((noinline)) void fn_006edfed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006edfed MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006edff3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 006edff5 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 006edff9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006edffa PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x14u);  /* 006edffc LEA EDX,dword ptr [ESI + 0x14] */
    {   /* 006edfff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee000 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 006ee001 MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 006ee009 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ee00cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ee009u; recomp_jump(c, 0x6ee00cu); return;
}
__attribute__((noinline)) void fn_006ee00c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x21cu));  /* 006ee00c MOV EDI,dword ptr [EDI + 0x21c] */
    {   /* 006ee012 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x38u);  /* 006ee014 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 006ee018 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee019 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee01b ADD ESI,0x18 */
        uint32_t a_ = c->r[6], b_ = 0x18u;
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
    {   /* 006ee01e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee01f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x4u));  /* 006ee020 MOV dword ptr [ESP + 0x48],0x4 */
    {   /* 006ee028 CALL dword ptr [EDI + 0x4] */
        uint32_t t_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ee02bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ee028u; recomp_jump(c, 0x6ee02bu); return;
}
__attribute__((noinline)) void fn_006ee02b(X86 *RECOMP_CTX c) {
    {   /* 006ee02b ADD ESP,0x3c */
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
    {   /* 006ee02e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ee02f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ee030 RET 0x4 */
}
__attribute__((noinline)) void fn_006ee0c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ee0c0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ee0c6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee0c8 PUSH 0x98700b */
        uint32_t v_ = 0x98700bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee0cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ee0ce MOV dword ptr FS:[0x0],ESP */
    {   /* 006ee0d5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee0d6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee0d7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee0d8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 006ee0d9 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[0] = c->r[7];  /* 006ee0dd MOV EAX,EDI */
    c->r[0] = imul2_32_f(c, c->r[0], 0x4cu);  /* 006ee0df IMUL EAX,EAX,0x4c */
    {   /* 006ee0e2 ADD EAX,0x4 */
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
    {   /* 006ee0e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee0e6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee0ebu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ee0e6u; recomp_jump(c, 0x6ee0ebu); return;
}
__attribute__((noinline)) void fn_006ee0eb(X86 *RECOMP_CTX c) {
    {   /* 006ee0eb ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006ee0ee MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006ee0f2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006ee0f4 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ee0fcu; recomp_jump(c, 0x6ee11au); return; }  /* 006ee0fc JE 0x6ee11a */
    c->eip = 0x6ee0fcu; recomp_jump(c, 0x6ee0feu); return;
}
__attribute__((noinline)) void fn_006ee0fe(X86 *RECOMP_CTX c) {
    {   /* 006ee0fe PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee103 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee108 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x4u);  /* 006ee109 LEA ESI,dword ptr [EAX + 0x4] */
    {   /* 006ee10c PUSH 0x4c */
        uint32_t v_ = 0x4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee10e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 006ee10f MOV dword ptr [EAX],EDI */
    {   /* 006ee111 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee116u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6ee111u; recomp_jump(c, 0x6ee116u); return;
}
__attribute__((noinline)) void fn_006ee116(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[6];  /* 006ee116 MOV EBP,ESI */
    c->eip = 0x6ee118u; recomp_jump(c, 0x6ee11cu); return;  /* 006ee118 JMP 0x6ee11c */
}
__attribute__((noinline)) void fn_006ee11a(X86 *RECOMP_CTX c) {
    {   /* 006ee11a XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ee11au; recomp_jump(c, 0x6ee11cu); return;
}
__attribute__((noinline)) void fn_006ee11c(X86 *RECOMP_CTX c) {
    {   /* 006ee11c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006ee11e MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ee126u; recomp_jump(c, 0x6ee13eu); return; }  /* 006ee126 JBE 0x6ee13e */
    c->eip = 0x6ee126u; recomp_jump(c, 0x6ee128u); return;
}
__attribute__((noinline)) void fn_006ee128(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006ee128 MOV EBX,dword ptr [ESP + 0x20] */
    c->r[6] = c->r[5];  /* 006ee12c MOV ESI,EBP */
    c->r[7] = c->r[7];  /* 006ee12e MOV EDI,EDI */
    c->eip = 0x6ee12eu; recomp_jump(c, 0x6ee130u); return;
}
__attribute__((noinline)) void fn_006ee130(X86 *RECOMP_CTX c) {
    {   /* 006ee130 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ee131 MOV ECX,ESI */
    {   /* 006ee133 CALL 0x6edfc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee138u);
        recomp_call(c, 0x6edfc0u);
    }
    c->eip = 0x6ee133u; recomp_jump(c, 0x6ee138u); return;
}
__attribute__((noinline)) void fn_006ee138(X86 *RECOMP_CTX c) {
    {   /* 006ee138 ADD ESI,0x4c */
        uint32_t a_ = c->r[6], b_ = 0x4cu;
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
    {   /* 006ee13b DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6ee13cu; recomp_jump(c, 0x6ee130u); return; }  /* 006ee13c JNE 0x6ee130 */
    c->eip = 0x6ee13cu; recomp_jump(c, 0x6ee13eu); return;
}
__attribute__((noinline)) void fn_006ee13e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006ee13e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006ee142 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ee143 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006ee144 MOV EAX,EBP */
    {   /* 006ee146 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ee147 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ee14e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ee14f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ee152 RET */
}
__attribute__((noinline)) void fn_006ee190(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae77dcu)) & 0xffu);  /* 006ee190 MOV AL,byte ptr [0xae77dc] */
    {   /* 006ee195 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ee197u; recomp_jump(c, 0x6ee19cu); return; }  /* 006ee197 JE 0x6ee19c */
    c->eip = 0x6ee197u; recomp_jump(c, 0x6ee199u); return;
}
__attribute__((noinline)) void fn_006ee199(X86 *RECOMP_CTX c) {
    {   /* 006ee199 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ee19b RET */
}
__attribute__((noinline)) void fn_006ee19c(X86 *RECOMP_CTX c) {
    {   /* 006ee19c PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee19e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0xae77dcu, (uint8_t)(0x1u));  /* 006ee1a0 MOV byte ptr [0xae77dc],0x1 */
    wr32(0xb49fb4u, (uint32_t)(0x6ee0c0u));  /* 006ee1a7 MOV dword ptr [0xb49fb4],0x6ee0c0 */
    wr32(0xb4a4ecu, (uint32_t)(0x6ee160u));  /* 006ee1b1 MOV dword ptr [0xb4a4ec],0x6ee160 */
    wr32(0xb4a45cu, (uint32_t)(0x6ed500u));  /* 006ee1bb MOV dword ptr [0xb4a45c],0x6ed500 */
    wr32(0xb4a284u, (uint32_t)(0x6edd00u));  /* 006ee1c5 MOV dword ptr [0xb4a284],0x6edd00 */
    wr32(0xb4a1f4u, (uint32_t)(0x6edd80u));  /* 006ee1cf MOV dword ptr [0xb4a1f4],0x6edd80 */
    wr8(0xb4a2f9u, (uint8_t)(0x4cu));  /* 006ee1d9 MOV byte ptr [0xb4a2f9],0x4c */
    {   /* 006ee1e0 CALL 0x6edf60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee1e5u);
        recomp_call(c, 0x6edf60u);
    }
    c->eip = 0x6ee1e0u; recomp_jump(c, 0x6ee1e5u); return;
}
__attribute__((noinline)) void fn_006ee1e5(X86 *RECOMP_CTX c) {
    {   /* 006ee1e5 ADD ESP,0x8 */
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
    c->r[0] = 0x1u;  /* 006ee1e8 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ee1ed RET */
}
__attribute__((noinline)) void fn_006ee1f0(X86 *RECOMP_CTX c) {
    {   /* 006ee1f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ee1f1 MOV ESI,ECX */
    {   /* 006ee1f3 CALL 0x6eaee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee1f8u);
        recomp_call(c, 0x6eaee0u);
    }
    c->eip = 0x6ee1f3u; recomp_jump(c, 0x6ee1f8u); return;
}
__attribute__((noinline)) void fn_006ee1f8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006ee1f8 MOV EAX,ESI */
    {   /* 006ee1fa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ee1fb RET */
}
__attribute__((noinline)) void fn_006ee300(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006ee300 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 006ee304 SUB ESP,0x10 */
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
    c->r[1] = (c->r[0] + 0x4u);  /* 006ee307 LEA ECX,dword ptr [EAX + 0x4] */
    {   /* 006ee30a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee30b ADD EAX,0x30 */
        uint32_t a_ = c->r[0], b_ = 0x30u;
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
    {   /* 006ee30e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 006ee30f MOV EAX,dword ptr [ESP + 0x20] */
    c->r[2] = (c->r[0] + 0x20u);  /* 006ee313 LEA EDX,dword ptr [EAX + 0x20] */
    {   /* 006ee316 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee317 ADD EAX,0x4 */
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
    {   /* 006ee31a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 006ee31b MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 006ee31f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 006ee320 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006ee324 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee325 CALL 0x724780 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee32au);
        recomp_call(c, 0x724780u);
    }
    c->eip = 0x6ee325u; recomp_jump(c, 0x6ee32au); return;
}
__attribute__((noinline)) void fn_006ee32a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006ee32a MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 006ee32c MOV EDX,dword ptr [ESP + 0x38] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 006ee330 MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006ee332 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006ee335 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 006ee338 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 006ee33b MOV dword ptr [EDX + 0x8],ECX */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 006ee33e MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[0]));  /* 006ee341 MOV dword ptr [EDX + 0xc],EAX */
    {   /* 006ee344 ADD ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ee347 RET */
}
__attribute__((noinline)) void fn_006ee350(X86 *RECOMP_CTX c) {
    {   /* 006ee350 SUB ESP,0x9c */
        uint32_t a_ = c->r[4], b_ = 0x9cu;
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
    {   /* 006ee356 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xa4u));  /* 006ee357 MOV EBX,dword ptr [ESP + 0xa4] */
    {   /* 006ee35e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee35f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee360 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ee361 MOV ESI,ECX */
    c->r[7] = (c->r[6] + 0x4u);  /* 006ee363 LEA EDI,dword ptr [ESI + 0x4] */
    {   /* 006ee366 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x40u);  /* 006ee367 LEA EAX,dword ptr [ESP + 0x40] */
    {   /* 006ee36b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x4u);  /* 006ee36c LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 006ee36f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x38u);  /* 006ee370 LEA EDX,dword ptr [ESP + 0x38] */
    {   /* 006ee374 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee375 CALL 0x7245d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee37au);
        recomp_call(c, 0x7245d0u);
    }
    c->eip = 0x6ee375u; recomp_jump(c, 0x6ee37au); return;
}
__attribute__((noinline)) void fn_006ee37a(X86 *RECOMP_CTX c) {
    {   /* 006ee37a ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 006ee37d MOV ECX,EAX */
    {   /* 006ee37f CALL 0x724540 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee384u);
        recomp_call(c, 0x724540u);
    }
    c->eip = 0x6ee37fu; recomp_jump(c, 0x6ee384u); return;
}
__attribute__((noinline)) void fn_006ee384(X86 *RECOMP_CTX c) {
    {   /* 006ee384 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x60u);  /* 006ee385 LEA EAX,dword ptr [ESP + 0x60] */
    {   /* 006ee389 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee38a CALL 0x724600 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee38fu);
        recomp_call(c, 0x724600u);
    }
    c->eip = 0x6ee38au; recomp_jump(c, 0x6ee38fu); return;
}
__attribute__((noinline)) void fn_006ee38f(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0xbcu));  /* 006ee38f MOV EBP,dword ptr [ESP + 0xbc] */
    {   /* 006ee396 ADD ESP,0x8 */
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
    c->r[1] = (c->r[5] + 0x4u);  /* 006ee399 LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 006ee39c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x30u);  /* 006ee39d LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 006ee3a1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x44u);  /* 006ee3a2 LEA EAX,dword ptr [ESP + 0x44] */
    {   /* 006ee3a6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee3a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee3a8 CALL 0x7245d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee3adu);
        recomp_call(c, 0x7245d0u);
    }
    c->eip = 0x6ee3a8u; recomp_jump(c, 0x6ee3adu); return;
}
__attribute__((noinline)) void fn_006ee3ad(X86 *RECOMP_CTX c) {
    {   /* 006ee3ad ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 006ee3b0 MOV ECX,EAX */
    {   /* 006ee3b2 CALL 0x724540 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee3b7u);
        recomp_call(c, 0x724540u);
    }
    c->eip = 0x6ee3b2u; recomp_jump(c, 0x6ee3b7u); return;
}
__attribute__((noinline)) void fn_006ee3b7(X86 *RECOMP_CTX c) {
    {   /* 006ee3b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x50u);  /* 006ee3b8 LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 006ee3bc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee3bd CALL 0x724600 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee3c2u);
        recomp_call(c, 0x724600u);
    }
    c->eip = 0x6ee3bdu; recomp_jump(c, 0x6ee3c2u); return;
}
__attribute__((noinline)) void fn_006ee3c2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[5]));  /* 006ee3c2 FLD float ptr [EBP] */
    {   /* 006ee3c5 FSUB float ptr [EBX] */
        double v_ = (double)rdf32(c->r[3]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ee3c7 ADD ESP,0x8 */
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
    c->r[2] = (c->r[4] + 0x5cu);  /* 006ee3ca LEA EDX,dword ptr [ESP + 0x5c] */
    {   /* 006ee3ce PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee3cf FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 006ee3d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x34u);  /* 006ee3d6 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 006ee3da FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006ee3de FLD float ptr [0x9eb4e0] */
    {   /* 006ee3e4 FSUB float ptr [ESI + 0x14] */
        double v_ = (double)rdf32((c->r[6] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ee3e7 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006ee3eb FLD float ptr [0x9eb4e0] */
    {   /* 006ee3f1 FSUB float ptr [ESI + 0x18] */
        double v_ = (double)rdf32((c->r[6] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ee3f4 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[6] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb4e0u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006ee401 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006ee405 FLD float ptr [0x9eb4e0] */
    {   /* 006ee40b FSUB float ptr [ESI + 0x1c] */
        double v_ = (double)rdf32((c->r[6] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ee40e FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[6] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb4e0u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006ee41b FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[6]));  /* 006ee41f FLD float ptr [ESI] */
    {   /* 006ee421 FSUB float ptr [EBX] */
        double v_ = (double)rdf32(c->r[3]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006ee423 FMUL float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ee427 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006ee433 FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ee437 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ee43b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ee43e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee43f CALL 0x773990 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee444u);
        recomp_call(c, 0x773990u);
    }
    c->eip = 0x6ee43fu; recomp_jump(c, 0x6ee444u); return;
}
__attribute__((noinline)) void fn_006ee444(X86 *RECOMP_CTX c) {
    {   /* 006ee444 ADD ESP,0xc */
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
    {   /* 006ee447 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x90u);  /* 006ee448 LEA ECX,dword ptr [ESP + 0x90] */
    {   /* 006ee44f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x54u);  /* 006ee450 LEA EDX,dword ptr [ESP + 0x54] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 006ee454 FLD float ptr [ESP + 0x18] */
    {   /* 006ee458 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee459 FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ee45d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x4cu);  /* 006ee45e LEA EAX,dword ptr [ESP + 0x4c] */
    {   /* 006ee462 FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ee466 FMUL float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ee46a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ee46d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee46e CALL 0x773990 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee473u);
        recomp_call(c, 0x773990u);
    }
    c->eip = 0x6ee46eu; recomp_jump(c, 0x6ee473u); return;
}
__attribute__((noinline)) void fn_006ee473(X86 *RECOMP_CTX c) {
    {   /* 006ee473 ADD ESP,0xc */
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
    c->r[1] = c->r[0];  /* 006ee476 MOV ECX,EAX */
    {   /* 006ee478 CALL 0x7244b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee47du);
        recomp_call(c, 0x7244b0u);
    }
    c->eip = 0x6ee478u; recomp_jump(c, 0x6ee47du); return;
}
__attribute__((noinline)) void fn_006ee47d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x4cu);  /* 006ee47d LEA ECX,dword ptr [ESP + 0x4c] */
    {   /* 006ee481 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x30u);  /* 006ee482 LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 006ee486 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x94u);  /* 006ee487 LEA ECX,dword ptr [ESP + 0x94] */
    {   /* 006ee48e CALL 0x7244e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee493u);
        recomp_call(c, 0x7244e0u);
    }
    c->eip = 0x6ee48eu; recomp_jump(c, 0x6ee493u); return;
}
__attribute__((noinline)) void fn_006ee493(X86 *RECOMP_CTX c) {
    {   /* 006ee493 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x40u);  /* 006ee494 LEA EAX,dword ptr [ESP + 0x40] */
    {   /* 006ee498 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee49d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee49e CALL 0x773990 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee4a3u);
        recomp_call(c, 0x773990u);
    }
    c->eip = 0x6ee49eu; recomp_jump(c, 0x6ee4a3u); return;
}
__attribute__((noinline)) void fn_006ee4a3(X86 *RECOMP_CTX c) {
    {   /* 006ee4a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8cu);  /* 006ee4a4 LEA ECX,dword ptr [ESP + 0x8c] */
    {   /* 006ee4ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee4ac CALL 0x7739e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee4b1u);
        recomp_call(c, 0x7739e0u);
    }
    c->eip = 0x6ee4acu; recomp_jump(c, 0x6ee4b1u); return;
}
__attribute__((noinline)) void fn_006ee4b1(X86 *RECOMP_CTX c) {
    {   /* 006ee4b1 ADD ESP,0x14 */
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
    {   /* 006ee4b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x70u);  /* 006ee4b5 LEA EDX,dword ptr [ESP + 0x70] */
    {   /* 006ee4b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006ee4ba MOV ECX,EDI */
    {   /* 006ee4bc CALL 0x724540 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee4c1u);
        recomp_call(c, 0x724540u);
    }
    c->eip = 0x6ee4bcu; recomp_jump(c, 0x6ee4c1u); return;
}
__attribute__((noinline)) void fn_006ee4c1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006ee4c1 MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[6] + 0x20u);  /* 006ee4c3 LEA ECX,dword ptr [ESI + 0x20] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006ee4c6 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006ee4c8 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006ee4cb MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 006ee4ce MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006ee4d1 MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 006ee4d4 MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 006ee4d7 MOV dword ptr [ECX + 0xc],EAX */
    fpush(c, (double)rdf32(c->r[5]));  /* 006ee4da FLD float ptr [EBP] */
    {   /* 006ee4dd FSUB float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 006ee4df LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 006ee4e3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee4e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee4e5 FMUL float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = (c->r[4] + 0x74u);  /* 006ee4e9 LEA EDX,dword ptr [ESP + 0x74] */
    {   /* 006ee4ed FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006ee4f9 FMUL float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ee4fd FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ee501 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ee504 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee505 CALL 0x773990 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee50au);
        recomp_call(c, 0x773990u);
    }
    c->eip = 0x6ee505u; recomp_jump(c, 0x6ee50au); return;
}
__attribute__((noinline)) void fn_006ee50a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006ee512 ADD ESP,0xc */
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
    {   /* 006ee515 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xa0u);  /* 006ee516 LEA EAX,dword ptr [ESP + 0xa0] */
    {   /* 006ee51d FMUL float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ee521 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 006ee522 LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 006ee526 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee527 FMUL float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006ee52b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x8cu);  /* 006ee52c LEA EDX,dword ptr [ESP + 0x8c] */
    {   /* 006ee533 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006ee536 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee537 CALL 0x773990 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee53cu);
        recomp_call(c, 0x773990u);
    }
    c->eip = 0x6ee537u; recomp_jump(c, 0x6ee53cu); return;
}
__attribute__((noinline)) void fn_006ee53c(X86 *RECOMP_CTX c) {
    {   /* 006ee53c ADD ESP,0xc */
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
    c->r[1] = c->r[0];  /* 006ee53f MOV ECX,EAX */
    {   /* 006ee541 CALL 0x7244b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee546u);
        recomp_call(c, 0x7244b0u);
    }
    c->eip = 0x6ee541u; recomp_jump(c, 0x6ee546u); return;
}
__attribute__((noinline)) void fn_006ee546(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x9cu);  /* 006ee546 LEA EAX,dword ptr [ESP + 0x9c] */
    {   /* 006ee54d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x70u);  /* 006ee54e LEA ECX,dword ptr [ESP + 0x70] */
    {   /* 006ee552 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x64u);  /* 006ee553 LEA ECX,dword ptr [ESP + 0x64] */
    {   /* 006ee557 CALL 0x7244e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee55cu);
        recomp_call(c, 0x7244e0u);
    }
    c->eip = 0x6ee557u; recomp_jump(c, 0x6ee55cu); return;
}
__attribute__((noinline)) void fn_006ee55c(X86 *RECOMP_CTX c) {
    {   /* 006ee55c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x80u);  /* 006ee55d LEA EDX,dword ptr [ESP + 0x80] */
    {   /* 006ee564 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee569 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee56a CALL 0x773990 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee56fu);
        recomp_call(c, 0x773990u);
    }
    c->eip = 0x6ee56au; recomp_jump(c, 0x6ee56fu); return;
}
__attribute__((noinline)) void fn_006ee56f(X86 *RECOMP_CTX c) {
    {   /* 006ee56f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x3cu);  /* 006ee570 LEA EAX,dword ptr [ESP + 0x3c] */
    {   /* 006ee574 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee575 CALL 0x7739e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee57au);
        recomp_call(c, 0x7739e0u);
    }
    c->eip = 0x6ee575u; recomp_jump(c, 0x6ee57au); return;
}
__attribute__((noinline)) void fn_006ee57a(X86 *RECOMP_CTX c) {
    {   /* 006ee57a ADD ESP,0x14 */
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
    {   /* 006ee57d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x40u);  /* 006ee57e LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 006ee582 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006ee583 MOV ECX,EDI */
    {   /* 006ee585 CALL 0x724540 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee58au);
        recomp_call(c, 0x724540u);
    }
    c->eip = 0x6ee585u; recomp_jump(c, 0x6ee58au); return;
}
__attribute__((noinline)) void fn_006ee58a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006ee58a MOV EDX,dword ptr [EAX] */
    {   /* 006ee58c ADD ESI,0x30 */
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
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 006ee58f MOV dword ptr [ESI],EDX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006ee591 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 006ee594 MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 006ee597 MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 006ee59a MOV dword ptr [ESI + 0x8],EDX */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 006ee59d MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 006ee5a0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 006ee5a1 MOV dword ptr [ESI + 0xc],EAX */
    {   /* 006ee5a4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ee5a5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006ee5a6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ee5a7 ADD ESP,0x9c */
        uint32_t a_ = c->r[4], b_ = 0x9cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006ee5ad RET 0x8 */
}
__attribute__((noinline)) void fn_006ee5b0(X86 *RECOMP_CTX c) {
    {   /* 006ee5b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 006ee5b1 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 006ee5b5 CMP EBX,0x2 */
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
    if (c->eflags_cf) { c->eip = 0x6ee5b8u; recomp_jump(c, 0x6ee623u); return; }  /* 006ee5b8 JB 0x6ee623 */
    c->eip = 0x6ee5b8u; recomp_jump(c, 0x6ee5bau); return;
}
__attribute__((noinline)) void fn_006ee5ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006ee5ba MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 006ee5be PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 006ee5bf MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 006ee5c3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee5c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee5c5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee5c6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee5c7 CALL 0x6eac30 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee5ccu);
        recomp_call(c, 0x6eac30u);
    }
    c->eip = 0x6ee5c7u; recomp_jump(c, 0x6ee5ccu); return;
}
__attribute__((noinline)) void fn_006ee5cc(X86 *RECOMP_CTX c) {
    {   /* 006ee5cc ADD ESP,0xc */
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
    c->r[1] = (c->r[6] + 0x40u);  /* 006ee5cf LEA ECX,dword ptr [ESI + 0x40] */
    {   /* 006ee5d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee5d3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ee5d4 MOV ECX,ESI */
    {   /* 006ee5d6 CALL 0x6ee350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee5dbu);
        recomp_call(c, 0x6ee350u);
    }
    c->eip = 0x6ee5d6u; recomp_jump(c, 0x6ee5dbu); return;
}
__attribute__((noinline)) void fn_006ee5db(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[3] + 0xffffffffu);  /* 006ee5db LEA EDI,dword ptr [EBX + -0x1] */
    {   /* 006ee5de CMP EDI,0x1 */
        uint32_t a_ = c->r[7], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ee5e1u; recomp_jump(c, 0x6ee60cu); return; }  /* 006ee5e1 JBE 0x6ee60c */
    c->eip = 0x6ee5e1u; recomp_jump(c, 0x6ee5e3u); return;
}
__attribute__((noinline)) void fn_006ee5e3(X86 *RECOMP_CTX c) {
    {   /* 006ee5e3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[6];  /* 006ee5e4 MOV EAX,ESI */
    c->r[5] = (c->r[7] + 0xffffffffu);  /* 006ee5e6 LEA EBP,dword ptr [EDI + -0x1] */
    c->r[4] = c->r[4];  /* 006ee5e9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x6ee5e9u; recomp_jump(c, 0x6ee5f0u); return;
}
__attribute__((noinline)) void fn_006ee5f0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x80u);  /* 006ee5f0 LEA EDX,dword ptr [EAX + 0x80] */
    c->r[3] = (c->r[0] + 0x40u);  /* 006ee5f6 LEA EBX,dword ptr [EAX + 0x40] */
    {   /* 006ee5f9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee5fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006ee5fb MOV ECX,EBX */
    {   /* 006ee5fd CALL 0x6ee350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee602u);
        recomp_call(c, 0x6ee350u);
    }
    c->eip = 0x6ee5fdu; recomp_jump(c, 0x6ee602u); return;
}
__attribute__((noinline)) void fn_006ee602(X86 *RECOMP_CTX c) {
    {   /* 006ee602 DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[3];  /* 006ee603 MOV EAX,EBX */
    if (!c->eflags_zf) { c->eip = 0x6ee605u; recomp_jump(c, 0x6ee5f0u); return; }  /* 006ee605 JNE 0x6ee5f0 */
    c->eip = 0x6ee605u; recomp_jump(c, 0x6ee607u); return;
}
__attribute__((noinline)) void fn_006ee607(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 006ee607 MOV EBX,dword ptr [ESP + 0x18] */
    {   /* 006ee60b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6ee60bu; recomp_jump(c, 0x6ee60cu); return;
}
__attribute__((noinline)) void fn_006ee60c(X86 *RECOMP_CTX c) {
    {   /* 006ee60c ADD EBX,-0x2 */
        uint32_t a_ = c->r[3], b_ = 0xfffffffeu;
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
    c->r[7] = shl32_f(c, c->r[7], 0x6u);  /* 006ee60f SHL EDI,0x6 */
    c->r[1] = (c->r[7] + c->r[6]);  /* 006ee612 LEA ECX,dword ptr [EDI + ESI*0x1] */
    c->r[3] = shl32_f(c, c->r[3], 0x6u);  /* 006ee615 SHL EBX,0x6 */
    {   /* 006ee618 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee619 ADD EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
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
    {   /* 006ee61b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee61c CALL 0x6ee350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee621u);
        recomp_call(c, 0x6ee350u);
    }
    c->eip = 0x6ee61cu; recomp_jump(c, 0x6ee621u); return;
}
__attribute__((noinline)) void fn_006ee621(X86 *RECOMP_CTX c) {
    {   /* 006ee621 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ee622 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6ee622u; recomp_jump(c, 0x6ee623u); return;
}
__attribute__((noinline)) void fn_006ee623(X86 *RECOMP_CTX c) {
    {   /* 006ee623 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ee624 RET */
}
__attribute__((noinline)) void fn_006ee860(X86 *RECOMP_CTX c) {
    {   /* 006ee860 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee861 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006ee862 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006ee866 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ee867 MOV ESI,ECX */
    {   /* 006ee869 CALL 0x6ebbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee86eu);
        recomp_call(c, 0x6ebbe0u);
    }
    c->eip = 0x6ee869u; recomp_jump(c, 0x6ee86eu); return;
}
__attribute__((noinline)) void fn_006ee86e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006ee86e MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006ee874 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 006ee876 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006ee87a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee87b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x14u);  /* 006ee87d LEA EDX,dword ptr [ESI + 0x14] */
    {   /* 006ee880 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee881 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 006ee882 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 006ee88a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ee88du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ee88au; recomp_jump(c, 0x6ee88du); return;
}
__attribute__((noinline)) void fn_006ee88d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006ee88d MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006ee893 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 006ee895 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 006ee899 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee89a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x18u);  /* 006ee89c LEA EDX,dword ptr [ESI + 0x18] */
    {   /* 006ee89f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee8a0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 006ee8a1 MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 006ee8a9 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ee8acu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ee8a9u; recomp_jump(c, 0x6ee8acu); return;
}
__attribute__((noinline)) void fn_006ee8ac(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x21cu));  /* 006ee8ac MOV EDI,dword ptr [EDI + 0x21c] */
    {   /* 006ee8b2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x38u);  /* 006ee8b4 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 006ee8b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee8b9 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee8bb ADD ESI,0x1c */
        uint32_t a_ = c->r[6], b_ = 0x1cu;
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
    {   /* 006ee8be PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee8bf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x4u));  /* 006ee8c0 MOV dword ptr [ESP + 0x48],0x4 */
    {   /* 006ee8c8 CALL dword ptr [EDI + 0x4] */
        uint32_t t_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ee8cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ee8c8u; recomp_jump(c, 0x6ee8cbu); return;
}
__attribute__((noinline)) void fn_006ee8cb(X86 *RECOMP_CTX c) {
    {   /* 006ee8cb ADD ESP,0x3c */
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
    {   /* 006ee8ce POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ee8cf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ee8d0 RET 0x4 */
}
__attribute__((noinline)) void fn_006ee960(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ee960 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ee966 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee968 PUSH 0x98706b */
        uint32_t v_ = 0x98706bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee96d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ee96e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ee975 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee976 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee977 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee978 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 006ee979 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[0] = c->r[7];  /* 006ee97d MOV EAX,EDI */
    c->r[0] = shl32_f(c, c->r[0], 0x6u);  /* 006ee97f SHL EAX,0x6 */
    {   /* 006ee982 ADD EAX,0x4 */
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
    {   /* 006ee985 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee986 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee98bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ee986u; recomp_jump(c, 0x6ee98bu); return;
}
__attribute__((noinline)) void fn_006ee98b(X86 *RECOMP_CTX c) {
    {   /* 006ee98b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006ee98e MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006ee992 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006ee994 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ee99cu; recomp_jump(c, 0x6ee9bau); return; }  /* 006ee99c JE 0x6ee9ba */
    c->eip = 0x6ee99cu; recomp_jump(c, 0x6ee99eu); return;
}
__attribute__((noinline)) void fn_006ee99e(X86 *RECOMP_CTX c) {
    {   /* 006ee99e PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee9a3 PUSH 0x6ee1f0 */
        uint32_t v_ = 0x6ee1f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee9a8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x4u);  /* 006ee9a9 LEA ESI,dword ptr [EAX + 0x4] */
    {   /* 006ee9ac PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ee9ae PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 006ee9af MOV dword ptr [EAX],EDI */
    {   /* 006ee9b1 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee9b6u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6ee9b1u; recomp_jump(c, 0x6ee9b6u); return;
}
__attribute__((noinline)) void fn_006ee9b6(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[6];  /* 006ee9b6 MOV EBP,ESI */
    c->eip = 0x6ee9b8u; recomp_jump(c, 0x6ee9bcu); return;  /* 006ee9b8 JMP 0x6ee9bc */
}
__attribute__((noinline)) void fn_006ee9ba(X86 *RECOMP_CTX c) {
    {   /* 006ee9ba XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ee9bau; recomp_jump(c, 0x6ee9bcu); return;
}
__attribute__((noinline)) void fn_006ee9bc(X86 *RECOMP_CTX c) {
    {   /* 006ee9bc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006ee9be MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ee9c6u; recomp_jump(c, 0x6ee9deu); return; }  /* 006ee9c6 JBE 0x6ee9de */
    c->eip = 0x6ee9c6u; recomp_jump(c, 0x6ee9c8u); return;
}
__attribute__((noinline)) void fn_006ee9c8(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006ee9c8 MOV EBX,dword ptr [ESP + 0x20] */
    c->r[6] = c->r[5];  /* 006ee9cc MOV ESI,EBP */
    c->r[7] = c->r[7];  /* 006ee9ce MOV EDI,EDI */
    c->eip = 0x6ee9ceu; recomp_jump(c, 0x6ee9d0u); return;
}
__attribute__((noinline)) void fn_006ee9d0(X86 *RECOMP_CTX c) {
    {   /* 006ee9d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ee9d1 MOV ECX,ESI */
    {   /* 006ee9d3 CALL 0x6ee860 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ee9d8u);
        recomp_call(c, 0x6ee860u);
    }
    c->eip = 0x6ee9d3u; recomp_jump(c, 0x6ee9d8u); return;
}
__attribute__((noinline)) void fn_006ee9d8(X86 *RECOMP_CTX c) {
    {   /* 006ee9d8 ADD ESI,0x40 */
        uint32_t a_ = c->r[6], b_ = 0x40u;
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
    {   /* 006ee9db DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6ee9dcu; recomp_jump(c, 0x6ee9d0u); return; }  /* 006ee9dc JNE 0x6ee9d0 */
    c->eip = 0x6ee9dcu; recomp_jump(c, 0x6ee9deu); return;
}
__attribute__((noinline)) void fn_006ee9de(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006ee9de MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006ee9e2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ee9e3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006ee9e4 MOV EAX,EBP */
    {   /* 006ee9e6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ee9e7 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ee9ee POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ee9ef ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ee9f2 RET */
}
__attribute__((noinline)) void fn_006eea30(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae7838u)) & 0xffu);  /* 006eea30 MOV CL,byte ptr [0xae7838] */
    {   /* 006eea36 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006eea38 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6eea3au; recomp_jump(c, 0x6eea3du); return; }  /* 006eea3a JE 0x6eea3d */
    c->eip = 0x6eea3au; recomp_jump(c, 0x6eea3cu); return;
}
__attribute__((noinline)) void fn_006eea3c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eea3c RET */
}
__attribute__((noinline)) void fn_006eea3d(X86 *RECOMP_CTX c) {
    wr32(0xb4a05cu, (uint32_t)(c->r[0]));  /* 006eea3d MOV dword ptr [0xb4a05c],EAX */
    wr32(0xb4a17cu, (uint32_t)(c->r[0]));  /* 006eea42 MOV dword ptr [0xb4a17c],EAX */
    wr32(0xb4a594u, (uint32_t)(c->r[0]));  /* 006eea47 MOV dword ptr [0xb4a594],EAX */
    wr8(0xae7838u, (uint8_t)(0x1u));  /* 006eea4c MOV byte ptr [0xae7838],0x1 */
    wr32(0xb49fccu, (uint32_t)(0x6ee960u));  /* 006eea53 MOV dword ptr [0xb49fcc],0x6ee960 */
    wr32(0xb4a504u, (uint32_t)(0x6eea00u));  /* 006eea5d MOV dword ptr [0xb4a504],0x6eea00 */
    wr32(0xb4a474u, (uint32_t)(0x6ee280u));  /* 006eea67 MOV dword ptr [0xb4a474],0x6ee280 */
    wr32(0xb4a29cu, (uint32_t)(0x6ee630u));  /* 006eea71 MOV dword ptr [0xb4a29c],0x6ee630 */
    wr32(0xb4a20cu, (uint32_t)(0x6ea2c0u));  /* 006eea7b MOV dword ptr [0xb4a20c],0x6ea2c0 */
    wr8(0xb4a2ffu, (uint8_t)(0x40u));  /* 006eea85 MOV byte ptr [0xb4a2ff],0x40 */
    wr32(0xb49f3cu, (uint32_t)(0x6ee300u));  /* 006eea8c MOV dword ptr [0xb49f3c],0x6ee300 */
    wr32(0xb4a3e4u, (uint32_t)(0x6ee200u));  /* 006eea96 MOV dword ptr [0xb4a3e4],0x6ee200 */
    wr32(0xb4a354u, (uint32_t)(0x6ee5b0u));  /* 006eeaa0 MOV dword ptr [0xb4a354],0x6ee5b0 */
    wr32(0xb4a0ecu, (uint32_t)(0x6ee6b0u));  /* 006eeaaa MOV dword ptr [0xb4a0ec],0x6ee6b0 */
    c->r[0] = 0x1u;  /* 006eeab4 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eeab9 RET */
}
__attribute__((noinline)) void fn_006eeb40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006eeb40 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006eeb44 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 006eeb47 MOV EAX,dword ptr [EAX + 0x14] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 006eeb4a MOV dword ptr [ESP + 0xc],ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006eeb4e MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 006eeb52 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 006eeb55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[1] + 0x18u));  /* 006eeb56 MOV EAX,dword ptr [ECX + 0x18] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 006eeb59 MOV dword ptr [ESP + 0xc],EDX */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006eeb5d MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006eeb61 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 006eeb65 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 006eeb66 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 006eeb6a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eeb6b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eeb6c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eeb6d CALL 0x773860 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eeb72u);
        recomp_call(c, 0x773860u);
    }
    c->eip = 0x6eeb6du; recomp_jump(c, 0x6eeb72u); return;
}
__attribute__((noinline)) void fn_006eeb72(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 006eeb72 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 006eeb76 FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eeb78 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eeb7b RET */
}
__attribute__((noinline)) void fn_006eebc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006eebc0 MOV EAX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 006eebc4 FLD float ptr [EAX + 0x4] */
    {   /* 006eebc7 FSUB float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 006eebcb FLD float ptr [ESP + 0xc] */
    {   /* 006eebcf FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb4e0u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006eebdb FLD float ptr [0x9eb4e0] */
    {   /* 006eebe1 FSUB float ptr [EAX + 0x10] */
        double v_ = (double)rdf32((c->r[0] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006eebe4 FLD float ptr [0x9eb4e0] */
    {   /* 006eebea FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006eebed FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb4e0u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006eebfc FMUL ST1 */
    {   /* 006eebfe FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006eec02 FLD float ptr [0x9eb4e0] */
    {   /* 006eec08 FSUB float ptr [EAX + 0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006eec0b FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006eec15 FDIVR float ptr [0x9f5b50] */
        double v_ = (double)rdf32(0x9f5b50u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 006eec1b FLD float ptr [ESP + 0x4] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 006eec1f FMUL ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 5)));  /* 006eec21 FMUL ST5 */
    fpush_st(c, 2);  /* 006eec23 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 5)));  /* 006eec25 FMUL ST5 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 7)));  /* 006eec27 FMUL ST7 */
    {   /* 006eec29 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006eec2b FMUL ST1 */
    {   /* 006eec2d FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006eec31 FSTP float ptr [EAX + 0x14] */
        wrf32((c->r[0] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006eec34 FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 006eec36 FMUL ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 006eec38 FMUL ST4 */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 006eec3a FLD float ptr [ESP + 0x4] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 006eec3e FMUL ST4 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 6)));  /* 006eec40 FMUL ST6 */
    {   /* 006eec42 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006eec44 FMUL ST1 */
    {   /* 006eec46 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006eec4a FSTP float ptr [EAX + 0x18] */
        wrf32((c->r[0] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 006eec4d FSTP ST0 */
    fdrop(c);  /* 006eec4f FSTP ST0 */
    fdrop(c);  /* 006eec51 FSTP ST0 */
    fdrop(c);  /* 006eec53 FSTP ST0 */
    fdrop(c);  /* 006eec55 FSTP ST0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eec57 RET */
}
__attribute__((noinline)) void fn_006eec60(X86 *RECOMP_CTX c) {
    {   /* 006eec60 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 006eec61 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 006eec65 CMP EBX,0x2 */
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
    if (c->eflags_cf) { c->eip = 0x6eec68u; recomp_jump(c, 0x6eed09u); return; }  /* 006eec68 JB 0x6eed09 */
    c->eip = 0x6eec68u; recomp_jump(c, 0x6eec6eu); return;
}
__attribute__((noinline)) void fn_006eec6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006eec6e MOV ECX,dword ptr [ESP + 0x8] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 006eec72 FLD float ptr [ECX + 0x4] */
    c->r[0] = rd32((c->r[1] + 0x20u));  /* 006eec75 MOV EAX,dword ptr [ECX + 0x20] */
    {   /* 006eec78 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006eec79 FADD ST0,ST0 */
    {   /* 006eec7b PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eec80 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eec85 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eec86 FSUB float ptr [ECX + 0x20] */
        double v_ = (double)rdf32((c->r[1] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006eec89 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eec8a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eec8d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eec8e CALL 0x6eebc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eec93u);
        recomp_call(c, 0x6eebc0u);
    }
    c->eip = 0x6eec8eu; recomp_jump(c, 0x6eec93u); return;
}
__attribute__((noinline)) void fn_006eec93(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0xffffffffu);  /* 006eec93 LEA ESI,dword ptr [EBX + -0x1] */
    {   /* 006eec96 ADD ESP,0x14 */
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
    {   /* 006eec99 CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6eec9cu; recomp_jump(c, 0x6eecd4u); return; }  /* 006eec9c JBE 0x6eecd4 */
    c->eip = 0x6eec9cu; recomp_jump(c, 0x6eec9eu); return;
}
__attribute__((noinline)) void fn_006eec9e(X86 *RECOMP_CTX c) {
    {   /* 006eec9e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eec9f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[1];  /* 006eeca0 MOV EAX,ECX */
    c->r[7] = (c->r[6] + 0xffffffffu);  /* 006eeca2 LEA EDI,dword ptr [ESI + -0x1] */
    c->eip = 0x6eeca2u; recomp_jump(c, 0x6eeca5u); return;
}
__attribute__((noinline)) void fn_006eeca5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x38u)));  /* 006eeca5 FLD float ptr [EAX + 0x38] */
    c->r[5] = rd32((c->r[0] + 0x3cu));  /* 006eeca8 MOV EBP,dword ptr [EAX + 0x3c] */
    {   /* 006eecab FSUB float ptr [EAX + 0x1c] */
        double v_ = (double)rdf32((c->r[0] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = (c->r[0] + 0x1cu);  /* 006eecae LEA EDX,dword ptr [EAX + 0x1c] */
    {   /* 006eecb1 SUB ESP,0x8 */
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
    {   /* 006eecb4 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[2]));  /* 006eecb8 FLD float ptr [EDX] */
    {   /* 006eecba FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 006eecbc MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 006eecbf FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eecc2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eecc3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eecc4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eecc5 CALL 0x6eebc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eeccau);
        recomp_call(c, 0x6eebc0u);
    }
    c->eip = 0x6eecc5u; recomp_jump(c, 0x6eeccau); return;
}
__attribute__((noinline)) void fn_006eecca(X86 *RECOMP_CTX c) {
    {   /* 006eecca ADD ESP,0x14 */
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
    {   /* 006eeccd DEC EDI */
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
    c->r[0] = c->r[2];  /* 006eecce MOV EAX,EDX */
    if (!c->eflags_zf) { c->eip = 0x6eecd0u; recomp_jump(c, 0x6eeca5u); return; }  /* 006eecd0 JNE 0x6eeca5 */
    c->eip = 0x6eecd0u; recomp_jump(c, 0x6eecd2u); return;
}
__attribute__((noinline)) void fn_006eecd2(X86 *RECOMP_CTX c) {
    {   /* 006eecd2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006eecd3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6eecd3u; recomp_jump(c, 0x6eecd4u); return;
}
__attribute__((noinline)) void fn_006eecd4(X86 *RECOMP_CTX c) {
    c->r[6] = imul2_32_f(c, c->r[6], 0x1cu);  /* 006eecd4 IMUL ESI,ESI,0x1c */
    fpush(c, (double)rdf32((c->r[6] + c->r[1] + 0x4u)));  /* 006eecd7 FLD float ptr [ESI + ECX*0x1 + 0x4] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 006eecdb FADD ST0,ST0 */
    c->r[0] = (c->r[3] + 0xfffffffeu);  /* 006eecdd LEA EAX,dword ptr [EBX + -0x2] */
    c->r[0] = imul2_32_f(c, c->r[0], 0x1cu);  /* 006eece0 IMUL EAX,EAX,0x1c */
    {   /* 006eece3 FSUB float ptr [EAX + ECX*0x1 + 0x4] */
        double v_ = (double)rdf32((c->r[0] + c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = (c->r[6] + c->r[1]);  /* 006eece7 LEA EDX,dword ptr [ESI + ECX*0x1] */
    {   /* 006eecea PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] + c->r[1] + 0x4u);  /* 006eecef LEA EAX,dword ptr [EAX + ECX*0x1 + 0x4] */
    {   /* 006eecf3 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eecf8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[0]);  /* 006eecf9 MOV ECX,dword ptr [EAX] */
    {   /* 006eecfb FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006eecfe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eecff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eed00 CALL 0x6eebc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eed05u);
        recomp_call(c, 0x6eebc0u);
    }
    c->eip = 0x6eed00u; recomp_jump(c, 0x6eed05u); return;
}
__attribute__((noinline)) void fn_006eed05(X86 *RECOMP_CTX c) {
    {   /* 006eed05 ADD ESP,0x14 */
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
    {   /* 006eed08 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6eed08u; recomp_jump(c, 0x6eed09u); return;
}
__attribute__((noinline)) void fn_006eed09(X86 *RECOMP_CTX c) {
    {   /* 006eed09 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eed0a RET */
}
__attribute__((noinline)) void fn_006eed90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006eed90 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006eed94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6eed96u; recomp_jump(c, 0x6eedb7u); return; }  /* 006eed96 JE 0x6eedb7 */
    c->eip = 0x6eed96u; recomp_jump(c, 0x6eed98u); return;
}
__attribute__((noinline)) void fn_006eed98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 006eed98 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 006eed9b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0xfffffffcu);  /* 006eed9c LEA ESI,dword ptr [EAX + -0x4] */
    {   /* 006eed9f PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eeda4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eeda5 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eeda7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eeda8 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x6eedadu);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x6eeda8u; recomp_jump(c, 0x6eedadu); return;
}
__attribute__((noinline)) void fn_006eedad(X86 *RECOMP_CTX c) {
    {   /* 006eedad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eedae CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eedb3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6eedaeu; recomp_jump(c, 0x6eedb3u); return;
}
__attribute__((noinline)) void fn_006eedb3(X86 *RECOMP_CTX c) {
    {   /* 006eedb3 ADD ESP,0x4 */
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
    {   /* 006eedb6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6eedb6u; recomp_jump(c, 0x6eedb7u); return;
}
__attribute__((noinline)) void fn_006eedb7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006eedb7 RET */
}
__attribute__((noinline)) void fn_006eef50(X86 *RECOMP_CTX c) {
    {   /* 006eef50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eef51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006eef52 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006eef56 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006eef57 MOV ESI,ECX */
    {   /* 006eef59 CALL 0x6e9050 */
        c->r[4] -= 4; wr32(c->r[4], 0x6eef5eu);
        recomp_call(c, 0x6e9050u);
    }
    c->eip = 0x6eef59u; recomp_jump(c, 0x6eef5eu); return;
}
__attribute__((noinline)) void fn_006eef5e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006eef5e MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006eef64 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 006eef66 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006eef6a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eef6b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x8u);  /* 006eef6d LEA EDX,dword ptr [ESI + 0x8] */
    {   /* 006eef70 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eef71 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 006eef72 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 006eef7a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6eef7du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6eef7au; recomp_jump(c, 0x6eef7du); return;
}
__attribute__((noinline)) void fn_006eef7d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 006eef7d MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 006eef83 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 006eef85 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 006eef89 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eef8a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0xcu);  /* 006eef8c LEA EDX,dword ptr [ESI + 0xc] */
    {   /* 006eef8f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eef90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 006eef91 MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 006eef99 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6eef9cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6eef99u; recomp_jump(c, 0x6eef9cu); return;
}
__attribute__((noinline)) void fn_006eef9c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x21cu));  /* 006eef9c MOV EDI,dword ptr [EDI + 0x21c] */
    {   /* 006eefa2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x38u);  /* 006eefa4 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 006eefa8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eefa9 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eefab ADD ESI,0x10 */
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
    {   /* 006eefae PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006eefaf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x4u));  /* 006eefb0 MOV dword ptr [ESP + 0x48],0x4 */
    {   /* 006eefb8 CALL dword ptr [EDI + 0x4] */
        uint32_t t_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6eefbbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6eefb8u; recomp_jump(c, 0x6eefbbu); return;
}
__attribute__((noinline)) void fn_006eefbb(X86 *RECOMP_CTX c) {
    {   /* 006eefbb ADD ESP,0x3c */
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
    {   /* 006eefbe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006eefbf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006eefc0 RET 0x4 */
}
__attribute__((noinline)) void fn_006ef050(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ef050 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ef056 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef058 PUSH 0x9870cb */
        uint32_t v_ = 0x9870cbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef05d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ef05e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ef065 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef066 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef067 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef068 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 006ef069 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[0] = c->r[7];  /* 006ef06d MOV EAX,EDI */
    c->r[0] = imul2_32_f(c, c->r[0], 0x1cu);  /* 006ef06f IMUL EAX,EAX,0x1c */
    {   /* 006ef072 ADD EAX,0x4 */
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
    {   /* 006ef075 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef076 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ef07bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ef076u; recomp_jump(c, 0x6ef07bu); return;
}
__attribute__((noinline)) void fn_006ef07b(X86 *RECOMP_CTX c) {
    {   /* 006ef07b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006ef07e MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006ef082 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006ef084 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ef08cu; recomp_jump(c, 0x6ef0aau); return; }  /* 006ef08c JE 0x6ef0aa */
    c->eip = 0x6ef08cu; recomp_jump(c, 0x6ef08eu); return;
}
__attribute__((noinline)) void fn_006ef08e(X86 *RECOMP_CTX c) {
    {   /* 006ef08e PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef093 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef098 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x4u);  /* 006ef099 LEA ESI,dword ptr [EAX + 0x4] */
    {   /* 006ef09c PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef09e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 006ef09f MOV dword ptr [EAX],EDI */
    {   /* 006ef0a1 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6ef0a6u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6ef0a1u; recomp_jump(c, 0x6ef0a6u); return;
}
__attribute__((noinline)) void fn_006ef0a6(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[6];  /* 006ef0a6 MOV EBP,ESI */
    c->eip = 0x6ef0a8u; recomp_jump(c, 0x6ef0acu); return;  /* 006ef0a8 JMP 0x6ef0ac */
}
__attribute__((noinline)) void fn_006ef0aa(X86 *RECOMP_CTX c) {
    {   /* 006ef0aa XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ef0aau; recomp_jump(c, 0x6ef0acu); return;
}
__attribute__((noinline)) void fn_006ef0ac(X86 *RECOMP_CTX c) {
    {   /* 006ef0ac TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006ef0ae MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ef0b6u; recomp_jump(c, 0x6ef0ceu); return; }  /* 006ef0b6 JBE 0x6ef0ce */
    c->eip = 0x6ef0b6u; recomp_jump(c, 0x6ef0b8u); return;
}
__attribute__((noinline)) void fn_006ef0b8(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006ef0b8 MOV EBX,dword ptr [ESP + 0x20] */
    c->r[6] = c->r[5];  /* 006ef0bc MOV ESI,EBP */
    c->r[7] = c->r[7];  /* 006ef0be MOV EDI,EDI */
    c->eip = 0x6ef0beu; recomp_jump(c, 0x6ef0c0u); return;
}
__attribute__((noinline)) void fn_006ef0c0(X86 *RECOMP_CTX c) {
    {   /* 006ef0c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ef0c1 MOV ECX,ESI */
    {   /* 006ef0c3 CALL 0x6eef50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ef0c8u);
        recomp_call(c, 0x6eef50u);
    }
    c->eip = 0x6ef0c3u; recomp_jump(c, 0x6ef0c8u); return;
}
__attribute__((noinline)) void fn_006ef0c8(X86 *RECOMP_CTX c) {
    {   /* 006ef0c8 ADD ESI,0x1c */
        uint32_t a_ = c->r[6], b_ = 0x1cu;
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
    {   /* 006ef0cb DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6ef0ccu; recomp_jump(c, 0x6ef0c0u); return; }  /* 006ef0cc JNE 0x6ef0c0 */
    c->eip = 0x6ef0ccu; recomp_jump(c, 0x6ef0ceu); return;
}
__attribute__((noinline)) void fn_006ef0ce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006ef0ce MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006ef0d2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ef0d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006ef0d4 MOV EAX,EBP */
    {   /* 006ef0d6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ef0d7 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ef0de POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ef0df ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef0e2 RET */
}
__attribute__((noinline)) void fn_006ef120(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae7894u)) & 0xffu);  /* 006ef120 MOV CL,byte ptr [0xae7894] */
    {   /* 006ef126 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ef128 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ef12au; recomp_jump(c, 0x6ef12du); return; }  /* 006ef12a JE 0x6ef12d */
    c->eip = 0x6ef12au; recomp_jump(c, 0x6ef12cu); return;
}
__attribute__((noinline)) void fn_006ef12c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef12c RET */
}
__attribute__((noinline)) void fn_006ef12d(X86 *RECOMP_CTX c) {
    wr32(0xb4a02cu, (uint32_t)(c->r[0]));  /* 006ef12d MOV dword ptr [0xb4a02c],EAX */
    wr32(0xb4a14cu, (uint32_t)(c->r[0]));  /* 006ef132 MOV dword ptr [0xb4a14c],EAX */
    wr32(0xb4a564u, (uint32_t)(c->r[0]));  /* 006ef137 MOV dword ptr [0xb4a564],EAX */
    wr8(0xae7894u, (uint8_t)(0x1u));  /* 006ef13c MOV byte ptr [0xae7894],0x1 */
    wr32(0xb49f9cu, (uint32_t)(0x6ef050u));  /* 006ef143 MOV dword ptr [0xb49f9c],0x6ef050 */
    wr32(0xb4a4d4u, (uint32_t)(0x6ef0f0u));  /* 006ef14d MOV dword ptr [0xb4a4d4],0x6ef0f0 */
    wr32(0xb4a444u, (uint32_t)(0x6eeb80u));  /* 006ef157 MOV dword ptr [0xb4a444],0x6eeb80 */
    wr32(0xb4a26cu, (uint32_t)(0x6eed10u));  /* 006ef161 MOV dword ptr [0xb4a26c],0x6eed10 */
    wr32(0xb4a1dcu, (uint32_t)(0x6eed90u));  /* 006ef16b MOV dword ptr [0xb4a1dc],0x6eed90 */
    wr8(0xb4a2f3u, (uint8_t)(0x1cu));  /* 006ef175 MOV byte ptr [0xb4a2f3],0x1c */
    wr32(0xb49f0cu, (uint32_t)(0x6eeb40u));  /* 006ef17c MOV dword ptr [0xb49f0c],0x6eeb40 */
    wr32(0xb4a3b4u, (uint32_t)(0x6eeac0u));  /* 006ef186 MOV dword ptr [0xb4a3b4],0x6eeac0 */
    wr32(0xb4a324u, (uint32_t)(0x6eec60u));  /* 006ef190 MOV dword ptr [0xb4a324],0x6eec60 */
    wr32(0xb4a0bcu, (uint32_t)(0x6eedc0u));  /* 006ef19a MOV dword ptr [0xb4a0bc],0x6eedc0 */
    c->r[0] = 0x1u;  /* 006ef1a4 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef1a9 RET */
}
__attribute__((noinline)) void fn_006ef1c0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 006ef1c0 FLD float ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006ef1c4 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 006ef1c8 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ef1ce FNSTSW AX */
    {   /* 006ef1d0 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006ef1d3 MOV EAX,dword ptr [ESP + 0x8] */
    if (!c->eflags_pf) { c->eip = 0x6ef1d7u; recomp_jump(c, 0x6ef1ddu); return; }  /* 006ef1d7 JNP 0x6ef1dd */
    c->eip = 0x6ef1d7u; recomp_jump(c, 0x6ef1d9u); return;
}
__attribute__((noinline)) void fn_006ef1d9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006ef1d9 MOV EAX,dword ptr [ESP + 0xc] */
    c->eip = 0x6ef1d9u; recomp_jump(c, 0x6ef1ddu); return;
}
__attribute__((noinline)) void fn_006ef1dd(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x4u))) & 0xffu);  /* 006ef1dd MOV CL,byte ptr [EAX + 0x4] */
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[1]));  /* 006ef1e0 MOV byte ptr [EDX],CL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef1e2 RET */
}
__attribute__((noinline)) void fn_006ef400(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ef400 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ef406 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef408 PUSH 0x98712b */
        uint32_t v_ = 0x98712bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef40d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ef40e MOV dword ptr FS:[0x0],ESP */
    {   /* 006ef415 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef416 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef417 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef418 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 006ef419 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[7] * 8u + 0x4u);  /* 006ef41d LEA EAX,dword ptr [EDI*0x8 + 0x4] */
    {   /* 006ef424 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef425 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ef42au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ef425u; recomp_jump(c, 0x6ef42au); return;
}
__attribute__((noinline)) void fn_006ef42a(X86 *RECOMP_CTX c) {
    {   /* 006ef42a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006ef42d MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006ef431 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006ef433 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ef43bu; recomp_jump(c, 0x6ef459u); return; }  /* 006ef43b JE 0x6ef459 */
    c->eip = 0x6ef43bu; recomp_jump(c, 0x6ef43du); return;
}
__attribute__((noinline)) void fn_006ef43d(X86 *RECOMP_CTX c) {
    {   /* 006ef43d PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef442 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef447 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x4u);  /* 006ef448 LEA ESI,dword ptr [EAX + 0x4] */
    {   /* 006ef44b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef44d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 006ef44e MOV dword ptr [EAX],EDI */
    {   /* 006ef450 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6ef455u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6ef450u; recomp_jump(c, 0x6ef455u); return;
}
__attribute__((noinline)) void fn_006ef455(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[6];  /* 006ef455 MOV EBP,ESI */
    c->eip = 0x6ef457u; recomp_jump(c, 0x6ef45bu); return;  /* 006ef457 JMP 0x6ef45b */
}
__attribute__((noinline)) void fn_006ef459(X86 *RECOMP_CTX c) {
    {   /* 006ef459 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ef459u; recomp_jump(c, 0x6ef45bu); return;
}
__attribute__((noinline)) void fn_006ef45b(X86 *RECOMP_CTX c) {
    {   /* 006ef45b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006ef45d MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ef465u; recomp_jump(c, 0x6ef47eu); return; }  /* 006ef465 JBE 0x6ef47e */
    c->eip = 0x6ef465u; recomp_jump(c, 0x6ef467u); return;
}
__attribute__((noinline)) void fn_006ef467(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006ef467 MOV EBX,dword ptr [ESP + 0x20] */
    c->r[6] = c->r[5];  /* 006ef46b MOV ESI,EBP */
    c->r[1] = c->r[1];  /* 006ef46d LEA ECX,dword ptr [ECX] */
    c->eip = 0x6ef46du; recomp_jump(c, 0x6ef470u); return;
}
__attribute__((noinline)) void fn_006ef470(X86 *RECOMP_CTX c) {
    {   /* 006ef470 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ef471 MOV ECX,ESI */
    {   /* 006ef473 CALL 0x6eb7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ef478u);
        recomp_call(c, 0x6eb7f0u);
    }
    c->eip = 0x6ef473u; recomp_jump(c, 0x6ef478u); return;
}
__attribute__((noinline)) void fn_006ef478(X86 *RECOMP_CTX c) {
    {   /* 006ef478 ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 006ef47b DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6ef47cu; recomp_jump(c, 0x6ef470u); return; }  /* 006ef47c JNE 0x6ef470 */
    c->eip = 0x6ef47cu; recomp_jump(c, 0x6ef47eu); return;
}
__attribute__((noinline)) void fn_006ef47e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006ef47e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006ef482 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ef483 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006ef484 MOV EAX,EBP */
    {   /* 006ef486 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ef487 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ef48e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ef48f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef492 RET */
}
__attribute__((noinline)) void fn_006ef4d0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae78f0u)) & 0xffu);  /* 006ef4d0 MOV CL,byte ptr [0xae78f0] */
    {   /* 006ef4d6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ef4d8 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ef4dau; recomp_jump(c, 0x6ef4ddu); return; }  /* 006ef4da JE 0x6ef4dd */
    c->eip = 0x6ef4dau; recomp_jump(c, 0x6ef4dcu); return;
}
__attribute__((noinline)) void fn_006ef4dc(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef4dc RET */
}
__attribute__((noinline)) void fn_006ef4dd(X86 *RECOMP_CTX c) {
    wr32(0xb4a0acu, (uint32_t)(c->r[0]));  /* 006ef4dd MOV dword ptr [0xb4a0ac],EAX */
    wr32(0xb4a1ccu, (uint32_t)(c->r[0]));  /* 006ef4e2 MOV dword ptr [0xb4a1cc],EAX */
    wr32(0xb4a5e4u, (uint32_t)(c->r[0]));  /* 006ef4e7 MOV dword ptr [0xb4a5e4],EAX */
    wr8(0xae78f0u, (uint8_t)(0x1u));  /* 006ef4ec MOV byte ptr [0xae78f0],0x1 */
    wr32(0xb4a01cu, (uint32_t)(0x6ef400u));  /* 006ef4f3 MOV dword ptr [0xb4a01c],0x6ef400 */
    wr32(0xb4a554u, (uint32_t)(0x6ef4a0u));  /* 006ef4fd MOV dword ptr [0xb4a554],0x6ef4a0 */
    wr32(0xb4a4c4u, (uint32_t)(0x6ef1f0u));  /* 006ef507 MOV dword ptr [0xb4a4c4],0x6ef1f0 */
    wr32(0xb4a2ecu, (uint32_t)(0x6ef210u));  /* 006ef511 MOV dword ptr [0xb4a2ec],0x6ef210 */
    wr32(0xb4a25cu, (uint32_t)(0x6efa00u));  /* 006ef51b MOV dword ptr [0xb4a25c],0x6efa00 */
    wr8(0xb4a313u, (uint8_t)(0x8u));  /* 006ef525 MOV byte ptr [0xb4a313],0x8 */
    wr32(0xb49f8cu, (uint32_t)(0x6ef1c0u));  /* 006ef52c MOV dword ptr [0xb49f8c],0x6ef1c0 */
    wr32(0xb4a434u, (uint32_t)(0x6ef1b0u));  /* 006ef536 MOV dword ptr [0xb4a434],0x6ef1b0 */
    wr32(0xb4a3a4u, (uint32_t)(0x463110u));  /* 006ef540 MOV dword ptr [0xb4a3a4],0x463110 */
    wr32(0xb4a13cu, (uint32_t)(0x6ef290u));  /* 006ef54a MOV dword ptr [0xb4a13c],0x6ef290 */
    c->r[0] = 0x1u;  /* 006ef554 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef559 RET */
}
__attribute__((noinline)) void fn_006ef560(X86 *RECOMP_CTX c) {
    {   /* 006ef560 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ef561 MOV ESI,ECX */
    {   /* 006ef563 CALL 0x6ec490 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ef568u);
        recomp_call(c, 0x6ec490u);
    }
    c->eip = 0x6ef563u; recomp_jump(c, 0x6ef568u); return;
}
__attribute__((noinline)) void fn_006ef568(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006ef568 MOV EAX,ESI */
    {   /* 006ef56a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef56b RET */
}
__attribute__((noinline)) void fn_006ef570(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 006ef570 FLD float ptr [ESP + 0x4] */
    {   /* 006ef574 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ef57a FNSTSW AX */
    {   /* 006ef57c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6ef57fu; recomp_jump(c, 0x6ef5a3u); return; }  /* 006ef57f JP 0x6ef5a3 */
    c->eip = 0x6ef57fu; recomp_jump(c, 0x6ef581u); return;
}
__attribute__((noinline)) void fn_006ef581(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006ef581 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006ef585 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006ef589 ADD EAX,0x4 */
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
    c->r[2] = rd32(c->r[0]);  /* 006ef58c MOV EDX,dword ptr [EAX] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006ef58e MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006ef590 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006ef593 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 006ef596 MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006ef599 MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 006ef59c MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 006ef59f MOV dword ptr [ECX + 0xc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef5a2 RET */
}
__attribute__((noinline)) void fn_006ef5a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006ef5a3 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006ef5a7 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 006ef5ab ADD ECX,0x4 */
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
    c->r[0] = rd32(c->r[1]);  /* 006ef5ae MOV EAX,dword ptr [ECX] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006ef5b0 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 006ef5b2 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 006ef5b5 MOV dword ptr [EDX + 0x4],EAX */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 006ef5b8 MOV EAX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 006ef5bb MOV dword ptr [EDX + 0x8],EAX */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 006ef5be MOV ECX,dword ptr [ECX + 0xc] */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 006ef5c1 MOV dword ptr [EDX + 0xc],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef5c4 RET */
}
__attribute__((noinline)) void fn_006ef7f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006ef7f0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006ef7f6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef7f8 PUSH 0x98718b */
        uint32_t v_ = 0x98718bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef7fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006ef7fe MOV dword ptr FS:[0x0],ESP */
    {   /* 006ef805 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef806 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef807 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 006ef808 MOV ESI,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[6] + c->r[6] * 4u);  /* 006ef80c LEA EAX,dword ptr [ESI + ESI*0x4] */
    c->r[1] = (c->r[0] * 4u + 0x4u);  /* 006ef80f LEA ECX,dword ptr [EAX*0x4 + 0x4] */
    {   /* 006ef816 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef817 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef818 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ef81du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ef818u; recomp_jump(c, 0x6ef81du); return;
}
__attribute__((noinline)) void fn_006ef81d(X86 *RECOMP_CTX c) {
    {   /* 006ef81d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006ef820 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006ef824 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006ef826 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6ef82eu; recomp_jump(c, 0x6ef84cu); return; }  /* 006ef82e JE 0x6ef84c */
    c->eip = 0x6ef82eu; recomp_jump(c, 0x6ef830u); return;
}
__attribute__((noinline)) void fn_006ef830(X86 *RECOMP_CTX c) {
    {   /* 006ef830 PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef835 PUSH 0x6ef560 */
        uint32_t v_ = 0x6ef560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef83a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x4u);  /* 006ef83b LEA EDI,dword ptr [EAX + 0x4] */
    {   /* 006ef83e PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ef840 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 006ef841 MOV dword ptr [EAX],ESI */
    {   /* 006ef843 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6ef848u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6ef843u; recomp_jump(c, 0x6ef848u); return;
}
__attribute__((noinline)) void fn_006ef848(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[7];  /* 006ef848 MOV EBP,EDI */
    c->eip = 0x6ef84au; recomp_jump(c, 0x6ef84eu); return;  /* 006ef84a JMP 0x6ef84e */
}
__attribute__((noinline)) void fn_006ef84c(X86 *RECOMP_CTX c) {
    {   /* 006ef84c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ef84cu; recomp_jump(c, 0x6ef84eu); return;
}
__attribute__((noinline)) void fn_006ef84e(X86 *RECOMP_CTX c) {
    {   /* 006ef84e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006ef850 MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ef858u; recomp_jump(c, 0x6ef86eu); return; }  /* 006ef858 JBE 0x6ef86e */
    c->eip = 0x6ef858u; recomp_jump(c, 0x6ef85au); return;
}
__attribute__((noinline)) void fn_006ef85a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006ef85a MOV EBX,dword ptr [ESP + 0x20] */
    c->r[7] = c->r[5];  /* 006ef85e MOV EDI,EBP */
    c->eip = 0x6ef85eu; recomp_jump(c, 0x6ef860u); return;
}
__attribute__((noinline)) void fn_006ef860(X86 *RECOMP_CTX c) {
    {   /* 006ef860 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006ef861 MOV ECX,EDI */
    {   /* 006ef863 CALL 0x6ebbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ef868u);
        recomp_call(c, 0x6ebbe0u);
    }
    c->eip = 0x6ef863u; recomp_jump(c, 0x6ef868u); return;
}
__attribute__((noinline)) void fn_006ef868(X86 *RECOMP_CTX c) {
    {   /* 006ef868 ADD EDI,0x14 */
        uint32_t a_ = c->r[7], b_ = 0x14u;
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
    {   /* 006ef86b DEC ESI */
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
    if (!c->eflags_zf) { c->eip = 0x6ef86cu; recomp_jump(c, 0x6ef860u); return; }  /* 006ef86c JNE 0x6ef860 */
    c->eip = 0x6ef86cu; recomp_jump(c, 0x6ef86eu); return;
}
__attribute__((noinline)) void fn_006ef86e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006ef86e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006ef872 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ef873 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006ef874 MOV EAX,EBP */
    {   /* 006ef876 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006ef877 MOV dword ptr FS:[0x0],ECX */
    {   /* 006ef87e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006ef87f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef882 RET */
}
__attribute__((noinline)) void fn_006ef890(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae794cu)) & 0xffu);  /* 006ef890 MOV CL,byte ptr [0xae794c] */
    {   /* 006ef896 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ef898 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ef89au; recomp_jump(c, 0x6ef89du); return; }  /* 006ef89a JE 0x6ef89d */
    c->eip = 0x6ef89au; recomp_jump(c, 0x6ef89cu); return;
}
__attribute__((noinline)) void fn_006ef89c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef89c RET */
}
__attribute__((noinline)) void fn_006ef89d(X86 *RECOMP_CTX c) {
    wr32(0xb4a07cu, (uint32_t)(c->r[0]));  /* 006ef89d MOV dword ptr [0xb4a07c],EAX */
    wr32(0xb4a19cu, (uint32_t)(c->r[0]));  /* 006ef8a2 MOV dword ptr [0xb4a19c],EAX */
    wr32(0xb4a5b4u, (uint32_t)(c->r[0]));  /* 006ef8a7 MOV dword ptr [0xb4a5b4],EAX */
    wr32(0xb4a374u, (uint32_t)(c->r[0]));  /* 006ef8ac MOV dword ptr [0xb4a374],EAX */
    wr8(0xae794cu, (uint8_t)(0x1u));  /* 006ef8b1 MOV byte ptr [0xae794c],0x1 */
    wr32(0xb49fecu, (uint32_t)(0x6ef7f0u));  /* 006ef8b8 MOV dword ptr [0xb49fec],0x6ef7f0 */
    wr32(0xb4a524u, (uint32_t)(0x6ec840u));  /* 006ef8c2 MOV dword ptr [0xb4a524],0x6ec840 */
    wr32(0xb4a494u, (uint32_t)(0x6ec4b0u));  /* 006ef8cc MOV dword ptr [0xb4a494],0x6ec4b0 */
    wr32(0xb4a2bcu, (uint32_t)(0x6ef5d0u));  /* 006ef8d6 MOV dword ptr [0xb4a2bc],0x6ef5d0 */
    wr32(0xb4a22cu, (uint32_t)(0x6ec5d0u));  /* 006ef8e0 MOV dword ptr [0xb4a22c],0x6ec5d0 */
    wr8(0xb4a307u, (uint8_t)(0x14u));  /* 006ef8ea MOV byte ptr [0xb4a307],0x14 */
    wr32(0xb49f5cu, (uint32_t)(0x6ef570u));  /* 006ef8f1 MOV dword ptr [0xb49f5c],0x6ef570 */
    wr32(0xb4a404u, (uint32_t)(0x6f0180u));  /* 006ef8fb MOV dword ptr [0xb4a404],0x6f0180 */
    wr32(0xb4a10cu, (uint32_t)(0x6ef650u));  /* 006ef905 MOV dword ptr [0xb4a10c],0x6ef650 */
    c->r[0] = 0x1u;  /* 006ef90f MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef914 RET */
}
__attribute__((noinline)) void fn_006ef930(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 006ef930 FLD float ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006ef934 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 006ef938 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006ef93e FNSTSW AX */
    {   /* 006ef940 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006ef943 MOV EAX,dword ptr [ESP + 0x8] */
    if (!c->eflags_pf) { c->eip = 0x6ef947u; recomp_jump(c, 0x6ef94du); return; }  /* 006ef947 JNP 0x6ef94d */
    c->eip = 0x6ef947u; recomp_jump(c, 0x6ef949u); return;
}
__attribute__((noinline)) void fn_006ef949(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006ef949 MOV EAX,dword ptr [ESP + 0xc] */
    c->eip = 0x6ef949u; recomp_jump(c, 0x6ef94du); return;
}
__attribute__((noinline)) void fn_006ef94d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006ef94d MOV ECX,dword ptr [EAX + 0x4] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 006ef950 MOV dword ptr [EDX],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ef952 RET */
}
__attribute__((noinline)) void fn_006efa00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006efa00 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006efa04 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6efa06u; recomp_jump(c, 0x6efa27u); return; }  /* 006efa06 JE 0x6efa27 */
    c->eip = 0x6efa06u; recomp_jump(c, 0x6efa08u); return;
}
__attribute__((noinline)) void fn_006efa08(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 006efa08 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 006efa0b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0xfffffffcu);  /* 006efa0c LEA ESI,dword ptr [EAX + -0x4] */
    {   /* 006efa0f PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efa14 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efa15 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efa17 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efa18 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x6efa1du);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x6efa18u; recomp_jump(c, 0x6efa1du); return;
}
__attribute__((noinline)) void fn_006efa1d(X86 *RECOMP_CTX c) {
    {   /* 006efa1d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efa1e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6efa23u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6efa1eu; recomp_jump(c, 0x6efa23u); return;
}
__attribute__((noinline)) void fn_006efa23(X86 *RECOMP_CTX c) {
    {   /* 006efa23 ADD ESP,0x4 */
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
    {   /* 006efa26 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6efa26u; recomp_jump(c, 0x6efa27u); return;
}
__attribute__((noinline)) void fn_006efa27(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006efa27 RET */
}
__attribute__((noinline)) void fn_006efba0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006efba0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006efba6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efba8 PUSH 0x9871eb */
        uint32_t v_ = 0x9871ebu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efbad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006efbae MOV dword ptr FS:[0x0],ESP */
    {   /* 006efbb5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efbb6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efbb7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efbb8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 006efbb9 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[7] * 8u + 0x4u);  /* 006efbbd LEA EAX,dword ptr [EDI*0x8 + 0x4] */
    {   /* 006efbc4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efbc5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6efbcau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6efbc5u; recomp_jump(c, 0x6efbcau); return;
}
__attribute__((noinline)) void fn_006efbca(X86 *RECOMP_CTX c) {
    {   /* 006efbca ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006efbcd MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006efbd1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006efbd3 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6efbdbu; recomp_jump(c, 0x6efbf9u); return; }  /* 006efbdb JE 0x6efbf9 */
    c->eip = 0x6efbdbu; recomp_jump(c, 0x6efbddu); return;
}
__attribute__((noinline)) void fn_006efbdd(X86 *RECOMP_CTX c) {
    {   /* 006efbdd PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efbe2 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efbe7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x4u);  /* 006efbe8 LEA ESI,dword ptr [EAX + 0x4] */
    {   /* 006efbeb PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efbed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 006efbee MOV dword ptr [EAX],EDI */
    {   /* 006efbf0 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6efbf5u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6efbf0u; recomp_jump(c, 0x6efbf5u); return;
}
__attribute__((noinline)) void fn_006efbf5(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[6];  /* 006efbf5 MOV EBP,ESI */
    c->eip = 0x6efbf7u; recomp_jump(c, 0x6efbfbu); return;  /* 006efbf7 JMP 0x6efbfb */
}
__attribute__((noinline)) void fn_006efbf9(X86 *RECOMP_CTX c) {
    {   /* 006efbf9 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6efbf9u; recomp_jump(c, 0x6efbfbu); return;
}
__attribute__((noinline)) void fn_006efbfb(X86 *RECOMP_CTX c) {
    {   /* 006efbfb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006efbfd MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6efc05u; recomp_jump(c, 0x6efc1eu); return; }  /* 006efc05 JBE 0x6efc1e */
    c->eip = 0x6efc05u; recomp_jump(c, 0x6efc07u); return;
}
__attribute__((noinline)) void fn_006efc07(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006efc07 MOV EBX,dword ptr [ESP + 0x20] */
    c->r[6] = c->r[5];  /* 006efc0b MOV ESI,EBP */
    c->r[1] = c->r[1];  /* 006efc0d LEA ECX,dword ptr [ECX] */
    c->eip = 0x6efc0du; recomp_jump(c, 0x6efc10u); return;
}
__attribute__((noinline)) void fn_006efc10(X86 *RECOMP_CTX c) {
    {   /* 006efc10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006efc11 MOV ECX,ESI */
    {   /* 006efc13 CALL 0x6e9050 */
        c->r[4] -= 4; wr32(c->r[4], 0x6efc18u);
        recomp_call(c, 0x6e9050u);
    }
    c->eip = 0x6efc13u; recomp_jump(c, 0x6efc18u); return;
}
__attribute__((noinline)) void fn_006efc18(X86 *RECOMP_CTX c) {
    {   /* 006efc18 ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 006efc1b DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6efc1cu; recomp_jump(c, 0x6efc10u); return; }  /* 006efc1c JNE 0x6efc10 */
    c->eip = 0x6efc1cu; recomp_jump(c, 0x6efc1eu); return;
}
__attribute__((noinline)) void fn_006efc1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006efc1e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006efc22 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006efc23 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006efc24 MOV EAX,EBP */
    {   /* 006efc26 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006efc27 MOV dword ptr FS:[0x0],ECX */
    {   /* 006efc2e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006efc2f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006efc32 RET */
}
__attribute__((noinline)) void fn_006efc70(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae79a8u)) & 0xffu);  /* 006efc70 MOV CL,byte ptr [0xae79a8] */
    {   /* 006efc76 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006efc78 CMP CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6efc7au; recomp_jump(c, 0x6efc7du); return; }  /* 006efc7a JE 0x6efc7d */
    c->eip = 0x6efc7au; recomp_jump(c, 0x6efc7cu); return;
}
__attribute__((noinline)) void fn_006efc7c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006efc7c RET */
}
__attribute__((noinline)) void fn_006efc7d(X86 *RECOMP_CTX c) {
    wr32(0xb4a034u, (uint32_t)(c->r[0]));  /* 006efc7d MOV dword ptr [0xb4a034],EAX */
    wr32(0xb4a154u, (uint32_t)(c->r[0]));  /* 006efc82 MOV dword ptr [0xb4a154],EAX */
    wr32(0xb4a56cu, (uint32_t)(c->r[0]));  /* 006efc87 MOV dword ptr [0xb4a56c],EAX */
    wr8(0xae79a8u, (uint8_t)(0x1u));  /* 006efc8c MOV byte ptr [0xae79a8],0x1 */
    wr32(0xb49fa4u, (uint32_t)(0x6efba0u));  /* 006efc93 MOV dword ptr [0xb49fa4],0x6efba0 */
    wr32(0xb4a4dcu, (uint32_t)(0x6efc40u));  /* 006efc9d MOV dword ptr [0xb4a4dc],0x6efc40 */
    wr32(0xb4a44cu, (uint32_t)(0x6ef960u));  /* 006efca7 MOV dword ptr [0xb4a44c],0x6ef960 */
    wr32(0xb4a274u, (uint32_t)(0x6ef980u));  /* 006efcb1 MOV dword ptr [0xb4a274],0x6ef980 */
    wr32(0xb4a1e4u, (uint32_t)(0x6efa00u));  /* 006efcbb MOV dword ptr [0xb4a1e4],0x6efa00 */
    wr8(0xb4a2f5u, (uint8_t)(0x8u));  /* 006efcc5 MOV byte ptr [0xb4a2f5],0x8 */
    wr32(0xb49f14u, (uint32_t)(0x6ef930u));  /* 006efccc MOV dword ptr [0xb49f14],0x6ef930 */
    wr32(0xb4a3bcu, (uint32_t)(0x6ef920u));  /* 006efcd6 MOV dword ptr [0xb4a3bc],0x6ef920 */
    wr32(0xb4a32cu, (uint32_t)(0x463110u));  /* 006efce0 MOV dword ptr [0xb4a32c],0x463110 */
    wr32(0xb4a0c4u, (uint32_t)(0x6efa30u));  /* 006efcea MOV dword ptr [0xb4a0c4],0x6efa30 */
    c->r[0] = 0x1u;  /* 006efcf4 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006efcf9 RET */
}
__attribute__((noinline)) void fn_006efd10(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 006efd10 FLD float ptr [ESP + 0x4] */
    {   /* 006efd14 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006efd1a FNSTSW AX */
    {   /* 006efd1c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6efd1fu; recomp_jump(c, 0x6efd3du); return; }  /* 006efd1f JP 0x6efd3d */
    c->eip = 0x6efd1fu; recomp_jump(c, 0x6efd21u); return;
}
__attribute__((noinline)) void fn_006efd21(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006efd21 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006efd25 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006efd29 ADD EAX,0x4 */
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
    c->r[2] = rd32(c->r[0]);  /* 006efd2c MOV EDX,dword ptr [EAX] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006efd2e MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006efd30 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006efd33 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006efd36 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 006efd39 MOV dword ptr [ECX + 0x8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006efd3c RET */
}
__attribute__((noinline)) void fn_006efd3d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006efd3d MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006efd41 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 006efd45 ADD ECX,0x4 */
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
    c->r[0] = rd32(c->r[1]);  /* 006efd48 MOV EAX,dword ptr [ECX] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006efd4a MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 006efd4c MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 006efd4f MOV dword ptr [EDX + 0x4],EAX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006efd52 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 006efd55 MOV dword ptr [EDX + 0x8],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006efd58 RET */
}
__attribute__((noinline)) void fn_006efd60(X86 *RECOMP_CTX c) {
    {   /* 006efd60 SUB ESP,0xc */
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
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006efd63 MOV ECX,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 006efd67 FLD float ptr [ECX + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 006efd6a MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 006efd6e FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006efd71 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 006efd74 FLD float ptr [ECX + 0x8] */
    {   /* 006efd77 FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006efd7a FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006efd7e MOV EDX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 006efd82 FLD float ptr [ECX + 0xc] */
    c->r[1] = rd32(c->r[4]);  /* 006efd85 MOV ECX,dword ptr [ESP] */
    {   /* 006efd88 FSUB float ptr [EAX + 0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006efd8b MOV EAX,dword ptr [ESP + 0x1c] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006efd8f MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006efd91 MOV dword ptr [EAX + 0x4],EDX */
    {   /* 006efd94 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006efd98 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006efd9c MOV dword ptr [EAX + 0x8],ECX */
    {   /* 006efd9f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006efda2 RET */
}
__attribute__((noinline)) void fn_006efe30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006efe30 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006efe34 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6efe36u; recomp_jump(c, 0x6efe57u); return; }  /* 006efe36 JE 0x6efe57 */
    c->eip = 0x6efe36u; recomp_jump(c, 0x6efe38u); return;
}
__attribute__((noinline)) void fn_006efe38(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 006efe38 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 006efe3b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0xfffffffcu);  /* 006efe3c LEA ESI,dword ptr [EAX + -0x4] */
    {   /* 006efe3f PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efe44 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efe45 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efe47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efe48 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x6efe4du);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x6efe48u; recomp_jump(c, 0x6efe4du); return;
}
__attribute__((noinline)) void fn_006efe4d(X86 *RECOMP_CTX c) {
    {   /* 006efe4d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efe4e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6efe53u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6efe4eu; recomp_jump(c, 0x6efe53u); return;
}
__attribute__((noinline)) void fn_006efe53(X86 *RECOMP_CTX c) {
    {   /* 006efe53 ADD ESP,0x4 */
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
    {   /* 006efe56 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6efe56u; recomp_jump(c, 0x6efe57u); return;
}
__attribute__((noinline)) void fn_006efe57(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006efe57 RET */
}
__attribute__((noinline)) void fn_006efff0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006efff0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006efff6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efff8 PUSH 0x98724b */
        uint32_t v_ = 0x98724bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006efffd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006efffe MOV dword ptr FS:[0x0],ESP */
    {   /* 006f0005 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006f0006 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006f0007 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006f0008 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 006f0009 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[0] = c->r[7];  /* 006f000d MOV EAX,EDI */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 006f000f SHL EAX,0x4 */
    {   /* 006f0012 ADD EAX,0x4 */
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
    {   /* 006f0015 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006f0016 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6f001bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6f0016u; recomp_jump(c, 0x6f001bu); return;
}
bool unit_006eaa4b(X86* c, uint32_t va) {
    switch (va) {
    case 0x6eaa4b: fn_006eaa4b(c); return true;
    case 0x6eaa57: fn_006eaa57(c); return true;
    case 0x6eaa59: fn_006eaa59(c); return true;
    case 0x6eaa5f: fn_006eaa5f(c); return true;
    case 0x6eaa62: fn_006eaa62(c); return true;
    case 0x6eaa67: fn_006eaa67(c); return true;
    case 0x6eaa6a: fn_006eaa6a(c); return true;
    case 0x6eaa6e: fn_006eaa6e(c); return true;
    case 0x6eaaa0: fn_006eaaa0(c); return true;
    case 0x6eac30: fn_006eac30(c); return true;
    case 0x6eac46: fn_006eac46(c); return true;
    case 0x6eac56: fn_006eac56(c); return true;
    case 0x6eac7f: fn_006eac7f(c); return true;
    case 0x6eac8b: fn_006eac8b(c); return true;
    case 0x6eaca7: fn_006eaca7(c); return true;
    case 0x6eacb6: fn_006eacb6(c); return true;
    case 0x6eacc1: fn_006eacc1(c); return true;
    case 0x6eacf6: fn_006eacf6(c); return true;
    case 0x6ead05: fn_006ead05(c); return true;
    case 0x6ead0f: fn_006ead0f(c); return true;
    case 0x6ead1c: fn_006ead1c(c); return true;
    case 0x6ead22: fn_006ead22(c); return true;
    case 0x6ead31: fn_006ead31(c); return true;
    case 0x6ead3b: fn_006ead3b(c); return true;
    case 0x6ead48: fn_006ead48(c); return true;
    case 0x6ead4e: fn_006ead4e(c); return true;
    case 0x6ead5d: fn_006ead5d(c); return true;
    case 0x6ead67: fn_006ead67(c); return true;
    case 0x6ead74: fn_006ead74(c); return true;
    case 0x6ead7a: fn_006ead7a(c); return true;
    case 0x6ead8d: fn_006ead8d(c); return true;
    case 0x6ead9b: fn_006ead9b(c); return true;
    case 0x6eada8: fn_006eada8(c); return true;
    case 0x6eadb2: fn_006eadb2(c); return true;
    case 0x6eadc9: fn_006eadc9(c); return true;
    case 0x6eadd1: fn_006eadd1(c); return true;
    case 0x6eadd5: fn_006eadd5(c); return true;
    case 0x6eade5: fn_006eade5(c); return true;
    case 0x6eadf5: fn_006eadf5(c); return true;
    case 0x6eae00: fn_006eae00(c); return true;
    case 0x6eae0d: fn_006eae0d(c); return true;
    case 0x6eae14: fn_006eae14(c); return true;
    case 0x6eae19: fn_006eae19(c); return true;
    case 0x6eae50: fn_006eae50(c); return true;
    case 0x6eae5c: fn_006eae5c(c); return true;
    case 0x6eae5d: fn_006eae5d(c); return true;
    case 0x6eaee0: fn_006eaee0(c); return true;
    case 0x6eaef3: fn_006eaef3(c); return true;
    case 0x6eaf80: fn_006eaf80(c); return true;
    case 0x6eafaa: fn_006eafaa(c); return true;
    case 0x6eafd0: fn_006eafd0(c); return true;
    case 0x6eafe1: fn_006eafe1(c); return true;
    case 0x6eaff4: fn_006eaff4(c); return true;
    case 0x6eb007: fn_006eb007(c); return true;
    case 0x6eb02b: fn_006eb02b(c); return true;
    case 0x6eb032: fn_006eb032(c); return true;
    case 0x6eb045: fn_006eb045(c); return true;
    case 0x6eb06e: fn_006eb06e(c); return true;
    case 0x6eb072: fn_006eb072(c); return true;
    case 0x6eb090: fn_006eb090(c); return true;
    case 0x6eb0af: fn_006eb0af(c); return true;
    case 0x6eb140: fn_006eb140(c); return true;
    case 0x6eb148: fn_006eb148(c); return true;
    case 0x6eb15d: fn_006eb15d(c); return true;
    case 0x6eb163: fn_006eb163(c); return true;
    case 0x6eb167: fn_006eb167(c); return true;
    case 0x6eb320: fn_006eb320(c); return true;
    case 0x6eb34d: fn_006eb34d(c); return true;
    case 0x6eb360: fn_006eb360(c); return true;
    case 0x6eb378: fn_006eb378(c); return true;
    case 0x6eb37c: fn_006eb37c(c); return true;
    case 0x6eb37e: fn_006eb37e(c); return true;
    case 0x6eb38a: fn_006eb38a(c); return true;
    case 0x6eb390: fn_006eb390(c); return true;
    case 0x6eb398: fn_006eb398(c); return true;
    case 0x6eb39e: fn_006eb39e(c); return true;
    case 0x6eb3f0: fn_006eb3f0(c); return true;
    case 0x6eb3fc: fn_006eb3fc(c); return true;
    case 0x6eb3fd: fn_006eb3fd(c); return true;
    case 0x6eb490: fn_006eb490(c); return true;
    case 0x6eb4a0: fn_006eb4a0(c); return true;
    case 0x6eb4b9: fn_006eb4b9(c); return true;
    case 0x6eb4ee: fn_006eb4ee(c); return true;
    case 0x6eb4f6: fn_006eb4f6(c); return true;
    case 0x6eb507: fn_006eb507(c); return true;
    case 0x6eb53b: fn_006eb53b(c); return true;
    case 0x6eb540: fn_006eb540(c); return true;
    case 0x6eb557: fn_006eb557(c); return true;
    case 0x6eb56f: fn_006eb56f(c); return true;
    case 0x6eb584: fn_006eb584(c); return true;
    case 0x6eb59c: fn_006eb59c(c); return true;
    case 0x6eb5c5: fn_006eb5c5(c); return true;
    case 0x6eb5cd: fn_006eb5cd(c); return true;
    case 0x6eb5d1: fn_006eb5d1(c); return true;
    case 0x6eb5d8: fn_006eb5d8(c); return true;
    case 0x6eb5e9: fn_006eb5e9(c); return true;
    case 0x6eb5f5: fn_006eb5f5(c); return true;
    case 0x6eb5f7: fn_006eb5f7(c); return true;
    case 0x6eb5fd: fn_006eb5fd(c); return true;
    case 0x6eb600: fn_006eb600(c); return true;
    case 0x6eb605: fn_006eb605(c); return true;
    case 0x6eb608: fn_006eb608(c); return true;
    case 0x6eb60c: fn_006eb60c(c); return true;
    case 0x6eb63e: fn_006eb63e(c); return true;
    case 0x6eb653: fn_006eb653(c); return true;
    case 0x6eb700: fn_006eb700(c); return true;
    case 0x6eb760: fn_006eb760(c); return true;
    case 0x6eb784: fn_006eb784(c); return true;
    case 0x6eb790: fn_006eb790(c); return true;
    case 0x6eb799: fn_006eb799(c); return true;
    case 0x6eb79c: fn_006eb79c(c); return true;
    case 0x6eb7e5: fn_006eb7e5(c); return true;
    case 0x6eb7f0: fn_006eb7f0(c); return true;
    case 0x6eb815: fn_006eb815(c); return true;
    case 0x6eb835: fn_006eb835(c); return true;
    case 0x6eb8d0: fn_006eb8d0(c); return true;
    case 0x6eb8e2: fn_006eb8e2(c); return true;
    case 0x6eb8fb: fn_006eb8fb(c); return true;
    case 0x6eb92c: fn_006eb92c(c); return true;
    case 0x6eb934: fn_006eb934(c); return true;
    case 0x6eb945: fn_006eb945(c); return true;
    case 0x6eb979: fn_006eb979(c); return true;
    case 0x6eb980: fn_006eb980(c); return true;
    case 0x6eb997: fn_006eb997(c); return true;
    case 0x6eb9af: fn_006eb9af(c); return true;
    case 0x6eb9c4: fn_006eb9c4(c); return true;
    case 0x6eb9dc: fn_006eb9dc(c); return true;
    case 0x6eba05: fn_006eba05(c); return true;
    case 0x6eba0d: fn_006eba0d(c); return true;
    case 0x6eba11: fn_006eba11(c); return true;
    case 0x6eba18: fn_006eba18(c); return true;
    case 0x6eba29: fn_006eba29(c); return true;
    case 0x6eba35: fn_006eba35(c); return true;
    case 0x6eba37: fn_006eba37(c); return true;
    case 0x6eba3d: fn_006eba3d(c); return true;
    case 0x6eba40: fn_006eba40(c); return true;
    case 0x6eba45: fn_006eba45(c); return true;
    case 0x6eba48: fn_006eba48(c); return true;
    case 0x6eba4c: fn_006eba4c(c); return true;
    case 0x6eba9e: fn_006eba9e(c); return true;
    case 0x6ebad0: fn_006ebad0(c); return true;
    case 0x6ebbe0: fn_006ebbe0(c); return true;
    case 0x6ebbee: fn_006ebbee(c); return true;
    case 0x6ebbf7: fn_006ebbf7(c); return true;
    case 0x6ebc20: fn_006ebc20(c); return true;
    case 0x6ebc2c: fn_006ebc2c(c); return true;
    case 0x6ebc2d: fn_006ebc2d(c); return true;
    case 0x6ebca0: fn_006ebca0(c); return true;
    case 0x6ebca8: fn_006ebca8(c); return true;
    case 0x6ebce0: fn_006ebce0(c); return true;
    case 0x6ebcf0: fn_006ebcf0(c); return true;
    case 0x6ebcf6: fn_006ebcf6(c); return true;
    case 0x6ebd01: fn_006ebd01(c); return true;
    case 0x6ebd04: fn_006ebd04(c); return true;
    case 0x6ebd12: fn_006ebd12(c); return true;
    case 0x6ebd20: fn_006ebd20(c); return true;
    case 0x6ebd34: fn_006ebd34(c); return true;
    case 0x6ebd3a: fn_006ebd3a(c); return true;
    case 0x6ebd40: fn_006ebd40(c); return true;
    case 0x6ebd5a: fn_006ebd5a(c); return true;
    case 0x6ebd61: fn_006ebd61(c); return true;
    case 0x6ebd6a: fn_006ebd6a(c); return true;
    case 0x6ec060: fn_006ec060(c); return true;
    case 0x6ec068: fn_006ec068(c); return true;
    case 0x6ec07d: fn_006ec07d(c); return true;
    case 0x6ec083: fn_006ec083(c); return true;
    case 0x6ec087: fn_006ec087(c); return true;
    case 0x6ec090: fn_006ec090(c); return true;
    case 0x6ec0a0: fn_006ec0a0(c); return true;
    case 0x6ec0a6: fn_006ec0a6(c); return true;
    case 0x6ec0bc: fn_006ec0bc(c); return true;
    case 0x6ec0bf: fn_006ec0bf(c); return true;
    case 0x6ec0c8: fn_006ec0c8(c); return true;
    case 0x6ec1d0: fn_006ec1d0(c); return true;
    case 0x6ec1f2: fn_006ec1f2(c); return true;
    case 0x6ec20d: fn_006ec20d(c); return true;
    case 0x6ec210: fn_006ec210(c); return true;
    case 0x6ec220: fn_006ec220(c); return true;
    case 0x6ec237: fn_006ec237(c); return true;
    case 0x6ec240: fn_006ec240(c); return true;
    case 0x6ec25b: fn_006ec25b(c); return true;
    case 0x6ec27d: fn_006ec27d(c); return true;
    case 0x6ec283: fn_006ec283(c); return true;
    case 0x6ec28b: fn_006ec28b(c); return true;
    case 0x6ec330: fn_006ec330(c); return true;
    case 0x6ec35d: fn_006ec35d(c); return true;
    case 0x6ec370: fn_006ec370(c); return true;
    case 0x6ec388: fn_006ec388(c); return true;
    case 0x6ec38c: fn_006ec38c(c); return true;
    case 0x6ec38e: fn_006ec38e(c); return true;
    case 0x6ec39a: fn_006ec39a(c); return true;
    case 0x6ec3a0: fn_006ec3a0(c); return true;
    case 0x6ec3a8: fn_006ec3a8(c); return true;
    case 0x6ec3ae: fn_006ec3ae(c); return true;
    case 0x6ec400: fn_006ec400(c); return true;
    case 0x6ec40c: fn_006ec40c(c); return true;
    case 0x6ec40d: fn_006ec40d(c); return true;
    case 0x6ec490: fn_006ec490(c); return true;
    case 0x6ec4e0: fn_006ec4e0(c); return true;
    case 0x6ec502: fn_006ec502(c); return true;
    case 0x6ec518: fn_006ec518(c); return true;
    case 0x6ec52a: fn_006ec52a(c); return true;
    case 0x6ec5d0: fn_006ec5d0(c); return true;
    case 0x6ec5d8: fn_006ec5d8(c); return true;
    case 0x6ec5ed: fn_006ec5ed(c); return true;
    case 0x6ec5f3: fn_006ec5f3(c); return true;
    case 0x6ec5f7: fn_006ec5f7(c); return true;
    case 0x6ec7a0: fn_006ec7a0(c); return true;
    case 0x6ec7cd: fn_006ec7cd(c); return true;
    case 0x6ec7e0: fn_006ec7e0(c); return true;
    case 0x6ec7f8: fn_006ec7f8(c); return true;
    case 0x6ec7fc: fn_006ec7fc(c); return true;
    case 0x6ec7fe: fn_006ec7fe(c); return true;
    case 0x6ec80a: fn_006ec80a(c); return true;
    case 0x6ec810: fn_006ec810(c); return true;
    case 0x6ec818: fn_006ec818(c); return true;
    case 0x6ec81e: fn_006ec81e(c); return true;
    case 0x6ec870: fn_006ec870(c); return true;
    case 0x6ec87c: fn_006ec87c(c); return true;
    case 0x6ec87d: fn_006ec87d(c); return true;
    case 0x6ec900: fn_006ec900(c); return true;
    case 0x6ec924: fn_006ec924(c); return true;
    case 0x6ecb20: fn_006ecb20(c); return true;
    case 0x6ecb4a: fn_006ecb4a(c); return true;
    case 0x6ecb5d: fn_006ecb5d(c); return true;
    case 0x6ecb75: fn_006ecb75(c); return true;
    case 0x6ecb79: fn_006ecb79(c); return true;
    case 0x6ecb7b: fn_006ecb7b(c); return true;
    case 0x6ecb87: fn_006ecb87(c); return true;
    case 0x6ecb90: fn_006ecb90(c); return true;
    case 0x6ecb98: fn_006ecb98(c); return true;
    case 0x6ecb9e: fn_006ecb9e(c); return true;
    case 0x6ecbc0: fn_006ecbc0(c); return true;
    case 0x6ecbcc: fn_006ecbcc(c); return true;
    case 0x6ecbcd: fn_006ecbcd(c); return true;
    case 0x6ecc80: fn_006ecc80(c); return true;
    case 0x6ecd10: fn_006ecd10(c); return true;
    case 0x6ecf70: fn_006ecf70(c); return true;
    case 0x6ecf9b: fn_006ecf9b(c); return true;
    case 0x6ecfae: fn_006ecfae(c); return true;
    case 0x6ecfc6: fn_006ecfc6(c); return true;
    case 0x6ecfca: fn_006ecfca(c); return true;
    case 0x6ecfcc: fn_006ecfcc(c); return true;
    case 0x6ecfd8: fn_006ecfd8(c); return true;
    case 0x6ecfe0: fn_006ecfe0(c); return true;
    case 0x6ecfe8: fn_006ecfe8(c); return true;
    case 0x6ecfee: fn_006ecfee(c); return true;
    case 0x6ed010: fn_006ed010(c); return true;
    case 0x6ed070: fn_006ed070(c); return true;
    case 0x6ed079: fn_006ed079(c); return true;
    case 0x6ed07c: fn_006ed07c(c); return true;
    case 0x6ed0c5: fn_006ed0c5(c); return true;
    case 0x6ed0d0: fn_006ed0d0(c); return true;
    case 0x6ed0f2: fn_006ed0f2(c); return true;
    case 0x6ed330: fn_006ed330(c); return true;
    case 0x6ed35d: fn_006ed35d(c); return true;
    case 0x6ed370: fn_006ed370(c); return true;
    case 0x6ed388: fn_006ed388(c); return true;
    case 0x6ed38c: fn_006ed38c(c); return true;
    case 0x6ed38e: fn_006ed38e(c); return true;
    case 0x6ed39a: fn_006ed39a(c); return true;
    case 0x6ed3a0: fn_006ed3a0(c); return true;
    case 0x6ed3a8: fn_006ed3a8(c); return true;
    case 0x6ed3ae: fn_006ed3ae(c); return true;
    case 0x6ed3d0: fn_006ed3d0(c); return true;
    case 0x6ed3dc: fn_006ed3dc(c); return true;
    case 0x6ed3dd: fn_006ed3dd(c); return true;
    case 0x6ed5a0: fn_006ed5a0(c); return true;
    case 0x6ed660: fn_006ed660(c); return true;
    case 0x6ed700: fn_006ed700(c); return true;
    case 0x6ed780: fn_006ed780(c); return true;
    case 0x6ed940: fn_006ed940(c); return true;
    case 0x6ed95a: fn_006ed95a(c); return true;
    case 0x6ed9a5: fn_006ed9a5(c); return true;
    case 0x6ed9aa: fn_006ed9aa(c); return true;
    case 0x6ed9b0: fn_006ed9b0(c); return true;
    case 0x6ed9d7: fn_006ed9d7(c); return true;
    case 0x6ed9dd: fn_006ed9dd(c); return true;
    case 0x6ed9e4: fn_006ed9e4(c); return true;
    case 0x6eda3d: fn_006eda3d(c); return true;
    case 0x6eda3e: fn_006eda3e(c); return true;
    case 0x6eda46: fn_006eda46(c); return true;
    case 0x6eda50: fn_006eda50(c); return true;
    case 0x6edb5c: fn_006edb5c(c); return true;
    case 0x6edb70: fn_006edb70(c); return true;
    case 0x6edb85: fn_006edb85(c); return true;
    case 0x6edba0: fn_006edba0(c); return true;
    case 0x6edbb4: fn_006edbb4(c); return true;
    case 0x6edbd3: fn_006edbd3(c); return true;
    case 0x6edcbc: fn_006edcbc(c); return true;
    case 0x6edcc2: fn_006edcc2(c); return true;
    case 0x6edcc4: fn_006edcc4(c); return true;
    case 0x6edcd6: fn_006edcd6(c); return true;
    case 0x6edce8: fn_006edce8(c); return true;
    case 0x6edcec: fn_006edcec(c); return true;
    case 0x6edd80: fn_006edd80(c); return true;
    case 0x6edd88: fn_006edd88(c); return true;
    case 0x6edd9d: fn_006edd9d(c); return true;
    case 0x6edda3: fn_006edda3(c); return true;
    case 0x6edda7: fn_006edda7(c); return true;
    case 0x6edf60: fn_006edf60(c); return true;
    case 0x6edfc0: fn_006edfc0(c); return true;
    case 0x6edfce: fn_006edfce(c); return true;
    case 0x6edfed: fn_006edfed(c); return true;
    case 0x6ee00c: fn_006ee00c(c); return true;
    case 0x6ee02b: fn_006ee02b(c); return true;
    case 0x6ee0c0: fn_006ee0c0(c); return true;
    case 0x6ee0eb: fn_006ee0eb(c); return true;
    case 0x6ee0fe: fn_006ee0fe(c); return true;
    case 0x6ee116: fn_006ee116(c); return true;
    case 0x6ee11a: fn_006ee11a(c); return true;
    case 0x6ee11c: fn_006ee11c(c); return true;
    case 0x6ee128: fn_006ee128(c); return true;
    case 0x6ee130: fn_006ee130(c); return true;
    case 0x6ee138: fn_006ee138(c); return true;
    case 0x6ee13e: fn_006ee13e(c); return true;
    case 0x6ee190: fn_006ee190(c); return true;
    case 0x6ee199: fn_006ee199(c); return true;
    case 0x6ee19c: fn_006ee19c(c); return true;
    case 0x6ee1e5: fn_006ee1e5(c); return true;
    case 0x6ee1f0: fn_006ee1f0(c); return true;
    case 0x6ee1f8: fn_006ee1f8(c); return true;
    case 0x6ee300: fn_006ee300(c); return true;
    case 0x6ee32a: fn_006ee32a(c); return true;
    case 0x6ee350: fn_006ee350(c); return true;
    case 0x6ee37a: fn_006ee37a(c); return true;
    case 0x6ee384: fn_006ee384(c); return true;
    case 0x6ee38f: fn_006ee38f(c); return true;
    case 0x6ee3ad: fn_006ee3ad(c); return true;
    case 0x6ee3b7: fn_006ee3b7(c); return true;
    case 0x6ee3c2: fn_006ee3c2(c); return true;
    case 0x6ee444: fn_006ee444(c); return true;
    case 0x6ee473: fn_006ee473(c); return true;
    case 0x6ee47d: fn_006ee47d(c); return true;
    case 0x6ee493: fn_006ee493(c); return true;
    case 0x6ee4a3: fn_006ee4a3(c); return true;
    case 0x6ee4b1: fn_006ee4b1(c); return true;
    case 0x6ee4c1: fn_006ee4c1(c); return true;
    case 0x6ee50a: fn_006ee50a(c); return true;
    case 0x6ee53c: fn_006ee53c(c); return true;
    case 0x6ee546: fn_006ee546(c); return true;
    case 0x6ee55c: fn_006ee55c(c); return true;
    case 0x6ee56f: fn_006ee56f(c); return true;
    case 0x6ee57a: fn_006ee57a(c); return true;
    case 0x6ee58a: fn_006ee58a(c); return true;
    case 0x6ee5b0: fn_006ee5b0(c); return true;
    case 0x6ee5ba: fn_006ee5ba(c); return true;
    case 0x6ee5cc: fn_006ee5cc(c); return true;
    case 0x6ee5db: fn_006ee5db(c); return true;
    case 0x6ee5e3: fn_006ee5e3(c); return true;
    case 0x6ee5f0: fn_006ee5f0(c); return true;
    case 0x6ee602: fn_006ee602(c); return true;
    case 0x6ee607: fn_006ee607(c); return true;
    case 0x6ee60c: fn_006ee60c(c); return true;
    case 0x6ee621: fn_006ee621(c); return true;
    case 0x6ee623: fn_006ee623(c); return true;
    case 0x6ee860: fn_006ee860(c); return true;
    case 0x6ee86e: fn_006ee86e(c); return true;
    case 0x6ee88d: fn_006ee88d(c); return true;
    case 0x6ee8ac: fn_006ee8ac(c); return true;
    case 0x6ee8cb: fn_006ee8cb(c); return true;
    case 0x6ee960: fn_006ee960(c); return true;
    case 0x6ee98b: fn_006ee98b(c); return true;
    case 0x6ee99e: fn_006ee99e(c); return true;
    case 0x6ee9b6: fn_006ee9b6(c); return true;
    case 0x6ee9ba: fn_006ee9ba(c); return true;
    case 0x6ee9bc: fn_006ee9bc(c); return true;
    case 0x6ee9c8: fn_006ee9c8(c); return true;
    case 0x6ee9d0: fn_006ee9d0(c); return true;
    case 0x6ee9d8: fn_006ee9d8(c); return true;
    case 0x6ee9de: fn_006ee9de(c); return true;
    case 0x6eea30: fn_006eea30(c); return true;
    case 0x6eea3c: fn_006eea3c(c); return true;
    case 0x6eea3d: fn_006eea3d(c); return true;
    case 0x6eeb40: fn_006eeb40(c); return true;
    case 0x6eeb72: fn_006eeb72(c); return true;
    case 0x6eebc0: fn_006eebc0(c); return true;
    case 0x6eec60: fn_006eec60(c); return true;
    case 0x6eec6e: fn_006eec6e(c); return true;
    case 0x6eec93: fn_006eec93(c); return true;
    case 0x6eec9e: fn_006eec9e(c); return true;
    case 0x6eeca5: fn_006eeca5(c); return true;
    case 0x6eecca: fn_006eecca(c); return true;
    case 0x6eecd2: fn_006eecd2(c); return true;
    case 0x6eecd4: fn_006eecd4(c); return true;
    case 0x6eed05: fn_006eed05(c); return true;
    case 0x6eed09: fn_006eed09(c); return true;
    case 0x6eed90: fn_006eed90(c); return true;
    case 0x6eed98: fn_006eed98(c); return true;
    case 0x6eedad: fn_006eedad(c); return true;
    case 0x6eedb3: fn_006eedb3(c); return true;
    case 0x6eedb7: fn_006eedb7(c); return true;
    case 0x6eef50: fn_006eef50(c); return true;
    case 0x6eef5e: fn_006eef5e(c); return true;
    case 0x6eef7d: fn_006eef7d(c); return true;
    case 0x6eef9c: fn_006eef9c(c); return true;
    case 0x6eefbb: fn_006eefbb(c); return true;
    case 0x6ef050: fn_006ef050(c); return true;
    case 0x6ef07b: fn_006ef07b(c); return true;
    case 0x6ef08e: fn_006ef08e(c); return true;
    case 0x6ef0a6: fn_006ef0a6(c); return true;
    case 0x6ef0aa: fn_006ef0aa(c); return true;
    case 0x6ef0ac: fn_006ef0ac(c); return true;
    case 0x6ef0b8: fn_006ef0b8(c); return true;
    case 0x6ef0c0: fn_006ef0c0(c); return true;
    case 0x6ef0c8: fn_006ef0c8(c); return true;
    case 0x6ef0ce: fn_006ef0ce(c); return true;
    case 0x6ef120: fn_006ef120(c); return true;
    case 0x6ef12c: fn_006ef12c(c); return true;
    case 0x6ef12d: fn_006ef12d(c); return true;
    case 0x6ef1c0: fn_006ef1c0(c); return true;
    case 0x6ef1d9: fn_006ef1d9(c); return true;
    case 0x6ef1dd: fn_006ef1dd(c); return true;
    case 0x6ef400: fn_006ef400(c); return true;
    case 0x6ef42a: fn_006ef42a(c); return true;
    case 0x6ef43d: fn_006ef43d(c); return true;
    case 0x6ef455: fn_006ef455(c); return true;
    case 0x6ef459: fn_006ef459(c); return true;
    case 0x6ef45b: fn_006ef45b(c); return true;
    case 0x6ef467: fn_006ef467(c); return true;
    case 0x6ef470: fn_006ef470(c); return true;
    case 0x6ef478: fn_006ef478(c); return true;
    case 0x6ef47e: fn_006ef47e(c); return true;
    case 0x6ef4d0: fn_006ef4d0(c); return true;
    case 0x6ef4dc: fn_006ef4dc(c); return true;
    case 0x6ef4dd: fn_006ef4dd(c); return true;
    case 0x6ef560: fn_006ef560(c); return true;
    case 0x6ef568: fn_006ef568(c); return true;
    case 0x6ef570: fn_006ef570(c); return true;
    case 0x6ef581: fn_006ef581(c); return true;
    case 0x6ef5a3: fn_006ef5a3(c); return true;
    case 0x6ef7f0: fn_006ef7f0(c); return true;
    case 0x6ef81d: fn_006ef81d(c); return true;
    case 0x6ef830: fn_006ef830(c); return true;
    case 0x6ef848: fn_006ef848(c); return true;
    case 0x6ef84c: fn_006ef84c(c); return true;
    case 0x6ef84e: fn_006ef84e(c); return true;
    case 0x6ef85a: fn_006ef85a(c); return true;
    case 0x6ef860: fn_006ef860(c); return true;
    case 0x6ef868: fn_006ef868(c); return true;
    case 0x6ef86e: fn_006ef86e(c); return true;
    case 0x6ef890: fn_006ef890(c); return true;
    case 0x6ef89c: fn_006ef89c(c); return true;
    case 0x6ef89d: fn_006ef89d(c); return true;
    case 0x6ef930: fn_006ef930(c); return true;
    case 0x6ef949: fn_006ef949(c); return true;
    case 0x6ef94d: fn_006ef94d(c); return true;
    case 0x6efa00: fn_006efa00(c); return true;
    case 0x6efa08: fn_006efa08(c); return true;
    case 0x6efa1d: fn_006efa1d(c); return true;
    case 0x6efa23: fn_006efa23(c); return true;
    case 0x6efa27: fn_006efa27(c); return true;
    case 0x6efba0: fn_006efba0(c); return true;
    case 0x6efbca: fn_006efbca(c); return true;
    case 0x6efbdd: fn_006efbdd(c); return true;
    case 0x6efbf5: fn_006efbf5(c); return true;
    case 0x6efbf9: fn_006efbf9(c); return true;
    case 0x6efbfb: fn_006efbfb(c); return true;
    case 0x6efc07: fn_006efc07(c); return true;
    case 0x6efc10: fn_006efc10(c); return true;
    case 0x6efc18: fn_006efc18(c); return true;
    case 0x6efc1e: fn_006efc1e(c); return true;
    case 0x6efc70: fn_006efc70(c); return true;
    case 0x6efc7c: fn_006efc7c(c); return true;
    case 0x6efc7d: fn_006efc7d(c); return true;
    case 0x6efd10: fn_006efd10(c); return true;
    case 0x6efd21: fn_006efd21(c); return true;
    case 0x6efd3d: fn_006efd3d(c); return true;
    case 0x6efd60: fn_006efd60(c); return true;
    case 0x6efe30: fn_006efe30(c); return true;
    case 0x6efe38: fn_006efe38(c); return true;
    case 0x6efe4d: fn_006efe4d(c); return true;
    case 0x6efe53: fn_006efe53(c); return true;
    case 0x6efe57: fn_006efe57(c); return true;
    case 0x6efff0: fn_006efff0(c); return true;
    default: return false;
    }
}
