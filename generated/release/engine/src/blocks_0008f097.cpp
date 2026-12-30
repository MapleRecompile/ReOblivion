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
__attribute__((noinline)) void fn_0048f097(X86 *RECOMP_CTX c) {
    {   /* 0048f097 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x48f097u; recomp_jump(c, 0x48f098u); return;
}
__attribute__((noinline)) void fn_0048f098(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8cu));  /* 0048f098 MOV ECX,dword ptr [ESP + 0x8c] */
    {   /* 0048f09f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048f0a0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0048f0a1 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x80u));  /* 0048f0a8 MOV ECX,dword ptr [ESP + 0x80] */
    {   /* 0048f0af POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0048f0b0 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x48f0b5u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x48f0b0u; recomp_jump(c, 0x48f0b5u); return;
}
__attribute__((noinline)) void fn_0048f0b5(X86 *RECOMP_CTX c) {
    {   /* 0048f0b5 ADD ESP,0x8c */
        uint32_t a_ = c->r[4], b_ = 0x8cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0048f0bb RET 0x8 */
}
__attribute__((noinline)) void fn_0048f0c0(X86 *RECOMP_CTX c) {
    {   /* 0048f0c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f0c2 PUSH 0x97831e */
        uint32_t v_ = 0x97831eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0048f0c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0048f0cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0048f0ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0048f0d5 SUB ESP,0x2cc */
        uint32_t a_ = c->r[4], b_ = 0x2ccu;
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
    c->r[0] = rd32(0xad3404u);  /* 0048f0db MOV EAX,dword ptr [0xad3404] */
    {   /* 0048f0e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f0e1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x2e8u));  /* 0048f0e2 MOV EBP,dword ptr [ESP + 0x2e8] */
    c->r[2] = rd32(c->r[5]);  /* 0048f0e9 MOV EDX,dword ptr [EBP] */
    {   /* 0048f0ec PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0048f0ed MOV ESI,dword ptr [EBP + 0x8] */
    wr32((c->r[4] + 0x2d4u), (uint32_t)(c->r[0]));  /* 0048f0f0 MOV dword ptr [ESP + 0x2d4],EAX */
    c->r[0] = rd32((c->r[4] + 0x2e8u));  /* 0048f0f7 MOV EAX,dword ptr [ESP + 0x2e8] */
    {   /* 0048f0fe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0048f0ff MOV EDI,ECX */
    c->r[1] = c->r[5];  /* 0048f101 MOV ECX,EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0048f103 MOV dword ptr [ESP + 0x10],EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffff0002u));  /* 0048f107 MOV dword ptr [ESP + 0x1c],0xffff0002 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x27u));  /* 0048f10f MOV dword ptr [ESP + 0x20],0x27 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0048f117 MOV dword ptr [ESP + 0x18],EAX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[5]));  /* 0048f11b MOV dword ptr [ESP + 0x44],EBP */
    {   /* 0048f11f CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f122u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f11fu; recomp_jump(c, 0x48f122u); return;
}
__attribute__((noinline)) void fn_0048f122(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0x144u)));  /* 0048f122 FLD float ptr [EBP + 0x144] */
    c->r[0] = rd32(c->r[0]);  /* 0048f128 MOV EAX,dword ptr [EAX] */
    {   /* 0048f12a SUB ESP,0x18 */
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
    {   /* 0048f12d FSTP double ptr [ESP + 0x10] */
        wrf64((c->r[4] + 0x10u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[5] + 0x140u)));  /* 0048f131 FLD float ptr [EBP + 0x140] */
    {   /* 0048f137 FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[5] + 0x13cu)));  /* 0048f13b FLD float ptr [EBP + 0x13c] */
    {   /* 0048f141 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0048f144 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f145 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xf0u);  /* 0048f146 LEA EAX,dword ptr [ESP + 0xf0] */
    {   /* 0048f14d PUSH 0x9f9a24 */
        uint32_t v_ = 0x9f9a24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f152 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f153 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f158u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x48f153u; recomp_jump(c, 0x48f158u); return;
}
__attribute__((noinline)) void fn_0048f158(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0048f158 FLD float ptr [0x9eb4e0] */
    fpush(c, (double)rdf32((c->r[5] + 0x148u)));  /* 0048f15e FLD float ptr [EBP + 0x148] */
    {   /* 0048f164 ADD ESP,0x28 */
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
    {   /* 0048f167 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0048f169 FNSTSW AX */
    {   /* 0048f16b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x48f16eu; recomp_jump(c, 0x48f1cdu); return; }  /* 0048f16e JNP 0x48f1cd */
    c->eip = 0x48f16eu; recomp_jump(c, 0x48f170u); return;
}
__attribute__((noinline)) void fn_0048f170(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0x148u)));  /* 0048f170 FLD float ptr [EBP + 0x148] */
    {   /* 0048f176 SUB ESP,0x8 */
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
    {   /* 0048f179 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x1dcu);  /* 0048f17c LEA ECX,dword ptr [ESP + 0x1dc] */
    {   /* 0048f183 PUSH 0x9f9a18 */
        uint32_t v_ = 0x9f9a18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f188 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f189 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f18eu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x48f189u; recomp_jump(c, 0x48f18eu); return;
}
__attribute__((noinline)) void fn_0048f18e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1e4u);  /* 0048f18e LEA EAX,dword ptr [ESP + 0x1e4] */
    {   /* 0048f195 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[0];  /* 0048f198 MOV EDX,EAX */
    c->r[3] = c->r[3];  /* 0048f19a LEA EBX,dword ptr [EBX] */
    c->eip = 0x48f19au; recomp_jump(c, 0x48f1a0u); return;
}
__attribute__((noinline)) void fn_0048f1a0(X86 *RECOMP_CTX c) {
L_0048f1a0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0048f1a0 MOV CL,byte ptr [EAX] */
    {   /* 0048f1a2 INC EAX */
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
    {   /* 0048f1a3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0048f1a0u); }  /* 0048f1a5 JNE 0x48f1a0 */
    c->eip = 0x48f1a5u; recomp_jump(c, 0x48f1a7u); return;
}
__attribute__((noinline)) void fn_0048f1a7(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0xd0u);  /* 0048f1a7 LEA EDI,dword ptr [ESP + 0xd0] */
    {   /* 0048f1ae SUB EAX,EDX */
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
    {   /* 0048f1b0 DEC EDI */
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
    c->eip = 0x48f1b0u; recomp_jump(c, 0x48f1b1u); return;
}
__attribute__((noinline)) void fn_0048f1b1(X86 *RECOMP_CTX c) {
L_0048f1b1: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 0048f1b1 MOV CL,byte ptr [EDI + 0x1] */
    {   /* 0048f1b4 INC EDI */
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
    {   /* 0048f1b5 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0048f1b1u); }  /* 0048f1b7 JNE 0x48f1b1 */
    c->eip = 0x48f1b7u; recomp_jump(c, 0x48f1b9u); return;
}
__attribute__((noinline)) void fn_0048f1b9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0048f1b9 MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0048f1bb SHR ECX,0x2 */
    c->r[6] = c->r[2];  /* 0048f1be MOV ESI,EDX */
    rep_movsd(c);  /* 0048f1c0 MOVSD.REP */
    c->r[1] = c->r[0];  /* 0048f1c2 MOV ECX,EAX */
    {   /* 0048f1c4 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0048f1c7 MOVSB.REP */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0048f1c9 MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x48f1c9u; recomp_jump(c, 0x48f1cdu); return;
}
__attribute__((noinline)) void fn_0048f1cd(X86 *RECOMP_CTX c) {
    {   /* 0048f1cd TEST byte ptr [EBP + 0x100],0x1 */
        uint32_t r_ = (rd8((c->r[5] + 0x100u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f1d4u; recomp_jump(c, 0x48f1fcu); return; }  /* 0048f1d4 JE 0x48f1fc */
    c->eip = 0x48f1d4u; recomp_jump(c, 0x48f1d6u); return;
}
__attribute__((noinline)) void fn_0048f1d6(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0xd0u);  /* 0048f1d6 LEA EDI,dword ptr [ESP + 0xd0] */
    {   /* 0048f1dd DEC EDI */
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
    c->r[7] = c->r[7];  /* 0048f1de MOV EDI,EDI */
    c->eip = 0x48f1deu; recomp_jump(c, 0x48f1e0u); return;
}
__attribute__((noinline)) void fn_0048f1e0(X86 *RECOMP_CTX c) {
L_0048f1e0: ;
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x1u))) & 0xffu);  /* 0048f1e0 MOV AL,byte ptr [EDI + 0x1] */
    {   /* 0048f1e3 INC EDI */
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
    {   /* 0048f1e4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0048f1e0u); }  /* 0048f1e6 JNE 0x48f1e0 */
    c->eip = 0x48f1e6u; recomp_jump(c, 0x48f1e8u); return;
}
__attribute__((noinline)) void fn_0048f1e8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0x9f9a10u);  /* 0048f1e8 MOV EDX,dword ptr [0x9f9a10] */
    c->r[0] = rd32(0x9f9a14u);  /* 0048f1ee MOV EAX,dword ptr [0x9f9a14] */
    wr32(c->r[7], (uint32_t)(c->r[2]));  /* 0048f1f3 MOV dword ptr [EDI],EDX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0048f1f5 MOV dword ptr [EDI + 0x4],EAX */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0048f1f8 MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x48f1f8u; recomp_jump(c, 0x48f1fcu); return;
}
__attribute__((noinline)) void fn_0048f1fc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0048f1fc MOV EDX,dword ptr [EBP] */
    c->r[1] = (c->r[4] + 0xd0u);  /* 0048f1ff LEA ECX,dword ptr [ESP + 0xd0] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 0048f206 MOV dword ptr [ESP + 0x30],ECX */
    c->r[1] = c->r[5];  /* 0048f20a MOV ECX,EBP */
    {   /* 0048f20c CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f20fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f20cu; recomp_jump(c, 0x48f20fu); return;
}
__attribute__((noinline)) void fn_0048f20f(X86 *RECOMP_CTX c) {
    {   /* 0048f20f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f211u; recomp_jump(c, 0x48f21au); return; }  /* 0048f211 JE 0x48f21a */
    c->eip = 0x48f211u; recomp_jump(c, 0x48f213u); return;
}
__attribute__((noinline)) void fn_0048f213(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3u;  /* 0048f213 MOV EAX,0x3 */
    c->eip = 0x48f218u; recomp_jump(c, 0x48f267u); return;  /* 0048f218 JMP 0x48f267 */
}
__attribute__((noinline)) void fn_0048f21a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0048f21a MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0048f21d MOV ECX,EBP */
    {   /* 0048f21f CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f222u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f21fu; recomp_jump(c, 0x48f222u); return;
}
__attribute__((noinline)) void fn_0048f222(X86 *RECOMP_CTX c) {
    {   /* 0048f222 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f224u; recomp_jump(c, 0x48f242u); return; }  /* 0048f224 JE 0x48f242 */
    c->eip = 0x48f224u; recomp_jump(c, 0x48f226u); return;
}
__attribute__((noinline)) void fn_0048f226(X86 *RECOMP_CTX c) {
    c->eip = 0x48f226u; recomp_jump(c, 0x48f230u); return;  /* 0048f226 JMP 0x48f230 */
}
__attribute__((noinline)) void fn_0048f230(X86 *RECOMP_CTX c) {
    {   /* 0048f230 CMP EAX,0xb48538 */
        uint32_t a_ = c->r[0], b_ = 0xb48538u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f235u; recomp_jump(c, 0x48f313u); return; }  /* 0048f235 JE 0x48f313 */
    c->eip = 0x48f235u; recomp_jump(c, 0x48f23bu); return;
}
__attribute__((noinline)) void fn_0048f23b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0048f23b MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0048f23e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48f240u; recomp_jump(c, 0x48f230u); return; }  /* 0048f240 JNE 0x48f230 */
    c->eip = 0x48f240u; recomp_jump(c, 0x48f242u); return;
}
__attribute__((noinline)) void fn_0048f242(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0048f242 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0048f245 MOV ECX,EBP */
    {   /* 0048f247 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f24au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f247u; recomp_jump(c, 0x48f24au); return;
}
__attribute__((noinline)) void fn_0048f24a(X86 *RECOMP_CTX c) {
    {   /* 0048f24a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f24cu; recomp_jump(c, 0x48f262u); return; }  /* 0048f24c JE 0x48f262 */
    c->eip = 0x48f24cu; recomp_jump(c, 0x48f24eu); return;
}
__attribute__((noinline)) void fn_0048f24e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0048f24e MOV EDI,EDI */
    c->eip = 0x48f24eu; recomp_jump(c, 0x48f250u); return;
}
__attribute__((noinline)) void fn_0048f250(X86 *RECOMP_CTX c) {
    {   /* 0048f250 CMP EAX,0xb49304 */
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
    if (c->eflags_zf) { c->eip = 0x48f255u; recomp_jump(c, 0x48f31du); return; }  /* 0048f255 JE 0x48f31d */
    c->eip = 0x48f255u; recomp_jump(c, 0x48f25bu); return;
}
__attribute__((noinline)) void fn_0048f25b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0048f25b MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0048f25e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48f260u; recomp_jump(c, 0x48f250u); return; }  /* 0048f260 JNE 0x48f250 */
    c->eip = 0x48f260u; recomp_jump(c, 0x48f262u); return;
}
__attribute__((noinline)) void fn_0048f262(X86 *RECOMP_CTX c) {
    c->r[0] = 0x4u;  /* 0048f262 MOV EAX,0x4 */
    c->eip = 0x48f262u; recomp_jump(c, 0x48f267u); return;
}
__attribute__((noinline)) void fn_0048f267(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0048f267 MOV ECX,dword ptr [EDI + 0xc] */
    c->r[3] = rd32(0x9eb244u);  /* 0048f26a MOV EBX,dword ptr [0x9eb244] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0048f270 MOV dword ptr [ESP + 0x38],EAX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0048f274 MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = (c->r[4] + 0x18u);  /* 0048f278 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0048f27c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f27d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f27f PUSH 0x1100 */
        uint32_t v_ = 0x1100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f284 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f285 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x48f287u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f285u; recomp_jump(c, 0x48f287u); return;
}
__attribute__((noinline)) void fn_0048f287(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 0048f287 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0048f28b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f28c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0048f28e MOV dword ptr [ESP + 0x20],EAX */
    wr32((c->r[4] + 0x2f4u), (uint32_t)(c->r[0]));  /* 0048f292 MOV dword ptr [ESP + 0x2f4],EAX */
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0048f299 MOV EAX,dword ptr [EDI + 0xc] */
    c->r[1] = 0x5u;  /* 0048f29c MOV ECX,0x5 */
    {   /* 0048f2a1 PUSH 0x1100 */
        uint32_t v_ = 0x1100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f2a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0x0u));  /* 0048f2a7 MOV dword ptr [ESP + 0x54],0x0 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x9f9a04u));  /* 0048f2af MOV dword ptr [ESP + 0x40],0x9f9a04 */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 0048f2b7 MOV dword ptr [ESP + 0x48],ECX */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[1]));  /* 0048f2bb MOV dword ptr [ESP + 0x4c],ECX */
    {   /* 0048f2bf CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x48f2c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f2bfu; recomp_jump(c, 0x48f2c1u); return;
}
__attribute__((noinline)) void fn_0048f2c1(X86 *RECOMP_CTX c) {
    {   /* 0048f2c1 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0048f2c3 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0048f2c7 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f2ccu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x48f2c7u; recomp_jump(c, 0x48f2ccu); return;
}
__attribute__((noinline)) void fn_0048f2cc(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0048f2cc MOV ESI,EAX */
    {   /* 0048f2ce ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0048f2d1 MOV dword ptr [ESP + 0x14],ESI */
    {   /* 0048f2d5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2e4u), (uint32_t)(0x0u));  /* 0048f2d7 MOV dword ptr [ESP + 0x2e4],0x0 */
    if (c->eflags_zf) { c->eip = 0x48f2e2u; recomp_jump(c, 0x48f327u); return; }  /* 0048f2e2 JE 0x48f327 */
    c->eip = 0x48f2e2u; recomp_jump(c, 0x48f2e4u); return;
}
__attribute__((noinline)) void fn_0048f2e4(X86 *RECOMP_CTX c) {
    c->r[0] = 0x80u;  /* 0048f2e4 MOV EAX,0x80 */
    wr16((c->r[6] + 0x8u), (uint16_t)((uint16_t)c->r[0]));  /* 0048f2e9 MOV word ptr [ESI + 0x8],AX */
    wr16((c->r[6] + 0xeu), (uint16_t)((uint16_t)c->r[0]));  /* 0048f2ed MOV word ptr [ESI + 0xe],AX */
    {   /* 0048f2f1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f2f3 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9f5bdcu));  /* 0048f2f8 MOV dword ptr [ESI],0x9f5bdc */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[0]));  /* 0048f2fe MOV word ptr [ESI + 0xa],AX */
    wr16((c->r[6] + 0xcu), (uint16_t)((uint16_t)c->r[0]));  /* 0048f302 MOV word ptr [ESI + 0xc],AX */
    {   /* 0048f306 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f30bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x48f306u; recomp_jump(c, 0x48f30bu); return;
}
__attribute__((noinline)) void fn_0048f30b(X86 *RECOMP_CTX c) {
    {   /* 0048f30b ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0048f30e MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x48f311u; recomp_jump(c, 0x48f329u); return;  /* 0048f311 JMP 0x48f329 */
}
__attribute__((noinline)) void fn_0048f313(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0048f313 MOV EAX,0x1 */
    c->eip = 0x48f318u; recomp_jump(c, 0x48f267u); return;  /* 0048f318 JMP 0x48f267 */
}
__attribute__((noinline)) void fn_0048f31d(X86 *RECOMP_CTX c) {
    c->r[0] = 0x2u;  /* 0048f31d MOV EAX,0x2 */
    c->eip = 0x48f322u; recomp_jump(c, 0x48f267u); return;  /* 0048f322 JMP 0x48f267 */
}
__attribute__((noinline)) void fn_0048f327(X86 *RECOMP_CTX c) {
    {   /* 0048f327 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x48f327u; recomp_jump(c, 0x48f329u); return;
}
__attribute__((noinline)) void fn_0048f329(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0048f329 MOV EDX,dword ptr [EBP] */
    {   /* 0048f32c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0048f32d MOV ECX,EBP */
    wr32((c->r[4] + 0x2e8u), (uint32_t)(0xffffffffu));  /* 0048f32f MOV dword ptr [ESP + 0x2e8],0xffffffff */
    {   /* 0048f33a CALL dword ptr [EDX + 0x30] */
        uint32_t t_ = rd32((c->r[2] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f33du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f33au; recomp_jump(c, 0x48f33du); return;
}
__attribute__((noinline)) void fn_0048f33d(X86 *RECOMP_CTX c) {
    {   /* 0048f33d XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f33f CMP word ptr [ESI + 0xa],BP */
        uint32_t ad_ = (c->r[6] + 0xau);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x48f343u; recomp_jump(c, 0x48f377u); return; }  /* 0048f343 JBE 0x48f377 */
    c->eip = 0x48f343u; recomp_jump(c, 0x48f345u); return;
}
__attribute__((noinline)) void fn_0048f345(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0048f345 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[1] = rd32((c->r[0] + c->r[5] * 4u));  /* 0048f348 MOV ECX,dword ptr [EAX + EBP*0x4] */
    c->r[2] = (c->r[4] + 0x18u);  /* 0048f34b LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0048f34f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x6u;  /* 0048f350 MOV EAX,0x6 */
    {   /* 0048f355 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0048f357 MOV dword ptr [ESP + 0x40],EAX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 0048f35b MOV dword ptr [ESP + 0x44],EAX */
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0048f35f MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 0048f362 PUSH 0x1100 */
        uint32_t v_ = 0x1100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f367 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[1]));  /* 0048f368 MOV dword ptr [ESP + 0x40],ECX */
    {   /* 0048f36c CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x48f36eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f36cu; recomp_jump(c, 0x48f36eu); return;
}
__attribute__((noinline)) void fn_0048f36e(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0048f36e MOVZX ECX,word ptr [ESI + 0xa] */
    {   /* 0048f372 INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f373 CMP EBP,ECX */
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
    if (c->eflags_cf) { c->eip = 0x48f375u; recomp_jump(c, 0x48f345u); return; }  /* 0048f375 JB 0x48f345 */
    c->eip = 0x48f375u; recomp_jump(c, 0x48f377u); return;
}
__attribute__((noinline)) void fn_0048f377(X86 *RECOMP_CTX c) {
    {   /* 0048f377 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f379 CMP word ptr [ESI + 0xa],AX */
        uint32_t ad_ = (c->r[6] + 0xau);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x48f37du; recomp_jump(c, 0x48f394u); return; }  /* 0048f37d JBE 0x48f394 */
    c->eip = 0x48f37du; recomp_jump(c, 0x48f37fu); return;
}
__attribute__((noinline)) void fn_0048f37f(X86 *RECOMP_CTX c) {
    ;  /* 0048f37f NOP */
    c->eip = 0x48f37fu; recomp_jump(c, 0x48f380u); return;
}
__attribute__((noinline)) void fn_0048f380(X86 *RECOMP_CTX c) {
L_0048f380: ;
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0048f380 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = (uint32_t)((uint16_t)c->r[0]);  /* 0048f383 MOVZX EDX,AX */
    {   /* 0048f386 INC EAX */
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
    wr32((c->r[1] + c->r[2] * 4u), (uint32_t)(0x0u));  /* 0048f387 MOV dword ptr [ECX + EDX*0x4],0x0 */
    {   /* 0048f38e CMP AX,word ptr [ESI + 0xa] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[6] + 0xau));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x0048f380u); }  /* 0048f392 JB 0x48f380 */
    c->eip = 0x48f392u; recomp_jump(c, 0x48f394u); return;
}
__attribute__((noinline)) void fn_0048f394(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2f0u));  /* 0048f394 MOV EDX,dword ptr [ESP + 0x2f0] */
    {   /* 0048f39b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[0]));  /* 0048f39d MOV word ptr [ESI + 0xa],AX */
    wr16((c->r[6] + 0xcu), (uint16_t)((uint16_t)c->r[0]));  /* 0048f3a1 MOV word ptr [ESI + 0xc],AX */
    c->r[5] = rd32((c->r[2] + 0xcu));  /* 0048f3a5 MOV EBP,dword ptr [EDX + 0xc] */
    {   /* 0048f3a8 CMP EBP,EAX */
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
    if (c->eflags_zf) { c->eip = 0x48f3aau; recomp_jump(c, 0x48f5a9u); return; }  /* 0048f3aa JE 0x48f5a9 */
    c->eip = 0x48f3aau; recomp_jump(c, 0x48f3b0u); return;
}
__attribute__((noinline)) void fn_0048f3b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0048f3b0 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = 0x5u;  /* 0048f3b4 MOV EAX,0x5 */
    c->r[1] = (c->r[4] + 0x18u);  /* 0048f3b9 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0048f3bd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0048f3be MOV dword ptr [ESP + 0x3c],EAX */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0048f3c2 MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = rd32((c->r[4] + 0x2f0u));  /* 0048f3c6 MOV EAX,dword ptr [ESP + 0x2f0] */
    {   /* 0048f3cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0048f3cf MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 0048f3d3 MOV EAX,dword ptr [EDX + 0xc] */
    {   /* 0048f3d6 PUSH 0x1100 */
        uint32_t v_ = 0x1100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f3db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x9f99f8u));  /* 0048f3dc MOV dword ptr [ESP + 0x40],0x9f99f8 */
    {   /* 0048f3e4 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x48f3e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f3e4u; recomp_jump(c, 0x48f3e6u); return;
}
__attribute__((noinline)) void fn_0048f3e6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 0048f3e6 MOV dword ptr [ESP + 0x4c],EAX */
    c->r[3] = c->r[3];  /* 0048f3ea LEA EBX,dword ptr [EBX] */
    c->eip = 0x48f3eau; recomp_jump(c, 0x48f3f0u); return;
}
__attribute__((noinline)) void fn_0048f3f0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0048f3f0 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0048f3f3 MOV ECX,EBP */
    {   /* 0048f3f5 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f3f8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f3f5u; recomp_jump(c, 0x48f3f8u); return;
}
__attribute__((noinline)) void fn_0048f3f8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0048f3f8 MOV EAX,dword ptr [EAX] */
    {   /* 0048f3fa PUSH 0x3f */
        uint32_t v_ = 0x3fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f3fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x98u);  /* 0048f3fd LEA ECX,dword ptr [ESP + 0x98] */
    {   /* 0048f404 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f405 CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48f40au);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x48f405u; recomp_jump(c, 0x48f40au); return;
}
__attribute__((noinline)) void fn_0048f40a(X86 *RECOMP_CTX c) {
    {   /* 0048f40a ADD ESP,0xc */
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
    c->r[0] = 0x6u;  /* 0048f40d MOV EAX,0x6 */
    c->r[1] = (c->r[4] + 0x18u);  /* 0048f412 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0048f416 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x94u);  /* 0048f417 LEA EDX,dword ptr [ESP + 0x94] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0048f41e MOV dword ptr [ESP + 0x3c],EAX */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0048f422 MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 0048f426 MOV EAX,dword ptr [ESP + 0x50] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 0048f42a MOV dword ptr [ESP + 0x34],EDX */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0048f42e MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0048f432 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0048f434 MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 0048f438 MOV EAX,dword ptr [EDX + 0xc] */
    {   /* 0048f43b PUSH 0x1100 */
        uint32_t v_ = 0x1100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f440 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xdfu), (uint8_t)(0x0u));  /* 0048f441 MOV byte ptr [ESP + 0xdf],0x0 */
    {   /* 0048f449 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x48f44bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f449u; recomp_jump(c, 0x48f44bu); return;
}
__attribute__((noinline)) void fn_0048f44b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0048f44b MOV dword ptr [ESP + 0x18],EAX */
    c->r[2] = rd32(c->r[5]);  /* 0048f44f MOV EDX,dword ptr [EBP] */
    {   /* 0048f452 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0048f453 MOV ECX,EBP */
    {   /* 0048f455 CALL dword ptr [EDX + 0x30] */
        uint32_t t_ = rd32((c->r[2] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f458u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f455u; recomp_jump(c, 0x48f458u); return;
}
__attribute__((noinline)) void fn_0048f458(X86 *RECOMP_CTX c) {
    {   /* 0048f458 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f45a CMP word ptr [ESI + 0xa],DI */
        uint32_t ad_ = (c->r[6] + 0xau);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x48f45eu; recomp_jump(c, 0x48f496u); return; }  /* 0048f45e JBE 0x48f496 */
    c->eip = 0x48f45eu; recomp_jump(c, 0x48f460u); return;
}
__attribute__((noinline)) void fn_0048f460(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0048f460 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[1] = rd32((c->r[0] + c->r[7] * 4u));  /* 0048f463 MOV ECX,dword ptr [EAX + EDI*0x4] */
    c->r[0] = 0x6u;  /* 0048f466 MOV EAX,0x6 */
    c->r[2] = (c->r[4] + 0x18u);  /* 0048f46b LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0048f46f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0048f470 MOV dword ptr [ESP + 0x3c],EAX */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0048f474 MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0048f478 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0048f47c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 0048f47e MOV dword ptr [ESP + 0x38],ECX */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0048f482 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0048f485 PUSH 0x1100 */
        uint32_t v_ = 0x1100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f48a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048f48b CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x48f48du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f48bu; recomp_jump(c, 0x48f48du); return;
}
__attribute__((noinline)) void fn_0048f48d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0048f48d MOVZX EDX,word ptr [ESI + 0xa] */
    {   /* 0048f491 INC EDI */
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
    {   /* 0048f492 CMP EDI,EDX */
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
    if (c->eflags_cf) { c->eip = 0x48f494u; recomp_jump(c, 0x48f460u); return; }  /* 0048f494 JB 0x48f460 */
    c->eip = 0x48f494u; recomp_jump(c, 0x48f496u); return;
}
__attribute__((noinline)) void fn_0048f496(X86 *RECOMP_CTX c) {
    {   /* 0048f496 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f498 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048f49a CMP word ptr [ESI + 0xa],DI */
        uint32_t ad_ = (c->r[6] + 0xau);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x48f49eu; recomp_jump(c, 0x48f4b0u); return; }  /* 0048f49e JBE 0x48f4b0 */
    c->eip = 0x48f49eu; recomp_jump(c, 0x48f4a0u); return;
}
__attribute__((noinline)) void fn_0048f4a0(X86 *RECOMP_CTX c) {
L_0048f4a0: ;
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0048f4a0 MOV EDX,dword ptr [ESI + 0x4] */
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 0048f4a3 MOVZX ECX,AX */
    {   /* 0048f4a6 INC EAX */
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
    wr32((c->r[2] + c->r[1] * 4u), (uint32_t)(c->r[7]));  /* 0048f4a7 MOV dword ptr [EDX + ECX*0x4],EDI */
    {   /* 0048f4aa CMP AX,word ptr [ESI + 0xa] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[6] + 0xau));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x0048f4a0u); }  /* 0048f4ae JB 0x48f4a0 */
    c->eip = 0x48f4aeu; recomp_jump(c, 0x48f4b0u); return;
}
__attribute__((noinline)) void fn_0048f4b0(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[7]));  /* 0048f4b0 MOV word ptr [ESI + 0xa],DI */
    wr16((c->r[6] + 0xcu), (uint16_t)((uint16_t)c->r[7]));  /* 0048f4b4 MOV word ptr [ESI + 0xc],DI */
    c->r[0] = rd32(c->r[5]);  /* 0048f4b8 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0048f4bb MOV ECX,EBP */
    {   /* 0048f4bd CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x48f4c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48f4bdu; recomp_jump(c, 0x48f4c0u); return;
}
__attribute__((noinline)) void fn_0048f4c0(X86 *RECOMP_CTX c) {
    {   /* 0048f4c0 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x48f4c2u; recomp_jump(c, 0x48f4d2u); return; }  /* 0048f4c2 JE 0x48f4d2 */
    c->eip = 0x48f4c2u; recomp_jump(c, 0x48f4c4u); return;
}
__attribute__((noinline)) void fn_0048f4c4(X86 *RECOMP_CTX c) {
    {   /* 0048f4c4 CMP EAX,0xb48460 */
        uint32_t a_ = c->r[0], b_ = 0xb48460u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48f4c9u; recomp_jump(c, 0x48f53fu); return; }  /* 0048f4c9 JE 0x48f53f */
    c->eip = 0x48f4c9u; recomp_jump(c, 0x48f4cbu); return;
}
__attribute__((noinline)) void fn_0048f4cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0048f4cb MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0048f4ce CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x48f4d0u; recomp_jump(c, 0x48f4c4u); return; }  /* 0048f4d0 JNE 0x48f4c4 */
    c->eip = 0x48f4d0u; recomp_jump(c, 0x48f4d2u); return;
}
__attribute__((noinline)) void fn_0048f4d2(X86 *RECOMP_CTX c) {
    {   /* 0048f4d2 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x48f4d2u; recomp_jump(c, 0x48f4d4u); return;
}
bool unit_0048f097(X86* c, uint32_t va) {
    switch (va) {
    case 0x48f097: fn_0048f097(c); return true;
    case 0x48f098: fn_0048f098(c); return true;
    case 0x48f0b5: fn_0048f0b5(c); return true;
    case 0x48f0c0: fn_0048f0c0(c); return true;
    case 0x48f122: fn_0048f122(c); return true;
    case 0x48f158: fn_0048f158(c); return true;
    case 0x48f170: fn_0048f170(c); return true;
    case 0x48f18e: fn_0048f18e(c); return true;
    case 0x48f1a0: fn_0048f1a0(c); return true;
    case 0x48f1a7: fn_0048f1a7(c); return true;
    case 0x48f1b1: fn_0048f1b1(c); return true;
    case 0x48f1b9: fn_0048f1b9(c); return true;
    case 0x48f1cd: fn_0048f1cd(c); return true;
    case 0x48f1d6: fn_0048f1d6(c); return true;
    case 0x48f1e0: fn_0048f1e0(c); return true;
    case 0x48f1e8: fn_0048f1e8(c); return true;
    case 0x48f1fc: fn_0048f1fc(c); return true;
    case 0x48f20f: fn_0048f20f(c); return true;
    case 0x48f213: fn_0048f213(c); return true;
    case 0x48f21a: fn_0048f21a(c); return true;
    case 0x48f222: fn_0048f222(c); return true;
    case 0x48f226: fn_0048f226(c); return true;
    case 0x48f230: fn_0048f230(c); return true;
    case 0x48f23b: fn_0048f23b(c); return true;
    case 0x48f242: fn_0048f242(c); return true;
    case 0x48f24a: fn_0048f24a(c); return true;
    case 0x48f24e: fn_0048f24e(c); return true;
    case 0x48f250: fn_0048f250(c); return true;
    case 0x48f25b: fn_0048f25b(c); return true;
    case 0x48f262: fn_0048f262(c); return true;
    case 0x48f267: fn_0048f267(c); return true;
    case 0x48f287: fn_0048f287(c); return true;
    case 0x48f2c1: fn_0048f2c1(c); return true;
    case 0x48f2cc: fn_0048f2cc(c); return true;
    case 0x48f2e4: fn_0048f2e4(c); return true;
    case 0x48f30b: fn_0048f30b(c); return true;
    case 0x48f313: fn_0048f313(c); return true;
    case 0x48f31d: fn_0048f31d(c); return true;
    case 0x48f327: fn_0048f327(c); return true;
    case 0x48f329: fn_0048f329(c); return true;
    case 0x48f33d: fn_0048f33d(c); return true;
    case 0x48f345: fn_0048f345(c); return true;
    case 0x48f36e: fn_0048f36e(c); return true;
    case 0x48f377: fn_0048f377(c); return true;
    case 0x48f37f: fn_0048f37f(c); return true;
    case 0x48f380: fn_0048f380(c); return true;
    case 0x48f394: fn_0048f394(c); return true;
    case 0x48f3b0: fn_0048f3b0(c); return true;
    case 0x48f3e6: fn_0048f3e6(c); return true;
    case 0x48f3f0: fn_0048f3f0(c); return true;
    case 0x48f3f8: fn_0048f3f8(c); return true;
    case 0x48f40a: fn_0048f40a(c); return true;
    case 0x48f44b: fn_0048f44b(c); return true;
    case 0x48f458: fn_0048f458(c); return true;
    case 0x48f460: fn_0048f460(c); return true;
    case 0x48f48d: fn_0048f48d(c); return true;
    case 0x48f496: fn_0048f496(c); return true;
    case 0x48f4a0: fn_0048f4a0(c); return true;
    case 0x48f4b0: fn_0048f4b0(c); return true;
    case 0x48f4c0: fn_0048f4c0(c); return true;
    case 0x48f4c4: fn_0048f4c4(c); return true;
    case 0x48f4cb: fn_0048f4cb(c); return true;
    case 0x48f4d2: fn_0048f4d2(c); return true;
    default: return false;
    }
}
