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
__attribute__((noinline)) void fn_006b2f70(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 006b2f70 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[1];  /* 006b2f74 MOV EAX,ECX */
    {   /* 006b2f76 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(0xa35dd4u));  /* 006b2f77 MOV dword ptr [EAX],0xa35dd4 */
    c->r[6] = rd32(c->r[2]);  /* 006b2f7d MOV ESI,dword ptr [EDX] */
    c->r[1] = (c->r[0] + 0x4u);  /* 006b2f7f LEA ECX,dword ptr [EAX + 0x4] */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 006b2f82 MOV dword ptr [ECX],ESI */
    c->r[6] = rd32((c->r[2] + 0x4u));  /* 006b2f84 MOV ESI,dword ptr [EDX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[6]));  /* 006b2f87 MOV dword ptr [ECX + 0x4],ESI */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 006b2f8a MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006b2f8d MOV dword ptr [ECX + 0x8],EDX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006b2f90 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 006b2f94 MOV dword ptr [EAX + 0x10],ECX */
    {   /* 006b2f97 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006b2f98 RET 0x8 */
}
__attribute__((noinline)) void fn_006b4210(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb482d0u);  /* 006b4210 MOV EDX,dword ptr [0xb482d0] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006b4216 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = c->r[0];  /* 006b421a MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006b421c MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xb482d4u);  /* 006b421e MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 006b4224 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xb482d8u);  /* 006b4227 MOV EDX,dword ptr [0xb482d8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006b422d MOV dword ptr [ECX + 0x8],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006b4230 RET 0x4 */
}
__attribute__((noinline)) void fn_006b4840(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006b4840 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 006b4844 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[0] + 0x21cu));  /* 006b4848 MOV EAX,dword ptr [EAX + 0x21c] */
    {   /* 006b484e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 006b4850 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 006b4854 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006b4855 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006b4857 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006b4858 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 006b4859 MOV dword ptr [ESP + 0x18],0x1 */
    {   /* 006b4861 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6b4864u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6b4861u; recomp_jump(c, 0x6b4864u); return;
}
__attribute__((noinline)) void fn_006b4864(X86 *RECOMP_CTX c) {
    {   /* 006b4864 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006b4867 RET */
}
__attribute__((noinline)) void fn_006b4fa0(X86 *RECOMP_CTX c) {
    {   /* 006b4fa0 SUB ESP,0x10 */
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
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006b4fa3 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 006b4fa7 ADD EAX,0x108 */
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
    c->r[1] = rd32(c->r[0]);  /* 006b4fac MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006b4fae MOV EDX,dword ptr [EAX + 0x4] */
    wr32(c->r[4], (uint32_t)(c->r[1]));  /* 006b4fb1 MOV dword ptr [ESP],ECX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 006b4fb4 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 006b4fb7 MOV dword ptr [ESP + 0x4],EDX */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 006b4fbb MOV EDX,dword ptr [EAX + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 006b4fbe MOV EAX,dword ptr [ESP + 0x18] */
    fpush(c, (double)rdf32(c->r[0]));  /* 006b4fc2 FLD float ptr [EAX] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 006b4fc4 MOV dword ptr [ESP + 0x8],ECX */
    {   /* 006b4fc8 FSUB float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 006b4fcb MOV dword ptr [ESP + 0xc],EDX */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 006b4fcf FLD float ptr [EAX + 0x4] */
    {   /* 006b4fd2 FSUB float ptr [ESP + 0x4] */
        double v_ = (double)rdf32((c->r[4] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 006b4fd6 FLD float ptr [EAX + 0x8] */
    {   /* 006b4fd9 FSUB float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 006b4fdd FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 006b4fdf FMUL ST1 */
    fpush_st(c, 2);  /* 006b4fe1 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 006b4fe3 FMUL ST3 */
    {   /* 006b4fe5 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 006b4fe7 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 006b4fe9 FMUL ST4 */
    {   /* 006b4feb FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b4ff5 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));  /* 006b4ff7 FST float ptr [ESP + 0x14] */
    {   /* 006b4ffb FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b5001 FNSTSW AX */
    {   /* 006b5003 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6b5006u; recomp_jump(c, 0x6b5014u); return; }  /* 006b5006 JP 0x6b5014 */
    c->eip = 0x6b5006u; recomp_jump(c, 0x6b5008u); return;
}
__attribute__((noinline)) void fn_006b5008(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006b5008 FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006b500a MOV AL,0x1 */
    fdrop(c);  /* 006b500c FSTP ST0 */
    fdrop(c);  /* 006b500e FSTP ST0 */
    {   /* 006b5010 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006b5013 RET */
}
__attribute__((noinline)) void fn_006b5014(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 006b5014 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 006b5018 FMUL float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fxch(c, 1);  /* 006b501b FXCH ST0,ST1 */
    {   /* 006b501d FMUL float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006b5020 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006b5022 FXCH ST0,ST1 */
    {   /* 006b5024 FMUL float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006b5026 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 006b5028 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b502e FNSTSW AX */
    {   /* 006b5030 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6b5033u; recomp_jump(c, 0x6b503du); return; }  /* 006b5033 JNE 0x6b503d */
    c->eip = 0x6b5033u; recomp_jump(c, 0x6b5035u); return;
}
__attribute__((noinline)) void fn_006b5035(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006b5035 FSTP ST0 */
    {   /* 006b5037 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006b5039 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006b503c RET */
}
__attribute__((noinline)) void fn_006b503d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 006b503d FLD float ptr [ECX + 0x8] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 006b5040 FLD float ptr [ECX + 0x4] */
    fpush(c, (double)rdf32(c->r[1]));  /* 006b5043 FLD float ptr [ECX] */
    fpush_st(c, 3);  /* 006b5045 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 006b5047 FMUL ST4 */
    fpush_st(c, 2);  /* 006b5049 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 006b504b FMUL ST3 */
    fpush_st(c, 4);  /* 006b504d FLD ST4 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 5)));  /* 006b504f FMUL ST5 */
    {   /* 006b5051 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 2);  /* 006b5053 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 006b5055 FMUL ST3 */
    {   /* 006b5057 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 006b5059 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006b505d FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    fdrop(c);  /* 006b505f FSTP ST0 */
    fdrop(c);  /* 006b5061 FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b5063 FNSTSW AX */
    fdrop(c);  /* 006b5065 FSTP ST0 */
    {   /* 006b5067 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fdrop(c);  /* 006b506a FSTP ST0 */
    if (c->eflags_pf) { c->eip = 0x6b506cu; recomp_jump(c, 0x6b5077u); return; }  /* 006b506c JP 0x6b5077 */
    c->eip = 0x6b506cu; recomp_jump(c, 0x6b506eu); return;
}
__attribute__((noinline)) void fn_006b506e(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 006b506e MOV EAX,0x1 */
    {   /* 006b5073 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006b5076 RET */
}
__attribute__((noinline)) void fn_006b5077(X86 *RECOMP_CTX c) {
    {   /* 006b5077 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006b5079 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006b507c RET */
}
__attribute__((noinline)) void fn_006b5080(X86 *RECOMP_CTX c) {
    {   /* 006b5080 SUB ESP,0x30 */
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
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 006b5083 MOV EAX,dword ptr [ESP + 0x40] */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 006b5087 MOV ECX,dword ptr [ESP + 0x3c] */
    fpush(c, (double)rdf32(c->r[0]));  /* 006b508b FLD float ptr [EAX] */
    {   /* 006b508d FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006b508f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006b5090 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x40u));  /* 006b5091 MOV ESI,dword ptr [ESP + 0x40] */
    {   /* 006b5095 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006b5099 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 006b509a FLD float ptr [EAX + 0x4] */
    {   /* 006b509d FSUB float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006b50a0 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 006b50a4 FLD float ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 006b50a7 MOV EAX,dword ptr [ESP + 0x50] */
    {   /* 006b50ab FSUB float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006b50ae FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 006b50b2 FLD float ptr [EAX] */
    {   /* 006b50b4 FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006b50b6 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 006b50ba FLD float ptr [EAX + 0x4] */
    {   /* 006b50bd FSUB float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006b50c0 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 006b50c4 FLD float ptr [EAX + 0x8] */
    {   /* 006b50c7 FSUB float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006b50ca FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b50dc FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006b50de FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b50ef FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006b50f1 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b5102 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 006b5104 FST float ptr [ESP + 0x38] */
    {   /* 006b5108 FMUL float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b5114 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b511e FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));  /* 006b5120 FST float ptr [ESP + 0x4c] */
    {   /* 006b5124 FCOMP float ptr [0x9f8340] */
        fcom(c, ST(c, 0), (double)rdf32(0x9f8340u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b512a FNSTSW AX */
    {   /* 006b512c TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6b512fu; recomp_jump(c, 0x6b5253u); return; }  /* 006b512f JNE 0x6b5253 */
    c->eip = 0x6b512fu; recomp_jump(c, 0x6b5135u); return;
}
__attribute__((noinline)) void fn_006b5135(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x40u));  /* 006b5135 MOV EDI,dword ptr [ESP + 0x40] */
    fpush(c, (double)rdf32(c->r[7]));  /* 006b5139 FLD float ptr [EDI] */
    c->r[3] = rd32((c->r[4] + 0x60u));  /* 006b513b MOV EBX,dword ptr [ESP + 0x60] */
    {   /* 006b513f FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006b5141 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[7] + 0x4u)));  /* 006b5145 FLD float ptr [EDI + 0x4] */
    {   /* 006b5148 FSUB float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006b514b FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[7] + 0x8u)));  /* 006b514f FLD float ptr [EDI + 0x8] */
    {   /* 006b5152 FSUB float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));  /* 006b5155 FST float ptr [ESP + 0x2c] */
    {   /* 006b5159 FMUL float ptr [ESP + 0x38] */
        double v_ = (double)rdf32((c->r[4] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b5165 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b516f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 006b5171 FLD ST0 */
    {   /* 006b5173 FSTP float ptr [EBX] */
        wrf32(c->r[3], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 006b5175 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b517b FNSTSW AX */
    {   /* 006b517d TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6b5180u; recomp_jump(c, 0x6b53b5u); return; }  /* 006b5180 JNP 0x6b53b5 */
    c->eip = 0x6b5180u; recomp_jump(c, 0x6b5186u); return;
}
__attribute__((noinline)) void fn_006b5186(X86 *RECOMP_CTX c) {
    {   /* 006b5186 FCOMP float ptr [ESP + 0x4c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b518a FNSTSW AX */
    {   /* 006b518c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6b518fu; recomp_jump(c, 0x6b53b7u); return; }  /* 006b518f JE 0x6b53b7 */
    c->eip = 0x6b518fu; recomp_jump(c, 0x6b5195u); return;
}
__attribute__((noinline)) void fn_006b5195(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 006b5195 FLD float ptr [ESP + 0x28] */
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 006b5199 MOV EDX,dword ptr [ESP + 0x64] */
    {   /* 006b519d FMUL float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b51a9 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006b51ab FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b51bf FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006b51c1 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b51d5 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 006b51d7 FST float ptr [ESP + 0x38] */
    {   /* 006b51db FMUL float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b51e5 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b51ed FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 006b51ef FLD ST0 */
    {   /* 006b51f1 FSTP float ptr [EDX] */
        wrf32(c->r[2], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 006b51f3 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b51f9 FNSTSW AX */
    {   /* 006b51fb TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6b51feu; recomp_jump(c, 0x6b53b5u); return; }  /* 006b51fe JNP 0x6b53b5 */
    c->eip = 0x6b51feu; recomp_jump(c, 0x6b5204u); return;
}
__attribute__((noinline)) void fn_006b5204(X86 *RECOMP_CTX c) {
    {   /* 006b5204 FADD float ptr [EBX] */
        double v_ = (double)rdf32(c->r[3]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006b5206 FCOMP float ptr [ESP + 0x4c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b520a FNSTSW AX */
    {   /* 006b520c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6b520fu; recomp_jump(c, 0x6b53b7u); return; }  /* 006b520f JE 0x6b53b7 */
    c->eip = 0x6b520fu; recomp_jump(c, 0x6b5215u); return;
}
__attribute__((noinline)) void fn_006b5215(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 006b5215 FLD float ptr [ESP + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 006b5219 MOV ECX,dword ptr [ESP + 0x5c] */
    {   /* 006b521d FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b5229 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b5233 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 006b5235 FLD ST0 */
    {   /* 006b5237 FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006b5239 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b523f FNSTSW AX */
    {   /* 006b5241 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6b5244u; recomp_jump(c, 0x6b535au); return; }  /* 006b5244 JP 0x6b535a */
    c->eip = 0x6b5244u; recomp_jump(c, 0x6b524au); return;
}
__attribute__((noinline)) void fn_006b524a(X86 *RECOMP_CTX c) {
    {   /* 006b524a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006b524b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006b524c XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006b524e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006b524f ADD ESP,0x30 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006b5252 RET */
}
__attribute__((noinline)) void fn_006b5253(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x54u))) & 0xffu);  /* 006b5253 MOV AL,byte ptr [ESP + 0x54] */
    {   /* 006b5257 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6b5259u; recomp_jump(c, 0x6b53b7u); return; }  /* 006b5259 JNE 0x6b53b7 */
    c->eip = 0x6b5259u; recomp_jump(c, 0x6b525fu); return;
}
__attribute__((noinline)) void fn_006b525f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 006b525f FLD float ptr [ESP + 0x4c] */
    {   /* 006b5263 FCOMP float ptr [0xa35fc8] */
        fcom(c, ST(c, 0), (double)rdf32(0xa35fc8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b5269 FNSTSW AX */
    {   /* 006b526b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6b526eu; recomp_jump(c, 0x6b53b7u); return; }  /* 006b526e JP 0x6b53b7 */
    c->eip = 0x6b526eu; recomp_jump(c, 0x6b5274u); return;
}
__attribute__((noinline)) void fn_006b5274(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x40u));  /* 006b5274 MOV EDI,dword ptr [ESP + 0x40] */
    fpush(c, (double)rdf32(c->r[7]));  /* 006b5278 FLD float ptr [EDI] */
    c->r[3] = rd32((c->r[4] + 0x60u));  /* 006b527a MOV EBX,dword ptr [ESP + 0x60] */
    {   /* 006b527e FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006b5280 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[7] + 0x4u)));  /* 006b5284 FLD float ptr [EDI + 0x4] */
    {   /* 006b5287 FSUB float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006b528a FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[7] + 0x8u)));  /* 006b528e FLD float ptr [EDI + 0x8] */
    {   /* 006b5291 FSUB float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));  /* 006b5294 FST float ptr [ESP + 0x2c] */
    {   /* 006b5298 FMUL float ptr [ESP + 0x38] */
        double v_ = (double)rdf32((c->r[4] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b52a4 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b52ae FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 006b52b0 FLD ST0 */
    {   /* 006b52b2 FSTP float ptr [EBX] */
        wrf32(c->r[3], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 006b52b4 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b52ba FNSTSW AX */
    {   /* 006b52bc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6b52bfu; recomp_jump(c, 0x6b53b5u); return; }  /* 006b52bf JE 0x6b53b5 */
    c->eip = 0x6b52bfu; recomp_jump(c, 0x6b52c5u); return;
}
__attribute__((noinline)) void fn_006b52c5(X86 *RECOMP_CTX c) {
    {   /* 006b52c5 FCOMP float ptr [ESP + 0x4c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b52c9 FNSTSW AX */
    {   /* 006b52cb TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6b52ceu; recomp_jump(c, 0x6b53b7u); return; }  /* 006b52ce JNP 0x6b53b7 */
    c->eip = 0x6b52ceu; recomp_jump(c, 0x6b52d4u); return;
}
__attribute__((noinline)) void fn_006b52d4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 006b52d4 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 006b52d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 006b52d9 LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 006b52dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 006b52de LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 006b52e2 CALL 0x491a50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6b52e7u);
        recomp_call(c, 0x491a50u);
    }
    c->eip = 0x6b52e2u; recomp_jump(c, 0x6b52e7u); return;
}
__attribute__((noinline)) void fn_006b52e7(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 006b52ee MOV EDX,dword ptr [ESP + 0x64] */
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b52f9 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[6]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b5301 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 006b5303 FLD ST0 */
    {   /* 006b5305 FSTP float ptr [EDX] */
        wrf32(c->r[2], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 006b5307 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b530d FNSTSW AX */
    {   /* 006b530f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6b5312u; recomp_jump(c, 0x6b53b5u); return; }  /* 006b5312 JE 0x6b53b5 */
    c->eip = 0x6b5312u; recomp_jump(c, 0x6b5318u); return;
}
__attribute__((noinline)) void fn_006b5318(X86 *RECOMP_CTX c) {
    {   /* 006b5318 FADD float ptr [EBX] */
        double v_ = (double)rdf32(c->r[3]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006b531a FCOMP float ptr [ESP + 0x4c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b531e FNSTSW AX */
    {   /* 006b5320 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6b5323u; recomp_jump(c, 0x6b53b7u); return; }  /* 006b5323 JNP 0x6b53b7 */
    c->eip = 0x6b5323u; recomp_jump(c, 0x6b5329u); return;
}
__attribute__((noinline)) void fn_006b5329(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 006b5329 FLD float ptr [ESP + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 006b532d MOV ECX,dword ptr [ESP + 0x5c] */
    {   /* 006b5331 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b533d FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006b5347 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 006b5349 FLD ST0 */
    {   /* 006b534b FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006b534d FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006b5353 FNSTSW AX */
    {   /* 006b5355 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6b5358u; recomp_jump(c, 0x6b53b7u); return; }  /* 006b5358 JE 0x6b53b7 */
    c->eip = 0x6b5358u; recomp_jump(c, 0x6b535au); return;
}
__attribute__((noinline)) void fn_006b535a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006b535a FLD float ptr [0x9eb4e0] */
    {   /* 006b5360 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006b5361 FDIV float ptr [ESP + 0x50] */
        double v_ = (double)rdf32((c->r[4] + 0x50u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    c->r[0] = (c->r[4] + 0x34u);  /* 006b5365 LEA EAX,dword ptr [ESP + 0x34] */
    fpush_st(c, 0);  /* 006b5369 FLD ST0 */
    {   /* 006b536b FMUL float ptr [EBX] */
        double v_ = (double)rdf32(c->r[3]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006b536d FSTP float ptr [EBX] */
        wrf32(c->r[3], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 006b536f FLD ST0 */
    {   /* 006b5371 FMUL float ptr [EDX] */
        double v_ = (double)rdf32(c->r[2]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006b5373 FSTP float ptr [EDX] */
        wrf32(c->r[2], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006b5375 FMUL float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wrf32((c->r[4] + 0x50u), fto_float(c, ST(c, 0)));  /* 006b5377 FST float ptr [ESP + 0x50] */
    c->r[2] = rd32((c->r[4] + 0x50u));  /* 006b537b MOV EDX,dword ptr [ESP + 0x50] */
    {   /* 006b537f FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006b5381 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006b5382 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006b5383 CALL 0x476350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6b5388u);
        recomp_call(c, 0x476350u);
    }
    c->eip = 0x6b5383u; recomp_jump(c, 0x6b5388u); return;
}
__attribute__((noinline)) void fn_006b5388(X86 *RECOMP_CTX c) {
    {   /* 006b5388 ADD ESP,0xc */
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
    {   /* 006b538b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 006b538c LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 006b5390 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006b5391 MOV ECX,EDI */
    {   /* 006b5393 CALL 0x476320 */
        c->r[4] -= 4; wr32(c->r[4], 0x6b5398u);
        recomp_call(c, 0x476320u);
    }
    c->eip = 0x6b5393u; recomp_jump(c, 0x6b5398u); return;
}
__attribute__((noinline)) void fn_006b5398(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006b5398 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[4] + 0x58u));  /* 006b539a MOV EDX,dword ptr [ESP + 0x58] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 006b539e MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006b53a0 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006b53a3 MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006b53a6 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 006b53a9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006b53aa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 006b53ab MOV dword ptr [EDX + 0x8],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006b53ae MOV AL,0x1 */
    {   /* 006b53b0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006b53b1 ADD ESP,0x30 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006b53b4 RET */
}
__attribute__((noinline)) void fn_006b53b5(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006b53b5 FSTP ST0 */
    c->eip = 0x6b53b5u; recomp_jump(c, 0x6b53b7u); return;
}
__attribute__((noinline)) void fn_006b53b7(X86 *RECOMP_CTX c) {
    {   /* 006b53b7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006b53b8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006b53b9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006b53bb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006b53bc ADD ESP,0x30 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006b53bf RET */
}
__attribute__((noinline)) void fn_006bbad0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006bbad0 MOV EDX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32(c->r[2]));  /* 006bbad4 FLD float ptr [EDX] */
    fpush(c, (double)rdf32(c->r[1]));  /* 006bbad6 FLD float ptr [ECX] */
    {   /* 006bbad8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006bbada FNSTSW AX */
    {   /* 006bbadc TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6bbadfu; recomp_jump(c, 0x6bbb16u); return; }  /* 006bbadf JP 0x6bbb16 */
    c->eip = 0x6bbadfu; recomp_jump(c, 0x6bbae1u); return;
}
__attribute__((noinline)) void fn_006bbae1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 006bbae1 FLD float ptr [EDX + 0x4] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 006bbae4 FLD float ptr [ECX + 0x4] */
    {   /* 006bbae7 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006bbae9 FNSTSW AX */
    {   /* 006bbaeb TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6bbaeeu; recomp_jump(c, 0x6bbb16u); return; }  /* 006bbaee JP 0x6bbb16 */
    c->eip = 0x6bbaeeu; recomp_jump(c, 0x6bbaf0u); return;
}
__attribute__((noinline)) void fn_006bbaf0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x8u)));  /* 006bbaf0 FLD float ptr [EDX + 0x8] */
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 006bbaf3 FLD float ptr [ECX + 0x8] */
    {   /* 006bbaf6 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006bbaf8 FNSTSW AX */
    {   /* 006bbafa TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6bbafdu; recomp_jump(c, 0x6bbb16u); return; }  /* 006bbafd JP 0x6bbb16 */
    c->eip = 0x6bbafdu; recomp_jump(c, 0x6bbaffu); return;
}
__attribute__((noinline)) void fn_006bbaff(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0xcu)));  /* 006bbaff FLD float ptr [EDX + 0xc] */
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 006bbb02 FLD float ptr [ECX + 0xc] */
    {   /* 006bbb05 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006bbb07 FNSTSW AX */
    {   /* 006bbb09 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6bbb0cu; recomp_jump(c, 0x6bbb16u); return; }  /* 006bbb0c JP 0x6bbb16 */
    c->eip = 0x6bbb0cu; recomp_jump(c, 0x6bbb0eu); return;
}
__attribute__((noinline)) void fn_006bbb0e(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 006bbb0e MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006bbb13 RET 0x4 */
}
__attribute__((noinline)) void fn_006bbb16(X86 *RECOMP_CTX c) {
    {   /* 006bbb16 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006bbb18 RET 0x4 */
}
bool unit_006b2f70(X86* c, uint32_t va) {
    switch (va) {
    case 0x6b2f70: fn_006b2f70(c); return true;
    case 0x6b4210: fn_006b4210(c); return true;
    case 0x6b4840: fn_006b4840(c); return true;
    case 0x6b4864: fn_006b4864(c); return true;
    case 0x6b4fa0: fn_006b4fa0(c); return true;
    case 0x6b5008: fn_006b5008(c); return true;
    case 0x6b5014: fn_006b5014(c); return true;
    case 0x6b5035: fn_006b5035(c); return true;
    case 0x6b503d: fn_006b503d(c); return true;
    case 0x6b506e: fn_006b506e(c); return true;
    case 0x6b5077: fn_006b5077(c); return true;
    case 0x6b5080: fn_006b5080(c); return true;
    case 0x6b5135: fn_006b5135(c); return true;
    case 0x6b5186: fn_006b5186(c); return true;
    case 0x6b5195: fn_006b5195(c); return true;
    case 0x6b5204: fn_006b5204(c); return true;
    case 0x6b5215: fn_006b5215(c); return true;
    case 0x6b524a: fn_006b524a(c); return true;
    case 0x6b5253: fn_006b5253(c); return true;
    case 0x6b525f: fn_006b525f(c); return true;
    case 0x6b5274: fn_006b5274(c); return true;
    case 0x6b52c5: fn_006b52c5(c); return true;
    case 0x6b52d4: fn_006b52d4(c); return true;
    case 0x6b52e7: fn_006b52e7(c); return true;
    case 0x6b5318: fn_006b5318(c); return true;
    case 0x6b5329: fn_006b5329(c); return true;
    case 0x6b535a: fn_006b535a(c); return true;
    case 0x6b5388: fn_006b5388(c); return true;
    case 0x6b5398: fn_006b5398(c); return true;
    case 0x6b53b5: fn_006b53b5(c); return true;
    case 0x6b53b7: fn_006b53b7(c); return true;
    case 0x6bbad0: fn_006bbad0(c); return true;
    case 0x6bbae1: fn_006bbae1(c); return true;
    case 0x6bbaf0: fn_006bbaf0(c); return true;
    case 0x6bbaff: fn_006bbaff(c); return true;
    case 0x6bbb0e: fn_006bbb0e(c); return true;
    case 0x6bbb16: fn_006bbb16(c); return true;
    default: return false;
    }
}
