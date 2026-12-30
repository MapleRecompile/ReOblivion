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
__attribute__((noinline)) void fn_005eaee2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x64u));  /* 005eaee2 MOV ECX,dword ptr [ESP + 0x64] */
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x58u)));  /* 005eaee6 MOVZX EDX,byte ptr [ESP + 0x58] */
    {   /* 005eaeeb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eaeec PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eaeed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eaeee PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eaeef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eaef0 CALL 0x53aeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eaef5u);
        recomp_call(c, 0x53aeb0u);
    }
    c->eip = 0x5eaef0u; recomp_jump(c, 0x5eaef5u); return;
}
__attribute__((noinline)) void fn_005eaef5(X86 *RECOMP_CTX c) {
    {   /* 005eaef5 ADD ESP,0x40 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005eaef8 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x5eaef8u; recomp_jump(c, 0x5eaefcu); return;
}
__attribute__((noinline)) void fn_005eaefc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 005eaefc FLD float ptr [ESP + 0x38] */
    {   /* 005eaf00 FCOMP float ptr [0xa2b308] */
        fcom(c, ST(c, 0), (double)rdf32(0xa2b308u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005eaf06 FNSTSW AX */
    {   /* 005eaf08 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5eaf0bu; recomp_jump(c, 0x5eaf25u); return; }  /* 005eaf0b JP 0x5eaf25 */
    c->eip = 0x5eaf0bu; recomp_jump(c, 0x5eaf0du); return;
}
__attribute__((noinline)) void fn_005eaf0d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x58u));  /* 005eaf0d MOV ECX,dword ptr [EBP + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005eaf10 MOV EAX,dword ptr [ECX] */
    {   /* 005eaf12 CALL dword ptr [EAX + 0x358] */
        uint32_t t_ = rd32((c->r[0] + 0x358u));
        c->r[4] -= 4; wr32(c->r[4], 0x5eaf18u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5eaf12u; recomp_jump(c, 0x5eaf18u); return;
}
__attribute__((noinline)) void fn_005eaf18(X86 *RECOMP_CTX c) {
    {   /* 005eaf18 FIADD dword ptr [ESP + 0x1c] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005eaf1c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eaf21u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5eaf1cu; recomp_jump(c, 0x5eaf21u); return;
}
__attribute__((noinline)) void fn_005eaf21(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005eaf21 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x5eaf21u; recomp_jump(c, 0x5eaf25u); return;
}
__attribute__((noinline)) void fn_005eaf25(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11cu))) & 0xffu);  /* 005eaf25 MOV AL,byte ptr [ESP + 0x11c] */
    {   /* 005eaf2c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eaf2eu; recomp_jump(c, 0x5eaf3bu); return; }  /* 005eaf2e JE 0x5eaf3b */
    c->eip = 0x5eaf2eu; recomp_jump(c, 0x5eaf30u); return;
}
__attribute__((noinline)) void fn_005eaf30(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12cu))) & 0xffu);  /* 005eaf30 MOV AL,byte ptr [ESP + 0x12c] */
    {   /* 005eaf37 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eaf39u; recomp_jump(c, 0x5eaf65u); return; }  /* 005eaf39 JE 0x5eaf65 */
    c->eip = 0x5eaf39u; recomp_jump(c, 0x5eaf3bu); return;
}
__attribute__((noinline)) void fn_005eaf3b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 005eaf3b MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 005eaf3f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005eaf41 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5eaf43u; recomp_jump(c, 0x5eaf4au); return; }  /* 005eaf43 JLE 0x5eaf4a */
    c->eip = 0x5eaf43u; recomp_jump(c, 0x5eaf45u); return;
}
__attribute__((noinline)) void fn_005eaf45(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3u;  /* 005eaf45 MOV EAX,0x3 */
    c->eip = 0x5eaf45u; recomp_jump(c, 0x5eaf4au); return;
}
__attribute__((noinline)) void fn_005eaf4a(X86 *RECOMP_CTX c) {
    {   /* 005eaf4a CMP EBX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[3], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eaf50u; recomp_jump(c, 0x5eaf65u); return; }  /* 005eaf50 JE 0x5eaf65 */
    c->eip = 0x5eaf50u; recomp_jump(c, 0x5eaf52u); return;
}
__attribute__((noinline)) void fn_005eaf52(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 005eaf52 MOV ECX,dword ptr [EBX + 0x58] */
    c->r[6] = rd32(c->r[1]);  /* 005eaf55 MOV ESI,dword ptr [ECX] */
    {   /* 005eaf57 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 005eaf58 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 005eaf5c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eaf5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eaf5e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eaf5f CALL dword ptr [ESI + 0xa8] */
        uint32_t t_ = rd32((c->r[6] + 0xa8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5eaf65u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5eaf5fu; recomp_jump(c, 0x5eaf65u); return;
}
__attribute__((noinline)) void fn_005eaf65(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae4ce6u)) & 0xffu);  /* 005eaf65 MOV AL,byte ptr [0xae4ce6] */
    {   /* 005eaf6a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eaf6cu; recomp_jump(c, 0x5eb737u); return; }  /* 005eaf6c JE 0x5eb737 */
    c->eip = 0x5eaf6cu; recomp_jump(c, 0x5eaf72u); return;
}
__attribute__((noinline)) void fn_005eaf72(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4ce8u);  /* 005eaf72 MOV EAX,dword ptr [0xae4ce8] */
    {   /* 005eaf77 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5eaf79u; recomp_jump(c, 0x5eaf83u); return; }  /* 005eaf79 JNE 0x5eaf83 */
    c->eip = 0x5eaf79u; recomp_jump(c, 0x5eaf7bu); return;
}
__attribute__((noinline)) void fn_005eaf7b(X86 *RECOMP_CTX c) {
    {   /* 005eaf7b CMP EBP,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[5], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eaf81u; recomp_jump(c, 0x5eaf8bu); return; }  /* 005eaf81 JE 0x5eaf8b */
    c->eip = 0x5eaf81u; recomp_jump(c, 0x5eaf83u); return;
}
__attribute__((noinline)) void fn_005eaf83(X86 *RECOMP_CTX c) {
    {   /* 005eaf83 CMP EAX,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x5eaf85u; recomp_jump(c, 0x5eb737u); return; }  /* 005eaf85 JNE 0x5eb737 */
    c->eip = 0x5eaf85u; recomp_jump(c, 0x5eaf8bu); return;
}
__attribute__((noinline)) void fn_005eaf8b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51c4u);  /* 005eaf8b MOV ECX,dword ptr [0xad51c4] */
    {   /* 005eaf91 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 005eaf93 MOV dword ptr [ESP + 0x24],0x0 */
    if (c->eflags_zf) { c->eip = 0x5eaf9bu; recomp_jump(c, 0x5eafb3u); return; }  /* 005eaf9b JE 0x5eafb3 */
    c->eip = 0x5eaf9bu; recomp_jump(c, 0x5eaf9du); return;
}
__attribute__((noinline)) void fn_005eaf9d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005eaf9d MOV EAX,dword ptr [ECX] */
    {   /* 005eaf9f CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5eafa5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5eaf9fu; recomp_jump(c, 0x5eafa5u); return;
}
__attribute__((noinline)) void fn_005eafa5(X86 *RECOMP_CTX c) {
    {   /* 005eafa5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eafa7u; recomp_jump(c, 0x5eafb3u); return; }  /* 005eafa7 JE 0x5eafb3 */
    c->eip = 0x5eafa7u; recomp_jump(c, 0x5eafa9u); return;
}
__attribute__((noinline)) void fn_005eafa9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51c4u);  /* 005eafa9 MOV ECX,dword ptr [0xad51c4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 005eafaf MOV dword ptr [ESP + 0x24],ECX */
    c->eip = 0x5eafafu; recomp_jump(c, 0x5eafb3u); return;
}
__attribute__((noinline)) void fn_005eafb3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xae1308u);  /* 005eafb3 MOV ESI,dword ptr [0xae1308] */
    {   /* 005eafb9 DEC ESI */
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
    {   /* 005eafba CALL 0x569460 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eafbfu);
        recomp_call(c, 0x569460u);
    }
    c->eip = 0x5eafbau; recomp_jump(c, 0x5eafbfu); return;
}
__attribute__((noinline)) void fn_005eafbf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u));  /* 005eafbf MOV EAX,dword ptr [EAX + ESI*0x4] */
    c->r[0] = rd32((c->r[0] + 0x38u));  /* 005eafc2 MOV EAX,dword ptr [EAX + 0x38] */
    {   /* 005eafc5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eafc7u; recomp_jump(c, 0x5eafcdu); return; }  /* 005eafc7 JE 0x5eafcd */
    c->eip = 0x5eafc7u; recomp_jump(c, 0x5eafc9u); return;
}
__attribute__((noinline)) void fn_005eafc9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[0]));  /* 005eafc9 FLD float ptr [EAX] */
    c->eip = 0x5eafcbu; recomp_jump(c, 0x5eafd3u); return;  /* 005eafcb JMP 0x5eafd3 */
}
__attribute__((noinline)) void fn_005eafcd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 005eafcd FLD float ptr [0xa60f94] */
    c->eip = 0x5eafcdu; recomp_jump(c, 0x5eafd3u); return;
}
__attribute__((noinline)) void fn_005eafd3(X86 *RECOMP_CTX c) {
    {   /* 005eafd3 FADD float ptr [0x9ecd9c] */
        double v_ = (double)rdf32(0x9ecd9cu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005eafd9 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eafdeu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5eafd9u; recomp_jump(c, 0x5eafdeu); return;
}
__attribute__((noinline)) void fn_005eafde(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005eafde MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 005eafe2 CMP ECX,EBX */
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
    c->r[6] = c->r[0];  /* 005eafe4 MOV ESI,EAX */
    c->r[7] = (c->r[6] + 0xau);  /* 005eafe6 LEA EDI,dword ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005eafe9 MOV dword ptr [ESP + 0x10],EDI */
    if (!c->eflags_zf) { c->eip = 0x5eafedu; recomp_jump(c, 0x5eb737u); return; }  /* 005eafed JNE 0x5eb737 */
    c->eip = 0x5eafedu; recomp_jump(c, 0x5eaff3u); return;
}
__attribute__((noinline)) void fn_005eaff3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad53e8u);  /* 005eaff3 MOV EAX,dword ptr [0xad53e8] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005eaff8 FILD dword ptr [ESP + 0x10] */
    {   /* 005eaffc PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eaffe PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = 0x500u;  /* 005eb000 MOV EDX,0x500 */
    {   /* 005eb005 SUB ESP,0x8 */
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
    {   /* 005eb008 SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005eb00a FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 005eb00e MOV dword ptr [ESP + 0x20],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005eb012 FILD dword ptr [ESP + 0x20] */
    {   /* 005eb016 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb019 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb01eu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb019u; recomp_jump(c, 0x5eb01eu); return;
}
__attribute__((noinline)) void fn_005eb01e(X86 *RECOMP_CTX c) {
    {   /* 005eb01e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb01f CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb024u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb01fu; recomp_jump(c, 0x5eb024u); return;
}
__attribute__((noinline)) void fn_005eb024(X86 *RECOMP_CTX c) {
    {   /* 005eb024 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb026 ADD ESP,0x14 */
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
    c->r[1] = c->r[5];  /* 005eb029 MOV ECX,EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005eb02b MOV dword ptr [ESP + 0x10],EDI */
    {   /* 005eb02f CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb034u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb02fu; recomp_jump(c, 0x5eb034u); return;
}
__attribute__((noinline)) void fn_005eb034(X86 *RECOMP_CTX c) {
    {   /* 005eb034 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb035 PUSH 0xa2b2e8 */
        uint32_t v_ = 0xa2b2e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x54u);  /* 005eb03a LEA EAX,dword ptr [ESP + 0x54] */
    {   /* 005eb03e PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb043 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb044 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb049u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb044u; recomp_jump(c, 0x5eb049u); return;
}
__attribute__((noinline)) void fn_005eb049(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005eb049 FILD dword ptr [ESP + 0x20] */
    c->r[2] = rd32(0xad53e8u);  /* 005eb04d MOV EDX,dword ptr [0xad53e8] */
    {   /* 005eb053 ADD ESP,0x10 */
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
    {   /* 005eb056 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb058 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0x500u;  /* 005eb05a MOV ECX,0x500 */
    {   /* 005eb05f SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 005eb061 SUB ESP,0x8 */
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
    {   /* 005eb064 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 005eb068 MOV dword ptr [ESP + 0x20],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005eb06c FILD dword ptr [ESP + 0x20] */
    c->r[2] = (c->r[4] + 0x5cu);  /* 005eb070 LEA EDX,dword ptr [ESP + 0x5c] */
    {   /* 005eb074 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb077 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb078 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb07du);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb078u; recomp_jump(c, 0x5eb07du); return;
}
__attribute__((noinline)) void fn_005eb07d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 005eb07d MOV EAX,dword ptr [ESP + 0x50] */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 005eb081 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 005eb085 ADD ESP,0x14 */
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
    {   /* 005eb088 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb08a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 005eb08b MOV dword ptr [ESP + 0x14],EDI */
    {   /* 005eb08f CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb094u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb08fu; recomp_jump(c, 0x5eb094u); return;
}
__attribute__((noinline)) void fn_005eb094(X86 *RECOMP_CTX c) {
    {   /* 005eb094 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb095 PUSH 0xa2b2d4 */
        uint32_t v_ = 0xa2b2d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 005eb09a LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 005eb09e PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb0a3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb0a4 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb0a9u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb0a4u; recomp_jump(c, 0x5eb0a9u); return;
}
__attribute__((noinline)) void fn_005eb0a9(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb0a9 FILD dword ptr [ESP + 0x24] */
    c->r[1] = rd32(0xad53e8u);  /* 005eb0ad MOV ECX,dword ptr [0xad53e8] */
    {   /* 005eb0b3 ADD ESP,0x14 */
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
    {   /* 005eb0b6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb0b8 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = 0x500u;  /* 005eb0ba MOV EDX,0x500 */
    {   /* 005eb0bf SUB ESP,0x8 */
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
    {   /* 005eb0c2 SUB EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005eb0c4 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[2]));  /* 005eb0c8 MOV dword ptr [ESP + 0x4c],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x4cu)));  /* 005eb0cc FILD dword ptr [ESP + 0x4c] */
    c->r[0] = (c->r[4] + 0x5cu);  /* 005eb0d0 LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 005eb0d4 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb0d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb0d8 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb0ddu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb0d8u; recomp_jump(c, 0x5eb0ddu); return;
}
__attribute__((noinline)) void fn_005eb0dd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005eb0dd MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005eb0e1 ADD ESP,0x14 */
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
    {   /* 005eb0e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb0e5 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    c->r[1] = c->r[5];  /* 005eb0e7 MOV ECX,EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 005eb0e9 MOV dword ptr [ESP + 0x14],EDI */
    {   /* 005eb0ed CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb0f2u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb0edu; recomp_jump(c, 0x5eb0f2u); return;
}
__attribute__((noinline)) void fn_005eb0f2(X86 *RECOMP_CTX c) {
    {   /* 005eb0f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb0f3 PUSH 0xa2b2d4 */
        uint32_t v_ = 0xa2b2d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 005eb0f8 LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 005eb0fc PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb101 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb102 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb107u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb102u; recomp_jump(c, 0x5eb107u); return;
}
__attribute__((noinline)) void fn_005eb107(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad53e8u);  /* 005eb107 MOV ECX,dword ptr [0xad53e8] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb10d FILD dword ptr [ESP + 0x24] */
    {   /* 005eb111 ADD ESP,0x14 */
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
    {   /* 005eb114 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb116 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x500u;  /* 005eb118 MOV EAX,0x500 */
    {   /* 005eb11d SUB EAX,ECX */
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
    {   /* 005eb11f SUB ESP,0x8 */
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
    {   /* 005eb122 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005eb126 MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb12a FILD dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[4] + 0x5cu);  /* 005eb12e LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 005eb132 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb135 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb136 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb13bu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb136u; recomp_jump(c, 0x5eb13bu); return;
}
__attribute__((noinline)) void fn_005eb13b(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x40u)));  /* 005eb13b MOVZX EDX,byte ptr [ESP + 0x40] */
    {   /* 005eb140 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb141 PUSH 0xa2b2c0 */
        uint32_t v_ = 0xa2b2c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x68u);  /* 005eb146 LEA EAX,dword ptr [ESP + 0x68] */
    {   /* 005eb14a PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb14f ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb151 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 005eb152 MOV dword ptr [ESP + 0x34],EDI */
    {   /* 005eb156 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb15bu);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb156u; recomp_jump(c, 0x5eb15bu); return;
}
__attribute__((noinline)) void fn_005eb15b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad53e8u);  /* 005eb15b MOV EDX,dword ptr [0xad53e8] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x34u)));  /* 005eb161 FILD dword ptr [ESP + 0x34] */
    {   /* 005eb165 ADD ESP,0x24 */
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
    {   /* 005eb168 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb16a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0x500u;  /* 005eb16c MOV ECX,0x500 */
    {   /* 005eb171 SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 005eb173 SUB ESP,0x8 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 005eb176 MOV dword ptr [ESP + 0x24],ECX */
    {   /* 005eb17a FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (c->r[4] + 0x5cu);  /* 005eb17e LEA EDX,dword ptr [ESP + 0x5c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb182 FILD dword ptr [ESP + 0x24] */
    {   /* 005eb186 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb189 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb18a CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb18fu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb18au; recomp_jump(c, 0x5eb18fu); return;
}
__attribute__((noinline)) void fn_005eb18f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 005eb18f FLD float ptr [ESP + 0x4c] */
    {   /* 005eb193 ADD ESP,0xc */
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
    {   /* 005eb196 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 005eb199 PUSH 0xa2b2a8 */
        uint32_t v_ = 0xa2b2a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x58u);  /* 005eb19e LEA EAX,dword ptr [ESP + 0x58] */
    {   /* 005eb1a2 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb1a7 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb1a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 005eb1aa MOV dword ptr [ESP + 0x24],EDI */
    {   /* 005eb1ae CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb1b3u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb1aeu; recomp_jump(c, 0x5eb1b3u); return;
}
__attribute__((noinline)) void fn_005eb1b3(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb1b3 FILD dword ptr [ESP + 0x24] */
    c->r[0] = rd32(0xad53e8u);  /* 005eb1b7 MOV EAX,dword ptr [0xad53e8] */
    {   /* 005eb1bc ADD ESP,0x14 */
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
    {   /* 005eb1bf PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb1c1 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0x500u;  /* 005eb1c3 MOV ECX,0x500 */
    {   /* 005eb1c8 SUB ESP,0x8 */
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
    {   /* 005eb1cb SUB ECX,EAX */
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
    {   /* 005eb1cd FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 005eb1d1 MOV dword ptr [ESP + 0x24],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb1d5 FILD dword ptr [ESP + 0x24] */
    c->r[2] = (c->r[4] + 0x5cu);  /* 005eb1d9 LEA EDX,dword ptr [ESP + 0x5c] */
    {   /* 005eb1dd FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb1e0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb1e1 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb1e6u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb1e1u; recomp_jump(c, 0x5eb1e6u); return;
}
__attribute__((noinline)) void fn_005eb1e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 005eb1e6 MOV EAX,dword ptr [EBX] */
    {   /* 005eb1e8 ADD ESP,0x14 */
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
    {   /* 005eb1eb ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb1ed PUSH 0x2d */
        uint32_t v_ = 0x2du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005eb1ef MOV ECX,EBX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 005eb1f1 MOV dword ptr [ESP + 0x14],EDI */
    {   /* 005eb1f5 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5eb1fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5eb1f5u; recomp_jump(c, 0x5eb1fbu); return;
}
__attribute__((noinline)) void fn_005eb1fb(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 005eb1fb MOV EBX,dword ptr [ESP + 0x24] */
    {   /* 005eb1ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005eb200 MOV ECX,EBX */
    {   /* 005eb202 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb207u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb202u; recomp_jump(c, 0x5eb207u); return;
}
__attribute__((noinline)) void fn_005eb207(X86 *RECOMP_CTX c) {
    {   /* 005eb207 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb208 PUSH 0xa2b290 */
        uint32_t v_ = 0xa2b290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 005eb20d LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 005eb211 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb216 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb217 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb21cu);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb217u; recomp_jump(c, 0x5eb21cu); return;
}
__attribute__((noinline)) void fn_005eb21c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad53e8u);  /* 005eb21c MOV ECX,dword ptr [0xad53e8] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb222 FILD dword ptr [ESP + 0x24] */
    {   /* 005eb226 ADD ESP,0x14 */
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
    {   /* 005eb229 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb22b PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = 0x500u;  /* 005eb22d MOV EDX,0x500 */
    {   /* 005eb232 SUB ESP,0x8 */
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
    {   /* 005eb235 SUB EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005eb237 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 005eb23b MOV dword ptr [ESP + 0x24],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb23f FILD dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[4] + 0x5cu);  /* 005eb243 LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 005eb247 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb24a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb24b CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb250u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb24bu; recomp_jump(c, 0x5eb250u); return;
}
__attribute__((noinline)) void fn_005eb250(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 005eb250 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 005eb254 ADD ESP,0x14 */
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
    {   /* 005eb257 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb258 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    c->r[1] = c->r[5];  /* 005eb25a MOV ECX,EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 005eb25c MOV dword ptr [ESP + 0x14],EDI */
    {   /* 005eb260 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb265u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb260u; recomp_jump(c, 0x5eb265u); return;
}
__attribute__((noinline)) void fn_005eb265(X86 *RECOMP_CTX c) {
    {   /* 005eb265 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb266 PUSH 0xa2b274 */
        uint32_t v_ = 0xa2b274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 005eb26b LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 005eb26f PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb274 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb275 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb27au);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb275u; recomp_jump(c, 0x5eb27au); return;
}
__attribute__((noinline)) void fn_005eb27a(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb27a FILD dword ptr [ESP + 0x24] */
    c->r[2] = rd32(0xad53e8u);  /* 005eb27e MOV EDX,dword ptr [0xad53e8] */
    {   /* 005eb284 ADD ESP,0x14 */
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
    {   /* 005eb287 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb289 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x500u;  /* 005eb28b MOV EAX,0x500 */
    {   /* 005eb290 SUB ESP,0x8 */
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
    {   /* 005eb293 SUB EAX,EDX */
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
    {   /* 005eb295 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005eb299 MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb29d FILD dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[4] + 0x5cu);  /* 005eb2a1 LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 005eb2a5 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb2a8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb2a9 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb2aeu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb2a9u; recomp_jump(c, 0x5eb2aeu); return;
}
__attribute__((noinline)) void fn_005eb2ae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x54u));  /* 005eb2ae MOV EDX,dword ptr [ESP + 0x54] */
    {   /* 005eb2b2 ADD ESP,0x14 */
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
    {   /* 005eb2b5 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb2b7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005eb2b8 MOV ECX,EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 005eb2ba MOV dword ptr [ESP + 0x14],EDI */
    {   /* 005eb2be CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb2c3u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb2beu; recomp_jump(c, 0x5eb2c3u); return;
}
__attribute__((noinline)) void fn_005eb2c3(X86 *RECOMP_CTX c) {
    {   /* 005eb2c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb2c4 PUSH 0xa2b258 */
        uint32_t v_ = 0xa2b258u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x58u);  /* 005eb2c9 LEA EAX,dword ptr [ESP + 0x58] */
    {   /* 005eb2cd PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb2d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb2d3 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb2d8u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb2d3u; recomp_jump(c, 0x5eb2d8u); return;
}
__attribute__((noinline)) void fn_005eb2d8(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb2d8 FILD dword ptr [ESP + 0x24] */
    c->r[0] = rd32(0xad53e8u);  /* 005eb2dc MOV EAX,dword ptr [0xad53e8] */
    {   /* 005eb2e1 ADD ESP,0x14 */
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
    {   /* 005eb2e4 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb2e6 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0x500u;  /* 005eb2e8 MOV ECX,0x500 */
    {   /* 005eb2ed SUB ESP,0x8 */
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
    {   /* 005eb2f0 SUB ECX,EAX */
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
    {   /* 005eb2f2 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 005eb2f6 MOV dword ptr [ESP + 0x24],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb2fa FILD dword ptr [ESP + 0x24] */
    c->r[2] = (c->r[4] + 0x5cu);  /* 005eb2fe LEA EDX,dword ptr [ESP + 0x5c] */
    {   /* 005eb302 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb305 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb306 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb30bu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb306u; recomp_jump(c, 0x5eb30bu); return;
}
__attribute__((noinline)) void fn_005eb30b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x5cu));  /* 005eb30b MOV EAX,dword ptr [ESP + 0x5c] */
    {   /* 005eb30f ADD ESP,0x14 */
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
    {   /* 005eb312 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb314 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005eb315 MOV ECX,EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 005eb317 MOV dword ptr [ESP + 0x14],EDI */
    {   /* 005eb31b CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb320u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb31bu; recomp_jump(c, 0x5eb320u); return;
}
__attribute__((noinline)) void fn_005eb320(X86 *RECOMP_CTX c) {
    {   /* 005eb320 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb321 PUSH 0xa2b240 */
        uint32_t v_ = 0xa2b240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb326 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 005eb32b LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 005eb32f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb330 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb335u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb330u; recomp_jump(c, 0x5eb335u); return;
}
__attribute__((noinline)) void fn_005eb335(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb335 FILD dword ptr [ESP + 0x24] */
    c->r[0] = rd32(0xad53e8u);  /* 005eb339 MOV EAX,dword ptr [0xad53e8] */
    {   /* 005eb33e ADD ESP,0x14 */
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
    {   /* 005eb341 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb343 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = 0x500u;  /* 005eb345 MOV EDX,0x500 */
    {   /* 005eb34a SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005eb34c SUB ESP,0x8 */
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
    {   /* 005eb34f FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 005eb353 MOV dword ptr [ESP + 0x24],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb357 FILD dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[4] + 0x5cu);  /* 005eb35b LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 005eb35f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb362 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb363 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb368u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb363u; recomp_jump(c, 0x5eb368u); return;
}
__attribute__((noinline)) void fn_005eb368(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x48u))) & 0xffu);  /* 005eb368 MOV AL,byte ptr [ESP + 0x48] */
    {   /* 005eb36c ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb36e ADD ESP,0x14 */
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
    {   /* 005eb371 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005eb373 MOV dword ptr [ESP + 0x10],EDI */
    c->r[1] = c->r[5];  /* 005eb377 MOV ECX,EBP */
    if (c->eflags_zf) { c->eip = 0x5eb379u; recomp_jump(c, 0x5eb392u); return; }  /* 005eb379 JE 0x5eb392 */
    c->eip = 0x5eb379u; recomp_jump(c, 0x5eb37bu); return;
}
__attribute__((noinline)) void fn_005eb37b(X86 *RECOMP_CTX c) {
    {   /* 005eb37b CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb380u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb37bu; recomp_jump(c, 0x5eb380u); return;
}
__attribute__((noinline)) void fn_005eb380(X86 *RECOMP_CTX c) {
    {   /* 005eb380 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb381 PUSH 0xa2b230 */
        uint32_t v_ = 0xa2b230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb386 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 005eb38b LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 005eb38f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb390u; recomp_jump(c, 0x5eb3a7u); return;  /* 005eb390 JMP 0x5eb3a7 */
}
__attribute__((noinline)) void fn_005eb392(X86 *RECOMP_CTX c) {
    {   /* 005eb392 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb397u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb392u; recomp_jump(c, 0x5eb397u); return;
}
__attribute__((noinline)) void fn_005eb397(X86 *RECOMP_CTX c) {
    {   /* 005eb397 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb398 PUSH 0xa2b21c */
        uint32_t v_ = 0xa2b21cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb39d PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 005eb3a2 LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 005eb3a6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb3a6u; recomp_jump(c, 0x5eb3a7u); return;
}
__attribute__((noinline)) void fn_005eb3a7(X86 *RECOMP_CTX c) {
    {   /* 005eb3a7 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb3acu);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb3a7u; recomp_jump(c, 0x5eb3acu); return;
}
__attribute__((noinline)) void fn_005eb3ac(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005eb3ac FILD dword ptr [ESP + 0x20] */
    c->r[2] = rd32(0xad53e8u);  /* 005eb3b0 MOV EDX,dword ptr [0xad53e8] */
    {   /* 005eb3b6 ADD ESP,0x10 */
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
    {   /* 005eb3b9 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb3bb PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x500u;  /* 005eb3bd MOV EAX,0x500 */
    {   /* 005eb3c2 SUB ESP,0x8 */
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
    {   /* 005eb3c5 SUB EAX,EDX */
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
    {   /* 005eb3c7 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005eb3cb MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb3cf FILD dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[4] + 0x5cu);  /* 005eb3d3 LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 005eb3d7 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb3da PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb3db CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb3e0u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb3dbu; recomp_jump(c, 0x5eb3e0u); return;
}
__attribute__((noinline)) void fn_005eb3e0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x58u))) & 0xffu);  /* 005eb3e0 MOV AL,byte ptr [ESP + 0x58] */
    {   /* 005eb3e4 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb3e6 ADD ESP,0x14 */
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
    {   /* 005eb3e9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005eb3eb MOV dword ptr [ESP + 0x10],EDI */
    c->r[1] = c->r[5];  /* 005eb3ef MOV ECX,EBP */
    if (c->eflags_zf) { c->eip = 0x5eb3f1u; recomp_jump(c, 0x5eb40au); return; }  /* 005eb3f1 JE 0x5eb40a */
    c->eip = 0x5eb3f1u; recomp_jump(c, 0x5eb3f3u); return;
}
__attribute__((noinline)) void fn_005eb3f3(X86 *RECOMP_CTX c) {
    {   /* 005eb3f3 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb3f8u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb3f3u; recomp_jump(c, 0x5eb3f8u); return;
}
__attribute__((noinline)) void fn_005eb3f8(X86 *RECOMP_CTX c) {
    {   /* 005eb3f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb3f9 PUSH 0xa05674 */
        uint32_t v_ = 0xa05674u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb3fe PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 005eb403 LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 005eb407 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb408u; recomp_jump(c, 0x5eb41fu); return;  /* 005eb408 JMP 0x5eb41f */
}
__attribute__((noinline)) void fn_005eb40a(X86 *RECOMP_CTX c) {
    {   /* 005eb40a CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb40fu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb40au; recomp_jump(c, 0x5eb40fu); return;
}
__attribute__((noinline)) void fn_005eb40f(X86 *RECOMP_CTX c) {
    {   /* 005eb40f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb410 PUSH 0xa05660 */
        uint32_t v_ = 0xa05660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb415 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x58u);  /* 005eb41a LEA EAX,dword ptr [ESP + 0x58] */
    {   /* 005eb41e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb41eu; recomp_jump(c, 0x5eb41fu); return;
}
__attribute__((noinline)) void fn_005eb41f(X86 *RECOMP_CTX c) {
    {   /* 005eb41f CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb424u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb41fu; recomp_jump(c, 0x5eb424u); return;
}
__attribute__((noinline)) void fn_005eb424(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005eb424 FILD dword ptr [ESP + 0x20] */
    c->r[2] = rd32(0xad53e8u);  /* 005eb428 MOV EDX,dword ptr [0xad53e8] */
    {   /* 005eb42e ADD ESP,0x10 */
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
    {   /* 005eb431 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb433 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0x500u;  /* 005eb435 MOV ECX,0x500 */
    {   /* 005eb43a SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 005eb43c SUB ESP,0x8 */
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
    {   /* 005eb43f FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 005eb443 MOV dword ptr [ESP + 0x24],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb447 FILD dword ptr [ESP + 0x24] */
    c->r[2] = (c->r[4] + 0x5cu);  /* 005eb44b LEA EDX,dword ptr [ESP + 0x5c] */
    {   /* 005eb44f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb452 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb453 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb458u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb453u; recomp_jump(c, 0x5eb458u); return;
}
__attribute__((noinline)) void fn_005eb458(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x140u))) & 0xffu);  /* 005eb458 MOV AL,byte ptr [ESP + 0x140] */
    {   /* 005eb45f ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb461 ADD ESP,0x14 */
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
    {   /* 005eb464 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005eb466 MOV dword ptr [ESP + 0x10],EDI */
    c->r[1] = c->r[3];  /* 005eb46a MOV ECX,EBX */
    if (c->eflags_zf) { c->eip = 0x5eb46cu; recomp_jump(c, 0x5eb48du); return; }  /* 005eb46c JE 0x5eb48d */
    c->eip = 0x5eb46cu; recomp_jump(c, 0x5eb46eu); return;
}
__attribute__((noinline)) void fn_005eb46e(X86 *RECOMP_CTX c) {
    {   /* 005eb46e CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb473u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb46eu; recomp_jump(c, 0x5eb473u); return;
}
__attribute__((noinline)) void fn_005eb473(X86 *RECOMP_CTX c) {
    {   /* 005eb473 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005eb474 MOV ECX,EBP */
    {   /* 005eb476 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb47bu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb476u; recomp_jump(c, 0x5eb47bu); return;
}
__attribute__((noinline)) void fn_005eb47b(X86 *RECOMP_CTX c) {
    {   /* 005eb47b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb47c PUSH 0xa2b20c */
        uint32_t v_ = 0xa2b20cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb481 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x5cu);  /* 005eb486 LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 005eb48a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb48bu; recomp_jump(c, 0x5eb4aau); return;  /* 005eb48b JMP 0x5eb4aa */
}
__attribute__((noinline)) void fn_005eb48d(X86 *RECOMP_CTX c) {
    {   /* 005eb48d CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb492u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb48du; recomp_jump(c, 0x5eb492u); return;
}
__attribute__((noinline)) void fn_005eb492(X86 *RECOMP_CTX c) {
    {   /* 005eb492 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005eb493 MOV ECX,EBP */
    {   /* 005eb495 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb49au);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb495u; recomp_jump(c, 0x5eb49au); return;
}
__attribute__((noinline)) void fn_005eb49a(X86 *RECOMP_CTX c) {
    {   /* 005eb49a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb49b PUSH 0xa2b1f4 */
        uint32_t v_ = 0xa2b1f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb4a0 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 005eb4a5 LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 005eb4a9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb4a9u; recomp_jump(c, 0x5eb4aau); return;
}
__attribute__((noinline)) void fn_005eb4aa(X86 *RECOMP_CTX c) {
    {   /* 005eb4aa CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb4afu);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb4aau; recomp_jump(c, 0x5eb4afu); return;
}
__attribute__((noinline)) void fn_005eb4af(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb4af FILD dword ptr [ESP + 0x24] */
    c->r[0] = rd32(0xad53e8u);  /* 005eb4b3 MOV EAX,dword ptr [0xad53e8] */
    {   /* 005eb4b8 ADD ESP,0x14 */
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
    {   /* 005eb4bb PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb4bd PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = 0x500u;  /* 005eb4bf MOV EDX,0x500 */
    {   /* 005eb4c4 SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005eb4c6 SUB ESP,0x8 */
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
    {   /* 005eb4c9 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 005eb4cd MOV dword ptr [ESP + 0x24],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb4d1 FILD dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[4] + 0x5cu);  /* 005eb4d5 LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 005eb4d9 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb4dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb4dd CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb4e2u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb4ddu; recomp_jump(c, 0x5eb4e2u); return;
}
__attribute__((noinline)) void fn_005eb4e2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13cu))) & 0xffu);  /* 005eb4e2 MOV AL,byte ptr [ESP + 0x13c] */
    {   /* 005eb4e9 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb4eb ADD ESP,0x14 */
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
    {   /* 005eb4ee TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005eb4f0 MOV dword ptr [ESP + 0x10],EDI */
    c->r[1] = c->r[5];  /* 005eb4f4 MOV ECX,EBP */
    if (c->eflags_zf) { c->eip = 0x5eb4f6u; recomp_jump(c, 0x5eb50fu); return; }  /* 005eb4f6 JE 0x5eb50f */
    c->eip = 0x5eb4f6u; recomp_jump(c, 0x5eb4f8u); return;
}
__attribute__((noinline)) void fn_005eb4f8(X86 *RECOMP_CTX c) {
    {   /* 005eb4f8 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb4fdu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb4f8u; recomp_jump(c, 0x5eb4fdu); return;
}
__attribute__((noinline)) void fn_005eb4fd(X86 *RECOMP_CTX c) {
    {   /* 005eb4fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb4fe PUSH 0xa056d8 */
        uint32_t v_ = 0xa056d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb503 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 005eb508 LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 005eb50c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb50du; recomp_jump(c, 0x5eb524u); return;  /* 005eb50d JMP 0x5eb524 */
}
__attribute__((noinline)) void fn_005eb50f(X86 *RECOMP_CTX c) {
    {   /* 005eb50f CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb514u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb50fu; recomp_jump(c, 0x5eb514u); return;
}
__attribute__((noinline)) void fn_005eb514(X86 *RECOMP_CTX c) {
    {   /* 005eb514 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb515 PUSH 0xa2b1dc */
        uint32_t v_ = 0xa2b1dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb51a PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 005eb51f LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 005eb523 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb523u; recomp_jump(c, 0x5eb524u); return;
}
__attribute__((noinline)) void fn_005eb524(X86 *RECOMP_CTX c) {
    {   /* 005eb524 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb529u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb524u; recomp_jump(c, 0x5eb529u); return;
}
__attribute__((noinline)) void fn_005eb529(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005eb529 FILD dword ptr [ESP + 0x20] */
    c->r[2] = rd32(0xad53e8u);  /* 005eb52d MOV EDX,dword ptr [0xad53e8] */
    {   /* 005eb533 ADD ESP,0x10 */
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
    {   /* 005eb536 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb538 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x500u;  /* 005eb53a MOV EAX,0x500 */
    {   /* 005eb53f SUB ESP,0x8 */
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
    {   /* 005eb542 SUB EAX,EDX */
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
    {   /* 005eb544 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005eb548 MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb54c FILD dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[4] + 0x5cu);  /* 005eb550 LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 005eb554 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb557 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb558 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb55du);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb558u; recomp_jump(c, 0x5eb55du); return;
}
__attribute__((noinline)) void fn_005eb55d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x44u))) & 0xffu);  /* 005eb55d MOV AL,byte ptr [ESP + 0x44] */
    {   /* 005eb561 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb563 ADD ESP,0x14 */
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
    {   /* 005eb566 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005eb568 MOV dword ptr [ESP + 0x10],EDI */
    c->r[1] = c->r[5];  /* 005eb56c MOV ECX,EBP */
    if (c->eflags_zf) { c->eip = 0x5eb56eu; recomp_jump(c, 0x5eb587u); return; }  /* 005eb56e JE 0x5eb587 */
    c->eip = 0x5eb56eu; recomp_jump(c, 0x5eb570u); return;
}
__attribute__((noinline)) void fn_005eb570(X86 *RECOMP_CTX c) {
    {   /* 005eb570 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb575u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb570u; recomp_jump(c, 0x5eb575u); return;
}
__attribute__((noinline)) void fn_005eb575(X86 *RECOMP_CTX c) {
    {   /* 005eb575 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb576 PUSH 0xa05698 */
        uint32_t v_ = 0xa05698u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb57b PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 005eb580 LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 005eb584 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb585u; recomp_jump(c, 0x5eb59cu); return;  /* 005eb585 JMP 0x5eb59c */
}
__attribute__((noinline)) void fn_005eb587(X86 *RECOMP_CTX c) {
    {   /* 005eb587 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb58cu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb587u; recomp_jump(c, 0x5eb58cu); return;
}
__attribute__((noinline)) void fn_005eb58c(X86 *RECOMP_CTX c) {
    {   /* 005eb58c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb58d PUSH 0xa05684 */
        uint32_t v_ = 0xa05684u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb592 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x58u);  /* 005eb597 LEA EAX,dword ptr [ESP + 0x58] */
    {   /* 005eb59b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb59bu; recomp_jump(c, 0x5eb59cu); return;
}
__attribute__((noinline)) void fn_005eb59c(X86 *RECOMP_CTX c) {
    {   /* 005eb59c CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb5a1u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb59cu; recomp_jump(c, 0x5eb5a1u); return;
}
__attribute__((noinline)) void fn_005eb5a1(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005eb5a1 FILD dword ptr [ESP + 0x20] */
    c->r[2] = rd32(0xad53e8u);  /* 005eb5a5 MOV EDX,dword ptr [0xad53e8] */
    {   /* 005eb5ab ADD ESP,0x10 */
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
    {   /* 005eb5ae PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb5b0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0x500u;  /* 005eb5b2 MOV ECX,0x500 */
    {   /* 005eb5b7 SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 005eb5b9 SUB ESP,0x8 */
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
    {   /* 005eb5bc FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 005eb5c0 MOV dword ptr [ESP + 0x24],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb5c4 FILD dword ptr [ESP + 0x24] */
    c->r[2] = (c->r[4] + 0x5cu);  /* 005eb5c8 LEA EDX,dword ptr [ESP + 0x5c] */
    {   /* 005eb5cc FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb5cf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb5d0 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb5d5u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb5d0u; recomp_jump(c, 0x5eb5d5u); return;
}
__attribute__((noinline)) void fn_005eb5d5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 005eb5d5 MOV AL,byte ptr [ESP + 0x34] */
    {   /* 005eb5d9 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb5db ADD ESP,0x14 */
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
    {   /* 005eb5de TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005eb5e0 MOV dword ptr [ESP + 0x10],EDI */
    c->r[1] = c->r[5];  /* 005eb5e4 MOV ECX,EBP */
    if (c->eflags_zf) { c->eip = 0x5eb5e6u; recomp_jump(c, 0x5eb5ffu); return; }  /* 005eb5e6 JE 0x5eb5ff */
    c->eip = 0x5eb5e6u; recomp_jump(c, 0x5eb5e8u); return;
}
__attribute__((noinline)) void fn_005eb5e8(X86 *RECOMP_CTX c) {
    {   /* 005eb5e8 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb5edu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb5e8u; recomp_jump(c, 0x5eb5edu); return;
}
__attribute__((noinline)) void fn_005eb5ed(X86 *RECOMP_CTX c) {
    {   /* 005eb5ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb5ee PUSH 0xa2b1c8 */
        uint32_t v_ = 0xa2b1c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb5f3 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x58u);  /* 005eb5f8 LEA EAX,dword ptr [ESP + 0x58] */
    {   /* 005eb5fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb5fdu; recomp_jump(c, 0x5eb614u); return;  /* 005eb5fd JMP 0x5eb614 */
}
__attribute__((noinline)) void fn_005eb5ff(X86 *RECOMP_CTX c) {
    {   /* 005eb5ff CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb604u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb5ffu; recomp_jump(c, 0x5eb604u); return;
}
__attribute__((noinline)) void fn_005eb604(X86 *RECOMP_CTX c) {
    {   /* 005eb604 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb605 PUSH 0xa2b1b0 */
        uint32_t v_ = 0xa2b1b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb60a PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 005eb60f LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 005eb613 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb613u; recomp_jump(c, 0x5eb614u); return;
}
__attribute__((noinline)) void fn_005eb614(X86 *RECOMP_CTX c) {
    {   /* 005eb614 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb619u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb614u; recomp_jump(c, 0x5eb619u); return;
}
__attribute__((noinline)) void fn_005eb619(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005eb619 FILD dword ptr [ESP + 0x20] */
    c->r[0] = rd32(0xad53e8u);  /* 005eb61d MOV EAX,dword ptr [0xad53e8] */
    {   /* 005eb622 ADD ESP,0x10 */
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
    {   /* 005eb625 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb627 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = 0x500u;  /* 005eb629 MOV EDX,0x500 */
    {   /* 005eb62e SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005eb630 SUB ESP,0x8 */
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
    {   /* 005eb633 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 005eb637 MOV dword ptr [ESP + 0x24],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb63b FILD dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[4] + 0x5cu);  /* 005eb63f LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 005eb643 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb646 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb647 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb64cu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb647u; recomp_jump(c, 0x5eb64cu); return;
}
__attribute__((noinline)) void fn_005eb64c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 005eb64c MOV AL,byte ptr [ESP + 0x2c] */
    {   /* 005eb650 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    {   /* 005eb652 ADD ESP,0x14 */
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
    {   /* 005eb655 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 005eb657 MOV dword ptr [ESP + 0x10],EDI */
    c->r[1] = c->r[3];  /* 005eb65b MOV ECX,EBX */
    if (c->eflags_zf) { c->eip = 0x5eb65du; recomp_jump(c, 0x5eb676u); return; }  /* 005eb65d JE 0x5eb676 */
    c->eip = 0x5eb65du; recomp_jump(c, 0x5eb65fu); return;
}
__attribute__((noinline)) void fn_005eb65f(X86 *RECOMP_CTX c) {
    {   /* 005eb65f CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb664u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb65fu; recomp_jump(c, 0x5eb664u); return;
}
__attribute__((noinline)) void fn_005eb664(X86 *RECOMP_CTX c) {
    {   /* 005eb664 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb665 PUSH 0xa2b1a0 */
        uint32_t v_ = 0xa2b1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb66a PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 005eb66f LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 005eb673 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb674u; recomp_jump(c, 0x5eb68bu); return;  /* 005eb674 JMP 0x5eb68b */
}
__attribute__((noinline)) void fn_005eb676(X86 *RECOMP_CTX c) {
    {   /* 005eb676 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb67bu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb676u; recomp_jump(c, 0x5eb67bu); return;
}
__attribute__((noinline)) void fn_005eb67b(X86 *RECOMP_CTX c) {
    {   /* 005eb67b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb67c PUSH 0xa2b18c */
        uint32_t v_ = 0xa2b18cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb681 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 005eb686 LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 005eb68a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb68au; recomp_jump(c, 0x5eb68bu); return;
}
__attribute__((noinline)) void fn_005eb68b(X86 *RECOMP_CTX c) {
    {   /* 005eb68b CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb690u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb68bu; recomp_jump(c, 0x5eb690u); return;
}
__attribute__((noinline)) void fn_005eb690(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005eb690 FILD dword ptr [ESP + 0x20] */
    c->r[1] = rd32(0xad53e8u);  /* 005eb694 MOV ECX,dword ptr [0xad53e8] */
    {   /* 005eb69a ADD ESP,0x10 */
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
    {   /* 005eb69d PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb69f PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x500u;  /* 005eb6a1 MOV EAX,0x500 */
    {   /* 005eb6a6 SUB EAX,ECX */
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
    {   /* 005eb6a8 SUB ESP,0x8 */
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
    {   /* 005eb6ab FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005eb6af MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb6b3 FILD dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[4] + 0x5cu);  /* 005eb6b7 LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 005eb6bb FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb6be PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb6bf CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb6c4u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb6bfu; recomp_jump(c, 0x5eb6c4u); return;
}
__attribute__((noinline)) void fn_005eb6c4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 005eb6c4 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 005eb6c8 ADD ESP,0x14 */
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
    {   /* 005eb6cb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005eb6cc MOV ECX,EBP */
    {   /* 005eb6ce CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb6d3u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb6ceu; recomp_jump(c, 0x5eb6d3u); return;
}
__attribute__((noinline)) void fn_005eb6d3(X86 *RECOMP_CTX c) {
    {   /* 005eb6d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005eb6d4 MOV ECX,EBX */
    {   /* 005eb6d6 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb6dbu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x5eb6d6u; recomp_jump(c, 0x5eb6dbu); return;
}
__attribute__((noinline)) void fn_005eb6db(X86 *RECOMP_CTX c) {
    {   /* 005eb6db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb6dc PUSH 0xa2b16c */
        uint32_t v_ = 0xa2b16cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x5cu);  /* 005eb6e1 LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 005eb6e5 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb6ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb6eb CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb6f0u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x5eb6ebu; recomp_jump(c, 0x5eb6f0u); return;
}
__attribute__((noinline)) void fn_005eb6f0(X86 *RECOMP_CTX c) {
    {   /* 005eb6f0 ADD ESP,0x18 */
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
    {   /* 005eb6f3 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    c->r[6] = rd32(0xad53e8u);  /* 005eb6f5 MOV ESI,dword ptr [0xad53e8] */
    {   /* 005eb6fb PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 005eb6fd MOV dword ptr [ESP + 0x18],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 005eb701 FILD dword ptr [ESP + 0x18] */
    {   /* 005eb705 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0x500u;  /* 005eb707 MOV ECX,0x500 */
    {   /* 005eb70c SUB ESP,0x8 */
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
    {   /* 005eb70f SUB ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    {   /* 005eb711 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 005eb715 MOV dword ptr [ESP + 0x24],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005eb719 FILD dword ptr [ESP + 0x24] */
    c->r[2] = (c->r[4] + 0x5cu);  /* 005eb71d LEA EDX,dword ptr [ESP + 0x5c] */
    {   /* 005eb721 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005eb724 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb725 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb72au);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x5eb725u; recomp_jump(c, 0x5eb72au); return;
}
__attribute__((noinline)) void fn_005eb72a(X86 *RECOMP_CTX c) {
    {   /* 005eb72a ADD ESP,0x14 */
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
    c->eip = 0x5eb72du; recomp_jump(c, 0x5eb737u); return;  /* 005eb72d JMP 0x5eb737 */
}
__attribute__((noinline)) void fn_005eb72f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 005eb72f MOV dword ptr [ESP + 0x1c],0xffffffff */
    c->eip = 0x5eb72fu; recomp_jump(c, 0x5eb737u); return;
}
__attribute__((noinline)) void fn_005eb737(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x114u));  /* 005eb737 MOV ECX,dword ptr [ESP + 0x114] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005eb73e MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005eb742 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005eb743 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005eb744 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005eb745 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005eb746 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb74bu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5eb746u; recomp_jump(c, 0x5eb74bu); return;
}
__attribute__((noinline)) void fn_005eb74b(X86 *RECOMP_CTX c) {
    {   /* 005eb74b ADD ESP,0x108 */
        uint32_t a_ = c->r[4], b_ = 0x108u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 005eb751 RET 0x18 */
}
__attribute__((noinline)) void fn_005eb760(X86 *RECOMP_CTX c) {
    {   /* 005eb760 SUB ESP,0x21c */
        uint32_t a_ = c->r[4], b_ = 0x21cu;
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
    c->r[0] = rd32(0xad3404u);  /* 005eb766 MOV EAX,dword ptr [0xad3404] */
    {   /* 005eb76b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb76c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb76d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x224u), (uint32_t)(c->r[0]));  /* 005eb76f MOV dword ptr [ESP + 0x224],EAX */
    c->r[0] = rd32((c->r[4] + 0x230u));  /* 005eb776 MOV EAX,dword ptr [ESP + 0x230] */
    {   /* 005eb77d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005eb77f MOV EDI,ECX */
    c->r[1] = rd32((c->r[4] + 0x230u));  /* 005eb781 MOV ECX,dword ptr [ESP + 0x230] */
    {   /* 005eb788 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb789 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb78a CALL 0x524710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb78fu);
        recomp_call(c, 0x524710u);
    }
    c->eip = 0x5eb78au; recomp_jump(c, 0x5eb78fu); return;
}
__attribute__((noinline)) void fn_005eb78f(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005eb78f MOV EBX,EAX */
    c->r[1] = c->r[7];  /* 005eb791 MOV ECX,EDI */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 005eb793 MOV dword ptr [ESP + 0xc],EBX */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 005eb797 MOV dword ptr [ESP + 0x8],0x0 */
    {   /* 005eb79f CALL 0x5e3720 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb7a4u);
        recomp_call(c, 0x5e3720u);
    }
    c->eip = 0x5eb79fu; recomp_jump(c, 0x5eb7a4u); return;
}
__attribute__((noinline)) void fn_005eb7a4(X86 *RECOMP_CTX c) {
    {   /* 005eb7a4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eb7a6u; recomp_jump(c, 0x5eb91au); return; }  /* 005eb7a6 JE 0x5eb91a */
    c->eip = 0x5eb7a6u; recomp_jump(c, 0x5eb7acu); return;
}
__attribute__((noinline)) void fn_005eb7ac(X86 *RECOMP_CTX c) {
    {   /* 005eb7ac PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb7ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0xcu));  /* 005eb7ae MOV ESI,dword ptr [EBX + 0xc] */
    {   /* 005eb7b1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eb7b3u; recomp_jump(c, 0x5eb7c4u); return; }  /* 005eb7b3 JE 0x5eb7c4 */
    c->eip = 0x5eb7b3u; recomp_jump(c, 0x5eb7b5u); return;
}
__attribute__((noinline)) void fn_005eb7b5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005eb7b5 MOV ECX,ESI */
    {   /* 005eb7b7 CALL 0x5255d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb7bcu);
        recomp_call(c, 0x5255d0u);
    }
    c->eip = 0x5eb7b7u; recomp_jump(c, 0x5eb7bcu); return;
}
__attribute__((noinline)) void fn_005eb7bc(X86 *RECOMP_CTX c) {
    {   /* 005eb7bc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005eb7bd MOV ECX,ESI */
    {   /* 005eb7bf CALL 0x526350 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb7c4u);
        recomp_call(c, 0x526350u);
    }
    c->eip = 0x5eb7bfu; recomp_jump(c, 0x5eb7c4u); return;
}
__attribute__((noinline)) void fn_005eb7c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 005eb7c4 MOV ECX,dword ptr [0xad51a8] */
    c->r[5] = rd32((c->r[1] + 0x20u));  /* 005eb7ca MOV EBP,dword ptr [ECX + 0x20] */
    {   /* 005eb7cd TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eb7cfu; recomp_jump(c, 0x5eb908u); return; }  /* 005eb7cf JE 0x5eb908 */
    c->eip = 0x5eb7cfu; recomp_jump(c, 0x5eb7d5u); return;
}
__attribute__((noinline)) void fn_005eb7d5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005eb7d5 MOV ECX,EBX */
    {   /* 005eb7d7 CALL 0x69e850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb7dcu);
        recomp_call(c, 0x69e850u);
    }
    c->eip = 0x5eb7d7u; recomp_jump(c, 0x5eb7dcu); return;
}
__attribute__((noinline)) void fn_005eb7dc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005eb7dc MOV ECX,EBX */
    {   /* 005eb7de CALL 0x69e1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb7e3u);
        recomp_call(c, 0x69e1a0u);
    }
    c->eip = 0x5eb7deu; recomp_jump(c, 0x5eb7e3u); return;
}
__attribute__((noinline)) void fn_005eb7e3(X86 *RECOMP_CTX c) {
    {   /* 005eb7e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005eb7e5 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_zf) { c->eip = 0x5eb7e9u; recomp_jump(c, 0x5eb908u); return; }  /* 005eb7e9 JE 0x5eb908 */
    c->eip = 0x5eb7e9u; recomp_jump(c, 0x5eb7efu); return;
}
__attribute__((noinline)) void fn_005eb7ef(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x10u));  /* 005eb7ef MOV EDX,dword ptr [EAX + 0x10] */
    {   /* 005eb7f2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2cu);  /* 005eb7f3 LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 005eb7f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb7f8 CALL 0x4027c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb7fdu);
        recomp_call(c, 0x4027c0u);
    }
    c->eip = 0x5eb7f8u; recomp_jump(c, 0x5eb7fdu); return;
}
__attribute__((noinline)) void fn_005eb7fd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x240u))) & 0xffu);  /* 005eb7fd MOV AL,byte ptr [ESP + 0x240] */
    {   /* 005eb804 ADD ESP,0x8 */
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
    {   /* 005eb807 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005eb809 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb80b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x5eb80du; recomp_jump(c, 0x5eb81bu); return; }  /* 005eb80d JE 0x5eb81b */
    c->eip = 0x5eb80du; recomp_jump(c, 0x5eb80fu); return;
}
__attribute__((noinline)) void fn_005eb80f(X86 *RECOMP_CTX c) {
    {   /* 005eb80f PUSH 0x105 */
        uint32_t v_ = 0x105u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 005eb814 LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 005eb818 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb819u; recomp_jump(c, 0x5eb825u); return;  /* 005eb819 JMP 0x5eb825 */
}
__attribute__((noinline)) void fn_005eb81b(X86 *RECOMP_CTX c) {
    {   /* 005eb81b PUSH 0x106 */
        uint32_t v_ = 0x106u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x34u);  /* 005eb820 LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 005eb824 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5eb824u; recomp_jump(c, 0x5eb825u); return;
}
__attribute__((noinline)) void fn_005eb825(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005eb825 MOV ECX,EBP */
    {   /* 005eb827 CALL 0x695690 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb82cu);
        recomp_call(c, 0x695690u);
    }
    c->eip = 0x5eb827u; recomp_jump(c, 0x5eb82cu); return;
}
__attribute__((noinline)) void fn_005eb82c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005eb82c MOV ESI,EAX */
    {   /* 005eb82e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eb830u; recomp_jump(c, 0x5eb8ddu); return; }  /* 005eb830 JE 0x5eb8dd */
    c->eip = 0x5eb830u; recomp_jump(c, 0x5eb836u); return;
}
__attribute__((noinline)) void fn_005eb836(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x238u))) & 0xffu);  /* 005eb836 MOV AL,byte ptr [ESP + 0x238] */
    {   /* 005eb83d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5eb83fu; recomp_jump(c, 0x5eb895u); return; }  /* 005eb83f JNE 0x5eb895 */
    c->eip = 0x5eb83fu; recomp_jump(c, 0x5eb841u); return;
}
__attribute__((noinline)) void fn_005eb841(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005eb841 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005eb843 MOV ECX,EDI */
    {   /* 005eb845 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x5eb84bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5eb845u; recomp_jump(c, 0x5eb84bu); return;
}
__attribute__((noinline)) void fn_005eb84b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 005eb84b MOV ECX,dword ptr [EAX + 0x4] */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 005eb84e MOV EDX,dword ptr [EAX + 0x8] */
    c->r[3] = rd32(c->r[0]);  /* 005eb851 MOV EBX,dword ptr [EAX] */
    c->r[0] = rd32(0xae6410u);  /* 005eb853 MOV EAX,dword ptr [0xae6410] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 005eb858 MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = rd32(0xae648cu);  /* 005eb85c MOV ECX,dword ptr [0xae648c] */
    {   /* 005eb862 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 005eb863 MOV dword ptr [ESP + 0x28],EDX */
    c->r[2] = rd32(c->r[6]);  /* 005eb867 MOV EDX,dword ptr [ESI] */
    {   /* 005eb869 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb86a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005eb86b MOV ECX,EBP */
    {   /* 005eb86d CALL 0x6950d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb872u);
        recomp_call(c, 0x6950d0u);
    }
    c->eip = 0x5eb86du; recomp_jump(c, 0x5eb872u); return;
}
__attribute__((noinline)) void fn_005eb872(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 005eb872 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005eb876 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 005eb87a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb87b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb87c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005eb87d MOV ECX,ESI */
    {   /* 005eb87f CALL 0x69e050 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb884u);
        recomp_call(c, 0x69e050u);
    }
    c->eip = 0x5eb87fu; recomp_jump(c, 0x5eb884u); return;
}
__attribute__((noinline)) void fn_005eb884(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005eb884 MOV EDX,dword ptr [ESI] */
    {   /* 005eb886 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb887 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005eb888 MOV ECX,EBP */
    {   /* 005eb88a CALL 0x6929e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb88fu);
        recomp_call(c, 0x6929e0u);
    }
    c->eip = 0x5eb88au; recomp_jump(c, 0x5eb88fu); return;
}
__attribute__((noinline)) void fn_005eb88f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 005eb88f MOV EBX,dword ptr [ESP + 0x14] */
    c->eip = 0x5eb893u; recomp_jump(c, 0x5eb8aeu); return;  /* 005eb893 JMP 0x5eb8ae */
}
__attribute__((noinline)) void fn_005eb895(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xae63f4u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ec940u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005eb8a1 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb8a6u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5eb8a1u; recomp_jump(c, 0x5eb8a6u); return;
}
__attribute__((noinline)) void fn_005eb8a6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005eb8a6 MOV ECX,ESI */
    {   /* 005eb8a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb8a9 CALL 0x69dfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb8aeu);
        recomp_call(c, 0x69dfb0u);
    }
    c->eip = 0x5eb8a9u; recomp_jump(c, 0x5eb8aeu); return;
}
__attribute__((noinline)) void fn_005eb8ae(X86 *RECOMP_CTX c) {
    {   /* 005eb8ae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005eb8b0 MOV ECX,ESI */
    {   /* 005eb8b2 CALL 0x69de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb8b7u);
        recomp_call(c, 0x69de90u);
    }
    c->eip = 0x5eb8b2u; recomp_jump(c, 0x5eb8b7u); return;
}
__attribute__((noinline)) void fn_005eb8b7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x58u));  /* 005eb8b7 MOV EDI,dword ptr [EDI + 0x58] */
    c->r[0] = rd32(c->r[7]);  /* 005eb8ba MOV EAX,dword ptr [EDI] */
    {   /* 005eb8bc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb8bd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005eb8bf MOV ECX,EDI */
    {   /* 005eb8c1 CALL dword ptr [EAX + 0x33c] */
        uint32_t t_ = rd32((c->r[0] + 0x33cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5eb8c7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5eb8c1u; recomp_jump(c, 0x5eb8c7u); return;
}
__attribute__((noinline)) void fn_005eb8c7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005eb8c7 MOV ECX,ESI */
    {   /* 005eb8c9 CALL 0x69e030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb8ceu);
        recomp_call(c, 0x69e030u);
    }
    c->eip = 0x5eb8c9u; recomp_jump(c, 0x5eb8ceu); return;
}
__attribute__((noinline)) void fn_005eb8ce(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 005eb8ce MOVZX ECX,AX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 005eb8d1 MOV dword ptr [ESP + 0x14],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005eb8d5 FILD dword ptr [ESP + 0x14] */
    {   /* 005eb8d9 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5eb8d9u; recomp_jump(c, 0x5eb8ddu); return;
}
__attribute__((noinline)) void fn_005eb8dd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae1488u)) & 0xffu);  /* 005eb8dd MOV AL,byte ptr [0xae1488] */
    {   /* 005eb8e2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eb8e4u; recomp_jump(c, 0x5eb908u); return; }  /* 005eb8e4 JE 0x5eb908 */
    c->eip = 0x5eb8e4u; recomp_jump(c, 0x5eb8e6u); return;
}
__attribute__((noinline)) void fn_005eb8e6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x23cu))) & 0xffu);  /* 005eb8e6 MOV AL,byte ptr [ESP + 0x23c] */
    {   /* 005eb8ed TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5eb8efu; recomp_jump(c, 0x5eb908u); return; }  /* 005eb8ef JNE 0x5eb908 */
    c->eip = 0x5eb8efu; recomp_jump(c, 0x5eb8f1u); return;
}
__attribute__((noinline)) void fn_005eb8f1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005eb8f1 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[2]);  /* 005eb8f5 MOV EAX,dword ptr [EDX] */
    {   /* 005eb8f7 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb8fc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb8fe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb8ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb900 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb905u);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x5eb900u; recomp_jump(c, 0x5eb905u); return;
}
__attribute__((noinline)) void fn_005eb905(X86 *RECOMP_CTX c) {
    {   /* 005eb905 ADD ESP,0x10 */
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
    c->eip = 0x5eb905u; recomp_jump(c, 0x5eb908u); return;
}
__attribute__((noinline)) void fn_005eb908(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005eb908 MOV ECX,EBX */
    {   /* 005eb90a CALL 0x69ee80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb90fu);
        recomp_call(c, 0x69ee80u);
    }
    c->eip = 0x5eb90au; recomp_jump(c, 0x5eb90fu); return;
}
__attribute__((noinline)) void fn_005eb90f(X86 *RECOMP_CTX c) {
    {   /* 005eb90f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb910 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb915u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5eb910u; recomp_jump(c, 0x5eb915u); return;
}
__attribute__((noinline)) void fn_005eb915(X86 *RECOMP_CTX c) {
    {   /* 005eb915 ADD ESP,0x4 */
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
    {   /* 005eb918 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005eb919 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x5eb919u; recomp_jump(c, 0x5eb91au); return;
}
__attribute__((noinline)) void fn_005eb91a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x220u));  /* 005eb91a MOV ECX,dword ptr [ESP + 0x220] */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 005eb921 FLD float ptr [ESP + 0x8] */
    {   /* 005eb925 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005eb926 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005eb927 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb92cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5eb927u; recomp_jump(c, 0x5eb92cu); return;
}
__attribute__((noinline)) void fn_005eb92c(X86 *RECOMP_CTX c) {
    {   /* 005eb92c ADD ESP,0x21c */
        uint32_t a_ = c->r[4], b_ = 0x21cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 005eb932 RET 0x14 */
}
__attribute__((noinline)) void fn_005eb940(X86 *RECOMP_CTX c) {
    {   /* 005eb940 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb942 PUSH 0x9840e9 */
        uint32_t v_ = 0x9840e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005eb947 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005eb94d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005eb94e MOV dword ptr FS:[0x0],ESP */
    {   /* 005eb955 SUB ESP,0x22c */
        uint32_t a_ = c->r[4], b_ = 0x22cu;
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
    c->r[0] = rd32(0xad3404u);  /* 005eb95b MOV EAX,dword ptr [0xad3404] */
    {   /* 005eb960 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb961 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb962 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005eb963 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24cu));  /* 005eb964 MOV EDI,dword ptr [ESP + 0x24c] */
    {   /* 005eb96b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005eb96d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005eb96e MOV ESI,ECX */
    {   /* 005eb970 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 005eb971 LEA ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x240u), (uint32_t)(c->r[0]));  /* 005eb975 MOV dword ptr [ESP + 0x240],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 005eb97c MOV dword ptr [ESP + 0x1c],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 005eb984 MOV dword ptr [ESP + 0x28],EBX */
    wr16((c->r[4] + 0x2cu), (uint16_t)((uint16_t)c->r[3]));  /* 005eb988 MOV word ptr [ESP + 0x2c],BX */
    wr16((c->r[4] + 0x2eu), (uint16_t)((uint16_t)c->r[3]));  /* 005eb98d MOV word ptr [ESP + 0x2e],BX */
    {   /* 005eb992 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb997u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5eb992u; recomp_jump(c, 0x5eb997u); return;
}
__attribute__((noinline)) void fn_005eb997(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005eb997 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005eb99a MOV EAX,dword ptr [ECX] */
    wr32((c->r[4] + 0x244u), (uint32_t)(c->r[3]));  /* 005eb99c MOV dword ptr [ESP + 0x244],EBX */
    {   /* 005eb9a3 CALL dword ptr [EAX + 0x25c] */
        uint32_t t_ = rd32((c->r[0] + 0x25cu));
        c->r[4] -= 4; wr32(c->r[4], 0x5eb9a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5eb9a3u; recomp_jump(c, 0x5eb9a9u); return;
}
__attribute__((noinline)) void fn_005eb9a9(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005eb9a9 MOV EBP,EAX */
    c->r[2] = (c->r[4] + 0x38u);  /* 005eb9ab LEA EDX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 005eb9af MOV dword ptr [ESP + 0x1c],EBP */
    c->r[0] = c->r[7];  /* 005eb9b3 MOV EAX,EDI */
    {   /* 005eb9b5 SUB EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5eb9b5u; recomp_jump(c, 0x5eb9b7u); return;
}
__attribute__((noinline)) void fn_005eb9b7(X86 *RECOMP_CTX c) {
L_005eb9b7: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 005eb9b7 MOV CL,byte ptr [EAX] */
    wr8((c->r[2] + c->r[0]), (uint8_t)((uint8_t)c->r[1]));  /* 005eb9b9 MOV byte ptr [EDX + EAX*0x1],CL */
    {   /* 005eb9bc INC EAX */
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
    {   /* 005eb9bd TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x005eb9b7u); }  /* 005eb9bf JNE 0x5eb9b7 */
    c->eip = 0x5eb9bfu; recomp_jump(c, 0x5eb9c1u); return;
}
__attribute__((noinline)) void fn_005eb9c1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005eb9c1 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005eb9c3 MOV ECX,ESI */
    {   /* 005eb9c5 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x5eb9cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5eb9c5u; recomp_jump(c, 0x5eb9cbu); return;
}
__attribute__((noinline)) void fn_005eb9cb(X86 *RECOMP_CTX c) {
    {   /* 005eb9cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5eb9cdu; recomp_jump(c, 0x5ebe29u); return; }  /* 005eb9cd JE 0x5ebe29 */
    c->eip = 0x5eb9cdu; recomp_jump(c, 0x5eb9d3u); return;
}
__attribute__((noinline)) void fn_005eb9d3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005eb9d3 MOV ECX,ESI */
    {   /* 005eb9d5 CALL 0x5e3720 */
        c->r[4] -= 4; wr32(c->r[4], 0x5eb9dau);
        recomp_call(c, 0x5e3720u);
    }
    c->eip = 0x5eb9d5u; recomp_jump(c, 0x5eb9dau); return;
}
__attribute__((noinline)) void fn_005eb9da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005eb9da MOV EAX,dword ptr [0xad51d4] */
    {   /* 005eb9df CMP ESI,EAX */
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
    c->r[3] = (c->r[3] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005eb9e1 SETE BL */
    {   /* 005eb9e4 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 005eb9e6 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x5eb9eeu; recomp_jump(c, 0x5eb9f7u); return; }  /* 005eb9ee JE 0x5eb9f7 */
    c->eip = 0x5eb9eeu; recomp_jump(c, 0x5eb9f0u); return;
}
__attribute__((noinline)) void fn_005eb9f0(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 005eb9f0 MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x5eb9f5u; recomp_jump(c, 0x5eba02u); return;  /* 005eb9f5 JMP 0x5eba02 */
}
__attribute__((noinline)) void fn_005eb9f7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x264u))) & 0xffu);  /* 005eb9f7 MOV CL,byte ptr [ESP + 0x264] */
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[1]));  /* 005eb9fe MOV byte ptr [ESP + 0x13],CL */
    c->eip = 0x5eb9feu; recomp_jump(c, 0x5eba02u); return;
}
bool unit_005eaee2(X86* c, uint32_t va) {
    switch (va) {
    case 0x5eaee2: fn_005eaee2(c); return true;
    case 0x5eaef5: fn_005eaef5(c); return true;
    case 0x5eaefc: fn_005eaefc(c); return true;
    case 0x5eaf0d: fn_005eaf0d(c); return true;
    case 0x5eaf18: fn_005eaf18(c); return true;
    case 0x5eaf21: fn_005eaf21(c); return true;
    case 0x5eaf25: fn_005eaf25(c); return true;
    case 0x5eaf30: fn_005eaf30(c); return true;
    case 0x5eaf3b: fn_005eaf3b(c); return true;
    case 0x5eaf45: fn_005eaf45(c); return true;
    case 0x5eaf4a: fn_005eaf4a(c); return true;
    case 0x5eaf52: fn_005eaf52(c); return true;
    case 0x5eaf65: fn_005eaf65(c); return true;
    case 0x5eaf72: fn_005eaf72(c); return true;
    case 0x5eaf7b: fn_005eaf7b(c); return true;
    case 0x5eaf83: fn_005eaf83(c); return true;
    case 0x5eaf8b: fn_005eaf8b(c); return true;
    case 0x5eaf9d: fn_005eaf9d(c); return true;
    case 0x5eafa5: fn_005eafa5(c); return true;
    case 0x5eafa9: fn_005eafa9(c); return true;
    case 0x5eafb3: fn_005eafb3(c); return true;
    case 0x5eafbf: fn_005eafbf(c); return true;
    case 0x5eafc9: fn_005eafc9(c); return true;
    case 0x5eafcd: fn_005eafcd(c); return true;
    case 0x5eafd3: fn_005eafd3(c); return true;
    case 0x5eafde: fn_005eafde(c); return true;
    case 0x5eaff3: fn_005eaff3(c); return true;
    case 0x5eb01e: fn_005eb01e(c); return true;
    case 0x5eb024: fn_005eb024(c); return true;
    case 0x5eb034: fn_005eb034(c); return true;
    case 0x5eb049: fn_005eb049(c); return true;
    case 0x5eb07d: fn_005eb07d(c); return true;
    case 0x5eb094: fn_005eb094(c); return true;
    case 0x5eb0a9: fn_005eb0a9(c); return true;
    case 0x5eb0dd: fn_005eb0dd(c); return true;
    case 0x5eb0f2: fn_005eb0f2(c); return true;
    case 0x5eb107: fn_005eb107(c); return true;
    case 0x5eb13b: fn_005eb13b(c); return true;
    case 0x5eb15b: fn_005eb15b(c); return true;
    case 0x5eb18f: fn_005eb18f(c); return true;
    case 0x5eb1b3: fn_005eb1b3(c); return true;
    case 0x5eb1e6: fn_005eb1e6(c); return true;
    case 0x5eb1fb: fn_005eb1fb(c); return true;
    case 0x5eb207: fn_005eb207(c); return true;
    case 0x5eb21c: fn_005eb21c(c); return true;
    case 0x5eb250: fn_005eb250(c); return true;
    case 0x5eb265: fn_005eb265(c); return true;
    case 0x5eb27a: fn_005eb27a(c); return true;
    case 0x5eb2ae: fn_005eb2ae(c); return true;
    case 0x5eb2c3: fn_005eb2c3(c); return true;
    case 0x5eb2d8: fn_005eb2d8(c); return true;
    case 0x5eb30b: fn_005eb30b(c); return true;
    case 0x5eb320: fn_005eb320(c); return true;
    case 0x5eb335: fn_005eb335(c); return true;
    case 0x5eb368: fn_005eb368(c); return true;
    case 0x5eb37b: fn_005eb37b(c); return true;
    case 0x5eb380: fn_005eb380(c); return true;
    case 0x5eb392: fn_005eb392(c); return true;
    case 0x5eb397: fn_005eb397(c); return true;
    case 0x5eb3a7: fn_005eb3a7(c); return true;
    case 0x5eb3ac: fn_005eb3ac(c); return true;
    case 0x5eb3e0: fn_005eb3e0(c); return true;
    case 0x5eb3f3: fn_005eb3f3(c); return true;
    case 0x5eb3f8: fn_005eb3f8(c); return true;
    case 0x5eb40a: fn_005eb40a(c); return true;
    case 0x5eb40f: fn_005eb40f(c); return true;
    case 0x5eb41f: fn_005eb41f(c); return true;
    case 0x5eb424: fn_005eb424(c); return true;
    case 0x5eb458: fn_005eb458(c); return true;
    case 0x5eb46e: fn_005eb46e(c); return true;
    case 0x5eb473: fn_005eb473(c); return true;
    case 0x5eb47b: fn_005eb47b(c); return true;
    case 0x5eb48d: fn_005eb48d(c); return true;
    case 0x5eb492: fn_005eb492(c); return true;
    case 0x5eb49a: fn_005eb49a(c); return true;
    case 0x5eb4aa: fn_005eb4aa(c); return true;
    case 0x5eb4af: fn_005eb4af(c); return true;
    case 0x5eb4e2: fn_005eb4e2(c); return true;
    case 0x5eb4f8: fn_005eb4f8(c); return true;
    case 0x5eb4fd: fn_005eb4fd(c); return true;
    case 0x5eb50f: fn_005eb50f(c); return true;
    case 0x5eb514: fn_005eb514(c); return true;
    case 0x5eb524: fn_005eb524(c); return true;
    case 0x5eb529: fn_005eb529(c); return true;
    case 0x5eb55d: fn_005eb55d(c); return true;
    case 0x5eb570: fn_005eb570(c); return true;
    case 0x5eb575: fn_005eb575(c); return true;
    case 0x5eb587: fn_005eb587(c); return true;
    case 0x5eb58c: fn_005eb58c(c); return true;
    case 0x5eb59c: fn_005eb59c(c); return true;
    case 0x5eb5a1: fn_005eb5a1(c); return true;
    case 0x5eb5d5: fn_005eb5d5(c); return true;
    case 0x5eb5e8: fn_005eb5e8(c); return true;
    case 0x5eb5ed: fn_005eb5ed(c); return true;
    case 0x5eb5ff: fn_005eb5ff(c); return true;
    case 0x5eb604: fn_005eb604(c); return true;
    case 0x5eb614: fn_005eb614(c); return true;
    case 0x5eb619: fn_005eb619(c); return true;
    case 0x5eb64c: fn_005eb64c(c); return true;
    case 0x5eb65f: fn_005eb65f(c); return true;
    case 0x5eb664: fn_005eb664(c); return true;
    case 0x5eb676: fn_005eb676(c); return true;
    case 0x5eb67b: fn_005eb67b(c); return true;
    case 0x5eb68b: fn_005eb68b(c); return true;
    case 0x5eb690: fn_005eb690(c); return true;
    case 0x5eb6c4: fn_005eb6c4(c); return true;
    case 0x5eb6d3: fn_005eb6d3(c); return true;
    case 0x5eb6db: fn_005eb6db(c); return true;
    case 0x5eb6f0: fn_005eb6f0(c); return true;
    case 0x5eb72a: fn_005eb72a(c); return true;
    case 0x5eb72f: fn_005eb72f(c); return true;
    case 0x5eb737: fn_005eb737(c); return true;
    case 0x5eb74b: fn_005eb74b(c); return true;
    case 0x5eb760: fn_005eb760(c); return true;
    case 0x5eb78f: fn_005eb78f(c); return true;
    case 0x5eb7a4: fn_005eb7a4(c); return true;
    case 0x5eb7ac: fn_005eb7ac(c); return true;
    case 0x5eb7b5: fn_005eb7b5(c); return true;
    case 0x5eb7bc: fn_005eb7bc(c); return true;
    case 0x5eb7c4: fn_005eb7c4(c); return true;
    case 0x5eb7d5: fn_005eb7d5(c); return true;
    case 0x5eb7dc: fn_005eb7dc(c); return true;
    case 0x5eb7e3: fn_005eb7e3(c); return true;
    case 0x5eb7ef: fn_005eb7ef(c); return true;
    case 0x5eb7fd: fn_005eb7fd(c); return true;
    case 0x5eb80f: fn_005eb80f(c); return true;
    case 0x5eb81b: fn_005eb81b(c); return true;
    case 0x5eb825: fn_005eb825(c); return true;
    case 0x5eb82c: fn_005eb82c(c); return true;
    case 0x5eb836: fn_005eb836(c); return true;
    case 0x5eb841: fn_005eb841(c); return true;
    case 0x5eb84b: fn_005eb84b(c); return true;
    case 0x5eb872: fn_005eb872(c); return true;
    case 0x5eb884: fn_005eb884(c); return true;
    case 0x5eb88f: fn_005eb88f(c); return true;
    case 0x5eb895: fn_005eb895(c); return true;
    case 0x5eb8a6: fn_005eb8a6(c); return true;
    case 0x5eb8ae: fn_005eb8ae(c); return true;
    case 0x5eb8b7: fn_005eb8b7(c); return true;
    case 0x5eb8c7: fn_005eb8c7(c); return true;
    case 0x5eb8ce: fn_005eb8ce(c); return true;
    case 0x5eb8dd: fn_005eb8dd(c); return true;
    case 0x5eb8e6: fn_005eb8e6(c); return true;
    case 0x5eb8f1: fn_005eb8f1(c); return true;
    case 0x5eb905: fn_005eb905(c); return true;
    case 0x5eb908: fn_005eb908(c); return true;
    case 0x5eb90f: fn_005eb90f(c); return true;
    case 0x5eb915: fn_005eb915(c); return true;
    case 0x5eb91a: fn_005eb91a(c); return true;
    case 0x5eb92c: fn_005eb92c(c); return true;
    case 0x5eb940: fn_005eb940(c); return true;
    case 0x5eb997: fn_005eb997(c); return true;
    case 0x5eb9a9: fn_005eb9a9(c); return true;
    case 0x5eb9b7: fn_005eb9b7(c); return true;
    case 0x5eb9c1: fn_005eb9c1(c); return true;
    case 0x5eb9cb: fn_005eb9cb(c); return true;
    case 0x5eb9d3: fn_005eb9d3(c); return true;
    case 0x5eb9da: fn_005eb9da(c); return true;
    case 0x5eb9f0: fn_005eb9f0(c); return true;
    case 0x5eb9f7: fn_005eb9f7(c); return true;
    default: return false;
    }
}
