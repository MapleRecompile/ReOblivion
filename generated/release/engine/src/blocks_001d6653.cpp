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
__attribute__((noinline)) void fn_005d6653(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6653 MOV EBX,EDI */
    c->eip = 0x5d6653u; recomp_jump(c, 0x5d6655u); return;
}
__attribute__((noinline)) void fn_005d6655(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 005d6655 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[1] = (c->r[3] + 0x24u);  /* 005d6658 LEA ECX,dword ptr [EBX + 0x24] */
    {   /* 005d665b CALL dword ptr [EAX + 0x30] */
        uint32_t t_ = rd32((c->r[0] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d665eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d665bu; recomp_jump(c, 0x5d665eu); return;
}
__attribute__((noinline)) void fn_005d665e(X86 *RECOMP_CTX c) {
    {   /* 005d665e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6660u; recomp_jump(c, 0x5d6697u); return; }  /* 005d6660 JE 0x5d6697 */
    c->eip = 0x5d6660u; recomp_jump(c, 0x5d6662u); return;
}
__attribute__((noinline)) void fn_005d6662(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6662 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6664 MOV ECX,ESI */
    {   /* 005d6666 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6668 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d666eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6668u; recomp_jump(c, 0x5d666eu); return;
}
__attribute__((noinline)) void fn_005d666e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d666e MOV EDI,EAX */
    {   /* 005d6670 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6672u; recomp_jump(c, 0x5d6684u); return; }  /* 005d6672 JE 0x5d6684 */
    c->eip = 0x5d6672u; recomp_jump(c, 0x5d6674u); return;
}
__attribute__((noinline)) void fn_005d6674(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005d6674 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6676 MOV ECX,ESI */
    {   /* 005d6678 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d667eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6678u; recomp_jump(c, 0x5d667eu); return;
}
__attribute__((noinline)) void fn_005d667e(X86 *RECOMP_CTX c) {
    {   /* 005d667e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6680u; recomp_jump(c, 0x5d6684u); return; }  /* 005d6680 JE 0x5d6684 */
    c->eip = 0x5d6680u; recomp_jump(c, 0x5d6682u); return;
}
__attribute__((noinline)) void fn_005d6682(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6682 MOV EBX,EDI */
    c->eip = 0x5d6682u; recomp_jump(c, 0x5d6684u); return;
}
__attribute__((noinline)) void fn_005d6684(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 005d6684 MOV EDX,dword ptr [EBX + 0x24] */
    c->r[1] = (c->r[3] + 0x24u);  /* 005d6687 LEA ECX,dword ptr [EBX + 0x24] */
    {   /* 005d668a CALL dword ptr [EDX + 0x28] */
        uint32_t t_ = rd32((c->r[2] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d668du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d668au; recomp_jump(c, 0x5d668du); return;
}
__attribute__((noinline)) void fn_005d668d(X86 *RECOMP_CTX c) {
    {   /* 005d668d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d668fu; recomp_jump(c, 0x5d6697u); return; }  /* 005d668f JE 0x5d6697 */
    c->eip = 0x5d668fu; recomp_jump(c, 0x5d6691u); return;
}
__attribute__((noinline)) void fn_005d6691(X86 *RECOMP_CTX c) {
    {   /* 005d6691 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6692 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d6693 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6695 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6696 RET */
}
__attribute__((noinline)) void fn_005d6697(X86 *RECOMP_CTX c) {
    {   /* 005d6697 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6698 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = 0x1u;  /* 005d6699 MOV EAX,0x1 */
    {   /* 005d669e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d669f RET */
}
__attribute__((noinline)) void fn_005d66a0(X86 *RECOMP_CTX c) {
    {   /* 005d66a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d66a1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d66a2 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d66a4 MOV EAX,dword ptr [ESI] */
    {   /* 005d66a6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d66a7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d66a9 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d66afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d66a9u; recomp_jump(c, 0x5d66afu); return;
}
__attribute__((noinline)) void fn_005d66af(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d66af MOV EDI,EAX */
    {   /* 005d66b1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d66b3u; recomp_jump(c, 0x5d66c5u); return; }  /* 005d66b3 JE 0x5d66c5 */
    c->eip = 0x5d66b3u; recomp_jump(c, 0x5d66b5u); return;
}
__attribute__((noinline)) void fn_005d66b5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d66b5 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d66b7 MOV ECX,ESI */
    {   /* 005d66b9 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d66bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d66b9u; recomp_jump(c, 0x5d66bfu); return;
}
__attribute__((noinline)) void fn_005d66bf(X86 *RECOMP_CTX c) {
    {   /* 005d66bf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d66c1u; recomp_jump(c, 0x5d66c5u); return; }  /* 005d66c1 JE 0x5d66c5 */
    c->eip = 0x5d66c1u; recomp_jump(c, 0x5d66c3u); return;
}
__attribute__((noinline)) void fn_005d66c3(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d66c3 MOV EBX,EDI */
    c->eip = 0x5d66c3u; recomp_jump(c, 0x5d66c5u); return;
}
__attribute__((noinline)) void fn_005d66c5(X86 *RECOMP_CTX c) {
L_005d66c5: ;
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 005d66c5 MOV EAX,dword ptr [EBX + 0x24] */
L_005d66c8: ;
    {   /* 005d66c8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
L_005d66c9: ;
    c->r[1] = (c->r[3] + 0x24u);  /* 005d66c9 LEA ECX,dword ptr [EBX + 0x24] */
L_005d66cc: ;
    {   /* 005d66cc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
L_005d66cd: ;
    {   /* 005d66cd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
L_005d66ce: ;
    {   /* 005d66ce JMP dword ptr [EAX + 0x38] */
        uint32_t t_ = rd32((c->r[0] + 0x38u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005d66e0(X86 *RECOMP_CTX c) {
    {   /* 005d66e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d66e1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d66e2 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d66e4 MOV EAX,dword ptr [ESI] */
    {   /* 005d66e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d66e7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d66e9 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d66efu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d66e9u; recomp_jump(c, 0x5d66efu); return;
}
__attribute__((noinline)) void fn_005d66ef(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d66ef MOV EDI,EAX */
    {   /* 005d66f1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d66f3u; recomp_jump(c, 0x5d6705u); return; }  /* 005d66f3 JE 0x5d6705 */
    c->eip = 0x5d66f3u; recomp_jump(c, 0x5d66f5u); return;
}
__attribute__((noinline)) void fn_005d66f5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d66f5 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d66f7 MOV ECX,ESI */
    {   /* 005d66f9 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d66ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d66f9u; recomp_jump(c, 0x5d66ffu); return;
}
__attribute__((noinline)) void fn_005d66ff(X86 *RECOMP_CTX c) {
    {   /* 005d66ff TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6701u; recomp_jump(c, 0x5d6705u); return; }  /* 005d6701 JE 0x5d6705 */
    c->eip = 0x5d6701u; recomp_jump(c, 0x5d6703u); return;
}
__attribute__((noinline)) void fn_005d6703(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6703 MOV EBX,EDI */
    c->eip = 0x5d6703u; recomp_jump(c, 0x5d6705u); return;
}
__attribute__((noinline)) void fn_005d6705(X86 *RECOMP_CTX c) {
L_005d6705: ;
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 005d6705 MOV EAX,dword ptr [EBX + 0x24] */
L_005d6708: ;
    {   /* 005d6708 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
L_005d6709: ;
    c->r[1] = (c->r[3] + 0x24u);  /* 005d6709 LEA ECX,dword ptr [EBX + 0x24] */
L_005d670c: ;
    {   /* 005d670c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
L_005d670d: ;
    {   /* 005d670d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
L_005d670e: ;
    {   /* 005d670e JMP dword ptr [EAX + 0x40] */
        uint32_t t_ = rd32((c->r[0] + 0x40u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005d6720(X86 *RECOMP_CTX c) {
    {   /* 005d6720 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6721 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6722 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d6724 MOV EAX,dword ptr [ESI] */
    {   /* 005d6726 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6727 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6729 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d672fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6729u; recomp_jump(c, 0x5d672fu); return;
}
__attribute__((noinline)) void fn_005d672f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d672f MOV EDI,EAX */
    {   /* 005d6731 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6733u; recomp_jump(c, 0x5d6745u); return; }  /* 005d6733 JE 0x5d6745 */
    c->eip = 0x5d6733u; recomp_jump(c, 0x5d6735u); return;
}
__attribute__((noinline)) void fn_005d6735(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6735 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6737 MOV ECX,ESI */
    {   /* 005d6739 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d673fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6739u; recomp_jump(c, 0x5d673fu); return;
}
__attribute__((noinline)) void fn_005d673f(X86 *RECOMP_CTX c) {
    {   /* 005d673f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6741u; recomp_jump(c, 0x5d6745u); return; }  /* 005d6741 JE 0x5d6745 */
    c->eip = 0x5d6741u; recomp_jump(c, 0x5d6743u); return;
}
__attribute__((noinline)) void fn_005d6743(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6743 MOV EBX,EDI */
    c->eip = 0x5d6743u; recomp_jump(c, 0x5d6745u); return;
}
__attribute__((noinline)) void fn_005d6745(X86 *RECOMP_CTX c) {
    {   /* 005d6745 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6746 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = c->r[3];  /* 005d6747 MOV ECX,EBX */
    {   /* 005d6749 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5d674au; recomp_jump(c, 0x50f410u); return;  /* 005d674a JMP 0x50f410 */
}
__attribute__((noinline)) void fn_005d6750(X86 *RECOMP_CTX c) {
    {   /* 005d6750 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6751 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6752 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d6754 MOV EAX,dword ptr [ESI] */
    {   /* 005d6756 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6757 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6759 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d675fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6759u; recomp_jump(c, 0x5d675fu); return;
}
__attribute__((noinline)) void fn_005d675f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d675f MOV EDI,EAX */
    {   /* 005d6761 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6763u; recomp_jump(c, 0x5d6775u); return; }  /* 005d6763 JE 0x5d6775 */
    c->eip = 0x5d6763u; recomp_jump(c, 0x5d6765u); return;
}
__attribute__((noinline)) void fn_005d6765(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6765 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6767 MOV ECX,ESI */
    {   /* 005d6769 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d676fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6769u; recomp_jump(c, 0x5d676fu); return;
}
__attribute__((noinline)) void fn_005d676f(X86 *RECOMP_CTX c) {
    {   /* 005d676f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6771u; recomp_jump(c, 0x5d6775u); return; }  /* 005d6771 JE 0x5d6775 */
    c->eip = 0x5d6771u; recomp_jump(c, 0x5d6773u); return;
}
__attribute__((noinline)) void fn_005d6773(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6773 MOV EBX,EDI */
    c->eip = 0x5d6773u; recomp_jump(c, 0x5d6775u); return;
}
__attribute__((noinline)) void fn_005d6775(X86 *RECOMP_CTX c) {
    {   /* 005d6775 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6776 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = c->r[3];  /* 005d6777 MOV ECX,EBX */
    {   /* 005d6779 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5d677au; recomp_jump(c, 0x50f480u); return;  /* 005d677a JMP 0x50f480 */
}
__attribute__((noinline)) void fn_005d6780(X86 *RECOMP_CTX c) {
    {   /* 005d6780 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6781 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6782 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d6784 MOV EAX,dword ptr [ESI] */
    {   /* 005d6786 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6787 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6789 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d678fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6789u; recomp_jump(c, 0x5d678fu); return;
}
__attribute__((noinline)) void fn_005d678f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d678f MOV EDI,EAX */
    {   /* 005d6791 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6793u; recomp_jump(c, 0x5d67a5u); return; }  /* 005d6793 JE 0x5d67a5 */
    c->eip = 0x5d6793u; recomp_jump(c, 0x5d6795u); return;
}
__attribute__((noinline)) void fn_005d6795(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6795 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6797 MOV ECX,ESI */
    {   /* 005d6799 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d679fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6799u; recomp_jump(c, 0x5d679fu); return;
}
__attribute__((noinline)) void fn_005d679f(X86 *RECOMP_CTX c) {
    {   /* 005d679f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d67a1u; recomp_jump(c, 0x5d67a5u); return; }  /* 005d67a1 JE 0x5d67a5 */
    c->eip = 0x5d67a1u; recomp_jump(c, 0x5d67a3u); return;
}
__attribute__((noinline)) void fn_005d67a3(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d67a3 MOV EBX,EDI */
    c->eip = 0x5d67a3u; recomp_jump(c, 0x5d67a5u); return;
}
__attribute__((noinline)) void fn_005d67a5(X86 *RECOMP_CTX c) {
    {   /* 005d67a5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d67a6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = c->r[3];  /* 005d67a7 MOV ECX,EBX */
    {   /* 005d67a9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5d67aau; recomp_jump(c, 0x50f430u); return;  /* 005d67aa JMP 0x50f430 */
}
__attribute__((noinline)) void fn_005d67b0(X86 *RECOMP_CTX c) {
    {   /* 005d67b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d67b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d67b2 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d67b4 MOV EAX,dword ptr [ESI] */
    {   /* 005d67b6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d67b7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d67b9 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d67bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d67b9u; recomp_jump(c, 0x5d67bfu); return;
}
__attribute__((noinline)) void fn_005d67bf(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d67bf MOV EDI,EAX */
    {   /* 005d67c1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d67c3u; recomp_jump(c, 0x5d67d5u); return; }  /* 005d67c3 JE 0x5d67d5 */
    c->eip = 0x5d67c3u; recomp_jump(c, 0x5d67c5u); return;
}
__attribute__((noinline)) void fn_005d67c5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d67c5 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d67c7 MOV ECX,ESI */
    {   /* 005d67c9 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d67cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d67c9u; recomp_jump(c, 0x5d67cfu); return;
}
__attribute__((noinline)) void fn_005d67cf(X86 *RECOMP_CTX c) {
    {   /* 005d67cf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d67d1u; recomp_jump(c, 0x5d67d5u); return; }  /* 005d67d1 JE 0x5d67d5 */
    c->eip = 0x5d67d1u; recomp_jump(c, 0x5d67d3u); return;
}
__attribute__((noinline)) void fn_005d67d3(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d67d3 MOV EBX,EDI */
    c->eip = 0x5d67d3u; recomp_jump(c, 0x5d67d5u); return;
}
__attribute__((noinline)) void fn_005d67d5(X86 *RECOMP_CTX c) {
    {   /* 005d67d5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d67d6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = c->r[3];  /* 005d67d7 MOV ECX,EBX */
    {   /* 005d67d9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5d67dau; recomp_jump(c, 0x50f4a0u); return;  /* 005d67da JMP 0x50f4a0 */
}
__attribute__((noinline)) void fn_005d67e0(X86 *RECOMP_CTX c) {
    {   /* 005d67e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d67e1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d67e2 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d67e4 MOV EAX,dword ptr [ESI] */
    {   /* 005d67e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d67e7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d67e9 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d67efu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d67e9u; recomp_jump(c, 0x5d67efu); return;
}
__attribute__((noinline)) void fn_005d67ef(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d67ef MOV EDI,EAX */
    {   /* 005d67f1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d67f3u; recomp_jump(c, 0x5d6805u); return; }  /* 005d67f3 JE 0x5d6805 */
    c->eip = 0x5d67f3u; recomp_jump(c, 0x5d67f5u); return;
}
__attribute__((noinline)) void fn_005d67f5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d67f5 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d67f7 MOV ECX,ESI */
    {   /* 005d67f9 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d67ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d67f9u; recomp_jump(c, 0x5d67ffu); return;
}
__attribute__((noinline)) void fn_005d67ff(X86 *RECOMP_CTX c) {
    {   /* 005d67ff TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6801u; recomp_jump(c, 0x5d6805u); return; }  /* 005d6801 JE 0x5d6805 */
    c->eip = 0x5d6801u; recomp_jump(c, 0x5d6803u); return;
}
__attribute__((noinline)) void fn_005d6803(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6803 MOV EBX,EDI */
    c->eip = 0x5d6803u; recomp_jump(c, 0x5d6805u); return;
}
__attribute__((noinline)) void fn_005d6805(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x28u));  /* 005d6805 MOV EAX,dword ptr [EBX + 0x28] */
    {   /* 005d6808 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 005d6809 SHR EAX,0x1 */
    {   /* 005d680b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d680c AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d680e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d680f RET */
}
__attribute__((noinline)) void fn_005d6810(X86 *RECOMP_CTX c) {
    {   /* 005d6810 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6811 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6812 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d6814 MOV EAX,dword ptr [ESI] */
    {   /* 005d6816 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6817 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6819 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d681fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6819u; recomp_jump(c, 0x5d681fu); return;
}
__attribute__((noinline)) void fn_005d681f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d681f MOV EDI,EAX */
    {   /* 005d6821 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6823u; recomp_jump(c, 0x5d6835u); return; }  /* 005d6823 JE 0x5d6835 */
    c->eip = 0x5d6823u; recomp_jump(c, 0x5d6825u); return;
}
__attribute__((noinline)) void fn_005d6825(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6825 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6827 MOV ECX,ESI */
    {   /* 005d6829 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d682fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6829u; recomp_jump(c, 0x5d682fu); return;
}
__attribute__((noinline)) void fn_005d682f(X86 *RECOMP_CTX c) {
    {   /* 005d682f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6831u; recomp_jump(c, 0x5d6835u); return; }  /* 005d6831 JE 0x5d6835 */
    c->eip = 0x5d6831u; recomp_jump(c, 0x5d6833u); return;
}
__attribute__((noinline)) void fn_005d6833(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6833 MOV EBX,EDI */
    c->eip = 0x5d6833u; recomp_jump(c, 0x5d6835u); return;
}
__attribute__((noinline)) void fn_005d6835(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x28u));  /* 005d6835 MOV EAX,dword ptr [EBX + 0x28] */
    {   /* 005d6838 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = shr32_f(c, c->r[0], 0x3u);  /* 005d6839 SHR EAX,0x3 */
    {   /* 005d683c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d683d AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d683f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6840 RET */
}
__attribute__((noinline)) void fn_005d6850(X86 *RECOMP_CTX c) {
    {   /* 005d6850 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6851 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6852 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d6854 MOV EAX,dword ptr [ESI] */
    {   /* 005d6856 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6857 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6859 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d685fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6859u; recomp_jump(c, 0x5d685fu); return;
}
__attribute__((noinline)) void fn_005d685f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d685f MOV EDI,EAX */
    {   /* 005d6861 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6863u; recomp_jump(c, 0x5d6875u); return; }  /* 005d6863 JE 0x5d6875 */
    c->eip = 0x5d6863u; recomp_jump(c, 0x5d6865u); return;
}
__attribute__((noinline)) void fn_005d6865(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6865 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6867 MOV ECX,ESI */
    {   /* 005d6869 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d686fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6869u; recomp_jump(c, 0x5d686fu); return;
}
__attribute__((noinline)) void fn_005d686f(X86 *RECOMP_CTX c) {
    {   /* 005d686f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6871u; recomp_jump(c, 0x5d6875u); return; }  /* 005d6871 JE 0x5d6875 */
    c->eip = 0x5d6871u; recomp_jump(c, 0x5d6873u); return;
}
__attribute__((noinline)) void fn_005d6873(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6873 MOV EBX,EDI */
    c->eip = 0x5d6873u; recomp_jump(c, 0x5d6875u); return;
}
__attribute__((noinline)) void fn_005d6875(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x28u));  /* 005d6875 MOV EAX,dword ptr [EBX + 0x28] */
    c->r[0] = shr32_f(c, c->r[0], 0x9u);  /* 005d6878 SHR EAX,0x9 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((~(uint8_t)c->r[0]) & 0xffu);  /* 005d687b NOT AL */
    {   /* 005d687d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d687e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d687f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d6880 AND EAX,0x1 */
        uint32_t r_ = (c->r[0] & 0x1u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6883 RET */
}
__attribute__((noinline)) void fn_005d6890(X86 *RECOMP_CTX c) {
    {   /* 005d6890 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6891 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6892 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d6894 MOV EAX,dword ptr [ESI] */
    {   /* 005d6896 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6897 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6899 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d689fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6899u; recomp_jump(c, 0x5d689fu); return;
}
__attribute__((noinline)) void fn_005d689f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d689f MOV EDI,EAX */
    {   /* 005d68a1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d68a3u; recomp_jump(c, 0x5d68b5u); return; }  /* 005d68a3 JE 0x5d68b5 */
    c->eip = 0x5d68a3u; recomp_jump(c, 0x5d68a5u); return;
}
__attribute__((noinline)) void fn_005d68a5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d68a5 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d68a7 MOV ECX,ESI */
    {   /* 005d68a9 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d68afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d68a9u; recomp_jump(c, 0x5d68afu); return;
}
__attribute__((noinline)) void fn_005d68af(X86 *RECOMP_CTX c) {
    {   /* 005d68af TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d68b1u; recomp_jump(c, 0x5d68b5u); return; }  /* 005d68b1 JE 0x5d68b5 */
    c->eip = 0x5d68b1u; recomp_jump(c, 0x5d68b3u); return;
}
__attribute__((noinline)) void fn_005d68b3(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d68b3 MOV EBX,EDI */
    c->eip = 0x5d68b3u; recomp_jump(c, 0x5d68b5u); return;
}
__attribute__((noinline)) void fn_005d68b5(X86 *RECOMP_CTX c) {
    {   /* 005d68b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d68b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = c->r[3];  /* 005d68b7 MOV ECX,EBX */
    {   /* 005d68b9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5d68bau; recomp_jump(c, 0x50f4c0u); return;  /* 005d68ba JMP 0x50f4c0 */
}
__attribute__((noinline)) void fn_005d68c0(X86 *RECOMP_CTX c) {
    {   /* 005d68c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d68c1 MOV ESI,ECX */
    {   /* 005d68c3 CALL 0x4ce540 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d68c8u);
        recomp_call(c, 0x4ce540u);
    }
    c->eip = 0x5d68c3u; recomp_jump(c, 0x5d68c8u); return;
}
__attribute__((noinline)) void fn_005d68c8(X86 *RECOMP_CTX c) {
    {   /* 005d68c8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d68cau; recomp_jump(c, 0x5d68d0u); return; }  /* 005d68ca JNE 0x5d68d0 */
    c->eip = 0x5d68cau; recomp_jump(c, 0x5d68ccu); return;
}
__attribute__((noinline)) void fn_005d68cc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005d68cc MOV AL,0x1 */
    {   /* 005d68ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d68cf RET */
}
__attribute__((noinline)) void fn_005d68d0(X86 *RECOMP_CTX c) {
    {   /* 005d68d0 PUSH 0x5a */
        uint32_t v_ = 0x5au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 005d68d2 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 005d68d5 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d68dau);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x5d68d5u; recomp_jump(c, 0x5d68dau); return;
}
__attribute__((noinline)) void fn_005d68da(X86 *RECOMP_CTX c) {
    {   /* 005d68da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d68dcu; recomp_jump(c, 0x5d68e3u); return; }  /* 005d68dc JE 0x5d68e3 */
    c->eip = 0x5d68dcu; recomp_jump(c, 0x5d68deu); return;
}
__attribute__((noinline)) void fn_005d68de(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0xcu))) & 0xffu);  /* 005d68de MOV AL,byte ptr [EAX + 0xc] */
    {   /* 005d68e1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d68e2 RET */
}
__attribute__((noinline)) void fn_005d68e3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005d68e3 MOV EAX,dword ptr [ESI] */
    {   /* 005d68e5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d68e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d68e7 MOV ECX,ESI */
    {   /* 005d68e9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d68eb CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d68f1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d68ebu; recomp_jump(c, 0x5d68f1u); return;
}
__attribute__((noinline)) void fn_005d68f1(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d68f1 MOV EDI,EAX */
    {   /* 005d68f3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d68f5u; recomp_jump(c, 0x5d6907u); return; }  /* 005d68f5 JE 0x5d6907 */
    c->eip = 0x5d68f5u; recomp_jump(c, 0x5d68f7u); return;
}
__attribute__((noinline)) void fn_005d68f7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d68f7 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d68f9 MOV ECX,ESI */
    {   /* 005d68fb CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6901u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d68fbu; recomp_jump(c, 0x5d6901u); return;
}
__attribute__((noinline)) void fn_005d6901(X86 *RECOMP_CTX c) {
    {   /* 005d6901 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6903u; recomp_jump(c, 0x5d6907u); return; }  /* 005d6903 JE 0x5d6907 */
    c->eip = 0x5d6903u; recomp_jump(c, 0x5d6905u); return;
}
__attribute__((noinline)) void fn_005d6905(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6905 MOV EBX,EDI */
    c->eip = 0x5d6905u; recomp_jump(c, 0x5d6907u); return;
}
__attribute__((noinline)) void fn_005d6907(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x28u));  /* 005d6907 MOV EAX,dword ptr [EBX + 0x28] */
    {   /* 005d690a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = shr32_f(c, c->r[0], 0xdu);  /* 005d690b SHR EAX,0xd */
    {   /* 005d690e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d690f AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6911 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6912 RET */
}
__attribute__((noinline)) void fn_005d6920(X86 *RECOMP_CTX c) {
    {   /* 005d6920 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6921 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6922 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d6924 MOV EAX,dword ptr [ESI] */
    {   /* 005d6926 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6927 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6929 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d692fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6929u; recomp_jump(c, 0x5d692fu); return;
}
__attribute__((noinline)) void fn_005d692f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d692f MOV EDI,EAX */
    {   /* 005d6931 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6933u; recomp_jump(c, 0x5d6945u); return; }  /* 005d6933 JE 0x5d6945 */
    c->eip = 0x5d6933u; recomp_jump(c, 0x5d6935u); return;
}
__attribute__((noinline)) void fn_005d6935(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6935 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6937 MOV ECX,ESI */
    {   /* 005d6939 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d693fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6939u; recomp_jump(c, 0x5d693fu); return;
}
__attribute__((noinline)) void fn_005d693f(X86 *RECOMP_CTX c) {
    {   /* 005d693f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6941u; recomp_jump(c, 0x5d6945u); return; }  /* 005d6941 JE 0x5d6945 */
    c->eip = 0x5d6941u; recomp_jump(c, 0x5d6943u); return;
}
__attribute__((noinline)) void fn_005d6943(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6943 MOV EBX,EDI */
    c->eip = 0x5d6943u; recomp_jump(c, 0x5d6945u); return;
}
__attribute__((noinline)) void fn_005d6945(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005d6945 MOV ECX,EBX */
    {   /* 005d6947 CALL 0x50f460 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d694cu);
        recomp_call(c, 0x50f460u);
    }
    c->eip = 0x5d6947u; recomp_jump(c, 0x5d694cu); return;
}
__attribute__((noinline)) void fn_005d694c(X86 *RECOMP_CTX c) {
    {   /* 005d694c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d694eu; recomp_jump(c, 0x5d69b3u); return; }  /* 005d694e JNE 0x5d69b3 */
    c->eip = 0x5d694eu; recomp_jump(c, 0x5d6950u); return;
}
__attribute__((noinline)) void fn_005d6950(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005d6950 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6952 MOV ECX,ESI */
    {   /* 005d6954 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6956 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d695cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6956u; recomp_jump(c, 0x5d695cu); return;
}
__attribute__((noinline)) void fn_005d695c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d695c MOV EDI,EAX */
    {   /* 005d695e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6960u; recomp_jump(c, 0x5d6972u); return; }  /* 005d6960 JE 0x5d6972 */
    c->eip = 0x5d6960u; recomp_jump(c, 0x5d6962u); return;
}
__attribute__((noinline)) void fn_005d6962(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6962 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6964 MOV ECX,ESI */
    {   /* 005d6966 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d696cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6966u; recomp_jump(c, 0x5d696cu); return;
}
__attribute__((noinline)) void fn_005d696c(X86 *RECOMP_CTX c) {
    {   /* 005d696c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d696eu; recomp_jump(c, 0x5d6972u); return; }  /* 005d696e JE 0x5d6972 */
    c->eip = 0x5d696eu; recomp_jump(c, 0x5d6970u); return;
}
__attribute__((noinline)) void fn_005d6970(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6970 MOV EBX,EDI */
    c->eip = 0x5d6970u; recomp_jump(c, 0x5d6972u); return;
}
__attribute__((noinline)) void fn_005d6972(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005d6972 MOV ECX,EBX */
    {   /* 005d6974 CALL 0x50f410 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6979u);
        recomp_call(c, 0x50f410u);
    }
    c->eip = 0x5d6974u; recomp_jump(c, 0x5d6979u); return;
}
__attribute__((noinline)) void fn_005d6979(X86 *RECOMP_CTX c) {
    {   /* 005d6979 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d697bu; recomp_jump(c, 0x5d69b3u); return; }  /* 005d697b JE 0x5d69b3 */
    c->eip = 0x5d697bu; recomp_jump(c, 0x5d697du); return;
}
__attribute__((noinline)) void fn_005d697d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005d697d MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d697f MOV ECX,ESI */
    {   /* 005d6981 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6983 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6989u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6983u; recomp_jump(c, 0x5d6989u); return;
}
__attribute__((noinline)) void fn_005d6989(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d6989 MOV EDI,EAX */
    {   /* 005d698b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d698du; recomp_jump(c, 0x5d699fu); return; }  /* 005d698d JE 0x5d699f */
    c->eip = 0x5d698du; recomp_jump(c, 0x5d698fu); return;
}
__attribute__((noinline)) void fn_005d698f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d698f MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6991 MOV ECX,ESI */
    {   /* 005d6993 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6999u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6993u; recomp_jump(c, 0x5d6999u); return;
}
__attribute__((noinline)) void fn_005d6999(X86 *RECOMP_CTX c) {
    {   /* 005d6999 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d699bu; recomp_jump(c, 0x5d699fu); return; }  /* 005d699b JE 0x5d699f */
    c->eip = 0x5d699bu; recomp_jump(c, 0x5d699du); return;
}
__attribute__((noinline)) void fn_005d699d(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d699d MOV EBX,EDI */
    c->eip = 0x5d699du; recomp_jump(c, 0x5d699fu); return;
}
__attribute__((noinline)) void fn_005d699f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005d699f MOV ECX,EBX */
    {   /* 005d69a1 CALL 0x50f480 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d69a6u);
        recomp_call(c, 0x50f480u);
    }
    c->eip = 0x5d69a1u; recomp_jump(c, 0x5d69a6u); return;
}
__attribute__((noinline)) void fn_005d69a6(X86 *RECOMP_CTX c) {
    {   /* 005d69a6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d69a8u; recomp_jump(c, 0x5d69b3u); return; }  /* 005d69a8 JNE 0x5d69b3 */
    c->eip = 0x5d69a8u; recomp_jump(c, 0x5d69aau); return;
}
__attribute__((noinline)) void fn_005d69aa(X86 *RECOMP_CTX c) {
    {   /* 005d69aa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d69ab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = 0x1u;  /* 005d69ac MOV EAX,0x1 */
    {   /* 005d69b1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d69b2 RET */
}
__attribute__((noinline)) void fn_005d69b3(X86 *RECOMP_CTX c) {
    {   /* 005d69b3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d69b4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d69b5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d69b7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d69b8 RET */
}
__attribute__((noinline)) void fn_005d69c0(X86 *RECOMP_CTX c) {
    {   /* 005d69c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d69c1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d69c2 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d69c4 MOV EAX,dword ptr [ESI] */
    {   /* 005d69c6 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d69c8 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d69ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d69c8u; recomp_jump(c, 0x5d69ceu); return;
}
__attribute__((noinline)) void fn_005d69ce(X86 *RECOMP_CTX c) {
    {   /* 005d69ce CMP byte ptr [EAX + 0x4],0x23 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d69d2u; recomp_jump(c, 0x5d69e1u); return; }  /* 005d69d2 JE 0x5d69e1 */
    c->eip = 0x5d69d2u; recomp_jump(c, 0x5d69d4u); return;
}
__attribute__((noinline)) void fn_005d69d4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d69d4 MOV ECX,ESI */
    {   /* 005d69d6 CALL 0x5d6920 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d69dbu);
        recomp_call(c, 0x5d6920u);
    }
    c->eip = 0x5d69d6u; recomp_jump(c, 0x5d69dbu); return;
}
__attribute__((noinline)) void fn_005d69db(X86 *RECOMP_CTX c) {
    {   /* 005d69db TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d69ddu; recomp_jump(c, 0x5d69e1u); return; }  /* 005d69dd JE 0x5d69e1 */
    c->eip = 0x5d69ddu; recomp_jump(c, 0x5d69dfu); return;
}
__attribute__((noinline)) void fn_005d69df(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005d69df MOV BL,0x1 */
    c->eip = 0x5d69dfu; recomp_jump(c, 0x5d69e1u); return;
}
__attribute__((noinline)) void fn_005d69e1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d69e1 MOV EDX,dword ptr [ESI] */
    {   /* 005d69e3 PUSH 0x37 */
        uint32_t v_ = 0x37u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d69e5 MOV ECX,ESI */
    {   /* 005d69e7 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d69edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d69e7u; recomp_jump(c, 0x5d69edu); return;
}
__attribute__((noinline)) void fn_005d69ed(X86 *RECOMP_CTX c) {
    {   /* 005d69ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005d69ef MOV AL,0x1 */
    if (!c->eflags_zf) { c->eip = 0x5d69f1u; recomp_jump(c, 0x5d69f5u); return; }  /* 005d69f1 JNE 0x5d69f5 */
    c->eip = 0x5d69f1u; recomp_jump(c, 0x5d69f3u); return;
}
__attribute__((noinline)) void fn_005d69f3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 005d69f3 MOV AL,BL */
    c->eip = 0x5d69f3u; recomp_jump(c, 0x5d69f5u); return;
}
__attribute__((noinline)) void fn_005d69f5(X86 *RECOMP_CTX c) {
    {   /* 005d69f5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d69f6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d69f7 RET */
}
__attribute__((noinline)) void fn_005d6a00(X86 *RECOMP_CTX c) {
    {   /* 005d6a00 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6a01 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6a02 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d6a04 MOV EAX,dword ptr [ESI] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005d6a06 MOV BL,0x1 */
    {   /* 005d6a08 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6a0eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6a08u; recomp_jump(c, 0x5d6a0eu); return;
}
__attribute__((noinline)) void fn_005d6a0e(X86 *RECOMP_CTX c) {
    {   /* 005d6a0e CMP byte ptr [EAX + 0x4],0x23 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6a12u; recomp_jump(c, 0x5d6a24u); return; }  /* 005d6a12 JE 0x5d6a24 */
    c->eip = 0x5d6a12u; recomp_jump(c, 0x5d6a14u); return;
}
__attribute__((noinline)) void fn_005d6a14(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d6a14 MOV ECX,ESI */
    {   /* 005d6a16 CALL 0x5d6920 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6a1bu);
        recomp_call(c, 0x5d6920u);
    }
    c->eip = 0x5d6a16u; recomp_jump(c, 0x5d6a1bu); return;
}
__attribute__((noinline)) void fn_005d6a1b(X86 *RECOMP_CTX c) {
    {   /* 005d6a1b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6a1du; recomp_jump(c, 0x5d6a24u); return; }  /* 005d6a1d JE 0x5d6a24 */
    c->eip = 0x5d6a1du; recomp_jump(c, 0x5d6a1fu); return;
}
__attribute__((noinline)) void fn_005d6a1f(X86 *RECOMP_CTX c) {
    {   /* 005d6a1f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d6a20 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6a22 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6a23 RET */
}
__attribute__((noinline)) void fn_005d6a24(X86 *RECOMP_CTX c) {
    {   /* 005d6a24 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 005d6a25 MOV AL,BL */
    {   /* 005d6a27 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6a28 RET */
}
__attribute__((noinline)) void fn_005d6a30(X86 *RECOMP_CTX c) {
    {   /* 005d6a30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6a31 MOV ESI,ECX */
    {   /* 005d6a33 CALL 0x4ce540 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6a38u);
        recomp_call(c, 0x4ce540u);
    }
    c->eip = 0x5d6a33u; recomp_jump(c, 0x5d6a38u); return;
}
__attribute__((noinline)) void fn_005d6a38(X86 *RECOMP_CTX c) {
    {   /* 005d6a38 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6a3au; recomp_jump(c, 0x5d6a90u); return; }  /* 005d6a3a JE 0x5d6a90 */
    c->eip = 0x5d6a3au; recomp_jump(c, 0x5d6a3cu); return;
}
__attribute__((noinline)) void fn_005d6a3c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005d6a3c MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6a3e MOV ECX,ESI */
    {   /* 005d6a40 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6a46u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6a40u; recomp_jump(c, 0x5d6a46u); return;
}
__attribute__((noinline)) void fn_005d6a46(X86 *RECOMP_CTX c) {
    {   /* 005d6a46 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6a48u; recomp_jump(c, 0x5d6a90u); return; }  /* 005d6a48 JE 0x5d6a90 */
    c->eip = 0x5d6a48u; recomp_jump(c, 0x5d6a4au); return;
}
__attribute__((noinline)) void fn_005d6a4a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x104u));  /* 005d6a4a MOV EAX,dword ptr [EAX + 0x104] */
    {   /* 005d6a50 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6a52u; recomp_jump(c, 0x5d6a90u); return; }  /* 005d6a52 JE 0x5d6a90 */
    c->eip = 0x5d6a52u; recomp_jump(c, 0x5d6a54u); return;
}
__attribute__((noinline)) void fn_005d6a54(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x18u);  /* 005d6a54 LEA EDX,dword ptr [EAX + 0x18] */
    {   /* 005d6a57 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6a59u; recomp_jump(c, 0x5d6a90u); return; }  /* 005d6a59 JE 0x5d6a90 */
    c->eip = 0x5d6a59u; recomp_jump(c, 0x5d6a5bu); return;
}
__attribute__((noinline)) void fn_005d6a5b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] + 0x8u))) & 0xffffu);  /* 005d6a5b MOV AX,word ptr [EDX + 0x8] */
    {   /* 005d6a5f CMP AX,0xffff */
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
    if (!c->eflags_zf) { c->eip = 0x5d6a63u; recomp_jump(c, 0x5d6a7bu); return; }  /* 005d6a63 JNE 0x5d6a7b */
    c->eip = 0x5d6a63u; recomp_jump(c, 0x5d6a65u); return;
}
__attribute__((noinline)) void fn_005d6a65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 005d6a65 MOV EAX,dword ptr [EDX + 0x4] */
    c->r[6] = (c->r[0] + 0x1u);  /* 005d6a68 LEA ESI,dword ptr [EAX + 0x1] */
    c->eip = 0x5d6a6bu; recomp_jump(c, 0x5d6a70u); return;  /* 005d6a6b JMP 0x5d6a70 */
}
__attribute__((noinline)) void fn_005d6a70(X86 *RECOMP_CTX c) {
L_005d6a70: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 005d6a70 MOV CL,byte ptr [EAX] */
    {   /* 005d6a72 INC EAX */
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
    {   /* 005d6a73 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x005d6a70u); }  /* 005d6a75 JNE 0x5d6a70 */
    c->eip = 0x5d6a75u; recomp_jump(c, 0x5d6a77u); return;
}
__attribute__((noinline)) void fn_005d6a77(X86 *RECOMP_CTX c) {
    {   /* 005d6a77 SUB EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    c->eip = 0x5d6a79u; recomp_jump(c, 0x5d6a7eu); return;  /* 005d6a79 JMP 0x5d6a7e */
}
__attribute__((noinline)) void fn_005d6a7b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 005d6a7b MOVZX EAX,AX */
    c->eip = 0x5d6a7bu; recomp_jump(c, 0x5d6a7eu); return;
}
__attribute__((noinline)) void fn_005d6a7e(X86 *RECOMP_CTX c) {
    {   /* 005d6a7e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6a80u; recomp_jump(c, 0x5d6a90u); return; }  /* 005d6a80 JE 0x5d6a90 */
    c->eip = 0x5d6a80u; recomp_jump(c, 0x5d6a82u); return;
}
__attribute__((noinline)) void fn_005d6a82(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 005d6a82 MOV EAX,dword ptr [EDX + 0x4] */
    {   /* 005d6a85 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6a87u; recomp_jump(c, 0x5d6a92u); return; }  /* 005d6a87 JNE 0x5d6a92 */
    c->eip = 0x5d6a87u; recomp_jump(c, 0x5d6a89u); return;
}
__attribute__((noinline)) void fn_005d6a89(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005d6a89 MOV EAX,0x9eb416 */
    {   /* 005d6a8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6a8f RET */
}
__attribute__((noinline)) void fn_005d6a90(X86 *RECOMP_CTX c) {
    {   /* 005d6a90 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d6a90u; recomp_jump(c, 0x5d6a92u); return;
}
__attribute__((noinline)) void fn_005d6a92(X86 *RECOMP_CTX c) {
    {   /* 005d6a92 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6a93 RET */
}
__attribute__((noinline)) void fn_005d6aa0(X86 *RECOMP_CTX c) {
    {   /* 005d6aa0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6aa1 MOV ESI,ECX */
    {   /* 005d6aa3 CALL 0x4ce540 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6aa8u);
        recomp_call(c, 0x4ce540u);
    }
    c->eip = 0x5d6aa3u; recomp_jump(c, 0x5d6aa8u); return;
}
__attribute__((noinline)) void fn_005d6aa8(X86 *RECOMP_CTX c) {
    {   /* 005d6aa8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6aaau; recomp_jump(c, 0x5d6b00u); return; }  /* 005d6aaa JE 0x5d6b00 */
    c->eip = 0x5d6aaau; recomp_jump(c, 0x5d6aacu); return;
}
__attribute__((noinline)) void fn_005d6aac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005d6aac MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6aae MOV ECX,ESI */
    {   /* 005d6ab0 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6ab6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6ab0u; recomp_jump(c, 0x5d6ab6u); return;
}
__attribute__((noinline)) void fn_005d6ab6(X86 *RECOMP_CTX c) {
    {   /* 005d6ab6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6ab8u; recomp_jump(c, 0x5d6b00u); return; }  /* 005d6ab8 JE 0x5d6b00 */
    c->eip = 0x5d6ab8u; recomp_jump(c, 0x5d6abau); return;
}
__attribute__((noinline)) void fn_005d6aba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xe8u));  /* 005d6aba MOV EAX,dword ptr [EAX + 0xe8] */
    {   /* 005d6ac0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6ac2u; recomp_jump(c, 0x5d6b00u); return; }  /* 005d6ac2 JE 0x5d6b00 */
    c->eip = 0x5d6ac2u; recomp_jump(c, 0x5d6ac4u); return;
}
__attribute__((noinline)) void fn_005d6ac4(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x18u);  /* 005d6ac4 LEA EDX,dword ptr [EAX + 0x18] */
    {   /* 005d6ac7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6ac9u; recomp_jump(c, 0x5d6b00u); return; }  /* 005d6ac9 JE 0x5d6b00 */
    c->eip = 0x5d6ac9u; recomp_jump(c, 0x5d6acbu); return;
}
__attribute__((noinline)) void fn_005d6acb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] + 0x8u))) & 0xffffu);  /* 005d6acb MOV AX,word ptr [EDX + 0x8] */
    {   /* 005d6acf CMP AX,0xffff */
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
    if (!c->eflags_zf) { c->eip = 0x5d6ad3u; recomp_jump(c, 0x5d6aebu); return; }  /* 005d6ad3 JNE 0x5d6aeb */
    c->eip = 0x5d6ad3u; recomp_jump(c, 0x5d6ad5u); return;
}
__attribute__((noinline)) void fn_005d6ad5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 005d6ad5 MOV EAX,dword ptr [EDX + 0x4] */
    c->r[6] = (c->r[0] + 0x1u);  /* 005d6ad8 LEA ESI,dword ptr [EAX + 0x1] */
    c->eip = 0x5d6adbu; recomp_jump(c, 0x5d6ae0u); return;  /* 005d6adb JMP 0x5d6ae0 */
}
__attribute__((noinline)) void fn_005d6ae0(X86 *RECOMP_CTX c) {
L_005d6ae0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 005d6ae0 MOV CL,byte ptr [EAX] */
    {   /* 005d6ae2 INC EAX */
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
    {   /* 005d6ae3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x005d6ae0u); }  /* 005d6ae5 JNE 0x5d6ae0 */
    c->eip = 0x5d6ae5u; recomp_jump(c, 0x5d6ae7u); return;
}
__attribute__((noinline)) void fn_005d6ae7(X86 *RECOMP_CTX c) {
    {   /* 005d6ae7 SUB EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    c->eip = 0x5d6ae9u; recomp_jump(c, 0x5d6aeeu); return;  /* 005d6ae9 JMP 0x5d6aee */
}
__attribute__((noinline)) void fn_005d6aeb(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 005d6aeb MOVZX EAX,AX */
    c->eip = 0x5d6aebu; recomp_jump(c, 0x5d6aeeu); return;
}
__attribute__((noinline)) void fn_005d6aee(X86 *RECOMP_CTX c) {
    {   /* 005d6aee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6af0u; recomp_jump(c, 0x5d6b00u); return; }  /* 005d6af0 JE 0x5d6b00 */
    c->eip = 0x5d6af0u; recomp_jump(c, 0x5d6af2u); return;
}
__attribute__((noinline)) void fn_005d6af2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 005d6af2 MOV EAX,dword ptr [EDX + 0x4] */
    {   /* 005d6af5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6af7u; recomp_jump(c, 0x5d6b02u); return; }  /* 005d6af7 JNE 0x5d6b02 */
    c->eip = 0x5d6af7u; recomp_jump(c, 0x5d6af9u); return;
}
__attribute__((noinline)) void fn_005d6af9(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005d6af9 MOV EAX,0x9eb416 */
    {   /* 005d6afe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6aff RET */
}
__attribute__((noinline)) void fn_005d6b00(X86 *RECOMP_CTX c) {
    {   /* 005d6b00 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5d6b00u; recomp_jump(c, 0x5d6b02u); return;
}
__attribute__((noinline)) void fn_005d6b02(X86 *RECOMP_CTX c) {
    {   /* 005d6b02 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6b03 RET */
}
__attribute__((noinline)) void fn_005d6b10(X86 *RECOMP_CTX c) {
    {   /* 005d6b10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6b11 MOV ESI,ECX */
    c->r[0] = (c->r[6] + 0x2cu);  /* 005d6b13 LEA EAX,dword ptr [ESI + 0x2c] */
    c->r[2] = rd32(c->r[0]);  /* 005d6b16 MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[6] + 0xe8u);  /* 005d6b18 LEA ECX,dword ptr [ESI + 0xe8] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 005d6b1e MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 005d6b20 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005d6b23 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 005d6b26 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(c->r[6]);  /* 005d6b29 MOV EDX,dword ptr [ESI] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 005d6b2b MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = c->r[6];  /* 005d6b2e MOV ECX,ESI */
    {   /* 005d6b30 CALL dword ptr [EDX + 0x1e0] */
        uint32_t t_ = rd32((c->r[2] + 0x1e0u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6b36u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6b30u; recomp_jump(c, 0x5d6b36u); return;
}
__attribute__((noinline)) void fn_005d6b36(X86 *RECOMP_CTX c) {
    {   /* 005d6b36 FSTP float ptr [ESI + 0xf4] */
        wrf32((c->r[6] + 0xf4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 005d6b3c MOV ECX,ESI */
    {   /* 005d6b3e CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6b43u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5d6b3eu; recomp_jump(c, 0x5d6b43u); return;
}
__attribute__((noinline)) void fn_005d6b43(X86 *RECOMP_CTX c) {
    {   /* 005d6b43 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6b45u; recomp_jump(c, 0x5d6b68u); return; }  /* 005d6b45 JE 0x5d6b68 */
    c->eip = 0x5d6b45u; recomp_jump(c, 0x5d6b47u); return;
}
__attribute__((noinline)) void fn_005d6b47(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d6b47 MOV ECX,ESI */
    {   /* 005d6b49 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6b4eu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5d6b49u; recomp_jump(c, 0x5d6b4eu); return;
}
__attribute__((noinline)) void fn_005d6b4e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005d6b4e MOV ECX,EAX */
    {   /* 005d6b50 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6b55u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x5d6b50u; recomp_jump(c, 0x5d6b55u); return;
}
__attribute__((noinline)) void fn_005d6b55(X86 *RECOMP_CTX c) {
    {   /* 005d6b55 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6b57u; recomp_jump(c, 0x5d6b68u); return; }  /* 005d6b57 JE 0x5d6b68 */
    c->eip = 0x5d6b57u; recomp_jump(c, 0x5d6b59u); return;
}
__attribute__((noinline)) void fn_005d6b59(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d6b59 MOV ECX,ESI */
    {   /* 005d6b5b CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6b60u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x5d6b5bu; recomp_jump(c, 0x5d6b60u); return;
}
__attribute__((noinline)) void fn_005d6b60(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xf8u), (uint32_t)(c->r[0]));  /* 005d6b60 MOV dword ptr [ESI + 0xf8],EAX */
    {   /* 005d6b66 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6b67 RET */
}
__attribute__((noinline)) void fn_005d6b68(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d6b68 MOV ECX,ESI */
    {   /* 005d6b6a CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6b6fu);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x5d6b6au; recomp_jump(c, 0x5d6b6fu); return;
}
__attribute__((noinline)) void fn_005d6b6f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xf8u), (uint32_t)(c->r[0]));  /* 005d6b6f MOV dword ptr [ESI + 0xf8],EAX */
    {   /* 005d6b75 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6b76 RET */
}
__attribute__((noinline)) void fn_005d6b80(X86 *RECOMP_CTX c) {
    {   /* 005d6b80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6b81 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6b82 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d6b84 MOV EAX,dword ptr [ESI] */
    {   /* 005d6b86 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6b87 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6b89 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6b8fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6b89u; recomp_jump(c, 0x5d6b8fu); return;
}
__attribute__((noinline)) void fn_005d6b8f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d6b8f MOV EDI,EAX */
    {   /* 005d6b91 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6b93u; recomp_jump(c, 0x5d6ba5u); return; }  /* 005d6b93 JE 0x5d6ba5 */
    c->eip = 0x5d6b93u; recomp_jump(c, 0x5d6b95u); return;
}
__attribute__((noinline)) void fn_005d6b95(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6b95 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6b97 MOV ECX,ESI */
    {   /* 005d6b99 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6b9fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6b99u; recomp_jump(c, 0x5d6b9fu); return;
}
__attribute__((noinline)) void fn_005d6b9f(X86 *RECOMP_CTX c) {
    {   /* 005d6b9f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6ba1u; recomp_jump(c, 0x5d6ba5u); return; }  /* 005d6ba1 JE 0x5d6ba5 */
    c->eip = 0x5d6ba1u; recomp_jump(c, 0x5d6ba3u); return;
}
__attribute__((noinline)) void fn_005d6ba3(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6ba3 MOV EBX,EDI */
    c->eip = 0x5d6ba3u; recomp_jump(c, 0x5d6ba5u); return;
}
__attribute__((noinline)) void fn_005d6ba5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x68u);  /* 005d6ba5 LEA ECX,dword ptr [EBX + 0x68] */
    {   /* 005d6ba8 CALL 0x461d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6badu);
        recomp_call(c, 0x461d90u);
    }
    c->eip = 0x5d6ba8u; recomp_jump(c, 0x5d6badu); return;
}
__attribute__((noinline)) void fn_005d6bad(X86 *RECOMP_CTX c) {
    {   /* 005d6bad POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6bae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 005d6baf MOVZX EAX,AL */
    {   /* 005d6bb2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d6bb3 RET */
}
__attribute__((noinline)) void fn_005d6bc0(X86 *RECOMP_CTX c) {
    {   /* 005d6bc0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6bc1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d6bc2 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 005d6bc4 MOV EAX,dword ptr [ESI] */
    {   /* 005d6bc6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6bc7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6bc9 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6bcfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6bc9u; recomp_jump(c, 0x5d6bcfu); return;
}
__attribute__((noinline)) void fn_005d6bcf(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005d6bcf MOV EDI,EAX */
    {   /* 005d6bd1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6bd3u; recomp_jump(c, 0x5d6be5u); return; }  /* 005d6bd3 JE 0x5d6be5 */
    c->eip = 0x5d6bd3u; recomp_jump(c, 0x5d6bd5u); return;
}
__attribute__((noinline)) void fn_005d6bd5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6bd5 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6bd7 MOV ECX,ESI */
    {   /* 005d6bd9 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6bdfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6bd9u; recomp_jump(c, 0x5d6bdfu); return;
}
__attribute__((noinline)) void fn_005d6bdf(X86 *RECOMP_CTX c) {
    {   /* 005d6bdf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6be1u; recomp_jump(c, 0x5d6be5u); return; }  /* 005d6be1 JE 0x5d6be5 */
    c->eip = 0x5d6be1u; recomp_jump(c, 0x5d6be3u); return;
}
__attribute__((noinline)) void fn_005d6be3(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005d6be3 MOV EBX,EDI */
    c->eip = 0x5d6be3u; recomp_jump(c, 0x5d6be5u); return;
}
__attribute__((noinline)) void fn_005d6be5(X86 *RECOMP_CTX c) {
    {   /* 005d6be5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6be6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = (c->r[3] + 0x24u);  /* 005d6be7 LEA ECX,dword ptr [EBX + 0x24] */
    {   /* 005d6bea POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5d6bebu; recomp_jump(c, 0x460f60u); return;  /* 005d6beb JMP 0x460f60 */
}
__attribute__((noinline)) void fn_005d6bf0(X86 *RECOMP_CTX c) {
    {   /* 005d6bf0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6bf1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6bf2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 005d6bf3 MOV EBX,ECX */
    c->r[0] = rd32(c->r[3]);  /* 005d6bf5 MOV EAX,dword ptr [EBX] */
    {   /* 005d6bf7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[3] + 0xa4u);  /* 005d6bf8 LEA EBP,dword ptr [EBX + 0xa4] */
    {   /* 005d6bfe PUSH 0x8000 */
        uint32_t v_ = 0x8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[5];  /* 005d6c03 MOV ESI,EBP */
    {   /* 005d6c05 CALL dword ptr [EAX + 0x40] */
        uint32_t t_ = rd32((c->r[0] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6c08u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6c05u; recomp_jump(c, 0x5d6c08u); return;
}
__attribute__((noinline)) void fn_005d6c08(X86 *RECOMP_CTX c) {
    {   /* 005d6c08 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6c0au; recomp_jump(c, 0x5d6c26u); return; }  /* 005d6c0a JE 0x5d6c26 */
    c->eip = 0x5d6c0au; recomp_jump(c, 0x5d6c0cu); return;
}
__attribute__((noinline)) void fn_005d6c0c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 005d6c0c LEA ESP,dword ptr [ESP] */
    c->eip = 0x5d6c0cu; recomp_jump(c, 0x5d6c10u); return;
}
__attribute__((noinline)) void fn_005d6c10(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 005d6c10 MOV EDI,dword ptr [ESI] */
    {   /* 005d6c12 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6c14u; recomp_jump(c, 0x5d6c26u); return; }  /* 005d6c14 JE 0x5d6c26 */
    c->eip = 0x5d6c14u; recomp_jump(c, 0x5d6c16u); return;
}
__attribute__((noinline)) void fn_005d6c16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005d6c16 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 005d6c1a CMP dword ptr [EDI + 0x4],EAX */
        uint32_t ad_ = (c->r[7] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6c1du; recomp_jump(c, 0x5d6c53u); return; }  /* 005d6c1d JE 0x5d6c53 */
    c->eip = 0x5d6c1du; recomp_jump(c, 0x5d6c1fu); return;
}
__attribute__((noinline)) void fn_005d6c1f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 005d6c1f MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 005d6c22 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6c24u; recomp_jump(c, 0x5d6c10u); return; }  /* 005d6c24 JNE 0x5d6c10 */
    c->eip = 0x5d6c24u; recomp_jump(c, 0x5d6c26u); return;
}
__attribute__((noinline)) void fn_005d6c26(X86 *RECOMP_CTX c) {
    {   /* 005d6c26 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6c28 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6c2du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5d6c28u; recomp_jump(c, 0x5d6c2du); return;
}
__attribute__((noinline)) void fn_005d6c2d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 005d6c2d FLD float ptr [ESP + 0x1c] */
    {   /* 005d6c31 ADD ESP,0x4 */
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
    c->r[6] = c->r[0];  /* 005d6c34 MOV ESI,EAX */
    {   /* 005d6c36 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6c3bu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5d6c36u; recomp_jump(c, 0x5d6c3bu); return;
}
__attribute__((noinline)) void fn_005d6c3b(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 005d6c3b MOV dword ptr [ESI],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005d6c3d MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 005d6c41 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005d6c42 MOV ECX,EBP */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 005d6c44 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 005d6c47 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6c4cu);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x5d6c47u; recomp_jump(c, 0x5d6c4cu); return;
}
__attribute__((noinline)) void fn_005d6c4c(X86 *RECOMP_CTX c) {
    {   /* 005d6c4c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6c4d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d6c4e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d6c4f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d6c50 RET 0x8 */
}
__attribute__((noinline)) void fn_005d6c53(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 005d6c53 MOV EDX,dword ptr [EBX] */
    {   /* 005d6c55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005d6c56 MOV ECX,EBX */
    {   /* 005d6c58 CALL dword ptr [EDX + 0x224] */
        uint32_t t_ = rd32((c->r[2] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6c5eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6c58u; recomp_jump(c, 0x5d6c5eu); return;
}
__attribute__((noinline)) void fn_005d6c5e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 005d6c5e FLD float ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005d6c62 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005d6c66 FILD dword ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 005d6c6a FADD ST1 */
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 005d6c6c FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005d6c72 FNSTSW AX */
    {   /* 005d6c74 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5d6c77u; recomp_jump(c, 0x5d6c8fu); return; }  /* 005d6c77 JP 0x5d6c8f */
    c->eip = 0x5d6c77u; recomp_jump(c, 0x5d6c79u); return;
}
__attribute__((noinline)) void fn_005d6c79(X86 *RECOMP_CTX c) {
    {   /* 005d6c79 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(c->r[7]));  /* 005d6c7b FILD dword ptr [EDI] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 005d6c7d FADD ST1 */
    {   /* 005d6c7f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6c84u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5d6c7fu; recomp_jump(c, 0x5d6c84u); return;
}
__attribute__((noinline)) void fn_005d6c84(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005d6c84 FSTP ST0 */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 005d6c86 MOV dword ptr [EDI],EAX */
    {   /* 005d6c88 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6c89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d6c8a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d6c8b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d6c8c RET 0x8 */
}
__attribute__((noinline)) void fn_005d6c8f(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(0x9ec940u));  /* 005d6c8f FCOM float ptr [0x9ec940] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005d6c95 FNSTSW AX */
    {   /* 005d6c97 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6c9au; recomp_jump(c, 0x5d6cd3u); return; }  /* 005d6c9a JNE 0x5d6cd3 */
    c->eip = 0x5d6c9au; recomp_jump(c, 0x5d6c9cu); return;
}
__attribute__((noinline)) void fn_005d6c9c(X86 *RECOMP_CTX c) {
    {   /* 005d6c9c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6ca1u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5d6c9cu; recomp_jump(c, 0x5d6ca1u); return;
}
__attribute__((noinline)) void fn_005d6ca1(X86 *RECOMP_CTX c) {
    {   /* 005d6ca1 SUB EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005d6ca4 MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 005d6ca8 FILD dword ptr [ESP + 0x18] */
    fcom(c, ST(c, 0), ST(c, 1));  /* 005d6cac FCOM ST1 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005d6cae FNSTSW AX */
    {   /* 005d6cb0 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5d6cb3u; recomp_jump(c, 0x5d6c79u); return; }  /* 005d6cb3 JNP 0x5d6c79 */
    c->eip = 0x5d6cb3u; recomp_jump(c, 0x5d6cb5u); return;
}
__attribute__((noinline)) void fn_005d6cb5(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005d6cb5 FSTP ST0 */
    fdrop(c);  /* 005d6cb7 FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 005d6cb9 FLD float ptr [0xa60f94] */
    fpush_int(c, (int32_t)rd32(c->r[7]));  /* 005d6cbf FILD dword ptr [EDI] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 005d6cc1 FADD ST1 */
    {   /* 005d6cc3 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6cc8u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5d6cc3u; recomp_jump(c, 0x5d6cc8u); return;
}
__attribute__((noinline)) void fn_005d6cc8(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005d6cc8 FSTP ST0 */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 005d6cca MOV dword ptr [EDI],EAX */
    {   /* 005d6ccc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6ccd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d6cce POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d6ccf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d6cd0 RET 0x8 */
}
__attribute__((noinline)) void fn_005d6cd3(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005d6cd3 FSTP ST0 */
    fpush_int(c, (int32_t)rd32(c->r[7]));  /* 005d6cd5 FILD dword ptr [EDI] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 005d6cd7 FADD ST1 */
    {   /* 005d6cd9 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6cdeu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5d6cd9u; recomp_jump(c, 0x5d6cdeu); return;
}
__attribute__((noinline)) void fn_005d6cde(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005d6cde FSTP ST0 */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 005d6ce0 MOV dword ptr [EDI],EAX */
    {   /* 005d6ce2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6ce3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d6ce4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d6ce5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005d6ce6 RET 0x8 */
}
__attribute__((noinline)) void fn_005d6cf0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0xa4u);  /* 005d6cf0 LEA EAX,dword ptr [ECX + 0xa4] */
    {   /* 005d6cf6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6cf8u; recomp_jump(c, 0x5d6d12u); return; }  /* 005d6cf8 JE 0x5d6d12 */
    c->eip = 0x5d6cf8u; recomp_jump(c, 0x5d6cfau); return;
}
__attribute__((noinline)) void fn_005d6cfa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 005d6cfa MOV EDX,dword ptr [ESP + 0x4] */
    c->r[7] = c->r[7];  /* 005d6cfe MOV EDI,EDI */
    c->eip = 0x5d6cfeu; recomp_jump(c, 0x5d6d00u); return;
}
__attribute__((noinline)) void fn_005d6d00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 005d6d00 MOV ECX,dword ptr [EAX] */
    {   /* 005d6d02 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6d04u; recomp_jump(c, 0x5d6d12u); return; }  /* 005d6d04 JE 0x5d6d12 */
    c->eip = 0x5d6d04u; recomp_jump(c, 0x5d6d06u); return;
}
__attribute__((noinline)) void fn_005d6d06(X86 *RECOMP_CTX c) {
    {   /* 005d6d06 CMP dword ptr [ECX + 0x4],EDX */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6d09u; recomp_jump(c, 0x5d6d1bu); return; }  /* 005d6d09 JE 0x5d6d1b */
    c->eip = 0x5d6d09u; recomp_jump(c, 0x5d6d0bu); return;
}
__attribute__((noinline)) void fn_005d6d0b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 005d6d0b MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 005d6d0e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6d10u; recomp_jump(c, 0x5d6d00u); return; }  /* 005d6d10 JNE 0x5d6d00 */
    c->eip = 0x5d6d10u; recomp_jump(c, 0x5d6d12u); return;
}
__attribute__((noinline)) void fn_005d6d12(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 005d6d12 FLD float ptr [0xa60f94] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005d6d18 RET 0x4 */
}
__attribute__((noinline)) void fn_005d6d1b(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(c->r[1]));  /* 005d6d1b FILD dword ptr [ECX] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005d6d1d RET 0x4 */
}
__attribute__((noinline)) void fn_005d6d20(X86 *RECOMP_CTX c) {
    {   /* 005d6d20 SUB ESP,0x14 */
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
    {   /* 005d6d23 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6d24 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 005d6d25 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 005d6d29 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6d2b CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6d2d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005d6d2e MOV EDI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[5]));  /* 005d6d30 MOV dword ptr [ESP + 0xc],EBP */
    if (!c->eflags_zf) { c->eip = 0x5d6d34u; recomp_jump(c, 0x5d6d41u); return; }  /* 005d6d34 JNE 0x5d6d41 */
    c->eip = 0x5d6d34u; recomp_jump(c, 0x5d6d36u); return;
}
__attribute__((noinline)) void fn_005d6d36(X86 *RECOMP_CTX c) {
    {   /* 005d6d36 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6d37 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d6d38 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6d3a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d6d3b ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005d6d3e RET 0x4 */
}
__attribute__((noinline)) void fn_005d6d41(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 005d6d41 MOV ECX,dword ptr [EDI + 0x58] */
    {   /* 005d6d44 CMP ECX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5d6d46u; recomp_jump(c, 0x5d6d52u); return; }  /* 005d6d46 JE 0x5d6d52 */
    c->eip = 0x5d6d46u; recomp_jump(c, 0x5d6d48u); return;
}
__attribute__((noinline)) void fn_005d6d48(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005d6d48 MOV EAX,dword ptr [ECX] */
    {   /* 005d6d4a CALL dword ptr [EAX + 0x3cc] */
        uint32_t t_ = rd32((c->r[0] + 0x3ccu));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6d50u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6d4au; recomp_jump(c, 0x5d6d50u); return;
}
__attribute__((noinline)) void fn_005d6d50(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005d6d50 MOV EBP,EAX */
    c->eip = 0x5d6d50u; recomp_jump(c, 0x5d6d52u); return;
}
__attribute__((noinline)) void fn_005d6d52(X86 *RECOMP_CTX c) {
    {   /* 005d6d52 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005d6d53 MOV ECX,EDI */
    {   /* 005d6d55 CALL 0x4d1190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6d5au);
        recomp_call(c, 0x4d1190u);
    }
    c->eip = 0x5d6d55u; recomp_jump(c, 0x5d6d5au); return;
}
__attribute__((noinline)) void fn_005d6d5a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005d6d5a MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005d6d5c MOV ECX,EDI */
    c->r[3] = c->r[0];  /* 005d6d5e MOV EBX,EAX */
    {   /* 005d6d60 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6d66u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6d60u; recomp_jump(c, 0x5d6d66u); return;
}
__attribute__((noinline)) void fn_005d6d66(X86 *RECOMP_CTX c) {
    {   /* 005d6d66 CMP byte ptr [EAX + 0x4],0x23 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6d6au; recomp_jump(c, 0x5d6d74u); return; }  /* 005d6d6a JE 0x5d6d74 */
    c->eip = 0x5d6d6au; recomp_jump(c, 0x5d6d6cu); return;
}
__attribute__((noinline)) void fn_005d6d6c(X86 *RECOMP_CTX c) {
    {   /* 005d6d6c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6d6eu; recomp_jump(c, 0x5d6d85u); return; }  /* 005d6d6e JNE 0x5d6d85 */
    c->eip = 0x5d6d6eu; recomp_jump(c, 0x5d6d70u); return;
}
__attribute__((noinline)) void fn_005d6d70(X86 *RECOMP_CTX c) {
    {   /* 005d6d70 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6d72u; recomp_jump(c, 0x5d6d99u); return; }  /* 005d6d72 JNE 0x5d6d99 */
    c->eip = 0x5d6d72u; recomp_jump(c, 0x5d6d74u); return;
}
__attribute__((noinline)) void fn_005d6d74(X86 *RECOMP_CTX c) {
    {   /* 005d6d74 CMP dword ptr [EDI + 0xb0],0x4 */
        uint32_t ad_ = (c->r[7] + 0xb0u);
        uint32_t a_ = rd32(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6d7bu; recomp_jump(c, 0x5d6f96u); return; }  /* 005d6d7b JNE 0x5d6f96 */
    c->eip = 0x5d6d7bu; recomp_jump(c, 0x5d6d81u); return;
}
__attribute__((noinline)) void fn_005d6d81(X86 *RECOMP_CTX c) {
    {   /* 005d6d81 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6d83u; recomp_jump(c, 0x5d6d91u); return; }  /* 005d6d83 JE 0x5d6d91 */
    c->eip = 0x5d6d83u; recomp_jump(c, 0x5d6d85u); return;
}
__attribute__((noinline)) void fn_005d6d85(X86 *RECOMP_CTX c) {
    {   /* 005d6d85 CMP byte ptr [EBX + 0x4],0x23 */
        uint32_t ad_ = (c->r[3] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6d89u; recomp_jump(c, 0x5d6d91u); return; }  /* 005d6d89 JNE 0x5d6d91 */
    c->eip = 0x5d6d89u; recomp_jump(c, 0x5d6d8bu); return;
}
__attribute__((noinline)) void fn_005d6d8b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 005d6d8b MOV dword ptr [ESP + 0x28],EBX */
    c->eip = 0x5d6d8fu; recomp_jump(c, 0x5d6dc7u); return;  /* 005d6d8f JMP 0x5d6dc7 */
}
__attribute__((noinline)) void fn_005d6d91(X86 *RECOMP_CTX c) {
    {   /* 005d6d91 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6d93u; recomp_jump(c, 0x5d71c6u); return; }  /* 005d6d93 JE 0x5d71c6 */
    c->eip = 0x5d6d93u; recomp_jump(c, 0x5d6d99u); return;
}
__attribute__((noinline)) void fn_005d6d99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 005d6d99 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 005d6d9c MOV ECX,EBP */
    {   /* 005d6d9e CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6da4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6d9eu; recomp_jump(c, 0x5d6da4u); return;
}
__attribute__((noinline)) void fn_005d6da4(X86 *RECOMP_CTX c) {
    {   /* 005d6da4 CMP byte ptr [EAX + 0x4],0x23 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6da8u; recomp_jump(c, 0x5d71c6u); return; }  /* 005d6da8 JNE 0x5d71c6 */
    c->eip = 0x5d6da8u; recomp_jump(c, 0x5d6daeu); return;
}
__attribute__((noinline)) void fn_005d6dae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 005d6dae MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 005d6db1 MOV ECX,EBP */
    {   /* 005d6db3 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6db9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6db3u; recomp_jump(c, 0x5d6db9u); return;
}
__attribute__((noinline)) void fn_005d6db9(X86 *RECOMP_CTX c) {
    {   /* 005d6db9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 005d6dbb MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x5d6dbfu; recomp_jump(c, 0x5d71c6u); return; }  /* 005d6dbf JE 0x5d71c6 */
    c->eip = 0x5d6dbfu; recomp_jump(c, 0x5d6dc5u); return;
}
__attribute__((noinline)) void fn_005d6dc5(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005d6dc5 MOV EBX,EAX */
    c->eip = 0x5d6dc5u; recomp_jump(c, 0x5d6dc7u); return;
}
__attribute__((noinline)) void fn_005d6dc7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005d6dc7 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6dc9 MOV ECX,ESI */
    {   /* 005d6dcb CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6dd1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6dcbu; recomp_jump(c, 0x5d6dd1u); return;
}
__attribute__((noinline)) void fn_005d6dd1(X86 *RECOMP_CTX c) {
    {   /* 005d6dd1 CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6dd3u; recomp_jump(c, 0x5d6de4u); return; }  /* 005d6dd3 JNE 0x5d6de4 */
    c->eip = 0x5d6dd3u; recomp_jump(c, 0x5d6dd5u); return;
}
__attribute__((noinline)) void fn_005d6dd5(X86 *RECOMP_CTX c) {
    {   /* 005d6dd5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005d6dd6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d6dd7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = 0x64u;  /* 005d6dd8 MOV EAX,0x64 */
    {   /* 005d6ddd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d6dde ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005d6de1 RET 0x4 */
}
__attribute__((noinline)) void fn_005d6de4(X86 *RECOMP_CTX c) {
    {   /* 005d6de4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6de6u; recomp_jump(c, 0x5d71c6u); return; }  /* 005d6de6 JE 0x5d71c6 */
    c->eip = 0x5d6de6u; recomp_jump(c, 0x5d6decu); return;
}
__attribute__((noinline)) void fn_005d6dec(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6dec MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6dee MOV ECX,ESI */
    {   /* 005d6df0 CALL dword ptr [EDX + 0x128] */
        uint32_t t_ = rd32((c->r[2] + 0x128u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6df6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6df0u; recomp_jump(c, 0x5d6df6u); return;
}
__attribute__((noinline)) void fn_005d6df6(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005d6df6 MOV EBX,EAX */
    c->r[0] = rd32(c->r[6]);  /* 005d6df8 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6dfa MOV ECX,ESI */
    {   /* 005d6dfc CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6e02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6dfcu; recomp_jump(c, 0x5d6e02u); return;
}
__attribute__((noinline)) void fn_005d6e02(X86 *RECOMP_CTX c) {
    {   /* 005d6e02 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[0];  /* 005d6e04 MOV EBP,EAX */
    if (!c->eflags_zf) { c->eip = 0x5d6e06u; recomp_jump(c, 0x5d6e24u); return; }  /* 005d6e06 JNE 0x5d6e24 */
    c->eip = 0x5d6e06u; recomp_jump(c, 0x5d6e08u); return;
}
__attribute__((noinline)) void fn_005d6e08(X86 *RECOMP_CTX c) {
    {   /* 005d6e08 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6e0au; recomp_jump(c, 0x5d6e1cu); return; }  /* 005d6e0a JE 0x5d6e1c */
    c->eip = 0x5d6e0au; recomp_jump(c, 0x5d6e0cu); return;
}
__attribute__((noinline)) void fn_005d6e0c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6e0c MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6e0e MOV ECX,ESI */
    {   /* 005d6e10 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6e16u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6e10u; recomp_jump(c, 0x5d6e16u); return;
}
__attribute__((noinline)) void fn_005d6e16(X86 *RECOMP_CTX c) {
    {   /* 005d6e16 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6e18u; recomp_jump(c, 0x5d6e1cu); return; }  /* 005d6e18 JE 0x5d6e1c */
    c->eip = 0x5d6e18u; recomp_jump(c, 0x5d6e1au); return;
}
__attribute__((noinline)) void fn_005d6e1a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[5];  /* 005d6e1a MOV EBX,EBP */
    c->eip = 0x5d6e1au; recomp_jump(c, 0x5d6e1cu); return;
}
__attribute__((noinline)) void fn_005d6e1c(X86 *RECOMP_CTX c) {
    {   /* 005d6e1c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6e1eu; recomp_jump(c, 0x5d71c6u); return; }  /* 005d6e1e JE 0x5d71c6 */
    c->eip = 0x5d6e1eu; recomp_jump(c, 0x5d6e24u); return;
}
__attribute__((noinline)) void fn_005d6e24(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x40u));  /* 005d6e24 MOV EAX,dword ptr [EBX + 0x40] */
    {   /* 005d6e27 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6e29u; recomp_jump(c, 0x5d6e56u); return; }  /* 005d6e29 JNE 0x5d6e56 */
    c->eip = 0x5d6e29u; recomp_jump(c, 0x5d6e2bu); return;
}
__attribute__((noinline)) void fn_005d6e2b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x3cu));  /* 005d6e2b MOV EAX,dword ptr [EBX + 0x3c] */
    {   /* 005d6e2e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d6e30u; recomp_jump(c, 0x5d6e56u); return; }  /* 005d6e30 JNE 0x5d6e56 */
    c->eip = 0x5d6e30u; recomp_jump(c, 0x5d6e32u); return;
}
__attribute__((noinline)) void fn_005d6e32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005d6e32 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6e34 MOV ECX,ESI */
    {   /* 005d6e36 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6e38 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6e3eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6e38u; recomp_jump(c, 0x5d6e3eu); return;
}
__attribute__((noinline)) void fn_005d6e3e(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005d6e3e MOV EBX,EAX */
    {   /* 005d6e40 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6e42u; recomp_jump(c, 0x5d6e54u); return; }  /* 005d6e42 JE 0x5d6e54 */
    c->eip = 0x5d6e42u; recomp_jump(c, 0x5d6e44u); return;
}
__attribute__((noinline)) void fn_005d6e44(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6e44 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6e46 MOV ECX,ESI */
    {   /* 005d6e48 CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6e4eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6e48u; recomp_jump(c, 0x5d6e4eu); return;
}
__attribute__((noinline)) void fn_005d6e4e(X86 *RECOMP_CTX c) {
    {   /* 005d6e4e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6e50u; recomp_jump(c, 0x5d6e54u); return; }  /* 005d6e50 JE 0x5d6e54 */
    c->eip = 0x5d6e50u; recomp_jump(c, 0x5d6e52u); return;
}
__attribute__((noinline)) void fn_005d6e52(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[3];  /* 005d6e52 MOV EBP,EBX */
    c->eip = 0x5d6e52u; recomp_jump(c, 0x5d6e54u); return;
}
__attribute__((noinline)) void fn_005d6e54(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[5];  /* 005d6e54 MOV EBX,EBP */
    c->eip = 0x5d6e54u; recomp_jump(c, 0x5d6e56u); return;
}
__attribute__((noinline)) void fn_005d6e56(X86 *RECOMP_CTX c) {
    {   /* 005d6e56 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6e58u; recomp_jump(c, 0x5d71c6u); return; }  /* 005d6e58 JE 0x5d71c6 */
    c->eip = 0x5d6e58u; recomp_jump(c, 0x5d6e5eu); return;
}
__attribute__((noinline)) void fn_005d6e5e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d6e5e MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 005d6e60 MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 005d6e68 CALL 0x4ce540 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6e6du);
        recomp_call(c, 0x4ce540u);
    }
    c->eip = 0x5d6e68u; recomp_jump(c, 0x5d6e6du); return;
}
__attribute__((noinline)) void fn_005d6e6d(X86 *RECOMP_CTX c) {
    {   /* 005d6e6d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6e6fu; recomp_jump(c, 0x5d6e8eu); return; }  /* 005d6e6f JE 0x5d6e8e */
    c->eip = 0x5d6e6fu; recomp_jump(c, 0x5d6e71u); return;
}
__attribute__((noinline)) void fn_005d6e71(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005d6e71 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[3] + 0xe8u));  /* 005d6e75 MOV EAX,dword ptr [EBX + 0xe8] */
    c->r[1] = rd32((c->r[1] + 0xe8u));  /* 005d6e7b MOV ECX,dword ptr [ECX + 0xe8] */
    {   /* 005d6e81 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6e82 ADD ECX,0x40 */
        uint32_t a_ = c->r[1], b_ = 0x40u;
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
    {   /* 005d6e85 CALL 0x467f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6e8au);
        recomp_call(c, 0x467f40u);
    }
    c->eip = 0x5d6e85u; recomp_jump(c, 0x5d6e8au); return;
}
__attribute__((noinline)) void fn_005d6e8a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005d6e8a MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x5d6e8au; recomp_jump(c, 0x5d6e8eu); return;
}
__attribute__((noinline)) void fn_005d6e8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005d6e8e MOV ECX,dword ptr [ESP + 0x28] */
    c->r[2] = (c->r[4] + 0x14u);  /* 005d6e92 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 005d6e96 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6e97 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d6e98 ADD ECX,0x24 */
        uint32_t a_ = c->r[1], b_ = 0x24u;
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 005d6e9b MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 005d6ea3 CALL 0x461530 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6ea8u);
        recomp_call(c, 0x461530u);
    }
    c->eip = 0x5d6ea3u; recomp_jump(c, 0x5d6ea8u); return;
}
__attribute__((noinline)) void fn_005d6ea8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005d6ea8 MOV ECX,ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005d6eaa MOV dword ptr [ESP + 0x1c],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 005d6eae MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 005d6eb6 CALL 0x5d47c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6ebbu);
        recomp_call(c, 0x5d47c0u);
    }
    c->eip = 0x5d6eb6u; recomp_jump(c, 0x5d6ebbu); return;
}
__attribute__((noinline)) void fn_005d6ebb(X86 *RECOMP_CTX c) {
    {   /* 005d6ebb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6ebdu; recomp_jump(c, 0x5d6ef1u); return; }  /* 005d6ebd JE 0x5d6ef1 */
    c->eip = 0x5d6ebdu; recomp_jump(c, 0x5d6ebfu); return;
}
__attribute__((noinline)) void fn_005d6ebf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005d6ebf MOV EAX,dword ptr [ESI] */
    c->r[3] = 0x1u;  /* 005d6ec1 MOV EBX,0x1 */
    {   /* 005d6ec6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005d6ec7 MOV ECX,ESI */
    {   /* 005d6ec9 CALL dword ptr [EAX + 0x334] */
        uint32_t t_ = rd32((c->r[0] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6ecfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6ec9u; recomp_jump(c, 0x5d6ecfu); return;
}
__attribute__((noinline)) void fn_005d6ecf(X86 *RECOMP_CTX c) {
    {   /* 005d6ecf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6ed1u; recomp_jump(c, 0x5d6eedu); return; }  /* 005d6ed1 JE 0x5d6eed */
    c->eip = 0x5d6ed1u; recomp_jump(c, 0x5d6ed3u); return;
}
__attribute__((noinline)) void fn_005d6ed3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005d6ed3 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 005d6ed5 MOV ECX,EDI */
    {   /* 005d6ed7 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6eddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6ed7u; recomp_jump(c, 0x5d6eddu); return;
}
__attribute__((noinline)) void fn_005d6edd(X86 *RECOMP_CTX c) {
    {   /* 005d6edd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6edfu; recomp_jump(c, 0x5d6ef1u); return; }  /* 005d6edf JE 0x5d6ef1 */
    c->eip = 0x5d6edfu; recomp_jump(c, 0x5d6ee1u); return;
}
__attribute__((noinline)) void fn_005d6ee1(X86 *RECOMP_CTX c) {
    {   /* 005d6ee1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005d6ee2 MOV ECX,EAX */
    {   /* 005d6ee4 CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6ee9u);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x5d6ee4u; recomp_jump(c, 0x5d6ee9u); return;
}
__attribute__((noinline)) void fn_005d6ee9(X86 *RECOMP_CTX c) {
    {   /* 005d6ee9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d6eebu; recomp_jump(c, 0x5d6ef1u); return; }  /* 005d6eeb JE 0x5d6ef1 */
    c->eip = 0x5d6eebu; recomp_jump(c, 0x5d6eedu); return;
}
__attribute__((noinline)) void fn_005d6eed(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 005d6eed MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x5d6eedu; recomp_jump(c, 0x5d6ef1u); return;
}
__attribute__((noinline)) void fn_005d6ef1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005d6ef1 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6ef3 MOV ECX,ESI */
    {   /* 005d6ef5 CALL dword ptr [EAX + 0x208] */
        uint32_t t_ = rd32((c->r[0] + 0x208u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6efbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6ef5u; recomp_jump(c, 0x5d6efbu); return;
}
__attribute__((noinline)) void fn_005d6efb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005d6efb MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005d6efd MOV ECX,ESI */
    c->r[5] = c->r[0];  /* 005d6eff MOV EBP,EAX */
    {   /* 005d6f01 CALL dword ptr [EDX + 0x204] */
        uint32_t t_ = rd32((c->r[2] + 0x204u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6f07u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6f01u; recomp_jump(c, 0x5d6f07u); return;
}
__attribute__((noinline)) void fn_005d6f07(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005d6f07 MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 005d6f0d MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32(c->r[1]);  /* 005d6f11 MOV EAX,dword ptr [ECX] */
    {   /* 005d6f13 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d6f15 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5d6f1bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5d6f15u; recomp_jump(c, 0x5d6f1bu); return;
}
__attribute__((noinline)) void fn_005d6f1b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005d6f1b MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005d6f1f CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x5d6f21u; recomp_jump(c, 0x5d6f2au); return; }  /* 005d6f21 JNE 0x5d6f2a */
    c->eip = 0x5d6f21u; recomp_jump(c, 0x5d6f23u); return;
}
__attribute__((noinline)) void fn_005d6f23(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005d6f23 MOV EAX,dword ptr [0xad51d4] */
    c->eip = 0x5d6f28u; recomp_jump(c, 0x5d6f35u); return;  /* 005d6f28 JMP 0x5d6f35 */
}
__attribute__((noinline)) void fn_005d6f2a(X86 *RECOMP_CTX c) {
    {   /* 005d6f2a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 005d6f2b MOV ECX,0xae4c60 */
    {   /* 005d6f30 CALL 0x65f8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d6f35u);
        recomp_call(c, 0x65f8f0u);
    }
    c->eip = 0x5d6f30u; recomp_jump(c, 0x5d6f35u); return;
}
bool unit_005d6653(X86* c, uint32_t va) {
    switch (va) {
    case 0x5d6653: fn_005d6653(c); return true;
    case 0x5d6655: fn_005d6655(c); return true;
    case 0x5d665e: fn_005d665e(c); return true;
    case 0x5d6662: fn_005d6662(c); return true;
    case 0x5d666e: fn_005d666e(c); return true;
    case 0x5d6674: fn_005d6674(c); return true;
    case 0x5d667e: fn_005d667e(c); return true;
    case 0x5d6682: fn_005d6682(c); return true;
    case 0x5d6684: fn_005d6684(c); return true;
    case 0x5d668d: fn_005d668d(c); return true;
    case 0x5d6691: fn_005d6691(c); return true;
    case 0x5d6697: fn_005d6697(c); return true;
    case 0x5d66a0: fn_005d66a0(c); return true;
    case 0x5d66af: fn_005d66af(c); return true;
    case 0x5d66b5: fn_005d66b5(c); return true;
    case 0x5d66bf: fn_005d66bf(c); return true;
    case 0x5d66c3: fn_005d66c3(c); return true;
    case 0x5d66c5: fn_005d66c5(c); return true;
    case 0x5d66e0: fn_005d66e0(c); return true;
    case 0x5d66ef: fn_005d66ef(c); return true;
    case 0x5d66f5: fn_005d66f5(c); return true;
    case 0x5d66ff: fn_005d66ff(c); return true;
    case 0x5d6703: fn_005d6703(c); return true;
    case 0x5d6705: fn_005d6705(c); return true;
    case 0x5d6720: fn_005d6720(c); return true;
    case 0x5d672f: fn_005d672f(c); return true;
    case 0x5d6735: fn_005d6735(c); return true;
    case 0x5d673f: fn_005d673f(c); return true;
    case 0x5d6743: fn_005d6743(c); return true;
    case 0x5d6745: fn_005d6745(c); return true;
    case 0x5d6750: fn_005d6750(c); return true;
    case 0x5d675f: fn_005d675f(c); return true;
    case 0x5d6765: fn_005d6765(c); return true;
    case 0x5d676f: fn_005d676f(c); return true;
    case 0x5d6773: fn_005d6773(c); return true;
    case 0x5d6775: fn_005d6775(c); return true;
    case 0x5d6780: fn_005d6780(c); return true;
    case 0x5d678f: fn_005d678f(c); return true;
    case 0x5d6795: fn_005d6795(c); return true;
    case 0x5d679f: fn_005d679f(c); return true;
    case 0x5d67a3: fn_005d67a3(c); return true;
    case 0x5d67a5: fn_005d67a5(c); return true;
    case 0x5d67b0: fn_005d67b0(c); return true;
    case 0x5d67bf: fn_005d67bf(c); return true;
    case 0x5d67c5: fn_005d67c5(c); return true;
    case 0x5d67cf: fn_005d67cf(c); return true;
    case 0x5d67d3: fn_005d67d3(c); return true;
    case 0x5d67d5: fn_005d67d5(c); return true;
    case 0x5d67e0: fn_005d67e0(c); return true;
    case 0x5d67ef: fn_005d67ef(c); return true;
    case 0x5d67f5: fn_005d67f5(c); return true;
    case 0x5d67ff: fn_005d67ff(c); return true;
    case 0x5d6803: fn_005d6803(c); return true;
    case 0x5d6805: fn_005d6805(c); return true;
    case 0x5d6810: fn_005d6810(c); return true;
    case 0x5d681f: fn_005d681f(c); return true;
    case 0x5d6825: fn_005d6825(c); return true;
    case 0x5d682f: fn_005d682f(c); return true;
    case 0x5d6833: fn_005d6833(c); return true;
    case 0x5d6835: fn_005d6835(c); return true;
    case 0x5d6850: fn_005d6850(c); return true;
    case 0x5d685f: fn_005d685f(c); return true;
    case 0x5d6865: fn_005d6865(c); return true;
    case 0x5d686f: fn_005d686f(c); return true;
    case 0x5d6873: fn_005d6873(c); return true;
    case 0x5d6875: fn_005d6875(c); return true;
    case 0x5d6890: fn_005d6890(c); return true;
    case 0x5d689f: fn_005d689f(c); return true;
    case 0x5d68a5: fn_005d68a5(c); return true;
    case 0x5d68af: fn_005d68af(c); return true;
    case 0x5d68b3: fn_005d68b3(c); return true;
    case 0x5d68b5: fn_005d68b5(c); return true;
    case 0x5d68c0: fn_005d68c0(c); return true;
    case 0x5d68c8: fn_005d68c8(c); return true;
    case 0x5d68cc: fn_005d68cc(c); return true;
    case 0x5d68d0: fn_005d68d0(c); return true;
    case 0x5d68da: fn_005d68da(c); return true;
    case 0x5d68de: fn_005d68de(c); return true;
    case 0x5d68e3: fn_005d68e3(c); return true;
    case 0x5d68f1: fn_005d68f1(c); return true;
    case 0x5d68f7: fn_005d68f7(c); return true;
    case 0x5d6901: fn_005d6901(c); return true;
    case 0x5d6905: fn_005d6905(c); return true;
    case 0x5d6907: fn_005d6907(c); return true;
    case 0x5d6920: fn_005d6920(c); return true;
    case 0x5d692f: fn_005d692f(c); return true;
    case 0x5d6935: fn_005d6935(c); return true;
    case 0x5d693f: fn_005d693f(c); return true;
    case 0x5d6943: fn_005d6943(c); return true;
    case 0x5d6945: fn_005d6945(c); return true;
    case 0x5d694c: fn_005d694c(c); return true;
    case 0x5d6950: fn_005d6950(c); return true;
    case 0x5d695c: fn_005d695c(c); return true;
    case 0x5d6962: fn_005d6962(c); return true;
    case 0x5d696c: fn_005d696c(c); return true;
    case 0x5d6970: fn_005d6970(c); return true;
    case 0x5d6972: fn_005d6972(c); return true;
    case 0x5d6979: fn_005d6979(c); return true;
    case 0x5d697d: fn_005d697d(c); return true;
    case 0x5d6989: fn_005d6989(c); return true;
    case 0x5d698f: fn_005d698f(c); return true;
    case 0x5d6999: fn_005d6999(c); return true;
    case 0x5d699d: fn_005d699d(c); return true;
    case 0x5d699f: fn_005d699f(c); return true;
    case 0x5d69a6: fn_005d69a6(c); return true;
    case 0x5d69aa: fn_005d69aa(c); return true;
    case 0x5d69b3: fn_005d69b3(c); return true;
    case 0x5d69c0: fn_005d69c0(c); return true;
    case 0x5d69ce: fn_005d69ce(c); return true;
    case 0x5d69d4: fn_005d69d4(c); return true;
    case 0x5d69db: fn_005d69db(c); return true;
    case 0x5d69df: fn_005d69df(c); return true;
    case 0x5d69e1: fn_005d69e1(c); return true;
    case 0x5d69ed: fn_005d69ed(c); return true;
    case 0x5d69f3: fn_005d69f3(c); return true;
    case 0x5d69f5: fn_005d69f5(c); return true;
    case 0x5d6a00: fn_005d6a00(c); return true;
    case 0x5d6a0e: fn_005d6a0e(c); return true;
    case 0x5d6a14: fn_005d6a14(c); return true;
    case 0x5d6a1b: fn_005d6a1b(c); return true;
    case 0x5d6a1f: fn_005d6a1f(c); return true;
    case 0x5d6a24: fn_005d6a24(c); return true;
    case 0x5d6a30: fn_005d6a30(c); return true;
    case 0x5d6a38: fn_005d6a38(c); return true;
    case 0x5d6a3c: fn_005d6a3c(c); return true;
    case 0x5d6a46: fn_005d6a46(c); return true;
    case 0x5d6a4a: fn_005d6a4a(c); return true;
    case 0x5d6a54: fn_005d6a54(c); return true;
    case 0x5d6a5b: fn_005d6a5b(c); return true;
    case 0x5d6a65: fn_005d6a65(c); return true;
    case 0x5d6a70: fn_005d6a70(c); return true;
    case 0x5d6a77: fn_005d6a77(c); return true;
    case 0x5d6a7b: fn_005d6a7b(c); return true;
    case 0x5d6a7e: fn_005d6a7e(c); return true;
    case 0x5d6a82: fn_005d6a82(c); return true;
    case 0x5d6a89: fn_005d6a89(c); return true;
    case 0x5d6a90: fn_005d6a90(c); return true;
    case 0x5d6a92: fn_005d6a92(c); return true;
    case 0x5d6aa0: fn_005d6aa0(c); return true;
    case 0x5d6aa8: fn_005d6aa8(c); return true;
    case 0x5d6aac: fn_005d6aac(c); return true;
    case 0x5d6ab6: fn_005d6ab6(c); return true;
    case 0x5d6aba: fn_005d6aba(c); return true;
    case 0x5d6ac4: fn_005d6ac4(c); return true;
    case 0x5d6acb: fn_005d6acb(c); return true;
    case 0x5d6ad5: fn_005d6ad5(c); return true;
    case 0x5d6ae0: fn_005d6ae0(c); return true;
    case 0x5d6ae7: fn_005d6ae7(c); return true;
    case 0x5d6aeb: fn_005d6aeb(c); return true;
    case 0x5d6aee: fn_005d6aee(c); return true;
    case 0x5d6af2: fn_005d6af2(c); return true;
    case 0x5d6af9: fn_005d6af9(c); return true;
    case 0x5d6b00: fn_005d6b00(c); return true;
    case 0x5d6b02: fn_005d6b02(c); return true;
    case 0x5d6b10: fn_005d6b10(c); return true;
    case 0x5d6b36: fn_005d6b36(c); return true;
    case 0x5d6b43: fn_005d6b43(c); return true;
    case 0x5d6b47: fn_005d6b47(c); return true;
    case 0x5d6b4e: fn_005d6b4e(c); return true;
    case 0x5d6b55: fn_005d6b55(c); return true;
    case 0x5d6b59: fn_005d6b59(c); return true;
    case 0x5d6b60: fn_005d6b60(c); return true;
    case 0x5d6b68: fn_005d6b68(c); return true;
    case 0x5d6b6f: fn_005d6b6f(c); return true;
    case 0x5d6b80: fn_005d6b80(c); return true;
    case 0x5d6b8f: fn_005d6b8f(c); return true;
    case 0x5d6b95: fn_005d6b95(c); return true;
    case 0x5d6b9f: fn_005d6b9f(c); return true;
    case 0x5d6ba3: fn_005d6ba3(c); return true;
    case 0x5d6ba5: fn_005d6ba5(c); return true;
    case 0x5d6bad: fn_005d6bad(c); return true;
    case 0x5d6bc0: fn_005d6bc0(c); return true;
    case 0x5d6bcf: fn_005d6bcf(c); return true;
    case 0x5d6bd5: fn_005d6bd5(c); return true;
    case 0x5d6bdf: fn_005d6bdf(c); return true;
    case 0x5d6be3: fn_005d6be3(c); return true;
    case 0x5d6be5: fn_005d6be5(c); return true;
    case 0x5d6bf0: fn_005d6bf0(c); return true;
    case 0x5d6c08: fn_005d6c08(c); return true;
    case 0x5d6c0c: fn_005d6c0c(c); return true;
    case 0x5d6c10: fn_005d6c10(c); return true;
    case 0x5d6c16: fn_005d6c16(c); return true;
    case 0x5d6c1f: fn_005d6c1f(c); return true;
    case 0x5d6c26: fn_005d6c26(c); return true;
    case 0x5d6c2d: fn_005d6c2d(c); return true;
    case 0x5d6c3b: fn_005d6c3b(c); return true;
    case 0x5d6c4c: fn_005d6c4c(c); return true;
    case 0x5d6c53: fn_005d6c53(c); return true;
    case 0x5d6c5e: fn_005d6c5e(c); return true;
    case 0x5d6c79: fn_005d6c79(c); return true;
    case 0x5d6c84: fn_005d6c84(c); return true;
    case 0x5d6c8f: fn_005d6c8f(c); return true;
    case 0x5d6c9c: fn_005d6c9c(c); return true;
    case 0x5d6ca1: fn_005d6ca1(c); return true;
    case 0x5d6cb5: fn_005d6cb5(c); return true;
    case 0x5d6cc8: fn_005d6cc8(c); return true;
    case 0x5d6cd3: fn_005d6cd3(c); return true;
    case 0x5d6cde: fn_005d6cde(c); return true;
    case 0x5d6cf0: fn_005d6cf0(c); return true;
    case 0x5d6cfa: fn_005d6cfa(c); return true;
    case 0x5d6d00: fn_005d6d00(c); return true;
    case 0x5d6d06: fn_005d6d06(c); return true;
    case 0x5d6d0b: fn_005d6d0b(c); return true;
    case 0x5d6d12: fn_005d6d12(c); return true;
    case 0x5d6d1b: fn_005d6d1b(c); return true;
    case 0x5d6d20: fn_005d6d20(c); return true;
    case 0x5d6d36: fn_005d6d36(c); return true;
    case 0x5d6d41: fn_005d6d41(c); return true;
    case 0x5d6d48: fn_005d6d48(c); return true;
    case 0x5d6d50: fn_005d6d50(c); return true;
    case 0x5d6d52: fn_005d6d52(c); return true;
    case 0x5d6d5a: fn_005d6d5a(c); return true;
    case 0x5d6d66: fn_005d6d66(c); return true;
    case 0x5d6d6c: fn_005d6d6c(c); return true;
    case 0x5d6d70: fn_005d6d70(c); return true;
    case 0x5d6d74: fn_005d6d74(c); return true;
    case 0x5d6d81: fn_005d6d81(c); return true;
    case 0x5d6d85: fn_005d6d85(c); return true;
    case 0x5d6d8b: fn_005d6d8b(c); return true;
    case 0x5d6d91: fn_005d6d91(c); return true;
    case 0x5d6d99: fn_005d6d99(c); return true;
    case 0x5d6da4: fn_005d6da4(c); return true;
    case 0x5d6dae: fn_005d6dae(c); return true;
    case 0x5d6db9: fn_005d6db9(c); return true;
    case 0x5d6dc5: fn_005d6dc5(c); return true;
    case 0x5d6dc7: fn_005d6dc7(c); return true;
    case 0x5d6dd1: fn_005d6dd1(c); return true;
    case 0x5d6dd5: fn_005d6dd5(c); return true;
    case 0x5d6de4: fn_005d6de4(c); return true;
    case 0x5d6dec: fn_005d6dec(c); return true;
    case 0x5d6df6: fn_005d6df6(c); return true;
    case 0x5d6e02: fn_005d6e02(c); return true;
    case 0x5d6e08: fn_005d6e08(c); return true;
    case 0x5d6e0c: fn_005d6e0c(c); return true;
    case 0x5d6e16: fn_005d6e16(c); return true;
    case 0x5d6e1a: fn_005d6e1a(c); return true;
    case 0x5d6e1c: fn_005d6e1c(c); return true;
    case 0x5d6e24: fn_005d6e24(c); return true;
    case 0x5d6e2b: fn_005d6e2b(c); return true;
    case 0x5d6e32: fn_005d6e32(c); return true;
    case 0x5d6e3e: fn_005d6e3e(c); return true;
    case 0x5d6e44: fn_005d6e44(c); return true;
    case 0x5d6e4e: fn_005d6e4e(c); return true;
    case 0x5d6e52: fn_005d6e52(c); return true;
    case 0x5d6e54: fn_005d6e54(c); return true;
    case 0x5d6e56: fn_005d6e56(c); return true;
    case 0x5d6e5e: fn_005d6e5e(c); return true;
    case 0x5d6e6d: fn_005d6e6d(c); return true;
    case 0x5d6e71: fn_005d6e71(c); return true;
    case 0x5d6e8a: fn_005d6e8a(c); return true;
    case 0x5d6e8e: fn_005d6e8e(c); return true;
    case 0x5d6ea8: fn_005d6ea8(c); return true;
    case 0x5d6ebb: fn_005d6ebb(c); return true;
    case 0x5d6ebf: fn_005d6ebf(c); return true;
    case 0x5d6ecf: fn_005d6ecf(c); return true;
    case 0x5d6ed3: fn_005d6ed3(c); return true;
    case 0x5d6edd: fn_005d6edd(c); return true;
    case 0x5d6ee1: fn_005d6ee1(c); return true;
    case 0x5d6ee9: fn_005d6ee9(c); return true;
    case 0x5d6eed: fn_005d6eed(c); return true;
    case 0x5d6ef1: fn_005d6ef1(c); return true;
    case 0x5d6efb: fn_005d6efb(c); return true;
    case 0x5d6f07: fn_005d6f07(c); return true;
    case 0x5d6f1b: fn_005d6f1b(c); return true;
    case 0x5d6f23: fn_005d6f23(c); return true;
    case 0x5d6f2a: fn_005d6f2a(c); return true;
    default: return false;
    }
}
