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
__attribute__((noinline)) void fn_00490600(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f240u);  /* 00490600 MOV ECX,dword ptr [0xb4f240] */
    {   /* 00490606 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00490608 CMP ECX,0x5 */
        uint32_t a_ = c->r[1], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0049060b MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_sf != c->eflags_of) ? 1u : 0u) & 0xffu);  /* 0049060f SETL AL */
    {   /* 00490612 DEC EAX */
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
    {   /* 00490613 AND EAX,0x2 */
        uint32_t r_ = (c->r[0] & 0x2u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00490616 CMP EAX,ECX */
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
    wr32(0xb4f3a0u, (uint32_t)(c->r[0]));  /* 00490618 MOV dword ptr [0xb4f3a0],EAX */
    if (c->eflags_cf) { c->eip = 0x49061du; recomp_jump(c, 0x490625u); return; }  /* 0049061d JB 0x490625 */
    c->eip = 0x49061du; recomp_jump(c, 0x49061fu); return;
}
__attribute__((noinline)) void fn_0049061f(X86 *RECOMP_CTX c) {
    wr32(0xb4f3a0u, (uint32_t)(c->r[1]));  /* 0049061f MOV dword ptr [0xb4f3a0],ECX */
    c->eip = 0x49061fu; recomp_jump(c, 0x490625u); return;
}
__attribute__((noinline)) void fn_00490625(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00490625 RET */
}
__attribute__((noinline)) void fn_00490630(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 00490630 FLD float ptr [ESP + 0x4] */
    fpush(c, (double)rdf32(0xab30e4u));  /* 00490634 FLD float ptr [0xab30e4] */
    {   /* 0049063a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049063c FNSTSW AX */
    {   /* 0049063e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x490641u; recomp_jump(c, 0x490664u); return; }  /* 00490641 JNP 0x490664 */
    c->eip = 0x490641u; recomp_jump(c, 0x490643u); return;
}
__attribute__((noinline)) void fn_00490643(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 00490643 FLD float ptr [ESP + 0x4] */
    {   /* 00490647 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0049064d FNSTSW AX */
    {   /* 0049064f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x490652u; recomp_jump(c, 0x490664u); return; }  /* 00490652 JNE 0x490664 */
    c->eip = 0x490652u; recomp_jump(c, 0x490654u); return;
}
__attribute__((noinline)) void fn_00490654(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00490654 MOV EAX,dword ptr [ESP + 0x4] */
    wr32(0xab30e4u, (uint32_t)(c->r[0]));  /* 00490658 MOV dword ptr [0xab30e4],EAX */
    wr8(0xad915cu, (uint8_t)(0x1u));  /* 0049065d MOV byte ptr [0xad915c],0x1 */
    c->eip = 0x49065du; recomp_jump(c, 0x490664u); return;
}
__attribute__((noinline)) void fn_00490664(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00490664 RET */
}
__attribute__((noinline)) void fn_00490b90(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 00490b90 FLD float ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00490b94 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00490b98 FADD float ptr [0x9f9bb0] */
        double v_ = (double)rdf32(0x9f9bb0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[1] = c->r[0];  /* 00490b9e MOV ECX,EAX */
    wr32(0xad92d8u, (uint32_t)(c->r[0]));  /* 00490ba0 MOV dword ptr [0xad92d8],EAX */
    wr32(0xb4f37cu, (uint32_t)(c->r[1]));  /* 00490ba5 MOV dword ptr [0xb4f37c],ECX */
    wrf32(0xad961cu, fto_float(c, ST(c, 0)));  /* 00490bab FST float ptr [0xad961c] */
    {   /* 00490bb1 FSTP float ptr [0xb4f380] */
        wrf32(0xb4f380u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00490bb7 RET */
}
__attribute__((noinline)) void fn_00490c30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00490c30 MOV EAX,dword ptr [ESP + 0x4] */
    wr32(0xad94c4u, (uint32_t)(c->r[0]));  /* 00490c34 MOV dword ptr [0xad94c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00490c39 RET */
}
__attribute__((noinline)) void fn_00492e80(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad97acu)) & 0xffu);  /* 00492e80 MOV AL,byte ptr [0xad97ac] */
    {   /* 00492e85 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00492e87 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00492e88 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00492e89 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00492e8a MOV EDI,ECX */
    wr8(0xb526ecu, (uint8_t)((uint8_t)c->r[0]));  /* 00492e8c MOV byte ptr [0xb526ec],AL */
    if (c->eflags_zf) { c->eip = 0x492e91u; recomp_jump(c, 0x492ea9u); return; }  /* 00492e91 JE 0x492ea9 */
    c->eip = 0x492e91u; recomp_jump(c, 0x492e93u); return;
}
__attribute__((noinline)) void fn_00492e93(X86 *RECOMP_CTX c) {
    wr32(0xb526e4u, (uint32_t)(0x100u));  /* 00492e93 MOV dword ptr [0xb526e4],0x100 */
    wr32(0xb526e8u, (uint32_t)(0x8u));  /* 00492e9d MOV dword ptr [0xb526e8],0x8 */
    c->eip = 0x492ea7u; recomp_jump(c, 0x492ebdu); return;  /* 00492ea7 JMP 0x492ebd */
}
__attribute__((noinline)) void fn_00492ea9(X86 *RECOMP_CTX c) {
    wr32(0xb526e4u, (uint32_t)(0x80u));  /* 00492ea9 MOV dword ptr [0xb526e4],0x80 */
    wr32(0xb526e8u, (uint32_t)(0x7u));  /* 00492eb3 MOV dword ptr [0xb526e8],0x7 */
    c->eip = 0x492eb3u; recomp_jump(c, 0x492ebdu); return;
}
__attribute__((noinline)) void fn_00492ebd(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(0xb526e4u));  /* 00492ebd FILD dword ptr [0xb526e4] */
    c->r[1] = rd32(0xb526fcu);  /* 00492ec3 MOV ECX,dword ptr [0xb526fc] */
    {   /* 00492ec9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00492ecb FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    wrf32(0xb52700u, fto_float(c, ST(c, 0)));  /* 00492ed1 FST float ptr [0xb52700] */
    wrf32(0xb52704u, fto_float(c, ST(c, 0)));  /* 00492ed7 FST float ptr [0xb52704] */
    wrf32(0xb52708u, fto_float(c, ST(c, 0)));  /* 00492edd FST float ptr [0xb52708] */
    {   /* 00492ee3 FSTP float ptr [0xb5270c] */
        wrf32(0xb5270cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x492ee9u; recomp_jump(c, 0x492efbu); return; }  /* 00492ee9 JE 0x492efb */
    c->eip = 0x492ee9u; recomp_jump(c, 0x492eebu); return;
}
__attribute__((noinline)) void fn_00492eeb(X86 *RECOMP_CTX c) {
    {   /* 00492eeb CALL 0x882440 */
        c->r[4] -= 4; wr32(c->r[4], 0x492ef0u);
        recomp_call(c, 0x882440u);
    }
    c->eip = 0x492eebu; recomp_jump(c, 0x492ef0u); return;
}
__attribute__((noinline)) void fn_00492ef0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb526fcu);  /* 00492ef0 MOV ECX,dword ptr [0xb526fc] */
    {   /* 00492ef6 CALL 0x882e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x492efbu);
        recomp_call(c, 0x882e10u);
    }
    c->eip = 0x492ef6u; recomp_jump(c, 0x492efbu); return;
}
__attribute__((noinline)) void fn_00492efb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 00492efb MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 00492efe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x492f00u; recomp_jump(c, 0x492f0eu); return; }  /* 00492f00 JE 0x492f0e */
    c->eip = 0x492f00u; recomp_jump(c, 0x492f02u); return;
}
__attribute__((noinline)) void fn_00492f02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f248u);  /* 00492f02 MOV ECX,dword ptr [0xb4f248] */
    {   /* 00492f08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00492f09 CALL 0x86cc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x492f0eu);
        recomp_call(c, 0x86cc30u);
    }
    c->eip = 0x492f09u; recomp_jump(c, 0x492f0eu); return;
}
__attribute__((noinline)) void fn_00492f0e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 00492f0e MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 00492f11 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x492f13u; recomp_jump(c, 0x492f21u); return; }  /* 00492f13 JE 0x492f21 */
    c->eip = 0x492f13u; recomp_jump(c, 0x492f15u); return;
}
__attribute__((noinline)) void fn_00492f15(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f248u);  /* 00492f15 MOV ECX,dword ptr [0xb4f248] */
    {   /* 00492f1b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00492f1c CALL 0x86cc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x492f21u);
        recomp_call(c, 0x86cc30u);
    }
    c->eip = 0x492f1cu; recomp_jump(c, 0x492f21u); return;
}
__attribute__((noinline)) void fn_00492f21(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 00492f21 MOV ESI,dword ptr [EDI + 0x8] */
    {   /* 00492f24 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(0x9eb07cu);  /* 00492f26 MOV EBP,dword ptr [0x9eb07c] */
    if (c->eflags_zf) { c->eip = 0x492f2cu; recomp_jump(c, 0x492f4bu); return; }  /* 00492f2c JE 0x492f4b */
    c->eip = 0x492f2cu; recomp_jump(c, 0x492f2eu); return;
}
__attribute__((noinline)) void fn_00492f2e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00492f2e LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00492f31 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00492f32 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x492f34u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x492f32u; recomp_jump(c, 0x492f34u); return;
}
__attribute__((noinline)) void fn_00492f34(X86 *RECOMP_CTX c) {
    {   /* 00492f34 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x492f36u; recomp_jump(c, 0x492f44u); return; }  /* 00492f36 JNE 0x492f44 */
    c->eip = 0x492f36u; recomp_jump(c, 0x492f38u); return;
}
__attribute__((noinline)) void fn_00492f38(X86 *RECOMP_CTX c) {
    {   /* 00492f38 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x492f3au; recomp_jump(c, 0x492f44u); return; }  /* 00492f3a JE 0x492f44 */
    c->eip = 0x492f3au; recomp_jump(c, 0x492f3cu); return;
}
__attribute__((noinline)) void fn_00492f3c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00492f3c MOV EDX,dword ptr [ESI] */
    {   /* 00492f3e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00492f40 MOV ECX,ESI */
    {   /* 00492f42 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x492f44u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x492f42u; recomp_jump(c, 0x492f44u); return;
}
__attribute__((noinline)) void fn_00492f44(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(0x0u));  /* 00492f44 MOV dword ptr [EDI + 0x8],0x0 */
    c->eip = 0x492f44u; recomp_jump(c, 0x492f4bu); return;
}
__attribute__((noinline)) void fn_00492f4b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x10u));  /* 00492f4b MOV ESI,dword ptr [EDI + 0x10] */
    {   /* 00492f4e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x492f50u; recomp_jump(c, 0x492f6fu); return; }  /* 00492f50 JE 0x492f6f */
    c->eip = 0x492f50u; recomp_jump(c, 0x492f52u); return;
}
__attribute__((noinline)) void fn_00492f52(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00492f52 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00492f55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00492f56 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x492f58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x492f56u; recomp_jump(c, 0x492f58u); return;
}
__attribute__((noinline)) void fn_00492f58(X86 *RECOMP_CTX c) {
    {   /* 00492f58 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x492f5au; recomp_jump(c, 0x492f68u); return; }  /* 00492f5a JNE 0x492f68 */
    c->eip = 0x492f5au; recomp_jump(c, 0x492f5cu); return;
}
__attribute__((noinline)) void fn_00492f5c(X86 *RECOMP_CTX c) {
    {   /* 00492f5c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x492f5eu; recomp_jump(c, 0x492f68u); return; }  /* 00492f5e JE 0x492f68 */
    c->eip = 0x492f5eu; recomp_jump(c, 0x492f60u); return;
}
__attribute__((noinline)) void fn_00492f60(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00492f60 MOV EDX,dword ptr [ESI] */
    {   /* 00492f62 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00492f64 MOV ECX,ESI */
    {   /* 00492f66 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x492f68u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x492f66u; recomp_jump(c, 0x492f68u); return;
}
__attribute__((noinline)) void fn_00492f68(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x10u), (uint32_t)(0x0u));  /* 00492f68 MOV dword ptr [EDI + 0x10],0x0 */
    c->eip = 0x492f68u; recomp_jump(c, 0x492f6fu); return;
}
__attribute__((noinline)) void fn_00492f6f(X86 *RECOMP_CTX c) {
    {   /* 00492f6f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00492f70 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00492f71 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00492f72 RET */
}
__attribute__((noinline)) void fn_00553940(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae0784u);  /* 00553940 MOV EAX,dword ptr [0xae0784] */
    {   /* 00553945 SUB ESP,0xc */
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
    {   /* 00553948 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x55394au; recomp_jump(c, 0x553956u); return; }  /* 0055394a JNE 0x553956 */
    c->eip = 0x55394au; recomp_jump(c, 0x55394cu); return;
}
__attribute__((noinline)) void fn_0055394c(X86 *RECOMP_CTX c) {
    {   /* 0055394c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055394e CALL 0x5531e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x553953u);
        recomp_call(c, 0x5531e0u);
    }
    c->eip = 0x55394eu; recomp_jump(c, 0x553953u); return;
}
__attribute__((noinline)) void fn_00553953(X86 *RECOMP_CTX c) {
    {   /* 00553953 ADD ESP,0x4 */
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
    c->eip = 0x553953u; recomp_jump(c, 0x553956u); return;
}
__attribute__((noinline)) void fn_00553956(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae0784u);  /* 00553956 MOV EAX,dword ptr [0xae0784] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0055395b MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0055395e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x553960u; recomp_jump(c, 0x553a06u); return; }  /* 00553960 JE 0x553a06 */
    c->eip = 0x553960u; recomp_jump(c, 0x553966u); return;
}
__attribute__((noinline)) void fn_00553966(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 00553966 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 00553969 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055396a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0055396c TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x55396eu; recomp_jump(c, 0x553986u); return; }  /* 0055396e JBE 0x553986 */
    c->eip = 0x55396eu; recomp_jump(c, 0x553970u); return;
}
__attribute__((noinline)) void fn_00553970(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 00553970 MOV ESI,dword ptr [ECX + 0x8] */
    c->r[1] = c->r[6];  /* 00553973 MOV ECX,ESI */
    c->eip = 0x553973u; recomp_jump(c, 0x553975u); return;
}
__attribute__((noinline)) void fn_00553975(X86 *RECOMP_CTX c) {
    {   /* 00553975 CMP dword ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x553978u; recomp_jump(c, 0x553a0au); return; }  /* 00553978 JNE 0x553a0a */
    c->eip = 0x553978u; recomp_jump(c, 0x55397eu); return;
}
__attribute__((noinline)) void fn_0055397e(X86 *RECOMP_CTX c) {
    {   /* 0055397e INC EAX */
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
    {   /* 0055397f ADD ECX,0x4 */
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
    {   /* 00553982 CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x553984u; recomp_jump(c, 0x553975u); return; }  /* 00553984 JB 0x553975 */
    c->eip = 0x553984u; recomp_jump(c, 0x553986u); return;
}
__attribute__((noinline)) void fn_00553986(X86 *RECOMP_CTX c) {
    {   /* 00553986 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x553986u; recomp_jump(c, 0x553988u); return;
}
__attribute__((noinline)) void fn_00553988(X86 *RECOMP_CTX c) {
    {   /* 00553988 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0055398a MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0055398e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x55398fu; recomp_jump(c, 0x553a06u); return; }  /* 0055398f JE 0x553a06 */
    c->eip = 0x55398fu; recomp_jump(c, 0x553991u); return;
}
__attribute__((noinline)) void fn_00553991(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae0784u);  /* 00553991 MOV EAX,dword ptr [0xae0784] */
    {   /* 00553996 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x553998u; recomp_jump(c, 0x5539a4u); return; }  /* 00553998 JNE 0x5539a4 */
    c->eip = 0x553998u; recomp_jump(c, 0x55399au); return;
}
__attribute__((noinline)) void fn_0055399a(X86 *RECOMP_CTX c) {
    {   /* 0055399a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0055399c CALL 0x5531e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5539a1u);
        recomp_call(c, 0x5531e0u);
    }
    c->eip = 0x55399cu; recomp_jump(c, 0x5539a1u); return;
}
__attribute__((noinline)) void fn_005539a1(X86 *RECOMP_CTX c) {
    {   /* 005539a1 ADD ESP,0x4 */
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
    c->eip = 0x5539a1u; recomp_jump(c, 0x5539a4u); return;
}
__attribute__((noinline)) void fn_005539a4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x4u);  /* 005539a4 LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 005539a8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xae0784u);  /* 005539a9 MOV ECX,dword ptr [0xae0784] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 005539af MOV ECX,dword ptr [ECX + 0x8] */
    c->r[2] = (c->r[4] + 0xcu);  /* 005539b2 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 005539b6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 005539b7 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 005539bb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005539bc CALL 0x6e0fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5539c1u);
        recomp_call(c, 0x6e0fb0u);
    }
    c->eip = 0x5539bcu; recomp_jump(c, 0x5539c1u); return;
}
__attribute__((noinline)) void fn_005539c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005539c1 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005539c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5539c7u; recomp_jump(c, 0x5539ffu); return; }  /* 005539c7 JE 0x5539ff */
    c->eip = 0x5539c7u; recomp_jump(c, 0x5539c9u); return;
}
__attribute__((noinline)) void fn_005539c9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005539c9 MOV EAX,dword ptr [EAX] */
    {   /* 005539cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5539cdu; recomp_jump(c, 0x5539ffu); return; }  /* 005539cd JE 0x5539ff */
    c->eip = 0x5539cdu; recomp_jump(c, 0x5539cfu); return;
}
__attribute__((noinline)) void fn_005539cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 005539cf MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 005539d2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5539d4u; recomp_jump(c, 0x5539ffu); return; }  /* 005539d4 JE 0x5539ff */
    c->eip = 0x5539d4u; recomp_jump(c, 0x5539d6u); return;
}
__attribute__((noinline)) void fn_005539d6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad9b90u));  /* 005539d6 FLD float ptr [0xad9b90] */
    {   /* 005539dc SUB ESP,0x8 */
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
    {   /* 005539df FMUL float ptr [0xae07e8] */
        double v_ = (double)rdf32(0xae07e8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = c->r[0];  /* 005539e5 MOV ECX,EAX */
    {   /* 005539e7 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32(0xae0828u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xad9b90u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005539f7 FSTP float ptr [ESP] */
        wrf32(c->r[4], reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005539fa CALL 0x937b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5539ffu);
        recomp_call(c, 0x937b80u);
    }
    c->eip = 0x5539fau; recomp_jump(c, 0x5539ffu); return;
}
__attribute__((noinline)) void fn_005539ff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[4]);  /* 005539ff MOV EAX,dword ptr [ESP] */
    {   /* 00553a02 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x553a04u; recomp_jump(c, 0x553991u); return; }  /* 00553a04 JNE 0x553991 */
    c->eip = 0x553a04u; recomp_jump(c, 0x553a06u); return;
}
__attribute__((noinline)) void fn_00553a06(X86 *RECOMP_CTX c) {
    {   /* 00553a06 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00553a09 RET */
}
__attribute__((noinline)) void fn_00553a0a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 00553a0a MOV EAX,dword ptr [ESI + EAX*0x4] */
    c->eip = 0x553a0du; recomp_jump(c, 0x553988u); return;  /* 00553a0d JMP 0x553988 */
}
__attribute__((noinline)) void fn_0058e560(X86 *RECOMP_CTX c) {
    {   /* 0058e560 CALL 0x56d100 */
        c->r[4] -= 4; wr32(c->r[4], 0x58e565u);
        recomp_call(c, 0x56d100u);
    }
    c->eip = 0x58e560u; recomp_jump(c, 0x58e565u); return;
}
__attribute__((noinline)) void fn_0058e565(X86 *RECOMP_CTX c) {
    {   /* 0058e565 CMP AL,0x2 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58e567u; recomp_jump(c, 0x58e5bdu); return; }  /* 0058e567 JNE 0x58e5bd */
    c->eip = 0x58e567u; recomp_jump(c, 0x58e569u); return;
}
__attribute__((noinline)) void fn_0058e569(X86 *RECOMP_CTX c) {
    {   /* 0058e569 PUSH 0x3fd */
        uint32_t v_ = 0x3fdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058e56e CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x58e573u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x58e56eu; recomp_jump(c, 0x58e573u); return;
}
__attribute__((noinline)) void fn_0058e573(X86 *RECOMP_CTX c) {
    {   /* 0058e573 ADD ESP,0x4 */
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
    {   /* 0058e576 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58e578u; recomp_jump(c, 0x58e583u); return; }  /* 0058e578 JE 0x58e583 */
    c->eip = 0x58e578u; recomp_jump(c, 0x58e57au); return;
}
__attribute__((noinline)) void fn_0058e57a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0058e57a MOV ECX,EAX */
    {   /* 0058e57c CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x58e581u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x58e57cu; recomp_jump(c, 0x58e581u); return;
}
__attribute__((noinline)) void fn_0058e581(X86 *RECOMP_CTX c) {
    c->eip = 0x58e581u; recomp_jump(c, 0x58e585u); return;  /* 0058e581 JMP 0x58e585 */
}
__attribute__((noinline)) void fn_0058e583(X86 *RECOMP_CTX c) {
    {   /* 0058e583 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x58e583u; recomp_jump(c, 0x58e585u); return;
}
__attribute__((noinline)) void fn_0058e585(X86 *RECOMP_CTX c) {
    {   /* 0058e585 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058e586 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058e588 PUSH 0xabef5c */
        uint32_t v_ = 0xabef5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058e58d PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058e592 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058e594 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058e595 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x58e59au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x58e595u; recomp_jump(c, 0x58e59au); return;
}
__attribute__((noinline)) void fn_0058e59a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0058e59a MOV ESI,EAX */
    {   /* 0058e59c ADD ESP,0x14 */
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
    {   /* 0058e59f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58e5a1u; recomp_jump(c, 0x58e5bcu); return; }  /* 0058e5a1 JE 0x58e5bc */
    c->eip = 0x58e5a1u; recomp_jump(c, 0x58e5a3u); return;
}
__attribute__((noinline)) void fn_0058e5a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 0058e5a3 MOV EAX,dword ptr [ESI + 0x5c] */
    c->r[1] = rd32(0xad51a8u);  /* 0058e5a6 MOV ECX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[1] + 0x1cu));  /* 0058e5ac MOV ECX,dword ptr [ECX + 0x1c] */
    {   /* 0058e5af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058e5b0 CALL 0x403630 */
        c->r[4] -= 4; wr32(c->r[4], 0x58e5b5u);
        recomp_call(c, 0x403630u);
    }
    c->eip = 0x58e5b0u; recomp_jump(c, 0x58e5b5u); return;
}
__attribute__((noinline)) void fn_0058e5b5(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0xd4u), (uint8_t)(0x1u));  /* 0058e5b5 MOV byte ptr [ESI + 0xd4],0x1 */
    c->eip = 0x58e5b5u; recomp_jump(c, 0x58e5bcu); return;
}
__attribute__((noinline)) void fn_0058e5bc(X86 *RECOMP_CTX c) {
    {   /* 0058e5bc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x58e5bcu; recomp_jump(c, 0x58e5bdu); return;
}
__attribute__((noinline)) void fn_0058e5bd(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0058e5bd RET */
}
__attribute__((noinline)) void fn_005cf8f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005cf8f0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005cf8f4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5cf8f6u; recomp_jump(c, 0x5cf901u); return; }  /* 005cf8f6 JLE 0x5cf901 */
    c->eip = 0x5cf8f6u; recomp_jump(c, 0x5cf8f8u); return;
}
__attribute__((noinline)) void fn_005cf8f8(X86 *RECOMP_CTX c) {
    {   /* 005cf8f8 CMP EAX,0x30 */
        uint32_t a_ = c->r[0], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5cf8fbu; recomp_jump(c, 0x5cf901u); return; }  /* 005cf8fb JG 0x5cf901 */
    c->eip = 0x5cf8fbu; recomp_jump(c, 0x5cf8fdu); return;
}
__attribute__((noinline)) void fn_005cf8fd(X86 *RECOMP_CTX c) {
    {   /* 005cf8fd DEC EAX */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005cf8fe RET 0x4 */
}
__attribute__((noinline)) void fn_005cf901(X86 *RECOMP_CTX c) {
    c->r[0] = 0x30u;  /* 005cf901 MOV EAX,0x30 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005cf906 RET 0x4 */
}
__attribute__((noinline)) void fn_005cf910(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xecu));  /* 005cf910 MOV EAX,dword ptr [ECX + 0xec] */
    c->r[0] = rd32((c->r[0] * 4u + 0xabfc18u));  /* 005cf916 MOV EAX,dword ptr [EAX*0x4 + 0xabfc18] */
    {   /* 005cf91d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf91fu; recomp_jump(c, 0x5cf932u); return; }  /* 005cf91f JE 0x5cf932 */
    c->eip = 0x5cf91fu; recomp_jump(c, 0x5cf921u); return;
}
__attribute__((noinline)) void fn_005cf921(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005cf921 MOV EAX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[1] + 0x74u));  /* 005cf923 MOV ECX,dword ptr [ECX + 0x74] */
    {   /* 005cf926 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf927 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf92c CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf931u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf92cu; recomp_jump(c, 0x5cf931u); return;
}
__attribute__((noinline)) void fn_005cf931(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf931 RET */
}
__attribute__((noinline)) void fn_005cf932(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x74u));  /* 005cf932 MOV ECX,dword ptr [ECX + 0x74] */
    {   /* 005cf935 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005cf937 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf938 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf93d CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf942u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf93du; recomp_jump(c, 0x5cf942u); return;
}
__attribute__((noinline)) void fn_005cf942(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf942 RET */
}
__attribute__((noinline)) void fn_005cf950(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xf0u));  /* 005cf950 MOV EAX,dword ptr [ECX + 0xf0] */
    c->r[0] = rd32((c->r[0] * 4u + 0xabfc24u));  /* 005cf956 MOV EAX,dword ptr [EAX*0x4 + 0xabfc24] */
    {   /* 005cf95d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf95fu; recomp_jump(c, 0x5cf975u); return; }  /* 005cf95f JE 0x5cf975 */
    c->eip = 0x5cf95fu; recomp_jump(c, 0x5cf961u); return;
}
__attribute__((noinline)) void fn_005cf961(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005cf961 MOV EAX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[1] + 0xd0u));  /* 005cf963 MOV ECX,dword ptr [ECX + 0xd0] */
    {   /* 005cf969 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf96a PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf96f CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf974u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf96fu; recomp_jump(c, 0x5cf974u); return;
}
__attribute__((noinline)) void fn_005cf974(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf974 RET */
}
__attribute__((noinline)) void fn_005cf975(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xd0u));  /* 005cf975 MOV ECX,dword ptr [ECX + 0xd0] */
    {   /* 005cf97b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005cf97d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf97e PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf983 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf988u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf983u; recomp_jump(c, 0x5cf988u); return;
}
__attribute__((noinline)) void fn_005cf988(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf988 RET */
}
__attribute__((noinline)) void fn_005cf990(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xf8u));  /* 005cf990 MOV EAX,dword ptr [ECX + 0xf8] */
    c->r[0] = rd32((c->r[0] * 4u + 0xabfc30u));  /* 005cf996 MOV EAX,dword ptr [EAX*0x4 + 0xabfc30] */
    {   /* 005cf99d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf99fu; recomp_jump(c, 0x5cf9b5u); return; }  /* 005cf99f JE 0x5cf9b5 */
    c->eip = 0x5cf99fu; recomp_jump(c, 0x5cf9a1u); return;
}
__attribute__((noinline)) void fn_005cf9a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005cf9a1 MOV EAX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[1] + 0xc0u));  /* 005cf9a3 MOV ECX,dword ptr [ECX + 0xc0] */
    {   /* 005cf9a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf9aa PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf9af CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf9b4u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf9afu; recomp_jump(c, 0x5cf9b4u); return;
}
__attribute__((noinline)) void fn_005cf9b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf9b4 RET */
}
__attribute__((noinline)) void fn_005cf9b5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xc0u));  /* 005cf9b5 MOV ECX,dword ptr [ECX + 0xc0] */
    {   /* 005cf9bb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005cf9bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf9be PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf9c3 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf9c8u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf9c3u; recomp_jump(c, 0x5cf9c8u); return;
}
__attribute__((noinline)) void fn_005cf9c8(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf9c8 RET */
}
__attribute__((noinline)) void fn_005cf9d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xf4u));  /* 005cf9d0 MOV EAX,dword ptr [ECX + 0xf4] */
    c->r[0] = rd32((c->r[0] * 4u + 0xabfc24u));  /* 005cf9d6 MOV EAX,dword ptr [EAX*0x4 + 0xabfc24] */
    {   /* 005cf9dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf9dfu; recomp_jump(c, 0x5cf9f5u); return; }  /* 005cf9df JE 0x5cf9f5 */
    c->eip = 0x5cf9dfu; recomp_jump(c, 0x5cf9e1u); return;
}
__attribute__((noinline)) void fn_005cf9e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005cf9e1 MOV EAX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[1] + 0xe4u));  /* 005cf9e3 MOV ECX,dword ptr [ECX + 0xe4] */
    {   /* 005cf9e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf9ea PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf9ef CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf9f4u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf9efu; recomp_jump(c, 0x5cf9f4u); return;
}
__attribute__((noinline)) void fn_005cf9f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf9f4 RET */
}
__attribute__((noinline)) void fn_005cf9f5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xe4u));  /* 005cf9f5 MOV ECX,dword ptr [ECX + 0xe4] */
    {   /* 005cf9fb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005cf9fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf9fe PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfa03 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfa08u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cfa03u; recomp_jump(c, 0x5cfa08u); return;
}
__attribute__((noinline)) void fn_005cfa08(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cfa08 RET */
}
__attribute__((noinline)) void fn_005cfa10(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad92c0u)) & 0xffu);  /* 005cfa10 MOV AL,byte ptr [0xad92c0] */
    {   /* 005cfa15 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfa17u; recomp_jump(c, 0x5cfa28u); return; }  /* 005cfa17 JE 0x5cfa28 */
    c->eip = 0x5cfa17u; recomp_jump(c, 0x5cfa19u); return;
}
__attribute__((noinline)) void fn_005cfa19(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad9296u)) & 0xffu);  /* 005cfa19 MOV AL,byte ptr [0xad9296] */
    {   /* 005cfa1e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfa20u; recomp_jump(c, 0x5cfa28u); return; }  /* 005cfa20 JE 0x5cfa28 */
    c->eip = 0x5cfa20u; recomp_jump(c, 0x5cfa22u); return;
}
__attribute__((noinline)) void fn_005cfa22(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 005cfa22 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cfa27 RET */
}
__attribute__((noinline)) void fn_005cfa28(X86 *RECOMP_CTX c) {
    {   /* 005cfa28 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cfa2a RET */
}
__attribute__((noinline)) void fn_005d0260(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xabfc38u);  /* 005d0260 MOV ECX,dword ptr [0xabfc38] */
    {   /* 005d0266 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5d0268u; recomp_jump(c, 0x5d02abu); return; }  /* 005d0268 JL 0x5d02ab */
    c->eip = 0x5d0268u; recomp_jump(c, 0x5d026au); return;
}
__attribute__((noinline)) void fn_005d026a(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 005d026a MOV EAX,0x1 */
    c->r[0] = shl32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 005d026f SHL EAX,CL */
    c->r[1] = (uint32_t)(rd16(0xae3bd8u));  /* 005d0271 MOVZX ECX,word ptr [0xae3bd8] */
    {   /* 005d0278 TEST ECX,EAX */
        uint32_t r_ = (c->r[1] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d027au; recomp_jump(c, 0x5d02abu); return; }  /* 005d027a JNE 0x5d02ab */
    c->eip = 0x5d027au; recomp_jump(c, 0x5d027cu); return;
}
__attribute__((noinline)) void fn_005d027c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade800u);  /* 005d027c MOV EDX,dword ptr [0xade800] */
    c->r[0] = rd32(0xadf708u);  /* 005d0282 MOV EAX,dword ptr [0xadf708] */
    {   /* 005d0287 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0289 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d028a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d028c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d028e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d028f CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0294u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d028fu; recomp_jump(c, 0x5d0294u); return;
}
__attribute__((noinline)) void fn_005d0294(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xabfc38u);  /* 005d0294 MOV ECX,dword ptr [0xabfc38] */
    c->r[2] = 0x1u;  /* 005d029a MOV EDX,0x1 */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 005d029f SHL EDX,CL */
    {   /* 005d02a1 ADD ESP,0x14 */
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
    {   /* 005d02a4 OR word ptr [0xae3bd8],DX */
        uint32_t ad_ = 0xae3bd8u;
        uint32_t r_ = (rd16(ad_) | (uint16_t)c->r[2]) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d02a4u; recomp_jump(c, 0x5d02abu); return;
}
__attribute__((noinline)) void fn_005d02ab(X86 *RECOMP_CTX c) {
    wr32(0xabfc38u, (uint32_t)(0xffffffffu));  /* 005d02ab MOV dword ptr [0xabfc38],0xffffffff */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d02b5 RET */
}
__attribute__((noinline)) void fn_005d0380(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005d0380 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005d0384 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d0386u; recomp_jump(c, 0x5d038eu); return; }  /* 005d0386 JE 0x5d038e */
    c->eip = 0x5d0386u; recomp_jump(c, 0x5d0388u); return;
}
__attribute__((noinline)) void fn_005d0388(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 005d0388 MOV EAX,dword ptr [EAX + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005d038b RET 0x4 */
}
__attribute__((noinline)) void fn_005d038e(X86 *RECOMP_CTX c) {
    {   /* 005d038e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005d0390 RET 0x4 */
}
__attribute__((noinline)) void fn_005d03a0(X86 *RECOMP_CTX c) {
    {   /* 005d03a0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d03a1 PUSH 0x3fa */
        uint32_t v_ = 0x3fau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d03a6 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d03abu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5d03a6u; recomp_jump(c, 0x5d03abu); return;
}
__attribute__((noinline)) void fn_005d03ab(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d03ab MOV EDI,EAX */
    {   /* 005d03ad ADD ESP,0x4 */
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
    {   /* 005d03b0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d03b2u; recomp_jump(c, 0x5d0416u); return; }  /* 005d03b2 JE 0x5d0416 */
    c->eip = 0x5d03b2u; recomp_jump(c, 0x5d03b4u); return;
}
__attribute__((noinline)) void fn_005d03b4(X86 *RECOMP_CTX c) {
    {   /* 005d03b4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d03b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d03b7 PUSH 0xabf078 */
        uint32_t v_ = 0xabf078u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d03bc PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d03c1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005d03c3 MOV ECX,EDI */
    {   /* 005d03c5 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d03cau);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5d03c5u; recomp_jump(c, 0x5d03cau); return;
}
__attribute__((noinline)) void fn_005d03ca(X86 *RECOMP_CTX c) {
    {   /* 005d03ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d03cb CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5d03d0u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5d03cbu; recomp_jump(c, 0x5d03d0u); return;
}
__attribute__((noinline)) void fn_005d03d0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005d03d0 MOV ESI,EAX */
    {   /* 005d03d2 ADD ESP,0x14 */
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
    {   /* 005d03d5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d03d7u; recomp_jump(c, 0x5d0415u); return; }  /* 005d03d7 JE 0x5d0415 */
    c->eip = 0x5d03d7u; recomp_jump(c, 0x5d03d9u); return;
}
__attribute__((noinline)) void fn_005d03d9(X86 *RECOMP_CTX c) {
    {   /* 005d03d9 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d03de PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005d03e3 MOV ECX,EDI */
    {   /* 005d03e5 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d03eau);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d03e5u; recomp_jump(c, 0x5d03eau); return;
}
__attribute__((noinline)) void fn_005d03ea(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d03ea MOV ECX,ESI */
    {   /* 005d03ec CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d03f1u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5d03ecu; recomp_jump(c, 0x5d03f1u); return;
}
__attribute__((noinline)) void fn_005d03f1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad5208u)) & 0xffu);  /* 005d03f1 MOV AL,byte ptr [0xad5208] */
    {   /* 005d03f6 CMP AL,byte ptr [ESI + 0x114] */
        uint32_t a_ = (uint8_t)c->r[0], b_ = rd8((c->r[6] + 0x114u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d03fcu; recomp_jump(c, 0x5d0405u); return; }  /* 005d03fc JE 0x5d0405 */
    c->eip = 0x5d03fcu; recomp_jump(c, 0x5d03feu); return;
}
__attribute__((noinline)) void fn_005d03fe(X86 *RECOMP_CTX c) {
    wr8(0xae3bd4u, (uint8_t)(0x1u));  /* 005d03fe MOV byte ptr [0xae3bd4],0x1 */
    c->eip = 0x5d03feu; recomp_jump(c, 0x5d0405u); return;
}
__attribute__((noinline)) void fn_005d0405(X86 *RECOMP_CTX c) {
    {   /* 005d0405 CMP dword ptr [0xb4f240],0x5 */
        uint32_t ad_ = 0xb4f240u;
        uint32_t a_ = rd32(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5d040cu; recomp_jump(c, 0x5d0415u); return; }  /* 005d040c JGE 0x5d0415 */
    c->eip = 0x5d040cu; recomp_jump(c, 0x5d040eu); return;
}
__attribute__((noinline)) void fn_005d040e(X86 *RECOMP_CTX c) {
    wr8(0xad92b8u, (uint8_t)(0x0u));  /* 005d040e MOV byte ptr [0xad92b8],0x0 */
    c->eip = 0x5d040eu; recomp_jump(c, 0x5d0415u); return;
}
__attribute__((noinline)) void fn_005d0415(X86 *RECOMP_CTX c) {
    {   /* 005d0415 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5d0415u; recomp_jump(c, 0x5d0416u); return;
}
__attribute__((noinline)) void fn_005d0416(X86 *RECOMP_CTX c) {
    {   /* 005d0416 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d0417 RET */
}
__attribute__((noinline)) void fn_005d0d6f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x110u));  /* 005d0d6f MOV EDI,dword ptr [ESI + 0x110] */
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 005d0d75 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32(0xab3104u);  /* 005d0d78 MOV EAX,dword ptr [0xab3104] */
    {   /* 005d0d7d ADD EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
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
    {   /* 005d0d80 CMP ECX,EAX */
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
    c->r[3] = 0x1u;  /* 005d0d82 MOV EBX,0x1 */
    if (!c->eflags_zf) { c->eip = 0x5d0d87u; recomp_jump(c, 0x5d0d94u); return; }  /* 005d0d87 JNE 0x5d0d94 */
    c->eip = 0x5d0d87u; recomp_jump(c, 0x5d0d89u); return;
}
__attribute__((noinline)) void fn_005d0d89(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 005d0d89 MOV EDX,dword ptr [EDI + 0x4] */
    {   /* 005d0d8c CMP EDX,dword ptr [0xab3108] */
        uint32_t a_ = c->r[2], b_ = rd32(0xab3108u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d0d92u; recomp_jump(c, 0x5d0dacu); return; }  /* 005d0d92 JE 0x5d0dac */
    c->eip = 0x5d0d92u; recomp_jump(c, 0x5d0d94u); return;
}
__attribute__((noinline)) void fn_005d0d94(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade800u);  /* 005d0d94 MOV EAX,dword ptr [0xade800] */
    c->r[1] = rd32(0xade900u);  /* 005d0d99 MOV ECX,dword ptr [0xade900] */
    {   /* 005d0d9f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0da0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0da1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0da2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0da3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0da4 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0da9u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d0da4u; recomp_jump(c, 0x5d0da9u); return;
}
__attribute__((noinline)) void fn_005d0da9(X86 *RECOMP_CTX c) {
    {   /* 005d0da9 ADD ESP,0x14 */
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
    c->eip = 0x5d0da9u; recomp_jump(c, 0x5d0dacu); return;
}
__attribute__((noinline)) void fn_005d0dac(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 005d0dac MOV EDX,dword ptr [EDI + 0x4] */
    c->r[0] = rd32(c->r[7]);  /* 005d0daf MOV EAX,dword ptr [EDI] */
    {   /* 005d0db1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0db2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0db3 CALL 0x490ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0db8u);
        recomp_call(c, 0x490ab0u);
    }
    c->eip = 0x5d0db3u; recomp_jump(c, 0x5d0db8u); return;
}
__attribute__((noinline)) void fn_005d0db8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xad93a0u)) & 0xffu);  /* 005d0db8 MOV CL,byte ptr [0xad93a0] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xad9444u)) & 0xffu);  /* 005d0dbe MOV DL,byte ptr [0xad9444] */
    c->r[0] = rd32((c->r[6] + 0xecu));  /* 005d0dc4 MOV EAX,dword ptr [ESI + 0xec] */
    {   /* 005d0dca ADD ESP,0x8 */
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
    {   /* 005d0dcd NEG CL */
        uint32_t b_ = (uint8_t)c->r[1], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = 0x2u;  /* 005d0dcf MOV EDI,0x2 */
    wr32(0xae69f4u, (uint32_t)(c->r[0]));  /* 005d0dd4 MOV dword ptr [0xae69f4],EAX */
    wr32(0xad9548u, (uint32_t)(c->r[0]));  /* 005d0dd9 MOV dword ptr [0xad9548],EAX */
    {   /* 005d0dde SBB ECX,ECX */
        uint32_t a_ = c->r[1], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d0de0 AND ECX,EDI */
        uint32_t r_ = (c->r[1] & c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d0de2 NEG DL */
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
    {   /* 005d0de4 SBB EDX,EDX */
        uint32_t a_ = c->r[2], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d0de6 AND EDX,0x8 */
        uint32_t r_ = (c->r[2] & 0x8u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d0de9 OR ECX,EDX */
        uint32_t r_ = (c->r[1] | c->r[2]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d0deb SETNE AL */
    wr8(0xad95dcu, (uint8_t)((uint8_t)c->r[0]));  /* 005d0dee MOV byte ptr [0xad95dc],AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad93fcu)) & 0xffu);  /* 005d0df3 MOV AL,byte ptr [0xad93fc] */
    {   /* 005d0df8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xad1f80u, (uint32_t)(c->r[1]));  /* 005d0dfa MOV dword ptr [0xad1f80],ECX */
    if (c->eflags_zf) { c->eip = 0x5d0e00u; recomp_jump(c, 0x5d0e1au); return; }  /* 005d0e00 JE 0x5d0e1a */
    c->eip = 0x5d0e00u; recomp_jump(c, 0x5d0e02u); return;
}
__attribute__((noinline)) void fn_005d0e02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51b0u);  /* 005d0e02 MOV ECX,dword ptr [0xad51b0] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 005d0e08 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 005d0e0b CALL 0x47b6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0e10u);
        recomp_call(c, 0x47b6a0u);
    }
    c->eip = 0x5d0e0bu; recomp_jump(c, 0x5d0e10u); return;
}
__attribute__((noinline)) void fn_005d0e10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f234u);  /* 005d0e10 MOV EAX,dword ptr [0xb4f234] */
    {   /* 005d0e15 OR EAX,0x20 */
        uint32_t r_ = (c->r[0] | 0x20u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d0e18u; recomp_jump(c, 0x5d0e39u); return;  /* 005d0e18 JMP 0x5d0e39 */
}
__attribute__((noinline)) void fn_005d0e1a(X86 *RECOMP_CTX c) {
    {   /* 005d0e1a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0e1b CALL 0x43b940 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0e20u);
        recomp_call(c, 0x43b940u);
    }
    c->eip = 0x5d0e1bu; recomp_jump(c, 0x5d0e20u); return;
}
__attribute__((noinline)) void fn_005d0e20(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51b0u);  /* 005d0e20 MOV EDX,dword ptr [0xad51b0] */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 005d0e26 MOV ECX,dword ptr [EDX + 0x8] */
    {   /* 005d0e29 ADD ESP,0x4 */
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
    {   /* 005d0e2c CALL 0x47b3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0e31u);
        recomp_call(c, 0x47b3f0u);
    }
    c->eip = 0x5d0e2cu; recomp_jump(c, 0x5d0e31u); return;
}
__attribute__((noinline)) void fn_005d0e31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f234u);  /* 005d0e31 MOV EAX,dword ptr [0xb4f234] */
    {   /* 005d0e36 AND EAX,0xffffffdf */
        uint32_t r_ = (c->r[0] & 0xffffffdfu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d0e36u; recomp_jump(c, 0x5d0e39u); return;
}
__attribute__((noinline)) void fn_005d0e39(X86 *RECOMP_CTX c) {
    wr32(0xb4f234u, (uint32_t)(c->r[0]));  /* 005d0e39 MOV dword ptr [0xb4f234],EAX */
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005d0e3e MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005d0e41 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0e46 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0e4bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5d0e46u; recomp_jump(c, 0x5d0e4bu); return;
}
__attribute__((noinline)) void fn_005d0e4b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c4cu));  /* 005d0e4b FLD float ptr [0xae3c4c] */
    {   /* 005d0e51 FSUB float ptr [0xae3c54] */
        double v_ = (double)rdf32(0xae3c54u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005d0e57 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d0e59 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005d0e5f FADD float ptr [0xae3c54] */
        double v_ = (double)rdf32(0xae3c54u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005d0e65 FSTP float ptr [0xad9b90] */
        wrf32(0xad9b90u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d0e6b CALL 0x553940 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0e70u);
        recomp_call(c, 0x553940u);
    }
    c->eip = 0x5d0e6bu; recomp_jump(c, 0x5d0e70u); return;
}
__attribute__((noinline)) void fn_005d0e70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 005d0e70 MOV ECX,dword ptr [ESI + 0x5c] */
    {   /* 005d0e73 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0e78 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0e7du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5d0e78u; recomp_jump(c, 0x5d0e7du); return;
}
__attribute__((noinline)) void fn_005d0e7d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c5cu));  /* 005d0e7d FLD float ptr [0xae3c5c] */
    {   /* 005d0e83 FSUB float ptr [0xae3bf8] */
        double v_ = (double)rdf32(0xae3bf8u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005d0e89 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0e8e FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d0e90 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005d0e96 FADD float ptr [0xae3bf8] */
        double v_ = (double)rdf32(0xae3bf8u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005d0e9c FSTP float ptr [0xad9bbc] */
        wrf32(0xad9bbcu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 005d0ea2 MOV ECX,dword ptr [ESI + 0x64] */
    {   /* 005d0ea5 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0eaau);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5d0ea5u; recomp_jump(c, 0x5d0eaau); return;
}
__attribute__((noinline)) void fn_005d0eaa(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3ce4u));  /* 005d0eaa FLD float ptr [0xae3ce4] */
    {   /* 005d0eb0 FSUB float ptr [0xae3cb4] */
        double v_ = (double)rdf32(0xae3cb4u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005d0eb6 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0ebb FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d0ebd FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005d0ec3 FADD float ptr [0xae3cb4] */
        double v_ = (double)rdf32(0xae3cb4u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005d0ec9 FSTP float ptr [0xad9b88] */
        wrf32(0xad9b88u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x6cu));  /* 005d0ecf MOV ECX,dword ptr [ESI + 0x6c] */
    {   /* 005d0ed2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0ed7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5d0ed2u; recomp_jump(c, 0x5d0ed7u); return;
}
__attribute__((noinline)) void fn_005d0ed7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3ca4u));  /* 005d0ed7 FLD float ptr [0xae3ca4] */
    {   /* 005d0edd FSUB float ptr [0xae3c00] */
        double v_ = (double)rdf32(0xae3c00u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005d0ee3 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0ee8 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d0eea FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005d0ef0 FADD float ptr [0xae3c00] */
        double v_ = (double)rdf32(0xae3c00u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005d0ef6 FSTP float ptr [0xad9bcc] */
        wrf32(0xad9bccu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 005d0efc MOV ECX,dword ptr [ESI + 0x7c] */
    {   /* 005d0eff CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0f04u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5d0effu; recomp_jump(c, 0x5d0f04u); return;
}
__attribute__((noinline)) void fn_005d0f04(X86 *RECOMP_CTX c) {
    {   /* 005d0f04 FMUL float ptr [0xa2a574] */
        double v_ = (double)rdf32(0xa2a574u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005d0f0a FADD float ptr [0xa28ec0] */
        double v_ = (double)rdf32(0xa28ec0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wrf32(0xadb5e4u, fto_float(c, ST(c, 0)));  /* 005d0f10 FST float ptr [0xadb5e4] */
    {   /* 005d0f16 FCOMP float ptr [0xa0397c] */
        fcom(c, ST(c, 0), (double)rdf32(0xa0397cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005d0f1c FNSTSW AX */
    {   /* 005d0f1e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5d0f21u; recomp_jump(c, 0x5d0f3eu); return; }  /* 005d0f21 JP 0x5d0f3e */
    c->eip = 0x5d0f21u; recomp_jump(c, 0x5d0f23u); return;
}
__attribute__((noinline)) void fn_005d0f23(X86 *RECOMP_CTX c) {
    wr32(0xadb5e4u, (uint32_t)(0x0u));  /* 005d0f23 MOV dword ptr [0xadb5e4],0x0 */
    wr32(0xadb630u, (uint32_t)(0x0u));  /* 005d0f2d MOV dword ptr [0xadb630],0x0 */
    {   /* 005d0f37 CALL 0x8633b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0f3cu);
        recomp_call(c, 0x8633b0u);
    }
    c->eip = 0x5d0f37u; recomp_jump(c, 0x5d0f3cu); return;
}
__attribute__((noinline)) void fn_005d0f3c(X86 *RECOMP_CTX c) {
    c->eip = 0x5d0f3cu; recomp_jump(c, 0x5d0f67u); return;  /* 005d0f3c JMP 0x5d0f67 */
}
__attribute__((noinline)) void fn_005d0f3e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadb5e4u));  /* 005d0f3e FLD float ptr [0xadb5e4] */
    {   /* 005d0f44 FSUB float ptr [0x9eb6b8] */
        double v_ = (double)rdf32(0x9eb6b8u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wrf32(0xadb630u, fto_float(c, ST(c, 0)));  /* 005d0f4a FST float ptr [0xadb630] */
    {   /* 005d0f50 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005d0f56 FNSTSW AX */
    {   /* 005d0f58 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5d0f5bu; recomp_jump(c, 0x5d0f67u); return; }  /* 005d0f5b JP 0x5d0f67 */
    c->eip = 0x5d0f5bu; recomp_jump(c, 0x5d0f5du); return;
}
__attribute__((noinline)) void fn_005d0f5d(X86 *RECOMP_CTX c) {
    wr32(0xadb630u, (uint32_t)(0x0u));  /* 005d0f5d MOV dword ptr [0xadb630],0x0 */
    c->eip = 0x5d0f5du; recomp_jump(c, 0x5d0f67u); return;
}
__attribute__((noinline)) void fn_005d0f67(X86 *RECOMP_CTX c) {
    {   /* 005d0f67 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0f68 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0f69 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0f6a CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0f6fu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5d0f6au; recomp_jump(c, 0x5d0f6fu); return;
}
__attribute__((noinline)) void fn_005d0f6f(X86 *RECOMP_CTX c) {
    {   /* 005d0f6f ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 005d0f72 MOV ECX,EAX */
    {   /* 005d0f74 CALL 0x5708a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0f79u);
        recomp_call(c, 0x5708a0u);
    }
    c->eip = 0x5d0f74u; recomp_jump(c, 0x5d0f79u); return;
}
__attribute__((noinline)) void fn_005d0f79(X86 *RECOMP_CTX c) {
    {   /* 005d0f79 CMP EAX,0x414 */
        uint32_t a_ = c->r[0], b_ = 0x414u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d0f7eu; recomp_jump(c, 0x5d0f8cu); return; }  /* 005d0f7e JE 0x5d0f8c */
    c->eip = 0x5d0f7eu; recomp_jump(c, 0x5d0f80u); return;
}
__attribute__((noinline)) void fn_005d0f80(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005d0f80 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005d0f86 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0f87 CALL 0x6545d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0f8cu);
        recomp_call(c, 0x6545d0u);
    }
    c->eip = 0x5d0f87u; recomp_jump(c, 0x5d0f8cu); return;
}
__attribute__((noinline)) void fn_005d0f8c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xacu));  /* 005d0f8c MOV ECX,dword ptr [ESI + 0xac] */
    {   /* 005d0f92 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0f97 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0f9cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5d0f97u; recomp_jump(c, 0x5d0f9cu); return;
}
__attribute__((noinline)) void fn_005d0f9c(X86 *RECOMP_CTX c) {
    {   /* 005d0f9c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0fa1u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5d0f9cu; recomp_jump(c, 0x5d0fa1u); return;
}
__attribute__((noinline)) void fn_005d0fa1(X86 *RECOMP_CTX c) {
    wr32(0xad9530u, (uint32_t)(c->r[0]));  /* 005d0fa1 MOV dword ptr [0xad9530],EAX */
    c->r[1] = rd32((c->r[6] + 0xa4u));  /* 005d0fa6 MOV ECX,dword ptr [ESI + 0xa4] */
    {   /* 005d0fac PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0fb1 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0fb6u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5d0fb1u; recomp_jump(c, 0x5d0fb6u); return;
}
__attribute__((noinline)) void fn_005d0fb6(X86 *RECOMP_CTX c) {
    {   /* 005d0fb6 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0fbbu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5d0fb6u; recomp_jump(c, 0x5d0fbbu); return;
}
__attribute__((noinline)) void fn_005d0fbb(X86 *RECOMP_CTX c) {
    wr32(0xad92a0u, (uint32_t)(c->r[0]));  /* 005d0fbb MOV dword ptr [0xad92a0],EAX */
    c->r[1] = rd32((c->r[6] + 0xb4u));  /* 005d0fc0 MOV ECX,dword ptr [ESI + 0xb4] */
    {   /* 005d0fc6 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0fcb CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0fd0u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5d0fcbu; recomp_jump(c, 0x5d0fd0u); return;
}
__attribute__((noinline)) void fn_005d0fd0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c64u));  /* 005d0fd0 FLD float ptr [0xae3c64] */
    {   /* 005d0fd6 FSUB float ptr [0xae3cdc] */
        double v_ = (double)rdf32(0xae3cdcu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005d0fdc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0fdd FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d0fdf FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005d0fe5 FADD float ptr [0xae3cdc] */
        double v_ = (double)rdf32(0xae3cdcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005d0feb FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d0fee CALL 0x490b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0ff3u);
        recomp_call(c, 0x490b90u);
    }
    c->eip = 0x5d0feeu; recomp_jump(c, 0x5d0ff3u); return;
}
__attribute__((noinline)) void fn_005d0ff3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 005d0ff3 MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 005d0ff9 ADD ESP,0x4 */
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
    {   /* 005d0ffc PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1001 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1006u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5d1001u; recomp_jump(c, 0x5d1006u); return;
}
__attribute__((noinline)) void fn_005d1006(X86 *RECOMP_CTX c) {
    {   /* 005d1006 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005d100c FSTP float ptr [0xad5544] */
        wrf32(0xad5544u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d1012 CMP dword ptr [ESI + 0xf0],EBP */
        uint32_t ad_ = (c->r[6] + 0xf0u);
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
    if (!c->eflags_zf) { c->eip = 0x5d1018u; recomp_jump(c, 0x5d1022u); return; }  /* 005d1018 JNE 0x5d1022 */
    c->eip = 0x5d1018u; recomp_jump(c, 0x5d101au); return;
}
__attribute__((noinline)) void fn_005d101a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 005d101a FLD float ptr [0xa60f94] */
    c->eip = 0x5d1020u; recomp_jump(c, 0x5d1028u); return;  /* 005d1020 JMP 0x5d1028 */
}
__attribute__((noinline)) void fn_005d1022(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9edc00u));  /* 005d1022 FLD float ptr [0x9edc00] */
    c->eip = 0x5d1022u; recomp_jump(c, 0x5d1028u); return;
}
__attribute__((noinline)) void fn_005d1028(X86 *RECOMP_CTX c) {
    {   /* 005d1028 FSTP float ptr [0xadb1d8] */
        wrf32(0xadb1d8u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[6] + 0xf0u));  /* 005d102e MOV EDX,dword ptr [ESI + 0xf0] */
    {   /* 005d1034 CMP EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d1036 SETE AL */
    wr8(0xad9550u, (uint8_t)((uint8_t)c->r[0]));  /* 005d1039 MOV byte ptr [0xad9550],AL */
    c->r[0] = rd32((c->r[6] + 0xf4u));  /* 005d103e MOV EAX,dword ptr [ESI + 0xf4] */
    {   /* 005d1044 CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x5d1046u; recomp_jump(c, 0x5d1051u); return; }  /* 005d1046 JNE 0x5d1051 */
    c->eip = 0x5d1046u; recomp_jump(c, 0x5d1048u); return;
}
__attribute__((noinline)) void fn_005d1048(X86 *RECOMP_CTX c) {
    wr32(0xad9558u, (uint32_t)(c->r[7]));  /* 005d1048 MOV dword ptr [0xad9558],EDI */
    {   /* 005d104e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5d104fu; recomp_jump(c, 0x5d1065u); return;  /* 005d104f JMP 0x5d1065 */
}
__attribute__((noinline)) void fn_005d1051(X86 *RECOMP_CTX c) {
    {   /* 005d1051 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5d1053u; recomp_jump(c, 0x5d105eu); return; }  /* 005d1053 JNE 0x5d105e */
    c->eip = 0x5d1053u; recomp_jump(c, 0x5d1055u); return;
}
__attribute__((noinline)) void fn_005d1055(X86 *RECOMP_CTX c) {
    wr32(0xad9558u, (uint32_t)(c->r[3]));  /* 005d1055 MOV dword ptr [0xad9558],EBX */
    {   /* 005d105b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5d105cu; recomp_jump(c, 0x5d1065u); return;  /* 005d105c JMP 0x5d1065 */
}
__attribute__((noinline)) void fn_005d105e(X86 *RECOMP_CTX c) {
    wr32(0xad9558u, (uint32_t)(c->r[5]));  /* 005d105e MOV dword ptr [0xad9558],EBP */
    {   /* 005d1064 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5d1064u; recomp_jump(c, 0x5d1065u); return;
}
__attribute__((noinline)) void fn_005d1065(X86 *RECOMP_CTX c) {
    {   /* 005d1065 CALL 0x490600 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d106au);
        recomp_call(c, 0x490600u);
    }
    c->eip = 0x5d1065u; recomp_jump(c, 0x5d106au); return;
}
__attribute__((noinline)) void fn_005d106a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xf8u));  /* 005d106a MOV EDI,dword ptr [ESI + 0xf8] */
    c->r[2] = rd32(0xad51b0u);  /* 005d1070 MOV EDX,dword ptr [0xad51b0] */
    {   /* 005d1076 ADD ESP,0x4 */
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
    {   /* 005d1079 CMP EDI,EBX */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d107b SETE CL */
    wr8(0xad97acu, (uint8_t)((uint8_t)c->r[1]));  /* 005d107e MOV byte ptr [0xad97ac],CL */
    c->r[1] = rd32((c->r[2] + 0x54u));  /* 005d1084 MOV ECX,dword ptr [EDX + 0x54] */
    {   /* 005d1087 CALL 0x492e80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d108cu);
        recomp_call(c, 0x492e80u);
    }
    c->eip = 0x5d1087u; recomp_jump(c, 0x5d108cu); return;
}
__attribute__((noinline)) void fn_005d108c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f39eu)) & 0xffu);  /* 005d108c MOV AL,byte ptr [0xb4f39e] */
    wr8(0xad9388u, (uint8_t)((uint8_t)c->r[0]));  /* 005d1091 MOV byte ptr [0xad9388],AL */
    c->r[1] = rd32((c->r[6] + 0xfcu));  /* 005d1096 MOV ECX,dword ptr [ESI + 0xfc] */
    {   /* 005d109c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d109d CALL 0x490c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d10a2u);
        recomp_call(c, 0x490c30u);
    }
    c->eip = 0x5d109du; recomp_jump(c, 0x5d10a2u); return;
}
__attribute__((noinline)) void fn_005d10a2(X86 *RECOMP_CTX c) {
    {   /* 005d10a2 ADD ESP,0x4 */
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
    {   /* 005d10a5 CALL 0x5d03a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d10aau);
        recomp_call(c, 0x5d03a0u);
    }
    c->eip = 0x5d10a5u; recomp_jump(c, 0x5d10aau); return;
}
__attribute__((noinline)) void fn_005d10aa(X86 *RECOMP_CTX c) {
    {   /* 005d10aa CALL 0x5aedb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d10afu);
        recomp_call(c, 0x5aedb0u);
    }
    c->eip = 0x5d10aau; recomp_jump(c, 0x5d10afu); return;
}
__attribute__((noinline)) void fn_005d10af(X86 *RECOMP_CTX c) {
    {   /* 005d10af POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d10b0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d10b1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d10b2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005d10b3 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005d10b7 MOV dword ptr FS:[0x0],ECX */
    {   /* 005d10be ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d10c1 RET 0x8 */
}
__attribute__((noinline)) void fn_005d10c4(X86 *RECOMP_CTX c) {
    {   /* 005d10c4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d10c5 MOV ECX,ESI */
    {   /* 005d10c7 CALL 0x5cf8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d10ccu);
        recomp_call(c, 0x5cf8f0u);
    }
    c->eip = 0x5d10c7u; recomp_jump(c, 0x5d10ccu); return;
}
__attribute__((noinline)) void fn_005d10cc(X86 *RECOMP_CTX c) {
    {   /* 005d10cc CMP EAX,0x7 */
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
    c->r[0] = rd32((c->r[6] + 0x110u));  /* 005d10cf MOV EAX,dword ptr [ESI + 0x110] */
    if (!c->eflags_zf) { c->eip = 0x5d10d5u; recomp_jump(c, 0x5d10f9u); return; }  /* 005d10d5 JNE 0x5d10f9 */
    c->eip = 0x5d10d5u; recomp_jump(c, 0x5d10d7u); return;
}
__attribute__((noinline)) void fn_005d10d7(X86 *RECOMP_CTX c) {
    {   /* 005d10d7 CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d10d9u; recomp_jump(c, 0x5d10dfu); return; }  /* 005d10d9 JE 0x5d10df */
    c->eip = 0x5d10d9u; recomp_jump(c, 0x5d10dbu); return;
}
__attribute__((noinline)) void fn_005d10db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005d10db MOV EAX,dword ptr [EAX] */
    c->eip = 0x5d10ddu; recomp_jump(c, 0x5d10e1u); return;  /* 005d10dd JMP 0x5d10e1 */
}
__attribute__((noinline)) void fn_005d10df(X86 *RECOMP_CTX c) {
    {   /* 005d10df XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d10dfu; recomp_jump(c, 0x5d10e1u); return;
}
__attribute__((noinline)) void fn_005d10e1(X86 *RECOMP_CTX c) {
    {   /* 005d10e1 CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x110u), (uint32_t)(c->r[0]));  /* 005d10e3 MOV dword ptr [ESI + 0x110],EAX */
    if (!c->eflags_zf) { c->eip = 0x5d10e9u; recomp_jump(c, 0x5d111bu); return; }  /* 005d10e9 JNE 0x5d111b */
    c->eip = 0x5d10e9u; recomp_jump(c, 0x5d10ebu); return;
}
__attribute__((noinline)) void fn_005d10eb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x104u));  /* 005d10eb MOV EDX,dword ptr [ESI + 0x104] */
    wr32((c->r[6] + 0x110u), (uint32_t)(c->r[2]));  /* 005d10f1 MOV dword ptr [ESI + 0x110],EDX */
    c->eip = 0x5d10f7u; recomp_jump(c, 0x5d111bu); return;  /* 005d10f7 JMP 0x5d111b */
}
__attribute__((noinline)) void fn_005d10f9(X86 *RECOMP_CTX c) {
    {   /* 005d10f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x100u);  /* 005d10fa LEA ECX,dword ptr [ESI + 0x100] */
    {   /* 005d1100 CALL 0x5d0380 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1105u);
        recomp_call(c, 0x5d0380u);
    }
    c->eip = 0x5d1100u; recomp_jump(c, 0x5d1105u); return;
}
__attribute__((noinline)) void fn_005d1105(X86 *RECOMP_CTX c) {
    {   /* 005d1105 CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x110u), (uint32_t)(c->r[0]));  /* 005d1107 MOV dword ptr [ESI + 0x110],EAX */
    if (!c->eflags_zf) { c->eip = 0x5d110du; recomp_jump(c, 0x5d111bu); return; }  /* 005d110d JNE 0x5d111b */
    c->eip = 0x5d110du; recomp_jump(c, 0x5d110fu); return;
}
__attribute__((noinline)) void fn_005d110f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x108u));  /* 005d110f MOV ECX,dword ptr [ESI + 0x108] */
    wr32((c->r[6] + 0x110u), (uint32_t)(c->r[1]));  /* 005d1115 MOV dword ptr [ESI + 0x110],ECX */
    c->eip = 0x5d1115u; recomp_jump(c, 0x5d111bu); return;
}
__attribute__((noinline)) void fn_005d111b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d111b MOV ECX,ESI */
    {   /* 005d111d CALL 0x5d06b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1122u);
        recomp_call(c, 0x5d06b0u);
    }
    c->eip = 0x5d111du; recomp_jump(c, 0x5d1122u); return;
}
__attribute__((noinline)) void fn_005d1122(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x110u));  /* 005d1122 MOV EAX,dword ptr [ESI + 0x110] */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 005d1128 MOV EDX,dword ptr [EAX + 0xc] */
    {   /* 005d112b ADD EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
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
    c->r[0] = rd32(c->r[0]);  /* 005d112e MOV EAX,dword ptr [EAX] */
    {   /* 005d1130 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 005d1132 SHL EDX,0x2 */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 005d1135 LEA EAX,dword ptr [EAX + EAX*0x2] */
    {   /* 005d1138 CMP EAX,EDX */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | ((((!c->eflags_cf && !c->eflags_zf)) ? 1u : 0u) & 0xffu);  /* 005d113a SETA CL */
    {   /* 005d113d INC ECX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 005d113e MOV dword ptr [ESP + 0x28],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x28u)));  /* 005d1142 FILD dword ptr [ESP + 0x28] */
    {   /* 005d1146 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005d1147 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005d114a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d114d PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1152 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1157u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d1152u; recomp_jump(c, 0x5d1157u); return;
}
__attribute__((noinline)) void fn_005d1157(X86 *RECOMP_CTX c) {
    {   /* 005d1157 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d1158 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d1159 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d115a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005d115b MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005d115f MOV dword ptr FS:[0x0],ECX */
    {   /* 005d1166 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d1169 RET 0x8 */
}
__attribute__((noinline)) void fn_005d116c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xfcu));  /* 005d116c MOV EAX,dword ptr [ESI + 0xfc] */
    {   /* 005d1172 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d1174 OR EBP,0xffffffff */
        uint32_t r_ = (c->r[5] | 0xffffffffu) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d1177 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5d1179u; recomp_jump(c, 0x5d1226u); return; }  /* 005d1179 JNE 0x5d1226 */
    c->eip = 0x5d1179u; recomp_jump(c, 0x5d117fu); return;
}
__attribute__((noinline)) void fn_005d117f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad94e4u)) & 0xffu);  /* 005d117f MOV AL,byte ptr [0xad94e4] */
    {   /* 005d1184 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d1186u; recomp_jump(c, 0x5d1226u); return; }  /* 005d1186 JE 0x5d1226 */
    c->eip = 0x5d1186u; recomp_jump(c, 0x5d118cu); return;
}
__attribute__((noinline)) void fn_005d118c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xbcu));  /* 005d118c MOV EAX,dword ptr [ESI + 0xbc] */
    c->r[2] = rd32(c->r[6]);  /* 005d1192 MOV EDX,dword ptr [ESI] */
    {   /* 005d1194 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1195 PUSH 0x26 */
        uint32_t v_ = 0x26u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d1197 MOV ECX,ESI */
    wr8((c->r[6] + 0x115u), (uint8_t)((uint8_t)c->r[3]));  /* 005d1199 MOV byte ptr [ESI + 0x115],BL */
    {   /* 005d119f CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5d11a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d119fu; recomp_jump(c, 0x5d11a2u); return;
}
__attribute__((noinline)) void fn_005d11a2(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x115u), (uint8_t)(0x1u));  /* 005d11a2 MOV byte ptr [ESI + 0x115],0x1 */
    {   /* 005d11a9 TEST byte ptr [0xae3bd8],0x40 */
        uint32_t r_ = (rd8(0xae3bd8u) & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d11b0u; recomp_jump(c, 0x5d1226u); return; }  /* 005d11b0 JNE 0x5d1226 */
    c->eip = 0x5d11b0u; recomp_jump(c, 0x5d11b2u); return;
}
__attribute__((noinline)) void fn_005d11b2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 005d11b2 MOV dword ptr [ESP + 0x10],EBX */
    wr16((c->r[4] + 0x14u), (uint16_t)((uint16_t)c->r[3]));  /* 005d11b6 MOV word ptr [ESP + 0x14],BX */
    wr16((c->r[4] + 0x16u), (uint16_t)((uint16_t)c->r[3]));  /* 005d11bb MOV word ptr [ESP + 0x16],BX */
    c->r[1] = rd32(0xae3c9cu);  /* 005d11c0 MOV ECX,dword ptr [0xae3c9c] */
    c->r[2] = rd32(0xae3bdcu);  /* 005d11c6 MOV EDX,dword ptr [0xae3bdc] */
    c->r[0] = rd32(0xae3c6cu);  /* 005d11cc MOV EAX,dword ptr [0xae3c6c] */
    {   /* 005d11d1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xae3c20u);  /* 005d11d2 MOV ECX,dword ptr [0xae3c20] */
    {   /* 005d11d8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d11d9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d11da PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 005d11db LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 005d11df PUSH 0xa2a564 */
        uint32_t v_ = 0xa2a564u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d11e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[3]));  /* 005d11e5 MOV dword ptr [ESP + 0x38],EBX */
    {   /* 005d11e9 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d11eeu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5d11e9u; recomp_jump(c, 0x5d11eeu); return;
}
__attribute__((noinline)) void fn_005d11ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade800u);  /* 005d11ee MOV EAX,dword ptr [0xade800] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005d11f3 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005d11f7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d11f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d11f9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d11fa PUSH 0x5d0260 */
        uint32_t v_ = 0x5d0260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d11ff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1200 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1205u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d1200u; recomp_jump(c, 0x5d1205u); return;
}
__attribute__((noinline)) void fn_005d1205(X86 *RECOMP_CTX c) {
    {   /* 005d1205 OR byte ptr [0xae3bd8],0x40 */
        uint32_t ad_ = 0xae3bd8u;
        uint32_t r_ = (rd8(ad_) | 0x40u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d120c ADD ESP,0x2c */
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
    c->r[1] = (c->r[4] + 0x10u);  /* 005d120f LEA ECX,dword ptr [ESP + 0x10] */
    wr32(0xabfc38u, (uint32_t)(0x4u));  /* 005d1213 MOV dword ptr [0xabfc38],0x4 */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 005d121d MOV dword ptr [ESP + 0x20],EBP */
    {   /* 005d1221 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1226u);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x5d1221u; recomp_jump(c, 0x5d1226u); return;
}
__attribute__((noinline)) void fn_005d1226(X86 *RECOMP_CTX c) {
    {   /* 005d1226 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d1227 MOV ECX,ESI */
    {   /* 005d1229 CALL 0x5cf8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d122eu);
        recomp_call(c, 0x5cf8f0u);
    }
    c->eip = 0x5d1229u; recomp_jump(c, 0x5d122eu); return;
}
__attribute__((noinline)) void fn_005d122e(X86 *RECOMP_CTX c) {
    {   /* 005d122e CMP EAX,0x2c */
        uint32_t a_ = c->r[0], b_ = 0x2cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = 0x10u;  /* 005d1231 MOV EBX,0x10 */
    if (!c->eflags_zf) { c->eip = 0x5d1236u; recomp_jump(c, 0x5d1275u); return; }  /* 005d1236 JNE 0x5d1275 */
    c->eip = 0x5d1236u; recomp_jump(c, 0x5d1238u); return;
}
__attribute__((noinline)) void fn_005d1238(X86 *RECOMP_CTX c) {
    c->eip = 0x5d1238u; recomp_jump(c, 0x5d1240u); return;  /* 005d1238 JMP 0x5d1240 */
}
__attribute__((noinline)) void fn_005d1240(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xfcu));  /* 005d1240 MOV EAX,dword ptr [ESI + 0xfc] */
    {   /* 005d1246 DEC EAX */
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
    wr32((c->r[6] + 0xfcu), (uint32_t)(c->r[0]));  /* 005d1247 MOV dword ptr [ESI + 0xfc],EAX */
    if (!c->eflags_sf) { c->eip = 0x5d124du; recomp_jump(c, 0x5d1257u); return; }  /* 005d124d JNS 0x5d1257 */
    c->eip = 0x5d124du; recomp_jump(c, 0x5d124fu); return;
}
__attribute__((noinline)) void fn_005d124f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xfcu), (uint32_t)(c->r[3]));  /* 005d124f MOV dword ptr [ESI + 0xfc],EBX */
    c->eip = 0x5d1255u; recomp_jump(c, 0x5d1260u); return;  /* 005d1255 JMP 0x5d1260 */
}
__attribute__((noinline)) void fn_005d1257(X86 *RECOMP_CTX c) {
    {   /* 005d1257 CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x5d125au; recomp_jump(c, 0x5d12b9u); return; }  /* 005d125a JE 0x5d12b9 */
    c->eip = 0x5d125au; recomp_jump(c, 0x5d125cu); return;
}
__attribute__((noinline)) void fn_005d125c(X86 *RECOMP_CTX c) {
    {   /* 005d125c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d125eu; recomp_jump(c, 0x5d12c3u); return; }  /* 005d125e JE 0x5d12c3 */
    c->eip = 0x5d125eu; recomp_jump(c, 0x5d1260u); return;
}
__attribute__((noinline)) void fn_005d1260(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xfcu));  /* 005d1260 MOV EDX,dword ptr [ESI + 0xfc] */
    {   /* 005d1266 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1267 CALL 0x490bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d126cu);
        recomp_call(c, 0x490bc0u);
    }
    c->eip = 0x5d1267u; recomp_jump(c, 0x5d126cu); return;
}
__attribute__((noinline)) void fn_005d126c(X86 *RECOMP_CTX c) {
    {   /* 005d126c ADD ESP,0x4 */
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
    {   /* 005d126f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d1271u; recomp_jump(c, 0x5d1240u); return; }  /* 005d1271 JE 0x5d1240 */
    c->eip = 0x5d1271u; recomp_jump(c, 0x5d1273u); return;
}
__attribute__((noinline)) void fn_005d1273(X86 *RECOMP_CTX c) {
    c->eip = 0x5d1273u; recomp_jump(c, 0x5d12c3u); return;  /* 005d1273 JMP 0x5d12c3 */
}
__attribute__((noinline)) void fn_005d1275(X86 *RECOMP_CTX c) {
    c->r[7] = 0x2u;  /* 005d1275 MOV EDI,0x2 */
    c->r[3] = c->r[3];  /* 005d127a LEA EBX,dword ptr [EBX] */
    c->eip = 0x5d127au; recomp_jump(c, 0x5d1280u); return;
}
__attribute__((noinline)) void fn_005d1280(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xfcu));  /* 005d1280 MOV EDX,dword ptr [ESI + 0xfc] */
    {   /* 005d1286 INC EDX */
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
    c->r[0] = c->r[2];  /* 005d1287 MOV EAX,EDX */
    {   /* 005d1289 CMP EAX,EBX */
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
    wr32((c->r[6] + 0xfcu), (uint32_t)(c->r[2]));  /* 005d128b MOV dword ptr [ESI + 0xfc],EDX */
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5d1291u; recomp_jump(c, 0x5d12b9u); return; }  /* 005d1291 JG 0x5d12b9 */
    c->eip = 0x5d1291u; recomp_jump(c, 0x5d1293u); return;
}
__attribute__((noinline)) void fn_005d1293(X86 *RECOMP_CTX c) {
    {   /* 005d1293 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5d1296u; recomp_jump(c, 0x5d12a0u); return; }  /* 005d1296 JNE 0x5d12a0 */
    c->eip = 0x5d1296u; recomp_jump(c, 0x5d1298u); return;
}
__attribute__((noinline)) void fn_005d1298(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xfcu), (uint32_t)(c->r[7]));  /* 005d1298 MOV dword ptr [ESI + 0xfc],EDI */
    c->eip = 0x5d129eu; recomp_jump(c, 0x5d12a4u); return;  /* 005d129e JMP 0x5d12a4 */
}
__attribute__((noinline)) void fn_005d12a0(X86 *RECOMP_CTX c) {
    {   /* 005d12a0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d12a2u; recomp_jump(c, 0x5d12c3u); return; }  /* 005d12a2 JE 0x5d12c3 */
    c->eip = 0x5d12a2u; recomp_jump(c, 0x5d12a4u); return;
}
__attribute__((noinline)) void fn_005d12a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xfcu));  /* 005d12a4 MOV EAX,dword ptr [ESI + 0xfc] */
    {   /* 005d12aa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d12ab CALL 0x490bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d12b0u);
        recomp_call(c, 0x490bc0u);
    }
    c->eip = 0x5d12abu; recomp_jump(c, 0x5d12b0u); return;
}
__attribute__((noinline)) void fn_005d12b0(X86 *RECOMP_CTX c) {
    {   /* 005d12b0 ADD ESP,0x4 */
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
    {   /* 005d12b3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d12b5u; recomp_jump(c, 0x5d1280u); return; }  /* 005d12b5 JE 0x5d1280 */
    c->eip = 0x5d12b5u; recomp_jump(c, 0x5d12b7u); return;
}
__attribute__((noinline)) void fn_005d12b7(X86 *RECOMP_CTX c) {
    c->eip = 0x5d12b7u; recomp_jump(c, 0x5d12c3u); return;  /* 005d12b7 JMP 0x5d12c3 */
}
__attribute__((noinline)) void fn_005d12b9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xfcu), (uint32_t)(0x0u));  /* 005d12b9 MOV dword ptr [ESI + 0xfc],0x0 */
    c->eip = 0x5d12b9u; recomp_jump(c, 0x5d12c3u); return;
}
__attribute__((noinline)) void fn_005d12c3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d12c3 MOV ECX,ESI */
    {   /* 005d12c5 CALL 0x5d0200 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d12cau);
        recomp_call(c, 0x5d0200u);
    }
    c->eip = 0x5d12c5u; recomp_jump(c, 0x5d12cau); return;
}
__attribute__((noinline)) void fn_005d12ca(X86 *RECOMP_CTX c) {
    {   /* 005d12ca CMP dword ptr [0xabfc38],EBP */
        uint32_t ad_ = 0xabfc38u;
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
    if (!c->eflags_zf) { c->eip = 0x5d12d0u; recomp_jump(c, 0x5d1b9bu); return; }  /* 005d12d0 JNE 0x5d1b9b */
    c->eip = 0x5d12d0u; recomp_jump(c, 0x5d12d6u); return;
}
__attribute__((noinline)) void fn_005d12d6(X86 *RECOMP_CTX c) {
    {   /* 005d12d6 TEST byte ptr [0xae3bd8],BL */
        uint32_t r_ = (rd8(0xae3bd8u) & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d12dcu; recomp_jump(c, 0x5d1b9bu); return; }  /* 005d12dc JNE 0x5d1b9b */
    c->eip = 0x5d12dcu; recomp_jump(c, 0x5d12e2u); return;
}
__attribute__((noinline)) void fn_005d12e2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade800u);  /* 005d12e2 MOV ECX,dword ptr [0xade800] */
    c->r[2] = rd32(0xadf708u);  /* 005d12e8 MOV EDX,dword ptr [0xadf708] */
    {   /* 005d12ee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d12f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d12f1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d12f3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d12f5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d12f6 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d12fbu);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d12f6u; recomp_jump(c, 0x5d12fbu); return;
}
__attribute__((noinline)) void fn_005d12fb(X86 *RECOMP_CTX c) {
    {   /* 005d12fb ADD ESP,0x14 */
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
    {   /* 005d12fe OR word ptr [0xae3bd8],BX */
        uint32_t ad_ = 0xae3bd8u;
        uint32_t r_ = (rd16(ad_) | (uint16_t)c->r[3]) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d1305 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d1306 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d1307 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d1308 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005d1309 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005d130d MOV dword ptr FS:[0x0],ECX */
    {   /* 005d1314 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d1317 RET 0x8 */
}
__attribute__((noinline)) void fn_005d131a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xb4f39cu)) & 0xffu);  /* 005d131a MOV DL,byte ptr [0xb4f39c] */
    {   /* 005d1320 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d1322 SETE AL */
    c->r[1] = 0xad5208u;  /* 005d1325 MOV ECX,0xad5208 */
    wr8(0xb4f39cu, (uint8_t)((uint8_t)c->r[0]));  /* 005d132a MOV byte ptr [0xb4f39c],AL */
    wr8(0xad5208u, (uint8_t)((uint8_t)c->r[0]));  /* 005d132f MOV byte ptr [0xad5208],AL */
    {   /* 005d1334 CALL 0x4045b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1339u);
        recomp_call(c, 0x4045b0u);
    }
    c->eip = 0x5d1334u; recomp_jump(c, 0x5d1339u); return;
}
__attribute__((noinline)) void fn_005d1339(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005d1339 MOV BL,AL */
    wr8((c->r[4] + 0x28u), (uint8_t)((uint8_t)c->r[3]));  /* 005d133b MOV byte ptr [ESP + 0x28],BL */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 005d133f MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 005d1343 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d1344 MOV ECX,ESI */
    {   /* 005d1346 CALL 0x5d02c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d134bu);
        recomp_call(c, 0x5d02c0u);
    }
    c->eip = 0x5d1346u; recomp_jump(c, 0x5d134bu); return;
}
__attribute__((noinline)) void fn_005d134b(X86 *RECOMP_CTX c) {
    c->eip = 0x5d134bu; recomp_jump(c, 0x5d18e9u); return;  /* 005d134b JMP 0x5d18e9 */
}
__attribute__((noinline)) void fn_005d1350(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad94d4u)) & 0xffu);  /* 005d1350 MOV AL,byte ptr [0xad94d4] */
    {   /* 005d1355 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d1357 SETE CL */
    wr8(0xad94d4u, (uint8_t)((uint8_t)c->r[1]));  /* 005d135a MOV byte ptr [0xad94d4],CL */
    c->r[1] = 0xad94d4u;  /* 005d1360 MOV ECX,0xad94d4 */
    {   /* 005d1365 CALL 0x4045b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d136au);
        recomp_call(c, 0x4045b0u);
    }
    c->eip = 0x5d1365u; recomp_jump(c, 0x5d136au); return;
}
__attribute__((noinline)) void fn_005d136a(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005d136a MOV BL,AL */
    c->eip = 0x5d136cu; recomp_jump(c, 0x5d18e9u); return;  /* 005d136c JMP 0x5d18e9 */
}
__attribute__((noinline)) void fn_005d1371(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad92b8u)) & 0xffu);  /* 005d1371 MOV AL,byte ptr [0xad92b8] */
    {   /* 005d1376 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d1378 SETE DL */
    c->r[1] = 0xad92b8u;  /* 005d137b MOV ECX,0xad92b8 */
    wr8(0xad92b8u, (uint8_t)((uint8_t)c->r[2]));  /* 005d1380 MOV byte ptr [0xad92b8],DL */
    {   /* 005d1386 CALL 0x4045b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d138bu);
        recomp_call(c, 0x4045b0u);
    }
    c->eip = 0x5d1386u; recomp_jump(c, 0x5d138bu); return;
}
__attribute__((noinline)) void fn_005d138b(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005d138b MOV BL,AL */
    c->eip = 0x5d138du; recomp_jump(c, 0x5d18e9u); return;  /* 005d138d JMP 0x5d18e9 */
}
__attribute__((noinline)) void fn_005d1392(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad93fcu)) & 0xffu);  /* 005d1392 MOV AL,byte ptr [0xad93fc] */
    {   /* 005d1397 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d1399 SETE BL */
    wr8(0xad93fcu, (uint8_t)((uint8_t)c->r[3]));  /* 005d139c MOV byte ptr [0xad93fc],BL */
    c->eip = 0x5d13a2u; recomp_jump(c, 0x5d18e9u); return;  /* 005d13a2 JMP 0x5d18e9 */
}
__attribute__((noinline)) void fn_005d13a7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x115u))) & 0xffu);  /* 005d13a7 MOV AL,byte ptr [ESI + 0x115] */
    {   /* 005d13ad OR EBP,0xffffffff */
        uint32_t r_ = (c->r[5] | 0xffffffffu) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d13b0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d13b2u; recomp_jump(c, 0x5d151du); return; }  /* 005d13b2 JE 0x5d151d */
    c->eip = 0x5d13b2u; recomp_jump(c, 0x5d13b8u); return;
}
__attribute__((noinline)) void fn_005d13b8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad94e4u)) & 0xffu);  /* 005d13b8 MOV AL,byte ptr [0xad94e4] */
    {   /* 005d13bd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d13bfu; recomp_jump(c, 0x5d151du); return; }  /* 005d13bf JNE 0x5d151d */
    c->eip = 0x5d13bfu; recomp_jump(c, 0x5d13c5u); return;
}
__attribute__((noinline)) void fn_005d13c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xfcu));  /* 005d13c5 MOV EAX,dword ptr [ESI + 0xfc] */
    {   /* 005d13cb XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d13cd CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x5d13cfu; recomp_jump(c, 0x5d1464u); return; }  /* 005d13cf JE 0x5d1464 */
    c->eip = 0x5d13cfu; recomp_jump(c, 0x5d13d5u); return;
}
__attribute__((noinline)) void fn_005d13d5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d13d5 MOV ECX,ESI */
    wr32((c->r[6] + 0xfcu), (uint32_t)(c->r[7]));  /* 005d13d7 MOV dword ptr [ESI + 0xfc],EDI */
    {   /* 005d13dd CALL 0x5d0200 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d13e2u);
        recomp_call(c, 0x5d0200u);
    }
    c->eip = 0x5d13ddu; recomp_jump(c, 0x5d13e2u); return;
}
__attribute__((noinline)) void fn_005d13e2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae3bd8u)) & 0xffu);  /* 005d13e2 MOV AL,byte ptr [0xae3bd8] */
    c->r[3] = 0x20u;  /* 005d13e7 MOV EBX,0x20 */
    {   /* 005d13ec TEST BL,AL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d13eeu; recomp_jump(c, 0x5d1464u); return; }  /* 005d13ee JNE 0x5d1464 */
    c->eip = 0x5d13eeu; recomp_jump(c, 0x5d13f0u); return;
}
__attribute__((noinline)) void fn_005d13f0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005d13f0 MOV dword ptr [ESP + 0x10],EDI */
    wr16((c->r[4] + 0x14u), (uint16_t)((uint16_t)c->r[7]));  /* 005d13f4 MOV word ptr [ESP + 0x14],DI */
    wr16((c->r[4] + 0x16u), (uint16_t)((uint16_t)c->r[7]));  /* 005d13f9 MOV word ptr [ESP + 0x16],DI */
    c->r[0] = rd32(0xae3c9cu);  /* 005d13fe MOV EAX,dword ptr [0xae3c9c] */
    c->r[1] = rd32(0xae3c20u);  /* 005d1403 MOV ECX,dword ptr [0xae3c20] */
    c->r[2] = rd32(0xae3c6cu);  /* 005d1409 MOV EDX,dword ptr [0xae3c6c] */
    {   /* 005d140f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xae3bdcu);  /* 005d1410 MOV EAX,dword ptr [0xae3bdc] */
    {   /* 005d1415 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1416 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1417 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 005d1418 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 005d141c PUSH 0xa2a564 */
        uint32_t v_ = 0xa2a564u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1421 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x1u));  /* 005d1422 MOV dword ptr [ESP + 0x38],0x1 */
    {   /* 005d142a CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d142fu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5d142au; recomp_jump(c, 0x5d142fu); return;
}
__attribute__((noinline)) void fn_005d142f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade800u);  /* 005d142f MOV EDX,dword ptr [0xade800] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 005d1435 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 005d1439 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d143a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d143b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d143c PUSH 0x5d0260 */
        uint32_t v_ = 0x5d0260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1441 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1442 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1447u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d1442u; recomp_jump(c, 0x5d1447u); return;
}
__attribute__((noinline)) void fn_005d1447(X86 *RECOMP_CTX c) {
    {   /* 005d1447 OR word ptr [0xae3bd8],BX */
        uint32_t ad_ = 0xae3bd8u;
        uint32_t r_ = (rd16(ad_) | (uint16_t)c->r[3]) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d144e ADD ESP,0x2c */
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
    c->r[1] = (c->r[4] + 0x10u);  /* 005d1451 LEA ECX,dword ptr [ESP + 0x10] */
    wr32(0xabfc38u, (uint32_t)(c->r[7]));  /* 005d1455 MOV dword ptr [0xabfc38],EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 005d145b MOV dword ptr [ESP + 0x20],EBP */
    {   /* 005d145f CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1464u);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x5d145fu; recomp_jump(c, 0x5d1464u); return;
}
__attribute__((noinline)) void fn_005d1464(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad95d4u)) & 0xffu);  /* 005d1464 MOV AL,byte ptr [0xad95d4] */
    {   /* 005d1469 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d146bu; recomp_jump(c, 0x5d151du); return; }  /* 005d146b JE 0x5d151d */
    c->eip = 0x5d146bu; recomp_jump(c, 0x5d1471u); return;
}
__attribute__((noinline)) void fn_005d1471(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xe0u));  /* 005d1471 MOV EAX,dword ptr [ESI + 0xe0] */
    c->r[2] = rd32(c->r[6]);  /* 005d1477 MOV EDX,dword ptr [ESI] */
    {   /* 005d1479 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d147a PUSH 0x2f */
        uint32_t v_ = 0x2fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d147c MOV ECX,ESI */
    wr8((c->r[6] + 0x115u), (uint8_t)(0x0u));  /* 005d147e MOV byte ptr [ESI + 0x115],0x0 */
    {   /* 005d1485 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5d1488u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d1485u; recomp_jump(c, 0x5d1488u); return;
}
__attribute__((noinline)) void fn_005d1488(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x115u), (uint8_t)(0x1u));  /* 005d1488 MOV byte ptr [ESI + 0x115],0x1 */
    {   /* 005d148f CMP dword ptr [0xabfc38],EBP */
        uint32_t ad_ = 0xabfc38u;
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
    if (!c->eflags_zf) { c->eip = 0x5d1495u; recomp_jump(c, 0x5d151du); return; }  /* 005d1495 JNE 0x5d151d */
    c->eip = 0x5d1495u; recomp_jump(c, 0x5d149bu); return;
}
__attribute__((noinline)) void fn_005d149b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae3bd8u);  /* 005d149b MOV EAX,dword ptr [0xae3bd8] */
    c->r[3] = 0x100u;  /* 005d14a0 MOV EBX,0x100 */
    {   /* 005d14a5 TEST EBX,EAX */
        uint32_t r_ = (c->r[3] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d14a7u; recomp_jump(c, 0x5d151du); return; }  /* 005d14a7 JNE 0x5d151d */
    c->eip = 0x5d14a7u; recomp_jump(c, 0x5d14a9u); return;
}
__attribute__((noinline)) void fn_005d14a9(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005d14a9 MOV dword ptr [ESP + 0x10],EDI */
    wr16((c->r[4] + 0x14u), (uint16_t)((uint16_t)c->r[7]));  /* 005d14ad MOV word ptr [ESP + 0x14],DI */
    wr16((c->r[4] + 0x16u), (uint16_t)((uint16_t)c->r[7]));  /* 005d14b2 MOV word ptr [ESP + 0x16],DI */
    c->r[1] = rd32(0xae3c9cu);  /* 005d14b7 MOV ECX,dword ptr [0xae3c9c] */
    c->r[2] = rd32(0xae3c20u);  /* 005d14bd MOV EDX,dword ptr [0xae3c20] */
    c->r[0] = rd32(0xae3c6cu);  /* 005d14c3 MOV EAX,dword ptr [0xae3c6c] */
    {   /* 005d14c8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xae3c28u);  /* 005d14c9 MOV ECX,dword ptr [0xae3c28] */
    {   /* 005d14cf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d14d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d14d1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 005d14d2 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 005d14d6 PUSH 0xa2a564 */
        uint32_t v_ = 0xa2a564u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d14db PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x2u));  /* 005d14dc MOV dword ptr [ESP + 0x38],0x2 */
    {   /* 005d14e4 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d14e9u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5d14e4u; recomp_jump(c, 0x5d14e9u); return;
}
__attribute__((noinline)) void fn_005d14e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade800u);  /* 005d14e9 MOV EAX,dword ptr [0xade800] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005d14ee MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005d14f2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d14f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d14f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d14f5 PUSH 0x5d0260 */
        uint32_t v_ = 0x5d0260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d14fa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d14fb CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1500u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d14fbu; recomp_jump(c, 0x5d1500u); return;
}
__attribute__((noinline)) void fn_005d1500(X86 *RECOMP_CTX c) {
    {   /* 005d1500 OR word ptr [0xae3bd8],BX */
        uint32_t ad_ = 0xae3bd8u;
        uint32_t r_ = (rd16(ad_) | (uint16_t)c->r[3]) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d1507 ADD ESP,0x2c */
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
    c->r[1] = (c->r[4] + 0x10u);  /* 005d150a LEA ECX,dword ptr [ESP + 0x10] */
    wr32(0xabfc38u, (uint32_t)(c->r[7]));  /* 005d150e MOV dword ptr [0xabfc38],EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 005d1514 MOV dword ptr [ESP + 0x20],EBP */
    {   /* 005d1518 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d151du);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x5d1518u; recomp_jump(c, 0x5d151du); return;
}
__attribute__((noinline)) void fn_005d151d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xad94e4u)) & 0xffu);  /* 005d151d MOV CL,byte ptr [0xad94e4] */
    c->r[0] = rd32(0xabfc38u);  /* 005d1523 MOV EAX,dword ptr [0xabfc38] */
    {   /* 005d1528 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d152a SETE BL */
    {   /* 005d152d CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(0xad94e4u, (uint8_t)((uint8_t)c->r[3]));  /* 005d152f MOV byte ptr [0xad94e4],BL */
    if (!c->eflags_zf) { c->eip = 0x5d1535u; recomp_jump(c, 0x5d18e7u); return; }  /* 005d1535 JNE 0x5d18e7 */
    c->eip = 0x5d1535u; recomp_jump(c, 0x5d153bu); return;
}
__attribute__((noinline)) void fn_005d153b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x115u))) & 0xffu);  /* 005d153b MOV AL,byte ptr [ESI + 0x115] */
    {   /* 005d1541 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d1543u; recomp_jump(c, 0x5d18e7u); return; }  /* 005d1543 JE 0x5d18e7 */
    c->eip = 0x5d1543u; recomp_jump(c, 0x5d1549u); return;
}
__attribute__((noinline)) void fn_005d1549(X86 *RECOMP_CTX c) {
    {   /* 005d1549 TEST byte ptr [0xae3bd8],0x1 */
        uint32_t r_ = (rd8(0xae3bd8u) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d1550u; recomp_jump(c, 0x5d18e7u); return; }  /* 005d1550 JNE 0x5d18e7 */
    c->eip = 0x5d1550u; recomp_jump(c, 0x5d1556u); return;
}
__attribute__((noinline)) void fn_005d1556(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade800u);  /* 005d1556 MOV EDX,dword ptr [0xade800] */
    c->r[0] = rd32(0xadf708u);  /* 005d155c MOV EAX,dword ptr [0xadf708] */
    {   /* 005d1561 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1563 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1564 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1566 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1568 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1569 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d156eu);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d1569u; recomp_jump(c, 0x5d156eu); return;
}
__attribute__((noinline)) void fn_005d156e(X86 *RECOMP_CTX c) {
    {   /* 005d156e ADD ESP,0x14 */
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
    {   /* 005d1571 OR byte ptr [0xae3bd8],0x1 */
        uint32_t ad_ = 0xae3bd8u;
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d1578u; recomp_jump(c, 0x5d18e7u); return;  /* 005d1578 JMP 0x5d18e7 */
}
__attribute__((noinline)) void fn_005d157d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad984cu)) & 0xffu);  /* 005d157d MOV AL,byte ptr [0xad984c] */
    {   /* 005d1582 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d1584 SETE CL */
    wr8(0xad984cu, (uint8_t)((uint8_t)c->r[1]));  /* 005d1587 MOV byte ptr [0xad984c],CL */
    c->r[1] = 0xad984cu;  /* 005d158d MOV ECX,0xad984c */
    {   /* 005d1592 CALL 0x4045b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1597u);
        recomp_call(c, 0x4045b0u);
    }
    c->eip = 0x5d1592u; recomp_jump(c, 0x5d1597u); return;
}
__attribute__((noinline)) void fn_005d1597(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005d1597 MOV BL,AL */
    c->eip = 0x5d1599u; recomp_jump(c, 0x5d18e9u); return;  /* 005d1599 JMP 0x5d18e9 */
}
__attribute__((noinline)) void fn_005d15a0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xecu));  /* 005d15a0 MOV EDX,dword ptr [ESI + 0xec] */
    {   /* 005d15a6 INC EDX */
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
    c->r[0] = c->r[2];  /* 005d15a7 MOV EAX,EDX */
    {   /* 005d15a9 CMP EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[2]));  /* 005d15ac MOV dword ptr [ESI + 0xec],EDX */
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5d15b2u; recomp_jump(c, 0x5d15b8u); return; }  /* 005d15b2 JG 0x5d15b8 */
    c->eip = 0x5d15b2u; recomp_jump(c, 0x5d15b4u); return;
}
__attribute__((noinline)) void fn_005d15b4(X86 *RECOMP_CTX c) {
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5d15b4u; recomp_jump(c, 0x5d15a0u); return; }  /* 005d15b4 JGE 0x5d15a0 */
    c->eip = 0x5d15b4u; recomp_jump(c, 0x5d15b6u); return;
}
__attribute__((noinline)) void fn_005d15b6(X86 *RECOMP_CTX c) {
    c->eip = 0x5d15b6u; recomp_jump(c, 0x5d15beu); return;  /* 005d15b6 JMP 0x5d15be */
}
__attribute__((noinline)) void fn_005d15b8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[5]));  /* 005d15b8 MOV dword ptr [ESI + 0xec],EBP */
    c->eip = 0x5d15b8u; recomp_jump(c, 0x5d15beu); return;
}
__attribute__((noinline)) void fn_005d15be(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d15be MOV ECX,ESI */
    {   /* 005d15c0 CALL 0x5cf910 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d15c5u);
        recomp_call(c, 0x5cf910u);
    }
    c->eip = 0x5d15c0u; recomp_jump(c, 0x5d15c5u); return;
}
__attribute__((noinline)) void fn_005d15c5(X86 *RECOMP_CTX c) {
    {   /* 005d15c5 TEST byte ptr [0xae3bd8],0x8 */
        uint32_t r_ = (rd8(0xae3bd8u) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d15ccu; recomp_jump(c, 0x5d1b9bu); return; }  /* 005d15cc JNE 0x5d1b9b */
    c->eip = 0x5d15ccu; recomp_jump(c, 0x5d15d2u); return;
}
__attribute__((noinline)) void fn_005d15d2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade800u);  /* 005d15d2 MOV EDX,dword ptr [0xade800] */
    c->r[0] = rd32(0xadf708u);  /* 005d15d8 MOV EAX,dword ptr [0xadf708] */
    {   /* 005d15dd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d15de PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d15df PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d15e0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d15e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d15e2 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d15e7u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d15e2u; recomp_jump(c, 0x5d15e7u); return;
}
__attribute__((noinline)) void fn_005d15e7(X86 *RECOMP_CTX c) {
    {   /* 005d15e7 ADD ESP,0x14 */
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
    {   /* 005d15ea OR byte ptr [0xae3bd8],0x8 */
        uint32_t ad_ = 0xae3bd8u;
        uint32_t r_ = (rd8(ad_) | 0x8u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d15f1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d15f2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d15f3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d15f4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005d15f5 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005d15f9 MOV dword ptr FS:[0x0],ECX */
    {   /* 005d1600 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d1603 RET 0x8 */
}
__attribute__((noinline)) void fn_005d1606(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xf0u));  /* 005d1606 MOV EDX,dword ptr [ESI + 0xf0] */
    {   /* 005d160c INC EDX */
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
    c->r[0] = c->r[2];  /* 005d160d MOV EAX,EDX */
    {   /* 005d160f CMP EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xf0u), (uint32_t)(c->r[2]));  /* 005d1612 MOV dword ptr [ESI + 0xf0],EDX */
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5d1618u; recomp_jump(c, 0x5d1638u); return; }  /* 005d1618 JG 0x5d1638 */
    c->eip = 0x5d1618u; recomp_jump(c, 0x5d161au); return;
}
__attribute__((noinline)) void fn_005d161a(X86 *RECOMP_CTX c) {
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5d161au; recomp_jump(c, 0x5d1606u); return; }  /* 005d161a JGE 0x5d1606 */
    c->eip = 0x5d161au; recomp_jump(c, 0x5d161cu); return;
}
__attribute__((noinline)) void fn_005d161c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d161c MOV ECX,ESI */
    {   /* 005d161e CALL 0x5cf950 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1623u);
        recomp_call(c, 0x5cf950u);
    }
    c->eip = 0x5d161eu; recomp_jump(c, 0x5d1623u); return;
}
__attribute__((noinline)) void fn_005d1623(X86 *RECOMP_CTX c) {
    {   /* 005d1623 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d1624 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d1625 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d1626 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005d1627 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005d162b MOV dword ptr FS:[0x0],ECX */
    {   /* 005d1632 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d1635 RET 0x8 */
}
__attribute__((noinline)) void fn_005d1638(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d1638 MOV ECX,ESI */
    wr32((c->r[6] + 0xf0u), (uint32_t)(c->r[5]));  /* 005d163a MOV dword ptr [ESI + 0xf0],EBP */
    {   /* 005d1640 CALL 0x5cf950 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1645u);
        recomp_call(c, 0x5cf950u);
    }
    c->eip = 0x5d1640u; recomp_jump(c, 0x5d1645u); return;
}
__attribute__((noinline)) void fn_005d1645(X86 *RECOMP_CTX c) {
    {   /* 005d1645 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d1646 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d1647 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d1648 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005d1649 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005d164d MOV dword ptr FS:[0x0],ECX */
    {   /* 005d1654 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d1657 RET 0x8 */
}
__attribute__((noinline)) void fn_005d1660(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xf4u));  /* 005d1660 MOV EDX,dword ptr [ESI + 0xf4] */
    {   /* 005d1666 INC EDX */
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
    c->r[0] = c->r[2];  /* 005d1667 MOV EAX,EDX */
    {   /* 005d1669 CMP EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xf4u), (uint32_t)(c->r[2]));  /* 005d166c MOV dword ptr [ESI + 0xf4],EDX */
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5d1672u; recomp_jump(c, 0x5d1692u); return; }  /* 005d1672 JG 0x5d1692 */
    c->eip = 0x5d1672u; recomp_jump(c, 0x5d1674u); return;
}
__attribute__((noinline)) void fn_005d1674(X86 *RECOMP_CTX c) {
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5d1674u; recomp_jump(c, 0x5d1660u); return; }  /* 005d1674 JGE 0x5d1660 */
    c->eip = 0x5d1674u; recomp_jump(c, 0x5d1676u); return;
}
__attribute__((noinline)) void fn_005d1676(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d1676 MOV ECX,ESI */
    {   /* 005d1678 CALL 0x5cf9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d167du);
        recomp_call(c, 0x5cf9d0u);
    }
    c->eip = 0x5d1678u; recomp_jump(c, 0x5d167du); return;
}
__attribute__((noinline)) void fn_005d167d(X86 *RECOMP_CTX c) {
    {   /* 005d167d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d167e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d167f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d1680 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005d1681 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005d1685 MOV dword ptr FS:[0x0],ECX */
    {   /* 005d168c ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d168f RET 0x8 */
}
__attribute__((noinline)) void fn_005d1692(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d1692 MOV ECX,ESI */
    wr32((c->r[6] + 0xf4u), (uint32_t)(c->r[5]));  /* 005d1694 MOV dword ptr [ESI + 0xf4],EBP */
    {   /* 005d169a CALL 0x5cf9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d169fu);
        recomp_call(c, 0x5cf9d0u);
    }
    c->eip = 0x5d169au; recomp_jump(c, 0x5d169fu); return;
}
__attribute__((noinline)) void fn_005d169f(X86 *RECOMP_CTX c) {
    {   /* 005d169f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d16a0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d16a1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d16a2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005d16a3 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005d16a7 MOV dword ptr FS:[0x0],ECX */
    {   /* 005d16ae ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d16b1 RET 0x8 */
}
__attribute__((noinline)) void fn_005d16b4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xf8u));  /* 005d16b4 MOV EDX,dword ptr [ESI + 0xf8] */
    {   /* 005d16ba INC EDX */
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
    c->r[0] = c->r[2];  /* 005d16bb MOV EAX,EDX */
    {   /* 005d16bd CMP EAX,0x2 */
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
    wr32((c->r[6] + 0xf8u), (uint32_t)(c->r[2]));  /* 005d16c0 MOV dword ptr [ESI + 0xf8],EDX */
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5d16c6u; recomp_jump(c, 0x5d16e6u); return; }  /* 005d16c6 JG 0x5d16e6 */
    c->eip = 0x5d16c6u; recomp_jump(c, 0x5d16c8u); return;
}
__attribute__((noinline)) void fn_005d16c8(X86 *RECOMP_CTX c) {
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5d16c8u; recomp_jump(c, 0x5d16b4u); return; }  /* 005d16c8 JGE 0x5d16b4 */
    c->eip = 0x5d16c8u; recomp_jump(c, 0x5d16cau); return;
}
__attribute__((noinline)) void fn_005d16ca(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d16ca MOV ECX,ESI */
    {   /* 005d16cc CALL 0x5cf990 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d16d1u);
        recomp_call(c, 0x5cf990u);
    }
    c->eip = 0x5d16ccu; recomp_jump(c, 0x5d16d1u); return;
}
__attribute__((noinline)) void fn_005d16d1(X86 *RECOMP_CTX c) {
    {   /* 005d16d1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d16d2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d16d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d16d4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005d16d5 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005d16d9 MOV dword ptr FS:[0x0],ECX */
    {   /* 005d16e0 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d16e3 RET 0x8 */
}
__attribute__((noinline)) void fn_005d16e6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d16e6 MOV ECX,ESI */
    wr32((c->r[6] + 0xf8u), (uint32_t)(c->r[5]));  /* 005d16e8 MOV dword ptr [ESI + 0xf8],EBP */
    {   /* 005d16ee CALL 0x5cf990 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d16f3u);
        recomp_call(c, 0x5cf990u);
    }
    c->eip = 0x5d16eeu; recomp_jump(c, 0x5d16f3u); return;
}
__attribute__((noinline)) void fn_005d16f3(X86 *RECOMP_CTX c) {
    {   /* 005d16f3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d16f4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d16f5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d16f6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005d16f7 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005d16fb MOV dword ptr FS:[0x0],ECX */
    {   /* 005d1702 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d1705 RET 0x8 */
}
__attribute__((noinline)) void fn_005d1708(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xadb650u)) & 0xffu);  /* 005d1708 MOV CL,byte ptr [0xadb650] */
    {   /* 005d170e TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d1710 SETE CL */
    wr8(0xadb650u, (uint8_t)((uint8_t)c->r[1]));  /* 005d1713 MOV byte ptr [0xadb650],CL */
    c->r[1] = 0xadb650u;  /* 005d1719 MOV ECX,0xadb650 */
    {   /* 005d171e CALL 0x4045b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1723u);
        recomp_call(c, 0x4045b0u);
    }
    c->eip = 0x5d171eu; recomp_jump(c, 0x5d1723u); return;
}
__attribute__((noinline)) void fn_005d1723(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005d1723 MOV BL,AL */
    {   /* 005d1725 TEST byte ptr [0xae3bd8],0x2 */
        uint32_t r_ = (rd8(0xae3bd8u) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d172cu; recomp_jump(c, 0x5d18e9u); return; }  /* 005d172c JNE 0x5d18e9 */
    c->eip = 0x5d172cu; recomp_jump(c, 0x5d1732u); return;
}
__attribute__((noinline)) void fn_005d1732(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade800u);  /* 005d1732 MOV EDX,dword ptr [0xade800] */
    c->r[0] = rd32(0xadf708u);  /* 005d1738 MOV EAX,dword ptr [0xadf708] */
    {   /* 005d173d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d173e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d173f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1740 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1741 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1742 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1747u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d1742u; recomp_jump(c, 0x5d1747u); return;
}
__attribute__((noinline)) void fn_005d1747(X86 *RECOMP_CTX c) {
    {   /* 005d1747 ADD ESP,0x14 */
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
    {   /* 005d174a OR byte ptr [0xae3bd8],0x2 */
        uint32_t ad_ = 0xae3bd8u;
        uint32_t r_ = (rd8(ad_) | 0x2u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d1751u; recomp_jump(c, 0x5d18e9u); return;  /* 005d1751 JMP 0x5d18e9 */
}
__attribute__((noinline)) void fn_005d1756(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xadb680u)) & 0xffu);  /* 005d1756 MOV CL,byte ptr [0xadb680] */
    {   /* 005d175c TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d175e SETE CL */
    wr8(0xadb680u, (uint8_t)((uint8_t)c->r[1]));  /* 005d1761 MOV byte ptr [0xadb680],CL */
    c->r[1] = 0xadb680u;  /* 005d1767 MOV ECX,0xadb680 */
    {   /* 005d176c CALL 0x4045b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1771u);
        recomp_call(c, 0x4045b0u);
    }
    c->eip = 0x5d176cu; recomp_jump(c, 0x5d1771u); return;
}
__attribute__((noinline)) void fn_005d1771(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005d1771 MOV BL,AL */
    {   /* 005d1773 TEST byte ptr [0xae3bd8],0x4 */
        uint32_t r_ = (rd8(0xae3bd8u) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d177au; recomp_jump(c, 0x5d18e9u); return; }  /* 005d177a JNE 0x5d18e9 */
    c->eip = 0x5d177au; recomp_jump(c, 0x5d1780u); return;
}
__attribute__((noinline)) void fn_005d1780(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade800u);  /* 005d1780 MOV EDX,dword ptr [0xade800] */
    c->r[0] = rd32(0xadf708u);  /* 005d1786 MOV EAX,dword ptr [0xadf708] */
    {   /* 005d178b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d178c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d178d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d178e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d178f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1790 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1795u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d1790u; recomp_jump(c, 0x5d1795u); return;
}
__attribute__((noinline)) void fn_005d1795(X86 *RECOMP_CTX c) {
    {   /* 005d1795 ADD ESP,0x14 */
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
    {   /* 005d1798 OR byte ptr [0xae3bd8],0x4 */
        uint32_t ad_ = 0xae3bd8u;
        uint32_t r_ = (rd8(ad_) | 0x4u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d179fu; recomp_jump(c, 0x5d18e9u); return;  /* 005d179f JMP 0x5d18e9 */
}
__attribute__((noinline)) void fn_005d17a4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad97e8u)) & 0xffu);  /* 005d17a4 MOV AL,byte ptr [0xad97e8] */
    {   /* 005d17a9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d17ab SETE CL */
    wr8(0xad97e8u, (uint8_t)((uint8_t)c->r[1]));  /* 005d17ae MOV byte ptr [0xad97e8],CL */
    c->r[1] = 0xad97e8u;  /* 005d17b4 MOV ECX,0xad97e8 */
    {   /* 005d17b9 CALL 0x4045b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d17beu);
        recomp_call(c, 0x4045b0u);
    }
    c->eip = 0x5d17b9u; recomp_jump(c, 0x5d17beu); return;
}
__attribute__((noinline)) void fn_005d17be(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005d17be MOV BL,AL */
    c->eip = 0x5d17c0u; recomp_jump(c, 0x5d18e9u); return;  /* 005d17c0 JMP 0x5d18e9 */
}
__attribute__((noinline)) void fn_005d17c5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f39eu)) & 0xffu);  /* 005d17c5 MOV AL,byte ptr [0xb4f39e] */
    {   /* 005d17ca TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d17cc SETE BL */
    wr8(0xb4f39eu, (uint8_t)((uint8_t)c->r[3]));  /* 005d17cf MOV byte ptr [0xb4f39e],BL */
    c->eip = 0x5d17d5u; recomp_jump(c, 0x5d18e9u); return;  /* 005d17d5 JMP 0x5d18e9 */
}
__attribute__((noinline)) void fn_005d17da(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad95d4u)) & 0xffu);  /* 005d17da MOV AL,byte ptr [0xad95d4] */
    {   /* 005d17df OR EBP,0xffffffff */
        uint32_t r_ = (c->r[5] | 0xffffffffu) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d17e2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d17e4u; recomp_jump(c, 0x5d189du); return; }  /* 005d17e4 JNE 0x5d189d */
    c->eip = 0x5d17e4u; recomp_jump(c, 0x5d17eau); return;
}
__attribute__((noinline)) void fn_005d17ea(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad94e4u)) & 0xffu);  /* 005d17ea MOV AL,byte ptr [0xad94e4] */
    {   /* 005d17ef TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d17f1u; recomp_jump(c, 0x5d189du); return; }  /* 005d17f1 JE 0x5d189d */
    c->eip = 0x5d17f1u; recomp_jump(c, 0x5d17f7u); return;
}
__attribute__((noinline)) void fn_005d17f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xbcu));  /* 005d17f7 MOV EAX,dword ptr [ESI + 0xbc] */
    c->r[2] = rd32(c->r[6]);  /* 005d17fd MOV EDX,dword ptr [ESI] */
    {   /* 005d17ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1800 PUSH 0x26 */
        uint32_t v_ = 0x26u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d1802 MOV ECX,ESI */
    wr8((c->r[6] + 0x115u), (uint8_t)(0x0u));  /* 005d1804 MOV byte ptr [ESI + 0x115],0x0 */
    {   /* 005d180b CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5d180eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d180bu; recomp_jump(c, 0x5d180eu); return;
}
__attribute__((noinline)) void fn_005d180e(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x115u), (uint8_t)(0x1u));  /* 005d180e MOV byte ptr [ESI + 0x115],0x1 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae3bd8u)) & 0xffu);  /* 005d1815 MOV AL,byte ptr [0xae3bd8] */
    c->r[3] = 0x80u;  /* 005d181a MOV EBX,0x80 */
    {   /* 005d181f TEST BL,AL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d1821u; recomp_jump(c, 0x5d189du); return; }  /* 005d1821 JNE 0x5d189d */
    c->eip = 0x5d1821u; recomp_jump(c, 0x5d1823u); return;
}
__attribute__((noinline)) void fn_005d1823(X86 *RECOMP_CTX c) {
    {   /* 005d1823 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 005d1825 MOV dword ptr [ESP + 0x10],ESI */
    wr16((c->r[4] + 0x14u), (uint16_t)((uint16_t)c->r[6]));  /* 005d1829 MOV word ptr [ESP + 0x14],SI */
    wr16((c->r[4] + 0x16u), (uint16_t)((uint16_t)c->r[6]));  /* 005d182e MOV word ptr [ESP + 0x16],SI */
    c->r[1] = rd32(0xae3c9cu);  /* 005d1833 MOV ECX,dword ptr [0xae3c9c] */
    c->r[2] = rd32(0xae3c28u);  /* 005d1839 MOV EDX,dword ptr [0xae3c28] */
    c->r[0] = rd32(0xae3c6cu);  /* 005d183f MOV EAX,dword ptr [0xae3c6c] */
    {   /* 005d1844 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xae3c20u);  /* 005d1845 MOV ECX,dword ptr [0xae3c20] */
    {   /* 005d184b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d184c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d184d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 005d184e LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 005d1852 PUSH 0xa2a564 */
        uint32_t v_ = 0xa2a564u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1857 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3u));  /* 005d1858 MOV dword ptr [ESP + 0x38],0x3 */
    {   /* 005d1860 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1865u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5d1860u; recomp_jump(c, 0x5d1865u); return;
}
__attribute__((noinline)) void fn_005d1865(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade800u);  /* 005d1865 MOV EAX,dword ptr [0xade800] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005d186a MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005d186e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d186f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1870 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1871 PUSH 0x5d0260 */
        uint32_t v_ = 0x5d0260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1876 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1877 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d187cu);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d1877u; recomp_jump(c, 0x5d187cu); return;
}
__attribute__((noinline)) void fn_005d187c(X86 *RECOMP_CTX c) {
    {   /* 005d187c OR word ptr [0xae3bd8],BX */
        uint32_t ad_ = 0xae3bd8u;
        uint32_t r_ = (rd16(ad_) | (uint16_t)c->r[3]) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d1883 ADD ESP,0x2c */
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
    c->r[1] = (c->r[4] + 0x10u);  /* 005d1886 LEA ECX,dword ptr [ESP + 0x10] */
    wr32(0xabfc38u, (uint32_t)(0x9u));  /* 005d188a MOV dword ptr [0xabfc38],0x9 */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 005d1894 MOV dword ptr [ESP + 0x20],EBP */
    {   /* 005d1898 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d189du);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x5d1898u; recomp_jump(c, 0x5d189du); return;
}
__attribute__((noinline)) void fn_005d189d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xad95d4u)) & 0xffu);  /* 005d189d MOV CL,byte ptr [0xad95d4] */
    c->r[0] = rd32(0xabfc38u);  /* 005d18a3 MOV EAX,dword ptr [0xabfc38] */
    {   /* 005d18a8 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d18aa SETE BL */
    {   /* 005d18ad CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(0xad95d4u, (uint8_t)((uint8_t)c->r[3]));  /* 005d18af MOV byte ptr [0xad95d4],BL */
    if (!c->eflags_zf) { c->eip = 0x5d18b5u; recomp_jump(c, 0x5d18e7u); return; }  /* 005d18b5 JNE 0x5d18e7 */
    c->eip = 0x5d18b5u; recomp_jump(c, 0x5d18b7u); return;
}
__attribute__((noinline)) void fn_005d18b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae3bd8u);  /* 005d18b7 MOV EAX,dword ptr [0xae3bd8] */
    c->r[6] = 0x200u;  /* 005d18bc MOV ESI,0x200 */
    {   /* 005d18c1 TEST ESI,EAX */
        uint32_t r_ = (c->r[6] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d18c3u; recomp_jump(c, 0x5d18e7u); return; }  /* 005d18c3 JNE 0x5d18e7 */
    c->eip = 0x5d18c3u; recomp_jump(c, 0x5d18c5u); return;
}
__attribute__((noinline)) void fn_005d18c5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade800u);  /* 005d18c5 MOV EDX,dword ptr [0xade800] */
    c->r[0] = rd32(0xadf708u);  /* 005d18cb MOV EAX,dword ptr [0xadf708] */
    {   /* 005d18d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d18d2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d18d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d18d5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d18d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d18d8 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d18ddu);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5d18d8u; recomp_jump(c, 0x5d18ddu); return;
}
__attribute__((noinline)) void fn_005d18dd(X86 *RECOMP_CTX c) {
    {   /* 005d18dd ADD ESP,0x14 */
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
    {   /* 005d18e0 OR word ptr [0xae3bd8],SI */
        uint32_t ad_ = 0xae3bd8u;
        uint32_t r_ = (rd16(ad_) | (uint16_t)c->r[6]) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d18e0u; recomp_jump(c, 0x5d18e7u); return;
}
__attribute__((noinline)) void fn_005d18e7(X86 *RECOMP_CTX c) {
    {   /* 005d18e7 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d18e7u; recomp_jump(c, 0x5d18e9u); return;
}
__attribute__((noinline)) void fn_005d18e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005d18e9 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 005d18ed CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5d18efu; recomp_jump(c, 0x5d1b9bu); return; }  /* 005d18ef JE 0x5d1b9b */
    c->eip = 0x5d18efu; recomp_jump(c, 0x5d18f5u); return;
}
__attribute__((noinline)) void fn_005d18f5(X86 *RECOMP_CTX c) {
    {   /* 005d18f5 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xade8f8u);  /* 005d18f7 MOV EAX,dword ptr [0xade8f8] */
    if (!c->eflags_zf) { c->eip = 0x5d18fcu; recomp_jump(c, 0x5d1903u); return; }  /* 005d18fc JNE 0x5d1903 */
    c->eip = 0x5d18fcu; recomp_jump(c, 0x5d18feu); return;
}
__attribute__((noinline)) void fn_005d18fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadee78u);  /* 005d18fe MOV EAX,dword ptr [0xadee78] */
    c->eip = 0x5d18feu; recomp_jump(c, 0x5d1903u); return;
}
__attribute__((noinline)) void fn_005d1903(X86 *RECOMP_CTX c) {
    {   /* 005d1903 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1904 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1909 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d190eu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5d1909u; recomp_jump(c, 0x5d190eu); return;
}
__attribute__((noinline)) void fn_005d190e(X86 *RECOMP_CTX c) {
    {   /* 005d190e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d190f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d1910 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d1911 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005d1912 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005d1916 MOV dword ptr FS:[0x0],ECX */
    {   /* 005d191d ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d1920 RET 0x8 */
}
__attribute__((noinline)) void fn_005d1923(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 005d1923 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 005d1926 PUSH 0xfc9 */
        uint32_t v_ = 0xfc9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d192b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1930u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5d192bu; recomp_jump(c, 0x5d1930u); return;
}
__attribute__((noinline)) void fn_005d1930(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 005d1930 FLD float ptr [0x9f5b50] */
    {   /* 005d1936 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005d1938 FNSTSW AX */
    {   /* 005d193a TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5d193du; recomp_jump(c, 0x5d1963u); return; }  /* 005d193d JP 0x5d1963 */
    c->eip = 0x5d193du; recomp_jump(c, 0x5d193fu); return;
}
__attribute__((noinline)) void fn_005d193f(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5208u;  /* 005d193f MOV ECX,0xad5208 */
    wr8(0xb4f39cu, (uint8_t)(0x1u));  /* 005d1944 MOV byte ptr [0xb4f39c],0x1 */
    wr8(0xad5208u, (uint8_t)(0x1u));  /* 005d194b MOV byte ptr [0xad5208],0x1 */
    {   /* 005d1952 CALL 0x4045b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1957u);
        recomp_call(c, 0x4045b0u);
    }
    c->eip = 0x5d1952u; recomp_jump(c, 0x5d1957u); return;
}
__attribute__((noinline)) void fn_005d1957(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 005d1957 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 005d195a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d195b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d195c MOV ECX,ESI */
    {   /* 005d195e CALL 0x58e2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1963u);
        recomp_call(c, 0x58e2e0u);
    }
    c->eip = 0x5d195eu; recomp_jump(c, 0x5d1963u); return;
}
__attribute__((noinline)) void fn_005d1963(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[5]));  /* 005d1963 MOV dword ptr [ESI + 0xec],EBP */
    c->r[2] = rd32(0xae3cf0u);  /* 005d1969 MOV EDX,dword ptr [0xae3cf0] */
    c->r[0] = rd32(0xae3cbcu);  /* 005d196f MOV EAX,dword ptr [0xae3cbc] */
    c->r[1] = rd32(0xae3c94u);  /* 005d1974 MOV ECX,dword ptr [0xae3c94] */
    wr32(0xad9b90u, (uint32_t)(c->r[2]));  /* 005d197a MOV dword ptr [0xad9b90],EDX */
    c->r[2] = rd32(0xae3c30u);  /* 005d1980 MOV EDX,dword ptr [0xae3c30] */
    wr32(0xad9bbcu, (uint32_t)(c->r[0]));  /* 005d1986 MOV dword ptr [0xad9bbc],EAX */
    wr32(0xad9b88u, (uint32_t)(c->r[1]));  /* 005d198b MOV dword ptr [0xad9b88],ECX */
    wr32(0xad9bccu, (uint32_t)(c->r[2]));  /* 005d1991 MOV dword ptr [0xad9bcc],EDX */
    wr32(0xadb5e4u, (uint32_t)(0x453b8000u));  /* 005d1997 MOV dword ptr [0xadb5e4],0x453b8000 */
    wr8(0xad94d4u, (uint8_t)(0x0u));  /* 005d19a1 MOV byte ptr [0xad94d4],0x0 */
    wr8(0xad92b8u, (uint8_t)(0x0u));  /* 005d19a8 MOV byte ptr [0xad92b8],0x0 */
    wr8(0xad93fcu, (uint8_t)(0x1u));  /* 005d19af MOV byte ptr [0xad93fc],0x1 */
    {   /* 005d19b6 CALL 0x5cfa10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d19bbu);
        recomp_call(c, 0x5cfa10u);
    }
    c->eip = 0x5d19b6u; recomp_jump(c, 0x5d19bbu); return;
}
__attribute__((noinline)) void fn_005d19bb(X86 *RECOMP_CTX c) {
    {   /* 005d19bb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005d19bd SETNE AL */
    wr8(0xad94e4u, (uint8_t)((uint8_t)c->r[0]));  /* 005d19c0 MOV byte ptr [0xad94e4],AL */
    wr8(0xad984cu, (uint8_t)(0x1u));  /* 005d19c5 MOV byte ptr [0xad984c],0x1 */
    wr8(0xadb650u, (uint8_t)(0x1u));  /* 005d19cc MOV byte ptr [0xadb650],0x1 */
    wr8(0xadb680u, (uint8_t)(0x1u));  /* 005d19d3 MOV byte ptr [0xadb680],0x1 */
    wr8(0xad97e8u, (uint8_t)(0x1u));  /* 005d19da MOV byte ptr [0xad97e8],0x1 */
    wr8(0xb4f39eu, (uint8_t)(0x1u));  /* 005d19e1 MOV byte ptr [0xb4f39e],0x1 */
    {   /* 005d19e8 CALL 0x5cfa10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d19edu);
        recomp_call(c, 0x5cfa10u);
    }
    c->eip = 0x5d19e8u; recomp_jump(c, 0x5d19edu); return;
}
__attribute__((noinline)) void fn_005d19ed(X86 *RECOMP_CTX c) {
    {   /* 005d19ed NEG AL */
        uint32_t b_ = (uint8_t)c->r[0], a_ = 0u;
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
    {   /* 005d19ef SBB AL,AL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d19f1 INC AL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d19f3 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0xad95d4u, (uint8_t)((uint8_t)c->r[0]));  /* 005d19f8 MOV byte ptr [0xad95d4],AL */
    {   /* 005d19fd CALL 0x490630 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1a02u);
        recomp_call(c, 0x490630u);
    }
    c->eip = 0x5d19fdu; recomp_jump(c, 0x5d1a02u); return;
}
__attribute__((noinline)) void fn_005d1a02(X86 *RECOMP_CTX c) {
    {   /* 005d1a02 ADD ESP,0x4 */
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
    {   /* 005d1a05 CALL 0x490ad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1a0au);
        recomp_call(c, 0x490ad0u);
    }
    c->eip = 0x5d1a05u; recomp_jump(c, 0x5d1a0au); return;
}
__attribute__((noinline)) void fn_005d1a0a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4cu));  /* 005d1a0a MOV ECX,dword ptr [ESI + 0x4c] */
    {   /* 005d1a0d CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5d1a0fu; recomp_jump(c, 0x5d1a22u); return; }  /* 005d1a0f JE 0x5d1a22 */
    c->eip = 0x5d1a0fu; recomp_jump(c, 0x5d1a11u); return;
}
__attribute__((noinline)) void fn_005d1a11(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadee78u);  /* 005d1a11 MOV EDX,dword ptr [0xadee78] */
    {   /* 005d1a17 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1a18 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1a1d CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1a22u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5d1a1du; recomp_jump(c, 0x5d1a22u); return;
}
__attribute__((noinline)) void fn_005d1a22(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x78u));  /* 005d1a22 MOV ECX,dword ptr [ESI + 0x78] */
    {   /* 005d1a25 CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5d1a27u; recomp_jump(c, 0x5d1a39u); return; }  /* 005d1a27 JE 0x5d1a39 */
    c->eip = 0x5d1a27u; recomp_jump(c, 0x5d1a29u); return;
}
__attribute__((noinline)) void fn_005d1a29(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadee78u);  /* 005d1a29 MOV EAX,dword ptr [0xadee78] */
    {   /* 005d1a2e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1a2f PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1a34 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1a39u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5d1a34u; recomp_jump(c, 0x5d1a39u); return;
}
__attribute__((noinline)) void fn_005d1a39(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005d1a39 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005d1a3c CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5d1a3eu; recomp_jump(c, 0x5d1a51u); return; }  /* 005d1a3e JE 0x5d1a51 */
    c->eip = 0x5d1a3eu; recomp_jump(c, 0x5d1a40u); return;
}
__attribute__((noinline)) void fn_005d1a40(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade8f8u);  /* 005d1a40 MOV EDX,dword ptr [0xade8f8] */
    {   /* 005d1a46 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1a47 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1a4c CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1a51u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5d1a4cu; recomp_jump(c, 0x5d1a51u); return;
}
__attribute__((noinline)) void fn_005d1a51(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xbcu));  /* 005d1a51 MOV ECX,dword ptr [ESI + 0xbc] */
    {   /* 005d1a57 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad94e4u)) & 0xffu);  /* 005d1a59 MOV AL,byte ptr [0xad94e4] */
    {   /* 005d1a5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1a5f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d1a60 MOV ECX,ESI */
    {   /* 005d1a62 CALL 0x58e2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1a67u);
        recomp_call(c, 0x58e2e0u);
    }
    c->eip = 0x5d1a62u; recomp_jump(c, 0x5d1a67u); return;
}
__attribute__((noinline)) void fn_005d1a67(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xc4u));  /* 005d1a67 MOV ECX,dword ptr [ESI + 0xc4] */
    {   /* 005d1a6d CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5d1a6fu; recomp_jump(c, 0x5d1a82u); return; }  /* 005d1a6f JE 0x5d1a82 */
    c->eip = 0x5d1a6fu; recomp_jump(c, 0x5d1a71u); return;
}
__attribute__((noinline)) void fn_005d1a71(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade8f8u);  /* 005d1a71 MOV EDX,dword ptr [0xade8f8] */
    {   /* 005d1a77 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1a78 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1a7d CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1a82u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5d1a7du; recomp_jump(c, 0x5d1a82u); return;
}
__attribute__((noinline)) void fn_005d1a82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x9cu));  /* 005d1a82 MOV ECX,dword ptr [ESI + 0x9c] */
    {   /* 005d1a88 CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5d1a8au; recomp_jump(c, 0x5d1a9cu); return; }  /* 005d1a8a JE 0x5d1a9c */
    c->eip = 0x5d1a8au; recomp_jump(c, 0x5d1a8cu); return;
}
__attribute__((noinline)) void fn_005d1a8c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8f8u);  /* 005d1a8c MOV EAX,dword ptr [0xade8f8] */
    {   /* 005d1a91 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1a92 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1a97 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1a9cu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5d1a97u; recomp_jump(c, 0x5d1a9cu); return;
}
__attribute__((noinline)) void fn_005d1a9c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa0u));  /* 005d1a9c MOV ECX,dword ptr [ESI + 0xa0] */
    {   /* 005d1aa2 CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5d1aa4u; recomp_jump(c, 0x5d1ab7u); return; }  /* 005d1aa4 JE 0x5d1ab7 */
    c->eip = 0x5d1aa4u; recomp_jump(c, 0x5d1aa6u); return;
}
__attribute__((noinline)) void fn_005d1aa6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade8f8u);  /* 005d1aa6 MOV EDX,dword ptr [0xade8f8] */
    {   /* 005d1aac PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1aad PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1ab2 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1ab7u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5d1ab2u; recomp_jump(c, 0x5d1ab7u); return;
}
__attribute__((noinline)) void fn_005d1ab7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xc8u));  /* 005d1ab7 MOV ECX,dword ptr [ESI + 0xc8] */
    {   /* 005d1abd CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5d1abfu; recomp_jump(c, 0x5d1ad1u); return; }  /* 005d1abf JE 0x5d1ad1 */
    c->eip = 0x5d1abfu; recomp_jump(c, 0x5d1ac1u); return;
}
__attribute__((noinline)) void fn_005d1ac1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8f8u);  /* 005d1ac1 MOV EAX,dword ptr [0xade8f8] */
    {   /* 005d1ac6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1ac7 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1acc CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1ad1u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5d1accu; recomp_jump(c, 0x5d1ad1u); return;
}
__attribute__((noinline)) void fn_005d1ad1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xccu));  /* 005d1ad1 MOV ECX,dword ptr [ESI + 0xcc] */
    {   /* 005d1ad7 CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5d1ad9u; recomp_jump(c, 0x5d1aecu); return; }  /* 005d1ad9 JE 0x5d1aec */
    c->eip = 0x5d1ad9u; recomp_jump(c, 0x5d1adbu); return;
}
__attribute__((noinline)) void fn_005d1adb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade8f8u);  /* 005d1adb MOV EDX,dword ptr [0xade8f8] */
    {   /* 005d1ae1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1ae2 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1ae7 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1aecu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5d1ae7u; recomp_jump(c, 0x5d1aecu); return;
}
__attribute__((noinline)) void fn_005d1aec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xe0u));  /* 005d1aec MOV ECX,dword ptr [ESI + 0xe0] */
    {   /* 005d1af2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad95d4u)) & 0xffu);  /* 005d1af4 MOV AL,byte ptr [0xad95d4] */
    {   /* 005d1af9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d1afa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d1afb MOV ECX,ESI */
    {   /* 005d1afd CALL 0x58e2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1b02u);
        recomp_call(c, 0x58e2e0u);
    }
    c->eip = 0x5d1afdu; recomp_jump(c, 0x5d1b02u); return;
}
__attribute__((noinline)) void fn_005d1b02(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x104u));  /* 005d1b02 MOV EDI,dword ptr [ESI + 0x104] */
    c->r[0] = c->r[7];  /* 005d1b08 MOV EAX,EDI */
    {   /* 005d1b0a CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d1b0cu; recomp_jump(c, 0x5d1b30u); return; }  /* 005d1b0c JE 0x5d1b30 */
    c->eip = 0x5d1b0cu; recomp_jump(c, 0x5d1b0eu); return;
}
__attribute__((noinline)) void fn_005d1b0e(X86 *RECOMP_CTX c) {
    c->r[3] = 0x1e0u;  /* 005d1b0e MOV EBX,0x1e0 */
    c->eip = 0x5d1b0eu; recomp_jump(c, 0x5d1b13u); return;
}
__attribute__((noinline)) void fn_005d1b13(X86 *RECOMP_CTX c) {
    {   /* 005d1b13 CMP dword ptr [EAX + 0x8],0x280 */
        uint32_t ad_ = (c->r[0] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0x280u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[0] + 0x8u);  /* 005d1b1a LEA ECX,dword ptr [EAX + 0x8] */
    c->r[2] = c->r[0];  /* 005d1b1d MOV EDX,EAX */
    c->r[0] = rd32(c->r[0]);  /* 005d1b1f MOV EAX,dword ptr [EAX] */
    if (!c->eflags_zf) { c->eip = 0x5d1b21u; recomp_jump(c, 0x5d1b2cu); return; }  /* 005d1b21 JNE 0x5d1b2c */
    c->eip = 0x5d1b21u; recomp_jump(c, 0x5d1b23u); return;
}
__attribute__((noinline)) void fn_005d1b23(X86 *RECOMP_CTX c) {
    {   /* 005d1b23 CMP dword ptr [ECX + 0x4],EBX */
        uint32_t ad_ = (c->r[1] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x5d1b26u; recomp_jump(c, 0x5d1bb0u); return; }  /* 005d1b26 JE 0x5d1bb0 */
    c->eip = 0x5d1b26u; recomp_jump(c, 0x5d1b2cu); return;
}
__attribute__((noinline)) void fn_005d1b2c(X86 *RECOMP_CTX c) {
    {   /* 005d1b2c CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d1b2eu; recomp_jump(c, 0x5d1b13u); return; }  /* 005d1b2e JNE 0x5d1b13 */
    c->eip = 0x5d1b2eu; recomp_jump(c, 0x5d1b30u); return;
}
__attribute__((noinline)) void fn_005d1b30(X86 *RECOMP_CTX c) {
    {   /* 005d1b30 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d1b30u; recomp_jump(c, 0x5d1b32u); return;
}
__attribute__((noinline)) void fn_005d1b32(X86 *RECOMP_CTX c) {
    {   /* 005d1b32 CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x110u), (uint32_t)(c->r[0]));  /* 005d1b34 MOV dword ptr [ESI + 0x110],EAX */
    if (!c->eflags_zf) { c->eip = 0x5d1b3au; recomp_jump(c, 0x5d1b42u); return; }  /* 005d1b3a JNE 0x5d1b42 */
    c->eip = 0x5d1b3au; recomp_jump(c, 0x5d1b3cu); return;
}
__attribute__((noinline)) void fn_005d1b3c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x110u), (uint32_t)(c->r[7]));  /* 005d1b3c MOV dword ptr [ESI + 0x110],EDI */
    c->eip = 0x5d1b3cu; recomp_jump(c, 0x5d1b42u); return;
}
__attribute__((noinline)) void fn_005d1b42(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d1b42 MOV ECX,ESI */
    {   /* 005d1b44 CALL 0x5d06b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1b49u);
        recomp_call(c, 0x5d06b0u);
    }
    c->eip = 0x5d1b44u; recomp_jump(c, 0x5d1b49u); return;
}
__attribute__((noinline)) void fn_005d1b49(X86 *RECOMP_CTX c) {
    c->r[7] = 0x2u;  /* 005d1b49 MOV EDI,0x2 */
    {   /* 005d1b4e PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad9530u, (uint32_t)(c->r[7]));  /* 005d1b53 MOV dword ptr [0xad9530],EDI */
    wr32(0xad92a0u, (uint32_t)(0x4u));  /* 005d1b59 MOV dword ptr [0xad92a0],0x4 */
    {   /* 005d1b63 CALL 0x490b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1b68u);
        recomp_call(c, 0x490b90u);
    }
    c->eip = 0x5d1b63u; recomp_jump(c, 0x5d1b68u); return;
}
__attribute__((noinline)) void fn_005d1b68(X86 *RECOMP_CTX c) {
    wr32(0xad5544u, (uint32_t)(0x3f800000u));  /* 005d1b68 MOV dword ptr [0xad5544],0x3f800000 */
    {   /* 005d1b72 ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 005d1b75 MOV ECX,ESI */
    wr32((c->r[6] + 0xf0u), (uint32_t)(c->r[7]));  /* 005d1b77 MOV dword ptr [ESI + 0xf0],EDI */
    wr32((c->r[6] + 0xf4u), (uint32_t)(c->r[5]));  /* 005d1b7d MOV dword ptr [ESI + 0xf4],EBP */
    wr32((c->r[6] + 0xf8u), (uint32_t)(c->r[5]));  /* 005d1b83 MOV dword ptr [ESI + 0xf8],EBP */
    wr32((c->r[6] + 0xfcu), (uint32_t)(c->r[5]));  /* 005d1b89 MOV dword ptr [ESI + 0xfc],EBP */
    {   /* 005d1b8f CALL 0x5d0200 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1b94u);
        recomp_call(c, 0x5d0200u);
    }
    c->eip = 0x5d1b8fu; recomp_jump(c, 0x5d1b94u); return;
}
__attribute__((noinline)) void fn_005d1b94(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d1b94 MOV ECX,ESI */
    {   /* 005d1b96 CALL 0x5cfc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d1b9bu);
        recomp_call(c, 0x5cfc60u);
    }
    c->eip = 0x5d1b96u; recomp_jump(c, 0x5d1b9bu); return;
}
__attribute__((noinline)) void fn_005d1b9b(X86 *RECOMP_CTX c) {
    {   /* 005d1b9b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5d1b9bu; recomp_jump(c, 0x5d1b9cu); return;
}
__attribute__((noinline)) void fn_005d1bb0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 005d1bb0 MOV EAX,EDX */
    c->eip = 0x5d1bb2u; recomp_jump(c, 0x5d1b32u); return;  /* 005d1bb2 JMP 0x5d1b32 */
}
__attribute__((noinline)) void fn_0084ce96(X86 *RECOMP_CTX c) {
    wr32(0xb4f16cu, (uint32_t)(c->r[1]));  /* 0084ce96 MOV dword ptr [0xb4f16c],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084ce9c RET */
}
__attribute__((noinline)) void fn_0084ce9d(X86 *RECOMP_CTX c) {
    wr32(0xb4f16cu, (uint32_t)(0x8u));  /* 0084ce9d MOV dword ptr [0xb4f16c],0x8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0084cea7 RET */
}
__attribute__((noinline)) void fn_0076e140(X86 *RECOMP_CTX c) {
    {   /* 0076e140 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0076e141 MOV EBP,ESP */
    {   /* 0076e143 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0076e146 SUB ESP,0xc */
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0076e149 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0076e14c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e14d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e14f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0076e150 MOV ESI,ECX */
    {   /* 0076e152 CALL 0x7dc550 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e157u);
        recomp_call(c, 0x7dc550u);
    }
    c->eip = 0x76e152u; recomp_jump(c, 0x76e157u); return;
}
__attribute__((noinline)) void fn_0076e157(X86 *RECOMP_CTX c) {
    {   /* 0076e157 XORPS XMM0,XMM0 */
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
    wr32(c->r[6], (uint32_t)(0xa41b88u));  /* 0076e15a MOV dword ptr [ESI],0xa41b88 */
    wr32((c->r[6] + 0x40u), (uint32_t)(0x3f000000u));  /* 0076e160 MOV dword ptr [ESI + 0x40],0x3f000000 */
    wr32((c->r[6] + 0x44u), (uint32_t)(0x3e99999au));  /* 0076e167 MOV dword ptr [ESI + 0x44],0x3e99999a */
    wr32((c->r[6] + 0x48u), (uint32_t)(0x437a0000u));  /* 0076e16e MOV dword ptr [ESI + 0x48],0x437a0000 */
    wr32((c->r[6] + 0x4cu), (uint32_t)(0x3f733333u));  /* 0076e175 MOV dword ptr [ESI + 0x4c],0x3f733333 */
    {   /* 0076e17c MOVAPS xmmword ptr [ESI + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x20u) + 0u, s0_);
        wr32((c->r[6] + 0x20u) + 4u, s1_);
        wr32((c->r[6] + 0x20u) + 8u, s2_);
        wr32((c->r[6] + 0x20u) + 12u, s3_);
    }
    {   /* 0076e180 MOVAPS xmmword ptr [ESI + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0x30u) + 0u, s0_);
        wr32((c->r[6] + 0x30u) + 4u, s1_);
        wr32((c->r[6] + 0x30u) + 8u, s2_);
        wr32((c->r[6] + 0x30u) + 12u, s3_);
    }
    c->r[0] = c->r[6];  /* 0076e184 MOV EAX,ESI */
    {   /* 0076e186 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 0076e187 MOV ESP,EBP */
    {   /* 0076e189 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0076e18a RET 0x4 */
}
__attribute__((noinline)) void fn_0076e250(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0076e250 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0076e254 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e255 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0076e256 MOV ESI,ECX */
    {   /* 0076e258 CALL 0x7b50f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e25du);
        recomp_call(c, 0x7b50f0u);
    }
    c->eip = 0x76e258u; recomp_jump(c, 0x76e25du); return;
}
__attribute__((noinline)) void fn_0076e25d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x18u), (uint32_t)(0x0u));  /* 0076e25d MOV dword ptr [ESI + 0x18],0x0 */
    {   /* 0076e264 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0076e265 RET 0x4 */
}
__attribute__((noinline)) void fn_0076e2a0(X86 *RECOMP_CTX c) {
    {   /* 0076e2a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e2a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0076e2a2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0076e2a6 CMP dword ptr [EDI + 0x4],0x1 */
        uint32_t ad_ = (c->r[7] + 0x4u);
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
    c->r[6] = c->r[1];  /* 0076e2aa MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x76e2acu; recomp_jump(c, 0x76e2b9u); return; }  /* 0076e2ac JNE 0x76e2b9 */
    c->eip = 0x76e2acu; recomp_jump(c, 0x76e2aeu); return;
}
__attribute__((noinline)) void fn_0076e2ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0076e2ae MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0076e2b2 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0076e2b5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76e2b7u; recomp_jump(c, 0x76e2c0u); return; }  /* 0076e2b7 JE 0x76e2c0 */
    c->eip = 0x76e2b7u; recomp_jump(c, 0x76e2b9u); return;
}
__attribute__((noinline)) void fn_0076e2b9(X86 *RECOMP_CTX c) {
    {   /* 0076e2b9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0076e2ba XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0076e2bc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0076e2bd RET 0x8 */
}
__attribute__((noinline)) void fn_0076e2c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0076e2c0 MOV ECX,dword ptr [0xb49468] */
    c->r[2] = rd32(c->r[1]);  /* 0076e2c6 MOV EDX,dword ptr [ECX] */
    {   /* 0076e2c8 PUSH 0x26 */
        uint32_t v_ = 0x26u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e2ca PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e2cc CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x76e2cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x76e2ccu; recomp_jump(c, 0x76e2cfu); return;
}
__attribute__((noinline)) void fn_0076e2cf(X86 *RECOMP_CTX c) {
    wr16((c->r[0] + 0x4u), (uint16_t)(0x50u));  /* 0076e2cf MOV word ptr [EAX + 0x4],0x50 */
    c->r[1] = rd32(c->r[7]);  /* 0076e2d5 MOV ECX,dword ptr [EDI] */
    c->r[2] = rd32(c->r[1]);  /* 0076e2d7 MOV EDX,dword ptr [ECX] */
    {   /* 0076e2d9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0076e2da MOV ECX,EAX */
    {   /* 0076e2dc CALL 0x76e140 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e2e1u);
        recomp_call(c, 0x76e140u);
    }
    c->eip = 0x76e2dcu; recomp_jump(c, 0x76e2e1u); return;
}
__attribute__((noinline)) void fn_0076e2e1(X86 *RECOMP_CTX c) {
    {   /* 0076e2e1 MOVAPS XMM0,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0076e2e5 MOVAPS xmmword ptr [EAX + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x20u) + 0u, s0_);
        wr32((c->r[0] + 0x20u) + 4u, s1_);
        wr32((c->r[0] + 0x20u) + 8u, s2_);
        wr32((c->r[0] + 0x20u) + 12u, s3_);
    }
    {   /* 0076e2e9 MOVAPS XMM0,xmmword ptr [ESI + 0x30] */
        uint32_t s0_ = rd32((c->r[6] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x30u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0076e2ed MOVAPS xmmword ptr [EAX + 0x30],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[0] + 0x30u) + 0u, s0_);
        wr32((c->r[0] + 0x30u) + 4u, s1_);
        wr32((c->r[0] + 0x30u) + 8u, s2_);
        wr32((c->r[0] + 0x30u) + 12u, s3_);
    }
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0076e2f1 MOV ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[0] + 0x40u), (uint32_t)(c->r[1]));  /* 0076e2f4 MOV dword ptr [EAX + 0x40],ECX */
    c->r[2] = rd32((c->r[6] + 0x44u));  /* 0076e2f7 MOV EDX,dword ptr [ESI + 0x44] */
    wr32((c->r[0] + 0x44u), (uint32_t)(c->r[2]));  /* 0076e2fa MOV dword ptr [EAX + 0x44],EDX */
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 0076e2fd MOV ECX,dword ptr [ESI + 0x48] */
    wr32((c->r[0] + 0x48u), (uint32_t)(c->r[1]));  /* 0076e300 MOV dword ptr [EAX + 0x48],ECX */
    c->r[2] = rd32((c->r[6] + 0x4cu));  /* 0076e303 MOV EDX,dword ptr [ESI + 0x4c] */
    wr32((c->r[0] + 0x4cu), (uint32_t)(c->r[2]));  /* 0076e306 MOV dword ptr [EAX + 0x4c],EDX */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0076e309 MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 0076e30c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0076e30d MOV dword ptr [EAX + 0x10],ECX */
    {   /* 0076e310 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0076e311 RET 0x8 */
}
__attribute__((noinline)) void fn_0076e320(X86 *RECOMP_CTX c) {
    {   /* 0076e320 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0076e321 MOV EBP,ESP */
    {   /* 0076e323 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0076e326 SUB ESP,0x164 */
        uint32_t a_ = c->r[4], b_ = 0x164u;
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
    {   /* 0076e32c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e32d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e32e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0076e32f MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x18u));  /* 0076e331 MOV ESI,dword ptr [EDI + 0x18] */
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0076e334 MOV ECX,dword ptr [ESI + 0x50] */
    c->r[0] = (c->r[7] + 0x20u);  /* 0076e337 LEA EAX,dword ptr [EDI + 0x20] */
    {   /* 0076e33a ADD ECX,0x10 */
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
    {   /* 0076e33d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e33e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0076e33f LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0076e343 CALL 0x718d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e348u);
        recomp_call(c, 0x718d20u);
    }
    c->eip = 0x76e343u; recomp_jump(c, 0x76e348u); return;
}
__attribute__((noinline)) void fn_0076e348(X86 *RECOMP_CTX c) {
    {   /* 0076e348 MOVAPS XMM0,xmmword ptr [ESP + 0x20] */
        uint32_t s0_ = rd32((c->r[4] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 0076e34d MOV EAX,dword ptr [ESI + 0x50] */
    {   /* 0076e350 MOVAPS XMM2,xmmword ptr [EDI + 0x30] */
        uint32_t s0_ = rd32((c->r[7] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x30u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[2] = rd32((c->r[0] + 0xc0u));  /* 0076e354 MOV EDX,dword ptr [EAX + 0xc0] */
    {   /* 0076e35a MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0076e35d SUBPS XMM1,XMM2 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0076e360 MOVAPS xmmword ptr [ESP + 0x70],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x70u) + 0u, s0_);
        wr32((c->r[4] + 0x70u) + 4u, s1_);
        wr32((c->r[4] + 0x70u) + 8u, s2_);
        wr32((c->r[4] + 0x70u) + 12u, s3_);
    }
    {   /* 0076e365 MOVAPS XMM1,xmmword ptr [EAX + 0x60] */
        uint32_t s0_ = rd32((c->r[0] + 0x60u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x60u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x60u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x60u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x30u);  /* 0076e369 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0076e36d SUBPS XMM0,XMM1 */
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
    {   /* 0076e370 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xb4u);  /* 0076e371 LEA ECX,dword ptr [ESP + 0xb4] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0076e378 MOV dword ptr [ESP + 0x10],EDX */
    {   /* 0076e37c MOVAPS xmmword ptr [ESP + 0x34],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x34u) + 0u, s0_);
        wr32((c->r[4] + 0x34u) + 4u, s1_);
        wr32((c->r[4] + 0x34u) + 8u, s2_);
        wr32((c->r[4] + 0x34u) + 12u, s3_);
    }
    {   /* 0076e381 CALL 0x7a6b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e386u);
        recomp_call(c, 0x7a6b40u);
    }
    c->eip = 0x76e381u; recomp_jump(c, 0x76e386u); return;
}
__attribute__((noinline)) void fn_0076e386(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0076e386 MOV ECX,dword ptr [ESI + 0x50] */
    c->r[2] = rd32(c->r[1]);  /* 0076e389 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x110u);  /* 0076e38b LEA EAX,dword ptr [ESP + 0x110] */
    {   /* 0076e392 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e393 CALL dword ptr [EDX + 0x3c] */
        uint32_t t_ = rd32((c->r[2] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x76e396u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x76e393u; recomp_jump(c, 0x76e396u); return;
}
__attribute__((noinline)) void fn_0076e396(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0076e396 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0076e39a XORPS XMM0,XMM0 */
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
    c->r[2] = c->r[1];  /* 0076e39d MOV EDX,ECX */
    c->r[0] = c->r[1];  /* 0076e39f MOV EAX,ECX */
    {   /* 0076e3a1 MOVAPS xmmword ptr [ESP + 0x40],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x40u) + 0u, s0_);
        wr32((c->r[4] + 0x40u) + 4u, s1_);
        wr32((c->r[4] + 0x40u) + 8u, s2_);
        wr32((c->r[4] + 0x40u) + 12u, s3_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[1]));  /* 0076e3a6 MOV dword ptr [ESP + 0x40],ECX */
    {   /* 0076e3aa MOVAPS xmmword ptr [ESP + 0x50],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x50u) + 0u, s0_);
        wr32((c->r[4] + 0x50u) + 4u, s1_);
        wr32((c->r[4] + 0x50u) + 8u, s2_);
        wr32((c->r[4] + 0x50u) + 12u, s3_);
    }
    c->r[1] = (c->r[4] + 0x110u);  /* 0076e3af LEA ECX,dword ptr [ESP + 0x110] */
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[2]));  /* 0076e3b6 MOV dword ptr [ESP + 0x54],EDX */
    {   /* 0076e3ba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xb4u);  /* 0076e3bb LEA EDX,dword ptr [ESP + 0xb4] */
    {   /* 0076e3c2 MOVAPS xmmword ptr [ESP + 0x64],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x64u) + 0u, s0_);
        wr32((c->r[4] + 0x64u) + 4u, s1_);
        wr32((c->r[4] + 0x64u) + 8u, s2_);
        wr32((c->r[4] + 0x64u) + 12u, s3_);
    }
    {   /* 0076e3c7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xe8u);  /* 0076e3c8 LEA ECX,dword ptr [ESP + 0xe8] */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[0]));  /* 0076e3cf MOV dword ptr [ESP + 0x70],EAX */
    {   /* 0076e3d3 CALL 0x7a6a20 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e3d8u);
        recomp_call(c, 0x7a6a20u);
    }
    c->eip = 0x76e3d3u; recomp_jump(c, 0x76e3d8u); return;
}
__attribute__((noinline)) void fn_0076e3d8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xb0u);  /* 0076e3d8 LEA EAX,dword ptr [ESP + 0xb0] */
    {   /* 0076e3df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xe4u);  /* 0076e3e0 LEA ECX,dword ptr [ESP + 0xe4] */
    {   /* 0076e3e7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x148u);  /* 0076e3e8 LEA ECX,dword ptr [ESP + 0x148] */
    {   /* 0076e3ef CALL 0x7a6a20 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e3f4u);
        recomp_call(c, 0x7a6a20u);
    }
    c->eip = 0x76e3efu; recomp_jump(c, 0x76e3f4u); return;
}
__attribute__((noinline)) void fn_0076e3f4(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x140u);  /* 0076e3f4 LEA EDX,dword ptr [ESP + 0x140] */
    {   /* 0076e3fb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0076e3fc LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0076e400 CALL 0x7a6990 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e405u);
        recomp_call(c, 0x7a6990u);
    }
    c->eip = 0x76e400u; recomp_jump(c, 0x76e405u); return;
}
__attribute__((noinline)) void fn_0076e405(X86 *RECOMP_CTX c) {
    {   /* 0076e405 PUSH 0x33d6bf95 */
        uint32_t v_ = 0x33d6bf95u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0076e40a LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0076e40e CALL 0x7a6820 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e413u);
        recomp_call(c, 0x7a6820u);
    }
    c->eip = 0x76e40eu; recomp_jump(c, 0x76e413u); return;
}
__attribute__((noinline)) void fn_0076e413(X86 *RECOMP_CTX c) {
    {   /* 0076e413 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x76e415u; recomp_jump(c, 0x76e59bu); return; }  /* 0076e415 JNE 0x76e59b */
    c->eip = 0x76e415u; recomp_jump(c, 0x76e41bu); return;
}
__attribute__((noinline)) void fn_0076e41b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4cu));  /* 0076e41b MOV EAX,dword ptr [EDI + 0x4c] */
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0076e41e MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 0076e421 MOVAPS XMM1,xmmword ptr [ECX + 0xd0] */
        uint32_t s0_ = rd32((c->r[1] + 0xd0u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0xd0u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0xd0u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0xd0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0076e428 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0076e42c MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0076e432 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0076e435 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 0076e439 MULPS XMM2,XMM1 */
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
    c->r[1] = c->r[6];  /* 0076e43c MOV ECX,ESI */
    {   /* 0076e43e MOVAPS xmmword ptr [ESP + 0x90],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0x90u) + 0u, s0_);
        wr32((c->r[4] + 0x90u) + 4u, s1_);
        wr32((c->r[4] + 0x90u) + 8u, s2_);
        wr32((c->r[4] + 0x90u) + 12u, s3_);
    }
    {   /* 0076e446 CALL 0x73fcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e44bu);
        recomp_call(c, 0x73fcf0u);
    }
    c->eip = 0x76e446u; recomp_jump(c, 0x76e44bu); return;
}
__attribute__((noinline)) void fn_0076e44b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0076e44b MOV ECX,dword ptr [ESI + 0x50] */
    c->r[2] = rd32(c->r[1]);  /* 0076e44e MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x90u);  /* 0076e450 LEA EAX,dword ptr [ESP + 0x90] */
    {   /* 0076e457 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e458 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x76e45bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x76e458u; recomp_jump(c, 0x76e45bu); return;
}
__attribute__((noinline)) void fn_0076e45b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4cu));  /* 0076e45b MOV ECX,dword ptr [EDI + 0x4c] */
    c->r[2] = rd32((c->r[6] + 0x50u));  /* 0076e45e MOV EDX,dword ptr [ESI + 0x50] */
    {   /* 0076e461 MOVAPS XMM1,xmmword ptr [EDX + 0xe0] */
        uint32_t s0_ = rd32((c->r[2] + 0xe0u) + 0u);
        uint32_t s1_ = rd32((c->r[2] + 0xe0u) + 4u);
        uint32_t s2_ = rd32((c->r[2] + 0xe0u) + 8u);
        uint32_t s3_ = rd32((c->r[2] + 0xe0u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0076e468 MOV dword ptr [ESP + 0xc],ECX */
    {   /* 0076e46c MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0076e472 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0076e475 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 0076e479 MULPS XMM2,XMM1 */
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
    c->r[1] = c->r[6];  /* 0076e47c MOV ECX,ESI */
    {   /* 0076e47e MOVAPS xmmword ptr [ESP + 0xa0],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0xa0u) + 0u, s0_);
        wr32((c->r[4] + 0xa0u) + 4u, s1_);
        wr32((c->r[4] + 0xa0u) + 8u, s2_);
        wr32((c->r[4] + 0xa0u) + 12u, s3_);
    }
    {   /* 0076e486 CALL 0x73fcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e48bu);
        recomp_call(c, 0x73fcf0u);
    }
    c->eip = 0x76e486u; recomp_jump(c, 0x76e48bu); return;
}
__attribute__((noinline)) void fn_0076e48b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0076e48b MOV ECX,dword ptr [ESI + 0x50] */
    c->r[0] = rd32(c->r[1]);  /* 0076e48e MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[4] + 0xa0u);  /* 0076e490 LEA EDX,dword ptr [ESP + 0xa0] */
    {   /* 0076e497 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e498 CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x76e49bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x76e498u; recomp_jump(c, 0x76e49bu); return;
}
__attribute__((noinline)) void fn_0076e49b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x30u);  /* 0076e49b LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0076e49f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0076e4a0 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0076e4a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0076e4a5 MOV ECX,ESI */
    {   /* 0076e4a7 CALL 0x753700 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e4acu);
        recomp_call(c, 0x753700u);
    }
    c->eip = 0x76e4a7u; recomp_jump(c, 0x76e4acu); return;
}
__attribute__((noinline)) void fn_0076e4ac(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x44u)));  /* 0076e4ac FLD float ptr [EDI + 0x44] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0076e4af MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 0076e4b2 FMUL float ptr [EBX + 0xc] */
        double v_ = (double)rdf32((c->r[3] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = rd32((c->r[7] + 0x40u));  /* 0076e4b5 MOV EDX,dword ptr [EDI + 0x40] */
    {   /* 0076e4b8 MOVAPS XMM2,xmmword ptr [ESP + 0x30] */
        uint32_t s0_ = rd32((c->r[4] + 0x30u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x30u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x30u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x30u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0x80u);  /* 0076e4bd LEA EAX,dword ptr [ESP + 0x80] */
    {   /* 0076e4c4 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0076e4c8 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 0076e4ce MOV dword ptr [ESP + 0xc],EDX */
    {   /* 0076e4d2 MOVSS XMM1,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 1, rdf32((c->r[4] + 0xcu)));
        c->xmm[1][1] = 0u;
        c->xmm[1][2] = 0u;
        c->xmm[1][3] = 0u;
    }
    {   /* 0076e4d8 MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 0076e4db SHUFPS XMM3,XMM1,0x0 */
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
    {   /* 0076e4df MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0076e4e2 SHUFPS XMM1,XMM0,0x0 */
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
    {   /* 0076e4e6 MULPS XMM1,xmmword ptr [ESP + 0x70] */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x70u) + 0u));
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x70u) + 4u));
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x70u) + 8u));
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x70u) + 12u));
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 0076e4eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0076e4ec LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0076e4f0 MULPS XMM3,XMM2 */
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
    {   /* 0076e4f3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e4f4 ADDPS XMM1,XMM3 */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ + b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ + b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ + b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ + b3_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0076e4f7 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0076e4fb MOVAPS xmmword ptr [ESP + 0x88],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x88u) + 0u, s0_);
        wr32((c->r[4] + 0x88u) + 4u, s1_);
        wr32((c->r[4] + 0x88u) + 8u, s2_);
        wr32((c->r[4] + 0x88u) + 12u, s3_);
    }
    {   /* 0076e503 CALL 0x718df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e508u);
        recomp_call(c, 0x718df0u);
    }
    c->eip = 0x76e503u; recomp_jump(c, 0x76e508u); return;
}
__attribute__((noinline)) void fn_0076e508(X86 *RECOMP_CTX c) {
    {   /* 0076e508 MOVAPS XMM1,xmmword ptr [0xa3cf00] */
        uint32_t s0_ = rd32(0xa3cf00u + 0u);
        uint32_t s1_ = rd32(0xa3cf00u + 4u);
        uint32_t s2_ = rd32(0xa3cf00u + 8u);
        uint32_t s3_ = rd32(0xa3cf00u + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0076e50f MOVAPS XMM0,xmmword ptr [ESP + 0x10] */
        uint32_t s0_ = rd32((c->r[4] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0076e514 XORPS XMM0,XMM1 */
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
    {   /* 0076e517 MOVAPS xmmword ptr [ESP + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[4] + 0x10u) + 0u, s0_);
        wr32((c->r[4] + 0x10u) + 4u, s1_);
        wr32((c->r[4] + 0x10u) + 8u, s2_);
        wr32((c->r[4] + 0x10u) + 12u, s3_);
    }
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0076e51c MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 0076e51f MULPS XMM0,XMM0 */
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
    {   /* 0076e522 MOVAPS XMM1,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0076e525 SHUFPS XMM1,XMM0,0x55 */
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
    {   /* 0076e529 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    xmm_set_f32(c, 1, xmm_f32(c, 1) + xmm_f32(c, 0));  /* 0076e52c ADDSS XMM1,XMM0 */
    {   /* 0076e530 SHUFPS XMM2,XMM0,0xaa */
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
    c->r[2] = (c->r[4] + 0xcu);  /* 0076e534 LEA EDX,dword ptr [ESP + 0xc] */
    xmm_set_f32(c, 2, xmm_f32(c, 2) + xmm_f32(c, 1));  /* 0076e538 ADDSS XMM2,XMM1 */
    wrf32(c->r[2], xmm_f32(c, 2));  /* 0076e53c MOVSS dword ptr [EDX],XMM2 */
    {   /* 0076e540 CALL 0x72b0f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e545u);
        recomp_call(c, 0x72b0f0u);
    }
    c->eip = 0x76e540u; recomp_jump(c, 0x76e545u); return;
}
__attribute__((noinline)) void fn_0076e545(X86 *RECOMP_CTX c) {
    {   /* 0076e545 FMUL float ptr [EDI + 0x48] */
        double v_ = (double)rdf32((c->r[7] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0076e548 FMUL float ptr [EBX + 0x8] */
        double v_ = (double)rdf32((c->r[3] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 0);  /* 0076e54b FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0076e54d FMUL ST1 */
    {   /* 0076e54f FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0076e553 FNSTSW AX */
    {   /* 0076e555 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x76e558u; recomp_jump(c, 0x76e580u); return; }  /* 0076e558 JP 0x76e580 */
    c->eip = 0x76e558u; recomp_jump(c, 0x76e55au); return;
}
__attribute__((noinline)) void fn_0076e55a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0076e55a FLD float ptr [ESP + 0xc] */
    {   /* 0076e55e MOVAPS XMM1,xmmword ptr [ESP + 0x10] */
        uint32_t s0_ = rd32((c->r[4] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0076e563 FSQRT */
    fset(c, 0, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));  /* 0076e565 FDIVR ST1 */
    {   /* 0076e567 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0076e56b MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0076e571 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0076e574 SHUFPS XMM2,XMM0,0x0 */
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
    {   /* 0076e578 MULPS XMM2,XMM1 */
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
    {   /* 0076e57b MOVAPS xmmword ptr [ESP + 0x10],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0x10u) + 0u, s0_);
        wr32((c->r[4] + 0x10u) + 4u, s1_);
        wr32((c->r[4] + 0x10u) + 8u, s2_);
        wr32((c->r[4] + 0x10u) + 12u, s3_);
    }
    c->eip = 0x76e57bu; recomp_jump(c, 0x76e580u); return;
}
__attribute__((noinline)) void fn_0076e580(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0076e580 MOV ECX,ESI */
    fdrop(c);  /* 0076e582 FSTP ST0 */
    {   /* 0076e584 CALL 0x73fcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76e589u);
        recomp_call(c, 0x73fcf0u);
    }
    c->eip = 0x76e584u; recomp_jump(c, 0x76e589u); return;
}
__attribute__((noinline)) void fn_0076e589(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0076e589 MOV ECX,dword ptr [ESI + 0x50] */
    c->r[0] = rd32(c->r[1]);  /* 0076e58c MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[4] + 0x20u);  /* 0076e58e LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0076e592 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0076e593 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0076e597 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076e598 CALL dword ptr [EAX + 0x60] */
        uint32_t t_ = rd32((c->r[0] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x76e59bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x76e598u; recomp_jump(c, 0x76e59bu); return;
}
__attribute__((noinline)) void fn_0076e59b(X86 *RECOMP_CTX c) {
    {   /* 0076e59b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0076e59c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0076e59d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0076e59e MOV ESP,EBP */
    {   /* 0076e5a0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0076e5a1 RET 0x4 */
}
__attribute__((noinline)) void fn_007a6820(X86 *RECOMP_CTX c) {
    {   /* 007a6820 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007a6821 MOV EBP,ESP */
    {   /* 007a6823 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007a6826 SUB ESP,0x30 */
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
    {   /* 007a6829 MOVAPS XMM0,xmmword ptr [ECX + 0x20] */
        uint32_t s0_ = rd32((c->r[1] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007a682d MOVAPS XMM1,xmmword ptr [ECX + 0x10] */
        uint32_t s0_ = rd32((c->r[1] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007a6831 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007a6834 SHUFPS XMM2,XMM0,0xc9 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d1_;
        c->xmm[2][1] = d2_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007a6838 MOVAPS XMM3,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007a683b SHUFPS XMM3,XMM1,0xd2 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[3][0] = d2_;
        c->xmm[3][1] = d0_;
        c->xmm[3][2] = s1_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007a683f MULPS XMM3,XMM2 */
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
    {   /* 007a6842 MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007a6845 SHUFPS XMM2,XMM0,0xd2 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d2_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s1_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007a6849 MOVAPS XMM0,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007a684c SHUFPS XMM0,XMM1,0xc9 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[0][0] = d1_;
        c->xmm[0][1] = d2_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007a6850 MOVAPS XMM5,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[5][0] = s0_;
        c->xmm[5][1] = s1_;
        c->xmm[5][2] = s2_;
        c->xmm[5][3] = s3_;
    }
    {   /* 007a6853 MOVAPS XMM0,xmmword ptr [ECX + 0x10] */
        uint32_t s0_ = rd32((c->r[1] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007a6857 MOVAPS XMM6,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007a685a SHUFPS XMM6,XMM0,0xd2 */
        uint32_t d0_ = c->xmm[6][0];
        uint32_t d1_ = c->xmm[6][1];
        uint32_t d2_ = c->xmm[6][2];
        uint32_t d3_ = c->xmm[6][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = d2_;
        c->xmm[6][1] = d0_;
        c->xmm[6][2] = s1_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007a685e MOVAPS xmmword ptr [ESP + 0x20],XMM6 */
        uint32_t s0_ = c->xmm[6][0];
        uint32_t s1_ = c->xmm[6][1];
        uint32_t s2_ = c->xmm[6][2];
        uint32_t s3_ = c->xmm[6][3];
        wr32((c->r[4] + 0x20u) + 0u, s0_);
        wr32((c->r[4] + 0x20u) + 4u, s1_);
        wr32((c->r[4] + 0x20u) + 8u, s2_);
        wr32((c->r[4] + 0x20u) + 12u, s3_);
    }
    {   /* 007a6863 MOVAPS XMM4,xmmword ptr [ECX + 0x20] */
        uint32_t s0_ = rd32((c->r[1] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x20u) + 12u);
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 007a6867 MOVAPS XMM6,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007a686a SHUFPS XMM6,XMM0,0xc9 */
        uint32_t d0_ = c->xmm[6][0];
        uint32_t d1_ = c->xmm[6][1];
        uint32_t d2_ = c->xmm[6][2];
        uint32_t d3_ = c->xmm[6][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = d1_;
        c->xmm[6][1] = d2_;
        c->xmm[6][2] = s0_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007a686e MOVAPS XMM0,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007a6871 MOVAPS xmmword ptr [ESP + 0x10],XMM6 */
        uint32_t s0_ = c->xmm[6][0];
        uint32_t s1_ = c->xmm[6][1];
        uint32_t s2_ = c->xmm[6][2];
        uint32_t s3_ = c->xmm[6][3];
        wr32((c->r[4] + 0x10u) + 0u, s0_);
        wr32((c->r[4] + 0x10u) + 4u, s1_);
        wr32((c->r[4] + 0x10u) + 8u, s2_);
        wr32((c->r[4] + 0x10u) + 12u, s3_);
    }
    {   /* 007a6876 MULPS XMM5,XMM2 */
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
    {   /* 007a6879 MOVAPS XMM2,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007a687c SUBPS XMM5,XMM3 */
        float a0_ = sse_float(c->xmm[5][0]);
        float b0_ = sse_float(c->xmm[3][0]);
        float a1_ = sse_float(c->xmm[5][1]);
        float b1_ = sse_float(c->xmm[3][1]);
        float a2_ = sse_float(c->xmm[5][2]);
        float b2_ = sse_float(c->xmm[3][2]);
        float a3_ = sse_float(c->xmm[5][3]);
        float b3_ = sse_float(c->xmm[3][3]);
        c->xmm[5][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[5][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[5][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[5][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 007a687f MULPS XMM0,XMM5 */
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
    {   /* 007a6882 MOVAPS XMM6,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007a6885 SHUFPS XMM6,XMM0,0x55 */
        uint32_t d0_ = c->xmm[6][0];
        uint32_t d1_ = c->xmm[6][1];
        uint32_t d2_ = c->xmm[6][2];
        uint32_t d3_ = c->xmm[6][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = d1_;
        c->xmm[6][1] = d1_;
        c->xmm[6][2] = s1_;
        c->xmm[6][3] = s1_;
    }
    xmm_set_f32(c, 6, xmm_f32(c, 6) + xmm_f32(c, 0));  /* 007a6889 ADDSS XMM6,XMM0 */
    {   /* 007a688d MOVAPS XMM7,XMM6 */
        uint32_t s0_ = c->xmm[6][0];
        uint32_t s1_ = c->xmm[6][1];
        uint32_t s2_ = c->xmm[6][2];
        uint32_t s3_ = c->xmm[6][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 007a6890 MOVAPS XMM6,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 007a6893 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 007a6897 SHUFPS XMM6,XMM0,0xaa */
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
    xmm_set_f32(c, 6, xmm_f32(c, 6) + xmm_f32(c, 7));  /* 007a689b ADDSS XMM6,XMM7 */
    wrf32(c->r[0], xmm_f32(c, 6));  /* 007a689f MOVSS dword ptr [EAX],XMM6 */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 007a68a3 FLD float ptr [ESP + 0xc] */
    fset(c, 0, fabs(ST(c, 0)));  /* 007a68a7 FABS */
    {   /* 007a68a9 MOVAPS XMM1,XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    { const uint32_t left_ = rd32((c->r[5] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007a68b2 MOVAPS XMM3,XMM4 */
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007a68b5 SHUFPS XMM1,XMM2,0xd2 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[1][0] = d2_;
        c->xmm[1][1] = d0_;
        c->xmm[1][2] = s1_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007a68b9 SHUFPS XMM3,XMM4,0xc9 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[3][0] = d1_;
        c->xmm[3][1] = d2_;
        c->xmm[3][2] = s0_;
        c->xmm[3][3] = s3_;
    }
    {   /* 007a68bd FMUL float ptr [EBP + 0x8] */
        double v_ = (double)rdf32((c->r[5] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007a68c0 SHUFPS XMM2,XMM2,0xc9 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        c->xmm[2][0] = d1_;
        c->xmm[2][1] = d2_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007a68c4 SHUFPS XMM4,XMM4,0xd2 */
        uint32_t d0_ = c->xmm[4][0];
        uint32_t d1_ = c->xmm[4][1];
        uint32_t d2_ = c->xmm[4][2];
        uint32_t d3_ = c->xmm[4][3];
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        c->xmm[4][0] = d2_;
        c->xmm[4][1] = d0_;
        c->xmm[4][2] = s1_;
        c->xmm[4][3] = s3_;
    }
    {   /* 007a68c8 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007a68ca FNSTSW AX */
    {   /* 007a68cc TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7a68cfu; recomp_jump(c, 0x7a6943u); return; }  /* 007a68cf JP 0x7a6943 */
    c->eip = 0x7a68cfu; recomp_jump(c, 0x7a68d1u); return;
}
__attribute__((noinline)) void fn_007a68d1(X86 *RECOMP_CTX c) {
    {   /* 007a68d1 MULPS XMM4,XMM2 */
        float a0_ = sse_float(c->xmm[4][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[4][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[4][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[4][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        c->xmm[4][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[4][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[4][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[4][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007a68d4 MULPS XMM2,xmmword ptr [ESP + 0x20] */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x20u) + 0u));
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x20u) + 4u));
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x20u) + 8u));
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x20u) + 12u));
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x3f800000u));  /* 007a68d9 MOV dword ptr [ESP + 0xc],0x3f800000 */
    {   /* 007a68e1 MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    xmm_set_f32(c, 0, xmm_f32(c, 0) / xmm_f32(c, 6));  /* 007a68e7 DIVSS XMM0,XMM6 */
    {   /* 007a68eb SHUFPS XMM0,XMM0,0x0 */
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
    {   /* 007a68ef MULPS XMM3,XMM1 */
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
    {   /* 007a68f2 MULPS XMM1,xmmword ptr [ESP + 0x10] */
        float a0_ = sse_float(c->xmm[1][0]);
        float b0_ = sse_float(rd32((c->r[4] + 0x10u) + 0u));
        float a1_ = sse_float(c->xmm[1][1]);
        float b1_ = sse_float(rd32((c->r[4] + 0x10u) + 4u));
        float a2_ = sse_float(c->xmm[1][2]);
        float b2_ = sse_float(rd32((c->r[4] + 0x10u) + 8u));
        float a3_ = sse_float(c->xmm[1][3]);
        float b3_ = sse_float(rd32((c->r[4] + 0x10u) + 12u));
        c->xmm[1][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[1][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[1][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[1][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007a68f7 MOVAPS XMM6,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[6][0] = s0_;
        c->xmm[6][1] = s1_;
        c->xmm[6][2] = s2_;
        c->xmm[6][3] = s3_;
    }
    {   /* 007a68fa SUBPS XMM3,XMM4 */
        float a0_ = sse_float(c->xmm[3][0]);
        float b0_ = sse_float(c->xmm[4][0]);
        float a1_ = sse_float(c->xmm[3][1]);
        float b1_ = sse_float(c->xmm[4][1]);
        float a2_ = sse_float(c->xmm[3][2]);
        float b2_ = sse_float(c->xmm[4][2]);
        float a3_ = sse_float(c->xmm[3][3]);
        float b3_ = sse_float(c->xmm[4][3]);
        c->xmm[3][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[3][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[3][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[3][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 007a68fd MOVAPS XMM4,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[4][0] = s0_;
        c->xmm[4][1] = s1_;
        c->xmm[4][2] = s2_;
        c->xmm[4][3] = s3_;
    }
    {   /* 007a6900 MULPS XMM6,XMM5 */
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
    {   /* 007a6903 MOVAPS xmmword ptr [ECX],XMM6 */
        uint32_t s0_ = c->xmm[6][0];
        uint32_t s1_ = c->xmm[6][1];
        uint32_t s2_ = c->xmm[6][2];
        uint32_t s3_ = c->xmm[6][3];
        wr32(c->r[1] + 0u, s0_);
        wr32(c->r[1] + 4u, s1_);
        wr32(c->r[1] + 8u, s2_);
        wr32(c->r[1] + 12u, s3_);
    }
    {   /* 007a6906 MULPS XMM4,XMM3 */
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
    {   /* 007a6909 MOVAPS xmmword ptr [ECX + 0x10],XMM4 */
        uint32_t s0_ = c->xmm[4][0];
        uint32_t s1_ = c->xmm[4][1];
        uint32_t s2_ = c->xmm[4][2];
        uint32_t s3_ = c->xmm[4][3];
        wr32((c->r[1] + 0x10u) + 0u, s0_);
        wr32((c->r[1] + 0x10u) + 4u, s1_);
        wr32((c->r[1] + 0x10u) + 8u, s2_);
        wr32((c->r[1] + 0x10u) + 12u, s3_);
    }
    {   /* 007a690d SUBPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 007a6910 MULPS XMM0,XMM2 */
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
    {   /* 007a6913 MOVAPS xmmword ptr [ECX + 0x20],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[1] + 0x20u) + 0u, s0_);
        wr32((c->r[1] + 0x20u) + 4u, s1_);
        wr32((c->r[1] + 0x20u) + 8u, s2_);
        wr32((c->r[1] + 0x20u) + 12u, s3_);
    }
    fpush(c, (double)rdf32((c->r[1] + 0x10u)));  /* 007a6917 FLD float ptr [ECX + 0x10] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 007a691a MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[2]));  /* 007a691d MOV dword ptr [ECX + 0x10],EDX */
    {   /* 007a6920 FSTP float ptr [ECX + 0x4] */
        wrf32((c->r[1] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 007a6923 MOV EAX,dword ptr [ECX + 0x8] */
    fpush(c, (double)rdf32((c->r[1] + 0x20u)));  /* 007a6926 FLD float ptr [ECX + 0x20] */
    wr32((c->r[1] + 0x20u), (uint32_t)(c->r[0]));  /* 007a6929 MOV dword ptr [ECX + 0x20],EAX */
    {   /* 007a692c FSTP float ptr [ECX + 0x8] */
        wrf32((c->r[1] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[1] + 0x18u));  /* 007a692f MOV EDX,dword ptr [ECX + 0x18] */
    fpush(c, (double)rdf32((c->r[1] + 0x24u)));  /* 007a6932 FLD float ptr [ECX + 0x24] */
    wr32((c->r[1] + 0x24u), (uint32_t)(c->r[2]));  /* 007a6935 MOV dword ptr [ECX + 0x24],EDX */
    {   /* 007a6938 FSTP float ptr [ECX + 0x18] */
        wrf32((c->r[1] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007a693b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[5];  /* 007a693d MOV ESP,EBP */
    {   /* 007a693f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a6940 RET 0x4 */
}
__attribute__((noinline)) void fn_007a6943(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 007a6943 MOV EAX,0x1 */
    c->r[4] = c->r[5];  /* 007a6948 MOV ESP,EBP */
    {   /* 007a694a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a694b RET 0x4 */
}
__attribute__((noinline)) void fn_007a6990(X86 *RECOMP_CTX c) {
    {   /* 007a6990 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007a6991 MOV EBP,ESP */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007a6993 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007a6996 MOVAPS XMM0,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007a6999 MOVAPS XMM1,xmmword ptr [ECX] */
        uint32_t s0_ = rd32(c->r[1] + 0u);
        uint32_t s1_ = rd32(c->r[1] + 4u);
        uint32_t s2_ = rd32(c->r[1] + 8u);
        uint32_t s3_ = rd32(c->r[1] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007a699c SUBPS XMM1,XMM0 */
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
    {   /* 007a699f MOVAPS xmmword ptr [ECX],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32(c->r[1] + 0u, s0_);
        wr32(c->r[1] + 4u, s1_);
        wr32(c->r[1] + 8u, s2_);
        wr32(c->r[1] + 12u, s3_);
    }
    {   /* 007a69a2 MOVAPS XMM0,xmmword ptr [EAX + 0x10] */
        uint32_t s0_ = rd32((c->r[0] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x10u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007a69a6 MOVAPS XMM1,xmmword ptr [ECX + 0x10] */
        uint32_t s0_ = rd32((c->r[1] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x10u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007a69aa SUBPS XMM1,XMM0 */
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
    {   /* 007a69ad MOVAPS xmmword ptr [ECX + 0x10],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[1] + 0x10u) + 0u, s0_);
        wr32((c->r[1] + 0x10u) + 4u, s1_);
        wr32((c->r[1] + 0x10u) + 8u, s2_);
        wr32((c->r[1] + 0x10u) + 12u, s3_);
    }
    {   /* 007a69b1 MOVAPS XMM0,xmmword ptr [EAX + 0x20] */
        uint32_t s0_ = rd32((c->r[0] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[0] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[0] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[0] + 0x20u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 007a69b5 MOVAPS XMM1,xmmword ptr [ECX + 0x20] */
        uint32_t s0_ = rd32((c->r[1] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007a69b9 SUBPS XMM1,XMM0 */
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
    {   /* 007a69bc AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007a69bf MOVAPS xmmword ptr [ECX + 0x20],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[1] + 0x20u) + 0u, s0_);
        wr32((c->r[1] + 0x20u) + 4u, s1_);
        wr32((c->r[1] + 0x20u) + 8u, s2_);
        wr32((c->r[1] + 0x20u) + 12u, s3_);
    }
    c->r[4] = c->r[5];  /* 007a69c3 MOV ESP,EBP */
    {   /* 007a69c5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a69c6 RET 0x4 */
}
__attribute__((noinline)) void fn_007a6b40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 007a6b40 MOV EAX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 007a6b44 FLD float ptr [EAX + 0x4] */
    {   /* 007a6b47 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fset(c, 0, -(ST(c, 0)));  /* 007a6b49 FCHS */
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 007a6b4b FLD float ptr [EAX + 0x8] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 007a6b4e MOV dword ptr [ECX],EDX */
    {   /* 007a6b50 FSTP float ptr [ECX + 0x4] */
        wrf32((c->r[1] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007a6b53 FSTP float ptr [ECX + 0x8] */
        wrf32((c->r[1] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 007a6b56 MOV dword ptr [ECX + 0xc],EDX */
    fpush(c, (double)rdf32(c->r[0]));  /* 007a6b59 FLD float ptr [EAX] */
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 007a6b5b FLD float ptr [EAX + 0x8] */
    fset(c, 0, -(ST(c, 0)));  /* 007a6b5e FCHS */
    {   /* 007a6b60 FSTP float ptr [ECX + 0x10] */
        wrf32((c->r[1] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[2]));  /* 007a6b63 MOV dword ptr [ECX + 0x14],EDX */
    {   /* 007a6b66 FSTP float ptr [ECX + 0x18] */
        wrf32((c->r[1] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[2]));  /* 007a6b69 MOV dword ptr [ECX + 0x1c],EDX */
    fpush(c, (double)rdf32(c->r[0]));  /* 007a6b6c FLD float ptr [EAX] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 007a6b6e MOV EAX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x20u), (uint32_t)(c->r[0]));  /* 007a6b71 MOV dword ptr [ECX + 0x20],EAX */
    fset(c, 0, -(ST(c, 0)));  /* 007a6b74 FCHS */
    {   /* 007a6b76 FSTP float ptr [ECX + 0x24] */
        wrf32((c->r[1] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[2]));  /* 007a6b79 MOV dword ptr [ECX + 0x28],EDX */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[2]));  /* 007a6b7c MOV dword ptr [ECX + 0x2c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a6b7f RET 0x4 */
}
__attribute__((noinline)) void fn_007b50f0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 007b50f0 MOV EAX,ECX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 007b50f2 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 007b50f5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7b50f7u; recomp_jump(c, 0x7b5102u); return; }  /* 007b50f7 JE 0x7b5102 */
    c->eip = 0x7b50f7u; recomp_jump(c, 0x7b50f9u); return;
}
__attribute__((noinline)) void fn_007b50f9(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 007b50f9 MOV dword ptr [ESP + 0x4],EAX */
    c->eip = 0x7b50fdu; recomp_jump(c, 0x74f4a0u); return;  /* 007b50fd JMP 0x74f4a0 */
}
__attribute__((noinline)) void fn_007b5102(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007b5102 RET 0x4 */
}
__attribute__((noinline)) void fn_007dc610(X86 *RECOMP_CTX c) {
    {   /* 007dc610 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 007dc611 MOV ESI,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 007dc615 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 007dc618 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007dc619 MOV EDI,ECX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 007dc61b MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 007dc61e AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dc623 CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x7dc625u; recomp_jump(c, 0x7dc632u); return; }  /* 007dc625 JNE 0x7dc632 */
    c->eip = 0x7dc625u; recomp_jump(c, 0x7dc627u); return;
}
__attribute__((noinline)) void fn_007dc627(X86 *RECOMP_CTX c) {
    {   /* 007dc627 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc629 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc62a CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dc62fu);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x7dc62au; recomp_jump(c, 0x7dc62fu); return;
}
__attribute__((noinline)) void fn_007dc62f(X86 *RECOMP_CTX c) {
    {   /* 007dc62f ADD ESP,0x8 */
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
    c->eip = 0x7dc62fu; recomp_jump(c, 0x7dc632u); return;
}
__attribute__((noinline)) void fn_007dc632(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x18u));  /* 007dc632 MOV EAX,dword ptr [EDI + 0x18] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 007dc635 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 007dc638 MOV EDX,dword ptr [ESI] */
    wr32((c->r[2] + c->r[1] * 4u), (uint32_t)(c->r[0]));  /* 007dc63a MOV dword ptr [EDX + ECX*0x4],EAX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 007dc63d MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 007dc640 INC EAX */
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
    {   /* 007dc641 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 007dc642 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 007dc645 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007dc646 RET 0x4 */
}
extern "C" int menu(X86* c, uint8_t *base) { g_mem=base; switch (c->eip) {
case 4785664: fn_00490600(c); return 1;
case 4785695: fn_0049061f(c); return 1;
case 4785701: fn_00490625(c); return 1;
case 4785712: fn_00490630(c); return 1;
case 4785731: fn_00490643(c); return 1;
case 4785748: fn_00490654(c); return 1;
case 4785764: fn_00490664(c); return 1;
case 4787088: fn_00490b90(c); return 1;
case 4787248: fn_00490c30(c); return 1;
case 4796032: fn_00492e80(c); return 1;
case 4796051: fn_00492e93(c); return 1;
case 4796073: fn_00492ea9(c); return 1;
case 4796093: fn_00492ebd(c); return 1;
case 4796139: fn_00492eeb(c); return 1;
case 4796144: fn_00492ef0(c); return 1;
case 4796155: fn_00492efb(c); return 1;
case 4796162: fn_00492f02(c); return 1;
case 4796174: fn_00492f0e(c); return 1;
case 4796181: fn_00492f15(c); return 1;
case 4796193: fn_00492f21(c); return 1;
case 4796206: fn_00492f2e(c); return 1;
case 4796212: fn_00492f34(c); return 1;
case 4796216: fn_00492f38(c); return 1;
case 4796220: fn_00492f3c(c); return 1;
case 4796228: fn_00492f44(c); return 1;
case 4796235: fn_00492f4b(c); return 1;
case 4796242: fn_00492f52(c); return 1;
case 4796248: fn_00492f58(c); return 1;
case 4796252: fn_00492f5c(c); return 1;
case 4796256: fn_00492f60(c); return 1;
case 4796264: fn_00492f68(c); return 1;
case 4796271: fn_00492f6f(c); return 1;
case 5585216: fn_00553940(c); return 1;
case 5585228: fn_0055394c(c); return 1;
case 5585235: fn_00553953(c); return 1;
case 5585238: fn_00553956(c); return 1;
case 5585254: fn_00553966(c); return 1;
case 5585264: fn_00553970(c); return 1;
case 5585269: fn_00553975(c); return 1;
case 5585278: fn_0055397e(c); return 1;
case 5585286: fn_00553986(c); return 1;
case 5585288: fn_00553988(c); return 1;
case 5585297: fn_00553991(c); return 1;
case 5585306: fn_0055399a(c); return 1;
case 5585313: fn_005539a1(c); return 1;
case 5585316: fn_005539a4(c); return 1;
case 5585345: fn_005539c1(c); return 1;
case 5585353: fn_005539c9(c); return 1;
case 5585359: fn_005539cf(c); return 1;
case 5585366: fn_005539d6(c); return 1;
case 5585407: fn_005539ff(c); return 1;
case 5585414: fn_00553a06(c); return 1;
case 5585418: fn_00553a0a(c); return 1;
case 5825888: fn_0058e560(c); return 1;
case 5825893: fn_0058e565(c); return 1;
case 5825897: fn_0058e569(c); return 1;
case 5825907: fn_0058e573(c); return 1;
case 5825914: fn_0058e57a(c); return 1;
case 5825921: fn_0058e581(c); return 1;
case 5825923: fn_0058e583(c); return 1;
case 5825925: fn_0058e585(c); return 1;
case 5825946: fn_0058e59a(c); return 1;
case 5825955: fn_0058e5a3(c); return 1;
case 5825973: fn_0058e5b5(c); return 1;
case 5825980: fn_0058e5bc(c); return 1;
case 5825981: fn_0058e5bd(c); return 1;
case 6093040: fn_005cf8f0(c); return 1;
case 6093048: fn_005cf8f8(c); return 1;
case 6093053: fn_005cf8fd(c); return 1;
case 6093057: fn_005cf901(c); return 1;
case 6093072: fn_005cf910(c); return 1;
case 6093089: fn_005cf921(c); return 1;
case 6093105: fn_005cf931(c); return 1;
case 6093106: fn_005cf932(c); return 1;
case 6093122: fn_005cf942(c); return 1;
case 6093136: fn_005cf950(c); return 1;
case 6093153: fn_005cf961(c); return 1;
case 6093172: fn_005cf974(c); return 1;
case 6093173: fn_005cf975(c); return 1;
case 6093192: fn_005cf988(c); return 1;
case 6093200: fn_005cf990(c); return 1;
case 6093217: fn_005cf9a1(c); return 1;
case 6093236: fn_005cf9b4(c); return 1;
case 6093237: fn_005cf9b5(c); return 1;
case 6093256: fn_005cf9c8(c); return 1;
case 6093264: fn_005cf9d0(c); return 1;
case 6093281: fn_005cf9e1(c); return 1;
case 6093300: fn_005cf9f4(c); return 1;
case 6093301: fn_005cf9f5(c); return 1;
case 6093320: fn_005cfa08(c); return 1;
case 6093328: fn_005cfa10(c); return 1;
case 6093337: fn_005cfa19(c); return 1;
case 6093346: fn_005cfa22(c); return 1;
case 6093352: fn_005cfa28(c); return 1;
case 6095456: fn_005d0260(c); return 1;
case 6095466: fn_005d026a(c); return 1;
case 6095484: fn_005d027c(c); return 1;
case 6095508: fn_005d0294(c); return 1;
case 6095531: fn_005d02ab(c); return 1;
case 6095744: fn_005d0380(c); return 1;
case 6095752: fn_005d0388(c); return 1;
case 6095758: fn_005d038e(c); return 1;
case 6095776: fn_005d03a0(c); return 1;
case 6095787: fn_005d03ab(c); return 1;
case 6095796: fn_005d03b4(c); return 1;
case 6095818: fn_005d03ca(c); return 1;
case 6095824: fn_005d03d0(c); return 1;
case 6095833: fn_005d03d9(c); return 1;
case 6095850: fn_005d03ea(c); return 1;
case 6095857: fn_005d03f1(c); return 1;
case 6095870: fn_005d03fe(c); return 1;
case 6095877: fn_005d0405(c); return 1;
case 6095886: fn_005d040e(c); return 1;
case 6095893: fn_005d0415(c); return 1;
case 6095894: fn_005d0416(c); return 1;
case 6098287: fn_005d0d6f(c); return 1;
case 6098313: fn_005d0d89(c); return 1;
case 6098324: fn_005d0d94(c); return 1;
case 6098345: fn_005d0da9(c); return 1;
case 6098348: fn_005d0dac(c); return 1;
case 6098360: fn_005d0db8(c); return 1;
case 6098434: fn_005d0e02(c); return 1;
case 6098448: fn_005d0e10(c); return 1;
case 6098458: fn_005d0e1a(c); return 1;
case 6098464: fn_005d0e20(c); return 1;
case 6098481: fn_005d0e31(c); return 1;
case 6098489: fn_005d0e39(c); return 1;
case 6098507: fn_005d0e4b(c); return 1;
case 6098544: fn_005d0e70(c); return 1;
case 6098557: fn_005d0e7d(c); return 1;
case 6098602: fn_005d0eaa(c); return 1;
case 6098647: fn_005d0ed7(c); return 1;
case 6098692: fn_005d0f04(c); return 1;
case 6098723: fn_005d0f23(c); return 1;
case 6098748: fn_005d0f3c(c); return 1;
case 6098750: fn_005d0f3e(c); return 1;
case 6098781: fn_005d0f5d(c); return 1;
case 6098791: fn_005d0f67(c); return 1;
case 6098799: fn_005d0f6f(c); return 1;
case 6098809: fn_005d0f79(c); return 1;
case 6098816: fn_005d0f80(c); return 1;
case 6098828: fn_005d0f8c(c); return 1;
case 6098844: fn_005d0f9c(c); return 1;
case 6098849: fn_005d0fa1(c); return 1;
case 6098870: fn_005d0fb6(c); return 1;
case 6098875: fn_005d0fbb(c); return 1;
case 6098896: fn_005d0fd0(c); return 1;
case 6098931: fn_005d0ff3(c); return 1;
case 6098950: fn_005d1006(c); return 1;
case 6098970: fn_005d101a(c); return 1;
case 6098978: fn_005d1022(c); return 1;
case 6098984: fn_005d1028(c); return 1;
case 6099016: fn_005d1048(c); return 1;
case 6099025: fn_005d1051(c); return 1;
case 6099029: fn_005d1055(c); return 1;
case 6099038: fn_005d105e(c); return 1;
case 6099045: fn_005d1065(c); return 1;
case 6099050: fn_005d106a(c); return 1;
case 6099084: fn_005d108c(c); return 1;
case 6099106: fn_005d10a2(c); return 1;
case 6099114: fn_005d10aa(c); return 1;
case 6099119: fn_005d10af(c); return 1;
case 6099140: fn_005d10c4(c); return 1;
case 6099148: fn_005d10cc(c); return 1;
case 6099159: fn_005d10d7(c); return 1;
case 6099163: fn_005d10db(c); return 1;
case 6099167: fn_005d10df(c); return 1;
case 6099169: fn_005d10e1(c); return 1;
case 6099179: fn_005d10eb(c); return 1;
case 6099193: fn_005d10f9(c); return 1;
case 6099205: fn_005d1105(c); return 1;
case 6099215: fn_005d110f(c); return 1;
case 6099227: fn_005d111b(c); return 1;
case 6099234: fn_005d1122(c); return 1;
case 6099287: fn_005d1157(c); return 1;
case 6099308: fn_005d116c(c); return 1;
case 6099327: fn_005d117f(c); return 1;
case 6099340: fn_005d118c(c); return 1;
case 6099362: fn_005d11a2(c); return 1;
case 6099378: fn_005d11b2(c); return 1;
case 6099438: fn_005d11ee(c); return 1;
case 6099461: fn_005d1205(c); return 1;
case 6099494: fn_005d1226(c); return 1;
case 6099502: fn_005d122e(c); return 1;
case 6099512: fn_005d1238(c); return 1;
case 6099520: fn_005d1240(c); return 1;
case 6099535: fn_005d124f(c); return 1;
case 6099543: fn_005d1257(c); return 1;
case 6099548: fn_005d125c(c); return 1;
case 6099552: fn_005d1260(c); return 1;
case 6099564: fn_005d126c(c); return 1;
case 6099571: fn_005d1273(c); return 1;
case 6099573: fn_005d1275(c); return 1;
case 6099584: fn_005d1280(c); return 1;
case 6099603: fn_005d1293(c); return 1;
case 6099608: fn_005d1298(c); return 1;
case 6099616: fn_005d12a0(c); return 1;
case 6099620: fn_005d12a4(c); return 1;
case 6099632: fn_005d12b0(c); return 1;
case 6099639: fn_005d12b7(c); return 1;
case 6099641: fn_005d12b9(c); return 1;
case 6099651: fn_005d12c3(c); return 1;
case 6099658: fn_005d12ca(c); return 1;
case 6099670: fn_005d12d6(c); return 1;
case 6099682: fn_005d12e2(c); return 1;
case 6099707: fn_005d12fb(c); return 1;
case 6099738: fn_005d131a(c); return 1;
case 6099769: fn_005d1339(c); return 1;
case 6099787: fn_005d134b(c); return 1;
case 6099792: fn_005d1350(c); return 1;
case 6099818: fn_005d136a(c); return 1;
case 6099825: fn_005d1371(c); return 1;
case 6099851: fn_005d138b(c); return 1;
case 6099858: fn_005d1392(c); return 1;
case 6099879: fn_005d13a7(c); return 1;
case 6099896: fn_005d13b8(c); return 1;
case 6099909: fn_005d13c5(c); return 1;
case 6099925: fn_005d13d5(c); return 1;
case 6099938: fn_005d13e2(c); return 1;
case 6099952: fn_005d13f0(c); return 1;
case 6100015: fn_005d142f(c); return 1;
case 6100039: fn_005d1447(c); return 1;
case 6100068: fn_005d1464(c); return 1;
case 6100081: fn_005d1471(c); return 1;
case 6100104: fn_005d1488(c); return 1;
case 6100123: fn_005d149b(c); return 1;
case 6100137: fn_005d14a9(c); return 1;
case 6100201: fn_005d14e9(c); return 1;
case 6100224: fn_005d1500(c); return 1;
case 6100253: fn_005d151d(c); return 1;
case 6100283: fn_005d153b(c); return 1;
case 6100297: fn_005d1549(c); return 1;
case 6100310: fn_005d1556(c); return 1;
case 6100334: fn_005d156e(c); return 1;
case 6100349: fn_005d157d(c); return 1;
case 6100375: fn_005d1597(c); return 1;
case 6100384: fn_005d15a0(c); return 1;
case 6100404: fn_005d15b4(c); return 1;
case 6100406: fn_005d15b6(c); return 1;
case 6100408: fn_005d15b8(c); return 1;
case 6100414: fn_005d15be(c); return 1;
case 6100421: fn_005d15c5(c); return 1;
case 6100434: fn_005d15d2(c); return 1;
case 6100455: fn_005d15e7(c); return 1;
case 6100486: fn_005d1606(c); return 1;
case 6100506: fn_005d161a(c); return 1;
case 6100508: fn_005d161c(c); return 1;
case 6100515: fn_005d1623(c); return 1;
case 6100536: fn_005d1638(c); return 1;
case 6100549: fn_005d1645(c); return 1;
case 6100576: fn_005d1660(c); return 1;
case 6100596: fn_005d1674(c); return 1;
case 6100598: fn_005d1676(c); return 1;
case 6100605: fn_005d167d(c); return 1;
case 6100626: fn_005d1692(c); return 1;
case 6100639: fn_005d169f(c); return 1;
case 6100660: fn_005d16b4(c); return 1;
case 6100680: fn_005d16c8(c); return 1;
case 6100682: fn_005d16ca(c); return 1;
case 6100689: fn_005d16d1(c); return 1;
case 6100710: fn_005d16e6(c); return 1;
case 6100723: fn_005d16f3(c); return 1;
case 6100744: fn_005d1708(c); return 1;
case 6100771: fn_005d1723(c); return 1;
case 6100786: fn_005d1732(c); return 1;
case 6100807: fn_005d1747(c); return 1;
case 6100822: fn_005d1756(c); return 1;
case 6100849: fn_005d1771(c); return 1;
case 6100864: fn_005d1780(c); return 1;
case 6100885: fn_005d1795(c); return 1;
case 6100900: fn_005d17a4(c); return 1;
case 6100926: fn_005d17be(c); return 1;
case 6100933: fn_005d17c5(c); return 1;
case 6100954: fn_005d17da(c); return 1;
case 6100970: fn_005d17ea(c); return 1;
case 6100983: fn_005d17f7(c); return 1;
case 6101006: fn_005d180e(c); return 1;
case 6101027: fn_005d1823(c); return 1;
case 6101093: fn_005d1865(c); return 1;
case 6101116: fn_005d187c(c); return 1;
case 6101149: fn_005d189d(c); return 1;
case 6101175: fn_005d18b7(c); return 1;
case 6101189: fn_005d18c5(c); return 1;
case 6101213: fn_005d18dd(c); return 1;
case 6101223: fn_005d18e7(c); return 1;
case 6101225: fn_005d18e9(c); return 1;
case 6101237: fn_005d18f5(c); return 1;
case 6101246: fn_005d18fe(c); return 1;
case 6101251: fn_005d1903(c); return 1;
case 6101262: fn_005d190e(c); return 1;
case 6101283: fn_005d1923(c); return 1;
case 6101296: fn_005d1930(c); return 1;
case 6101311: fn_005d193f(c); return 1;
case 6101335: fn_005d1957(c); return 1;
case 6101347: fn_005d1963(c); return 1;
case 6101435: fn_005d19bb(c); return 1;
case 6101485: fn_005d19ed(c); return 1;
case 6101506: fn_005d1a02(c); return 1;
case 6101514: fn_005d1a0a(c); return 1;
case 6101521: fn_005d1a11(c); return 1;
case 6101538: fn_005d1a22(c); return 1;
case 6101545: fn_005d1a29(c); return 1;
case 6101561: fn_005d1a39(c); return 1;
case 6101568: fn_005d1a40(c); return 1;
case 6101585: fn_005d1a51(c); return 1;
case 6101607: fn_005d1a67(c); return 1;
case 6101617: fn_005d1a71(c); return 1;
case 6101634: fn_005d1a82(c); return 1;
case 6101644: fn_005d1a8c(c); return 1;
case 6101660: fn_005d1a9c(c); return 1;
case 6101670: fn_005d1aa6(c); return 1;
case 6101687: fn_005d1ab7(c); return 1;
case 6101697: fn_005d1ac1(c); return 1;
case 6101713: fn_005d1ad1(c); return 1;
case 6101723: fn_005d1adb(c); return 1;
case 6101740: fn_005d1aec(c); return 1;
case 6101762: fn_005d1b02(c); return 1;
case 6101774: fn_005d1b0e(c); return 1;
case 6101779: fn_005d1b13(c); return 1;
case 6101795: fn_005d1b23(c); return 1;
case 6101804: fn_005d1b2c(c); return 1;
case 6101808: fn_005d1b30(c); return 1;
case 6101810: fn_005d1b32(c); return 1;
case 6101820: fn_005d1b3c(c); return 1;
case 6101826: fn_005d1b42(c); return 1;
case 6101833: fn_005d1b49(c); return 1;
case 6101864: fn_005d1b68(c); return 1;
case 6101908: fn_005d1b94(c); return 1;
case 6101915: fn_005d1b9b(c); return 1;
case 6101936: fn_005d1bb0(c); return 1;
case 8703638: fn_0084ce96(c); return 1;
case 8703645: fn_0084ce9d(c); return 1;
case 7790912: fn_0076e140(c); return 1;
case 7790935: fn_0076e157(c); return 1;
case 7791184: fn_0076e250(c); return 1;
case 7791197: fn_0076e25d(c); return 1;
case 7791264: fn_0076e2a0(c); return 1;
case 7791278: fn_0076e2ae(c); return 1;
case 7791289: fn_0076e2b9(c); return 1;
case 7791296: fn_0076e2c0(c); return 1;
case 7791311: fn_0076e2cf(c); return 1;
case 7791329: fn_0076e2e1(c); return 1;
case 7791392: fn_0076e320(c); return 1;
case 7791432: fn_0076e348(c); return 1;
case 7791494: fn_0076e386(c); return 1;
case 7791510: fn_0076e396(c); return 1;
case 7791576: fn_0076e3d8(c); return 1;
case 7791604: fn_0076e3f4(c); return 1;
case 7791621: fn_0076e405(c); return 1;
case 7791635: fn_0076e413(c); return 1;
case 7791643: fn_0076e41b(c); return 1;
case 7791691: fn_0076e44b(c); return 1;
case 7791707: fn_0076e45b(c); return 1;
case 7791755: fn_0076e48b(c); return 1;
case 7791771: fn_0076e49b(c); return 1;
case 7791788: fn_0076e4ac(c); return 1;
case 7791880: fn_0076e508(c); return 1;
case 7791941: fn_0076e545(c); return 1;
case 7791962: fn_0076e55a(c); return 1;
case 7792000: fn_0076e580(c); return 1;
case 7792009: fn_0076e589(c); return 1;
case 7792027: fn_0076e59b(c); return 1;
case 8022048: fn_007a6820(c); return 1;
case 8022225: fn_007a68d1(c); return 1;
case 8022339: fn_007a6943(c); return 1;
case 8022416: fn_007a6990(c); return 1;
case 8022848: fn_007a6b40(c); return 1;
case 8081648: fn_007b50f0(c); return 1;
case 8081657: fn_007b50f9(c); return 1;
case 8081666: fn_007b5102(c); return 1;
case 8242704: fn_007dc610(c); return 1;
case 8242727: fn_007dc627(c); return 1;
case 8242735: fn_007dc62f(c); return 1;
case 8242738: fn_007dc632(c); return 1;
default: return 0;}}