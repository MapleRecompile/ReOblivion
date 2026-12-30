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
__attribute__((noinline)) void fn_0072eac2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0072eac2 MOV ECX,dword ptr [ESI + 0x50] */
    c->r[0] = rd32((c->r[3] + 0x50u));  /* 0072eac5 MOV EAX,dword ptr [EBX + 0x50] */
    c->r[2] = rd32(c->r[1]);  /* 0072eac8 MOV EDX,dword ptr [ECX] */
    {   /* 0072eaca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072eacb CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72eaceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72eacbu; recomp_jump(c, 0x72eaceu); return;
}
__attribute__((noinline)) void fn_0072eace(X86 *RECOMP_CTX c) {
    {   /* 0072eace TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72ead0u; recomp_jump(c, 0x72ead9u); return; }  /* 0072ead0 JNE 0x72ead9 */
    c->eip = 0x72ead0u; recomp_jump(c, 0x72ead2u); return;
}
__attribute__((noinline)) void fn_0072ead2(X86 *RECOMP_CTX c) {
    {   /* 0072ead2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072ead3 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072ead5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072ead6 RET 0x4 */
}
__attribute__((noinline)) void fn_0072ead9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0072ead9 MOV EAX,dword ptr [ESI] */
    {   /* 0072eadb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072eadc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072eadd MOV ECX,ESI */
    {   /* 0072eadf XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072eae1 CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x72eae4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72eae1u; recomp_jump(c, 0x72eae4u); return;
}
__attribute__((noinline)) void fn_0072eae4(X86 *RECOMP_CTX c) {
    {   /* 0072eae4 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x72eae7u; recomp_jump(c, 0x72eaf6u); return; }  /* 0072eae7 JA 0x72eaf6 */
    c->eip = 0x72eae7u; recomp_jump(c, 0x72eae9u); return;
}
__attribute__((noinline)) void fn_0072eae9(X86 *RECOMP_CTX c) {
    {   /* 0072eae9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072eaea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0072eaeb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0072eaec MOV AL,0x1 */
    {   /* 0072eaee POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072eaef RET 0x4 */
}
__attribute__((noinline)) void fn_0072eaf2(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0072eaf2 MOV EBX,dword ptr [ESP + 0x14] */
    c->eip = 0x72eaf2u; recomp_jump(c, 0x72eaf6u); return;
}
__attribute__((noinline)) void fn_0072eaf6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0072eaf6 MOV EDX,dword ptr [EBX] */
    {   /* 0072eaf8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0072eaf9 MOV ECX,EBX */
    {   /* 0072eafb CALL dword ptr [EDX + 0x80] */
        uint32_t t_ = rd32((c->r[2] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x72eb01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72eafbu; recomp_jump(c, 0x72eb01u); return;
}
__attribute__((noinline)) void fn_0072eb01(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0072eb01 MOV EBX,EAX */
    c->r[0] = rd32(c->r[6]);  /* 0072eb03 MOV EAX,dword ptr [ESI] */
    c->r[5] = rd32(c->r[3]);  /* 0072eb05 MOV EBP,dword ptr [EBX] */
    {   /* 0072eb07 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072eb08 MOV ECX,ESI */
    {   /* 0072eb0a CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x72eb10u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72eb0au; recomp_jump(c, 0x72eb10u); return;
}
__attribute__((noinline)) void fn_0072eb10(X86 *RECOMP_CTX c) {
    {   /* 0072eb10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0072eb11 MOV ECX,EBX */
    {   /* 0072eb13 CALL dword ptr [EBP + 0x2c] */
        uint32_t t_ = rd32((c->r[5] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72eb16u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72eb13u; recomp_jump(c, 0x72eb16u); return;
}
__attribute__((noinline)) void fn_0072eb16(X86 *RECOMP_CTX c) {
    {   /* 0072eb16 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72eb18u; recomp_jump(c, 0x72eb30u); return; }  /* 0072eb18 JE 0x72eb30 */
    c->eip = 0x72eb18u; recomp_jump(c, 0x72eb1au); return;
}
__attribute__((noinline)) void fn_0072eb1a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0072eb1a MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0072eb1c MOV ECX,ESI */
    {   /* 0072eb1e INC EDI */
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
    {   /* 0072eb1f CALL dword ptr [EDX + 0x74] */
        uint32_t t_ = rd32((c->r[2] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x72eb22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72eb1fu; recomp_jump(c, 0x72eb22u); return;
}
__attribute__((noinline)) void fn_0072eb22(X86 *RECOMP_CTX c) {
    {   /* 0072eb22 CMP DI,AX */
        uint32_t a_ = (uint16_t)c->r[7], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x72eb25u; recomp_jump(c, 0x72eaf2u); return; }  /* 0072eb25 JB 0x72eaf2 */
    c->eip = 0x72eb25u; recomp_jump(c, 0x72eb27u); return;
}
__attribute__((noinline)) void fn_0072eb27(X86 *RECOMP_CTX c) {
    {   /* 0072eb27 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072eb28 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0072eb29 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0072eb2a MOV AL,0x1 */
    {   /* 0072eb2c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072eb2d RET 0x4 */
}
__attribute__((noinline)) void fn_0072eb30(X86 *RECOMP_CTX c) {
    {   /* 0072eb30 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072eb31 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0072eb32 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072eb33 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072eb35 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072eb36 RET 0x4 */
}
__attribute__((noinline)) void fn_0072eb40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x50u));  /* 0072eb40 MOV EAX,dword ptr [ECX + 0x50] */
    {   /* 0072eb43 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72eb45u; recomp_jump(c, 0x72eb4cu); return; }  /* 0072eb45 JE 0x72eb4c */
    c->eip = 0x72eb45u; recomp_jump(c, 0x72eb47u); return;
}
__attribute__((noinline)) void fn_0072eb47(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[0] + 0x8u))) & 0xffffu);  /* 0072eb47 MOV AX,word ptr [EAX + 0x8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072eb4b RET */
}
__attribute__((noinline)) void fn_0072eb4c(X86 *RECOMP_CTX c) {
    {   /* 0072eb4c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072eb4e RET */
}
__attribute__((noinline)) void fn_0072eb50(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x50u));  /* 0072eb50 MOV ECX,dword ptr [ECX + 0x50] */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x4u)));  /* 0072eb53 MOVZX EAX,word ptr [ESP + 0x4] */
    {   /* 0072eb58 CMP EAX,dword ptr [ECX + 0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[1] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x72eb5bu; recomp_jump(c, 0x72eb6eu); return; }  /* 0072eb5b JAE 0x72eb6e */
    c->eip = 0x72eb5bu; recomp_jump(c, 0x72eb5du); return;
}
__attribute__((noinline)) void fn_0072eb5d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x10u));  /* 0072eb5d MOV ECX,dword ptr [ECX + 0x10] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0072eb60 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[1] = (c->r[1] + c->r[0] * 4u);  /* 0072eb63 LEA ECX,dword ptr [ECX + EAX*0x4] */
    {   /* 0072eb66 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x72eb6bu);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x72eb66u; recomp_jump(c, 0x72eb6bu); return;
}
__attribute__((noinline)) void fn_0072eb6b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072eb6b RET 0x4 */
}
__attribute__((noinline)) void fn_0072eb6e(X86 *RECOMP_CTX c) {
    {   /* 0072eb6e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072eb70 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x72eb75u);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x72eb70u; recomp_jump(c, 0x72eb75u); return;
}
__attribute__((noinline)) void fn_0072eb75(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072eb75 RET 0x4 */
}
__attribute__((noinline)) void fn_0072eb80(X86 *RECOMP_CTX c) {
    {   /* 0072eb80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0072eb81 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0072eb85 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072eb87 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0072eb88 MOV EDI,ECX */
    if (!c->eflags_zf) { c->eip = 0x72eb8au; recomp_jump(c, 0x72eb97u); return; }  /* 0072eb8a JNE 0x72eb97 */
    c->eip = 0x72eb8au; recomp_jump(c, 0x72eb8cu); return;
}
__attribute__((noinline)) void fn_0072eb8c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(0xa3dddcu)) & 0xffffu);  /* 0072eb8c MOV AX,word ptr [0xa3dddc] */
    {   /* 0072eb92 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072eb93 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072eb94 RET 0x4 */
}
__attribute__((noinline)) void fn_0072eb97(X86 *RECOMP_CTX c) {
    {   /* 0072eb97 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072eb98 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[3];  /* 0072eb9a LEA EBX,dword ptr [EBX] */
    c->eip = 0x72eb9au; recomp_jump(c, 0x72eba0u); return;
}
__attribute__((noinline)) void fn_0072eba0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x50u));  /* 0072eba0 MOV ECX,dword ptr [EDI + 0x50] */
    {   /* 0072eba3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72eba5u; recomp_jump(c, 0x72ebacu); return; }  /* 0072eba5 JE 0x72ebac */
    c->eip = 0x72eba5u; recomp_jump(c, 0x72eba7u); return;
}
__attribute__((noinline)) void fn_0072eba7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0072eba7 MOV EDX,dword ptr [ECX + 0x8] */
    c->eip = 0x72ebaau; recomp_jump(c, 0x72ebaeu); return;  /* 0072ebaa JMP 0x72ebae */
}
__attribute__((noinline)) void fn_0072ebac(X86 *RECOMP_CTX c) {
    {   /* 0072ebac XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x72ebacu; recomp_jump(c, 0x72ebaeu); return;
}
__attribute__((noinline)) void fn_0072ebae(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 0072ebae MOVZX EAX,SI */
    {   /* 0072ebb1 CMP EAX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x72ebb3u; recomp_jump(c, 0x72ebe6u); return; }  /* 0072ebb3 JAE 0x72ebe6 */
    c->eip = 0x72ebb3u; recomp_jump(c, 0x72ebb5u); return;
}
__attribute__((noinline)) void fn_0072ebb5(X86 *RECOMP_CTX c) {
    {   /* 0072ebb5 CMP EAX,dword ptr [ECX + 0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[1] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x72ebb8u; recomp_jump(c, 0x72ebc5u); return; }  /* 0072ebb8 JAE 0x72ebc5 */
    c->eip = 0x72ebb8u; recomp_jump(c, 0x72ebbau); return;
}
__attribute__((noinline)) void fn_0072ebba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x10u));  /* 0072ebba MOV ECX,dword ptr [ECX + 0x10] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0072ebbd LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[1] = (c->r[1] + c->r[0] * 4u);  /* 0072ebc0 LEA ECX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x72ebc3u; recomp_jump(c, 0x72ebc7u); return;  /* 0072ebc3 JMP 0x72ebc7 */
}
__attribute__((noinline)) void fn_0072ebc5(X86 *RECOMP_CTX c) {
    {   /* 0072ebc5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x72ebc5u; recomp_jump(c, 0x72ebc7u); return;
}
__attribute__((noinline)) void fn_0072ebc7(X86 *RECOMP_CTX c) {
    {   /* 0072ebc7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ebc8 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x72ebcdu);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x72ebc8u; recomp_jump(c, 0x72ebcdu); return;
}
__attribute__((noinline)) void fn_0072ebcd(X86 *RECOMP_CTX c) {
    {   /* 0072ebcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ebce CALL 0x7718b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72ebd3u);
        recomp_call(c, 0x7718b0u);
    }
    c->eip = 0x72ebceu; recomp_jump(c, 0x72ebd3u); return;
}
__attribute__((noinline)) void fn_0072ebd3(X86 *RECOMP_CTX c) {
    {   /* 0072ebd3 ADD ESP,0x8 */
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
    {   /* 0072ebd6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72ebd8u; recomp_jump(c, 0x72ebddu); return; }  /* 0072ebd8 JE 0x72ebdd */
    c->eip = 0x72ebd8u; recomp_jump(c, 0x72ebdau); return;
}
__attribute__((noinline)) void fn_0072ebda(X86 *RECOMP_CTX c) {
    {   /* 0072ebda INC ESI */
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
    c->eip = 0x72ebdbu; recomp_jump(c, 0x72eba0u); return;  /* 0072ebdb JMP 0x72eba0 */
}
__attribute__((noinline)) void fn_0072ebdd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[6]) & 0xffffu);  /* 0072ebdd MOV AX,SI */
    {   /* 0072ebe0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072ebe1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072ebe2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072ebe3 RET 0x4 */
}
__attribute__((noinline)) void fn_0072ebe6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(0xa3dddcu)) & 0xffffu);  /* 0072ebe6 MOV AX,word ptr [0xa3dddc] */
    {   /* 0072ebec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072ebed POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072ebee POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072ebef RET 0x4 */
}
__attribute__((noinline)) void fn_0072ec00(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x4u)));  /* 0072ec00 MOVZX EAX,word ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x54u));  /* 0072ec05 MOV ECX,dword ptr [ECX + 0x54] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0072ec08 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072ec0b RET 0x4 */
}
__attribute__((noinline)) void fn_0072ec10(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x8u)));  /* 0072ec10 MOVZX EAX,word ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[1] + 0x54u));  /* 0072ec15 MOV ECX,dword ptr [ECX + 0x54] */
    {   /* 0072ec18 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0072ec19 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0072ec1d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + c->r[0] * 4u));  /* 0072ec1e MOV ESI,dword ptr [ECX + EAX*0x4] */
    {   /* 0072ec21 CMP ESI,EBX */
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
    {   /* 0072ec23 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[1] + c->r[0] * 4u);  /* 0072ec24 LEA EDI,dword ptr [ECX + EAX*0x4] */
    if (c->eflags_zf) { c->eip = 0x72ec27u; recomp_jump(c, 0x72ec57u); return; }  /* 0072ec27 JE 0x72ec57 */
    c->eip = 0x72ec27u; recomp_jump(c, 0x72ec29u); return;
}
__attribute__((noinline)) void fn_0072ec29(X86 *RECOMP_CTX c) {
    {   /* 0072ec29 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72ec2bu; recomp_jump(c, 0x72ec47u); return; }  /* 0072ec2b JE 0x72ec47 */
    c->eip = 0x72ec2bu; recomp_jump(c, 0x72ec2du); return;
}
__attribute__((noinline)) void fn_0072ec2d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0072ec2d LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0072ec30 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ec31 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x72ec37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ec31u; recomp_jump(c, 0x72ec37u); return;
}
__attribute__((noinline)) void fn_0072ec37(X86 *RECOMP_CTX c) {
    {   /* 0072ec37 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72ec39u; recomp_jump(c, 0x72ec47u); return; }  /* 0072ec39 JNE 0x72ec47 */
    c->eip = 0x72ec39u; recomp_jump(c, 0x72ec3bu); return;
}
__attribute__((noinline)) void fn_0072ec3b(X86 *RECOMP_CTX c) {
    {   /* 0072ec3b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72ec3du; recomp_jump(c, 0x72ec47u); return; }  /* 0072ec3d JE 0x72ec47 */
    c->eip = 0x72ec3du; recomp_jump(c, 0x72ec3fu); return;
}
__attribute__((noinline)) void fn_0072ec3f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0072ec3f MOV EAX,dword ptr [ESI] */
    {   /* 0072ec41 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072ec43 MOV ECX,ESI */
    {   /* 0072ec45 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x72ec47u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ec45u; recomp_jump(c, 0x72ec47u); return;
}
__attribute__((noinline)) void fn_0072ec47(X86 *RECOMP_CTX c) {
    {   /* 0072ec47 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0072ec49 MOV dword ptr [EDI],EBX */
    if (c->eflags_zf) { c->eip = 0x72ec4bu; recomp_jump(c, 0x72ec57u); return; }  /* 0072ec4b JE 0x72ec57 */
    c->eip = 0x72ec4bu; recomp_jump(c, 0x72ec4du); return;
}
__attribute__((noinline)) void fn_0072ec4d(X86 *RECOMP_CTX c) {
    {   /* 0072ec4d ADD EBX,0x4 */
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
    {   /* 0072ec50 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ec51 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x72ec57u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ec51u; recomp_jump(c, 0x72ec57u); return;
}
__attribute__((noinline)) void fn_0072ec57(X86 *RECOMP_CTX c) {
    {   /* 0072ec57 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072ec58 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072ec59 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0072ec5a RET 0x8 */
}
__attribute__((noinline)) void fn_0072ec60(X86 *RECOMP_CTX c) {
    {   /* 0072ec60 SUB ESP,0x10 */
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
    {   /* 0072ec63 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ec64 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ec65 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072ec66 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0072ec68 MOV EAX,dword ptr [ESI] */
    {   /* 0072ec6a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ec6b CALL dword ptr [EAX + 0xa4] */
        uint32_t t_ = rd32((c->r[0] + 0xa4u));
        c->r[4] -= 4; wr32(c->r[4], 0x72ec71u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ec6bu; recomp_jump(c, 0x72ec71u); return;
}
__attribute__((noinline)) void fn_0072ec71(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 0072ec71 MOV EDX,dword ptr [ESI + 0x30] */
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0072ec74 MOV ECX,dword ptr [ESI + 0x50] */
    c->r[5] = rd32((c->r[1] + 0x8u));  /* 0072ec77 MOV EBP,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0072ec7a MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[2] + 0x208u));  /* 0072ec7e MOV EAX,dword ptr [EDX + 0x208] */
    c->r[3] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 0072ec84 MOVZX EBX,word ptr [EAX + 0x8] */
    {   /* 0072ec88 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072ec8a TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0072ec8c MOV dword ptr [ESP + 0x1c],EBX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72ec90u; recomp_jump(c, 0x72ed23u); return; }  /* 0072ec90 JBE 0x72ed23 */
    c->eip = 0x72ec90u; recomp_jump(c, 0x72ec96u); return;
}
__attribute__((noinline)) void fn_0072ec96(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0072ec96 MOV EDX,dword ptr [ESI] */
    {   /* 0072ec98 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072ec99 MOV ECX,ESI */
    {   /* 0072ec9b CALL dword ptr [EDX + 0x80] */
        uint32_t t_ = rd32((c->r[2] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x72eca1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ec9bu; recomp_jump(c, 0x72eca1u); return;
}
__attribute__((noinline)) void fn_0072eca1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0072eca1 FLD float ptr [0xa60f94] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x4au)));  /* 0072eca7 MOVZX ECX,word ptr [ESI + 0x4a] */
    {   /* 0072ecab CMP EDI,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x72ecadu; recomp_jump(c, 0x72ecb7u); return; }  /* 0072ecad JAE 0x72ecb7 */
    c->eip = 0x72ecadu; recomp_jump(c, 0x72ecafu); return;
}
__attribute__((noinline)) void fn_0072ecaf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x44u));  /* 0072ecaf MOV EDX,dword ptr [ESI + 0x44] */
    fdrop(c);  /* 0072ecb2 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[2] + c->r[7] * 4u)));  /* 0072ecb4 FLD float ptr [EDX + EDI*0x4] */
    c->eip = 0x72ecb4u; recomp_jump(c, 0x72ecb7u); return;
}
__attribute__((noinline)) void fn_0072ecb7(X86 *RECOMP_CTX c) {
    {   /* 0072ecb7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072ecb9 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { c->eip = 0x72ecbdu; recomp_jump(c, 0x72ece0u); return; }  /* 0072ecbd JNE 0x72ece0 */
    c->eip = 0x72ecbdu; recomp_jump(c, 0x72ecbfu); return;
}
__attribute__((noinline)) void fn_0072ecbf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0072ecbf MOV ECX,dword ptr [ESI + 0x50] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x14u))) & 0xffu);  /* 0072ecc2 MOV DL,byte ptr [ECX + 0x14] */
    {   /* 0072ecc5 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72ecc7u; recomp_jump(c, 0x72ece0u); return; }  /* 0072ecc7 JE 0x72ece0 */
    c->eip = 0x72ecc7u; recomp_jump(c, 0x72ecc9u); return;
}
__attribute__((noinline)) void fn_0072ecc9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x59u))) & 0xffu);  /* 0072ecc9 MOV AL,byte ptr [ESI + 0x59] */
    {   /* 0072eccc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72ecceu; recomp_jump(c, 0x72ecd6u); return; }  /* 0072ecce JE 0x72ecd6 */
    c->eip = 0x72ecceu; recomp_jump(c, 0x72ecd0u); return;
}
__attribute__((noinline)) void fn_0072ecd0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0072ecd0 MOV dword ptr [ESP + 0x10],EDI */
    c->eip = 0x72ecd4u; recomp_jump(c, 0x72ecfcu); return;  /* 0072ecd4 JMP 0x72ecfc */
}
__attribute__((noinline)) void fn_0072ecd6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0072ecd6 MOV dword ptr [ESP + 0x10],0x3f800000 */
    c->eip = 0x72ecdeu; recomp_jump(c, 0x72ecfcu); return;  /* 0072ecde JMP 0x72ecfc */
}
__attribute__((noinline)) void fn_0072ece0(X86 *RECOMP_CTX c) {
    {   /* 0072ece0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72ece2u; recomp_jump(c, 0x72ed1au); return; }  /* 0072ece2 JE 0x72ed1a */
    c->eip = 0x72ece2u; recomp_jump(c, 0x72ece4u); return;
}
__attribute__((noinline)) void fn_0072ece4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0072ece4 MOV EDX,dword ptr [EAX] */
    c->r[1] = (c->r[4] + 0x10u);  /* 0072ece6 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0072ecea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0072eceb MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0072ecee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 0072ecef MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 0072ecf2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0072ecf3 MOV ECX,EAX */
    {   /* 0072ecf5 CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72ecf8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ecf5u; recomp_jump(c, 0x72ecf8u); return;
}
__attribute__((noinline)) void fn_0072ecf8(X86 *RECOMP_CTX c) {
    {   /* 0072ecf8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72ecfau; recomp_jump(c, 0x72ed1au); return; }  /* 0072ecfa JE 0x72ed1a */
    c->eip = 0x72ecfau; recomp_jump(c, 0x72ecfcu); return;
}
__attribute__((noinline)) void fn_0072ecfc(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x4au)));  /* 0072ecfc MOVZX EAX,word ptr [ESI + 0x4a] */
    {   /* 0072ed00 CMP EDI,EAX */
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
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0072ed02 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0072ed06 MOV dword ptr [ESP + 0x18],EDX */
    if (!c->eflags_cf) { c->eip = 0x72ed0au; recomp_jump(c, 0x72ed1au); return; }  /* 0072ed0a JAE 0x72ed1a */
    c->eip = 0x72ed0au; recomp_jump(c, 0x72ed0cu); return;
}
__attribute__((noinline)) void fn_0072ed0c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0072ed0c LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0072ed10 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ed11 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0072ed12 LEA ECX,dword ptr [ESI + 0x40] */
    {   /* 0072ed15 CALL 0x4c1b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x72ed1au);
        recomp_call(c, 0x4c1b90u);
    }
    c->eip = 0x72ed15u; recomp_jump(c, 0x72ed1au); return;
}
__attribute__((noinline)) void fn_0072ed1a(X86 *RECOMP_CTX c) {
    {   /* 0072ed1a INC EDI */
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
    {   /* 0072ed1b CMP EDI,EBP */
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
    if (c->eflags_cf) { c->eip = 0x72ed1du; recomp_jump(c, 0x72ec96u); return; }  /* 0072ed1d JB 0x72ec96 */
    c->eip = 0x72ed1du; recomp_jump(c, 0x72ed23u); return;
}
__attribute__((noinline)) void fn_0072ed23(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x59u))) & 0xffu);  /* 0072ed23 MOV AL,byte ptr [ESI + 0x59] */
    {   /* 0072ed26 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72ed28u; recomp_jump(c, 0x72ed44u); return; }  /* 0072ed28 JNE 0x72ed44 */
    c->eip = 0x72ed28u; recomp_jump(c, 0x72ed2au); return;
}
__attribute__((noinline)) void fn_0072ed2a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0072ed2a MOV EDI,dword ptr [ESP + 0x14] */
    c->r[1] = (c->r[3] + c->r[3] * 2u);  /* 0072ed2e LEA ECX,dword ptr [EBX + EBX*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 0072ed31 SHL ECX,0x2 */
    c->r[2] = c->r[1];  /* 0072ed34 MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0072ed36 SHR ECX,0x2 */
    {   /* 0072ed39 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 0072ed3b STOSD.REP */
    c->r[1] = c->r[2];  /* 0072ed3d MOV ECX,EDX */
    {   /* 0072ed3f AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 0072ed42 STOSB.REP */
    c->eip = 0x72ed42u; recomp_jump(c, 0x72ed44u); return;
}
__attribute__((noinline)) void fn_0072ed44(X86 *RECOMP_CTX c) {
    {   /* 0072ed44 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072ed46 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72ed48u; recomp_jump(c, 0x72eda9u); return; }  /* 0072ed48 JBE 0x72eda9 */
    c->eip = 0x72ed48u; recomp_jump(c, 0x72ed4au); return;
}
__attribute__((noinline)) void fn_0072ed4a(X86 *RECOMP_CTX c) {
    {   /* 0072ed4a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 0072ed4c LEA ESP,dword ptr [ESP] */
    c->eip = 0x72ed4cu; recomp_jump(c, 0x72ed50u); return;
}
__attribute__((noinline)) void fn_0072ed50(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x4au)));  /* 0072ed50 MOVZX EAX,word ptr [ESI + 0x4a] */
    {   /* 0072ed54 CMP EDI,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x72ed56u; recomp_jump(c, 0x72eda1u); return; }  /* 0072ed56 JAE 0x72eda1 */
    c->eip = 0x72ed56u; recomp_jump(c, 0x72ed58u); return;
}
__attribute__((noinline)) void fn_0072ed58(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0072ed58 MOV ECX,dword ptr [ESI + 0x44] */
    fpush(c, (double)rdf32((c->r[1] + c->r[7] * 4u)));  /* 0072ed5b FLD float ptr [ECX + EDI*0x4] */
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 0072ed5e FST float ptr [ESP + 0x10] */
    {   /* 0072ed62 FCOMP float ptr [0x9ebf1c] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ebf1cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0072ed68 FNSTSW AX */
    {   /* 0072ed6a TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72ed6du; recomp_jump(c, 0x72ed80u); return; }  /* 0072ed6d JE 0x72ed80 */
    c->eip = 0x72ed6du; recomp_jump(c, 0x72ed6fu); return;
}
__attribute__((noinline)) void fn_0072ed6f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0072ed6f FLD float ptr [ESP + 0x10] */
    {   /* 0072ed73 FCOMP float ptr [0xa3e474] */
        fcom(c, ST(c, 0), (double)rdf32(0xa3e474u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0072ed79 FNSTSW AX */
    {   /* 0072ed7b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x72ed7eu; recomp_jump(c, 0x72eda1u); return; }  /* 0072ed7e JP 0x72eda1 */
    c->eip = 0x72ed7eu; recomp_jump(c, 0x72ed80u); return;
}
__attribute__((noinline)) void fn_0072ed80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 0072ed80 MOV EAX,dword ptr [ESI + 0x50] */
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0072ed83 MOV ECX,dword ptr [EAX + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0072ed86 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0072ed8a MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0072ed8e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[1] + c->r[3]));  /* 0072ed8f MOV EDX,dword ptr [ECX + EBX*0x1] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0072ed92 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0072ed96 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ed97 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ed98 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ed99 CALL 0x744be0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72ed9eu);
        recomp_call(c, 0x744be0u);
    }
    c->eip = 0x72ed99u; recomp_jump(c, 0x72ed9eu); return;
}
__attribute__((noinline)) void fn_0072ed9e(X86 *RECOMP_CTX c) {
    {   /* 0072ed9e ADD ESP,0x10 */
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
    c->eip = 0x72ed9eu; recomp_jump(c, 0x72eda1u); return;
}
__attribute__((noinline)) void fn_0072eda1(X86 *RECOMP_CTX c) {
    {   /* 0072eda1 INC EDI */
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
    {   /* 0072eda2 ADD EBX,0xc */
        uint32_t a_ = c->r[3], b_ = 0xcu;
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
    {   /* 0072eda5 CMP EDI,EBP */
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
    if (c->eflags_cf) { c->eip = 0x72eda7u; recomp_jump(c, 0x72ed50u); return; }  /* 0072eda7 JB 0x72ed50 */
    c->eip = 0x72eda7u; recomp_jump(c, 0x72eda9u); return;
}
__attribute__((noinline)) void fn_0072eda9(X86 *RECOMP_CTX c) {
    {   /* 0072eda9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072edaa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072edab POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0072edac POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0072edad ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072edb0 RET 0x4 */
}
__attribute__((noinline)) void fn_0072edc0(X86 *RECOMP_CTX c) {
    {   /* 0072edc0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072edc1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0072edc3 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0072edc6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72edc8u; recomp_jump(c, 0x72ee01u); return; }  /* 0072edc8 JE 0x72ee01 */
    c->eip = 0x72edc8u; recomp_jump(c, 0x72edcau); return;
}
__attribute__((noinline)) void fn_0072edca(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x58u))) & 0xffu);  /* 0072edca MOV AL,byte ptr [ESI + 0x58] */
    {   /* 0072edcd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72edcfu; recomp_jump(c, 0x72ee01u); return; }  /* 0072edcf JE 0x72ee01 */
    c->eip = 0x72edcfu; recomp_jump(c, 0x72edd1u); return;
}
__attribute__((noinline)) void fn_0072edd1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 0072edd1 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 0072edd4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072edd5 CALL 0x72ec60 */
        c->r[4] -= 4; wr32(c->r[4], 0x72eddau);
        recomp_call(c, 0x72ec60u);
    }
    c->eip = 0x72edd5u; recomp_jump(c, 0x72eddau); return;
}
__attribute__((noinline)) void fn_0072edda(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0072edda MOV ECX,dword ptr [ESI + 0x30] */
    c->r[1] = rd32((c->r[1] + 0x208u));  /* 0072eddd MOV ECX,dword ptr [ECX + 0x208] */
    c->r[0] = 0x1u;  /* 0072ede3 MOV EAX,0x1 */
    {   /* 0072ede8 OR word ptr [ECX + 0x2e],AX */
        uint32_t ad_ = (c->r[1] + 0x2eu);
        uint32_t r_ = (rd16(ad_) | (uint16_t)c->r[0]) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072edec TEST byte ptr [ESI + 0x3c],AL */
        uint32_t r_ = (rd8((c->r[6] + 0x3cu)) & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72edefu; recomp_jump(c, 0x72edfdu); return; }  /* 0072edef JE 0x72edfd */
    c->eip = 0x72edefu; recomp_jump(c, 0x72edf1u); return;
}
__attribute__((noinline)) void fn_0072edf1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x20u));  /* 0072edf1 MOV EAX,dword ptr [ECX + 0x20] */
    {   /* 0072edf4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72edf6u; recomp_jump(c, 0x72edfdu); return; }  /* 0072edf6 JE 0x72edfd */
    c->eip = 0x72edf6u; recomp_jump(c, 0x72edf8u); return;
}
__attribute__((noinline)) void fn_0072edf8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0072edf8 MOV EDX,dword ptr [ECX] */
    {   /* 0072edfa CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x72edfdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72edfau; recomp_jump(c, 0x72edfdu); return;
}
__attribute__((noinline)) void fn_0072edfd(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x58u), (uint8_t)(0x0u));  /* 0072edfd MOV byte ptr [ESI + 0x58],0x0 */
    c->eip = 0x72edfdu; recomp_jump(c, 0x72ee01u); return;
}
__attribute__((noinline)) void fn_0072ee01(X86 *RECOMP_CTX c) {
    {   /* 0072ee01 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072ee02 RET */
}
__attribute__((noinline)) void fn_0072ee10(X86 *RECOMP_CTX c) {
    {   /* 0072ee10 SUB ESP,0xc */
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
    {   /* 0072ee13 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0072ee14 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0072ee18 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ee19 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0072ee1a MOV EDI,ECX */
    {   /* 0072ee1c CALL 0x72a280 */
        c->r[4] -= 4; wr32(c->r[4], 0x72ee21u);
        recomp_call(c, 0x72a280u);
    }
    c->eip = 0x72ee1cu; recomp_jump(c, 0x72ee21u); return;
}
__attribute__((noinline)) void fn_0072ee21(X86 *RECOMP_CTX c) {
    {   /* 0072ee21 CMP dword ptr [ESI + 0xd8],0xa000102 */
        uint32_t ad_ = (c->r[6] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa000102u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x72ee2bu; recomp_jump(c, 0x72ee42u); return; }  /* 0072ee2b JAE 0x72ee42 */
    c->eip = 0x72ee2bu; recomp_jump(c, 0x72ee2du); return;
}
__attribute__((noinline)) void fn_0072ee2d(X86 *RECOMP_CTX c) {
    {   /* 0072ee2d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x25au))) & 0xffffu);  /* 0072ee2f MOV AX,word ptr [ESI + 0x25a] */
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0072ee36 SHR EAX,0x5 */
    {   /* 0072ee39 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[7] + 0x3cu), (uint16_t)((uint16_t)c->r[0]));  /* 0072ee3c MOV word ptr [EDI + 0x3c],AX */
    c->eip = 0x72ee40u; recomp_jump(c, 0x72ee64u); return;  /* 0072ee40 JMP 0x72ee64 */
}
__attribute__((noinline)) void fn_0072ee42(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0072ee42 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0072ee48 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0072ee4a LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0072ee4e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ee4f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[7] + 0x3cu);  /* 0072ee51 LEA EDX,dword ptr [EDI + 0x3c] */
    {   /* 0072ee54 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ee55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x2u));  /* 0072ee56 MOV dword ptr [ESP + 0x2c],0x2 */
    {   /* 0072ee5e CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x72ee61u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ee5eu; recomp_jump(c, 0x72ee61u); return;
}
__attribute__((noinline)) void fn_0072ee61(X86 *RECOMP_CTX c) {
    {   /* 0072ee61 ADD ESP,0x14 */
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
    c->eip = 0x72ee61u; recomp_jump(c, 0x72ee64u); return;
}
__attribute__((noinline)) void fn_0072ee64(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0072ee64 MOV ECX,ESI */
    {   /* 0072ee66 CALL 0x70e430 */
        c->r[4] -= 4; wr32(c->r[4], 0x72ee6bu);
        recomp_call(c, 0x70e430u);
    }
    c->eip = 0x72ee66u; recomp_jump(c, 0x72ee6bu); return;
}
__attribute__((noinline)) void fn_0072ee6b(X86 *RECOMP_CTX c) {
    {   /* 0072ee6b CMP dword ptr [ESI + 0xd8],0x4000002 */
        uint32_t ad_ = (c->r[6] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x4000002u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x72ee75u; recomp_jump(c, 0x72eea6u); return; }  /* 0072ee75 JB 0x72eea6 */
    c->eip = 0x72ee75u; recomp_jump(c, 0x72ee77u); return;
}
__attribute__((noinline)) void fn_0072ee77(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0072ee77 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0072ee7d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0072ee7f LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0072ee83 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ee84 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0072ee86 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0072ee8a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ee8b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 0072ee8c MOV dword ptr [ESP + 0x1c],0x1 */
    {   /* 0072ee94 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x72ee97u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ee94u; recomp_jump(c, 0x72ee97u); return;
}
__attribute__((noinline)) void fn_0072ee97(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 0072ee97 MOV AL,byte ptr [ESP + 0x2c] */
    {   /* 0072ee9b ADD ESP,0x14 */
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
    {   /* 0072ee9e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0072eea0 SETNE AL */
    wr8((c->r[7] + 0x5au), (uint8_t)((uint8_t)c->r[0]));  /* 0072eea3 MOV byte ptr [EDI + 0x5a],AL */
    c->eip = 0x72eea3u; recomp_jump(c, 0x72eea6u); return;
}
__attribute__((noinline)) void fn_0072eea6(X86 *RECOMP_CTX c) {
    {   /* 0072eea6 CMP dword ptr [ESI + 0xd8],0xa010068 */
        uint32_t ad_ = (c->r[6] + 0xd8u);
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
    if (c->eflags_cf) { c->eip = 0x72eeb0u; recomp_jump(c, 0x72eeb9u); return; }  /* 0072eeb0 JB 0x72eeb9 */
    c->eip = 0x72eeb0u; recomp_jump(c, 0x72eeb2u); return;
}
__attribute__((noinline)) void fn_0072eeb2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0072eeb2 MOV ECX,ESI */
    {   /* 0072eeb4 CALL 0x70e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72eeb9u);
        recomp_call(c, 0x70e4f0u);
    }
    c->eip = 0x72eeb4u; recomp_jump(c, 0x72eeb9u); return;
}
__attribute__((noinline)) void fn_0072eeb9(X86 *RECOMP_CTX c) {
    {   /* 0072eeb9 CMP dword ptr [ESI + 0x4],0xa */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (c->eflags_cf) { c->eip = 0x72eebdu; recomp_jump(c, 0x72ef4cu); return; }  /* 0072eebd JB 0x72ef4c */
    c->eip = 0x72eebdu; recomp_jump(c, 0x72eec3u); return;
}
__attribute__((noinline)) void fn_0072eec3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0072eec3 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0072eec9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072eeca PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072eecb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0072eecd LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0072eed1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072eed2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 0072eed4 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0072eed8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072eed9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 0072eeda MOV dword ptr [ESP + 0x24],0x4 */
    {   /* 0072eee2 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x72eee5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72eee2u; recomp_jump(c, 0x72eee5u); return;
}
__attribute__((noinline)) void fn_0072eee5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0072eee5 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0072eee9 ADD ESP,0x14 */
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
    c->r[5] = (c->r[7] + 0x40u);  /* 0072eeec LEA EBP,dword ptr [EDI + 0x40] */
    {   /* 0072eeef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0072eef0 MOV ECX,EBP */
    {   /* 0072eef2 CALL 0x4c19c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72eef7u);
        recomp_call(c, 0x4c19c0u);
    }
    c->eip = 0x72eef2u; recomp_jump(c, 0x72eef7u); return;
}
__attribute__((noinline)) void fn_0072eef7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0072eef7 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0072eefb XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072eefd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72eeffu; recomp_jump(c, 0x72ef4au); return; }  /* 0072eeff JBE 0x72ef4a */
    c->eip = 0x72eeffu; recomp_jump(c, 0x72ef01u); return;
}
__attribute__((noinline)) void fn_0072ef01(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0072ef01 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0072ef07 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0072ef09 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0072ef0d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ef0e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0072ef10 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0072ef14 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ef15 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 0072ef16 MOV dword ptr [ESP + 0x24],0x4 */
    {   /* 0072ef1e CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x72ef21u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ef1eu; recomp_jump(c, 0x72ef21u); return;
}
__attribute__((noinline)) void fn_0072ef21(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[7] + 0x4au)));  /* 0072ef21 MOVZX ECX,word ptr [EDI + 0x4a] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0072ef25 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0072ef29 ADD ESP,0x14 */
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
    {   /* 0072ef2c CMP EBX,ECX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0072ef2e MOV dword ptr [ESP + 0x18],EAX */
    if (!c->eflags_cf) { c->eip = 0x72ef32u; recomp_jump(c, 0x72ef41u); return; }  /* 0072ef32 JAE 0x72ef41 */
    c->eip = 0x72ef32u; recomp_jump(c, 0x72ef34u); return;
}
__attribute__((noinline)) void fn_0072ef34(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 0072ef34 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0072ef38 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ef39 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0072ef3a MOV ECX,EBP */
    {   /* 0072ef3c CALL 0x4c1b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x72ef41u);
        recomp_call(c, 0x4c1b90u);
    }
    c->eip = 0x72ef3cu; recomp_jump(c, 0x72ef41u); return;
}
__attribute__((noinline)) void fn_0072ef41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0072ef41 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0072ef45 INC EBX */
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
    {   /* 0072ef46 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x72ef48u; recomp_jump(c, 0x72ef01u); return; }  /* 0072ef48 JB 0x72ef01 */
    c->eip = 0x72ef48u; recomp_jump(c, 0x72ef4au); return;
}
__attribute__((noinline)) void fn_0072ef4a(X86 *RECOMP_CTX c) {
    {   /* 0072ef4a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0072ef4b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x72ef4bu; recomp_jump(c, 0x72ef4cu); return;
}
__attribute__((noinline)) void fn_0072ef4c(X86 *RECOMP_CTX c) {
    {   /* 0072ef4c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072ef4d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072ef4e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072ef51 RET 0x4 */
}
__attribute__((noinline)) void fn_0072ef60(X86 *RECOMP_CTX c) {
    {   /* 0072ef60 SUB ESP,0xc */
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
    {   /* 0072ef63 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ef64 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ef65 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0072ef66 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 0072ef6a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ef6b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0072ef6c MOV EDI,ECX */
    {   /* 0072ef6e CALL 0x72a260 */
        c->r[4] -= 4; wr32(c->r[4], 0x72ef73u);
        recomp_call(c, 0x72a260u);
    }
    c->eip = 0x72ef6eu; recomp_jump(c, 0x72ef73u); return;
}
__attribute__((noinline)) void fn_0072ef73(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0072ef73 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0072ef79 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0072ef7b LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0072ef7f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ef80 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[7] + 0x3cu);  /* 0072ef82 LEA EDX,dword ptr [EDI + 0x3c] */
    {   /* 0072ef85 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ef86 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x2u));  /* 0072ef87 MOV dword ptr [ESP + 0x28],0x2 */
    {   /* 0072ef8f CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x72ef92u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ef8fu; recomp_jump(c, 0x72ef92u); return;
}
__attribute__((noinline)) void fn_0072ef92(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x50u));  /* 0072ef92 MOV ECX,dword ptr [EDI + 0x50] */
    c->r[0] = rd32(c->r[6]);  /* 0072ef95 MOV EAX,dword ptr [ESI] */
    {   /* 0072ef97 ADD ESP,0x14 */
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
    {   /* 0072ef9a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072ef9b MOV ECX,ESI */
    {   /* 0072ef9d CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72efa0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ef9du; recomp_jump(c, 0x72efa0u); return;
}
__attribute__((noinline)) void fn_0072efa0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[7] + 0x5au))) & 0xffu);  /* 0072efa0 MOV DL,byte ptr [EDI + 0x5a] */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0072efa3 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0072efa9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0072efab LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0072efaf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)((uint8_t)c->r[2]));  /* 0072efb0 MOV byte ptr [ESP + 0x28],DL */
    {   /* 0072efb4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 0072efb6 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0072efba PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072efbb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 0072efbc MOV dword ptr [ESP + 0x28],0x1 */
    {   /* 0072efc4 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x72efc7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72efc4u; recomp_jump(c, 0x72efc7u); return;
}
__attribute__((noinline)) void fn_0072efc7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0072efc7 MOV EAX,dword ptr [EDI] */
    {   /* 0072efc9 ADD ESP,0x14 */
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
    c->r[1] = c->r[7];  /* 0072efcc MOV ECX,EDI */
    {   /* 0072efce CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x72efd1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72efceu; recomp_jump(c, 0x72efd1u); return;
}
__attribute__((noinline)) void fn_0072efd1(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 0072efd1 MOVZX ECX,AX */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0072efd4 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0072efda PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0072efdc LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0072efe0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = 0x4u;  /* 0072efe1 MOV EBP,0x4 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0072efe6 MOV dword ptr [ESP + 0x18],ECX */
    {   /* 0072efea PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0072efeb LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0072efef PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072eff0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[5]));  /* 0072eff1 MOV dword ptr [ESP + 0x28],EBP */
    {   /* 0072eff5 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x72eff8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72eff5u; recomp_jump(c, 0x72eff8u); return;
}
__attribute__((noinline)) void fn_0072eff8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0072eff8 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0072effc ADD ESP,0x14 */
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
    {   /* 0072efff XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f001 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72f003u; recomp_jump(c, 0x72f024u); return; }  /* 0072f003 JBE 0x72f024 */
    c->eip = 0x72f003u; recomp_jump(c, 0x72f005u); return;
}
__attribute__((noinline)) void fn_0072f005(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0072f005 MOV EDX,dword ptr [EDI] */
    {   /* 0072f007 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0072f008 MOV ECX,EDI */
    {   /* 0072f00a CALL dword ptr [EDX + 0x80] */
        uint32_t t_ = rd32((c->r[2] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f010u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f00au; recomp_jump(c, 0x72f010u); return;
}
__attribute__((noinline)) void fn_0072f010(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0072f010 MOV EDX,dword ptr [ESI] */
    {   /* 0072f012 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f013 MOV ECX,ESI */
    {   /* 0072f015 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72f018u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f015u; recomp_jump(c, 0x72f018u); return;
}
__attribute__((noinline)) void fn_0072f018(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0072f018 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0072f01c INC EBX */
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
    c->r[0] = (uint32_t)((uint16_t)c->r[3]);  /* 0072f01d MOVZX EAX,BX */
    {   /* 0072f020 CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x72f022u; recomp_jump(c, 0x72f005u); return; }  /* 0072f022 JB 0x72f005 */
    c->eip = 0x72f022u; recomp_jump(c, 0x72f024u); return;
}
__attribute__((noinline)) void fn_0072f024(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0072f024 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0072f02a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0072f02c LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0072f030 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f031 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0072f032 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0072f036 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f037 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[5]));  /* 0072f038 MOV dword ptr [ESP + 0x28],EBP */
    {   /* 0072f03c CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f03fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f03cu; recomp_jump(c, 0x72f03fu); return;
}
__attribute__((noinline)) void fn_0072f03f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0072f03f MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0072f043 ADD ESP,0x14 */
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
    {   /* 0072f046 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f048 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72f04au; recomp_jump(c, 0x72f091u); return; }  /* 0072f04a JBE 0x72f091 */
    c->eip = 0x72f04au; recomp_jump(c, 0x72f04cu); return;
}
__attribute__((noinline)) void fn_0072f04c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0072f04c LEA ESP,dword ptr [ESP] */
    c->eip = 0x72f04cu; recomp_jump(c, 0x72f050u); return;
}
__attribute__((noinline)) void fn_0072f050(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x4au)));  /* 0072f050 MOVZX EAX,word ptr [EDI + 0x4a] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0072f054 FLD float ptr [0xa60f94] */
    {   /* 0072f05a CMP EBX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x72f05cu; recomp_jump(c, 0x72f066u); return; }  /* 0072f05c JAE 0x72f066 */
    c->eip = 0x72f05cu; recomp_jump(c, 0x72f05eu); return;
}
__attribute__((noinline)) void fn_0072f05e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x44u));  /* 0072f05e MOV ECX,dword ptr [EDI + 0x44] */
    fdrop(c);  /* 0072f061 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[1] + c->r[3] * 4u)));  /* 0072f063 FLD float ptr [ECX + EBX*0x4] */
    c->eip = 0x72f063u; recomp_jump(c, 0x72f066u); return;
}
__attribute__((noinline)) void fn_0072f066(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0072f066 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0072f06c FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0072f070 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0072f072 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0072f076 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f077 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0072f078 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0072f07c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f07d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[5]));  /* 0072f07e MOV dword ptr [ESP + 0x28],EBP */
    {   /* 0072f082 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f085u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f082u; recomp_jump(c, 0x72f085u); return;
}
__attribute__((noinline)) void fn_0072f085(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0072f085 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0072f089 ADD ESP,0x14 */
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
    {   /* 0072f08c INC EBX */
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
    {   /* 0072f08d CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x72f08fu; recomp_jump(c, 0x72f050u); return; }  /* 0072f08f JB 0x72f050 */
    c->eip = 0x72f08fu; recomp_jump(c, 0x72f091u); return;
}
__attribute__((noinline)) void fn_0072f091(X86 *RECOMP_CTX c) {
    {   /* 0072f091 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072f092 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072f093 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0072f094 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0072f095 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072f098 RET 0x4 */
}
__attribute__((noinline)) void fn_0072f0a0(X86 *RECOMP_CTX c) {
    {   /* 0072f0a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f0a2 PUSH 0x98912b */
        uint32_t v_ = 0x98912bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0072f0a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0072f0ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0072f0ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0072f0b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 0072f0b6 MOVZX EAX,word ptr [ESP + 0x14] */
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x4au)));  /* 0072f0bb MOVZX EDX,word ptr [ECX + 0x4a] */
    {   /* 0072f0bf CMP EAX,EDX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0072f0c1 MOV dword ptr [ESP + 0x14],0x0 */
    if (!c->eflags_cf) { c->eip = 0x72f0c9u; recomp_jump(c, 0x72f0d5u); return; }  /* 0072f0c9 JAE 0x72f0d5 */
    c->eip = 0x72f0c9u; recomp_jump(c, 0x72f0cbu); return;
}
__attribute__((noinline)) void fn_0072f0cb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x44u));  /* 0072f0cb MOV ECX,dword ptr [ECX + 0x44] */
    fpush(c, (double)rdf32((c->r[1] + c->r[0] * 4u)));  /* 0072f0ce FLD float ptr [ECX + EAX*0x4] */
    {   /* 0072f0d1 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x72f0d1u; recomp_jump(c, 0x72f0d5u); return;
}
__attribute__((noinline)) void fn_0072f0d5(X86 *RECOMP_CTX c) {
    {   /* 0072f0d5 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f0d7 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f0dcu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x72f0d7u; recomp_jump(c, 0x72f0dcu); return;
}
__attribute__((noinline)) void fn_0072f0dc(X86 *RECOMP_CTX c) {
    {   /* 0072f0dc ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0072f0df MOV dword ptr [ESP],EAX */
    {   /* 0072f0e2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0072f0e4 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x72f0ecu; recomp_jump(c, 0x72f10bu); return; }  /* 0072f0ec JE 0x72f10b */
    c->eip = 0x72f0ecu; recomp_jump(c, 0x72f0eeu); return;
}
__attribute__((noinline)) void fn_0072f0ee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0072f0ee MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0072f0f2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0072f0f3 MOV ECX,EAX */
    {   /* 0072f0f5 CALL 0x75ee40 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f0fau);
        recomp_call(c, 0x75ee40u);
    }
    c->eip = 0x72f0f5u; recomp_jump(c, 0x72f0fau); return;
}
__attribute__((noinline)) void fn_0072f0fa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0072f0fa MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0072f0fe MOV dword ptr FS:[0x0],ECX */
    {   /* 0072f105 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072f108 RET 0x4 */
}
__attribute__((noinline)) void fn_0072f10b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0072f10b MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0072f10f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0072f111 MOV dword ptr FS:[0x0],ECX */
    {   /* 0072f118 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072f11b RET 0x4 */
}
__attribute__((noinline)) void fn_0072f120(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x8u)));  /* 0072f120 MOVZX EAX,word ptr [ESP + 0x8] */
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x4au)));  /* 0072f125 MOVZX EDX,word ptr [ECX + 0x4a] */
    {   /* 0072f129 CMP EAX,EDX */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0072f12b MOV dword ptr [ESP + 0x8],0x0 */
    if (!c->eflags_cf) { c->eip = 0x72f133u; recomp_jump(c, 0x72f13fu); return; }  /* 0072f133 JAE 0x72f13f */
    c->eip = 0x72f133u; recomp_jump(c, 0x72f135u); return;
}
__attribute__((noinline)) void fn_0072f135(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x44u));  /* 0072f135 MOV ECX,dword ptr [ECX + 0x44] */
    fpush(c, (double)rdf32((c->r[1] + c->r[0] * 4u)));  /* 0072f138 FLD float ptr [ECX + EAX*0x4] */
    {   /* 0072f13b FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x72f13bu; recomp_jump(c, 0x72f13fu); return;
}
__attribute__((noinline)) void fn_0072f13f(X86 *RECOMP_CTX c) {
    {   /* 0072f13f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0072f140 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0072f144 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f146u; recomp_jump(c, 0x72f15au); return; }  /* 0072f146 JNE 0x72f15a */
    c->eip = 0x72f146u; recomp_jump(c, 0x72f148u); return;
}
__attribute__((noinline)) void fn_0072f148(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0072f148 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0072f14c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f14e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0072f14f MOV ECX,EAX */
    {   /* 0072f151 CALL 0x75efd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f156u);
        recomp_call(c, 0x75efd0u);
    }
    c->eip = 0x72f151u; recomp_jump(c, 0x72f156u); return;
}
__attribute__((noinline)) void fn_0072f156(X86 *RECOMP_CTX c) {
    {   /* 0072f156 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0072f157 RET 0x8 */
}
__attribute__((noinline)) void fn_0072f15a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0072f15a MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0072f15c MOV ECX,ESI */
    {   /* 0072f15e CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f161u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f15eu; recomp_jump(c, 0x72f161u); return;
}
__attribute__((noinline)) void fn_0072f161(X86 *RECOMP_CTX c) {
    {   /* 0072f161 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f163u; recomp_jump(c, 0x72f173u); return; }  /* 0072f163 JE 0x72f173 */
    c->eip = 0x72f163u; recomp_jump(c, 0x72f165u); return;
}
__attribute__((noinline)) void fn_0072f165(X86 *RECOMP_CTX c) {
    {   /* 0072f165 CMP EAX,0xb498e8 */
        uint32_t a_ = c->r[0], b_ = 0xb498e8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f16au; recomp_jump(c, 0x72f18bu); return; }  /* 0072f16a JE 0x72f18b */
    c->eip = 0x72f16au; recomp_jump(c, 0x72f16cu); return;
}
__attribute__((noinline)) void fn_0072f16c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0072f16c MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0072f16f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f171u; recomp_jump(c, 0x72f165u); return; }  /* 0072f171 JNE 0x72f165 */
    c->eip = 0x72f171u; recomp_jump(c, 0x72f173u); return;
}
__attribute__((noinline)) void fn_0072f173(X86 *RECOMP_CTX c) {
    {   /* 0072f173 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x72f173u; recomp_jump(c, 0x72f175u); return;
}
__attribute__((noinline)) void fn_0072f175(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0072f175 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0072f179 NEG AL */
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
    {   /* 0072f17b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f17c SBB EAX,EAX */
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
    {   /* 0072f17e AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 0072f180 MOV ECX,EAX */
    {   /* 0072f182 CALL 0x75efd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f187u);
        recomp_call(c, 0x75efd0u);
    }
    c->eip = 0x72f182u; recomp_jump(c, 0x72f187u); return;
}
__attribute__((noinline)) void fn_0072f187(X86 *RECOMP_CTX c) {
    {   /* 0072f187 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0072f188 RET 0x8 */
}
__attribute__((noinline)) void fn_0072f18b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0072f18b MOV AL,0x1 */
    c->eip = 0x72f18du; recomp_jump(c, 0x72f175u); return;  /* 0072f18d JMP 0x72f175 */
}
__attribute__((noinline)) void fn_0072f190(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0072f190 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0072f196 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f198 PUSH 0x98914b */
        uint32_t v_ = 0x98914bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f19d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0072f19e MOV dword ptr FS:[0x0],ESP */
    {   /* 0072f1a5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f1a6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0072f1a7 MOV EBP,ECX */
    c->r[0] = rd32((c->r[5] + 0x54u));  /* 0072f1a9 MOV EAX,dword ptr [EBP + 0x54] */
    {   /* 0072f1ac XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f1ae CMP EAX,EBX */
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
    {   /* 0072f1b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f1b1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x72f1b2u; recomp_jump(c, 0x72f1d1u); return; }  /* 0072f1b2 JE 0x72f1d1 */
    c->eip = 0x72f1b2u; recomp_jump(c, 0x72f1b4u); return;
}
__attribute__((noinline)) void fn_0072f1b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 0072f1b4 MOV ECX,dword ptr [EAX + -0x4] */
    c->r[7] = (c->r[0] + 0xfffffffcu);  /* 0072f1b7 LEA EDI,dword ptr [EAX + -0x4] */
    {   /* 0072f1ba PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f1bf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f1c0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f1c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f1c3 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x72f1c8u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x72f1c3u; recomp_jump(c, 0x72f1c8u); return;
}
__attribute__((noinline)) void fn_0072f1c8(X86 *RECOMP_CTX c) {
    {   /* 0072f1c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f1c9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f1ceu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x72f1c9u; recomp_jump(c, 0x72f1ceu); return;
}
__attribute__((noinline)) void fn_0072f1ce(X86 *RECOMP_CTX c) {
    {   /* 0072f1ce ADD ESP,0x4 */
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
    c->eip = 0x72f1ceu; recomp_jump(c, 0x72f1d1u); return;
}
__attribute__((noinline)) void fn_0072f1d1(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[4] + 0x20u))) & 0xffffu);  /* 0072f1d1 MOV SI,word ptr [ESP + 0x20] */
    {   /* 0072f1d6 CMP SI,BX */
        uint32_t a_ = (uint16_t)c->r[6], b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f1d9u; recomp_jump(c, 0x72f21au); return; }  /* 0072f1d9 JE 0x72f21a */
    c->eip = 0x72f1d9u; recomp_jump(c, 0x72f1dbu); return;
}
__attribute__((noinline)) void fn_0072f1db(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)((uint16_t)c->r[6]);  /* 0072f1db MOVZX EDI,SI */
    c->r[2] = (c->r[7] * 4u + 0x4u);  /* 0072f1de LEA EDX,dword ptr [EDI*0x4 + 0x4] */
    {   /* 0072f1e5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f1e6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f1ebu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x72f1e6u; recomp_jump(c, 0x72f1ebu); return;
}
__attribute__((noinline)) void fn_0072f1eb(X86 *RECOMP_CTX c) {
    {   /* 0072f1eb ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0072f1ee MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0072f1f2 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0072f1f4 MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x72f1f8u; recomp_jump(c, 0x72f212u); return; }  /* 0072f1f8 JE 0x72f212 */
    c->eip = 0x72f1f8u; recomp_jump(c, 0x72f1fau); return;
}
__attribute__((noinline)) void fn_0072f1fa(X86 *RECOMP_CTX c) {
    {   /* 0072f1fa PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f1ff PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f204 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[0] + 0x4u);  /* 0072f205 LEA EBX,dword ptr [EAX + 0x4] */
    {   /* 0072f208 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f20a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0072f20b MOV dword ptr [EAX],EDI */
    {   /* 0072f20d CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x72f212u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x72f20du; recomp_jump(c, 0x72f212u); return;
}
__attribute__((noinline)) void fn_0072f212(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0072f212 MOV dword ptr [ESP + 0x18],0xffffffff */
    c->eip = 0x72f212u; recomp_jump(c, 0x72f21au); return;
}
__attribute__((noinline)) void fn_0072f21a(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x54u), (uint32_t)(c->r[3]));  /* 0072f21a MOV dword ptr [EBP + 0x54],EBX */
    c->r[7] = (uint32_t)((uint16_t)c->r[6]);  /* 0072f21d MOVZX EDI,SI */
    c->r[3] = (c->r[5] + 0x40u);  /* 0072f220 LEA EBX,dword ptr [EBP + 0x40] */
    {   /* 0072f223 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0072f224 MOV ECX,EBX */
    {   /* 0072f226 CALL 0x4c19c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f22bu);
        recomp_call(c, 0x4c19c0u);
    }
    c->eip = 0x72f226u; recomp_jump(c, 0x72f22bu); return;
}
__attribute__((noinline)) void fn_0072f22b(X86 *RECOMP_CTX c) {
    {   /* 0072f22b XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f22d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72f22fu; recomp_jump(c, 0x72f247u); return; }  /* 0072f22f JBE 0x72f247 */
    c->eip = 0x72f22fu; recomp_jump(c, 0x72f231u); return;
}
__attribute__((noinline)) void fn_0072f231(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 0072f231 MOV dword ptr [ESP + 0x20],ESI */
    c->eip = 0x72f231u; recomp_jump(c, 0x72f235u); return;
}
__attribute__((noinline)) void fn_0072f235(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 0072f235 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0072f239 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f23a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0072f23b MOV ECX,EBX */
    {   /* 0072f23d CALL 0x4c1b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f242u);
        recomp_call(c, 0x4c1b90u);
    }
    c->eip = 0x72f23du; recomp_jump(c, 0x72f242u); return;
}
__attribute__((noinline)) void fn_0072f242(X86 *RECOMP_CTX c) {
    {   /* 0072f242 INC ESI */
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
    {   /* 0072f243 CMP ESI,EDI */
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
    if (c->eflags_cf) { c->eip = 0x72f245u; recomp_jump(c, 0x72f235u); return; }  /* 0072f245 JB 0x72f235 */
    c->eip = 0x72f245u; recomp_jump(c, 0x72f247u); return;
}
__attribute__((noinline)) void fn_0072f247(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0072f247 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0072f24b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072f24c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072f24d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0072f24e MOV dword ptr FS:[0x0],ECX */
    {   /* 0072f255 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0072f256 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072f259 RET 0x4 */
}
__attribute__((noinline)) void fn_0072f260(X86 *RECOMP_CTX c) {
    {   /* 0072f260 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0072f261 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0072f265 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f266 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0072f267 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x50u));  /* 0072f269 MOV ESI,dword ptr [EDI + 0x50] */
    {   /* 0072f26c CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x72f26eu; recomp_jump(c, 0x72f29fu); return; }  /* 0072f26e JE 0x72f29f */
    c->eip = 0x72f26eu; recomp_jump(c, 0x72f270u); return;
}
__attribute__((noinline)) void fn_0072f270(X86 *RECOMP_CTX c) {
    {   /* 0072f270 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f272u; recomp_jump(c, 0x72f28eu); return; }  /* 0072f272 JE 0x72f28e */
    c->eip = 0x72f272u; recomp_jump(c, 0x72f274u); return;
}
__attribute__((noinline)) void fn_0072f274(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0072f274 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0072f277 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f278 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x72f27eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f278u; recomp_jump(c, 0x72f27eu); return;
}
__attribute__((noinline)) void fn_0072f27e(X86 *RECOMP_CTX c) {
    {   /* 0072f27e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f280u; recomp_jump(c, 0x72f28eu); return; }  /* 0072f280 JNE 0x72f28e */
    c->eip = 0x72f280u; recomp_jump(c, 0x72f282u); return;
}
__attribute__((noinline)) void fn_0072f282(X86 *RECOMP_CTX c) {
    {   /* 0072f282 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f284u; recomp_jump(c, 0x72f28eu); return; }  /* 0072f284 JE 0x72f28e */
    c->eip = 0x72f284u; recomp_jump(c, 0x72f286u); return;
}
__attribute__((noinline)) void fn_0072f286(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0072f286 MOV EDX,dword ptr [ESI] */
    {   /* 0072f288 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f28a MOV ECX,ESI */
    {   /* 0072f28c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x72f28eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f28cu; recomp_jump(c, 0x72f28eu); return;
}
__attribute__((noinline)) void fn_0072f28e(X86 *RECOMP_CTX c) {
    {   /* 0072f28e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x50u), (uint32_t)(c->r[3]));  /* 0072f290 MOV dword ptr [EDI + 0x50],EBX */
    if (c->eflags_zf) { c->eip = 0x72f293u; recomp_jump(c, 0x72f29fu); return; }  /* 0072f293 JE 0x72f29f */
    c->eip = 0x72f293u; recomp_jump(c, 0x72f295u); return;
}
__attribute__((noinline)) void fn_0072f295(X86 *RECOMP_CTX c) {
    {   /* 0072f295 ADD EBX,0x4 */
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
    {   /* 0072f298 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f299 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x72f29fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f299u; recomp_jump(c, 0x72f29fu); return;
}
__attribute__((noinline)) void fn_0072f29f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x50u));  /* 0072f29f MOV EAX,dword ptr [EDI + 0x50] */
    {   /* 0072f2a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f2a4u; recomp_jump(c, 0x72f2b0u); return; }  /* 0072f2a4 JE 0x72f2b0 */
    c->eip = 0x72f2a4u; recomp_jump(c, 0x72f2a6u); return;
}
__attribute__((noinline)) void fn_0072f2a6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0072f2a6 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0072f2a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72f2abu; recomp_jump(c, 0x72f2b0u); return; }  /* 0072f2ab JBE 0x72f2b0 */
    c->eip = 0x72f2abu; recomp_jump(c, 0x72f2adu); return;
}
__attribute__((noinline)) void fn_0072f2ad(X86 *RECOMP_CTX c) {
    {   /* 0072f2ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x72f2aeu; recomp_jump(c, 0x72f2b2u); return;  /* 0072f2ae JMP 0x72f2b2 */
}
__attribute__((noinline)) void fn_0072f2b0(X86 *RECOMP_CTX c) {
    {   /* 0072f2b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x72f2b0u; recomp_jump(c, 0x72f2b2u); return;
}
__attribute__((noinline)) void fn_0072f2b2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0072f2b2 MOV ECX,EDI */
    {   /* 0072f2b4 CALL 0x72f190 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f2b9u);
        recomp_call(c, 0x72f190u);
    }
    c->eip = 0x72f2b4u; recomp_jump(c, 0x72f2b9u); return;
}
__attribute__((noinline)) void fn_0072f2b9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0072f2b9 MOV AL,byte ptr [ESP + 0x14] */
    {   /* 0072f2bd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f2bfu; recomp_jump(c, 0x72f2cbu); return; }  /* 0072f2bf JE 0x72f2cb */
    c->eip = 0x72f2bfu; recomp_jump(c, 0x72f2c1u); return;
}
__attribute__((noinline)) void fn_0072f2c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0072f2c1 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0072f2c3 MOV ECX,EDI */
    {   /* 0072f2c5 CALL dword ptr [EAX + 0xa8] */
        uint32_t t_ = rd32((c->r[0] + 0xa8u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f2cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f2c5u; recomp_jump(c, 0x72f2cbu); return;
}
__attribute__((noinline)) void fn_0072f2cb(X86 *RECOMP_CTX c) {
    {   /* 0072f2cb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072f2cc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072f2cd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0072f2ce RET 0x8 */
}
__attribute__((noinline)) void fn_0072f2e0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb48de8u;  /* 0072f2e0 MOV EAX,0xb48de8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072f2e5 RET */
}
__attribute__((noinline)) void fn_0072f2f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x30u));  /* 0072f2f0 MOV ECX,dword ptr [ECX + 0x30] */
    {   /* 0072f2f3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f2f5u; recomp_jump(c, 0x72f2fau); return; }  /* 0072f2f5 JNE 0x72f2fa */
    c->eip = 0x72f2f5u; recomp_jump(c, 0x72f2f7u); return;
}
__attribute__((noinline)) void fn_0072f2f7(X86 *RECOMP_CTX c) {
    {   /* 0072f2f7 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072f2f9 RET */
}
__attribute__((noinline)) void fn_0072f2fa(X86 *RECOMP_CTX c) {
    {   /* 0072f2fa PUSH 0xb493c0 */
        uint32_t v_ = 0xb493c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f2ff CALL 0x404380 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f304u);
        recomp_call(c, 0x404380u);
    }
    c->eip = 0x72f2ffu; recomp_jump(c, 0x72f304u); return;
}
__attribute__((noinline)) void fn_0072f304(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072f304 RET */
}
__attribute__((noinline)) void fn_0072f310(X86 *RECOMP_CTX c) {
    {   /* 0072f310 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f312 PUSH 0x98912b */
        uint32_t v_ = 0x98912bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0072f317 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0072f31d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0072f31e MOV dword ptr FS:[0x0],ESP */
    {   /* 0072f325 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f326 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[1] + 0x30u));  /* 0072f327 MOV EBP,dword ptr [ECX + 0x30] */
    {   /* 0072f32a TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f32cu; recomp_jump(c, 0x72f340u); return; }  /* 0072f32c JNE 0x72f340 */
    c->eip = 0x72f32cu; recomp_jump(c, 0x72f32eu); return;
}
__attribute__((noinline)) void fn_0072f32e(X86 *RECOMP_CTX c) {
    {   /* 0072f32e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f330 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0072f331 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0072f335 MOV dword ptr FS:[0x0],ECX */
    {   /* 0072f33c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072f33f RET */
}
__attribute__((noinline)) void fn_0072f340(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x208u));  /* 0072f340 MOV ECX,dword ptr [EBP + 0x208] */
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 0072f346 MOV EAX,dword ptr [ECX + 0x1c] */
    {   /* 0072f349 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f34bu; recomp_jump(c, 0x72f3c3u); return; }  /* 0072f34b JNE 0x72f3c3 */
    c->eip = 0x72f34bu; recomp_jump(c, 0x72f34du); return;
}
__attribute__((noinline)) void fn_0072f34d(X86 *RECOMP_CTX c) {
    {   /* 0072f34d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffff0000u) | ((rd16((c->r[1] + 0x8u))) & 0xffffu);  /* 0072f34e MOV BX,word ptr [ECX + 0x8] */
    {   /* 0072f352 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)((uint16_t)c->r[3]);  /* 0072f353 MOVZX ESI,BX */
    c->r[0] = (c->r[6] + c->r[6] * 2u);  /* 0072f356 LEA EAX,dword ptr [ESI + ESI*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0072f359 SHL EAX,0x2 */
    {   /* 0072f35c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f35d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f35e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f363u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x72f35eu; recomp_jump(c, 0x72f363u); return;
}
__attribute__((noinline)) void fn_0072f363(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0072f363 MOV EDI,EAX */
    {   /* 0072f365 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0072f368 MOV dword ptr [ESP + 0x10],EDI */
    {   /* 0072f36c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0072f36e MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x72f376u; recomp_jump(c, 0x72f388u); return; }  /* 0072f376 JE 0x72f388 */
    c->eip = 0x72f376u; recomp_jump(c, 0x72f378u); return;
}
__attribute__((noinline)) void fn_0072f378(X86 *RECOMP_CTX c) {
    {   /* 0072f378 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f37d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f37e PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f380 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f381 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f386u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x72f381u; recomp_jump(c, 0x72f386u); return;
}
__attribute__((noinline)) void fn_0072f386(X86 *RECOMP_CTX c) {
    c->eip = 0x72f386u; recomp_jump(c, 0x72f38au); return;  /* 0072f386 JMP 0x72f38a */
}
__attribute__((noinline)) void fn_0072f388(X86 *RECOMP_CTX c) {
    {   /* 0072f388 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x72f388u; recomp_jump(c, 0x72f38au); return;
}
__attribute__((noinline)) void fn_0072f38a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x208u));  /* 0072f38a MOV ECX,dword ptr [EBP + 0x208] */
    {   /* 0072f390 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[1] + 0x2cu))) & 0xffffu);  /* 0072f392 MOV AX,word ptr [ECX + 0x2c] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0072f396 MOV dword ptr [ESP + 0x1c],0xffffffff */
    c->r[2] = c->r[0];  /* 0072f39e MOV EDX,EAX */
    {   /* 0072f3a0 AND EDX,0xf000 */
        uint32_t r_ = (c->r[2] & 0xf000u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f3a6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 0072f3a7 MOV EDX,dword ptr [ECX + 0x24] */
    {   /* 0072f3aa AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f3ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 0072f3ae MOV EAX,dword ptr [ECX + 0x28] */
    {   /* 0072f3b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[1] + 0x20u));  /* 0072f3b2 MOV EAX,dword ptr [ECX + 0x20] */
    {   /* 0072f3b5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f3b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f3b7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f3b8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f3b9 CALL 0x747920 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f3beu);
        recomp_call(c, 0x747920u);
    }
    c->eip = 0x72f3b9u; recomp_jump(c, 0x72f3beu); return;
}
__attribute__((noinline)) void fn_0072f3be(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0072f3be MOV EAX,EDI */
    {   /* 0072f3c0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072f3c1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072f3c2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x72f3c2u; recomp_jump(c, 0x72f3c3u); return;
}
__attribute__((noinline)) void fn_0072f3c3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0072f3c3 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0072f3c7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0072f3c8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0072f3cf ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072f3d2 RET */
}
__attribute__((noinline)) void fn_0072f3e0(X86 *RECOMP_CTX c) {
    {   /* 0072f3e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f3e2 PUSH 0x98917e */
        uint32_t v_ = 0x98917eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0072f3e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0072f3ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0072f3ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0072f3f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f3f6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f3f7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072f3f8 MOV ESI,ECX */
    {   /* 0072f3fa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0072f3fb MOV dword ptr [ESP + 0xc],ESI */
    wr32(c->r[6], (uint32_t)(0xa3e478u));  /* 0072f3ff MOV dword ptr [ESI],0xa3e478 */
    c->r[7] = rd32((c->r[6] + 0x50u));  /* 0072f405 MOV EDI,dword ptr [ESI + 0x50] */
    {   /* 0072f408 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32(0x9eb07cu);  /* 0072f40a MOV EBX,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x2u));  /* 0072f410 MOV dword ptr [ESP + 0x18],0x2 */
    if (c->eflags_zf) { c->eip = 0x72f418u; recomp_jump(c, 0x72f437u); return; }  /* 0072f418 JE 0x72f437 */
    c->eip = 0x72f418u; recomp_jump(c, 0x72f41au); return;
}
__attribute__((noinline)) void fn_0072f41a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0072f41a LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0072f41d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f41e CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x72f420u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f41eu; recomp_jump(c, 0x72f420u); return;
}
__attribute__((noinline)) void fn_0072f420(X86 *RECOMP_CTX c) {
    {   /* 0072f420 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f422u; recomp_jump(c, 0x72f430u); return; }  /* 0072f422 JNE 0x72f430 */
    c->eip = 0x72f422u; recomp_jump(c, 0x72f424u); return;
}
__attribute__((noinline)) void fn_0072f424(X86 *RECOMP_CTX c) {
    {   /* 0072f424 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f426u; recomp_jump(c, 0x72f430u); return; }  /* 0072f426 JE 0x72f430 */
    c->eip = 0x72f426u; recomp_jump(c, 0x72f428u); return;
}
__attribute__((noinline)) void fn_0072f428(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0072f428 MOV EDX,dword ptr [EDI] */
    {   /* 0072f42a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0072f42c MOV ECX,EDI */
    {   /* 0072f42e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x72f430u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f42eu; recomp_jump(c, 0x72f430u); return;
}
__attribute__((noinline)) void fn_0072f430(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x50u), (uint32_t)(0x0u));  /* 0072f430 MOV dword ptr [ESI + 0x50],0x0 */
    c->eip = 0x72f430u; recomp_jump(c, 0x72f437u); return;
}
__attribute__((noinline)) void fn_0072f437(X86 *RECOMP_CTX c) {
    {   /* 0072f437 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f439 MOV ECX,ESI */
    {   /* 0072f43b CALL 0x72f190 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f440u);
        recomp_call(c, 0x72f190u);
    }
    c->eip = 0x72f43bu; recomp_jump(c, 0x72f440u); return;
}
__attribute__((noinline)) void fn_0072f440(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x50u));  /* 0072f440 MOV EDI,dword ptr [ESI + 0x50] */
    {   /* 0072f443 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 0072f445 MOV byte ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x72f44au; recomp_jump(c, 0x72f462u); return; }  /* 0072f44a JE 0x72f462 */
    c->eip = 0x72f44au; recomp_jump(c, 0x72f44cu); return;
}
__attribute__((noinline)) void fn_0072f44c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0072f44c LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0072f44f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f450 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x72f452u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f450u; recomp_jump(c, 0x72f452u); return;
}
__attribute__((noinline)) void fn_0072f452(X86 *RECOMP_CTX c) {
    {   /* 0072f452 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f454u; recomp_jump(c, 0x72f462u); return; }  /* 0072f454 JNE 0x72f462 */
    c->eip = 0x72f454u; recomp_jump(c, 0x72f456u); return;
}
__attribute__((noinline)) void fn_0072f456(X86 *RECOMP_CTX c) {
    {   /* 0072f456 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f458u; recomp_jump(c, 0x72f462u); return; }  /* 0072f458 JE 0x72f462 */
    c->eip = 0x72f458u; recomp_jump(c, 0x72f45au); return;
}
__attribute__((noinline)) void fn_0072f45a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0072f45a MOV EDX,dword ptr [EDI] */
    {   /* 0072f45c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0072f45e MOV ECX,EDI */
    {   /* 0072f460 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x72f462u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f460u; recomp_jump(c, 0x72f462u); return;
}
__attribute__((noinline)) void fn_0072f462(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0072f462 MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 0072f465 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x40u), (uint32_t)(0xa01980u));  /* 0072f466 MOV dword ptr [ESI + 0x40],0xa01980 */
    {   /* 0072f46d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f472u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x72f46du; recomp_jump(c, 0x72f472u); return;
}
__attribute__((noinline)) void fn_0072f472(X86 *RECOMP_CTX c) {
    {   /* 0072f472 ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 0072f475 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0072f477 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0072f47f CALL 0x725190 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f484u);
        recomp_call(c, 0x725190u);
    }
    c->eip = 0x72f47fu; recomp_jump(c, 0x72f484u); return;
}
__attribute__((noinline)) void fn_0072f484(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0072f484 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0072f488 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072f489 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072f48a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0072f48b MOV dword ptr FS:[0x0],ECX */
    {   /* 0072f492 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072f495 RET */
}
__attribute__((noinline)) void fn_0072f4a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0072f4a0 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0072f4a4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f4a5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f4a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0072f4a7 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0072f4ab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f4ac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f4ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0072f4ae MOV EDI,ECX */
    {   /* 0072f4b0 CALL 0x72a240 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f4b5u);
        recomp_call(c, 0x72a240u);
    }
    c->eip = 0x72f4b0u; recomp_jump(c, 0x72f4b5u); return;
}
__attribute__((noinline)) void fn_0072f4b5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0x3cu))) & 0xffffu);  /* 0072f4b5 MOV CX,word ptr [EDI + 0x3c] */
    wr16((c->r[6] + 0x3cu), (uint16_t)((uint16_t)c->r[1]));  /* 0072f4b9 MOV word ptr [ESI + 0x3c],CX */
    c->r[0] = rd32((c->r[7] + 0x50u));  /* 0072f4bd MOV EAX,dword ptr [EDI + 0x50] */
    {   /* 0072f4c0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f4c2u; recomp_jump(c, 0x72f4d5u); return; }  /* 0072f4c2 JE 0x72f4d5 */
    c->eip = 0x72f4c2u; recomp_jump(c, 0x72f4c4u); return;
}
__attribute__((noinline)) void fn_0072f4c4(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x30u));  /* 0072f4c4 MOV EBP,dword ptr [ESI + 0x30] */
    {   /* 0072f4c7 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0072f4c9 SETNE DL */
    c->r[1] = c->r[6];  /* 0072f4cc MOV ECX,ESI */
    {   /* 0072f4ce PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f4cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f4d0 CALL 0x72f260 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f4d5u);
        recomp_call(c, 0x72f260u);
    }
    c->eip = 0x72f4d0u; recomp_jump(c, 0x72f4d5u); return;
}
__attribute__((noinline)) void fn_0072f4d5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb48de4u)) & 0xffu);  /* 0072f4d5 MOV AL,byte ptr [0xb48de4] */
    {   /* 0072f4da TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f4dcu; recomp_jump(c, 0x72f4e6u); return; }  /* 0072f4dc JE 0x72f4e6 */
    c->eip = 0x72f4dcu; recomp_jump(c, 0x72f4deu); return;
}
__attribute__((noinline)) void fn_0072f4de(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0072f4de MOV AL,0x1 */
    wr8((c->r[7] + 0x5au), (uint8_t)((uint8_t)c->r[0]));  /* 0072f4e0 MOV byte ptr [EDI + 0x5a],AL */
    wr8((c->r[6] + 0x5au), (uint8_t)((uint8_t)c->r[0]));  /* 0072f4e3 MOV byte ptr [ESI + 0x5a],AL */
    c->eip = 0x72f4e3u; recomp_jump(c, 0x72f4e6u); return;
}
__attribute__((noinline)) void fn_0072f4e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0072f4e6 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0072f4e8 MOV ECX,EDI */
    {   /* 0072f4ea XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f4ec CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f4efu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f4ecu; recomp_jump(c, 0x72f4efu); return;
}
__attribute__((noinline)) void fn_0072f4ef(X86 *RECOMP_CTX c) {
    {   /* 0072f4ef TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72f4f2u; recomp_jump(c, 0x72f532u); return; }  /* 0072f4f2 JBE 0x72f532 */
    c->eip = 0x72f4f2u; recomp_jump(c, 0x72f4f4u); return;
}
__attribute__((noinline)) void fn_0072f4f4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x54u));  /* 0072f4f4 MOV EDX,dword ptr [EDI + 0x54] */
    c->r[1] = (uint32_t)((uint16_t)c->r[3]);  /* 0072f4f7 MOVZX ECX,BX */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0072f4fa MOV ECX,dword ptr [EDX + ECX*0x4] */
    {   /* 0072f4fd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f4ff PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x72f500u; recomp_jump(c, 0x72f519u); return; }  /* 0072f500 JE 0x72f519 */
    c->eip = 0x72f500u; recomp_jump(c, 0x72f502u); return;
}
__attribute__((noinline)) void fn_0072f502(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0072f502 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[5] = rd32(c->r[6]);  /* 0072f506 MOV EBP,dword ptr [ESI] */
    {   /* 0072f508 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f509 CALL 0x6f11c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f50eu);
        recomp_call(c, 0x6f11c0u);
    }
    c->eip = 0x72f509u; recomp_jump(c, 0x72f50eu); return;
}
__attribute__((noinline)) void fn_0072f50e(X86 *RECOMP_CTX c) {
    {   /* 0072f50e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f50f MOV ECX,ESI */
    {   /* 0072f511 CALL dword ptr [EBP + 0x84] */
        uint32_t t_ = rd32((c->r[5] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f517u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f511u; recomp_jump(c, 0x72f517u); return;
}
__attribute__((noinline)) void fn_0072f517(X86 *RECOMP_CTX c) {
    c->eip = 0x72f517u; recomp_jump(c, 0x72f525u); return;  /* 0072f517 JMP 0x72f525 */
}
__attribute__((noinline)) void fn_0072f519(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0072f519 MOV EDX,dword ptr [ESI] */
    {   /* 0072f51b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f51d MOV ECX,ESI */
    {   /* 0072f51f CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f525u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f51fu; recomp_jump(c, 0x72f525u); return;
}
__attribute__((noinline)) void fn_0072f525(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0072f525 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0072f527 MOV ECX,EDI */
    {   /* 0072f529 INC EBX */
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
    {   /* 0072f52a CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f52du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f52au; recomp_jump(c, 0x72f52du); return;
}
__attribute__((noinline)) void fn_0072f52d(X86 *RECOMP_CTX c) {
    {   /* 0072f52d CMP BX,AX */
        uint32_t a_ = (uint16_t)c->r[3], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x72f530u; recomp_jump(c, 0x72f4f4u); return; }  /* 0072f530 JB 0x72f4f4 */
    c->eip = 0x72f530u; recomp_jump(c, 0x72f532u); return;
}
__attribute__((noinline)) void fn_0072f532(X86 *RECOMP_CTX c) {
    {   /* 0072f532 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072f533 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072f534 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0072f535 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0072f536 RET 0x8 */
}
__attribute__((noinline)) void fn_0072f540(X86 *RECOMP_CTX c) {
    {   /* 0072f540 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f542 PUSH 0x9891b9 */
        uint32_t v_ = 0x9891b9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0072f547 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0072f54d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0072f54e MOV dword ptr FS:[0x0],ESP */
    {   /* 0072f555 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f556 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f557 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f558 PUSH 0x5c */
        uint32_t v_ = 0x5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f55a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f55fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x72f55au; recomp_jump(c, 0x72f55fu); return;
}
__attribute__((noinline)) void fn_0072f55f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0072f55f MOV ESI,EAX */
    {   /* 0072f561 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0072f564 MOV dword ptr [ESP + 0x8],ESI */
    {   /* 0072f568 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f56a CMP ESI,EBX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0072f56c MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x72f570u; recomp_jump(c, 0x72f5c4u); return; }  /* 0072f570 JE 0x72f5c4 */
    c->eip = 0x72f570u; recomp_jump(c, 0x72f572u); return;
}
__attribute__((noinline)) void fn_0072f572(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0072f572 MOV ECX,ESI */
    {   /* 0072f574 CALL 0x72a1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f579u);
        recomp_call(c, 0x72a1f0u);
    }
    c->eip = 0x72f574u; recomp_jump(c, 0x72f579u); return;
}
__attribute__((noinline)) void fn_0072f579(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3e478u));  /* 0072f579 MOV dword ptr [ESI],0xa3e478 */
    wr32((c->r[6] + 0x40u), (uint32_t)(0xa01980u));  /* 0072f57f MOV dword ptr [ESI + 0x40],0xa01980 */
    wr16((c->r[6] + 0x48u), (uint16_t)((uint16_t)c->r[3]));  /* 0072f586 MOV word ptr [ESI + 0x48],BX */
    wr16((c->r[6] + 0x4eu), (uint16_t)(0x1u));  /* 0072f58a MOV word ptr [ESI + 0x4e],0x1 */
    wr16((c->r[6] + 0x4au), (uint16_t)((uint16_t)c->r[3]));  /* 0072f590 MOV word ptr [ESI + 0x4a],BX */
    wr16((c->r[6] + 0x4cu), (uint16_t)((uint16_t)c->r[3]));  /* 0072f594 MOV word ptr [ESI + 0x4c],BX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 0072f598 MOV dword ptr [ESI + 0x44],EBX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[3]));  /* 0072f59b MOV dword ptr [ESI + 0x50],EBX */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[3]));  /* 0072f59e MOV dword ptr [ESI + 0x54],EBX */
    wr16((c->r[6] + 0x3cu), (uint16_t)((uint16_t)c->r[3]));  /* 0072f5a1 MOV word ptr [ESI + 0x3c],BX */
    wr8((c->r[6] + 0x58u), (uint8_t)((uint8_t)c->r[3]));  /* 0072f5a5 MOV byte ptr [ESI + 0x58],BL */
    wr8((c->r[6] + 0x59u), (uint8_t)((uint8_t)c->r[3]));  /* 0072f5a8 MOV byte ptr [ESI + 0x59],BL */
    wr8((c->r[6] + 0x5au), (uint8_t)((uint8_t)c->r[3]));  /* 0072f5ab MOV byte ptr [ESI + 0x5a],BL */
    wr8((c->r[6] + 0x5bu), (uint8_t)((uint8_t)c->r[3]));  /* 0072f5ae MOV byte ptr [ESI + 0x5b],BL */
    c->r[0] = c->r[6];  /* 0072f5b1 MOV EAX,ESI */
    {   /* 0072f5b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072f5b4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0072f5b5 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0072f5b9 MOV dword ptr FS:[0x0],ECX */
    {   /* 0072f5c0 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072f5c3 RET */
}
__attribute__((noinline)) void fn_0072f5c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0072f5c4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0072f5c8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072f5c9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f5cb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0072f5cc MOV dword ptr FS:[0x0],ECX */
    {   /* 0072f5d3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072f5d6 RET */
}
__attribute__((noinline)) void fn_0072f5e0(X86 *RECOMP_CTX c) {
    {   /* 0072f5e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f5e1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f5e2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0072f5e3 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0072f5e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f5e8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f5e9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072f5ea MOV ESI,ECX */
    {   /* 0072f5ec CALL 0x72a250 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f5f1u);
        recomp_call(c, 0x72a250u);
    }
    c->eip = 0x72f5ecu; recomp_jump(c, 0x72f5f1u); return;
}
__attribute__((noinline)) void fn_0072f5f1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0072f5f1 MOV ECX,EBP */
    {   /* 0072f5f3 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f5f8u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x72f5f3u; recomp_jump(c, 0x72f5f8u); return;
}
__attribute__((noinline)) void fn_0072f5f8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x50u));  /* 0072f5f8 MOV EDI,dword ptr [ESI + 0x50] */
    c->r[3] = c->r[0];  /* 0072f5fb MOV EBX,EAX */
    {   /* 0072f5fd CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x72f5ffu; recomp_jump(c, 0x72f630u); return; }  /* 0072f5ff JE 0x72f630 */
    c->eip = 0x72f5ffu; recomp_jump(c, 0x72f601u); return;
}
__attribute__((noinline)) void fn_0072f601(X86 *RECOMP_CTX c) {
    {   /* 0072f601 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f603u; recomp_jump(c, 0x72f61fu); return; }  /* 0072f603 JE 0x72f61f */
    c->eip = 0x72f603u; recomp_jump(c, 0x72f605u); return;
}
__attribute__((noinline)) void fn_0072f605(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0072f605 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0072f608 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f609 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x72f60fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f609u; recomp_jump(c, 0x72f60fu); return;
}
__attribute__((noinline)) void fn_0072f60f(X86 *RECOMP_CTX c) {
    {   /* 0072f60f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f611u; recomp_jump(c, 0x72f61fu); return; }  /* 0072f611 JNE 0x72f61f */
    c->eip = 0x72f611u; recomp_jump(c, 0x72f613u); return;
}
__attribute__((noinline)) void fn_0072f613(X86 *RECOMP_CTX c) {
    {   /* 0072f613 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f615u; recomp_jump(c, 0x72f61fu); return; }  /* 0072f615 JE 0x72f61f */
    c->eip = 0x72f615u; recomp_jump(c, 0x72f617u); return;
}
__attribute__((noinline)) void fn_0072f617(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0072f617 MOV EDX,dword ptr [EDI] */
    {   /* 0072f619 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0072f61b MOV ECX,EDI */
    {   /* 0072f61d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x72f61fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f61du; recomp_jump(c, 0x72f61fu); return;
}
__attribute__((noinline)) void fn_0072f61f(X86 *RECOMP_CTX c) {
    {   /* 0072f61f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[3]));  /* 0072f621 MOV dword ptr [ESI + 0x50],EBX */
    if (c->eflags_zf) { c->eip = 0x72f624u; recomp_jump(c, 0x72f630u); return; }  /* 0072f624 JE 0x72f630 */
    c->eip = 0x72f624u; recomp_jump(c, 0x72f626u); return;
}
__attribute__((noinline)) void fn_0072f626(X86 *RECOMP_CTX c) {
    {   /* 0072f626 ADD EBX,0x4 */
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
    {   /* 0072f629 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f62a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x72f630u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f62au; recomp_jump(c, 0x72f630u); return;
}
__attribute__((noinline)) void fn_0072f630(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 0072f630 MOV EAX,dword ptr [ESI + 0x50] */
    {   /* 0072f633 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f635u; recomp_jump(c, 0x72f641u); return; }  /* 0072f635 JE 0x72f641 */
    c->eip = 0x72f635u; recomp_jump(c, 0x72f637u); return;
}
__attribute__((noinline)) void fn_0072f637(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0072f637 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0072f63a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72f63cu; recomp_jump(c, 0x72f641u); return; }  /* 0072f63c JBE 0x72f641 */
    c->eip = 0x72f63cu; recomp_jump(c, 0x72f63eu); return;
}
__attribute__((noinline)) void fn_0072f63e(X86 *RECOMP_CTX c) {
    {   /* 0072f63e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x72f63fu; recomp_jump(c, 0x72f643u); return;  /* 0072f63f JMP 0x72f643 */
}
__attribute__((noinline)) void fn_0072f641(X86 *RECOMP_CTX c) {
    {   /* 0072f641 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x72f641u; recomp_jump(c, 0x72f643u); return;
}
__attribute__((noinline)) void fn_0072f643(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0072f643 MOV ECX,ESI */
    {   /* 0072f645 CALL 0x72f190 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f64au);
        recomp_call(c, 0x72f190u);
    }
    c->eip = 0x72f645u; recomp_jump(c, 0x72f64au); return;
}
__attribute__((noinline)) void fn_0072f64a(X86 *RECOMP_CTX c) {
    {   /* 0072f64a CMP dword ptr [EBP + 0xd8],0xa010068 */
        uint32_t ad_ = (c->r[5] + 0xd8u);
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
    if (!c->eflags_cf) { c->eip = 0x72f654u; recomp_jump(c, 0x72f69cu); return; }  /* 0072f654 JAE 0x72f69c */
    c->eip = 0x72f654u; recomp_jump(c, 0x72f656u); return;
}
__attribute__((noinline)) void fn_0072f656(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 0072f656 MOV EAX,dword ptr [ESI + 0x50] */
    {   /* 0072f659 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f65bu; recomp_jump(c, 0x72f69cu); return; }  /* 0072f65b JE 0x72f69c */
    c->eip = 0x72f65bu; recomp_jump(c, 0x72f65du); return;
}
__attribute__((noinline)) void fn_0072f65d(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0x8u));  /* 0072f65d MOV EBP,dword ptr [EAX + 0x8] */
    {   /* 0072f660 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f662 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72f664u; recomp_jump(c, 0x72f6fau); return; }  /* 0072f664 JBE 0x72f6fa */
    c->eip = 0x72f664u; recomp_jump(c, 0x72f66au); return;
}
__attribute__((noinline)) void fn_0072f66a(X86 *RECOMP_CTX c) {
    {   /* 0072f66a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 0072f66c LEA ESP,dword ptr [ESP] */
    c->eip = 0x72f66cu; recomp_jump(c, 0x72f670u); return;
}
__attribute__((noinline)) void fn_0072f670(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 0072f670 MOV EAX,dword ptr [ESI + 0x50] */
    {   /* 0072f673 CMP EDI,dword ptr [EAX + 0x8] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[0] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x72f676u; recomp_jump(c, 0x72f67fu); return; }  /* 0072f676 JAE 0x72f67f */
    c->eip = 0x72f676u; recomp_jump(c, 0x72f678u); return;
}
__attribute__((noinline)) void fn_0072f678(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0072f678 MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0072f67b ADD ECX,EBX */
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
    c->eip = 0x72f67du; recomp_jump(c, 0x72f681u); return;  /* 0072f67d JMP 0x72f681 */
}
__attribute__((noinline)) void fn_0072f67f(X86 *RECOMP_CTX c) {
    {   /* 0072f67f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x72f67fu; recomp_jump(c, 0x72f681u); return;
}
__attribute__((noinline)) void fn_0072f681(X86 *RECOMP_CTX c) {
    {   /* 0072f681 CALL 0x7ff190 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f686u);
        recomp_call(c, 0x7ff190u);
    }
    c->eip = 0x72f681u; recomp_jump(c, 0x72f686u); return;
}
__attribute__((noinline)) void fn_0072f686(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0072f686 MOV EDX,dword ptr [ESI] */
    {   /* 0072f688 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f689 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f68a MOV ECX,ESI */
    {   /* 0072f68c CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f692u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f68cu; recomp_jump(c, 0x72f692u); return;
}
__attribute__((noinline)) void fn_0072f692(X86 *RECOMP_CTX c) {
    {   /* 0072f692 INC EDI */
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
    {   /* 0072f693 ADD EBX,0xc */
        uint32_t a_ = c->r[3], b_ = 0xcu;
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
    {   /* 0072f696 CMP EDI,EBP */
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
    if (c->eflags_cf) { c->eip = 0x72f698u; recomp_jump(c, 0x72f670u); return; }  /* 0072f698 JB 0x72f670 */
    c->eip = 0x72f698u; recomp_jump(c, 0x72f69au); return;
}
__attribute__((noinline)) void fn_0072f69a(X86 *RECOMP_CTX c) {
    c->eip = 0x72f69au; recomp_jump(c, 0x72f6fau); return;  /* 0072f69a JMP 0x72f6fa */
}
__attribute__((noinline)) void fn_0072f69c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0072f69c MOV ECX,EBP */
    {   /* 0072f69e CALL 0x70d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f6a3u);
        recomp_call(c, 0x70d9a0u);
    }
    c->eip = 0x72f69eu; recomp_jump(c, 0x72f6a3u); return;
}
__attribute__((noinline)) void fn_0072f6a3(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0072f6a3 MOV EDI,EAX */
    {   /* 0072f6a5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f6a7u; recomp_jump(c, 0x72f6fau); return; }  /* 0072f6a7 JE 0x72f6fa */
    c->eip = 0x72f6a7u; recomp_jump(c, 0x72f6a9u); return;
}
__attribute__((noinline)) void fn_0072f6a9(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[6] + 0x40u);  /* 0072f6a9 LEA EBP,dword ptr [ESI + 0x40] */
    {   /* 0072f6ac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0072f6ad MOV ECX,EBP */
    {   /* 0072f6af CALL 0x4c19c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f6b4u);
        recomp_call(c, 0x4c19c0u);
    }
    c->eip = 0x72f6afu; recomp_jump(c, 0x72f6b4u); return;
}
__attribute__((noinline)) void fn_0072f6b4(X86 *RECOMP_CTX c) {
    {   /* 0072f6b4 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f6b6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72f6b8u; recomp_jump(c, 0x72f6d2u); return; }  /* 0072f6b8 JBE 0x72f6d2 */
    c->eip = 0x72f6b8u; recomp_jump(c, 0x72f6bau); return;
}
__attribute__((noinline)) void fn_0072f6ba(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0072f6ba MOV dword ptr [ESP + 0x10],EBX */
    c->r[7] = c->r[7];  /* 0072f6be MOV EDI,EDI */
    c->eip = 0x72f6beu; recomp_jump(c, 0x72f6c0u); return;
}
__attribute__((noinline)) void fn_0072f6c0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0072f6c0 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0072f6c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f6c5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0072f6c6 MOV ECX,EBP */
    {   /* 0072f6c8 CALL 0x4c1b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f6cdu);
        recomp_call(c, 0x4c1b90u);
    }
    c->eip = 0x72f6c8u; recomp_jump(c, 0x72f6cdu); return;
}
__attribute__((noinline)) void fn_0072f6cd(X86 *RECOMP_CTX c) {
    {   /* 0072f6cd INC EBX */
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
    {   /* 0072f6ce CMP EBX,EDI */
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
    if (c->eflags_cf) { c->eip = 0x72f6d0u; recomp_jump(c, 0x72f6c0u); return; }  /* 0072f6d0 JB 0x72f6c0 */
    c->eip = 0x72f6d0u; recomp_jump(c, 0x72f6d2u); return;
}
__attribute__((noinline)) void fn_0072f6d2(X86 *RECOMP_CTX c) {
    {   /* 0072f6d2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f6d4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72f6d6u; recomp_jump(c, 0x72f6fau); return; }  /* 0072f6d6 JBE 0x72f6fa */
    c->eip = 0x72f6d6u; recomp_jump(c, 0x72f6d8u); return;
}
__attribute__((noinline)) void fn_0072f6d8(X86 *RECOMP_CTX c) {
    c->eip = 0x72f6d8u; recomp_jump(c, 0x72f6e0u); return;  /* 0072f6d8 JMP 0x72f6e0 */
}
__attribute__((noinline)) void fn_0072f6e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0072f6e0 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0072f6e4 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f6e9u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x72f6e4u; recomp_jump(c, 0x72f6e9u); return;
}
__attribute__((noinline)) void fn_0072f6e9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0072f6e9 MOV EDX,dword ptr [ESI] */
    {   /* 0072f6eb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f6ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f6ed MOV ECX,ESI */
    {   /* 0072f6ef CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f6f5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f6efu; recomp_jump(c, 0x72f6f5u); return;
}
__attribute__((noinline)) void fn_0072f6f5(X86 *RECOMP_CTX c) {
    {   /* 0072f6f5 INC EBX */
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
    {   /* 0072f6f6 CMP EBX,EDI */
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
    if (c->eflags_cf) { c->eip = 0x72f6f8u; recomp_jump(c, 0x72f6e0u); return; }  /* 0072f6f8 JB 0x72f6e0 */
    c->eip = 0x72f6f8u; recomp_jump(c, 0x72f6fau); return;
}
__attribute__((noinline)) void fn_0072f6fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x50u));  /* 0072f6fa MOV EAX,dword ptr [ESI + 0x50] */
    {   /* 0072f6fd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f6ffu; recomp_jump(c, 0x72f723u); return; }  /* 0072f6ff JE 0x72f723 */
    c->eip = 0x72f6ffu; recomp_jump(c, 0x72f701u); return;
}
__attribute__((noinline)) void fn_0072f701(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0072f701 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0072f705 CMP dword ptr [EAX + 0xd8],0x401000c */
        uint32_t ad_ = (c->r[0] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x401000cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x72f70fu; recomp_jump(c, 0x72f723u); return; }  /* 0072f70f JA 0x72f723 */
    c->eip = 0x72f70fu; recomp_jump(c, 0x72f711u); return;
}
__attribute__((noinline)) void fn_0072f711(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0072f711 MOV EAX,dword ptr [ESI + 0x18] */
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0072f714 MOV ECX,dword ptr [ESI + 0x14] */
    c->r[2] = rd32(c->r[6]);  /* 0072f717 MOV EDX,dword ptr [ESI] */
    {   /* 0072f719 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f71a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f71b MOV ECX,ESI */
    {   /* 0072f71d CALL dword ptr [EDX + 0x9c] */
        uint32_t t_ = rd32((c->r[2] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72f723u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f71du; recomp_jump(c, 0x72f723u); return;
}
__attribute__((noinline)) void fn_0072f723(X86 *RECOMP_CTX c) {
    {   /* 0072f723 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072f724 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072f725 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0072f726 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0072f727 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072f728 RET 0x4 */
}
__attribute__((noinline)) void fn_0072f730(X86 *RECOMP_CTX c) {
    {   /* 0072f730 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072f731 MOV ESI,ECX */
    {   /* 0072f733 CALL 0x72f3e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f738u);
        recomp_call(c, 0x72f3e0u);
    }
    c->eip = 0x72f733u; recomp_jump(c, 0x72f738u); return;
}
__attribute__((noinline)) void fn_0072f738(X86 *RECOMP_CTX c) {
    {   /* 0072f738 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f73du; recomp_jump(c, 0x72f748u); return; }  /* 0072f73d JE 0x72f748 */
    c->eip = 0x72f73du; recomp_jump(c, 0x72f73fu); return;
}
__attribute__((noinline)) void fn_0072f73f(X86 *RECOMP_CTX c) {
    {   /* 0072f73f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f740 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f745u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x72f740u; recomp_jump(c, 0x72f745u); return;
}
__attribute__((noinline)) void fn_0072f745(X86 *RECOMP_CTX c) {
    {   /* 0072f745 ADD ESP,0x4 */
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
    c->eip = 0x72f745u; recomp_jump(c, 0x72f748u); return;
}
__attribute__((noinline)) void fn_0072f748(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0072f748 MOV EAX,ESI */
    {   /* 0072f74a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072f74b RET 0x4 */
}
__attribute__((noinline)) void fn_0072f750(X86 *RECOMP_CTX c) {
    {   /* 0072f750 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f752 PUSH 0x9891b9 */
        uint32_t v_ = 0x9891b9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0072f757 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0072f75d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0072f75e MOV dword ptr FS:[0x0],ESP */
    {   /* 0072f765 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f766 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f767 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f768 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f769 PUSH 0x5c */
        uint32_t v_ = 0x5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0072f76b MOV EDI,ECX */
    {   /* 0072f76d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f772u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x72f76du; recomp_jump(c, 0x72f772u); return;
}
__attribute__((noinline)) void fn_0072f772(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0072f772 MOV ESI,EAX */
    {   /* 0072f774 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0072f777 MOV dword ptr [ESP + 0xc],ESI */
    {   /* 0072f77b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f77d CMP ESI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0072f77f MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x72f783u; recomp_jump(c, 0x72f7c6u); return; }  /* 0072f783 JE 0x72f7c6 */
    c->eip = 0x72f783u; recomp_jump(c, 0x72f785u); return;
}
__attribute__((noinline)) void fn_0072f785(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0072f785 MOV ECX,ESI */
    {   /* 0072f787 CALL 0x72a1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f78cu);
        recomp_call(c, 0x72a1f0u);
    }
    c->eip = 0x72f787u; recomp_jump(c, 0x72f78cu); return;
}
__attribute__((noinline)) void fn_0072f78c(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3e478u));  /* 0072f78c MOV dword ptr [ESI],0xa3e478 */
    wr32((c->r[6] + 0x40u), (uint32_t)(0xa01980u));  /* 0072f792 MOV dword ptr [ESI + 0x40],0xa01980 */
    wr16((c->r[6] + 0x48u), (uint16_t)((uint16_t)c->r[3]));  /* 0072f799 MOV word ptr [ESI + 0x48],BX */
    wr16((c->r[6] + 0x4eu), (uint16_t)(0x1u));  /* 0072f79d MOV word ptr [ESI + 0x4e],0x1 */
    wr16((c->r[6] + 0x4au), (uint16_t)((uint16_t)c->r[3]));  /* 0072f7a3 MOV word ptr [ESI + 0x4a],BX */
    wr16((c->r[6] + 0x4cu), (uint16_t)((uint16_t)c->r[3]));  /* 0072f7a7 MOV word ptr [ESI + 0x4c],BX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 0072f7ab MOV dword ptr [ESI + 0x44],EBX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[3]));  /* 0072f7ae MOV dword ptr [ESI + 0x50],EBX */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[3]));  /* 0072f7b1 MOV dword ptr [ESI + 0x54],EBX */
    wr16((c->r[6] + 0x3cu), (uint16_t)((uint16_t)c->r[3]));  /* 0072f7b4 MOV word ptr [ESI + 0x3c],BX */
    wr8((c->r[6] + 0x58u), (uint8_t)((uint8_t)c->r[3]));  /* 0072f7b8 MOV byte ptr [ESI + 0x58],BL */
    wr8((c->r[6] + 0x59u), (uint8_t)((uint8_t)c->r[3]));  /* 0072f7bb MOV byte ptr [ESI + 0x59],BL */
    wr8((c->r[6] + 0x5au), (uint8_t)((uint8_t)c->r[3]));  /* 0072f7be MOV byte ptr [ESI + 0x5a],BL */
    wr8((c->r[6] + 0x5bu), (uint8_t)((uint8_t)c->r[3]));  /* 0072f7c1 MOV byte ptr [ESI + 0x5b],BL */
    c->eip = 0x72f7c4u; recomp_jump(c, 0x72f7c8u); return;  /* 0072f7c4 JMP 0x72f7c8 */
}
__attribute__((noinline)) void fn_0072f7c6(X86 *RECOMP_CTX c) {
    {   /* 0072f7c6 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x72f7c6u; recomp_jump(c, 0x72f7c8u); return;
}
__attribute__((noinline)) void fn_0072f7c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0072f7c8 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0072f7cc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f7cd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0072f7ce MOV ECX,EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 0072f7d0 MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 0072f7d8 CALL 0x72f4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f7ddu);
        recomp_call(c, 0x72f4a0u);
    }
    c->eip = 0x72f7d8u; recomp_jump(c, 0x72f7ddu); return;
}
__attribute__((noinline)) void fn_0072f7dd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0072f7dd MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0072f7e1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0072f7e2 MOV EAX,ESI */
    {   /* 0072f7e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072f7e5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0072f7e6 MOV dword ptr FS:[0x0],ECX */
    {   /* 0072f7ed ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072f7f0 RET 0x4 */
}
__attribute__((noinline)) void fn_0072f800(X86 *RECOMP_CTX c) {
    c->eip = 0x72f800u; recomp_jump(c, 0x741800u); return;  /* 0072f800 JMP 0x741800 */
}
__attribute__((noinline)) void fn_0072f810(X86 *RECOMP_CTX c) {
    {   /* 0072f810 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072f811 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0072f813 MOV EAX,dword ptr [ESI] */
    {   /* 0072f815 CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f818u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f815u; recomp_jump(c, 0x72f818u); return;
}
__attribute__((noinline)) void fn_0072f818(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0072f818 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0072f81c MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0072f820 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f821 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f822 MOV ECX,ESI */
    {   /* 0072f824 CALL 0x6fd390 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f829u);
        recomp_call(c, 0x6fd390u);
    }
    c->eip = 0x72f824u; recomp_jump(c, 0x72f829u); return;
}
__attribute__((noinline)) void fn_0072f829(X86 *RECOMP_CTX c) {
    {   /* 0072f829 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0072f82a RET 0x8 */
}
__attribute__((noinline)) void fn_0072f830(X86 *RECOMP_CTX c) {
    {   /* 0072f830 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072f831 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x100u))) & 0xffu);  /* 0072f833 MOV AL,byte ptr [ESI + 0x100] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x2u)) & 0xffu);  /* 0072f839 SHR AL,0x2 */
    {   /* 0072f83c TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f83eu; recomp_jump(c, 0x72f845u); return; }  /* 0072f83e JE 0x72f845 */
    c->eip = 0x72f83eu; recomp_jump(c, 0x72f840u); return;
}
__attribute__((noinline)) void fn_0072f840(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0072f840 MOV EDX,dword ptr [ESI] */
    {   /* 0072f842 CALL dword ptr [EDX + 0x74] */
        uint32_t t_ = rd32((c->r[2] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f845u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f842u; recomp_jump(c, 0x72f845u); return;
}
__attribute__((noinline)) void fn_0072f845(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0072f845 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0072f849 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f84a MOV ECX,ESI */
    {   /* 0072f84c CALL 0x6fd3c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f851u);
        recomp_call(c, 0x6fd3c0u);
    }
    c->eip = 0x72f84cu; recomp_jump(c, 0x72f851u); return;
}
__attribute__((noinline)) void fn_0072f851(X86 *RECOMP_CTX c) {
    {   /* 0072f851 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072f852 RET 0x4 */
}
__attribute__((noinline)) void fn_0072f860(X86 *RECOMP_CTX c) {
    {   /* 0072f860 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072f861 MOV ESI,ECX */
    {   /* 0072f863 CALL 0x706ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f868u);
        recomp_call(c, 0x706ab0u);
    }
    c->eip = 0x72f863u; recomp_jump(c, 0x72f868u); return;
}
__attribute__((noinline)) void fn_0072f868(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x280u))) & 0xffu);  /* 0072f868 MOV AL,byte ptr [ESI + 0x280] */
    {   /* 0072f86e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f870u; recomp_jump(c, 0x72f8a6u); return; }  /* 0072f870 JE 0x72f8a6 */
    c->eip = 0x72f870u; recomp_jump(c, 0x72f872u); return;
}
__attribute__((noinline)) void fn_0072f872(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb482d0u);  /* 0072f872 MOV ECX,dword ptr [0xb482d0] */
    c->r[0] = (c->r[6] + 0x170u);  /* 0072f878 LEA EAX,dword ptr [ESI + 0x170] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0072f87e MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb482d4u);  /* 0072f880 MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0072f886 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xb482d8u);  /* 0072f889 MOV ECX,dword ptr [0xb482d8] */
    {   /* 0072f88f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0072f890 MOV dword ptr [EAX + 0x8],ECX */
    c->r[7] = (c->r[6] + 0x14cu);  /* 0072f893 LEA EDI,dword ptr [ESI + 0x14c] */
    c->r[1] = 0x9u;  /* 0072f899 MOV ECX,0x9 */
    c->r[6] = 0xad0b10u;  /* 0072f89e MOV ESI,0xad0b10 */
    rep_movsd(c);  /* 0072f8a3 MOVSD.REP */
    {   /* 0072f8a5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x72f8a5u; recomp_jump(c, 0x72f8a6u); return;
}
__attribute__((noinline)) void fn_0072f8a6(X86 *RECOMP_CTX c) {
    {   /* 0072f8a6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072f8a7 RET */
}
__attribute__((noinline)) void fn_0072f8b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0072f8b0 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0072f8b4 MOV EDX,dword ptr [ESP + 0xc] */
    wr8(c->r[0], (uint8_t)(0x1u));  /* 0072f8b8 MOV byte ptr [EAX],0x1 */
    {   /* 0072f8bb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(c->r[2], (uint8_t)(0x0u));  /* 0072f8bc MOV byte ptr [EDX],0x0 */
    {   /* 0072f8bf CMP byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f8c2u; recomp_jump(c, 0x72f8cdu); return; }  /* 0072f8c2 JE 0x72f8cd */
    c->eip = 0x72f8c2u; recomp_jump(c, 0x72f8c4u); return;
}
__attribute__((noinline)) void fn_0072f8c4(X86 *RECOMP_CTX c) {
    {   /* 0072f8c4 OR byte ptr [ECX + 0x100],0x2 */
        uint32_t ad_ = (c->r[1] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x2u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x72f8cbu; recomp_jump(c, 0x72f8d4u); return;  /* 0072f8cb JMP 0x72f8d4 */
}
__attribute__((noinline)) void fn_0072f8cd(X86 *RECOMP_CTX c) {
    {   /* 0072f8cd AND byte ptr [ECX + 0x100],0xfd */
        uint32_t ad_ = (c->r[1] + 0x100u);
        uint32_t r_ = (rd8(ad_) & 0xfdu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x72f8cdu; recomp_jump(c, 0x72f8d4u); return;
}
__attribute__((noinline)) void fn_0072f8d4(X86 *RECOMP_CTX c) {
    {   /* 0072f8d4 OR byte ptr [ECX + 0x100],0xc */
        uint32_t ad_ = (c->r[1] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0xcu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[2])) & 0xffu);  /* 0072f8db MOV BL,byte ptr [EDX] */
    {   /* 0072f8dd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[1] + 0x100u))) & 0xffffu);  /* 0072f8df MOV AX,word ptr [ECX + 0x100] */
    {   /* 0072f8e6 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f8e8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x72f8e9u; recomp_jump(c, 0x72f8f8u); return; }  /* 0072f8e9 JE 0x72f8f8 */
    c->eip = 0x72f8e9u; recomp_jump(c, 0x72f8ebu); return;
}
__attribute__((noinline)) void fn_0072f8eb(X86 *RECOMP_CTX c) {
    {   /* 0072f8eb OR EAX,0x10 */
        uint32_t r_ = (c->r[0] | 0x10u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[1] + 0x100u), (uint16_t)((uint16_t)c->r[0]));  /* 0072f8ee MOV word ptr [ECX + 0x100],AX */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0072f8f5 RET 0xc */
}
__attribute__((noinline)) void fn_0072f8f8(X86 *RECOMP_CTX c) {
    {   /* 0072f8f8 AND EAX,0xffef */
        uint32_t r_ = (c->r[0] & 0xffefu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[1] + 0x100u), (uint16_t)((uint16_t)c->r[0]));  /* 0072f8fd MOV word ptr [ECX + 0x100],AX */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0072f904 RET 0xc */
}
__attribute__((noinline)) void fn_0072f910(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0072f910 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0072f913 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f914 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f916 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72f918u; recomp_jump(c, 0x72f92du); return; }  /* 0072f918 JBE 0x72f92d */
    c->eip = 0x72f918u; recomp_jump(c, 0x72f91au); return;
}
__attribute__((noinline)) void fn_0072f91a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 0072f91a MOV ESI,dword ptr [ECX + 0x8] */
    c->r[1] = c->r[6];  /* 0072f91d MOV ECX,ESI */
    ;  /* 0072f91f NOP */
    c->eip = 0x72f91fu; recomp_jump(c, 0x72f920u); return;
}
__attribute__((noinline)) void fn_0072f920(X86 *RECOMP_CTX c) {
    {   /* 0072f920 CMP dword ptr [ECX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x72f923u; recomp_jump(c, 0x72f931u); return; }  /* 0072f923 JNE 0x72f931 */
    c->eip = 0x72f923u; recomp_jump(c, 0x72f925u); return;
}
__attribute__((noinline)) void fn_0072f925(X86 *RECOMP_CTX c) {
    {   /* 0072f925 INC EAX */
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
    {   /* 0072f926 ADD ECX,0x4 */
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
    {   /* 0072f929 CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x72f92bu; recomp_jump(c, 0x72f920u); return; }  /* 0072f92b JB 0x72f920 */
    c->eip = 0x72f92bu; recomp_jump(c, 0x72f92du); return;
}
__attribute__((noinline)) void fn_0072f92d(X86 *RECOMP_CTX c) {
    {   /* 0072f92d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f92f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072f930 RET */
}
__attribute__((noinline)) void fn_0072f931(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 0072f931 MOV EAX,dword ptr [ESI + EAX*0x4] */
    {   /* 0072f934 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072f935 RET */
}
__attribute__((noinline)) void fn_0072f940(X86 *RECOMP_CTX c) {
    {   /* 0072f940 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f945 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072f946 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa3e524u));  /* 0072f948 MOV dword ptr [ESI],0xa3e524 */
    if (c->eflags_zf) { c->eip = 0x72f94eu; recomp_jump(c, 0x72f959u); return; }  /* 0072f94e JE 0x72f959 */
    c->eip = 0x72f94eu; recomp_jump(c, 0x72f950u); return;
}
__attribute__((noinline)) void fn_0072f950(X86 *RECOMP_CTX c) {
    {   /* 0072f950 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f951 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f956u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x72f951u; recomp_jump(c, 0x72f956u); return;
}
__attribute__((noinline)) void fn_0072f956(X86 *RECOMP_CTX c) {
    {   /* 0072f956 ADD ESP,0x4 */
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
    c->eip = 0x72f956u; recomp_jump(c, 0x72f959u); return;
}
__attribute__((noinline)) void fn_0072f959(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0072f959 MOV EAX,ESI */
    {   /* 0072f95b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072f95c RET 0x4 */
}
__attribute__((noinline)) void fn_0072f960(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb48e48u)) & 0xffu);  /* 0072f960 MOV AL,byte ptr [0xb48e48] */
    {   /* 0072f965 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072f967 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0072f968 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0072f96c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f96d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0072f96e MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x72f970u; recomp_jump(c, 0x72f9d6u); return; }  /* 0072f970 JE 0x72f9d6 */
    c->eip = 0x72f970u; recomp_jump(c, 0x72f972u); return;
}
__attribute__((noinline)) void fn_0072f972(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae8018u);  /* 0072f972 MOV EAX,dword ptr [0xae8018] */
    {   /* 0072f977 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f979u; recomp_jump(c, 0x72f9d6u); return; }  /* 0072f979 JE 0x72f9d6 */
    c->eip = 0x72f979u; recomp_jump(c, 0x72f97bu); return;
}
__attribute__((noinline)) void fn_0072f97b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x1b0u))) & 0xffu);  /* 0072f97b MOV CL,byte ptr [EAX + 0x1b0] */
    {   /* 0072f981 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f983u; recomp_jump(c, 0x72f9d6u); return; }  /* 0072f983 JE 0x72f9d6 */
    c->eip = 0x72f983u; recomp_jump(c, 0x72f985u); return;
}
__attribute__((noinline)) void fn_0072f985(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x208u));  /* 0072f985 MOV EAX,dword ptr [EDI + 0x208] */
    fpush(c, (double)rdf32((c->r[0] + 0x18u)));  /* 0072f98b FLD float ptr [EAX + 0x18] */
    {   /* 0072f98e FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0072f994 FNSTSW AX */
    {   /* 0072f996 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f999u; recomp_jump(c, 0x72f9d6u); return; }  /* 0072f999 JNE 0x72f9d6 */
    c->eip = 0x72f999u; recomp_jump(c, 0x72f99bu); return;
}
__attribute__((noinline)) void fn_0072f99b(X86 *RECOMP_CTX c) {
    {   /* 0072f99b CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x72f9a1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f99bu; recomp_jump(c, 0x72f9a1u); return;
}
__attribute__((noinline)) void fn_0072f9a1(X86 *RECOMP_CTX c) {
    {   /* 0072f9a1 CMP EAX,dword ptr [0xb48e4c] */
        uint32_t a_ = c->r[0], b_ = rd32(0xb48e4cu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f9a7u; recomp_jump(c, 0x72f9d6u); return; }  /* 0072f9a7 JNE 0x72f9d6 */
    c->eip = 0x72f9a7u; recomp_jump(c, 0x72f9a9u); return;
}
__attribute__((noinline)) void fn_0072f9a9(X86 *RECOMP_CTX c) {
    {   /* 0072f9a9 CALL 0x7b47e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f9aeu);
        recomp_call(c, 0x7b47e0u);
    }
    c->eip = 0x72f9a9u; recomp_jump(c, 0x72f9aeu); return;
}
__attribute__((noinline)) void fn_0072f9ae(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0072f9ae MOV ESI,EAX */
    {   /* 0072f9b0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72f9b2u; recomp_jump(c, 0x72f9d6u); return; }  /* 0072f9b2 JE 0x72f9d6 */
    c->eip = 0x72f9b2u; recomp_jump(c, 0x72f9b4u); return;
}
__attribute__((noinline)) void fn_0072f9b4(X86 *RECOMP_CTX c) {
    {   /* 0072f9b4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f9b5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f9b6 MOV ECX,ESI */
    {   /* 0072f9b8 CALL 0x7b44f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72f9bdu);
        recomp_call(c, 0x7b44f0u);
    }
    c->eip = 0x72f9b8u; recomp_jump(c, 0x72f9bdu); return;
}
__attribute__((noinline)) void fn_0072f9bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8018u);  /* 0072f9bd MOV ECX,dword ptr [0xae8018] */
    c->r[2] = rd32(c->r[1]);  /* 0072f9c3 MOV EDX,dword ptr [ECX] */
    {   /* 0072f9c5 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f9c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f9c8 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72f9cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f9c8u; recomp_jump(c, 0x72f9cbu); return;
}
__attribute__((noinline)) void fn_0072f9cb(X86 *RECOMP_CTX c) {
    {   /* 0072f9cb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72f9cdu; recomp_jump(c, 0x72f9e1u); return; }  /* 0072f9cd JNE 0x72f9e1 */
    c->eip = 0x72f9cdu; recomp_jump(c, 0x72f9cfu); return;
}
__attribute__((noinline)) void fn_0072f9cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0072f9cf MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0072f9d1 MOV ECX,ESI */
    {   /* 0072f9d3 CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x72f9d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f9d3u; recomp_jump(c, 0x72f9d6u); return;
}
__attribute__((noinline)) void fn_0072f9d6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0072f9d6 MOV EDX,dword ptr [EDI] */
    {   /* 0072f9d8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0072f9d9 MOV ECX,EDI */
    {   /* 0072f9db CALL dword ptr [EDX + 0x9c] */
        uint32_t t_ = rd32((c->r[2] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72f9e1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72f9dbu; recomp_jump(c, 0x72f9e1u); return;
}
__attribute__((noinline)) void fn_0072f9e1(X86 *RECOMP_CTX c) {
    {   /* 0072f9e1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072f9e2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072f9e3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072f9e4 RET 0x4 */
}
__attribute__((noinline)) void fn_0072f9f0(X86 *RECOMP_CTX c) {
    {   /* 0072f9f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072f9f1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0072f9f2 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x208u));  /* 0072f9f4 MOV ESI,dword ptr [EDI + 0x208] */
    c->r[0] = rd32(c->r[6]);  /* 0072f9fa MOV EAX,dword ptr [ESI] */
    {   /* 0072f9fc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072f9fe MOV ECX,ESI */
    {   /* 0072fa00 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72fa03u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fa00u; recomp_jump(c, 0x72fa03u); return;
}
__attribute__((noinline)) void fn_0072fa03(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0x64u), (uint16_t)(0x0u));  /* 0072fa03 MOV word ptr [ESI + 0x64],0x0 */
    wr16((c->r[6] + 0x66u), (uint16_t)(0x0u));  /* 0072fa09 MOV word ptr [ESI + 0x66],0x0 */
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 0072fa0f FLD float ptr [0xa3a9dc] */
    c->r[6] = rd32((c->r[7] + 0x288u));  /* 0072fa15 MOV ESI,dword ptr [EDI + 0x288] */
    fset(c, 0, -(ST(c, 0)));  /* 0072fa1b FCHS */
    {   /* 0072fa1d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072fa1f FSTP float ptr [EDI + 0x2a8] */
        wrf32((c->r[7] + 0x2a8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x72fa25u; recomp_jump(c, 0x72fa38u); return; }  /* 0072fa25 JE 0x72fa38 */
    c->eip = 0x72fa25u; recomp_jump(c, 0x72fa27u); return;
}
__attribute__((noinline)) void fn_0072fa27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0072fa27 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 0072fa2a MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0072fa2c LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 0072fa2f MOV ESI,dword ptr [ESI] */
    {   /* 0072fa31 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x72fa34u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fa31u; recomp_jump(c, 0x72fa34u); return;
}
__attribute__((noinline)) void fn_0072fa34(X86 *RECOMP_CTX c) {
    {   /* 0072fa34 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fa36u; recomp_jump(c, 0x72fa27u); return; }  /* 0072fa36 JNE 0x72fa27 */
    c->eip = 0x72fa36u; recomp_jump(c, 0x72fa38u); return;
}
__attribute__((noinline)) void fn_0072fa38(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0xcu));  /* 0072fa38 MOV ESI,dword ptr [EDI + 0xc] */
    {   /* 0072fa3b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fa3du; recomp_jump(c, 0x72fa79u); return; }  /* 0072fa3d JE 0x72fa79 */
    c->eip = 0x72fa3du; recomp_jump(c, 0x72fa3fu); return;
}
__attribute__((noinline)) void fn_0072fa3f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0072fa3f MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0072fa41 MOV ECX,ESI */
    {   /* 0072fa43 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x72fa46u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fa43u; recomp_jump(c, 0x72fa46u); return;
}
__attribute__((noinline)) void fn_0072fa46(X86 *RECOMP_CTX c) {
    {   /* 0072fa46 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fa48u; recomp_jump(c, 0x72fa5eu); return; }  /* 0072fa48 JE 0x72fa5e */
    c->eip = 0x72fa48u; recomp_jump(c, 0x72fa4au); return;
}
__attribute__((noinline)) void fn_0072fa4a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0072fa4a LEA EBX,dword ptr [EBX] */
    c->eip = 0x72fa4au; recomp_jump(c, 0x72fa50u); return;
}
__attribute__((noinline)) void fn_0072fa50(X86 *RECOMP_CTX c) {
    {   /* 0072fa50 CMP EAX,0xb4d070 */
        uint32_t a_ = c->r[0], b_ = 0xb4d070u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fa55u; recomp_jump(c, 0x72fa7cu); return; }  /* 0072fa55 JE 0x72fa7c */
    c->eip = 0x72fa55u; recomp_jump(c, 0x72fa57u); return;
}
__attribute__((noinline)) void fn_0072fa57(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0072fa57 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0072fa5a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fa5cu; recomp_jump(c, 0x72fa50u); return; }  /* 0072fa5c JNE 0x72fa50 */
    c->eip = 0x72fa5cu; recomp_jump(c, 0x72fa5eu); return;
}
__attribute__((noinline)) void fn_0072fa5e(X86 *RECOMP_CTX c) {
    {   /* 0072fa5e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x72fa5eu; recomp_jump(c, 0x72fa60u); return;
}
__attribute__((noinline)) void fn_0072fa60(X86 *RECOMP_CTX c) {
    {   /* 0072fa60 NEG AL */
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
    {   /* 0072fa62 SBB EAX,EAX */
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
    {   /* 0072fa64 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fa66u; recomp_jump(c, 0x72fa72u); return; }  /* 0072fa66 JE 0x72fa72 */
    c->eip = 0x72fa66u; recomp_jump(c, 0x72fa68u); return;
}
__attribute__((noinline)) void fn_0072fa68(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0072fa68 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0072fa6a MOV ECX,EAX */
    {   /* 0072fa6c CALL dword ptr [EDX + 0xa8] */
        uint32_t t_ = rd32((c->r[2] + 0xa8u));
        c->r[4] -= 4; wr32(c->r[4], 0x72fa72u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fa6cu; recomp_jump(c, 0x72fa72u); return;
}
__attribute__((noinline)) void fn_0072fa72(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x34u));  /* 0072fa72 MOV ESI,dword ptr [ESI + 0x34] */
    {   /* 0072fa75 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fa77u; recomp_jump(c, 0x72fa3fu); return; }  /* 0072fa77 JNE 0x72fa3f */
    c->eip = 0x72fa77u; recomp_jump(c, 0x72fa79u); return;
}
__attribute__((noinline)) void fn_0072fa79(X86 *RECOMP_CTX c) {
    {   /* 0072fa79 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072fa7a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072fa7b RET */
}
__attribute__((noinline)) void fn_0072fa7c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0072fa7c MOV AL,0x1 */
    c->eip = 0x72fa7eu; recomp_jump(c, 0x72fa60u); return;  /* 0072fa7e JMP 0x72fa60 */
}
__attribute__((noinline)) void fn_0072fa80(X86 *RECOMP_CTX c) {
    {   /* 0072fa80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x288u));  /* 0072fa81 MOV ESI,dword ptr [ECX + 0x288] */
    {   /* 0072fa87 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072fa89 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x208u));  /* 0072fa8a MOV EDI,dword ptr [ECX + 0x208] */
    if (c->eflags_zf) { c->eip = 0x72fa90u; recomp_jump(c, 0x72faabu); return; }  /* 0072fa90 JE 0x72faab */
    c->eip = 0x72fa90u; recomp_jump(c, 0x72fa92u); return;
}
__attribute__((noinline)) void fn_0072fa92(X86 *RECOMP_CTX c) {
    {   /* 0072fa92 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0072fa93 MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x72fa93u; recomp_jump(c, 0x72fa97u); return;
}
__attribute__((noinline)) void fn_0072fa97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0072fa97 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0072fa9a LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 0072fa9d MOV EAX,dword ptr [ECX] */
    c->r[6] = rd32(c->r[6]);  /* 0072fa9f MOV ESI,dword ptr [ESI] */
    {   /* 0072faa1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072faa2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072faa3 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x72faa6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72faa3u; recomp_jump(c, 0x72faa6u); return;
}
__attribute__((noinline)) void fn_0072faa6(X86 *RECOMP_CTX c) {
    {   /* 0072faa6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72faa8u; recomp_jump(c, 0x72fa97u); return; }  /* 0072faa8 JNE 0x72fa97 */
    c->eip = 0x72faa8u; recomp_jump(c, 0x72faaau); return;
}
__attribute__((noinline)) void fn_0072faaa(X86 *RECOMP_CTX c) {
    {   /* 0072faaa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x72faaau; recomp_jump(c, 0x72faabu); return;
}
__attribute__((noinline)) void fn_0072faab(X86 *RECOMP_CTX c) {
    {   /* 0072faab POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072faac POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072faad RET 0x4 */
}
__attribute__((noinline)) void fn_0072fab0(X86 *RECOMP_CTX c) {
    {   /* 0072fab0 SUB ESP,0xc */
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
    {   /* 0072fab3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072fab4 MOV ESI,ECX */
    {   /* 0072fab6 CALL 0x741880 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fabbu);
        recomp_call(c, 0x741880u);
    }
    c->eip = 0x72fab6u; recomp_jump(c, 0x72fabbu); return;
}
__attribute__((noinline)) void fn_0072fabb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x280u))) & 0xffu);  /* 0072fabb MOV AL,byte ptr [ESI + 0x280] */
    {   /* 0072fac1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fac3u; recomp_jump(c, 0x72fb2fu); return; }  /* 0072fac3 JE 0x72fb2f */
    c->eip = 0x72fac3u; recomp_jump(c, 0x72fac5u); return;
}
__attribute__((noinline)) void fn_0072fac5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x208u));  /* 0072fac5 MOV ECX,dword ptr [ESI + 0x208] */
    fpush(c, (double)rdf32((c->r[6] + 0x17cu)));  /* 0072facb FLD float ptr [ESI + 0x17c] */
    {   /* 0072fad1 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    fpush_st(c, 0);  /* 0072fad4 FLD ST0 */
    c->r[0] = (c->r[6] + 0x108u);  /* 0072fad6 LEA EAX,dword ptr [ESI + 0x108] */
    {   /* 0072fadc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[1]);  /* 0072fadd MOV EDI,dword ptr [ECX] */
    c->r[2] = c->r[0];  /* 0072fadf MOV EDX,EAX */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 0072fae1 MOV dword ptr [EDX],EDI */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 0072fae3 MOV EDI,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[7]));  /* 0072fae6 MOV dword ptr [EDX + 0x4],EDI */
    c->r[7] = rd32((c->r[1] + 0x8u));  /* 0072fae9 MOV EDI,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[7]));  /* 0072faec MOV dword ptr [EDX + 0x8],EDI */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 0072faef MOV ECX,dword ptr [ECX + 0xc] */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 0072faf2 MOV dword ptr [EDX + 0xc],ECX */
    {   /* 0072faf5 FMUL float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0072faf7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072faf8 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0072fafc MOV ECX,dword ptr [ESP + 0x4] */
    fpush_st(c, 0);  /* 0072fb00 FLD ST0 */
    {   /* 0072fb02 FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0072fb05 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0072fb09 FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0072fb0c FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[6] + 0x114u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x17cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0072fb1c MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0072fb1e MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0072fb22 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0072fb25 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0072fb29 FSTP float ptr [EAX + 0xc] */
        wrf32((c->r[0] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0072fb2c MOV dword ptr [EDX + 0x8],ECX */
    c->eip = 0x72fb2cu; recomp_jump(c, 0x72fb2fu); return;
}
__attribute__((noinline)) void fn_0072fb2f(X86 *RECOMP_CTX c) {
    {   /* 0072fb2f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072fb30 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072fb33 RET */
}
__attribute__((noinline)) void fn_0072fb40(X86 *RECOMP_CTX c) {
    {   /* 0072fb40 SUB ESP,0x10 */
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
    {   /* 0072fb43 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fb44 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 0072fb45 MOV EBP,dword ptr [ESP + 0x1c] */
    {   /* 0072fb49 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fb4a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0072fb4b MOV EDI,ECX */
    {   /* 0072fb4d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0072fb4e MOV dword ptr [ESP + 0x18],EDI */
    {   /* 0072fb52 CALL 0x741e30 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fb57u);
        recomp_call(c, 0x741e30u);
    }
    c->eip = 0x72fb52u; recomp_jump(c, 0x72fb57u); return;
}
__attribute__((noinline)) void fn_0072fb57(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0072fb57 MOV ECX,dword ptr [EBP] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0072fb5a LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0072fb5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fb5f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fb60 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fb65u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x72fb60u; recomp_jump(c, 0x72fb65u); return;
}
__attribute__((noinline)) void fn_0072fb65(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x298u));  /* 0072fb65 MOV ECX,dword ptr [EDI + 0x298] */
    {   /* 0072fb6b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072fb6d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72fb6fu; recomp_jump(c, 0x72fb91u); return; }  /* 0072fb6f JBE 0x72fb91 */
    c->eip = 0x72fb6fu; recomp_jump(c, 0x72fb71u); return;
}
__attribute__((noinline)) void fn_0072fb71(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x29cu));  /* 0072fb71 MOV ESI,dword ptr [EDI + 0x29c] */
    c->r[2] = c->r[6];  /* 0072fb77 MOV EDX,ESI */
    c->r[4] = c->r[4];  /* 0072fb79 LEA ESP,dword ptr [ESP] */
    c->eip = 0x72fb79u; recomp_jump(c, 0x72fb80u); return;
}
__attribute__((noinline)) void fn_0072fb80(X86 *RECOMP_CTX c) {
    {   /* 0072fb80 CMP dword ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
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
    if (!c->eflags_zf) { c->eip = 0x72fb83u; recomp_jump(c, 0x72fc20u); return; }  /* 0072fb83 JNE 0x72fc20 */
    c->eip = 0x72fb83u; recomp_jump(c, 0x72fb89u); return;
}
__attribute__((noinline)) void fn_0072fb89(X86 *RECOMP_CTX c) {
    {   /* 0072fb89 INC EAX */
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
    {   /* 0072fb8a ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    {   /* 0072fb8d CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x72fb8fu; recomp_jump(c, 0x72fb80u); return; }  /* 0072fb8f JB 0x72fb80 */
    c->eip = 0x72fb8fu; recomp_jump(c, 0x72fb91u); return;
}
__attribute__((noinline)) void fn_0072fb91(X86 *RECOMP_CTX c) {
    {   /* 0072fb91 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x72fb91u; recomp_jump(c, 0x72fb93u); return;
}
__attribute__((noinline)) void fn_0072fb93(X86 *RECOMP_CTX c) {
    {   /* 0072fb93 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 0072fb95 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x72fb97u; recomp_jump(c, 0x72fc52u); return; }  /* 0072fb97 JE 0x72fc52 */
    c->eip = 0x72fb97u; recomp_jump(c, 0x72fb9du); return;
}
__attribute__((noinline)) void fn_0072fb9d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0072fb9d MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0072fba1 ADD ECX,0x294 */
        uint32_t a_ = c->r[1], b_ = 0x294u;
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0072fba7 MOV dword ptr [ESP + 0x1c],ECX */
    c->eip = 0x72fbabu; recomp_jump(c, 0x72fbb0u); return;  /* 0072fbab JMP 0x72fbb0 */
}
__attribute__((noinline)) void fn_0072fbb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0072fbb0 MOV EAX,dword ptr [EBX + 0x4] */
    c->r[5] = rd32((c->r[3] + 0x8u));  /* 0072fbb3 MOV EBP,dword ptr [EBX + 0x8] */
    c->r[3] = rd32(c->r[3]);  /* 0072fbb6 MOV EBX,dword ptr [EBX] */
    {   /* 0072fbb8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0072fbba MOV dword ptr [ESP + 0x18],EAX */
    if (!c->eflags_zf) { c->eip = 0x72fbbeu; recomp_jump(c, 0x72fbf0u); return; }  /* 0072fbbe JNE 0x72fbf0 */
    c->eip = 0x72fbbeu; recomp_jump(c, 0x72fbc0u); return;
}
__attribute__((noinline)) void fn_0072fbc0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x294u));  /* 0072fbc0 MOV EDX,dword ptr [EDI + 0x294] */
    c->r[6] = (c->r[7] + 0x294u);  /* 0072fbc6 LEA ESI,dword ptr [EDI + 0x294] */
    {   /* 0072fbcc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072fbcd MOV ECX,ESI */
    {   /* 0072fbcf CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x72fbd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fbcfu; recomp_jump(c, 0x72fbd2u); return;
}
__attribute__((noinline)) void fn_0072fbd2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0072fbd2 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0072fbd5 INC EAX */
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
    {   /* 0072fbd6 CMP EAX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x72fbd8u; recomp_jump(c, 0x72fbeeu); return; }  /* 0072fbd8 JAE 0x72fbee */
    c->eip = 0x72fbd8u; recomp_jump(c, 0x72fbdau); return;
}
__attribute__((noinline)) void fn_0072fbda(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0072fbda MOV ECX,dword ptr [ESI + 0x8] */
    c->r[1] = (c->r[1] + c->r[0] * 4u);  /* 0072fbdd LEA ECX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x72fbddu; recomp_jump(c, 0x72fbe0u); return;
}
__attribute__((noinline)) void fn_0072fbe0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[1]);  /* 0072fbe0 MOV EBX,dword ptr [ECX] */
    {   /* 0072fbe2 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fbe4u; recomp_jump(c, 0x72fbf0u); return; }  /* 0072fbe4 JNE 0x72fbf0 */
    c->eip = 0x72fbe4u; recomp_jump(c, 0x72fbe6u); return;
}
__attribute__((noinline)) void fn_0072fbe6(X86 *RECOMP_CTX c) {
    {   /* 0072fbe6 INC EAX */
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
    {   /* 0072fbe7 ADD ECX,0x4 */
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
    {   /* 0072fbea CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x72fbecu; recomp_jump(c, 0x72fbe0u); return; }  /* 0072fbec JB 0x72fbe0 */
    c->eip = 0x72fbecu; recomp_jump(c, 0x72fbeeu); return;
}
__attribute__((noinline)) void fn_0072fbee(X86 *RECOMP_CTX c) {
    {   /* 0072fbee XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x72fbeeu; recomp_jump(c, 0x72fbf0u); return;
}
__attribute__((noinline)) void fn_0072fbf0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0072fbf0 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[6] = rd32(c->r[2]);  /* 0072fbf4 MOV ESI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[6]);  /* 0072fbf6 MOV EAX,dword ptr [ESI] */
    {   /* 0072fbf8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072fbf9 MOV ECX,ESI */
    {   /* 0072fbfb CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x72fbfeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fbfbu; recomp_jump(c, 0x72fbfeu); return;
}
__attribute__((noinline)) void fn_0072fbfe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0072fbfe MOV ECX,dword ptr [ESI + 0x8] */
    c->r[7] = rd32((c->r[1] + c->r[0] * 4u));  /* 0072fc01 MOV EDI,dword ptr [ECX + EAX*0x4] */
    {   /* 0072fc04 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fc06u; recomp_jump(c, 0x72fc2fu); return; }  /* 0072fc06 JE 0x72fc2f */
    c->eip = 0x72fc06u; recomp_jump(c, 0x72fc08u); return;
}
__attribute__((noinline)) void fn_0072fc08(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0072fc08 MOV EAX,dword ptr [EDI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 0072fc0b MOV EDX,dword ptr [ESI] */
    {   /* 0072fc0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fc0e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072fc0f MOV ECX,ESI */
    {   /* 0072fc11 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x72fc14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fc11u; recomp_jump(c, 0x72fc14u); return;
}
__attribute__((noinline)) void fn_0072fc14(X86 *RECOMP_CTX c) {
    {   /* 0072fc14 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fc16u; recomp_jump(c, 0x72fc28u); return; }  /* 0072fc16 JNE 0x72fc28 */
    c->eip = 0x72fc16u; recomp_jump(c, 0x72fc18u); return;
}
__attribute__((noinline)) void fn_0072fc18(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 0072fc18 MOV EDI,dword ptr [EDI] */
    {   /* 0072fc1a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fc1cu; recomp_jump(c, 0x72fc08u); return; }  /* 0072fc1c JNE 0x72fc08 */
    c->eip = 0x72fc1cu; recomp_jump(c, 0x72fc1eu); return;
}
__attribute__((noinline)) void fn_0072fc1e(X86 *RECOMP_CTX c) {
    c->eip = 0x72fc1eu; recomp_jump(c, 0x72fc2fu); return;  /* 0072fc1e JMP 0x72fc2f */
}
__attribute__((noinline)) void fn_0072fc20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 0072fc20 MOV EAX,dword ptr [ESI + EAX*0x4] */
    c->eip = 0x72fc23u; recomp_jump(c, 0x72fb93u); return;  /* 0072fc23 JMP 0x72fb93 */
}
__attribute__((noinline)) void fn_0072fc28(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0072fc28 MOV ECX,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0072fc2b MOV dword ptr [ESP + 0x10],ECX */
    c->eip = 0x72fc2bu; recomp_jump(c, 0x72fc2fu); return;
}
__attribute__((noinline)) void fn_0072fc2f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0072fc2f MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0072fc33 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0072fc37 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0072fc3b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fc3c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fc3d CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fc42u);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x72fc3du; recomp_jump(c, 0x72fc42u); return;
}
__attribute__((noinline)) void fn_0072fc42(X86 *RECOMP_CTX c) {
    {   /* 0072fc42 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0072fc44 MOV EDI,dword ptr [ESP + 0x14] */
    if (!c->eflags_zf) { c->eip = 0x72fc48u; recomp_jump(c, 0x72fbb0u); return; }  /* 0072fc48 JNE 0x72fbb0 */
    c->eip = 0x72fc48u; recomp_jump(c, 0x72fc4eu); return;
}
__attribute__((noinline)) void fn_0072fc4e(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0072fc4e MOV EBP,dword ptr [ESP + 0x24] */
    c->eip = 0x72fc4eu; recomp_jump(c, 0x72fc52u); return;
}
__attribute__((noinline)) void fn_0072fc52(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x288u));  /* 0072fc52 MOV ESI,dword ptr [EDI + 0x288] */
    {   /* 0072fc58 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fc5au; recomp_jump(c, 0x72fc72u); return; }  /* 0072fc5a JE 0x72fc72 */
    c->eip = 0x72fc5au; recomp_jump(c, 0x72fc5cu); return;
}
__attribute__((noinline)) void fn_0072fc5c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0072fc5c LEA ESP,dword ptr [ESP] */
    c->eip = 0x72fc5cu; recomp_jump(c, 0x72fc60u); return;
}
__attribute__((noinline)) void fn_0072fc60(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0072fc60 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 0072fc63 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0072fc65 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 0072fc68 MOV ESI,dword ptr [ESI] */
    {   /* 0072fc6a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fc6b CALL dword ptr [EDX + 0x38] */
        uint32_t t_ = rd32((c->r[2] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x72fc6eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fc6bu; recomp_jump(c, 0x72fc6eu); return;
}
__attribute__((noinline)) void fn_0072fc6e(X86 *RECOMP_CTX c) {
    {   /* 0072fc6e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fc70u; recomp_jump(c, 0x72fc60u); return; }  /* 0072fc70 JNE 0x72fc60 */
    c->eip = 0x72fc70u; recomp_jump(c, 0x72fc72u); return;
}
__attribute__((noinline)) void fn_0072fc72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x208u));  /* 0072fc72 MOV ECX,dword ptr [EDI + 0x208] */
    c->r[0] = rd32(c->r[1]);  /* 0072fc78 MOV EAX,dword ptr [ECX] */
    {   /* 0072fc7a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fc7b CALL dword ptr [EAX + 0x38] */
        uint32_t t_ = rd32((c->r[0] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x72fc7eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fc7bu; recomp_jump(c, 0x72fc7eu); return;
}
__attribute__((noinline)) void fn_0072fc7e(X86 *RECOMP_CTX c) {
    {   /* 0072fc7e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072fc7f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072fc80 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0072fc81 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0072fc82 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072fc85 RET 0x4 */
}
__attribute__((noinline)) void fn_0072fc90(X86 *RECOMP_CTX c) {
    {   /* 0072fc90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fc91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0072fc92 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0072fc96 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072fc97 MOV ESI,ECX */
    {   /* 0072fc99 CALL 0x72c370 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fc9eu);
        recomp_call(c, 0x72c370u);
    }
    c->eip = 0x72fc99u; recomp_jump(c, 0x72fc9eu); return;
}
__attribute__((noinline)) void fn_0072fc9e(X86 *RECOMP_CTX c) {
    {   /* 0072fc9e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fca0u; recomp_jump(c, 0x72fca7u); return; }  /* 0072fca0 JNE 0x72fca7 */
    c->eip = 0x72fca0u; recomp_jump(c, 0x72fca2u); return;
}
__attribute__((noinline)) void fn_0072fca2(X86 *RECOMP_CTX c) {
    {   /* 0072fca2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072fca3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072fca4 RET 0x4 */
}
__attribute__((noinline)) void fn_0072fca7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x288u));  /* 0072fca7 MOV ESI,dword ptr [ESI + 0x288] */
    {   /* 0072fcad TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fcafu; recomp_jump(c, 0x72fcc3u); return; }  /* 0072fcaf JE 0x72fcc3 */
    c->eip = 0x72fcafu; recomp_jump(c, 0x72fcb1u); return;
}
__attribute__((noinline)) void fn_0072fcb1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0072fcb1 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0072fcb4 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 0072fcb7 MOV EAX,dword ptr [ECX] */
    c->r[6] = rd32(c->r[6]);  /* 0072fcb9 MOV ESI,dword ptr [ESI] */
    {   /* 0072fcbb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fcbc CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x72fcbfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fcbcu; recomp_jump(c, 0x72fcbfu); return;
}
__attribute__((noinline)) void fn_0072fcbf(X86 *RECOMP_CTX c) {
    {   /* 0072fcbf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fcc1u; recomp_jump(c, 0x72fcb1u); return; }  /* 0072fcc1 JNE 0x72fcb1 */
    c->eip = 0x72fcc1u; recomp_jump(c, 0x72fcc3u); return;
}
__attribute__((noinline)) void fn_0072fcc3(X86 *RECOMP_CTX c) {
    {   /* 0072fcc3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0072fcc4 MOV AL,0x1 */
    {   /* 0072fcc6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072fcc7 RET 0x4 */
}
__attribute__((noinline)) void fn_0072fcd0(X86 *RECOMP_CTX c) {
    {   /* 0072fcd0 SUB ESP,0xc */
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
    {   /* 0072fcd3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0072fcd4 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0072fcd8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fcd9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0072fcda MOV EBP,ECX */
    {   /* 0072fcdc CALL 0x72c390 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fce1u);
        recomp_call(c, 0x72c390u);
    }
    c->eip = 0x72fcdcu; recomp_jump(c, 0x72fce1u); return;
}
__attribute__((noinline)) void fn_0072fce1(X86 *RECOMP_CTX c) {
    {   /* 0072fce1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fce3u; recomp_jump(c, 0x72fcf3u); return; }  /* 0072fce3 JE 0x72fcf3 */
    c->eip = 0x72fce3u; recomp_jump(c, 0x72fce5u); return;
}
__attribute__((noinline)) void fn_0072fce5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x280u))) & 0xffu);  /* 0072fce5 MOV AL,byte ptr [EBP + 0x280] */
    {   /* 0072fceb CMP AL,byte ptr [EBX + 0x280] */
        uint32_t a_ = (uint8_t)c->r[0], b_ = rd8((c->r[3] + 0x280u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fcf1u; recomp_jump(c, 0x72fcfdu); return; }  /* 0072fcf1 JE 0x72fcfd */
    c->eip = 0x72fcf1u; recomp_jump(c, 0x72fcf3u); return;
}
__attribute__((noinline)) void fn_0072fcf3(X86 *RECOMP_CTX c) {
    {   /* 0072fcf3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0072fcf4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072fcf6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0072fcf7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072fcfa RET 0x4 */
}
__attribute__((noinline)) void fn_0072fcfd(X86 *RECOMP_CTX c) {
    {   /* 0072fcfd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fcfe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x288u));  /* 0072fcff MOV EDI,dword ptr [EBP + 0x288] */
    {   /* 0072fd05 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fd07u; recomp_jump(c, 0x72fd42u); return; }  /* 0072fd07 JE 0x72fd42 */
    c->eip = 0x72fd07u; recomp_jump(c, 0x72fd09u); return;
}
__attribute__((noinline)) void fn_0072fd09(X86 *RECOMP_CTX c) {
    {   /* 0072fd09 ADD EBX,0x294 */
        uint32_t a_ = c->r[3], b_ = 0x294u;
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
    ;  /* 0072fd0f NOP */
    c->eip = 0x72fd0fu; recomp_jump(c, 0x72fd10u); return;
}
__attribute__((noinline)) void fn_0072fd10(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0072fd10 MOV ESI,dword ptr [EDI + 0x8] */
    c->r[0] = (c->r[7] + 0x8u);  /* 0072fd13 LEA EAX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0072fd16 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[7] = rd32(c->r[7]);  /* 0072fd19 MOV EDI,dword ptr [EDI] */
    c->r[1] = (c->r[4] + 0x10u);  /* 0072fd1b LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0072fd1f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fd20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0072fd21 MOV ECX,EBX */
    {   /* 0072fd23 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fd28u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x72fd23u; recomp_jump(c, 0x72fd28u); return;
}
__attribute__((noinline)) void fn_0072fd28(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0072fd28 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0072fd2c NEG AL */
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
    c->r[1] = c->r[6];  /* 0072fd2e MOV ECX,ESI */
    {   /* 0072fd30 SBB EAX,EAX */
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
    {   /* 0072fd32 AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(c->r[6]);  /* 0072fd34 MOV EDX,dword ptr [ESI] */
    {   /* 0072fd36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fd37 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72fd3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fd37u; recomp_jump(c, 0x72fd3au); return;
}
__attribute__((noinline)) void fn_0072fd3a(X86 *RECOMP_CTX c) {
    {   /* 0072fd3a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fd3cu; recomp_jump(c, 0x72fdb2u); return; }  /* 0072fd3c JE 0x72fdb2 */
    c->eip = 0x72fd3cu; recomp_jump(c, 0x72fd3eu); return;
}
__attribute__((noinline)) void fn_0072fd3e(X86 *RECOMP_CTX c) {
    {   /* 0072fd3e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fd40u; recomp_jump(c, 0x72fd10u); return; }  /* 0072fd40 JNE 0x72fd10 */
    c->eip = 0x72fd40u; recomp_jump(c, 0x72fd42u); return;
}
__attribute__((noinline)) void fn_0072fd42(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0x294u);  /* 0072fd42 LEA ESI,dword ptr [EBP + 0x294] */
    c->r[1] = c->r[6];  /* 0072fd48 MOV ECX,ESI */
    {   /* 0072fd4a CALL 0x72f910 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fd4fu);
        recomp_call(c, 0x72f910u);
    }
    c->eip = 0x72fd4au; recomp_jump(c, 0x72fd4fu); return;
}
__attribute__((noinline)) void fn_0072fd4f(X86 *RECOMP_CTX c) {
    {   /* 0072fd4f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0072fd51 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x72fd55u; recomp_jump(c, 0x72fda6u); return; }  /* 0072fd55 JE 0x72fda6 */
    c->eip = 0x72fd55u; recomp_jump(c, 0x72fd57u); return;
}
__attribute__((noinline)) void fn_0072fd57(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0072fd57 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 0072fd5b ADD EDI,0x294 */
        uint32_t a_ = c->r[7], b_ = 0x294u;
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
    c->eip = 0x72fd5bu; recomp_jump(c, 0x72fd61u); return;
}
__attribute__((noinline)) void fn_0072fd61(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0072fd61 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0072fd65 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0072fd66 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0072fd6a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0072fd6b LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0072fd6f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0072fd70 MOV ECX,ESI */
    {   /* 0072fd72 CALL 0x6e0fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fd77u);
        recomp_call(c, 0x6e0fb0u);
    }
    c->eip = 0x72fd72u; recomp_jump(c, 0x72fd77u); return;
}
__attribute__((noinline)) void fn_0072fd77(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0072fd77 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[4] + 0x18u);  /* 0072fd7b LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0072fd7f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fd80 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0072fd81 MOV ECX,EDI */
    {   /* 0072fd83 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fd88u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x72fd83u; recomp_jump(c, 0x72fd88u); return;
}
__attribute__((noinline)) void fn_0072fd88(X86 *RECOMP_CTX c) {
    {   /* 0072fd88 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fd8au; recomp_jump(c, 0x72fdb2u); return; }  /* 0072fd8a JE 0x72fdb2 */
    c->eip = 0x72fd8au; recomp_jump(c, 0x72fd8cu); return;
}
__attribute__((noinline)) void fn_0072fd8c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0072fd8c MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0072fd90 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[1]);  /* 0072fd94 MOV EDX,dword ptr [ECX] */
    {   /* 0072fd96 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fd97 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72fd9au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72fd97u; recomp_jump(c, 0x72fd9au); return;
}
__attribute__((noinline)) void fn_0072fd9a(X86 *RECOMP_CTX c) {
    {   /* 0072fd9a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fd9cu; recomp_jump(c, 0x72fdb2u); return; }  /* 0072fd9c JE 0x72fdb2 */
    c->eip = 0x72fd9cu; recomp_jump(c, 0x72fd9eu); return;
}
__attribute__((noinline)) void fn_0072fd9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0072fd9e MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0072fda2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fda4u; recomp_jump(c, 0x72fd61u); return; }  /* 0072fda4 JNE 0x72fd61 */
    c->eip = 0x72fda4u; recomp_jump(c, 0x72fda6u); return;
}
__attribute__((noinline)) void fn_0072fda6(X86 *RECOMP_CTX c) {
    {   /* 0072fda6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072fda7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072fda8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0072fda9 MOV AL,0x1 */
    {   /* 0072fdab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0072fdac ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072fdaf RET 0x4 */
}
__attribute__((noinline)) void fn_0072fdb2(X86 *RECOMP_CTX c) {
    {   /* 0072fdb2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072fdb3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072fdb4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0072fdb5 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072fdb7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0072fdb8 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072fdbb RET 0x4 */
}
__attribute__((noinline)) void fn_0072fdc0(X86 *RECOMP_CTX c) {
    {   /* 0072fdc0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0072fdc1 MOV EDI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x10u))) & 0xffu);  /* 0072fdc3 MOV AL,byte ptr [EDI + 0x10] */
    {   /* 0072fdc6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(0xa3e574u));  /* 0072fdc8 MOV dword ptr [EDI],0xa3e574 */
    if (c->eflags_zf) { c->eip = 0x72fdceu; recomp_jump(c, 0x72fe0eu); return; }  /* 0072fdce JE 0x72fe0e */
    c->eip = 0x72fdceu; recomp_jump(c, 0x72fdd0u); return;
}
__attribute__((noinline)) void fn_0072fdd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0072fdd0 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0072fdd3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fdd4 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0072fdd6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x72fdd8u; recomp_jump(c, 0x72fe0du); return; }  /* 0072fdd8 JBE 0x72fe0d */
    c->eip = 0x72fdd8u; recomp_jump(c, 0x72fddau); return;
}
__attribute__((noinline)) void fn_0072fdda(X86 *RECOMP_CTX c) {
    {   /* 0072fdda PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x72fddbu; recomp_jump(c, 0x72fde0u); return;  /* 0072fddb JMP 0x72fde0 */
}
__attribute__((noinline)) void fn_0072fde0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0072fde0 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[6] = rd32((c->r[0] + c->r[3] * 4u));  /* 0072fde3 MOV ESI,dword ptr [EAX + EBX*0x4] */
    {   /* 0072fde6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fde8u; recomp_jump(c, 0x72fe04u); return; }  /* 0072fde8 JE 0x72fe04 */
    c->eip = 0x72fde8u; recomp_jump(c, 0x72fdeau); return;
}
__attribute__((noinline)) void fn_0072fdea(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0072fdea LEA EBX,dword ptr [EBX] */
    c->eip = 0x72fdeau; recomp_jump(c, 0x72fdf0u); return;
}
__attribute__((noinline)) void fn_0072fdf0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0072fdf0 MOV EAX,ESI */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0072fdf2 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[6] = rd32(c->r[6]);  /* 0072fdf5 MOV ESI,dword ptr [ESI] */
    {   /* 0072fdf7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fdf8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fdfdu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x72fdf8u; recomp_jump(c, 0x72fdfdu); return;
}
__attribute__((noinline)) void fn_0072fdfd(X86 *RECOMP_CTX c) {
    {   /* 0072fdfd ADD ESP,0x4 */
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
    {   /* 0072fe00 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72fe02u; recomp_jump(c, 0x72fdf0u); return; }  /* 0072fe02 JNE 0x72fdf0 */
    c->eip = 0x72fe02u; recomp_jump(c, 0x72fe04u); return;
}
__attribute__((noinline)) void fn_0072fe04(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0072fe04 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0072fe07 INC EBX */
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
    {   /* 0072fe08 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x72fe0au; recomp_jump(c, 0x72fde0u); return; }  /* 0072fe0a JB 0x72fde0 */
    c->eip = 0x72fe0au; recomp_jump(c, 0x72fe0cu); return;
}
__attribute__((noinline)) void fn_0072fe0c(X86 *RECOMP_CTX c) {
    {   /* 0072fe0c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x72fe0cu; recomp_jump(c, 0x72fe0du); return;
}
__attribute__((noinline)) void fn_0072fe0d(X86 *RECOMP_CTX c) {
    {   /* 0072fe0d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x72fe0du; recomp_jump(c, 0x72fe0eu); return;
}
__attribute__((noinline)) void fn_0072fe0e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0072fe0e MOV ECX,EDI */
    wr32(c->r[7], (uint32_t)(0xa3e558u));  /* 0072fe10 MOV dword ptr [EDI],0xa3e558 */
    {   /* 0072fe16 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fe1bu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x72fe16u; recomp_jump(c, 0x72fe1bu); return;
}
__attribute__((noinline)) void fn_0072fe1b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0072fe1b MOV ECX,EDI */
    wr32(c->r[7], (uint32_t)(0xa3e530u));  /* 0072fe1d MOV dword ptr [EDI],0xa3e530 */
    {   /* 0072fe23 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fe28u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x72fe23u; recomp_jump(c, 0x72fe28u); return;
}
__attribute__((noinline)) void fn_0072fe28(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 0072fe28 MOV EDX,dword ptr [EDI + 0x8] */
    {   /* 0072fe2b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fe2c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fe31u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x72fe2cu; recomp_jump(c, 0x72fe31u); return;
}
__attribute__((noinline)) void fn_0072fe31(X86 *RECOMP_CTX c) {
    {   /* 0072fe31 ADD ESP,0x4 */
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
    {   /* 0072fe34 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072fe35 RET */
}
__attribute__((noinline)) void fn_0072fe40(X86 *RECOMP_CTX c) {
    {   /* 0072fe40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072fe41 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa3e530u));  /* 0072fe43 MOV dword ptr [ESI],0xa3e530 */
    {   /* 0072fe49 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fe4eu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x72fe49u; recomp_jump(c, 0x72fe4eu); return;
}
__attribute__((noinline)) void fn_0072fe4e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0072fe4e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0072fe51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fe52 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fe57u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x72fe52u; recomp_jump(c, 0x72fe57u); return;
}
__attribute__((noinline)) void fn_0072fe57(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 0072fe57 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 0072fe5b ADD ESP,0x4 */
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
    {   /* 0072fe5e TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72fe60u; recomp_jump(c, 0x72fe6bu); return; }  /* 0072fe60 JE 0x72fe6b */
    c->eip = 0x72fe60u; recomp_jump(c, 0x72fe62u); return;
}
__attribute__((noinline)) void fn_0072fe62(X86 *RECOMP_CTX c) {
    {   /* 0072fe62 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072fe63 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72fe68u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x72fe63u; recomp_jump(c, 0x72fe68u); return;
}
__attribute__((noinline)) void fn_0072fe68(X86 *RECOMP_CTX c) {
    {   /* 0072fe68 ADD ESP,0x4 */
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
    c->eip = 0x72fe68u; recomp_jump(c, 0x72fe6bu); return;
}
__attribute__((noinline)) void fn_0072fe6b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0072fe6b MOV EAX,ESI */
    {   /* 0072fe6d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072fe6e RET 0x4 */
}
__attribute__((noinline)) void fn_0072fec0(X86 *RECOMP_CTX c) {
    {   /* 0072fec0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0072fec1 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa3e54cu));  /* 0072fec3 MOV dword ptr [ESI],0xa3e54c */
    {   /* 0072fec9 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x72feceu);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x72fec9u; recomp_jump(c, 0x72feceu); return;
}
__attribute__((noinline)) void fn_0072fece(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3e524u));  /* 0072fece MOV dword ptr [ESI],0xa3e524 */
    {   /* 0072fed4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0072fed5 RET */
}
__attribute__((noinline)) void fn_0072ff10(X86 *RECOMP_CTX c) {
    {   /* 0072ff10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ff11 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ff12 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0072ff13 MOV EDI,ECX */
    c->r[3] = rd32((c->r[7] + 0x208u));  /* 0072ff15 MOV EBX,dword ptr [EDI + 0x208] */
    c->r[0] = rd32(c->r[3]);  /* 0072ff1b MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0072ff1d MOV ECX,EBX */
    {   /* 0072ff1f CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72ff22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ff1fu; recomp_jump(c, 0x72ff22u); return;
}
__attribute__((noinline)) void fn_0072ff22(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x2acu))) & 0xffu);  /* 0072ff22 MOV AL,byte ptr [EDI + 0x2ac] */
    {   /* 0072ff28 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72ff2au; recomp_jump(c, 0x72ff3du); return; }  /* 0072ff2a JNE 0x72ff3d */
    c->eip = 0x72ff2au; recomp_jump(c, 0x72ff2cu); return;
}
__attribute__((noinline)) void fn_0072ff2c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x2a8u)));  /* 0072ff2c FLD float ptr [EDI + 0x2a8] */
    {   /* 0072ff32 FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0072ff36 FNSTSW AX */
    {   /* 0072ff38 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72ff3bu; recomp_jump(c, 0x72ff4bu); return; }  /* 0072ff3b JNE 0x72ff4b */
    c->eip = 0x72ff3bu; recomp_jump(c, 0x72ff3du); return;
}
__attribute__((noinline)) void fn_0072ff3d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0072ff3d MOV ECX,EDI */
    {   /* 0072ff3f CALL 0x72f9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72ff44u);
        recomp_call(c, 0x72f9f0u);
    }
    c->eip = 0x72ff3fu; recomp_jump(c, 0x72ff44u); return;
}
__attribute__((noinline)) void fn_0072ff44(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x2acu), (uint8_t)(0x0u));  /* 0072ff44 MOV byte ptr [EDI + 0x2ac],0x0 */
    c->eip = 0x72ff44u; recomp_jump(c, 0x72ff4bu); return;
}
__attribute__((noinline)) void fn_0072ff4b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa3a9dcu));  /* 0072ff4b FLD float ptr [0xa3a9dc] */
    fset(c, 0, -(ST(c, 0)));  /* 0072ff51 FCHS */
    fpush(c, (double)rdf32((c->r[7] + 0x2a8u)));  /* 0072ff53 FLD float ptr [EDI + 0x2a8] */
    {   /* 0072ff59 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0072ff5b FNSTSW AX */
    {   /* 0072ff5d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x72ff60u; recomp_jump(c, 0x72ff6cu); return; }  /* 0072ff60 JP 0x72ff6c */
    c->eip = 0x72ff60u; recomp_jump(c, 0x72ff62u); return;
}
__attribute__((noinline)) void fn_0072ff62(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0072ff62 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[7] + 0x2a8u), (uint32_t)(c->r[1]));  /* 0072ff66 MOV dword ptr [EDI + 0x2a8],ECX */
    c->eip = 0x72ff66u; recomp_jump(c, 0x72ff6cu); return;
}
__attribute__((noinline)) void fn_0072ff6c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x288u));  /* 0072ff6c MOV ESI,dword ptr [EDI + 0x288] */
    {   /* 0072ff72 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72ff74u; recomp_jump(c, 0x72ff9bu); return; }  /* 0072ff74 JE 0x72ff9b */
    c->eip = 0x72ff74u; recomp_jump(c, 0x72ff76u); return;
}
__attribute__((noinline)) void fn_0072ff76(X86 *RECOMP_CTX c) {
    {   /* 0072ff76 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0072ff77 MOV EBP,dword ptr [ESP + 0x14] */
    c->eip = 0x72ff7bu; recomp_jump(c, 0x72ff80u); return;  /* 0072ff7b JMP 0x72ff80 */
}
__attribute__((noinline)) void fn_0072ff80(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0072ff80 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[6] + 0x8u);  /* 0072ff83 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x14u))) & 0xffu);  /* 0072ff86 MOV AL,byte ptr [ECX + 0x14] */
    {   /* 0072ff89 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32(c->r[6]);  /* 0072ff8b MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x72ff8du; recomp_jump(c, 0x72ff96u); return; }  /* 0072ff8d JE 0x72ff96 */
    c->eip = 0x72ff8du; recomp_jump(c, 0x72ff8fu); return;
}
__attribute__((noinline)) void fn_0072ff8f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0072ff8f MOV EDX,dword ptr [ECX] */
    {   /* 0072ff91 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ff92 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ff93 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x72ff96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ff93u; recomp_jump(c, 0x72ff96u); return;
}
__attribute__((noinline)) void fn_0072ff96(X86 *RECOMP_CTX c) {
    {   /* 0072ff96 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72ff98u; recomp_jump(c, 0x72ff80u); return; }  /* 0072ff98 JNE 0x72ff80 */
    c->eip = 0x72ff98u; recomp_jump(c, 0x72ff9au); return;
}
__attribute__((noinline)) void fn_0072ff9a(X86 *RECOMP_CTX c) {
    {   /* 0072ff9a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x72ff9au; recomp_jump(c, 0x72ff9bu); return;
}
__attribute__((noinline)) void fn_0072ff9b(X86 *RECOMP_CTX c) {
    {   /* 0072ff9b OR byte ptr [EBX + 0x2e],0x7 */
        uint32_t ad_ = (c->r[3] + 0x2eu);
        uint32_t r_ = (rd8(ad_) | 0x7u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0072ff9f MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[7] + 0x2a8u), (uint32_t)(c->r[0]));  /* 0072ffa3 MOV dword ptr [EDI + 0x2a8],EAX */
    {   /* 0072ffa9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0072ffaa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0072ffab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0072ffac RET 0x4 */
}
__attribute__((noinline)) void fn_0072ffb0(X86 *RECOMP_CTX c) {
    {   /* 0072ffb0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ffb1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0072ffb2 MOV ESI,dword ptr [ESP + 0xc] */
    c->r[5] = c->r[1];  /* 0072ffb6 MOV EBP,ECX */
    {   /* 0072ffb8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x288u));  /* 0072ffb9 MOV EDI,dword ptr [EBP + 0x288] */
    {   /* 0072ffbf TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x72ffc1u; recomp_jump(c, 0x72fff8u); return; }  /* 0072ffc1 JNE 0x72fff8 */
    c->eip = 0x72ffc1u; recomp_jump(c, 0x72ffc3u); return;
}
__attribute__((noinline)) void fn_0072ffc3(X86 *RECOMP_CTX c) {
    {   /* 0072ffc3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0072ffc5 MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x72ffc9u; recomp_jump(c, 0x72ffd5u); return; }  /* 0072ffc9 JE 0x72ffd5 */
    c->eip = 0x72ffc9u; recomp_jump(c, 0x72ffcbu); return;
}
__attribute__((noinline)) void fn_0072ffcb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0072ffcb LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0072ffce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ffcf CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x72ffd5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ffcfu; recomp_jump(c, 0x72ffd5u); return;
}
__attribute__((noinline)) void fn_0072ffd5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0072ffd5 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0072ffd9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x284u);  /* 0072ffda LEA ECX,dword ptr [EBP + 0x284] */
    {   /* 0072ffe0 CALL 0x86a3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x72ffe5u);
        recomp_call(c, 0x86a3a0u);
    }
    c->eip = 0x72ffe0u; recomp_jump(c, 0x72ffe5u); return;
}
__attribute__((noinline)) void fn_0072ffe5(X86 *RECOMP_CTX c) {
    {   /* 0072ffe5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x72ffe7u; recomp_jump(c, 0x73003fu); return; }  /* 0072ffe7 JE 0x73003f */
    c->eip = 0x72ffe7u; recomp_jump(c, 0x72ffe9u); return;
}
__attribute__((noinline)) void fn_0072ffe9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0072ffe9 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0072ffec PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0072ffed CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x72fff3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x72ffedu; recomp_jump(c, 0x72fff3u); return;
}
__attribute__((noinline)) void fn_0072fff3(X86 *RECOMP_CTX c) {
    c->eip = 0x72fff3u; recomp_jump(c, 0x730080u); return;  /* 0072fff3 JMP 0x730080 */
}
__attribute__((noinline)) void fn_0072fff8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0072fff8 MOV EAX,dword ptr [ESI + 0xc] */
    c->eip = 0x72fffbu; recomp_jump(c, 0x730000u); return;  /* 0072fffb JMP 0x730000 */
}
bool unit_0072eac2(X86* c, uint32_t va) {
    switch (va) {
    case 0x72eac2: fn_0072eac2(c); return true;
    case 0x72eace: fn_0072eace(c); return true;
    case 0x72ead2: fn_0072ead2(c); return true;
    case 0x72ead9: fn_0072ead9(c); return true;
    case 0x72eae4: fn_0072eae4(c); return true;
    case 0x72eae9: fn_0072eae9(c); return true;
    case 0x72eaf2: fn_0072eaf2(c); return true;
    case 0x72eaf6: fn_0072eaf6(c); return true;
    case 0x72eb01: fn_0072eb01(c); return true;
    case 0x72eb10: fn_0072eb10(c); return true;
    case 0x72eb16: fn_0072eb16(c); return true;
    case 0x72eb1a: fn_0072eb1a(c); return true;
    case 0x72eb22: fn_0072eb22(c); return true;
    case 0x72eb27: fn_0072eb27(c); return true;
    case 0x72eb30: fn_0072eb30(c); return true;
    case 0x72eb40: fn_0072eb40(c); return true;
    case 0x72eb47: fn_0072eb47(c); return true;
    case 0x72eb4c: fn_0072eb4c(c); return true;
    case 0x72eb50: fn_0072eb50(c); return true;
    case 0x72eb5d: fn_0072eb5d(c); return true;
    case 0x72eb6b: fn_0072eb6b(c); return true;
    case 0x72eb6e: fn_0072eb6e(c); return true;
    case 0x72eb75: fn_0072eb75(c); return true;
    case 0x72eb80: fn_0072eb80(c); return true;
    case 0x72eb8c: fn_0072eb8c(c); return true;
    case 0x72eb97: fn_0072eb97(c); return true;
    case 0x72eba0: fn_0072eba0(c); return true;
    case 0x72eba7: fn_0072eba7(c); return true;
    case 0x72ebac: fn_0072ebac(c); return true;
    case 0x72ebae: fn_0072ebae(c); return true;
    case 0x72ebb5: fn_0072ebb5(c); return true;
    case 0x72ebba: fn_0072ebba(c); return true;
    case 0x72ebc5: fn_0072ebc5(c); return true;
    case 0x72ebc7: fn_0072ebc7(c); return true;
    case 0x72ebcd: fn_0072ebcd(c); return true;
    case 0x72ebd3: fn_0072ebd3(c); return true;
    case 0x72ebda: fn_0072ebda(c); return true;
    case 0x72ebdd: fn_0072ebdd(c); return true;
    case 0x72ebe6: fn_0072ebe6(c); return true;
    case 0x72ec00: fn_0072ec00(c); return true;
    case 0x72ec10: fn_0072ec10(c); return true;
    case 0x72ec29: fn_0072ec29(c); return true;
    case 0x72ec2d: fn_0072ec2d(c); return true;
    case 0x72ec37: fn_0072ec37(c); return true;
    case 0x72ec3b: fn_0072ec3b(c); return true;
    case 0x72ec3f: fn_0072ec3f(c); return true;
    case 0x72ec47: fn_0072ec47(c); return true;
    case 0x72ec4d: fn_0072ec4d(c); return true;
    case 0x72ec57: fn_0072ec57(c); return true;
    case 0x72ec60: fn_0072ec60(c); return true;
    case 0x72ec71: fn_0072ec71(c); return true;
    case 0x72ec96: fn_0072ec96(c); return true;
    case 0x72eca1: fn_0072eca1(c); return true;
    case 0x72ecaf: fn_0072ecaf(c); return true;
    case 0x72ecb7: fn_0072ecb7(c); return true;
    case 0x72ecbf: fn_0072ecbf(c); return true;
    case 0x72ecc9: fn_0072ecc9(c); return true;
    case 0x72ecd0: fn_0072ecd0(c); return true;
    case 0x72ecd6: fn_0072ecd6(c); return true;
    case 0x72ece0: fn_0072ece0(c); return true;
    case 0x72ece4: fn_0072ece4(c); return true;
    case 0x72ecf8: fn_0072ecf8(c); return true;
    case 0x72ecfc: fn_0072ecfc(c); return true;
    case 0x72ed0c: fn_0072ed0c(c); return true;
    case 0x72ed1a: fn_0072ed1a(c); return true;
    case 0x72ed23: fn_0072ed23(c); return true;
    case 0x72ed2a: fn_0072ed2a(c); return true;
    case 0x72ed44: fn_0072ed44(c); return true;
    case 0x72ed4a: fn_0072ed4a(c); return true;
    case 0x72ed50: fn_0072ed50(c); return true;
    case 0x72ed58: fn_0072ed58(c); return true;
    case 0x72ed6f: fn_0072ed6f(c); return true;
    case 0x72ed80: fn_0072ed80(c); return true;
    case 0x72ed9e: fn_0072ed9e(c); return true;
    case 0x72eda1: fn_0072eda1(c); return true;
    case 0x72eda9: fn_0072eda9(c); return true;
    case 0x72edc0: fn_0072edc0(c); return true;
    case 0x72edca: fn_0072edca(c); return true;
    case 0x72edd1: fn_0072edd1(c); return true;
    case 0x72edda: fn_0072edda(c); return true;
    case 0x72edf1: fn_0072edf1(c); return true;
    case 0x72edf8: fn_0072edf8(c); return true;
    case 0x72edfd: fn_0072edfd(c); return true;
    case 0x72ee01: fn_0072ee01(c); return true;
    case 0x72ee10: fn_0072ee10(c); return true;
    case 0x72ee21: fn_0072ee21(c); return true;
    case 0x72ee2d: fn_0072ee2d(c); return true;
    case 0x72ee42: fn_0072ee42(c); return true;
    case 0x72ee61: fn_0072ee61(c); return true;
    case 0x72ee64: fn_0072ee64(c); return true;
    case 0x72ee6b: fn_0072ee6b(c); return true;
    case 0x72ee77: fn_0072ee77(c); return true;
    case 0x72ee97: fn_0072ee97(c); return true;
    case 0x72eea6: fn_0072eea6(c); return true;
    case 0x72eeb2: fn_0072eeb2(c); return true;
    case 0x72eeb9: fn_0072eeb9(c); return true;
    case 0x72eec3: fn_0072eec3(c); return true;
    case 0x72eee5: fn_0072eee5(c); return true;
    case 0x72eef7: fn_0072eef7(c); return true;
    case 0x72ef01: fn_0072ef01(c); return true;
    case 0x72ef21: fn_0072ef21(c); return true;
    case 0x72ef34: fn_0072ef34(c); return true;
    case 0x72ef41: fn_0072ef41(c); return true;
    case 0x72ef4a: fn_0072ef4a(c); return true;
    case 0x72ef4c: fn_0072ef4c(c); return true;
    case 0x72ef60: fn_0072ef60(c); return true;
    case 0x72ef73: fn_0072ef73(c); return true;
    case 0x72ef92: fn_0072ef92(c); return true;
    case 0x72efa0: fn_0072efa0(c); return true;
    case 0x72efc7: fn_0072efc7(c); return true;
    case 0x72efd1: fn_0072efd1(c); return true;
    case 0x72eff8: fn_0072eff8(c); return true;
    case 0x72f005: fn_0072f005(c); return true;
    case 0x72f010: fn_0072f010(c); return true;
    case 0x72f018: fn_0072f018(c); return true;
    case 0x72f024: fn_0072f024(c); return true;
    case 0x72f03f: fn_0072f03f(c); return true;
    case 0x72f04c: fn_0072f04c(c); return true;
    case 0x72f050: fn_0072f050(c); return true;
    case 0x72f05e: fn_0072f05e(c); return true;
    case 0x72f066: fn_0072f066(c); return true;
    case 0x72f085: fn_0072f085(c); return true;
    case 0x72f091: fn_0072f091(c); return true;
    case 0x72f0a0: fn_0072f0a0(c); return true;
    case 0x72f0cb: fn_0072f0cb(c); return true;
    case 0x72f0d5: fn_0072f0d5(c); return true;
    case 0x72f0dc: fn_0072f0dc(c); return true;
    case 0x72f0ee: fn_0072f0ee(c); return true;
    case 0x72f0fa: fn_0072f0fa(c); return true;
    case 0x72f10b: fn_0072f10b(c); return true;
    case 0x72f120: fn_0072f120(c); return true;
    case 0x72f135: fn_0072f135(c); return true;
    case 0x72f13f: fn_0072f13f(c); return true;
    case 0x72f148: fn_0072f148(c); return true;
    case 0x72f156: fn_0072f156(c); return true;
    case 0x72f15a: fn_0072f15a(c); return true;
    case 0x72f161: fn_0072f161(c); return true;
    case 0x72f165: fn_0072f165(c); return true;
    case 0x72f16c: fn_0072f16c(c); return true;
    case 0x72f173: fn_0072f173(c); return true;
    case 0x72f175: fn_0072f175(c); return true;
    case 0x72f187: fn_0072f187(c); return true;
    case 0x72f18b: fn_0072f18b(c); return true;
    case 0x72f190: fn_0072f190(c); return true;
    case 0x72f1b4: fn_0072f1b4(c); return true;
    case 0x72f1c8: fn_0072f1c8(c); return true;
    case 0x72f1ce: fn_0072f1ce(c); return true;
    case 0x72f1d1: fn_0072f1d1(c); return true;
    case 0x72f1db: fn_0072f1db(c); return true;
    case 0x72f1eb: fn_0072f1eb(c); return true;
    case 0x72f1fa: fn_0072f1fa(c); return true;
    case 0x72f212: fn_0072f212(c); return true;
    case 0x72f21a: fn_0072f21a(c); return true;
    case 0x72f22b: fn_0072f22b(c); return true;
    case 0x72f231: fn_0072f231(c); return true;
    case 0x72f235: fn_0072f235(c); return true;
    case 0x72f242: fn_0072f242(c); return true;
    case 0x72f247: fn_0072f247(c); return true;
    case 0x72f260: fn_0072f260(c); return true;
    case 0x72f270: fn_0072f270(c); return true;
    case 0x72f274: fn_0072f274(c); return true;
    case 0x72f27e: fn_0072f27e(c); return true;
    case 0x72f282: fn_0072f282(c); return true;
    case 0x72f286: fn_0072f286(c); return true;
    case 0x72f28e: fn_0072f28e(c); return true;
    case 0x72f295: fn_0072f295(c); return true;
    case 0x72f29f: fn_0072f29f(c); return true;
    case 0x72f2a6: fn_0072f2a6(c); return true;
    case 0x72f2ad: fn_0072f2ad(c); return true;
    case 0x72f2b0: fn_0072f2b0(c); return true;
    case 0x72f2b2: fn_0072f2b2(c); return true;
    case 0x72f2b9: fn_0072f2b9(c); return true;
    case 0x72f2c1: fn_0072f2c1(c); return true;
    case 0x72f2cb: fn_0072f2cb(c); return true;
    case 0x72f2e0: fn_0072f2e0(c); return true;
    case 0x72f2f0: fn_0072f2f0(c); return true;
    case 0x72f2f7: fn_0072f2f7(c); return true;
    case 0x72f2fa: fn_0072f2fa(c); return true;
    case 0x72f304: fn_0072f304(c); return true;
    case 0x72f310: fn_0072f310(c); return true;
    case 0x72f32e: fn_0072f32e(c); return true;
    case 0x72f340: fn_0072f340(c); return true;
    case 0x72f34d: fn_0072f34d(c); return true;
    case 0x72f363: fn_0072f363(c); return true;
    case 0x72f378: fn_0072f378(c); return true;
    case 0x72f386: fn_0072f386(c); return true;
    case 0x72f388: fn_0072f388(c); return true;
    case 0x72f38a: fn_0072f38a(c); return true;
    case 0x72f3be: fn_0072f3be(c); return true;
    case 0x72f3c3: fn_0072f3c3(c); return true;
    case 0x72f3e0: fn_0072f3e0(c); return true;
    case 0x72f41a: fn_0072f41a(c); return true;
    case 0x72f420: fn_0072f420(c); return true;
    case 0x72f424: fn_0072f424(c); return true;
    case 0x72f428: fn_0072f428(c); return true;
    case 0x72f430: fn_0072f430(c); return true;
    case 0x72f437: fn_0072f437(c); return true;
    case 0x72f440: fn_0072f440(c); return true;
    case 0x72f44c: fn_0072f44c(c); return true;
    case 0x72f452: fn_0072f452(c); return true;
    case 0x72f456: fn_0072f456(c); return true;
    case 0x72f45a: fn_0072f45a(c); return true;
    case 0x72f462: fn_0072f462(c); return true;
    case 0x72f472: fn_0072f472(c); return true;
    case 0x72f484: fn_0072f484(c); return true;
    case 0x72f4a0: fn_0072f4a0(c); return true;
    case 0x72f4b5: fn_0072f4b5(c); return true;
    case 0x72f4c4: fn_0072f4c4(c); return true;
    case 0x72f4d5: fn_0072f4d5(c); return true;
    case 0x72f4de: fn_0072f4de(c); return true;
    case 0x72f4e6: fn_0072f4e6(c); return true;
    case 0x72f4ef: fn_0072f4ef(c); return true;
    case 0x72f4f4: fn_0072f4f4(c); return true;
    case 0x72f502: fn_0072f502(c); return true;
    case 0x72f50e: fn_0072f50e(c); return true;
    case 0x72f517: fn_0072f517(c); return true;
    case 0x72f519: fn_0072f519(c); return true;
    case 0x72f525: fn_0072f525(c); return true;
    case 0x72f52d: fn_0072f52d(c); return true;
    case 0x72f532: fn_0072f532(c); return true;
    case 0x72f540: fn_0072f540(c); return true;
    case 0x72f55f: fn_0072f55f(c); return true;
    case 0x72f572: fn_0072f572(c); return true;
    case 0x72f579: fn_0072f579(c); return true;
    case 0x72f5c4: fn_0072f5c4(c); return true;
    case 0x72f5e0: fn_0072f5e0(c); return true;
    case 0x72f5f1: fn_0072f5f1(c); return true;
    case 0x72f5f8: fn_0072f5f8(c); return true;
    case 0x72f601: fn_0072f601(c); return true;
    case 0x72f605: fn_0072f605(c); return true;
    case 0x72f60f: fn_0072f60f(c); return true;
    case 0x72f613: fn_0072f613(c); return true;
    case 0x72f617: fn_0072f617(c); return true;
    case 0x72f61f: fn_0072f61f(c); return true;
    case 0x72f626: fn_0072f626(c); return true;
    case 0x72f630: fn_0072f630(c); return true;
    case 0x72f637: fn_0072f637(c); return true;
    case 0x72f63e: fn_0072f63e(c); return true;
    case 0x72f641: fn_0072f641(c); return true;
    case 0x72f643: fn_0072f643(c); return true;
    case 0x72f64a: fn_0072f64a(c); return true;
    case 0x72f656: fn_0072f656(c); return true;
    case 0x72f65d: fn_0072f65d(c); return true;
    case 0x72f66a: fn_0072f66a(c); return true;
    case 0x72f670: fn_0072f670(c); return true;
    case 0x72f678: fn_0072f678(c); return true;
    case 0x72f67f: fn_0072f67f(c); return true;
    case 0x72f681: fn_0072f681(c); return true;
    case 0x72f686: fn_0072f686(c); return true;
    case 0x72f692: fn_0072f692(c); return true;
    case 0x72f69a: fn_0072f69a(c); return true;
    case 0x72f69c: fn_0072f69c(c); return true;
    case 0x72f6a3: fn_0072f6a3(c); return true;
    case 0x72f6a9: fn_0072f6a9(c); return true;
    case 0x72f6b4: fn_0072f6b4(c); return true;
    case 0x72f6ba: fn_0072f6ba(c); return true;
    case 0x72f6c0: fn_0072f6c0(c); return true;
    case 0x72f6cd: fn_0072f6cd(c); return true;
    case 0x72f6d2: fn_0072f6d2(c); return true;
    case 0x72f6d8: fn_0072f6d8(c); return true;
    case 0x72f6e0: fn_0072f6e0(c); return true;
    case 0x72f6e9: fn_0072f6e9(c); return true;
    case 0x72f6f5: fn_0072f6f5(c); return true;
    case 0x72f6fa: fn_0072f6fa(c); return true;
    case 0x72f701: fn_0072f701(c); return true;
    case 0x72f711: fn_0072f711(c); return true;
    case 0x72f723: fn_0072f723(c); return true;
    case 0x72f730: fn_0072f730(c); return true;
    case 0x72f738: fn_0072f738(c); return true;
    case 0x72f73f: fn_0072f73f(c); return true;
    case 0x72f745: fn_0072f745(c); return true;
    case 0x72f748: fn_0072f748(c); return true;
    case 0x72f750: fn_0072f750(c); return true;
    case 0x72f772: fn_0072f772(c); return true;
    case 0x72f785: fn_0072f785(c); return true;
    case 0x72f78c: fn_0072f78c(c); return true;
    case 0x72f7c6: fn_0072f7c6(c); return true;
    case 0x72f7c8: fn_0072f7c8(c); return true;
    case 0x72f7dd: fn_0072f7dd(c); return true;
    case 0x72f800: fn_0072f800(c); return true;
    case 0x72f810: fn_0072f810(c); return true;
    case 0x72f818: fn_0072f818(c); return true;
    case 0x72f829: fn_0072f829(c); return true;
    case 0x72f830: fn_0072f830(c); return true;
    case 0x72f840: fn_0072f840(c); return true;
    case 0x72f845: fn_0072f845(c); return true;
    case 0x72f851: fn_0072f851(c); return true;
    case 0x72f860: fn_0072f860(c); return true;
    case 0x72f868: fn_0072f868(c); return true;
    case 0x72f872: fn_0072f872(c); return true;
    case 0x72f8a6: fn_0072f8a6(c); return true;
    case 0x72f8b0: fn_0072f8b0(c); return true;
    case 0x72f8c4: fn_0072f8c4(c); return true;
    case 0x72f8cd: fn_0072f8cd(c); return true;
    case 0x72f8d4: fn_0072f8d4(c); return true;
    case 0x72f8eb: fn_0072f8eb(c); return true;
    case 0x72f8f8: fn_0072f8f8(c); return true;
    case 0x72f910: fn_0072f910(c); return true;
    case 0x72f91a: fn_0072f91a(c); return true;
    case 0x72f920: fn_0072f920(c); return true;
    case 0x72f925: fn_0072f925(c); return true;
    case 0x72f92d: fn_0072f92d(c); return true;
    case 0x72f931: fn_0072f931(c); return true;
    case 0x72f940: fn_0072f940(c); return true;
    case 0x72f950: fn_0072f950(c); return true;
    case 0x72f956: fn_0072f956(c); return true;
    case 0x72f959: fn_0072f959(c); return true;
    case 0x72f960: fn_0072f960(c); return true;
    case 0x72f972: fn_0072f972(c); return true;
    case 0x72f97b: fn_0072f97b(c); return true;
    case 0x72f985: fn_0072f985(c); return true;
    case 0x72f99b: fn_0072f99b(c); return true;
    case 0x72f9a1: fn_0072f9a1(c); return true;
    case 0x72f9a9: fn_0072f9a9(c); return true;
    case 0x72f9ae: fn_0072f9ae(c); return true;
    case 0x72f9b4: fn_0072f9b4(c); return true;
    case 0x72f9bd: fn_0072f9bd(c); return true;
    case 0x72f9cb: fn_0072f9cb(c); return true;
    case 0x72f9cf: fn_0072f9cf(c); return true;
    case 0x72f9d6: fn_0072f9d6(c); return true;
    case 0x72f9e1: fn_0072f9e1(c); return true;
    case 0x72f9f0: fn_0072f9f0(c); return true;
    case 0x72fa03: fn_0072fa03(c); return true;
    case 0x72fa27: fn_0072fa27(c); return true;
    case 0x72fa34: fn_0072fa34(c); return true;
    case 0x72fa38: fn_0072fa38(c); return true;
    case 0x72fa3f: fn_0072fa3f(c); return true;
    case 0x72fa46: fn_0072fa46(c); return true;
    case 0x72fa4a: fn_0072fa4a(c); return true;
    case 0x72fa50: fn_0072fa50(c); return true;
    case 0x72fa57: fn_0072fa57(c); return true;
    case 0x72fa5e: fn_0072fa5e(c); return true;
    case 0x72fa60: fn_0072fa60(c); return true;
    case 0x72fa68: fn_0072fa68(c); return true;
    case 0x72fa72: fn_0072fa72(c); return true;
    case 0x72fa79: fn_0072fa79(c); return true;
    case 0x72fa7c: fn_0072fa7c(c); return true;
    case 0x72fa80: fn_0072fa80(c); return true;
    case 0x72fa92: fn_0072fa92(c); return true;
    case 0x72fa97: fn_0072fa97(c); return true;
    case 0x72faa6: fn_0072faa6(c); return true;
    case 0x72faaa: fn_0072faaa(c); return true;
    case 0x72faab: fn_0072faab(c); return true;
    case 0x72fab0: fn_0072fab0(c); return true;
    case 0x72fabb: fn_0072fabb(c); return true;
    case 0x72fac5: fn_0072fac5(c); return true;
    case 0x72fb2f: fn_0072fb2f(c); return true;
    case 0x72fb40: fn_0072fb40(c); return true;
    case 0x72fb57: fn_0072fb57(c); return true;
    case 0x72fb65: fn_0072fb65(c); return true;
    case 0x72fb71: fn_0072fb71(c); return true;
    case 0x72fb80: fn_0072fb80(c); return true;
    case 0x72fb89: fn_0072fb89(c); return true;
    case 0x72fb91: fn_0072fb91(c); return true;
    case 0x72fb93: fn_0072fb93(c); return true;
    case 0x72fb9d: fn_0072fb9d(c); return true;
    case 0x72fbb0: fn_0072fbb0(c); return true;
    case 0x72fbc0: fn_0072fbc0(c); return true;
    case 0x72fbd2: fn_0072fbd2(c); return true;
    case 0x72fbda: fn_0072fbda(c); return true;
    case 0x72fbe0: fn_0072fbe0(c); return true;
    case 0x72fbe6: fn_0072fbe6(c); return true;
    case 0x72fbee: fn_0072fbee(c); return true;
    case 0x72fbf0: fn_0072fbf0(c); return true;
    case 0x72fbfe: fn_0072fbfe(c); return true;
    case 0x72fc08: fn_0072fc08(c); return true;
    case 0x72fc14: fn_0072fc14(c); return true;
    case 0x72fc18: fn_0072fc18(c); return true;
    case 0x72fc1e: fn_0072fc1e(c); return true;
    case 0x72fc20: fn_0072fc20(c); return true;
    case 0x72fc28: fn_0072fc28(c); return true;
    case 0x72fc2f: fn_0072fc2f(c); return true;
    case 0x72fc42: fn_0072fc42(c); return true;
    case 0x72fc4e: fn_0072fc4e(c); return true;
    case 0x72fc52: fn_0072fc52(c); return true;
    case 0x72fc5c: fn_0072fc5c(c); return true;
    case 0x72fc60: fn_0072fc60(c); return true;
    case 0x72fc6e: fn_0072fc6e(c); return true;
    case 0x72fc72: fn_0072fc72(c); return true;
    case 0x72fc7e: fn_0072fc7e(c); return true;
    case 0x72fc90: fn_0072fc90(c); return true;
    case 0x72fc9e: fn_0072fc9e(c); return true;
    case 0x72fca2: fn_0072fca2(c); return true;
    case 0x72fca7: fn_0072fca7(c); return true;
    case 0x72fcb1: fn_0072fcb1(c); return true;
    case 0x72fcbf: fn_0072fcbf(c); return true;
    case 0x72fcc3: fn_0072fcc3(c); return true;
    case 0x72fcd0: fn_0072fcd0(c); return true;
    case 0x72fce1: fn_0072fce1(c); return true;
    case 0x72fce5: fn_0072fce5(c); return true;
    case 0x72fcf3: fn_0072fcf3(c); return true;
    case 0x72fcfd: fn_0072fcfd(c); return true;
    case 0x72fd09: fn_0072fd09(c); return true;
    case 0x72fd10: fn_0072fd10(c); return true;
    case 0x72fd28: fn_0072fd28(c); return true;
    case 0x72fd3a: fn_0072fd3a(c); return true;
    case 0x72fd3e: fn_0072fd3e(c); return true;
    case 0x72fd42: fn_0072fd42(c); return true;
    case 0x72fd4f: fn_0072fd4f(c); return true;
    case 0x72fd57: fn_0072fd57(c); return true;
    case 0x72fd61: fn_0072fd61(c); return true;
    case 0x72fd77: fn_0072fd77(c); return true;
    case 0x72fd88: fn_0072fd88(c); return true;
    case 0x72fd8c: fn_0072fd8c(c); return true;
    case 0x72fd9a: fn_0072fd9a(c); return true;
    case 0x72fd9e: fn_0072fd9e(c); return true;
    case 0x72fda6: fn_0072fda6(c); return true;
    case 0x72fdb2: fn_0072fdb2(c); return true;
    case 0x72fdc0: fn_0072fdc0(c); return true;
    case 0x72fdd0: fn_0072fdd0(c); return true;
    case 0x72fdda: fn_0072fdda(c); return true;
    case 0x72fde0: fn_0072fde0(c); return true;
    case 0x72fdea: fn_0072fdea(c); return true;
    case 0x72fdf0: fn_0072fdf0(c); return true;
    case 0x72fdfd: fn_0072fdfd(c); return true;
    case 0x72fe04: fn_0072fe04(c); return true;
    case 0x72fe0c: fn_0072fe0c(c); return true;
    case 0x72fe0d: fn_0072fe0d(c); return true;
    case 0x72fe0e: fn_0072fe0e(c); return true;
    case 0x72fe1b: fn_0072fe1b(c); return true;
    case 0x72fe28: fn_0072fe28(c); return true;
    case 0x72fe31: fn_0072fe31(c); return true;
    case 0x72fe40: fn_0072fe40(c); return true;
    case 0x72fe4e: fn_0072fe4e(c); return true;
    case 0x72fe57: fn_0072fe57(c); return true;
    case 0x72fe62: fn_0072fe62(c); return true;
    case 0x72fe68: fn_0072fe68(c); return true;
    case 0x72fe6b: fn_0072fe6b(c); return true;
    case 0x72fec0: fn_0072fec0(c); return true;
    case 0x72fece: fn_0072fece(c); return true;
    case 0x72ff10: fn_0072ff10(c); return true;
    case 0x72ff22: fn_0072ff22(c); return true;
    case 0x72ff2c: fn_0072ff2c(c); return true;
    case 0x72ff3d: fn_0072ff3d(c); return true;
    case 0x72ff44: fn_0072ff44(c); return true;
    case 0x72ff4b: fn_0072ff4b(c); return true;
    case 0x72ff62: fn_0072ff62(c); return true;
    case 0x72ff6c: fn_0072ff6c(c); return true;
    case 0x72ff76: fn_0072ff76(c); return true;
    case 0x72ff80: fn_0072ff80(c); return true;
    case 0x72ff8f: fn_0072ff8f(c); return true;
    case 0x72ff96: fn_0072ff96(c); return true;
    case 0x72ff9a: fn_0072ff9a(c); return true;
    case 0x72ff9b: fn_0072ff9b(c); return true;
    case 0x72ffb0: fn_0072ffb0(c); return true;
    case 0x72ffc3: fn_0072ffc3(c); return true;
    case 0x72ffcb: fn_0072ffcb(c); return true;
    case 0x72ffd5: fn_0072ffd5(c); return true;
    case 0x72ffe5: fn_0072ffe5(c); return true;
    case 0x72ffe9: fn_0072ffe9(c); return true;
    case 0x72fff3: fn_0072fff3(c); return true;
    case 0x72fff8: fn_0072fff8(c); return true;
    default: return false;
    }
}
