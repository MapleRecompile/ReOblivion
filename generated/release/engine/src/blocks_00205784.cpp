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
__attribute__((noinline)) void fn_00605784(X86 *RECOMP_CTX c) {
    {   /* 00605784 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x605786u; recomp_jump(c, 0x6057b6u); return; }  /* 00605786 JNE 0x6057b6 */
    c->eip = 0x605786u; recomp_jump(c, 0x605788u); return;
}
__attribute__((noinline)) void fn_00605788(X86 *RECOMP_CTX c) {
    {   /* 00605788 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060578a MOV ECX,ESI */
    {   /* 0060578c CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x605791u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60578cu; recomp_jump(c, 0x605791u); return;
}
__attribute__((noinline)) void fn_00605791(X86 *RECOMP_CTX c) {
    {   /* 00605791 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00605792 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00605793 CALL 0x6021c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x605798u);
        recomp_call(c, 0x6021c0u);
    }
    c->eip = 0x605793u; recomp_jump(c, 0x605798u); return;
}
__attribute__((noinline)) void fn_00605798(X86 *RECOMP_CTX c) {
    {   /* 00605798 FCOMP float ptr [0xadd7cc] */
        fcom(c, ST(c, 0), (double)rdf32(0xadd7ccu));
        fdrop(c);
    }
    {   /* 0060579e ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006057a1 FNSTSW AX */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 006057a3 MOV AL,BL */
    {   /* 006057a5 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6057a8u; recomp_jump(c, 0x6057b8u); return; }  /* 006057a8 JP 0x6057b8 */
    c->eip = 0x6057a8u; recomp_jump(c, 0x6057aau); return;
}
__attribute__((noinline)) void fn_006057aa(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x17cu), (uint8_t)((uint8_t)c->r[3]));  /* 006057aa MOV byte ptr [ESI + 0x17c],BL */
    {   /* 006057b0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006057b1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006057b2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006057b3 RET 0x4 */
}
__attribute__((noinline)) void fn_006057b6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 006057b6 MOV AL,BL */
    c->eip = 0x6057b6u; recomp_jump(c, 0x6057b8u); return;
}
__attribute__((noinline)) void fn_006057b8(X86 *RECOMP_CTX c) {
    {   /* 006057b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6057b8u; recomp_jump(c, 0x6057b9u); return;
}
__attribute__((noinline)) void fn_006057b9(X86 *RECOMP_CTX c) {
    {   /* 006057b9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006057ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006057bb RET 0x4 */
}
__attribute__((noinline)) void fn_006057c0(X86 *RECOMP_CTX c) {
    {   /* 006057c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006057c1 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x17du))) & 0xffu);  /* 006057c3 MOV AL,byte ptr [ESI + 0x17d] */
    {   /* 006057c9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6057cbu; recomp_jump(c, 0x6057eeu); return; }  /* 006057cb JE 0x6057ee */
    c->eip = 0x6057cbu; recomp_jump(c, 0x6057cdu); return;
}
__attribute__((noinline)) void fn_006057cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 006057cd MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 006057d0 MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 006057d3 MOV EDX,dword ptr [ECX] */
    {   /* 006057d5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006057d7 CALL dword ptr [EDX + 0xc0] */
        uint32_t t_ = rd32((c->r[2] + 0xc0u));
        c->r[4] -= 4; wr32(c->r[4], 0x6057ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6057d7u; recomp_jump(c, 0x6057ddu); return;
}
__attribute__((noinline)) void fn_006057dd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 006057dd MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 006057e0 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006057e2 CALL 0x5d2570 */
        c->r[4] -= 4; wr32(c->r[4], 0x6057e7u);
        recomp_call(c, 0x5d2570u);
    }
    c->eip = 0x6057e2u; recomp_jump(c, 0x6057e7u); return;
}
__attribute__((noinline)) void fn_006057e7(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x17du), (uint8_t)(0x0u));  /* 006057e7 MOV byte ptr [ESI + 0x17d],0x0 */
    c->eip = 0x6057e7u; recomp_jump(c, 0x6057eeu); return;
}
__attribute__((noinline)) void fn_006057ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1a8u));  /* 006057ee MOV EAX,dword ptr [ESI + 0x1a8] */
    {   /* 006057f4 CMP EAX,dword ptr [0xadd348] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadd348u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x6057fau; recomp_jump(c, 0x605828u); return; }  /* 006057fa JGE 0x605828 */
    c->eip = 0x6057fau; recomp_jump(c, 0x6057fcu); return;
}
__attribute__((noinline)) void fn_006057fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 006057fc MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 006057ff MOV ECX,dword ptr [ECX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 00605802 MOV EDX,dword ptr [ECX] */
    {   /* 00605804 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00605805 CALL dword ptr [EDX + 0x4c8] */
        uint32_t t_ = rd32((c->r[2] + 0x4c8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60580bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x605805u; recomp_jump(c, 0x60580bu); return;
}
__attribute__((noinline)) void fn_0060580b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060580b MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0060580d MOV EDI,EAX */
    {   /* 0060580f CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x605814u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60580fu; recomp_jump(c, 0x605814u); return;
}
__attribute__((noinline)) void fn_00605814(X86 *RECOMP_CTX c) {
    {   /* 00605814 CMP EDI,EAX */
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
    {   /* 00605816 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x605817u; recomp_jump(c, 0x605828u); return; }  /* 00605817 JNE 0x605828 */
    c->eip = 0x605817u; recomp_jump(c, 0x605819u); return;
}
__attribute__((noinline)) void fn_00605819(X86 *RECOMP_CTX c) {
L_00605819: ;
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 00605819 MOV EAX,dword ptr [ESI + 0x3c] */
L_0060581c: ;
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060581c MOV ECX,dword ptr [EAX + 0x58] */
L_0060581f: ;
    c->r[2] = rd32(c->r[1]);  /* 0060581f MOV EDX,dword ptr [ECX] */
L_00605821: ;
    {   /* 00605821 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
L_00605822: ;
    {   /* 00605822 JMP dword ptr [EDX + 0x4a0] */
        uint32_t t_ = rd32((c->r[2] + 0x4a0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_00605828(X86 *RECOMP_CTX c) {
    {   /* 00605828 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00605829 RET */
}
__attribute__((noinline)) void fn_00605830(X86 *RECOMP_CTX c) {
    {   /* 00605830 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00605831 MOV ESI,ECX */
    {   /* 00605833 CMP dword ptr [ESI + 0x70],0xa */
        uint32_t ad_ = (c->r[6] + 0x70u);
        uint32_t a_ = rd32(ad_), b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x605837u; recomp_jump(c, 0x605929u); return; }  /* 00605837 JNE 0x605929 */
    c->eip = 0x605837u; recomp_jump(c, 0x60583du); return;
}
__attribute__((noinline)) void fn_0060583d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060583d MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 00605840 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x605845u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x605840u; recomp_jump(c, 0x605845u); return;
}
__attribute__((noinline)) void fn_00605845(X86 *RECOMP_CTX c) {
    {   /* 00605845 CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x605848u; recomp_jump(c, 0x605929u); return; }  /* 00605848 JE 0x605929 */
    c->eip = 0x605848u; recomp_jump(c, 0x60584eu); return;
}
__attribute__((noinline)) void fn_0060584e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060584e MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 00605851 CALL 0x5d47c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x605856u);
        recomp_call(c, 0x5d47c0u);
    }
    c->eip = 0x605851u; recomp_jump(c, 0x605856u); return;
}
__attribute__((noinline)) void fn_00605856(X86 *RECOMP_CTX c) {
    {   /* 00605856 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x605858u; recomp_jump(c, 0x6059a3u); return; }  /* 00605858 JNE 0x6059a3 */
    c->eip = 0x605858u; recomp_jump(c, 0x60585eu); return;
}
__attribute__((noinline)) void fn_0060585e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xacu));  /* 0060585e MOV EAX,dword ptr [ESI + 0xac] */
    {   /* 00605864 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00605866 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x605867u; recomp_jump(c, 0x60592bu); return; }  /* 00605867 JE 0x60592b */
    c->eip = 0x605867u; recomp_jump(c, 0x60586du); return;
}
__attribute__((noinline)) void fn_0060586d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060586d MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 00605870 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00605872 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00605874 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00605876 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00605878 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00605879 CALL 0x5e64c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60587eu);
        recomp_call(c, 0x5e64c0u);
    }
    c->eip = 0x605879u; recomp_jump(c, 0x60587eu); return;
}
__attribute__((noinline)) void fn_0060587e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xacu));  /* 0060587e MOV EAX,dword ptr [ESI + 0xac] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x90u))) & 0xffu);  /* 00605884 MOV AL,byte ptr [EAX + 0x90] */
    {   /* 0060588a CMP AL,0x5 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60588cu; recomp_jump(c, 0x6058cfu); return; }  /* 0060588c JE 0x6058cf */
    c->eip = 0x60588cu; recomp_jump(c, 0x60588eu); return;
}
__attribute__((noinline)) void fn_0060588e(X86 *RECOMP_CTX c) {
    {   /* 0060588e CMP AL,0x4 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x605890u; recomp_jump(c, 0x6058cfu); return; }  /* 00605890 JE 0x6058cf */
    c->eip = 0x605890u; recomp_jump(c, 0x605892u); return;
}
__attribute__((noinline)) void fn_00605892(X86 *RECOMP_CTX c) {
    {   /* 00605892 CMP dword ptr [ESI + 0x70],0x1 */
        uint32_t ad_ = (c->r[6] + 0x70u);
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
    if (c->eflags_zf) { c->eip = 0x605896u; recomp_jump(c, 0x6058c6u); return; }  /* 00605896 JE 0x6058c6 */
    c->eip = 0x605896u; recomp_jump(c, 0x605898u); return;
}
__attribute__((noinline)) void fn_00605898(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae4148u)) & 0xffu);  /* 00605898 MOV AL,byte ptr [0xae4148] */
    {   /* 0060589d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60589fu; recomp_jump(c, 0x6058bcu); return; }  /* 0060589f JE 0x6058bc */
    c->eip = 0x60589fu; recomp_jump(c, 0x6058a1u); return;
}
__attribute__((noinline)) void fn_006058a1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 006058a1 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 006058a4 PUSH 0xa2cabc */
        uint32_t v_ = 0xa2cabcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006058a9 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x6058aeu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x6058a9u; recomp_jump(c, 0x6058aeu); return;
}
__attribute__((noinline)) void fn_006058ae(X86 *RECOMP_CTX c) {
    {   /* 006058ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006058af PUSH 0xa2c9f8 */
        uint32_t v_ = 0xa2c9f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006058b4 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x6058b9u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x6058b4u; recomp_jump(c, 0x6058b9u); return;
}
__attribute__((noinline)) void fn_006058b9(X86 *RECOMP_CTX c) {
    {   /* 006058b9 ADD ESP,0xc */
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
    c->eip = 0x6058b9u; recomp_jump(c, 0x6058bcu); return;
}
__attribute__((noinline)) void fn_006058bc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x188u), (uint32_t)(0xbf800000u));  /* 006058bc MOV dword ptr [ESI + 0x188],0xbf800000 */
    c->eip = 0x6058bcu; recomp_jump(c, 0x6058c6u); return;
}
__attribute__((noinline)) void fn_006058c6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x70u), (uint32_t)(0x1u));  /* 006058c6 MOV dword ptr [ESI + 0x70],0x1 */
    c->eip = 0x6058cdu; recomp_jump(c, 0x60590cu); return;  /* 006058cd JMP 0x60590c */
}
bool unit_00605784(X86* c, uint32_t va) {
    switch (va) {
    case 0x605784: fn_00605784(c); return true;
    case 0x605788: fn_00605788(c); return true;
    case 0x605791: fn_00605791(c); return true;
    case 0x605798: fn_00605798(c); return true;
    case 0x6057aa: fn_006057aa(c); return true;
    case 0x6057b6: fn_006057b6(c); return true;
    case 0x6057b8: fn_006057b8(c); return true;
    case 0x6057b9: fn_006057b9(c); return true;
    case 0x6057c0: fn_006057c0(c); return true;
    case 0x6057cd: fn_006057cd(c); return true;
    case 0x6057dd: fn_006057dd(c); return true;
    case 0x6057e7: fn_006057e7(c); return true;
    case 0x6057ee: fn_006057ee(c); return true;
    case 0x6057fc: fn_006057fc(c); return true;
    case 0x60580b: fn_0060580b(c); return true;
    case 0x605814: fn_00605814(c); return true;
    case 0x605819: fn_00605819(c); return true;
    case 0x605828: fn_00605828(c); return true;
    case 0x605830: fn_00605830(c); return true;
    case 0x60583d: fn_0060583d(c); return true;
    case 0x605845: fn_00605845(c); return true;
    case 0x60584e: fn_0060584e(c); return true;
    case 0x605856: fn_00605856(c); return true;
    case 0x60585e: fn_0060585e(c); return true;
    case 0x60586d: fn_0060586d(c); return true;
    case 0x60587e: fn_0060587e(c); return true;
    case 0x60588e: fn_0060588e(c); return true;
    case 0x605892: fn_00605892(c); return true;
    case 0x605898: fn_00605898(c); return true;
    case 0x6058a1: fn_006058a1(c); return true;
    case 0x6058ae: fn_006058ae(c); return true;
    case 0x6058b9: fn_006058b9(c); return true;
    case 0x6058bc: fn_006058bc(c); return true;
    case 0x6058c6: fn_006058c6(c); return true;
    default: return false;
    }
}
