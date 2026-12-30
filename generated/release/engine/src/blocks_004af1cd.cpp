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
__attribute__((noinline)) void fn_008af1cd(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[6] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 008af1d2 MOV EAX,dword ptr [ESI + 0x24] */
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 008af1d5 MOV ECX,dword ptr [ESI + 0x28] */
    c->r[2] = rd32((c->r[6] + 0x2cu));  /* 008af1d8 MOV EDX,dword ptr [ESI + 0x2c] */
    {   /* 008af1db FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[0]));  /* 008af1df MOV dword ptr [ESP + 0x68],EAX */
    fpush(c, (double)rdf32((c->r[6] + 0xcu)));  /* 008af1e3 FLD float ptr [ESI + 0xc] */
    c->r[0] = (c->r[4] + 0x38u);  /* 008af1e6 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 008af1ea FMUL float ptr [ESI + 0x30] */
        double v_ = (double)rdf32((c->r[6] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 008af1ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[1]));  /* 008af1ee MOV dword ptr [ESP + 0x70],ECX */
    {   /* 008af1f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af1f4 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x80u);  /* 008af1f8 LEA ECX,dword ptr [ESP + 0x80] */
    fpush(c, (double)rdf32((c->r[6] + 0x18u)));  /* 008af1ff FLD float ptr [ESI + 0x18] */
    {   /* 008af202 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af203 FMUL float ptr [ESI + 0x30] */
        double v_ = (double)rdf32((c->r[6] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[2]));  /* 008af206 MOV dword ptr [ESP + 0x7c],EDX */
    wr32((c->r[4] + 0x50u), (uint32_t)(0x0u));  /* 008af20a MOV dword ptr [ESP + 0x50],0x0 */
    wr32((c->r[4] + 0x60u), (uint32_t)(0x0u));  /* 008af212 MOV dword ptr [ESP + 0x60],0x0 */
    {   /* 008af21a FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x70u), (uint32_t)(0x0u));  /* 008af21e MOV dword ptr [ESP + 0x70],0x0 */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 008af226 FLD float ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x80u), (uint32_t)(0x3f800000u));  /* 008af229 MOV dword ptr [ESP + 0x80],0x3f800000 */
    {   /* 008af234 FMUL float ptr [ESI + 0x30] */
        double v_ = (double)rdf32((c->r[6] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 008af237 FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[6] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008af241 FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[6] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008af24b FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[6] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008af255 FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[6] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008af25f FSTP float ptr [ESP + 0x68] */
        wrf32((c->r[4] + 0x68u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[6] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008af269 FSTP float ptr [ESP + 0x6c] */
        wrf32((c->r[4] + 0x6cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 008af26d CALL 0x974c62 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af272u);
        recomp_call(c, 0x974c62u);
    }
    c->eip = 0x8af26du; recomp_jump(c, 0x8af272u); return;
}
__attribute__((noinline)) void fn_008af272(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xccu));  /* 008af272 MOV EDX,dword ptr [ESP + 0xcc] */
    c->r[7] = rd32((c->r[2] + 0x18u));  /* 008af279 MOV EDI,dword ptr [EDX + 0x18] */
    {   /* 008af27c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8af27eu; recomp_jump(c, 0x8af284u); return; }  /* 008af27e JNE 0x8af284 */
    c->eip = 0x8af27eu; recomp_jump(c, 0x8af280u); return;
}
__attribute__((noinline)) void fn_008af280(X86 *RECOMP_CTX c) {
    {   /* 008af280 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8af282u; recomp_jump(c, 0x8af293u); return;  /* 008af282 JMP 0x8af293 */
}
__attribute__((noinline)) void fn_008af284(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 008af284 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 008af286 MOV ECX,EDI */
    {   /* 008af288 CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x8af28bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af288u; recomp_jump(c, 0x8af28bu); return;
}
__attribute__((noinline)) void fn_008af28b(X86 *RECOMP_CTX c) {
    {   /* 008af28b SUB EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    {   /* 008af28e NEG EAX */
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
    {   /* 008af290 SBB EAX,EAX */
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
    {   /* 008af292 INC EAX */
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
    c->eip = 0x8af292u; recomp_jump(c, 0x8af293u); return;
}
__attribute__((noinline)) void fn_008af293(X86 *RECOMP_CTX c) {
    {   /* 008af293 NEG EAX */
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
    {   /* 008af295 SBB EAX,EAX */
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
    {   /* 008af297 AND EAX,EDI */
        uint32_t r_ = (c->r[0] & c->r[7]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af299u; recomp_jump(c, 0x8af44eu); return; }  /* 008af299 JE 0x8af44e */
    c->eip = 0x8af299u; recomp_jump(c, 0x8af29fu); return;
}
__attribute__((noinline)) void fn_008af29f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x180u));  /* 008af29f MOV ECX,dword ptr [EAX + 0x180] */
    c->r[1] = shr32_f(c, c->r[1], 0x1cu);  /* 008af2a5 SHR ECX,0x1c */
    {   /* 008af2a8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af2a9 CALL 0x84cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af2aeu);
        recomp_call(c, 0x84cb70u);
    }
    c->eip = 0x8af2a9u; recomp_jump(c, 0x8af2aeu); return;
}
__attribute__((noinline)) void fn_008af2ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x2bcu));  /* 008af2ae MOV ECX,dword ptr [EAX + 0x2bc] */
    {   /* 008af2b4 ADD ESP,0x4 */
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
    c->r[2] = (c->r[4] + 0x34u);  /* 008af2b7 LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 008af2bb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af2bc CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af2c1u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x8af2bcu; recomp_jump(c, 0x8af2c1u); return;
}
__attribute__((noinline)) void fn_008af2c1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 008af2c1 MOV EDI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008af2c3 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 008af2c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af2c9u; recomp_jump(c, 0x8af2eau); return; }  /* 008af2c9 JE 0x8af2ea */
    c->eip = 0x8af2c9u; recomp_jump(c, 0x8af2cbu); return;
}
__attribute__((noinline)) void fn_008af2cb(X86 *RECOMP_CTX c) {
    {   /* 008af2cb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[0];  /* 008af2cc MOV EBP,EAX */
    {   /* 008af2ce ADD EAX,0x4 */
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
    {   /* 008af2d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af2d2 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8af2d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af2d2u; recomp_jump(c, 0x8af2d8u); return;
}
__attribute__((noinline)) void fn_008af2d8(X86 *RECOMP_CTX c) {
    {   /* 008af2d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8af2dau; recomp_jump(c, 0x8af2e9u); return; }  /* 008af2da JNE 0x8af2e9 */
    c->eip = 0x8af2dau; recomp_jump(c, 0x8af2dcu); return;
}
__attribute__((noinline)) void fn_008af2dc(X86 *RECOMP_CTX c) {
    {   /* 008af2dc TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af2deu; recomp_jump(c, 0x8af2e9u); return; }  /* 008af2de JE 0x8af2e9 */
    c->eip = 0x8af2deu; recomp_jump(c, 0x8af2e0u); return;
}
__attribute__((noinline)) void fn_008af2e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 008af2e0 MOV EAX,dword ptr [EBP] */
    {   /* 008af2e3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008af2e5 MOV ECX,EBP */
    {   /* 008af2e7 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8af2e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af2e7u; recomp_jump(c, 0x8af2e9u); return;
}
__attribute__((noinline)) void fn_008af2e9(X86 *RECOMP_CTX c) {
    {   /* 008af2e9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x8af2e9u; recomp_jump(c, 0x8af2eau); return;
}
__attribute__((noinline)) void fn_008af2ea(X86 *RECOMP_CTX c) {
    {   /* 008af2ea TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af2ecu; recomp_jump(c, 0x8af3fcu); return; }  /* 008af2ec JE 0x8af3fc */
    c->eip = 0x8af2ecu; recomp_jump(c, 0x8af2f2u); return;
}
__attribute__((noinline)) void fn_008af2f2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x300u);  /* 008af2f2 LEA ECX,dword ptr [EDI + 0x300] */
    c->r[2] = rd32(c->r[1]);  /* 008af2f8 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 008af2fa MOV EAX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 008af2fd MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 008af300 MOV dword ptr [ESP + 0x30],ECX */
    c->r[1] = (c->r[4] + 0x28u);  /* 008af304 LEA ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 008af308 MOV dword ptr [ESP + 0x28],EDX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 008af30c MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 008af310 CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af315u);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x8af310u; recomp_jump(c, 0x8af315u); return;
}
__attribute__((noinline)) void fn_008af315(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008af315 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 008af317 FLD float ptr [ESP + 0x28] */
    c->r[2] = (c->r[7] + 0x284u);  /* 008af31b LEA EDX,dword ptr [EDI + 0x284] */
    c->r[0] = rd32(c->r[2]);  /* 008af321 MOV EAX,dword ptr [EDX] */
    fset(c, 0, -(ST(c, 0)));  /* 008af323 FCHS */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 008af325 MOV ECX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 008af328 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 008af32b MOV dword ptr [ESP + 0xc],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 008af32f MOV dword ptr [ESP + 0x1c],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 008af333 MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 008af337 MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008af33b MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 008af33f MOV dword ptr [ESP + 0x14],EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 008af343 MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 008af347 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = (c->r[3] + 0xb0u);  /* 008af34b LEA EAX,dword ptr [EBX + 0xb0] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008af351 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008af353 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008af357 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008af35a MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f800000u));  /* 008af35d MOV dword ptr [ESP + 0x18],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008af365 MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008af369 MOV dword ptr [EAX + 0xc],EDX */
    {   /* 008af36c ADD EDI,0x290 */
        uint32_t a_ = c->r[7], b_ = 0x290u;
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
    c->r[0] = rd32(c->r[7]);  /* 008af372 MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 008af374 MOV ECX,dword ptr [EDI + 0x4] */
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 008af377 MOV EDX,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 008af37a MOV dword ptr [ESP + 0xc],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 008af37e MOV dword ptr [ESP + 0x1c],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 008af382 MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 008af386 MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008af38a MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 008af38e FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 008af392 FLD float ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 008af396 MOV dword ptr [ESP + 0x14],EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 008af39a MOV dword ptr [ESP + 0x24],EDX */
    fset(c, 0, -(ST(c, 0)));  /* 008af39e FCHS */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 008af3a0 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 008af3a4 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 008af3a8 FLD float ptr [ESP + 0x30] */
    c->r[0] = (c->r[3] + 0xd0u);  /* 008af3ac LEA EAX,dword ptr [EBX + 0xd0] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008af3b2 MOV dword ptr [EAX],ECX */
    fset(c, 0, -(ST(c, 0)));  /* 008af3b4 FCHS */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008af3b6 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008af3ba FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008af3be MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008af3c1 MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008af3c4 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f800000u));  /* 008af3c8 MOV dword ptr [ESP + 0x18],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008af3d0 MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008af3d4 MOV dword ptr [EAX + 0xc],EDX */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 008af3d7 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = (c->r[3] + 0xc0u);  /* 008af3db LEA EAX,dword ptr [EBX + 0xc0] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008af3e1 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008af3e3 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008af3e7 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f800000u));  /* 008af3ea MOV dword ptr [ESP + 0x18],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008af3f2 MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008af3f6 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008af3f9 MOV dword ptr [EAX + 0xc],EDX */
    c->eip = 0x8af3f9u; recomp_jump(c, 0x8af3fcu); return;
}
__attribute__((noinline)) void fn_008af3fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb52460u);  /* 008af3fc MOV ECX,dword ptr [0xb52460] */
    c->r[0] = (c->r[3] + 0xf0u);  /* 008af402 LEA EAX,dword ptr [EBX + 0xf0] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008af408 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb52464u);  /* 008af40a MOV EDX,dword ptr [0xb52464] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008af410 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xb52468u);  /* 008af413 MOV ECX,dword ptr [0xb52468] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008af419 MOV dword ptr [EAX + 0x8],ECX */
    c->r[2] = rd32(0xb5246cu);  /* 008af41c MOV EDX,dword ptr [0xb5246c] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008af422 MOV dword ptr [EAX + 0xc],EDX */
    c->r[1] = rd32(0xb52450u);  /* 008af425 MOV ECX,dword ptr [0xb52450] */
    c->r[0] = (c->r[3] + 0x100u);  /* 008af42b LEA EAX,dword ptr [EBX + 0x100] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008af431 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb52454u);  /* 008af433 MOV EDX,dword ptr [0xb52454] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008af439 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xb52458u);  /* 008af43c MOV ECX,dword ptr [0xb52458] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008af442 MOV dword ptr [EAX + 0x8],ECX */
    c->r[2] = rd32(0xb5245cu);  /* 008af445 MOV EDX,dword ptr [0xb5245c] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008af44b MOV dword ptr [EAX + 0xc],EDX */
    c->eip = 0x8af44bu; recomp_jump(c, 0x8af44eu); return;
}
__attribute__((noinline)) void fn_008af44e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xd8u));  /* 008af44e MOV EAX,dword ptr [ESP + 0xd8] */
    c->r[1] = rd32((c->r[4] + 0xd0u));  /* 008af455 MOV ECX,dword ptr [ESP + 0xd0] */
    c->r[2] = rd32((c->r[4] + 0xccu));  /* 008af45c MOV EDX,dword ptr [ESP + 0xcc] */
    {   /* 008af463 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0xccu));  /* 008af464 MOV EAX,dword ptr [ESP + 0xcc] */
    {   /* 008af46b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af46c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0xd0u));  /* 008af46d MOV ECX,dword ptr [ESP + 0xd0] */
    {   /* 008af474 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0xd0u));  /* 008af475 MOV EDX,dword ptr [ESP + 0xd0] */
    {   /* 008af47c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0xd0u));  /* 008af47d MOV EAX,dword ptr [ESP + 0xd0] */
    {   /* 008af484 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af485 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af486 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008af487 MOV ECX,EBX */
    {   /* 008af489 CALL 0x6de580 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af48eu);
        recomp_call(c, 0x6de580u);
    }
    c->eip = 0x8af489u; recomp_jump(c, 0x8af48eu); return;
}
__attribute__((noinline)) void fn_008af48e(X86 *RECOMP_CTX c) {
    {   /* 008af48e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008af48f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008af490 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008af491 ADD ESP,0xac */
        uint32_t a_ = c->r[4], b_ = 0xacu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 008af497 RET 0x20 */
}
__attribute__((noinline)) void fn_008af4a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 008af4a0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 008af4a4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[0] + 0x280u));  /* 008af4a5 MOV EBX,dword ptr [EAX + 0x280] */
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0xcu)));  /* 008af4ab MOVZX EAX,word ptr [EBX + 0xc] */
    {   /* 008af4af PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 008af4b0 MOV EBP,ECX */
    {   /* 008af4b2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x10u));  /* 008af4b3 MOV ESI,dword ptr [EBX + 0x10] */
    c->r[1] = c->r[0];  /* 008af4b6 MOV ECX,EAX */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 008af4b8 SHL ECX,0x4 */
    c->r[2] = c->r[1];  /* 008af4bb MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 008af4bd SHR ECX,0x2 */
    {   /* 008af4c0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0xa4u));  /* 008af4c1 MOV EDI,dword ptr [EBP + 0xa4] */
    rep_movsd(c);  /* 008af4c7 MOVSD.REP */
    c->r[1] = c->r[2];  /* 008af4c9 MOV ECX,EDX */
    {   /* 008af4cb AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 008af4ce MOVSB.REP */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[3] + 0xeu))) & 0xffffu);  /* 008af4d0 MOV DX,word ptr [EBX + 0xe] */
    c->r[1] = rd32(c->r[3]);  /* 008af4d4 MOV ECX,dword ptr [EBX] */
    c->r[1] = rd32((c->r[1] + 0x208u));  /* 008af4d6 MOV ECX,dword ptr [ECX + 0x208] */
    c->r[6] = (uint32_t)((uint16_t)c->r[2]);  /* 008af4dc MOVZX ESI,DX */
    {   /* 008af4df CMP ESI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x8af4e1u; recomp_jump(c, 0x8af4e9u); return; }  /* 008af4e1 JNE 0x8af4e9 */
    c->eip = 0x8af4e1u; recomp_jump(c, 0x8af4e3u); return;
}
__attribute__((noinline)) void fn_008af4e3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[1] + 0x40u))) & 0xffffu);  /* 008af4e3 MOV AX,word ptr [ECX + 0x40] */
    c->eip = 0x8af4e7u; recomp_jump(c, 0x8af4f4u); return;  /* 008af4e7 JMP 0x8af4f4 */
}
__attribute__((noinline)) void fn_008af4e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 008af4e9 MOV EAX,dword ptr [EBX + 0x4] */
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x32u)));  /* 008af4ec MOVZX EAX,word ptr [EAX + 0x32] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((imul2_16_f(c, (uint16_t)c->r[0], (uint16_t)c->r[2])) & 0xffffu);  /* 008af4f0 IMUL AX,DX */
    c->eip = 0x8af4f0u; recomp_jump(c, 0x8af4f4u); return;
}
__attribute__((noinline)) void fn_008af4f4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 008af4f4 MOV EDX,dword ptr [ECX] */
    {   /* 008af4f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af4f7 CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x8af4fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af4f7u; recomp_jump(c, 0x8af4fau); return;
}
__attribute__((noinline)) void fn_008af4fa(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0xa8u));  /* 008af4fa MOV EBP,dword ptr [EBP + 0xa8] */
    {   /* 008af500 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af502u; recomp_jump(c, 0x8af50bu); return; }  /* 008af502 JE 0x8af50b */
    c->eip = 0x8af502u; recomp_jump(c, 0x8af504u); return;
}
__attribute__((noinline)) void fn_008af504(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0xeu)));  /* 008af504 MOVZX EAX,word ptr [EBX + 0xe] */
    wr32((c->r[5] + 0x20u), (uint32_t)(c->r[0]));  /* 008af508 MOV dword ptr [EBP + 0x20],EAX */
    c->eip = 0x8af508u; recomp_jump(c, 0x8af50bu); return;
}
__attribute__((noinline)) void fn_008af50b(X86 *RECOMP_CTX c) {
    {   /* 008af50b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008af50c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008af50d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008af50e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008af50f RET 0x4 */
}
__attribute__((noinline)) void fn_008af520(X86 *RECOMP_CTX c) {
    {   /* 008af520 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 008af521 MOV EBP,ESP */
    {   /* 008af523 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008af526 SUB ESP,0x3ec */
        uint32_t a_ = c->r[4], b_ = 0x3ecu;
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
    c->r[0] = rd32(0xad3404u);  /* 008af52c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3e8u), (uint32_t)(c->r[0]));  /* 008af531 MOV dword ptr [ESP + 0x3e8],EAX */
    {   /* 008af538 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af539 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af53a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[1];  /* 008af53b MOV EDX,ECX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 008af53d MOV dword ptr [ESP + 0x14],EDX */
    c->r[3] = 0xa5d4a0u;  /* 008af541 MOV EBX,0xa5d4a0 */
    {   /* 008af546 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xb0u), (uint32_t)(c->r[3]));  /* 008af548 MOV dword ptr [ESP + 0xb0],EBX */
    {   /* 008af54f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[6]));  /* 008af551 MOV dword ptr [ESP + 0xb4],ESI */
    c->r[1] = 0x11u;  /* 008af558 MOV ECX,0x11 */
    c->r[7] = (c->r[4] + 0xb8u);  /* 008af55d LEA EDI,dword ptr [ESP + 0xb8] */
    rep_stosd(c);  /* 008af564 STOSD.REP */
    wr32((c->r[4] + 0xfcu), (uint32_t)(c->r[3]));  /* 008af566 MOV dword ptr [ESP + 0xfc],EBX */
    wr32((c->r[4] + 0x100u), (uint32_t)(0xa5b300u));  /* 008af56d MOV dword ptr [ESP + 0x100],0xa5b300 */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[6]));  /* 008af578 MOV dword ptr [ESP + 0x104],ESI */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[6]));  /* 008af57f MOV dword ptr [ESP + 0x108],ESI */
    c->r[1] = 0xfu;  /* 008af586 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x10cu);  /* 008af58b LEA EDI,dword ptr [ESP + 0x10c] */
    rep_stosd(c);  /* 008af592 STOSD.REP */
    wr32((c->r[4] + 0x148u), (uint32_t)(c->r[3]));  /* 008af594 MOV dword ptr [ESP + 0x148],EBX */
    wr32((c->r[4] + 0x14cu), (uint32_t)(0xa5b2f8u));  /* 008af59b MOV dword ptr [ESP + 0x14c],0xa5b2f8 */
    wr32((c->r[4] + 0x150u), (uint32_t)(c->r[6]));  /* 008af5a6 MOV dword ptr [ESP + 0x150],ESI */
    wr32((c->r[4] + 0x154u), (uint32_t)(c->r[6]));  /* 008af5ad MOV dword ptr [ESP + 0x154],ESI */
    c->r[1] = 0xfu;  /* 008af5b4 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x158u);  /* 008af5b9 LEA EDI,dword ptr [ESP + 0x158] */
    rep_stosd(c);  /* 008af5c0 STOSD.REP */
    wr32((c->r[4] + 0x194u), (uint32_t)(c->r[3]));  /* 008af5c2 MOV dword ptr [ESP + 0x194],EBX */
    c->r[1] = 0xdu;  /* 008af5c9 MOV ECX,0xd */
    c->r[7] = (c->r[4] + 0x1acu);  /* 008af5ce LEA EDI,dword ptr [ESP + 0x1ac] */
    wr32((c->r[4] + 0x198u), (uint32_t)(0xa5b2f8u));  /* 008af5d5 MOV dword ptr [ESP + 0x198],0xa5b2f8 */
    wr32((c->r[4] + 0x19cu), (uint32_t)(c->r[6]));  /* 008af5e0 MOV dword ptr [ESP + 0x19c],ESI */
    wr32((c->r[4] + 0x1a0u), (uint32_t)(0xa5b300u));  /* 008af5e7 MOV dword ptr [ESP + 0x1a0],0xa5b300 */
    wr32((c->r[4] + 0x1a4u), (uint32_t)(c->r[6]));  /* 008af5f2 MOV dword ptr [ESP + 0x1a4],ESI */
    wr32((c->r[4] + 0x1a8u), (uint32_t)(c->r[6]));  /* 008af5f9 MOV dword ptr [ESP + 0x1a8],ESI */
    rep_stosd(c);  /* 008af600 STOSD.REP */
    c->r[3] = 0xa5b2d4u;  /* 008af602 MOV EBX,0xa5b2d4 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 008af607 MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 008af60b MOV dword ptr [ESP + 0x1c],ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 008af60f MOV dword ptr [ESP + 0x20],ESI */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 008af613 MOV dword ptr [ESP + 0x24],ESI */
    c->r[1] = 0xfu;  /* 008af617 MOV ECX,0xf */
    c->r[7] = (c->r[4] + 0x28u);  /* 008af61c LEA EDI,dword ptr [ESP + 0x28] */
    rep_stosd(c);  /* 008af620 STOSD.REP */
    c->r[1] = 0xeu;  /* 008af622 MOV ECX,0xe */
    c->r[7] = (c->r[4] + 0x78u);  /* 008af627 LEA EDI,dword ptr [ESP + 0x78] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[3]));  /* 008af62b MOV dword ptr [ESP + 0x64],EBX */
    wr32((c->r[4] + 0x68u), (uint32_t)(0xa5b2a4u));  /* 008af62f MOV dword ptr [ESP + 0x68],0xa5b2a4 */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[6]));  /* 008af637 MOV dword ptr [ESP + 0x6c],ESI */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[6]));  /* 008af63b MOV dword ptr [ESP + 0x70],ESI */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[6]));  /* 008af63f MOV dword ptr [ESP + 0x74],ESI */
    rep_stosd(c);  /* 008af643 STOSD.REP */
    {   /* 008af645 CMP dword ptr [0xb4f240],0x1 */
        uint32_t ad_ = 0xb4f240u;
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8af64cu; recomp_jump(c, 0x8af7a5u); return; }  /* 008af64c JNE 0x8af7a5 */
    c->eip = 0x8af64cu; recomp_jump(c, 0x8af652u); return;
}
__attribute__((noinline)) void fn_008af652(X86 *RECOMP_CTX c) {
    {   /* 008af652 ADD EDX,0x8c */
        uint32_t a_ = c->r[2], b_ = 0x8cu;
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 008af658 MOV dword ptr [ESP + 0x10],ESI */
    c->r[3] = (c->r[4] + 0xb4u);  /* 008af65c LEA EBX,dword ptr [ESP + 0xb4] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 008af663 MOV dword ptr [ESP + 0xc],EDX */
    c->eip = 0x8af667u; recomp_jump(c, 0x8af670u); return;  /* 008af667 JMP 0x8af670 */
}
__attribute__((noinline)) void fn_008af669(X86 *RECOMP_CTX c) {
    {   /* 008af669 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8af66bu; recomp_jump(c, 0x8af670u); return;  /* 008af66b JMP 0x8af670 */
}
__attribute__((noinline)) void fn_008af670(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0xfffffffcu));  /* 008af670 MOV ECX,dword ptr [EBX + -0x4] */
    c->r[0] = (c->r[4] + 0x1e0u);  /* 008af673 LEA EAX,dword ptr [ESP + 0x1e0] */
    {   /* 008af67a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af67b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af67c CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af681u);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x8af67cu; recomp_jump(c, 0x8af681u); return;
}
__attribute__((noinline)) void fn_008af681(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008af681 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008af685 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2f4u);  /* 008af686 LEA EAX,dword ptr [ESP + 0x2f4] */
    {   /* 008af68d PUSH 0xa5d48c */
        uint32_t v_ = 0xa5d48cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af692 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af693 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af698u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x8af693u; recomp_jump(c, 0x8af698u); return;
}
__attribute__((noinline)) void fn_008af698(X86 *RECOMP_CTX c) {
    {   /* 008af698 ADD ESP,0x14 */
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
    {   /* 008af69b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af69c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2f0u);  /* 008af69d LEA ECX,dword ptr [ESP + 0x2f0] */
    {   /* 008af6a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008af6a5 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008af6a9 PUSH 0xa55de0 */
        uint32_t v_ = 0xa55de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af6ae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1f4u);  /* 008af6af LEA EDX,dword ptr [ESP + 0x1f4] */
    {   /* 008af6b6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af6b7 CALL 0x8b09f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af6bcu);
        recomp_call(c, 0x8b09f0u);
    }
    c->eip = 0x8af6b7u; recomp_jump(c, 0x8af6bcu); return;
}
__attribute__((noinline)) void fn_008af6bc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 008af6bc MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008af6be MOV EAX,dword ptr [ESP + 0xc] */
    c->r[6] = rd32(c->r[0]);  /* 008af6c2 MOV ESI,dword ptr [EAX] */
    {   /* 008af6c4 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8af6c6u; recomp_jump(c, 0x8af6fau); return; }  /* 008af6c6 JE 0x8af6fa */
    c->eip = 0x8af6c6u; recomp_jump(c, 0x8af6c8u); return;
}
__attribute__((noinline)) void fn_008af6c8(X86 *RECOMP_CTX c) {
    {   /* 008af6c8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af6cau; recomp_jump(c, 0x8af6e6u); return; }  /* 008af6ca JE 0x8af6e6 */
    c->eip = 0x8af6cau; recomp_jump(c, 0x8af6ccu); return;
}
__attribute__((noinline)) void fn_008af6cc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 008af6cc LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 008af6cf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af6d0 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8af6d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af6d0u; recomp_jump(c, 0x8af6d6u); return;
}
__attribute__((noinline)) void fn_008af6d6(X86 *RECOMP_CTX c) {
    {   /* 008af6d6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8af6d8u; recomp_jump(c, 0x8af6e6u); return; }  /* 008af6d8 JNE 0x8af6e6 */
    c->eip = 0x8af6d8u; recomp_jump(c, 0x8af6dau); return;
}
__attribute__((noinline)) void fn_008af6da(X86 *RECOMP_CTX c) {
    {   /* 008af6da TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af6dcu; recomp_jump(c, 0x8af6e6u); return; }  /* 008af6dc JE 0x8af6e6 */
    c->eip = 0x8af6dcu; recomp_jump(c, 0x8af6deu); return;
}
__attribute__((noinline)) void fn_008af6de(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008af6de MOV EDX,dword ptr [ESI] */
    {   /* 008af6e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008af6e2 MOV ECX,ESI */
    {   /* 008af6e4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8af6e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af6e4u; recomp_jump(c, 0x8af6e6u); return;
}
__attribute__((noinline)) void fn_008af6e6(X86 *RECOMP_CTX c) {
    {   /* 008af6e6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008af6e8 MOV EAX,dword ptr [ESP + 0xc] */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008af6ec MOV dword ptr [EAX],EDI */
    if (c->eflags_zf) { c->eip = 0x8af6eeu; recomp_jump(c, 0x8af6fau); return; }  /* 008af6ee JE 0x8af6fa */
    c->eip = 0x8af6eeu; recomp_jump(c, 0x8af6f0u); return;
}
__attribute__((noinline)) void fn_008af6f0(X86 *RECOMP_CTX c) {
    {   /* 008af6f0 ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 008af6f3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af6f4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8af6fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af6f4u; recomp_jump(c, 0x8af6fau); return;
}
__attribute__((noinline)) void fn_008af6fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008af6fa MOV EAX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 008af6fe MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 008af702 INC EAX */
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
    {   /* 008af703 ADD ESI,0x4 */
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
    {   /* 008af706 ADD EBX,0x4c */
        uint32_t a_ = c->r[3], b_ = 0x4cu;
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
    {   /* 008af709 CMP EAX,0x2 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008af70c MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 008af710 MOV dword ptr [ESP + 0xc],ESI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8af714u; recomp_jump(c, 0x8af669u); return; }  /* 008af714 JL 0x8af669 */
    c->eip = 0x8af714u; recomp_jump(c, 0x8af71au); return;
}
__attribute__((noinline)) void fn_008af71a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008af71a MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = (c->r[4] + 0x1e0u);  /* 008af71e LEA ECX,dword ptr [ESP + 0x1e0] */
    {   /* 008af725 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af726 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af727 CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af72cu);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x8af727u; recomp_jump(c, 0x8af72cu); return;
}
__attribute__((noinline)) void fn_008af72c(X86 *RECOMP_CTX c) {
    {   /* 008af72c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2f4u);  /* 008af72e LEA EAX,dword ptr [ESP + 0x2f4] */
    {   /* 008af735 PUSH 0xa5d478 */
        uint32_t v_ = 0xa5d478u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af73a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af73b CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af740u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x8af73bu; recomp_jump(c, 0x8af740u); return;
}
__attribute__((noinline)) void fn_008af740(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 008af740 MOV EBX,dword ptr [ESP + 0x28] */
    {   /* 008af744 ADD ESP,0x14 */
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
    {   /* 008af747 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af749 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2f0u);  /* 008af74b LEA ECX,dword ptr [ESP + 0x2f0] */
    {   /* 008af752 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af753 PUSH 0xa55dc8 */
        uint32_t v_ = 0xa55dc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 008af758 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 008af75c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1f4u);  /* 008af75d LEA EAX,dword ptr [ESP + 0x1f4] */
    {   /* 008af764 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008af765 MOV ECX,EBX */
    {   /* 008af767 CALL 0x8b1180 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af76cu);
        recomp_call(c, 0x8b1180u);
    }
    c->eip = 0x8af767u; recomp_jump(c, 0x8af76cu); return;
}
__attribute__((noinline)) void fn_008af76c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x9cu));  /* 008af76c MOV ESI,dword ptr [EBX + 0x9c] */
    c->r[7] = c->r[0];  /* 008af772 MOV EDI,EAX */
    {   /* 008af774 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8af776u; recomp_jump(c, 0x8af8fcu); return; }  /* 008af776 JE 0x8af8fc */
    c->eip = 0x8af776u; recomp_jump(c, 0x8af77cu); return;
}
__attribute__((noinline)) void fn_008af77c(X86 *RECOMP_CTX c) {
    {   /* 008af77c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af77eu; recomp_jump(c, 0x8af79au); return; }  /* 008af77e JE 0x8af79a */
    c->eip = 0x8af77eu; recomp_jump(c, 0x8af780u); return;
}
__attribute__((noinline)) void fn_008af780(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 008af780 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 008af783 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af784 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8af78au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af784u; recomp_jump(c, 0x8af78au); return;
}
__attribute__((noinline)) void fn_008af78a(X86 *RECOMP_CTX c) {
    {   /* 008af78a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8af78cu; recomp_jump(c, 0x8af79au); return; }  /* 008af78c JNE 0x8af79a */
    c->eip = 0x8af78cu; recomp_jump(c, 0x8af78eu); return;
}
__attribute__((noinline)) void fn_008af78e(X86 *RECOMP_CTX c) {
    {   /* 008af78e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af790u; recomp_jump(c, 0x8af79au); return; }  /* 008af790 JE 0x8af79a */
    c->eip = 0x8af790u; recomp_jump(c, 0x8af792u); return;
}
__attribute__((noinline)) void fn_008af792(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008af792 MOV EDX,dword ptr [ESI] */
    {   /* 008af794 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008af796 MOV ECX,ESI */
    {   /* 008af798 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8af79au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af798u; recomp_jump(c, 0x8af79au); return;
}
__attribute__((noinline)) void fn_008af79a(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x9cu), (uint32_t)(c->r[7]));  /* 008af79a MOV dword ptr [EBX + 0x9c],EDI */
    c->eip = 0x8af7a0u; recomp_jump(c, 0x8af8eeu); return;  /* 008af7a0 JMP 0x8af8ee */
}
__attribute__((noinline)) void fn_008af7a5(X86 *RECOMP_CTX c) {
    {   /* 008af7a5 ADD EDX,0x94 */
        uint32_t a_ = c->r[2], b_ = 0x94u;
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
    wr32((c->r[4] + 0x10u), (uint32_t)(0x2u));  /* 008af7ab MOV dword ptr [ESP + 0x10],0x2 */
    c->r[3] = (c->r[4] + 0x14cu);  /* 008af7b3 LEA EBX,dword ptr [ESP + 0x14c] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 008af7ba MOV dword ptr [ESP + 0xc],EDX */
    c->eip = 0x8af7beu; recomp_jump(c, 0x8af7c2u); return;  /* 008af7be JMP 0x8af7c2 */
}
__attribute__((noinline)) void fn_008af7c0(X86 *RECOMP_CTX c) {
    {   /* 008af7c0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8af7c0u; recomp_jump(c, 0x8af7c2u); return;
}
__attribute__((noinline)) void fn_008af7c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0xfffffffcu));  /* 008af7c2 MOV ECX,dword ptr [EBX + -0x4] */
    c->r[0] = (c->r[4] + 0x1e0u);  /* 008af7c5 LEA EAX,dword ptr [ESP + 0x1e0] */
    {   /* 008af7cc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af7cd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af7ce CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af7d3u);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x8af7ceu; recomp_jump(c, 0x8af7d3u); return;
}
__attribute__((noinline)) void fn_008af7d3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 008af7d3 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 008af7d7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2f4u);  /* 008af7d8 LEA EAX,dword ptr [ESP + 0x2f4] */
    {   /* 008af7df PUSH 0xa5d464 */
        uint32_t v_ = 0xa5d464u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af7e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af7e5 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af7eau);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x8af7e5u; recomp_jump(c, 0x8af7eau); return;
}
__attribute__((noinline)) void fn_008af7ea(X86 *RECOMP_CTX c) {
    {   /* 008af7ea ADD ESP,0x14 */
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
    {   /* 008af7ed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af7ee PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2f0u);  /* 008af7ef LEA ECX,dword ptr [ESP + 0x2f0] */
    {   /* 008af7f6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 008af7f7 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 008af7fb PUSH 0xa55dd8 */
        uint32_t v_ = 0xa55dd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af800 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1f4u);  /* 008af801 LEA EDX,dword ptr [ESP + 0x1f4] */
    {   /* 008af808 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af809 CALL 0x8b09f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af80eu);
        recomp_call(c, 0x8b09f0u);
    }
    c->eip = 0x8af809u; recomp_jump(c, 0x8af80eu); return;
}
__attribute__((noinline)) void fn_008af80e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 008af80e MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008af810 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[6] = rd32(c->r[0]);  /* 008af814 MOV ESI,dword ptr [EAX] */
    {   /* 008af816 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8af818u; recomp_jump(c, 0x8af84cu); return; }  /* 008af818 JE 0x8af84c */
    c->eip = 0x8af818u; recomp_jump(c, 0x8af81au); return;
}
__attribute__((noinline)) void fn_008af81a(X86 *RECOMP_CTX c) {
    {   /* 008af81a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af81cu; recomp_jump(c, 0x8af838u); return; }  /* 008af81c JE 0x8af838 */
    c->eip = 0x8af81cu; recomp_jump(c, 0x8af81eu); return;
}
__attribute__((noinline)) void fn_008af81e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 008af81e LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 008af821 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af822 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8af828u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af822u; recomp_jump(c, 0x8af828u); return;
}
__attribute__((noinline)) void fn_008af828(X86 *RECOMP_CTX c) {
    {   /* 008af828 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8af82au; recomp_jump(c, 0x8af838u); return; }  /* 008af82a JNE 0x8af838 */
    c->eip = 0x8af82au; recomp_jump(c, 0x8af82cu); return;
}
__attribute__((noinline)) void fn_008af82c(X86 *RECOMP_CTX c) {
    {   /* 008af82c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af82eu; recomp_jump(c, 0x8af838u); return; }  /* 008af82e JE 0x8af838 */
    c->eip = 0x8af82eu; recomp_jump(c, 0x8af830u); return;
}
__attribute__((noinline)) void fn_008af830(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008af830 MOV EDX,dword ptr [ESI] */
    {   /* 008af832 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008af834 MOV ECX,ESI */
    {   /* 008af836 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8af838u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af836u; recomp_jump(c, 0x8af838u); return;
}
__attribute__((noinline)) void fn_008af838(X86 *RECOMP_CTX c) {
    {   /* 008af838 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 008af83a MOV EAX,dword ptr [ESP + 0xc] */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008af83e MOV dword ptr [EAX],EDI */
    if (c->eflags_zf) { c->eip = 0x8af840u; recomp_jump(c, 0x8af84cu); return; }  /* 008af840 JE 0x8af84c */
    c->eip = 0x8af840u; recomp_jump(c, 0x8af842u); return;
}
__attribute__((noinline)) void fn_008af842(X86 *RECOMP_CTX c) {
    {   /* 008af842 ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 008af845 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af846 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8af84cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af846u; recomp_jump(c, 0x8af84cu); return;
}
__attribute__((noinline)) void fn_008af84c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008af84c MOV EAX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 008af850 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 008af854 INC EAX */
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
    {   /* 008af855 ADD ESI,0x4 */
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
    {   /* 008af858 ADD EBX,0x4c */
        uint32_t a_ = c->r[3], b_ = 0x4cu;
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
    {   /* 008af85b CMP EAX,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008af85e MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 008af862 MOV dword ptr [ESP + 0xc],ESI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8af866u; recomp_jump(c, 0x8af7c0u); return; }  /* 008af866 JL 0x8af7c0 */
    c->eip = 0x8af866u; recomp_jump(c, 0x8af86cu); return;
}
__attribute__((noinline)) void fn_008af86c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 008af86c MOV EDX,dword ptr [ESP + 0x64] */
    c->r[1] = (c->r[4] + 0x1e0u);  /* 008af870 LEA ECX,dword ptr [ESP + 0x1e0] */
    {   /* 008af877 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af878 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af879 CALL 0x8b0560 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af87eu);
        recomp_call(c, 0x8b0560u);
    }
    c->eip = 0x8af879u; recomp_jump(c, 0x8af87eu); return;
}
__attribute__((noinline)) void fn_008af87e(X86 *RECOMP_CTX c) {
    {   /* 008af87e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2f4u);  /* 008af880 LEA EAX,dword ptr [ESP + 0x2f4] */
    {   /* 008af887 PUSH 0xa5d450 */
        uint32_t v_ = 0xa5d450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af88c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af88d CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af892u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x8af88du; recomp_jump(c, 0x8af892u); return;
}
__attribute__((noinline)) void fn_008af892(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 008af892 MOV EBX,dword ptr [ESP + 0x28] */
    {   /* 008af896 ADD ESP,0x14 */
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
    {   /* 008af899 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af89b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2f0u);  /* 008af89d LEA ECX,dword ptr [ESP + 0x2f0] */
    {   /* 008af8a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af8a5 PUSH 0xa55dc0 */
        uint32_t v_ = 0xa55dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x78u);  /* 008af8aa LEA EDX,dword ptr [ESP + 0x78] */
    {   /* 008af8ae PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1f4u);  /* 008af8af LEA EAX,dword ptr [ESP + 0x1f4] */
    {   /* 008af8b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008af8b7 MOV ECX,EBX */
    {   /* 008af8b9 CALL 0x8b1180 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af8beu);
        recomp_call(c, 0x8b1180u);
    }
    c->eip = 0x8af8b9u; recomp_jump(c, 0x8af8beu); return;
}
__attribute__((noinline)) void fn_008af8be(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0xa0u));  /* 008af8be MOV ESI,dword ptr [EBX + 0xa0] */
    c->r[7] = c->r[0];  /* 008af8c4 MOV EDI,EAX */
    {   /* 008af8c6 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8af8c8u; recomp_jump(c, 0x8af8fcu); return; }  /* 008af8c8 JE 0x8af8fc */
    c->eip = 0x8af8c8u; recomp_jump(c, 0x8af8cau); return;
}
__attribute__((noinline)) void fn_008af8ca(X86 *RECOMP_CTX c) {
    {   /* 008af8ca TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af8ccu; recomp_jump(c, 0x8af8e8u); return; }  /* 008af8cc JE 0x8af8e8 */
    c->eip = 0x8af8ccu; recomp_jump(c, 0x8af8ceu); return;
}
__attribute__((noinline)) void fn_008af8ce(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 008af8ce LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 008af8d1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af8d2 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8af8d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af8d2u; recomp_jump(c, 0x8af8d8u); return;
}
__attribute__((noinline)) void fn_008af8d8(X86 *RECOMP_CTX c) {
    {   /* 008af8d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8af8dau; recomp_jump(c, 0x8af8e8u); return; }  /* 008af8da JNE 0x8af8e8 */
    c->eip = 0x8af8dau; recomp_jump(c, 0x8af8dcu); return;
}
__attribute__((noinline)) void fn_008af8dc(X86 *RECOMP_CTX c) {
    {   /* 008af8dc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af8deu; recomp_jump(c, 0x8af8e8u); return; }  /* 008af8de JE 0x8af8e8 */
    c->eip = 0x8af8deu; recomp_jump(c, 0x8af8e0u); return;
}
__attribute__((noinline)) void fn_008af8e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008af8e0 MOV EDX,dword ptr [ESI] */
    {   /* 008af8e2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008af8e4 MOV ECX,ESI */
    {   /* 008af8e6 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8af8e8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af8e6u; recomp_jump(c, 0x8af8e8u); return;
}
__attribute__((noinline)) void fn_008af8e8(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0xa0u), (uint32_t)(c->r[7]));  /* 008af8e8 MOV dword ptr [EBX + 0xa0],EDI */
    c->eip = 0x8af8e8u; recomp_jump(c, 0x8af8eeu); return;
}
__attribute__((noinline)) void fn_008af8ee(X86 *RECOMP_CTX c) {
    {   /* 008af8ee TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af8f0u; recomp_jump(c, 0x8af8fcu); return; }  /* 008af8f0 JE 0x8af8fc */
    c->eip = 0x8af8f0u; recomp_jump(c, 0x8af8f2u); return;
}
__attribute__((noinline)) void fn_008af8f2(X86 *RECOMP_CTX c) {
    {   /* 008af8f2 ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 008af8f5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af8f6 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8af8fcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af8f6u; recomp_jump(c, 0x8af8fcu); return;
}
__attribute__((noinline)) void fn_008af8fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3f4u));  /* 008af8fc MOV ECX,dword ptr [ESP + 0x3f4] */
    {   /* 008af903 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x8af908u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x8af903u; recomp_jump(c, 0x8af908u); return;
}
__attribute__((noinline)) void fn_008af908(X86 *RECOMP_CTX c) {
    {   /* 008af908 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008af909 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008af90a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 008af90b MOV ESP,EBP */
    {   /* 008af90d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008af90e RET */
}
__attribute__((noinline)) void fn_008af910(X86 *RECOMP_CTX c) {
    {   /* 008af910 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af912 PUSH 0x9911d8 */
        uint32_t v_ = 0x9911d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008af917 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008af91d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008af91e MOV dword ptr FS:[0x0],ESP */
    {   /* 008af925 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af926 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af927 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af928 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 008af929 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 008af92d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af92e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008af92f MOV ESI,ECX */
    {   /* 008af931 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af936u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8af931u; recomp_jump(c, 0x8af936u); return;
}
__attribute__((noinline)) void fn_008af936(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008af936 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008af93a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af93c PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af93e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af940 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 008af941 MOV dword ptr [ESP + 0x30],0x0 */
    {   /* 008af949 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af94eu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8af949u; recomp_jump(c, 0x8af94eu); return;
}
__attribute__((noinline)) void fn_008af94e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 008af94e MOV ECX,dword ptr [ESI + 0x7c] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008af951 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 008af955 MOV EAX,dword ptr [ECX + 0x14] */
    {   /* 008af958 ADD ESP,0x14 */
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
    {   /* 008af95b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af95c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af95d CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af962u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8af95du; recomp_jump(c, 0x8af962u); return;
}
__attribute__((noinline)) void fn_008af962(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x7cu));  /* 008af962 MOV EBP,dword ptr [ESI + 0x7c] */
    c->r[3] = rd32((c->r[6] + 0x8cu));  /* 008af965 MOV EBX,dword ptr [ESI + 0x8c] */
    c->r[7] = rd32((c->r[5] + 0x58u));  /* 008af96b MOV EDI,dword ptr [EBP + 0x58] */
    {   /* 008af96e CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8af970u; recomp_jump(c, 0x8af9a1u); return; }  /* 008af970 JE 0x8af9a1 */
    c->eip = 0x8af970u; recomp_jump(c, 0x8af972u); return;
}
__attribute__((noinline)) void fn_008af972(X86 *RECOMP_CTX c) {
    {   /* 008af972 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af974u; recomp_jump(c, 0x8af990u); return; }  /* 008af974 JE 0x8af990 */
    c->eip = 0x8af974u; recomp_jump(c, 0x8af976u); return;
}
__attribute__((noinline)) void fn_008af976(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 008af976 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 008af979 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af97a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8af980u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af97au; recomp_jump(c, 0x8af980u); return;
}
__attribute__((noinline)) void fn_008af980(X86 *RECOMP_CTX c) {
    {   /* 008af980 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8af982u; recomp_jump(c, 0x8af990u); return; }  /* 008af982 JNE 0x8af990 */
    c->eip = 0x8af982u; recomp_jump(c, 0x8af984u); return;
}
__attribute__((noinline)) void fn_008af984(X86 *RECOMP_CTX c) {
    {   /* 008af984 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af986u; recomp_jump(c, 0x8af990u); return; }  /* 008af986 JE 0x8af990 */
    c->eip = 0x8af986u; recomp_jump(c, 0x8af988u); return;
}
__attribute__((noinline)) void fn_008af988(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008af988 MOV EDX,dword ptr [EDI] */
    {   /* 008af98a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008af98c MOV ECX,EDI */
    {   /* 008af98e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8af990u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af98eu; recomp_jump(c, 0x8af990u); return;
}
__attribute__((noinline)) void fn_008af990(X86 *RECOMP_CTX c) {
    {   /* 008af990 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x58u), (uint32_t)(c->r[3]));  /* 008af992 MOV dword ptr [EBP + 0x58],EBX */
    if (c->eflags_zf) { c->eip = 0x8af995u; recomp_jump(c, 0x8af9a1u); return; }  /* 008af995 JE 0x8af9a1 */
    c->eip = 0x8af995u; recomp_jump(c, 0x8af997u); return;
}
__attribute__((noinline)) void fn_008af997(X86 *RECOMP_CTX c) {
    {   /* 008af997 ADD EBX,0x4 */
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
    {   /* 008af99a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af99b CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8af9a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af99bu; recomp_jump(c, 0x8af9a1u); return;
}
__attribute__((noinline)) void fn_008af9a1(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x7cu));  /* 008af9a1 MOV EBP,dword ptr [ESI + 0x7c] */
    c->r[3] = rd32((c->r[6] + 0x9cu));  /* 008af9a4 MOV EBX,dword ptr [ESI + 0x9c] */
    c->r[7] = rd32((c->r[5] + 0x44u));  /* 008af9aa MOV EDI,dword ptr [EBP + 0x44] */
    {   /* 008af9ad CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x8af9afu; recomp_jump(c, 0x8af9e0u); return; }  /* 008af9af JE 0x8af9e0 */
    c->eip = 0x8af9afu; recomp_jump(c, 0x8af9b1u); return;
}
__attribute__((noinline)) void fn_008af9b1(X86 *RECOMP_CTX c) {
    {   /* 008af9b1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af9b3u; recomp_jump(c, 0x8af9cfu); return; }  /* 008af9b3 JE 0x8af9cf */
    c->eip = 0x8af9b3u; recomp_jump(c, 0x8af9b5u); return;
}
__attribute__((noinline)) void fn_008af9b5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008af9b5 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 008af9b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af9b9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8af9bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af9b9u; recomp_jump(c, 0x8af9bfu); return;
}
__attribute__((noinline)) void fn_008af9bf(X86 *RECOMP_CTX c) {
    {   /* 008af9bf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8af9c1u; recomp_jump(c, 0x8af9cfu); return; }  /* 008af9c1 JNE 0x8af9cf */
    c->eip = 0x8af9c1u; recomp_jump(c, 0x8af9c3u); return;
}
__attribute__((noinline)) void fn_008af9c3(X86 *RECOMP_CTX c) {
    {   /* 008af9c3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8af9c5u; recomp_jump(c, 0x8af9cfu); return; }  /* 008af9c5 JE 0x8af9cf */
    c->eip = 0x8af9c5u; recomp_jump(c, 0x8af9c7u); return;
}
__attribute__((noinline)) void fn_008af9c7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008af9c7 MOV EDX,dword ptr [EDI] */
    {   /* 008af9c9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008af9cb MOV ECX,EDI */
    {   /* 008af9cd CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8af9cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af9cdu; recomp_jump(c, 0x8af9cfu); return;
}
__attribute__((noinline)) void fn_008af9cf(X86 *RECOMP_CTX c) {
    {   /* 008af9cf TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x44u), (uint32_t)(c->r[3]));  /* 008af9d1 MOV dword ptr [EBP + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x8af9d4u; recomp_jump(c, 0x8af9e0u); return; }  /* 008af9d4 JE 0x8af9e0 */
    c->eip = 0x8af9d4u; recomp_jump(c, 0x8af9d6u); return;
}
__attribute__((noinline)) void fn_008af9d6(X86 *RECOMP_CTX c) {
    {   /* 008af9d6 ADD EBX,0x4 */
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
    {   /* 008af9d9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008af9da CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8af9e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8af9dau; recomp_jump(c, 0x8af9e0u); return;
}
__attribute__((noinline)) void fn_008af9e0(X86 *RECOMP_CTX c) {
    {   /* 008af9e0 CMP dword ptr [0xb4f240],0x2 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8af9e7u; recomp_jump(c, 0x8afa09u); return; }  /* 008af9e7 JL 0x8afa09 */
    c->eip = 0x8af9e7u; recomp_jump(c, 0x8af9e9u); return;
}
__attribute__((noinline)) void fn_008af9e9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x7cu));  /* 008af9e9 MOV EDI,dword ptr [ESI + 0x7c] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008af9ec MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008af9ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8af9f1u; recomp_jump(c, 0x8af9fbu); return; }  /* 008af9f1 JNE 0x8af9fb */
    c->eip = 0x8af9f1u; recomp_jump(c, 0x8af9f3u); return;
}
__attribute__((noinline)) void fn_008af9f3(X86 *RECOMP_CTX c) {
    {   /* 008af9f3 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8af9f8u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8af9f3u; recomp_jump(c, 0x8af9f8u); return;
}
__attribute__((noinline)) void fn_008af9f8(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008af9f8 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8af9f8u; recomp_jump(c, 0x8af9fbu); return;
}
__attribute__((noinline)) void fn_008af9fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008af9fb MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008af9fe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa00 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa02 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa04 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afa09u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8afa04u; recomp_jump(c, 0x8afa09u); return;
}
__attribute__((noinline)) void fn_008afa09(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x7cu));  /* 008afa09 MOV EDI,dword ptr [ESI + 0x7c] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008afa0c MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008afa0f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8afa11u; recomp_jump(c, 0x8afa1bu); return; }  /* 008afa11 JNE 0x8afa1b */
    c->eip = 0x8afa11u; recomp_jump(c, 0x8afa13u); return;
}
__attribute__((noinline)) void fn_008afa13(X86 *RECOMP_CTX c) {
    {   /* 008afa13 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afa18u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8afa13u; recomp_jump(c, 0x8afa18u); return;
}
__attribute__((noinline)) void fn_008afa18(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008afa18 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8afa18u; recomp_jump(c, 0x8afa1bu); return;
}
__attribute__((noinline)) void fn_008afa1b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008afa1b MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008afa1e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa20 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa22 PUSH 0xa8 */
        uint32_t v_ = 0xa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa27 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afa2cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8afa27u; recomp_jump(c, 0x8afa2cu); return;
}
__attribute__((noinline)) void fn_008afa2c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x7cu));  /* 008afa2c MOV EDI,dword ptr [ESI + 0x7c] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008afa2f MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008afa32 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8afa34u; recomp_jump(c, 0x8afa3eu); return; }  /* 008afa34 JNE 0x8afa3e */
    c->eip = 0x8afa34u; recomp_jump(c, 0x8afa36u); return;
}
__attribute__((noinline)) void fn_008afa36(X86 *RECOMP_CTX c) {
    {   /* 008afa36 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afa3bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8afa36u; recomp_jump(c, 0x8afa3bu); return;
}
__attribute__((noinline)) void fn_008afa3b(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008afa3b MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8afa3bu; recomp_jump(c, 0x8afa3eu); return;
}
__attribute__((noinline)) void fn_008afa3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008afa3e MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008afa41 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa43 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa45 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa47 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afa4cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8afa47u; recomp_jump(c, 0x8afa4cu); return;
}
__attribute__((noinline)) void fn_008afa4c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x7cu));  /* 008afa4c MOV EDI,dword ptr [ESI + 0x7c] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008afa4f MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008afa52 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8afa54u; recomp_jump(c, 0x8afa5eu); return; }  /* 008afa54 JNE 0x8afa5e */
    c->eip = 0x8afa54u; recomp_jump(c, 0x8afa56u); return;
}
__attribute__((noinline)) void fn_008afa56(X86 *RECOMP_CTX c) {
    {   /* 008afa56 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afa5bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8afa56u; recomp_jump(c, 0x8afa5bu); return;
}
__attribute__((noinline)) void fn_008afa5b(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008afa5b MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8afa5bu; recomp_jump(c, 0x8afa5eu); return;
}
__attribute__((noinline)) void fn_008afa5e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008afa5e MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008afa61 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa63 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa65 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa67 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afa6cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8afa67u; recomp_jump(c, 0x8afa6cu); return;
}
__attribute__((noinline)) void fn_008afa6c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x7cu));  /* 008afa6c MOV EDI,dword ptr [ESI + 0x7c] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 008afa6f MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 008afa72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8afa74u; recomp_jump(c, 0x8afa7eu); return; }  /* 008afa74 JNE 0x8afa7e */
    c->eip = 0x8afa74u; recomp_jump(c, 0x8afa76u); return;
}
__attribute__((noinline)) void fn_008afa76(X86 *RECOMP_CTX c) {
    {   /* 008afa76 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afa7bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8afa76u; recomp_jump(c, 0x8afa7bu); return;
}
__attribute__((noinline)) void fn_008afa7b(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 008afa7b MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x8afa7bu; recomp_jump(c, 0x8afa7eu); return;
}
__attribute__((noinline)) void fn_008afa7e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 008afa7e MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 008afa81 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa83 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa85 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afa87 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afa8cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8afa87u; recomp_jump(c, 0x8afa8cu); return;
}
__attribute__((noinline)) void fn_008afa8c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x7cu));  /* 008afa8c MOV ESI,dword ptr [ESI + 0x7c] */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 008afa8f MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 008afa92 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8afa94u; recomp_jump(c, 0x8afa9eu); return; }  /* 008afa94 JNE 0x8afa9e */
    c->eip = 0x8afa94u; recomp_jump(c, 0x8afa96u); return;
}
__attribute__((noinline)) void fn_008afa96(X86 *RECOMP_CTX c) {
    {   /* 008afa96 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afa9bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8afa96u; recomp_jump(c, 0x8afa9bu); return;
}
__attribute__((noinline)) void fn_008afa9b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008afa9b MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8afa9bu; recomp_jump(c, 0x8afa9eu); return;
}
__attribute__((noinline)) void fn_008afa9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008afa9e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008afaa1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afaa3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afaa5 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afaa7 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afaacu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8afaa7u; recomp_jump(c, 0x8afaacu); return;
}
__attribute__((noinline)) void fn_008afaac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008afaac MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 008afab0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 008afab2 MOV dword ptr [ESP + 0x1c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8afabau; recomp_jump(c, 0x8afad2u); return; }  /* 008afaba JE 0x8afad2 */
    c->eip = 0x8afabau; recomp_jump(c, 0x8afabcu); return;
}
__attribute__((noinline)) void fn_008afabc(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x5cu));  /* 008afabc MOV ESI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008afabf MOV ECX,EAX */
    {   /* 008afac1 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008afac4 DEC ESI */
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
    c->r[2] = c->r[6];  /* 008afac5 MOV EDX,ESI */
    {   /* 008afac7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 008afac9 MOV dword ptr [EAX],ESI */
    if (!c->eflags_zf) { c->eip = 0x8afacbu; recomp_jump(c, 0x8afad2u); return; }  /* 008afacb JNE 0x8afad2 */
    c->eip = 0x8afacbu; recomp_jump(c, 0x8afacdu); return;
}
__attribute__((noinline)) void fn_008afacd(X86 *RECOMP_CTX c) {
    {   /* 008afacd CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afad2u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8afacdu; recomp_jump(c, 0x8afad2u); return;
}
__attribute__((noinline)) void fn_008afad2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008afad2 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 008afad6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008afad7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008afad8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008afad9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008afada MOV dword ptr FS:[0x0],ECX */
    {   /* 008afae1 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008afae4 RET */
}
__attribute__((noinline)) void fn_008afaf0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x7cu));  /* 008afaf0 MOV EDX,dword ptr [ECX + 0x7c] */
    c->r[0] = rd32(c->r[1]);  /* 008afaf3 MOV EAX,dword ptr [ECX] */
    {   /* 008afaf5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afaf6 CALL dword ptr [EAX + 0x94] */
        uint32_t t_ = rd32((c->r[0] + 0x94u));
        c->r[4] -= 4; wr32(c->r[4], 0x8afafcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afaf6u; recomp_jump(c, 0x8afafcu); return;
}
__attribute__((noinline)) void fn_008afafc(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008afafc RET */
}
__attribute__((noinline)) void fn_008afb00(X86 *RECOMP_CTX c) {
    {   /* 008afb00 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb02 PUSH 0x99123e */
        uint32_t v_ = 0x99123eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008afb07 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008afb0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008afb0e MOV dword ptr FS:[0x0],ESP */
    {   /* 008afb15 SUB ESP,0x8 */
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
    {   /* 008afb18 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb19 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb1a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008afb1b MOV ESI,ECX */
    {   /* 008afb1d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008afb1e MOV dword ptr [ESP + 0x14],ESI */
    {   /* 008afb22 CALL 0x8b19e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afb27u);
        recomp_call(c, 0x8b19e0u);
    }
    c->eip = 0x8afb22u; recomp_jump(c, 0x8afb27u); return;
}
__attribute__((noinline)) void fn_008afb27(X86 *RECOMP_CTX c) {
    {   /* 008afb27 PUSH 0x401540 */
        uint32_t v_ = 0x401540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb2c PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb31 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb33 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x7cu);  /* 008afb35 LEA EAX,dword ptr [ESI + 0x7c] */
    {   /* 008afb38 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008afb3a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 008afb3b MOV dword ptr [ESP + 0x34],EDI */
    wr32(c->r[6], (uint32_t)(0xa5d340u));  /* 008afb3f MOV dword ptr [ESI],0xa5d340 */
    {   /* 008afb45 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x8afb4au);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x8afb45u; recomp_jump(c, 0x8afb4au); return;
}
__attribute__((noinline)) void fn_008afb4a(X86 *RECOMP_CTX c) {
    {   /* 008afb4a PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb4f PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb54 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb56 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x8cu);  /* 008afb58 LEA EBP,dword ptr [ESI + 0x8c] */
    {   /* 008afb5e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x34u), (uint8_t)(0x1u));  /* 008afb5f MOV byte ptr [ESP + 0x34],0x1 */
    {   /* 008afb64 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x8afb69u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x8afb64u; recomp_jump(c, 0x8afb69u); return;
}
__attribute__((noinline)) void fn_008afb69(X86 *RECOMP_CTX c) {
    {   /* 008afb69 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb6e PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb73 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x9cu);  /* 008afb75 LEA EAX,dword ptr [ESI + 0x9c] */
    {   /* 008afb7b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afb7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x34u), (uint8_t)(0x2u));  /* 008afb7e MOV byte ptr [ESP + 0x34],0x2 */
    {   /* 008afb83 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x8afb88u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x8afb83u; recomp_jump(c, 0x8afb88u); return;
}
__attribute__((noinline)) void fn_008afb88(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xb0u), (uint32_t)(c->r[7]));  /* 008afb88 MOV dword ptr [ESI + 0xb0],EDI */
    wr32((c->r[6] + 0xb4u), (uint32_t)(c->r[7]));  /* 008afb8e MOV dword ptr [ESI + 0xb4],EDI */
    wr32((c->r[6] + 0xb8u), (uint32_t)(c->r[7]));  /* 008afb94 MOV dword ptr [ESI + 0xb8],EDI */
    wr32((c->r[6] + 0xbcu), (uint32_t)(c->r[7]));  /* 008afb9a MOV dword ptr [ESI + 0xbc],EDI */
    wr32((c->r[6] + 0xc0u), (uint32_t)(c->r[7]));  /* 008afba0 MOV dword ptr [ESI + 0xc0],EDI */
    wr32((c->r[6] + 0xc4u), (uint32_t)(c->r[7]));  /* 008afba6 MOV dword ptr [ESI + 0xc4],EDI */
    wr32((c->r[6] + 0xc8u), (uint32_t)(c->r[7]));  /* 008afbac MOV dword ptr [ESI + 0xc8],EDI */
    wr32((c->r[6] + 0xccu), (uint32_t)(c->r[7]));  /* 008afbb2 MOV dword ptr [ESI + 0xcc],EDI */
    wr32((c->r[6] + 0xd0u), (uint32_t)(c->r[7]));  /* 008afbb8 MOV dword ptr [ESI + 0xd0],EDI */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[7]));  /* 008afbbe MOV dword ptr [ESI + 0xd4],EDI */
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[7]));  /* 008afbc4 MOV dword ptr [ESI + 0xd8],EDI */
    wr32((c->r[6] + 0xdcu), (uint32_t)(c->r[7]));  /* 008afbca MOV dword ptr [ESI + 0xdc],EDI */
    wr32((c->r[6] + 0xe0u), (uint32_t)(c->r[7]));  /* 008afbd0 MOV dword ptr [ESI + 0xe0],EDI */
    wr32((c->r[6] + 0xe4u), (uint32_t)(c->r[7]));  /* 008afbd6 MOV dword ptr [ESI + 0xe4],EDI */
    wr32((c->r[6] + 0xe8u), (uint32_t)(c->r[7]));  /* 008afbdc MOV dword ptr [ESI + 0xe8],EDI */
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[7]));  /* 008afbe2 MOV dword ptr [ESI + 0xec],EDI */
    wr32((c->r[6] + 0xf0u), (uint32_t)(c->r[7]));  /* 008afbe8 MOV dword ptr [ESI + 0xf0],EDI */
    wr32((c->r[6] + 0xf4u), (uint32_t)(c->r[7]));  /* 008afbee MOV dword ptr [ESI + 0xf4],EDI */
    wr32((c->r[6] + 0xf8u), (uint32_t)(c->r[7]));  /* 008afbf4 MOV dword ptr [ESI + 0xf8],EDI */
    wr32((c->r[6] + 0xfcu), (uint32_t)(c->r[7]));  /* 008afbfa MOV dword ptr [ESI + 0xfc],EDI */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x3u));  /* 008afc00 MOV byte ptr [ESP + 0x20],0x3 */
    wr32((c->r[6] + 0x100u), (uint32_t)(c->r[7]));  /* 008afc05 MOV dword ptr [ESI + 0x100],EDI */
    wr32((c->r[6] + 0x104u), (uint32_t)(c->r[7]));  /* 008afc0b MOV dword ptr [ESI + 0x104],EDI */
    wr32((c->r[6] + 0x108u), (uint32_t)(c->r[7]));  /* 008afc11 MOV dword ptr [ESI + 0x108],EDI */
    wr32((c->r[6] + 0x10cu), (uint32_t)(c->r[7]));  /* 008afc17 MOV dword ptr [ESI + 0x10c],EDI */
    c->r[3] = c->r[5];  /* 008afc1d MOV EBX,EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x4u));  /* 008afc1f MOV dword ptr [ESP + 0x10],0x4 */
    c->eip = 0x8afc1fu; recomp_jump(c, 0x8afc27u); return;
}
__attribute__((noinline)) void fn_008afc27(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 008afc27 MOV EBP,dword ptr [EBX] */
    {   /* 008afc29 CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8afc2bu; recomp_jump(c, 0x8afc4au); return; }  /* 008afc2b JE 0x8afc4a */
    c->eip = 0x8afc2bu; recomp_jump(c, 0x8afc2du); return;
}
__attribute__((noinline)) void fn_008afc2d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 008afc2d LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 008afc30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afc31 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8afc37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afc31u; recomp_jump(c, 0x8afc37u); return;
}
__attribute__((noinline)) void fn_008afc37(X86 *RECOMP_CTX c) {
    {   /* 008afc37 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8afc39u; recomp_jump(c, 0x8afc48u); return; }  /* 008afc39 JNE 0x8afc48 */
    c->eip = 0x8afc39u; recomp_jump(c, 0x8afc3bu); return;
}
__attribute__((noinline)) void fn_008afc3b(X86 *RECOMP_CTX c) {
    {   /* 008afc3b CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8afc3du; recomp_jump(c, 0x8afc48u); return; }  /* 008afc3d JE 0x8afc48 */
    c->eip = 0x8afc3du; recomp_jump(c, 0x8afc3fu); return;
}
__attribute__((noinline)) void fn_008afc3f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 008afc3f MOV EDX,dword ptr [EBP] */
    {   /* 008afc42 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008afc44 MOV ECX,EBP */
    {   /* 008afc46 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8afc48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afc46u; recomp_jump(c, 0x8afc48u); return;
}
__attribute__((noinline)) void fn_008afc48(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[7]));  /* 008afc48 MOV dword ptr [EBX],EDI */
    c->eip = 0x8afc48u; recomp_jump(c, 0x8afc4au); return;
}
__attribute__((noinline)) void fn_008afc4a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008afc4a MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 008afc4e ADD EBX,0x4 */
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
    {   /* 008afc51 DEC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008afc52 MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x8afc56u; recomp_jump(c, 0x8afc27u); return; }  /* 008afc56 JNE 0x8afc27 */
    c->eip = 0x8afc56u; recomp_jump(c, 0x8afc58u); return;
}
__attribute__((noinline)) void fn_008afc58(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[6] + 0x9cu);  /* 008afc58 LEA EBX,dword ptr [ESI + 0x9c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x2u));  /* 008afc5e MOV dword ptr [ESP + 0x10],0x2 */
    c->eip = 0x8afc5eu; recomp_jump(c, 0x8afc66u); return;
}
__attribute__((noinline)) void fn_008afc66(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 008afc66 MOV EBP,dword ptr [EBX] */
    {   /* 008afc68 CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8afc6au; recomp_jump(c, 0x8afc89u); return; }  /* 008afc6a JE 0x8afc89 */
    c->eip = 0x8afc6au; recomp_jump(c, 0x8afc6cu); return;
}
__attribute__((noinline)) void fn_008afc6c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x4u);  /* 008afc6c LEA EAX,dword ptr [EBP + 0x4] */
    {   /* 008afc6f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afc70 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8afc76u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afc70u; recomp_jump(c, 0x8afc76u); return;
}
__attribute__((noinline)) void fn_008afc76(X86 *RECOMP_CTX c) {
    {   /* 008afc76 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8afc78u; recomp_jump(c, 0x8afc87u); return; }  /* 008afc78 JNE 0x8afc87 */
    c->eip = 0x8afc78u; recomp_jump(c, 0x8afc7au); return;
}
__attribute__((noinline)) void fn_008afc7a(X86 *RECOMP_CTX c) {
    {   /* 008afc7a CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8afc7cu; recomp_jump(c, 0x8afc87u); return; }  /* 008afc7c JE 0x8afc87 */
    c->eip = 0x8afc7cu; recomp_jump(c, 0x8afc7eu); return;
}
__attribute__((noinline)) void fn_008afc7e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 008afc7e MOV EDX,dword ptr [EBP] */
    {   /* 008afc81 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 008afc83 MOV ECX,EBP */
    {   /* 008afc85 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8afc87u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afc85u; recomp_jump(c, 0x8afc87u); return;
}
__attribute__((noinline)) void fn_008afc87(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[7]));  /* 008afc87 MOV dword ptr [EBX],EDI */
    c->eip = 0x8afc87u; recomp_jump(c, 0x8afc89u); return;
}
__attribute__((noinline)) void fn_008afc89(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008afc89 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 008afc8d ADD EBX,0x4 */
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
    {   /* 008afc90 DEC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008afc91 MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x8afc95u; recomp_jump(c, 0x8afc66u); return; }  /* 008afc95 JNE 0x8afc66 */
    c->eip = 0x8afc95u; recomp_jump(c, 0x8afc97u); return;
}
__attribute__((noinline)) void fn_008afc97(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x24u));  /* 008afc97 MOV EBX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 008afc9a MOV EBP,dword ptr [ESP + 0x28] */
    {   /* 008afc9e CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8afca0u; recomp_jump(c, 0x8afcd1u); return; }  /* 008afca0 JE 0x8afcd1 */
    c->eip = 0x8afca0u; recomp_jump(c, 0x8afca2u); return;
}
__attribute__((noinline)) void fn_008afca2(X86 *RECOMP_CTX c) {
    {   /* 008afca2 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8afca4u; recomp_jump(c, 0x8afcc0u); return; }  /* 008afca4 JE 0x8afcc0 */
    c->eip = 0x8afca4u; recomp_jump(c, 0x8afca6u); return;
}
__attribute__((noinline)) void fn_008afca6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 008afca6 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 008afca9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afcaa CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8afcb0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afcaau; recomp_jump(c, 0x8afcb0u); return;
}
__attribute__((noinline)) void fn_008afcb0(X86 *RECOMP_CTX c) {
    {   /* 008afcb0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8afcb2u; recomp_jump(c, 0x8afcc0u); return; }  /* 008afcb2 JNE 0x8afcc0 */
    c->eip = 0x8afcb2u; recomp_jump(c, 0x8afcb4u); return;
}
__attribute__((noinline)) void fn_008afcb4(X86 *RECOMP_CTX c) {
    {   /* 008afcb4 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8afcb6u; recomp_jump(c, 0x8afcc0u); return; }  /* 008afcb6 JE 0x8afcc0 */
    c->eip = 0x8afcb6u; recomp_jump(c, 0x8afcb8u); return;
}
__attribute__((noinline)) void fn_008afcb8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 008afcb8 MOV EDX,dword ptr [EBX] */
    {   /* 008afcba PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008afcbc MOV ECX,EBX */
    {   /* 008afcbe CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8afcc0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afcbeu; recomp_jump(c, 0x8afcc0u); return;
}
__attribute__((noinline)) void fn_008afcc0(X86 *RECOMP_CTX c) {
    {   /* 008afcc0 CMP EBP,EDI */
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
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[5]));  /* 008afcc2 MOV dword ptr [ESI + 0x24],EBP */
    if (c->eflags_zf) { c->eip = 0x8afcc5u; recomp_jump(c, 0x8afcd1u); return; }  /* 008afcc5 JE 0x8afcd1 */
    c->eip = 0x8afcc5u; recomp_jump(c, 0x8afcc7u); return;
}
__attribute__((noinline)) void fn_008afcc7(X86 *RECOMP_CTX c) {
    {   /* 008afcc7 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 008afcca PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afccb CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8afcd1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afccbu; recomp_jump(c, 0x8afcd1u); return;
}
__attribute__((noinline)) void fn_008afcd1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[7]));  /* 008afcd1 MOV dword ptr [ESI + 0x80],EDI */
    c->r[0] = rd32(0xacf820u);  /* 008afcd7 MOV EAX,dword ptr [0xacf820] */
    wr32((c->r[6] + 0xb0u), (uint32_t)(c->r[0]));  /* 008afcdc MOV dword ptr [ESI + 0xb0],EAX */
    c->r[1] = rd32(0xacf824u);  /* 008afce2 MOV ECX,dword ptr [0xacf824] */
    wr32((c->r[6] + 0xb4u), (uint32_t)(c->r[1]));  /* 008afce8 MOV dword ptr [ESI + 0xb4],ECX */
    c->r[2] = rd32(0xacf828u);  /* 008afcee MOV EDX,dword ptr [0xacf828] */
    wr32((c->r[6] + 0xb8u), (uint32_t)(c->r[2]));  /* 008afcf4 MOV dword ptr [ESI + 0xb8],EDX */
    c->r[0] = rd32(0xacf82cu);  /* 008afcfa MOV EAX,dword ptr [0xacf82c] */
    wr32((c->r[6] + 0xbcu), (uint32_t)(c->r[0]));  /* 008afcff MOV dword ptr [ESI + 0xbc],EAX */
    {   /* 008afd05 CMP dword ptr [0xb4f240],0x2 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8afd0cu; recomp_jump(c, 0x8afd19u); return; }  /* 008afd0c JL 0x8afd19 */
    c->eip = 0x8afd0cu; recomp_jump(c, 0x8afd0eu); return;
}
__attribute__((noinline)) void fn_008afd0e(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0xacu), (uint16_t)(0xe4u));  /* 008afd0e MOV word ptr [ESI + 0xac],0xe4 */
    c->eip = 0x8afd17u; recomp_jump(c, 0x8afd22u); return;  /* 008afd17 JMP 0x8afd22 */
}
__attribute__((noinline)) void fn_008afd19(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0xacu), (uint16_t)(0x50u));  /* 008afd19 MOV word ptr [ESI + 0xac],0x50 */
    c->eip = 0x8afd19u; recomp_jump(c, 0x8afd22u); return;
}
__attribute__((noinline)) void fn_008afd22(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xacu)));  /* 008afd22 MOVZX ECX,word ptr [ESI + 0xac] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 008afd29 SHL ECX,0x4 */
    {   /* 008afd2c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afd2d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afd32u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8afd2du; recomp_jump(c, 0x8afd32u); return;
}
__attribute__((noinline)) void fn_008afd32(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008afd32 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 008afd36 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0xa8u), (uint32_t)(c->r[7]));  /* 008afd39 MOV dword ptr [ESI + 0xa8],EDI */
    wr32((c->r[6] + 0xa4u), (uint32_t)(c->r[0]));  /* 008afd3f MOV dword ptr [ESI + 0xa4],EAX */
    {   /* 008afd45 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 008afd46 MOV EAX,ESI */
    {   /* 008afd48 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 008afd49 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 008afd4a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008afd4b MOV dword ptr FS:[0x0],ECX */
    {   /* 008afd52 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008afd55 RET 0x4 */
}
__attribute__((noinline)) void fn_008afd60(X86 *RECOMP_CTX c) {
    {   /* 008afd60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008afd61 MOV ESI,ECX */
    {   /* 008afd63 CALL 0x8aeca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afd68u);
        recomp_call(c, 0x8aeca0u);
    }
    c->eip = 0x8afd63u; recomp_jump(c, 0x8afd68u); return;
}
__attribute__((noinline)) void fn_008afd68(X86 *RECOMP_CTX c) {
    {   /* 008afd68 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8afd6du; recomp_jump(c, 0x8afd78u); return; }  /* 008afd6d JE 0x8afd78 */
    c->eip = 0x8afd6du; recomp_jump(c, 0x8afd6fu); return;
}
__attribute__((noinline)) void fn_008afd6f(X86 *RECOMP_CTX c) {
    {   /* 008afd6f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afd70 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afd75u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x8afd70u; recomp_jump(c, 0x8afd75u); return;
}
__attribute__((noinline)) void fn_008afd75(X86 *RECOMP_CTX c) {
    {   /* 008afd75 ADD ESP,0x4 */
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
    c->eip = 0x8afd75u; recomp_jump(c, 0x8afd78u); return;
}
__attribute__((noinline)) void fn_008afd78(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 008afd78 MOV EAX,ESI */
    {   /* 008afd7a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008afd7b RET 0x4 */
}
__attribute__((noinline)) void fn_008afd80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f410u);  /* 008afd80 MOV EAX,dword ptr [0xb4f410] */
    {   /* 008afd85 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afd86 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008afd87 MOV ESI,ECX */
    {   /* 008afd89 CALL 0x6de550 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afd8eu);
        recomp_call(c, 0x6de550u);
    }
    c->eip = 0x8afd89u; recomp_jump(c, 0x8afd8eu); return;
}
__attribute__((noinline)) void fn_008afd8e(X86 *RECOMP_CTX c) {
    {   /* 008afd8e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8afd90u; recomp_jump(c, 0x8afd94u); return; }  /* 008afd90 JNE 0x8afd94 */
    c->eip = 0x8afd90u; recomp_jump(c, 0x8afd92u); return;
}
__attribute__((noinline)) void fn_008afd92(X86 *RECOMP_CTX c) {
    {   /* 008afd92 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008afd93 RET */
}
__attribute__((noinline)) void fn_008afd94(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008afd94 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 008afd96 MOV ECX,ESI */
    {   /* 008afd98 CALL dword ptr [EDX + 0x98] */
        uint32_t t_ = rd32((c->r[2] + 0x98u));
        c->r[4] -= 4; wr32(c->r[4], 0x8afd9eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afd98u; recomp_jump(c, 0x8afd9eu); return;
}
__attribute__((noinline)) void fn_008afd9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008afd9e MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 008afda0 MOV ECX,ESI */
    {   /* 008afda2 CALL dword ptr [EAX + 0xa0] */
        uint32_t t_ = rd32((c->r[0] + 0xa0u));
        c->r[4] -= 4; wr32(c->r[4], 0x8afda8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afda2u; recomp_jump(c, 0x8afda8u); return;
}
__attribute__((noinline)) void fn_008afda8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008afda8 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 008afdaa MOV ECX,ESI */
    {   /* 008afdac CALL dword ptr [EDX + 0x9c] */
        uint32_t t_ = rd32((c->r[2] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x8afdb2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afdacu; recomp_jump(c, 0x8afdb2u); return;
}
__attribute__((noinline)) void fn_008afdb2(X86 *RECOMP_CTX c) {
    {   /* 008afdb2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 008afdb4 LEA ECX,dword ptr [ESI + 0x40] */
    {   /* 008afdb7 CALL 0x6d1890 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afdbcu);
        recomp_call(c, 0x6d1890u);
    }
    c->eip = 0x8afdb7u; recomp_jump(c, 0x8afdbcu); return;
}
__attribute__((noinline)) void fn_008afdbc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 008afdbc MOV AL,0x1 */
    {   /* 008afdbe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008afdbf RET */
}
__attribute__((noinline)) void fn_008afdc0(X86 *RECOMP_CTX c) {
    {   /* 008afdc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afdc2 PUSH 0x991258 */
        uint32_t v_ = 0x991258u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008afdc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008afdcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008afdce MOV dword ptr FS:[0x0],ESP */
    {   /* 008afdd5 SUB ESP,0x2c */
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
    {   /* 008afdd8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afdd9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afdda PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 008afddb MOV EBX,ECX */
    c->r[0] = rd32(c->r[3]);  /* 008afddd MOV EAX,dword ptr [EBX] */
    {   /* 008afddf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008afde0 CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x8afde6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afde0u; recomp_jump(c, 0x8afde6u); return;
}
__attribute__((noinline)) void fn_008afde6(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x58u));  /* 008afde6 MOV EBP,dword ptr [ESP + 0x58] */
    c->r[6] = rd32((c->r[5] + 0x18u));  /* 008afdea MOV ESI,dword ptr [EBP + 0x18] */
    {   /* 008afded XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008afdef CMP ESI,EDI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 008afdf1 MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x8afdf5u; recomp_jump(c, 0x8b01cfu); return; }  /* 008afdf5 JE 0x8b01cf */
    c->eip = 0x8afdf5u; recomp_jump(c, 0x8afdfbu); return;
}
__attribute__((noinline)) void fn_008afdfb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008afdfb MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 008afdfd MOV ECX,ESI */
    {   /* 008afdff CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x8afe02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8afdffu; recomp_jump(c, 0x8afe02u); return;
}
__attribute__((noinline)) void fn_008afe02(X86 *RECOMP_CTX c) {
    {   /* 008afe02 SUB EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    {   /* 008afe05 NEG EAX */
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
    {   /* 008afe07 SBB EAX,EAX */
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
    {   /* 008afe09 INC EAX */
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
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[0]));  /* 008afe0a MOV dword ptr [ESP + 0x58],EAX */
    if (c->eflags_zf) { c->eip = 0x8afe0eu; recomp_jump(c, 0x8b01cfu); return; }  /* 008afe0e JE 0x8b01cf */
    c->eip = 0x8afe0eu; recomp_jump(c, 0x8afe14u); return;
}
__attribute__((noinline)) void fn_008afe14(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f16au)) & 0xffu);  /* 008afe14 MOV AL,byte ptr [0xb4f16a] */
    {   /* 008afe19 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8afe1bu; recomp_jump(c, 0x8afe66u); return; }  /* 008afe1b JE 0x8afe66 */
    c->eip = 0x8afe1bu; recomp_jump(c, 0x8afe1du); return;
}
__attribute__((noinline)) void fn_008afe1d(X86 *RECOMP_CTX c) {
    {   /* 008afe1d SUB ESP,0x10 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 008afe20 MOV dword ptr [ESP + 0x2c],0x3f800000 */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 008afe28 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[0] = c->r[4];  /* 008afe2c MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 008afe2e MOV dword ptr [EAX],ECX */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 008afe30 MOV dword ptr [ESP + 0x30],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 008afe38 MOV EDX,dword ptr [ESP + 0x30] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008afe3c MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 008afe3f MOV dword ptr [ESP + 0x34],0x3f800000 */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 008afe47 MOV ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3f800000u));  /* 008afe4b MOV dword ptr [ESP + 0x38],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 008afe53 MOV EDX,dword ptr [ESP + 0x38] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 008afe57 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 008afe5a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 008afe5b MOV dword ptr [EAX + 0xc],EDX */
    {   /* 008afe5e CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8afe63u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x8afe5eu; recomp_jump(c, 0x8afe63u); return;
}
__attribute__((noinline)) void fn_008afe63(X86 *RECOMP_CTX c) {
    {   /* 008afe63 ADD ESP,0x14 */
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
    c->eip = 0x8afe63u; recomp_jump(c, 0x8afe66u); return;
}
__attribute__((noinline)) void fn_008afe66(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 008afe66 MOV EAX,dword ptr [EBP + 0x8] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 008afe69 FLD float ptr [0xa60f94] */
    {   /* 008afe6f CMP EAX,EDI */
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
    c->r[1] = (c->r[3] + 0xe0u);  /* 008afe71 LEA ECX,dword ptr [EBX + 0xe0] */
    if (c->eflags_zf) { c->eip = 0x8afe77u; recomp_jump(c, 0x8afea6u); return; }  /* 008afe77 JE 0x8afea6 */
    c->eip = 0x8afe77u; recomp_jump(c, 0x8afe79u); return;
}
__attribute__((noinline)) void fn_008afe79(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad25c4u);  /* 008afe79 MOV EAX,dword ptr [0xad25c4] */
    wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));  /* 008afe7e FST float ptr [ESP + 0x20] */
    c->r[2] = c->r[0];  /* 008afe82 MOV EDX,EAX */
    wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));  /* 008afe84 FST float ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 008afe88 MOV dword ptr [ESP + 0x1c],EAX */
    wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));  /* 008afe8c FST float ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 008afe90 MOV EAX,dword ptr [ESP + 0x20] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008afe94 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 008afe96 MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008afe9a MOV dword ptr [ECX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 008afe9d MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008afea1 MOV dword ptr [ECX + 0x8],EDX */
    c->eip = 0x8afea4u; recomp_jump(c, 0x8afec4u); return;  /* 008afea4 JMP 0x8afec4 */
}
__attribute__((noinline)) void fn_008afea6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xacf820u);  /* 008afea6 MOV EDX,dword ptr [0xacf820] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 008afeac MOV dword ptr [ECX],EDX */
    c->r[0] = rd32(0xacf824u);  /* 008afeae MOV EAX,dword ptr [0xacf824] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 008afeb3 MOV dword ptr [ECX + 0x4],EAX */
    c->r[2] = rd32(0xacf828u);  /* 008afeb6 MOV EDX,dword ptr [0xacf828] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 008afebc MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = rd32(0xacf82cu);  /* 008afebf MOV EAX,dword ptr [0xacf82c] */
    c->eip = 0x8afebfu; recomp_jump(c, 0x8afec4u); return;
}
__attribute__((noinline)) void fn_008afec4(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 008afec4 MOV dword ptr [ECX + 0xc],EAX */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 008afec7 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 008afeca CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x8afeccu; recomp_jump(c, 0x8aff72u); return; }  /* 008afecc JE 0x8aff72 */
    c->eip = 0x8afeccu; recomp_jump(c, 0x8afed2u); return;
}
__attribute__((noinline)) void fn_008afed2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x180u));  /* 008afed2 MOV ECX,dword ptr [EAX + 0x180] */
    fpush(c, (double)rdf32((c->r[0] + 0x184u)));  /* 008afed8 FLD float ptr [EAX + 0x184] */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[1]));  /* 008afede MOV dword ptr [ESP + 0x58],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 008afee2 FLD float ptr [ESP + 0x58] */
    {   /* 008afee6 ADD EAX,0x108 */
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
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 008afeeb FSUBR ST1 */
    c->r[2] = rd32(c->r[0]);  /* 008afeed MOV EDX,dword ptr [EAX] */
    fxch(c, 1);  /* 008afeef FXCH ST0,ST1 */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 008afef1 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 008afef4 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 008afef8 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 008afefc MOV EDX,dword ptr [EAX + 0x8] */
    {   /* 008afeff FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 008aff03 MOV EAX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 008aff07 MOV dword ptr [ESP + 0x20],ECX */
    wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));  /* 008aff0b FST float ptr [ESP + 0x34] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008aff0f MOV ECX,dword ptr [ESP + 0x30] */
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 008aff13 FST float ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 008aff17 MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 008aff1b MOV EDX,dword ptr [ESP + 0x34] */
    wr32(0xb52430u, (uint32_t)(c->r[0]));  /* 008aff1f MOV dword ptr [0xb52430],EAX */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 008aff24 MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 008aff28 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(0xb52434u, (uint32_t)(c->r[1]));  /* 008aff2c MOV dword ptr [0xb52434],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 008aff32 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32(0xb52438u, (uint32_t)(c->r[2]));  /* 008aff36 MOV dword ptr [0xb52438],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 008aff3c MOV EDX,dword ptr [ESP + 0x20] */
    wr32(0xb5243cu, (uint32_t)(c->r[0]));  /* 008aff40 MOV dword ptr [0xb5243c],EAX */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 008aff45 MOV EAX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 008aff49 MOV dword ptr [ESP + 0x2c],ECX */
    wr32(0xb52440u, (uint32_t)(c->r[1]));  /* 008aff4d MOV dword ptr [0xb52440],ECX */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 008aff53 MOV ECX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 008aff57 MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 008aff5b MOV dword ptr [ESP + 0x34],EAX */
    wr32(0xb52444u, (uint32_t)(c->r[2]));  /* 008aff5f MOV dword ptr [0xb52444],EDX */
    wr32(0xb52448u, (uint32_t)(c->r[0]));  /* 008aff65 MOV dword ptr [0xb52448],EAX */
    wr32(0xb5244cu, (uint32_t)(c->r[1]));  /* 008aff6a MOV dword ptr [0xb5244c],ECX */
    c->eip = 0x8aff70u; recomp_jump(c, 0x8affd9u); return;  /* 008aff70 JMP 0x8affd9 */
}
__attribute__((noinline)) void fn_008aff72(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));  /* 008aff72 FST float ptr [ESP + 0x30] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008aff76 MOV EAX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x49742400u));  /* 008aff7a MOV dword ptr [ESP + 0x2c],0x49742400 */
    wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));  /* 008aff82 FST float ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 008aff86 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 008aff8a FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 008aff8e MOV ECX,dword ptr [ESP + 0x34] */
    wr32(0xb52430u, (uint32_t)(c->r[2]));  /* 008aff92 MOV dword ptr [0xb52430],EDX */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 008aff98 MOV EDX,dword ptr [ESP + 0x38] */
    wr32(0xb52434u, (uint32_t)(c->r[0]));  /* 008aff9c MOV dword ptr [0xb52434],EAX */
    c->r[0] = rd32(0xacf820u);  /* 008affa1 MOV EAX,dword ptr [0xacf820] */
    wr32(0xb52438u, (uint32_t)(c->r[1]));  /* 008affa6 MOV dword ptr [0xb52438],ECX */
    c->r[1] = rd32(0xacf824u);  /* 008affac MOV ECX,dword ptr [0xacf824] */
    wr32(0xb5243cu, (uint32_t)(c->r[2]));  /* 008affb2 MOV dword ptr [0xb5243c],EDX */
    c->r[2] = rd32(0xacf828u);  /* 008affb8 MOV EDX,dword ptr [0xacf828] */
    wr32(0xb52440u, (uint32_t)(c->r[0]));  /* 008affbe MOV dword ptr [0xb52440],EAX */
    c->r[0] = rd32(0xacf82cu);  /* 008affc3 MOV EAX,dword ptr [0xacf82c] */
    wr32(0xb52444u, (uint32_t)(c->r[1]));  /* 008affc8 MOV dword ptr [0xb52444],ECX */
    wr32(0xb52448u, (uint32_t)(c->r[2]));  /* 008affce MOV dword ptr [0xb52448],EDX */
    wr32(0xb5244cu, (uint32_t)(c->r[0]));  /* 008affd4 MOV dword ptr [0xb5244c],EAX */
    c->eip = 0x8affd4u; recomp_jump(c, 0x8affd9u); return;
}
__attribute__((noinline)) void fn_008affd9(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x284u));  /* 008affd9 MOV EBP,dword ptr [ESI + 0x284] */
    {   /* 008affdf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008affe0 MOV ECX,EBX */
    {   /* 008affe2 CALL 0x8af4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8affe7u);
        recomp_call(c, 0x8af4a0u);
    }
    c->eip = 0x8affe2u; recomp_jump(c, 0x8affe7u); return;
}
__attribute__((noinline)) void fn_008affe7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f240u);  /* 008affe7 MOV ECX,dword ptr [0xb4f240] */
    c->r[0] = 0x2u;  /* 008affed MOV EAX,0x2 */
    {   /* 008afff2 CMP ECX,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 008afff4 MOV dword ptr [ESP + 0x10],EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 008afff8 MOV dword ptr [ESP + 0x14],EDI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x8afffcu; recomp_jump(c, 0x8b000au); return; }  /* 008afffc JL 0x8b000a */
    c->eip = 0x8afffcu; recomp_jump(c, 0x8afffeu); return;
}
__attribute__((noinline)) void fn_008afffe(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008afffe MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x1u));  /* 008b0002 MOV dword ptr [ESP + 0x14],0x1 */
    c->eip = 0x8b0002u; recomp_jump(c, 0x8b000au); return;
}
bool unit_008af1cd(X86* c, uint32_t va) {
    switch (va) {
    case 0x8af1cd: fn_008af1cd(c); return true;
    case 0x8af272: fn_008af272(c); return true;
    case 0x8af280: fn_008af280(c); return true;
    case 0x8af284: fn_008af284(c); return true;
    case 0x8af28b: fn_008af28b(c); return true;
    case 0x8af293: fn_008af293(c); return true;
    case 0x8af29f: fn_008af29f(c); return true;
    case 0x8af2ae: fn_008af2ae(c); return true;
    case 0x8af2c1: fn_008af2c1(c); return true;
    case 0x8af2cb: fn_008af2cb(c); return true;
    case 0x8af2d8: fn_008af2d8(c); return true;
    case 0x8af2dc: fn_008af2dc(c); return true;
    case 0x8af2e0: fn_008af2e0(c); return true;
    case 0x8af2e9: fn_008af2e9(c); return true;
    case 0x8af2ea: fn_008af2ea(c); return true;
    case 0x8af2f2: fn_008af2f2(c); return true;
    case 0x8af315: fn_008af315(c); return true;
    case 0x8af3fc: fn_008af3fc(c); return true;
    case 0x8af44e: fn_008af44e(c); return true;
    case 0x8af48e: fn_008af48e(c); return true;
    case 0x8af4a0: fn_008af4a0(c); return true;
    case 0x8af4e3: fn_008af4e3(c); return true;
    case 0x8af4e9: fn_008af4e9(c); return true;
    case 0x8af4f4: fn_008af4f4(c); return true;
    case 0x8af4fa: fn_008af4fa(c); return true;
    case 0x8af504: fn_008af504(c); return true;
    case 0x8af50b: fn_008af50b(c); return true;
    case 0x8af520: fn_008af520(c); return true;
    case 0x8af652: fn_008af652(c); return true;
    case 0x8af669: fn_008af669(c); return true;
    case 0x8af670: fn_008af670(c); return true;
    case 0x8af681: fn_008af681(c); return true;
    case 0x8af698: fn_008af698(c); return true;
    case 0x8af6bc: fn_008af6bc(c); return true;
    case 0x8af6c8: fn_008af6c8(c); return true;
    case 0x8af6cc: fn_008af6cc(c); return true;
    case 0x8af6d6: fn_008af6d6(c); return true;
    case 0x8af6da: fn_008af6da(c); return true;
    case 0x8af6de: fn_008af6de(c); return true;
    case 0x8af6e6: fn_008af6e6(c); return true;
    case 0x8af6f0: fn_008af6f0(c); return true;
    case 0x8af6fa: fn_008af6fa(c); return true;
    case 0x8af71a: fn_008af71a(c); return true;
    case 0x8af72c: fn_008af72c(c); return true;
    case 0x8af740: fn_008af740(c); return true;
    case 0x8af76c: fn_008af76c(c); return true;
    case 0x8af77c: fn_008af77c(c); return true;
    case 0x8af780: fn_008af780(c); return true;
    case 0x8af78a: fn_008af78a(c); return true;
    case 0x8af78e: fn_008af78e(c); return true;
    case 0x8af792: fn_008af792(c); return true;
    case 0x8af79a: fn_008af79a(c); return true;
    case 0x8af7a5: fn_008af7a5(c); return true;
    case 0x8af7c0: fn_008af7c0(c); return true;
    case 0x8af7c2: fn_008af7c2(c); return true;
    case 0x8af7d3: fn_008af7d3(c); return true;
    case 0x8af7ea: fn_008af7ea(c); return true;
    case 0x8af80e: fn_008af80e(c); return true;
    case 0x8af81a: fn_008af81a(c); return true;
    case 0x8af81e: fn_008af81e(c); return true;
    case 0x8af828: fn_008af828(c); return true;
    case 0x8af82c: fn_008af82c(c); return true;
    case 0x8af830: fn_008af830(c); return true;
    case 0x8af838: fn_008af838(c); return true;
    case 0x8af842: fn_008af842(c); return true;
    case 0x8af84c: fn_008af84c(c); return true;
    case 0x8af86c: fn_008af86c(c); return true;
    case 0x8af87e: fn_008af87e(c); return true;
    case 0x8af892: fn_008af892(c); return true;
    case 0x8af8be: fn_008af8be(c); return true;
    case 0x8af8ca: fn_008af8ca(c); return true;
    case 0x8af8ce: fn_008af8ce(c); return true;
    case 0x8af8d8: fn_008af8d8(c); return true;
    case 0x8af8dc: fn_008af8dc(c); return true;
    case 0x8af8e0: fn_008af8e0(c); return true;
    case 0x8af8e8: fn_008af8e8(c); return true;
    case 0x8af8ee: fn_008af8ee(c); return true;
    case 0x8af8f2: fn_008af8f2(c); return true;
    case 0x8af8fc: fn_008af8fc(c); return true;
    case 0x8af908: fn_008af908(c); return true;
    case 0x8af910: fn_008af910(c); return true;
    case 0x8af936: fn_008af936(c); return true;
    case 0x8af94e: fn_008af94e(c); return true;
    case 0x8af962: fn_008af962(c); return true;
    case 0x8af972: fn_008af972(c); return true;
    case 0x8af976: fn_008af976(c); return true;
    case 0x8af980: fn_008af980(c); return true;
    case 0x8af984: fn_008af984(c); return true;
    case 0x8af988: fn_008af988(c); return true;
    case 0x8af990: fn_008af990(c); return true;
    case 0x8af997: fn_008af997(c); return true;
    case 0x8af9a1: fn_008af9a1(c); return true;
    case 0x8af9b1: fn_008af9b1(c); return true;
    case 0x8af9b5: fn_008af9b5(c); return true;
    case 0x8af9bf: fn_008af9bf(c); return true;
    case 0x8af9c3: fn_008af9c3(c); return true;
    case 0x8af9c7: fn_008af9c7(c); return true;
    case 0x8af9cf: fn_008af9cf(c); return true;
    case 0x8af9d6: fn_008af9d6(c); return true;
    case 0x8af9e0: fn_008af9e0(c); return true;
    case 0x8af9e9: fn_008af9e9(c); return true;
    case 0x8af9f3: fn_008af9f3(c); return true;
    case 0x8af9f8: fn_008af9f8(c); return true;
    case 0x8af9fb: fn_008af9fb(c); return true;
    case 0x8afa09: fn_008afa09(c); return true;
    case 0x8afa13: fn_008afa13(c); return true;
    case 0x8afa18: fn_008afa18(c); return true;
    case 0x8afa1b: fn_008afa1b(c); return true;
    case 0x8afa2c: fn_008afa2c(c); return true;
    case 0x8afa36: fn_008afa36(c); return true;
    case 0x8afa3b: fn_008afa3b(c); return true;
    case 0x8afa3e: fn_008afa3e(c); return true;
    case 0x8afa4c: fn_008afa4c(c); return true;
    case 0x8afa56: fn_008afa56(c); return true;
    case 0x8afa5b: fn_008afa5b(c); return true;
    case 0x8afa5e: fn_008afa5e(c); return true;
    case 0x8afa6c: fn_008afa6c(c); return true;
    case 0x8afa76: fn_008afa76(c); return true;
    case 0x8afa7b: fn_008afa7b(c); return true;
    case 0x8afa7e: fn_008afa7e(c); return true;
    case 0x8afa8c: fn_008afa8c(c); return true;
    case 0x8afa96: fn_008afa96(c); return true;
    case 0x8afa9b: fn_008afa9b(c); return true;
    case 0x8afa9e: fn_008afa9e(c); return true;
    case 0x8afaac: fn_008afaac(c); return true;
    case 0x8afabc: fn_008afabc(c); return true;
    case 0x8afacd: fn_008afacd(c); return true;
    case 0x8afad2: fn_008afad2(c); return true;
    case 0x8afaf0: fn_008afaf0(c); return true;
    case 0x8afafc: fn_008afafc(c); return true;
    case 0x8afb00: fn_008afb00(c); return true;
    case 0x8afb27: fn_008afb27(c); return true;
    case 0x8afb4a: fn_008afb4a(c); return true;
    case 0x8afb69: fn_008afb69(c); return true;
    case 0x8afb88: fn_008afb88(c); return true;
    case 0x8afc27: fn_008afc27(c); return true;
    case 0x8afc2d: fn_008afc2d(c); return true;
    case 0x8afc37: fn_008afc37(c); return true;
    case 0x8afc3b: fn_008afc3b(c); return true;
    case 0x8afc3f: fn_008afc3f(c); return true;
    case 0x8afc48: fn_008afc48(c); return true;
    case 0x8afc4a: fn_008afc4a(c); return true;
    case 0x8afc58: fn_008afc58(c); return true;
    case 0x8afc66: fn_008afc66(c); return true;
    case 0x8afc6c: fn_008afc6c(c); return true;
    case 0x8afc76: fn_008afc76(c); return true;
    case 0x8afc7a: fn_008afc7a(c); return true;
    case 0x8afc7e: fn_008afc7e(c); return true;
    case 0x8afc87: fn_008afc87(c); return true;
    case 0x8afc89: fn_008afc89(c); return true;
    case 0x8afc97: fn_008afc97(c); return true;
    case 0x8afca2: fn_008afca2(c); return true;
    case 0x8afca6: fn_008afca6(c); return true;
    case 0x8afcb0: fn_008afcb0(c); return true;
    case 0x8afcb4: fn_008afcb4(c); return true;
    case 0x8afcb8: fn_008afcb8(c); return true;
    case 0x8afcc0: fn_008afcc0(c); return true;
    case 0x8afcc7: fn_008afcc7(c); return true;
    case 0x8afcd1: fn_008afcd1(c); return true;
    case 0x8afd0e: fn_008afd0e(c); return true;
    case 0x8afd19: fn_008afd19(c); return true;
    case 0x8afd22: fn_008afd22(c); return true;
    case 0x8afd32: fn_008afd32(c); return true;
    case 0x8afd60: fn_008afd60(c); return true;
    case 0x8afd68: fn_008afd68(c); return true;
    case 0x8afd6f: fn_008afd6f(c); return true;
    case 0x8afd75: fn_008afd75(c); return true;
    case 0x8afd78: fn_008afd78(c); return true;
    case 0x8afd80: fn_008afd80(c); return true;
    case 0x8afd8e: fn_008afd8e(c); return true;
    case 0x8afd92: fn_008afd92(c); return true;
    case 0x8afd94: fn_008afd94(c); return true;
    case 0x8afd9e: fn_008afd9e(c); return true;
    case 0x8afda8: fn_008afda8(c); return true;
    case 0x8afdb2: fn_008afdb2(c); return true;
    case 0x8afdbc: fn_008afdbc(c); return true;
    case 0x8afdc0: fn_008afdc0(c); return true;
    case 0x8afde6: fn_008afde6(c); return true;
    case 0x8afdfb: fn_008afdfb(c); return true;
    case 0x8afe02: fn_008afe02(c); return true;
    case 0x8afe14: fn_008afe14(c); return true;
    case 0x8afe1d: fn_008afe1d(c); return true;
    case 0x8afe63: fn_008afe63(c); return true;
    case 0x8afe66: fn_008afe66(c); return true;
    case 0x8afe79: fn_008afe79(c); return true;
    case 0x8afea6: fn_008afea6(c); return true;
    case 0x8afec4: fn_008afec4(c); return true;
    case 0x8afed2: fn_008afed2(c); return true;
    case 0x8aff72: fn_008aff72(c); return true;
    case 0x8affd9: fn_008affd9(c); return true;
    case 0x8affe7: fn_008affe7(c); return true;
    case 0x8afffe: fn_008afffe(c); return true;
    default: return false;
    }
}
