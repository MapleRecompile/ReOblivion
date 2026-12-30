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
__attribute__((noinline)) void fn_0091f0aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0091f0aa MOV EAX,dword ptr [EDI] */
    {   /* 0091f0ac PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091f0ae MOV ECX,EDI */
    {   /* 0091f0b0 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f0b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f0b0u; recomp_jump(c, 0x91f0b2u); return;
}
__attribute__((noinline)) void fn_0091f0b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0091f0b2 MOV ECX,dword ptr [ESP + 0x28] */
    c->eip = 0x91f0b2u; recomp_jump(c, 0x91f0b6u); return;
}
__attribute__((noinline)) void fn_0091f0b6(X86 *RECOMP_CTX c) {
    {   /* 0091f0b6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[1]));  /* 0091f0b8 MOV dword ptr [EBP + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x91f0bbu; recomp_jump(c, 0x91f0c7u); return; }  /* 0091f0bb JE 0x91f0c7 */
    c->eip = 0x91f0bbu; recomp_jump(c, 0x91f0bdu); return;
}
__attribute__((noinline)) void fn_0091f0bd(X86 *RECOMP_CTX c) {
    {   /* 0091f0bd ADD ECX,0x4 */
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
    {   /* 0091f0c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f0c1 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f0c7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f0c1u; recomp_jump(c, 0x91f0c7u); return;
}
__attribute__((noinline)) void fn_0091f0c7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x60u));  /* 0091f0c7 MOV EDI,dword ptr [EBX + 0x60] */
    {   /* 0091f0ca INC EDI */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0091f0cb MOV dword ptr [ESP + 0x28],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[7]));  /* 0091f0cf MOV dword ptr [EBX + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 0091f0d2 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x28u);  /* 0091f0d5 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0091f0d9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f0da PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0091f0db LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0091f0de MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 0091f0e6 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f0ebu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x91f0e6u; recomp_jump(c, 0x91f0ebu); return;
}
__attribute__((noinline)) void fn_0091f0eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 0091f0eb MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 0091f0ee DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0091f0ef MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 0091f0f7 MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x91f0fau; recomp_jump(c, 0x91f103u); return; }  /* 0091f0fa JNE 0x91f103 */
    c->eip = 0x91f0fau; recomp_jump(c, 0x91f0fcu); return;
}
__attribute__((noinline)) void fn_0091f0fc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0091f0fc MOV ECX,EBX */
    {   /* 0091f0fe CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f103u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x91f0feu; recomp_jump(c, 0x91f103u); return;
}
__attribute__((noinline)) void fn_0091f103(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0091f103 MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0091f106 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0091f10a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0091f10b INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0091f10c MOV dword ptr [ESI + 0x38],EAX */
    {   /* 0091f10f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0091f110 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0091f111 MOV dword ptr FS:[0x0],ECX */
    {   /* 0091f118 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0091f119 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0091f11c RET 0x10 */
}
__attribute__((noinline)) void fn_0091f120(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0091f120 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0091f126 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f128 PUSH 0x9956b8 */
        uint32_t v_ = 0x9956b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f12d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0091f12e MOV dword ptr FS:[0x0],ESP */
    {   /* 0091f135 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f136 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xb53998u);  /* 0091f137 MOV EBP,dword ptr [0xb53998] */
    {   /* 0091f13d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f13e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0091f13f MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 0091f143 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 0091f146 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0091f147 MOV ESI,ECX */
    {   /* 0091f149 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f14eu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x91f149u; recomp_jump(c, 0x91f14eu); return;
}
__attribute__((noinline)) void fn_0091f14e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0xcu));  /* 0091f14e MOV EBX,dword ptr [EDI + 0xc] */
    {   /* 0091f151 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f152 MOV ECX,ESI */
    {   /* 0091f154 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f159u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x91f154u; recomp_jump(c, 0x91f159u); return;
}
__attribute__((noinline)) void fn_0091f159(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 0091f159 MOV EDI,dword ptr [EDI + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0091f15c MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0091f160 MOV EAX,dword ptr [ESI] */
    {   /* 0091f162 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f163 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f164 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f165 MOV ECX,ESI */
    {   /* 0091f167 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x91f16du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f167u; recomp_jump(c, 0x91f16du); return;
}
__attribute__((noinline)) void fn_0091f16d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 0091f16d MOV EDX,dword ptr [EBP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0091f170 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32(c->r[2]);  /* 0091f174 MOV EDI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[1]);  /* 0091f176 MOV EAX,dword ptr [ECX] */
    {   /* 0091f178 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0091f17a MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 0091f17e CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x91f184u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f17eu; recomp_jump(c, 0x91f184u); return;
}
__attribute__((noinline)) void fn_0091f184(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0091f184 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 0091f187 MOV EBX,EAX */
    {   /* 0091f189 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x91f18bu; recomp_jump(c, 0x91f1c0u); return; }  /* 0091f18b JE 0x91f1c0 */
    c->eip = 0x91f18bu; recomp_jump(c, 0x91f18du); return;
}
__attribute__((noinline)) void fn_0091f18d(X86 *RECOMP_CTX c) {
    {   /* 0091f18d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f18fu; recomp_jump(c, 0x91f1abu); return; }  /* 0091f18f JE 0x91f1ab */
    c->eip = 0x91f18fu; recomp_jump(c, 0x91f191u); return;
}
__attribute__((noinline)) void fn_0091f191(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0091f191 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0091f194 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f195 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f19bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f195u; recomp_jump(c, 0x91f19bu); return;
}
__attribute__((noinline)) void fn_0091f19b(X86 *RECOMP_CTX c) {
    {   /* 0091f19b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f19du; recomp_jump(c, 0x91f1abu); return; }  /* 0091f19d JNE 0x91f1ab */
    c->eip = 0x91f19du; recomp_jump(c, 0x91f19fu); return;
}
__attribute__((noinline)) void fn_0091f19f(X86 *RECOMP_CTX c) {
    {   /* 0091f19f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f1a1u; recomp_jump(c, 0x91f1abu); return; }  /* 0091f1a1 JE 0x91f1ab */
    c->eip = 0x91f1a1u; recomp_jump(c, 0x91f1a3u); return;
}
__attribute__((noinline)) void fn_0091f1a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0091f1a3 MOV EDX,dword ptr [EDI] */
    {   /* 0091f1a5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091f1a7 MOV ECX,EDI */
    {   /* 0091f1a9 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f1abu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f1a9u; recomp_jump(c, 0x91f1abu); return;
}
__attribute__((noinline)) void fn_0091f1ab(X86 *RECOMP_CTX c) {
    {   /* 0091f1ab TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0091f1ad MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0091f1b1 MOV dword ptr [EAX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x91f1b4u; recomp_jump(c, 0x91f1c0u); return; }  /* 0091f1b4 JE 0x91f1c0 */
    c->eip = 0x91f1b4u; recomp_jump(c, 0x91f1b6u); return;
}
__attribute__((noinline)) void fn_0091f1b6(X86 *RECOMP_CTX c) {
    {   /* 0091f1b6 ADD EBX,0x4 */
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
    {   /* 0091f1b9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f1ba CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f1c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f1bau; recomp_jump(c, 0x91f1c0u); return;
}
__attribute__((noinline)) void fn_0091f1c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091f1c0 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 0091f1c3 MOV EDI,dword ptr [ECX + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0091f1c6 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0091f1ca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f1cc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f1cd MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 0091f1cf MOV dword ptr [ESP + 0x30],EDI */
    {   /* 0091f1d3 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f1d8u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x91f1d3u; recomp_jump(c, 0x91f1d8u); return;
}
__attribute__((noinline)) void fn_0091f1d8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0091f1d8 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 0091f1db MOV EBX,EAX */
    {   /* 0091f1dd CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x91f1dfu; recomp_jump(c, 0x91f214u); return; }  /* 0091f1df JE 0x91f214 */
    c->eip = 0x91f1dfu; recomp_jump(c, 0x91f1e1u); return;
}
__attribute__((noinline)) void fn_0091f1e1(X86 *RECOMP_CTX c) {
    {   /* 0091f1e1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f1e3u; recomp_jump(c, 0x91f1ffu); return; }  /* 0091f1e3 JE 0x91f1ff */
    c->eip = 0x91f1e3u; recomp_jump(c, 0x91f1e5u); return;
}
__attribute__((noinline)) void fn_0091f1e5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0091f1e5 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0091f1e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f1e9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f1efu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f1e9u; recomp_jump(c, 0x91f1efu); return;
}
__attribute__((noinline)) void fn_0091f1ef(X86 *RECOMP_CTX c) {
    {   /* 0091f1ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f1f1u; recomp_jump(c, 0x91f1ffu); return; }  /* 0091f1f1 JNE 0x91f1ff */
    c->eip = 0x91f1f1u; recomp_jump(c, 0x91f1f3u); return;
}
__attribute__((noinline)) void fn_0091f1f3(X86 *RECOMP_CTX c) {
    {   /* 0091f1f3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f1f5u; recomp_jump(c, 0x91f1ffu); return; }  /* 0091f1f5 JE 0x91f1ff */
    c->eip = 0x91f1f5u; recomp_jump(c, 0x91f1f7u); return;
}
__attribute__((noinline)) void fn_0091f1f7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0091f1f7 MOV EDX,dword ptr [EDI] */
    {   /* 0091f1f9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091f1fb MOV ECX,EDI */
    {   /* 0091f1fd CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f1ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f1fdu; recomp_jump(c, 0x91f1ffu); return;
}
__attribute__((noinline)) void fn_0091f1ff(X86 *RECOMP_CTX c) {
    {   /* 0091f1ff TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0091f201 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0091f205 MOV dword ptr [EAX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x91f208u; recomp_jump(c, 0x91f214u); return; }  /* 0091f208 JE 0x91f214 */
    c->eip = 0x91f208u; recomp_jump(c, 0x91f20au); return;
}
__attribute__((noinline)) void fn_0091f20a(X86 *RECOMP_CTX c) {
    {   /* 0091f20a ADD EBX,0x4 */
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
    {   /* 0091f20d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f20e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f214u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f20eu; recomp_jump(c, 0x91f214u); return;
}
__attribute__((noinline)) void fn_0091f214(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091f214 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32((c->r[1] + 0x14u));  /* 0091f217 MOV EBX,dword ptr [ECX + 0x14] */
    c->r[0] = rd32(0xb4f420u);  /* 0091f21a MOV EAX,dword ptr [0xb4f420] */
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 0091f21f MOV EDI,dword ptr [EBX + 0x4] */
    {   /* 0091f222 CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 0091f224 MOV ECX,EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 0091f226 MOV dword ptr [ESP + 0x2c],ECX */
    if (c->eflags_zf) { c->eip = 0x91f22au; recomp_jump(c, 0x91f25fu); return; }  /* 0091f22a JE 0x91f25f */
    c->eip = 0x91f22au; recomp_jump(c, 0x91f22cu); return;
}
__attribute__((noinline)) void fn_0091f22c(X86 *RECOMP_CTX c) {
    {   /* 0091f22c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f22eu; recomp_jump(c, 0x91f24eu); return; }  /* 0091f22e JE 0x91f24e */
    c->eip = 0x91f22eu; recomp_jump(c, 0x91f230u); return;
}
__attribute__((noinline)) void fn_0091f230(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0091f230 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0091f233 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f234 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f23au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f234u; recomp_jump(c, 0x91f23au); return;
}
__attribute__((noinline)) void fn_0091f23a(X86 *RECOMP_CTX c) {
    {   /* 0091f23a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f23cu; recomp_jump(c, 0x91f24au); return; }  /* 0091f23c JNE 0x91f24a */
    c->eip = 0x91f23cu; recomp_jump(c, 0x91f23eu); return;
}
__attribute__((noinline)) void fn_0091f23e(X86 *RECOMP_CTX c) {
    {   /* 0091f23e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f240u; recomp_jump(c, 0x91f24au); return; }  /* 0091f240 JE 0x91f24a */
    c->eip = 0x91f240u; recomp_jump(c, 0x91f242u); return;
}
__attribute__((noinline)) void fn_0091f242(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0091f242 MOV EAX,dword ptr [EDI] */
    {   /* 0091f244 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091f246 MOV ECX,EDI */
    {   /* 0091f248 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f24au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f248u; recomp_jump(c, 0x91f24au); return;
}
__attribute__((noinline)) void fn_0091f24a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0091f24a MOV ECX,dword ptr [ESP + 0x2c] */
    c->eip = 0x91f24au; recomp_jump(c, 0x91f24eu); return;
}
__attribute__((noinline)) void fn_0091f24e(X86 *RECOMP_CTX c) {
    {   /* 0091f24e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[1]));  /* 0091f250 MOV dword ptr [EBX + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x91f253u; recomp_jump(c, 0x91f25fu); return; }  /* 0091f253 JE 0x91f25f */
    c->eip = 0x91f253u; recomp_jump(c, 0x91f255u); return;
}
__attribute__((noinline)) void fn_0091f255(X86 *RECOMP_CTX c) {
    {   /* 0091f255 ADD ECX,0x4 */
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
    {   /* 0091f258 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f259 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f25fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f259u; recomp_jump(c, 0x91f25fu); return;
}
__attribute__((noinline)) void fn_0091f25f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x60u));  /* 0091f25f MOV EDI,dword ptr [EBP + 0x60] */
    {   /* 0091f262 INC EDI */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 0091f263 MOV dword ptr [ESP + 0x2c],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[7]));  /* 0091f267 MOV dword ptr [EBP + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 0091f26a MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x2cu);  /* 0091f26d LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0091f271 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f272 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0091f273 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0091f276 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 0091f27e CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f283u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x91f27eu; recomp_jump(c, 0x91f283u); return;
}
__attribute__((noinline)) void fn_0091f283(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 0091f283 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 0091f286 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0091f287 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 0091f28f MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x91f292u; recomp_jump(c, 0x91f29bu); return; }  /* 0091f292 JNE 0x91f29b */
    c->eip = 0x91f292u; recomp_jump(c, 0x91f294u); return;
}
__attribute__((noinline)) void fn_0091f294(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0091f294 MOV ECX,EBP */
    {   /* 0091f296 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f29bu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x91f296u; recomp_jump(c, 0x91f29bu); return;
}
__attribute__((noinline)) void fn_0091f29b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0091f29b MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0091f29e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0091f2a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0091f2a3 INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0091f2a4 MOV dword ptr [ESI + 0x38],EAX */
    {   /* 0091f2a7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0091f2a8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0091f2a9 MOV dword ptr FS:[0x0],ECX */
    {   /* 0091f2b0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0091f2b1 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0091f2b4 RET 0x10 */
}
__attribute__((noinline)) void fn_0091f2c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0091f2c0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0091f2c6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f2c8 PUSH 0x9956d8 */
        uint32_t v_ = 0x9956d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f2cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0091f2ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0091f2d5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb5399cu);  /* 0091f2d6 MOV EBX,dword ptr [0xb5399c] */
    {   /* 0091f2dc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 0091f2dd MOV EBP,dword ptr [ESP + 0x20] */
    {   /* 0091f2e1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f2e2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 0091f2e3 MOV EDI,dword ptr [EBP + 0xc] */
    {   /* 0091f2e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0091f2e7 MOV ESI,ECX */
    {   /* 0091f2e9 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f2eeu);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x91f2e9u; recomp_jump(c, 0x91f2eeu); return;
}
__attribute__((noinline)) void fn_0091f2ee(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x10u));  /* 0091f2ee MOV EBP,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0091f2f1 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0091f2f5 MOV EAX,dword ptr [ESI] */
    {   /* 0091f2f7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f2f8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f2f9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f2fa MOV ECX,ESI */
    {   /* 0091f2fc CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x91f302u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f2fcu; recomp_jump(c, 0x91f302u); return;
}
__attribute__((noinline)) void fn_0091f302(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 0091f302 MOV EDX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 0091f305 MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32(c->r[2]);  /* 0091f309 MOV EDI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[5]);  /* 0091f30b MOV EAX,dword ptr [EBP] */
    {   /* 0091f30e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0091f310 MOV ECX,EBP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0091f312 MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 0091f316 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x91f31cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f316u; recomp_jump(c, 0x91f31cu); return;
}
__attribute__((noinline)) void fn_0091f31c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0091f31c MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0091f31f CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0091f321 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x91f325u; recomp_jump(c, 0x91f35eu); return; }  /* 0091f325 JE 0x91f35e */
    c->eip = 0x91f325u; recomp_jump(c, 0x91f327u); return;
}
__attribute__((noinline)) void fn_0091f327(X86 *RECOMP_CTX c) {
    {   /* 0091f327 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f329u; recomp_jump(c, 0x91f349u); return; }  /* 0091f329 JE 0x91f349 */
    c->eip = 0x91f329u; recomp_jump(c, 0x91f32bu); return;
}
__attribute__((noinline)) void fn_0091f32b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0091f32b LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0091f32e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f32f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f335u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f32fu; recomp_jump(c, 0x91f335u); return;
}
__attribute__((noinline)) void fn_0091f335(X86 *RECOMP_CTX c) {
    {   /* 0091f335 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f337u; recomp_jump(c, 0x91f345u); return; }  /* 0091f337 JNE 0x91f345 */
    c->eip = 0x91f337u; recomp_jump(c, 0x91f339u); return;
}
__attribute__((noinline)) void fn_0091f339(X86 *RECOMP_CTX c) {
    {   /* 0091f339 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f33bu; recomp_jump(c, 0x91f345u); return; }  /* 0091f33b JE 0x91f345 */
    c->eip = 0x91f33bu; recomp_jump(c, 0x91f33du); return;
}
__attribute__((noinline)) void fn_0091f33d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0091f33d MOV EDX,dword ptr [EDI] */
    {   /* 0091f33f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091f341 MOV ECX,EDI */
    {   /* 0091f343 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f345u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f343u; recomp_jump(c, 0x91f345u); return;
}
__attribute__((noinline)) void fn_0091f345(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0091f345 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x91f345u; recomp_jump(c, 0x91f349u); return;
}
__attribute__((noinline)) void fn_0091f349(X86 *RECOMP_CTX c) {
    {   /* 0091f349 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0091f34b MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0091f34f MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x91f352u; recomp_jump(c, 0x91f35eu); return; }  /* 0091f352 JE 0x91f35e */
    c->eip = 0x91f352u; recomp_jump(c, 0x91f354u); return;
}
__attribute__((noinline)) void fn_0091f354(X86 *RECOMP_CTX c) {
    {   /* 0091f354 ADD EAX,0x4 */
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
    {   /* 0091f357 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f358 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f35eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f358u; recomp_jump(c, 0x91f35eu); return;
}
__attribute__((noinline)) void fn_0091f35e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 0091f35e MOV EDX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 0091f361 MOV EDI,dword ptr [EDX + 0x4] */
    {   /* 0091f364 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f366 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f367 MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 0091f369 MOV dword ptr [ESP + 0x30],EDI */
    {   /* 0091f36d CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f372u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x91f36du; recomp_jump(c, 0x91f372u); return;
}
__attribute__((noinline)) void fn_0091f372(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0091f372 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0091f375 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0091f377 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x91f37bu; recomp_jump(c, 0x91f3b4u); return; }  /* 0091f37b JE 0x91f3b4 */
    c->eip = 0x91f37bu; recomp_jump(c, 0x91f37du); return;
}
__attribute__((noinline)) void fn_0091f37d(X86 *RECOMP_CTX c) {
    {   /* 0091f37d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f37fu; recomp_jump(c, 0x91f39fu); return; }  /* 0091f37f JE 0x91f39f */
    c->eip = 0x91f37fu; recomp_jump(c, 0x91f381u); return;
}
__attribute__((noinline)) void fn_0091f381(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0091f381 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0091f384 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f385 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f38bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f385u; recomp_jump(c, 0x91f38bu); return;
}
__attribute__((noinline)) void fn_0091f38b(X86 *RECOMP_CTX c) {
    {   /* 0091f38b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f38du; recomp_jump(c, 0x91f39bu); return; }  /* 0091f38d JNE 0x91f39b */
    c->eip = 0x91f38du; recomp_jump(c, 0x91f38fu); return;
}
__attribute__((noinline)) void fn_0091f38f(X86 *RECOMP_CTX c) {
    {   /* 0091f38f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f391u; recomp_jump(c, 0x91f39bu); return; }  /* 0091f391 JE 0x91f39b */
    c->eip = 0x91f391u; recomp_jump(c, 0x91f393u); return;
}
__attribute__((noinline)) void fn_0091f393(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0091f393 MOV EDX,dword ptr [EDI] */
    {   /* 0091f395 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091f397 MOV ECX,EDI */
    {   /* 0091f399 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f39bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f399u; recomp_jump(c, 0x91f39bu); return;
}
__attribute__((noinline)) void fn_0091f39b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0091f39b MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x91f39bu; recomp_jump(c, 0x91f39fu); return;
}
__attribute__((noinline)) void fn_0091f39f(X86 *RECOMP_CTX c) {
    {   /* 0091f39f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0091f3a1 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0091f3a5 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x91f3a8u; recomp_jump(c, 0x91f3b4u); return; }  /* 0091f3a8 JE 0x91f3b4 */
    c->eip = 0x91f3a8u; recomp_jump(c, 0x91f3aau); return;
}
__attribute__((noinline)) void fn_0091f3aa(X86 *RECOMP_CTX c) {
    {   /* 0091f3aa ADD EAX,0x4 */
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
    {   /* 0091f3ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f3ae CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f3b4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f3aeu; recomp_jump(c, 0x91f3b4u); return;
}
__attribute__((noinline)) void fn_0091f3b4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 0091f3b4 MOV EDX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32((c->r[2] + 0x10u));  /* 0091f3b7 MOV EAX,dword ptr [EDX + 0x10] */
    c->r[2] = rd32(c->r[5]);  /* 0091f3ba MOV EDX,dword ptr [EBP] */
    {   /* 0091f3bd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0091f3bf MOV ECX,EBP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0091f3c1 MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 0091f3c5 CALL dword ptr [EDX + 0x90] */
        uint32_t t_ = rd32((c->r[2] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x91f3cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f3c5u; recomp_jump(c, 0x91f3cbu); return;
}
__attribute__((noinline)) void fn_0091f3cb(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0091f3cb MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0091f3cd MOV EAX,dword ptr [ESP + 0x28] */
    c->r[5] = rd32((c->r[0] + 0x4u));  /* 0091f3d1 MOV EBP,dword ptr [EAX + 0x4] */
    {   /* 0091f3d4 CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x91f3d6u; recomp_jump(c, 0x91f40cu); return; }  /* 0091f3d6 JE 0x91f40c */
    c->eip = 0x91f3d6u; recomp_jump(c, 0x91f3d8u); return;
}
__attribute__((noinline)) void fn_0091f3d8(X86 *RECOMP_CTX c) {
    {   /* 0091f3d8 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f3dau; recomp_jump(c, 0x91f3f7u); return; }  /* 0091f3da JE 0x91f3f7 */
    c->eip = 0x91f3dau; recomp_jump(c, 0x91f3dcu); return;
}
__attribute__((noinline)) void fn_0091f3dc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 0091f3dc LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 0091f3df PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f3e0 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f3e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f3e0u; recomp_jump(c, 0x91f3e6u); return;
}
__attribute__((noinline)) void fn_0091f3e6(X86 *RECOMP_CTX c) {
    {   /* 0091f3e6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f3e8u; recomp_jump(c, 0x91f3f7u); return; }  /* 0091f3e8 JNE 0x91f3f7 */
    c->eip = 0x91f3e8u; recomp_jump(c, 0x91f3eau); return;
}
__attribute__((noinline)) void fn_0091f3ea(X86 *RECOMP_CTX c) {
    {   /* 0091f3ea TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f3ecu; recomp_jump(c, 0x91f3f7u); return; }  /* 0091f3ec JE 0x91f3f7 */
    c->eip = 0x91f3ecu; recomp_jump(c, 0x91f3eeu); return;
}
__attribute__((noinline)) void fn_0091f3ee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0091f3ee MOV EDX,dword ptr [EBP] */
    {   /* 0091f3f1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0091f3f3 MOV ECX,EBP */
    {   /* 0091f3f5 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f3f7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f3f5u; recomp_jump(c, 0x91f3f7u); return;
}
__attribute__((noinline)) void fn_0091f3f7(X86 *RECOMP_CTX c) {
    {   /* 0091f3f7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0091f3f9 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 0091f3fd MOV dword ptr [EAX + 0x4],EDI */
    if (c->eflags_zf) { c->eip = 0x91f400u; recomp_jump(c, 0x91f40cu); return; }  /* 0091f400 JE 0x91f40c */
    c->eip = 0x91f400u; recomp_jump(c, 0x91f402u); return;
}
__attribute__((noinline)) void fn_0091f402(X86 *RECOMP_CTX c) {
    {   /* 0091f402 ADD EDI,0x4 */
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
    {   /* 0091f405 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f406 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f40cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f406u; recomp_jump(c, 0x91f40cu); return;
}
__attribute__((noinline)) void fn_0091f40c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 0091f40c MOV ECX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[1] + 0x14u));  /* 0091f40f MOV EBP,dword ptr [ECX + 0x14] */
    c->r[0] = rd32(0xb4f420u);  /* 0091f412 MOV EAX,dword ptr [0xb4f420] */
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 0091f417 MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 0091f41a CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 0091f41c MOV ECX,EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 0091f41e MOV dword ptr [ESP + 0x28],ECX */
    if (c->eflags_zf) { c->eip = 0x91f422u; recomp_jump(c, 0x91f457u); return; }  /* 0091f422 JE 0x91f457 */
    c->eip = 0x91f422u; recomp_jump(c, 0x91f424u); return;
}
__attribute__((noinline)) void fn_0091f424(X86 *RECOMP_CTX c) {
    {   /* 0091f424 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f426u; recomp_jump(c, 0x91f446u); return; }  /* 0091f426 JE 0x91f446 */
    c->eip = 0x91f426u; recomp_jump(c, 0x91f428u); return;
}
__attribute__((noinline)) void fn_0091f428(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0091f428 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0091f42b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f42c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f432u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f42cu; recomp_jump(c, 0x91f432u); return;
}
__attribute__((noinline)) void fn_0091f432(X86 *RECOMP_CTX c) {
    {   /* 0091f432 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f434u; recomp_jump(c, 0x91f442u); return; }  /* 0091f434 JNE 0x91f442 */
    c->eip = 0x91f434u; recomp_jump(c, 0x91f436u); return;
}
__attribute__((noinline)) void fn_0091f436(X86 *RECOMP_CTX c) {
    {   /* 0091f436 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f438u; recomp_jump(c, 0x91f442u); return; }  /* 0091f438 JE 0x91f442 */
    c->eip = 0x91f438u; recomp_jump(c, 0x91f43au); return;
}
__attribute__((noinline)) void fn_0091f43a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0091f43a MOV EAX,dword ptr [EDI] */
    {   /* 0091f43c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091f43e MOV ECX,EDI */
    {   /* 0091f440 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f442u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f440u; recomp_jump(c, 0x91f442u); return;
}
__attribute__((noinline)) void fn_0091f442(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0091f442 MOV ECX,dword ptr [ESP + 0x28] */
    c->eip = 0x91f442u; recomp_jump(c, 0x91f446u); return;
}
__attribute__((noinline)) void fn_0091f446(X86 *RECOMP_CTX c) {
    {   /* 0091f446 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[1]));  /* 0091f448 MOV dword ptr [EBP + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x91f44bu; recomp_jump(c, 0x91f457u); return; }  /* 0091f44b JE 0x91f457 */
    c->eip = 0x91f44bu; recomp_jump(c, 0x91f44du); return;
}
__attribute__((noinline)) void fn_0091f44d(X86 *RECOMP_CTX c) {
    {   /* 0091f44d ADD ECX,0x4 */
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
    {   /* 0091f450 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f451 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f457u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f451u; recomp_jump(c, 0x91f457u); return;
}
__attribute__((noinline)) void fn_0091f457(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x60u));  /* 0091f457 MOV EDI,dword ptr [EBX + 0x60] */
    {   /* 0091f45a INC EDI */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0091f45b MOV dword ptr [ESP + 0x28],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[7]));  /* 0091f45f MOV dword ptr [EBX + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 0091f462 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x28u);  /* 0091f465 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0091f469 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f46a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0091f46b LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0091f46e MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 0091f476 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f47bu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x91f476u; recomp_jump(c, 0x91f47bu); return;
}
__attribute__((noinline)) void fn_0091f47b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 0091f47b MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 0091f47e DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0091f47f MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 0091f487 MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x91f48au; recomp_jump(c, 0x91f493u); return; }  /* 0091f48a JNE 0x91f493 */
    c->eip = 0x91f48au; recomp_jump(c, 0x91f48cu); return;
}
__attribute__((noinline)) void fn_0091f48c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0091f48c MOV ECX,EBX */
    {   /* 0091f48e CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f493u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x91f48eu; recomp_jump(c, 0x91f493u); return;
}
__attribute__((noinline)) void fn_0091f493(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0091f493 MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0091f496 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0091f49a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0091f49b INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0091f49c MOV dword ptr [ESI + 0x38],EAX */
    {   /* 0091f49f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0091f4a0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0091f4a1 MOV dword ptr FS:[0x0],ECX */
    {   /* 0091f4a8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0091f4a9 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0091f4ac RET 0x10 */
}
__attribute__((noinline)) void fn_0091f4b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0091f4b0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0091f4b6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f4b8 PUSH 0x9956b8 */
        uint32_t v_ = 0x9956b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f4bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0091f4be MOV dword ptr FS:[0x0],ESP */
    {   /* 0091f4c5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f4c6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xb539a0u);  /* 0091f4c7 MOV EBP,dword ptr [0xb539a0] */
    {   /* 0091f4cd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f4ce PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0091f4cf MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 0091f4d3 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 0091f4d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0091f4d7 MOV ESI,ECX */
    {   /* 0091f4d9 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f4deu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x91f4d9u; recomp_jump(c, 0x91f4deu); return;
}
__attribute__((noinline)) void fn_0091f4de(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0xcu));  /* 0091f4de MOV EBX,dword ptr [EDI + 0xc] */
    {   /* 0091f4e1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f4e2 MOV ECX,ESI */
    {   /* 0091f4e4 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f4e9u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x91f4e4u; recomp_jump(c, 0x91f4e9u); return;
}
__attribute__((noinline)) void fn_0091f4e9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 0091f4e9 MOV EDI,dword ptr [EDI + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0091f4ec MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0091f4f0 MOV EAX,dword ptr [ESI] */
    {   /* 0091f4f2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f4f3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f4f4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f4f5 MOV ECX,ESI */
    {   /* 0091f4f7 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x91f4fdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f4f7u; recomp_jump(c, 0x91f4fdu); return;
}
__attribute__((noinline)) void fn_0091f4fd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 0091f4fd MOV EDX,dword ptr [EBP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0091f500 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32(c->r[2]);  /* 0091f504 MOV EDI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[1]);  /* 0091f506 MOV EAX,dword ptr [ECX] */
    {   /* 0091f508 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0091f50a MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 0091f50e CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x91f514u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f50eu; recomp_jump(c, 0x91f514u); return;
}
__attribute__((noinline)) void fn_0091f514(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0091f514 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 0091f517 MOV EBX,EAX */
    {   /* 0091f519 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x91f51bu; recomp_jump(c, 0x91f550u); return; }  /* 0091f51b JE 0x91f550 */
    c->eip = 0x91f51bu; recomp_jump(c, 0x91f51du); return;
}
__attribute__((noinline)) void fn_0091f51d(X86 *RECOMP_CTX c) {
    {   /* 0091f51d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f51fu; recomp_jump(c, 0x91f53bu); return; }  /* 0091f51f JE 0x91f53b */
    c->eip = 0x91f51fu; recomp_jump(c, 0x91f521u); return;
}
__attribute__((noinline)) void fn_0091f521(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0091f521 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0091f524 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f525 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f52bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f525u; recomp_jump(c, 0x91f52bu); return;
}
__attribute__((noinline)) void fn_0091f52b(X86 *RECOMP_CTX c) {
    {   /* 0091f52b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f52du; recomp_jump(c, 0x91f53bu); return; }  /* 0091f52d JNE 0x91f53b */
    c->eip = 0x91f52du; recomp_jump(c, 0x91f52fu); return;
}
__attribute__((noinline)) void fn_0091f52f(X86 *RECOMP_CTX c) {
    {   /* 0091f52f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f531u; recomp_jump(c, 0x91f53bu); return; }  /* 0091f531 JE 0x91f53b */
    c->eip = 0x91f531u; recomp_jump(c, 0x91f533u); return;
}
__attribute__((noinline)) void fn_0091f533(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0091f533 MOV EDX,dword ptr [EDI] */
    {   /* 0091f535 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091f537 MOV ECX,EDI */
    {   /* 0091f539 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f53bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f539u; recomp_jump(c, 0x91f53bu); return;
}
__attribute__((noinline)) void fn_0091f53b(X86 *RECOMP_CTX c) {
    {   /* 0091f53b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0091f53d MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0091f541 MOV dword ptr [EAX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x91f544u; recomp_jump(c, 0x91f550u); return; }  /* 0091f544 JE 0x91f550 */
    c->eip = 0x91f544u; recomp_jump(c, 0x91f546u); return;
}
__attribute__((noinline)) void fn_0091f546(X86 *RECOMP_CTX c) {
    {   /* 0091f546 ADD EBX,0x4 */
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
    {   /* 0091f549 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f54a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f550u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f54au; recomp_jump(c, 0x91f550u); return;
}
__attribute__((noinline)) void fn_0091f550(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091f550 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 0091f553 MOV EDI,dword ptr [ECX + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0091f556 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0091f55a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f55c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f55d MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 0091f55f MOV dword ptr [ESP + 0x30],EDI */
    {   /* 0091f563 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f568u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x91f563u; recomp_jump(c, 0x91f568u); return;
}
__attribute__((noinline)) void fn_0091f568(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0091f568 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 0091f56b MOV EBX,EAX */
    {   /* 0091f56d CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x91f56fu; recomp_jump(c, 0x91f5a4u); return; }  /* 0091f56f JE 0x91f5a4 */
    c->eip = 0x91f56fu; recomp_jump(c, 0x91f571u); return;
}
__attribute__((noinline)) void fn_0091f571(X86 *RECOMP_CTX c) {
    {   /* 0091f571 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f573u; recomp_jump(c, 0x91f58fu); return; }  /* 0091f573 JE 0x91f58f */
    c->eip = 0x91f573u; recomp_jump(c, 0x91f575u); return;
}
__attribute__((noinline)) void fn_0091f575(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0091f575 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0091f578 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f579 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f57fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f579u; recomp_jump(c, 0x91f57fu); return;
}
__attribute__((noinline)) void fn_0091f57f(X86 *RECOMP_CTX c) {
    {   /* 0091f57f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f581u; recomp_jump(c, 0x91f58fu); return; }  /* 0091f581 JNE 0x91f58f */
    c->eip = 0x91f581u; recomp_jump(c, 0x91f583u); return;
}
__attribute__((noinline)) void fn_0091f583(X86 *RECOMP_CTX c) {
    {   /* 0091f583 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f585u; recomp_jump(c, 0x91f58fu); return; }  /* 0091f585 JE 0x91f58f */
    c->eip = 0x91f585u; recomp_jump(c, 0x91f587u); return;
}
__attribute__((noinline)) void fn_0091f587(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0091f587 MOV EDX,dword ptr [EDI] */
    {   /* 0091f589 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091f58b MOV ECX,EDI */
    {   /* 0091f58d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f58fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f58du; recomp_jump(c, 0x91f58fu); return;
}
__attribute__((noinline)) void fn_0091f58f(X86 *RECOMP_CTX c) {
    {   /* 0091f58f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0091f591 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0091f595 MOV dword ptr [EAX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x91f598u; recomp_jump(c, 0x91f5a4u); return; }  /* 0091f598 JE 0x91f5a4 */
    c->eip = 0x91f598u; recomp_jump(c, 0x91f59au); return;
}
__attribute__((noinline)) void fn_0091f59a(X86 *RECOMP_CTX c) {
    {   /* 0091f59a ADD EBX,0x4 */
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
    {   /* 0091f59d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f59e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f5a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f59eu; recomp_jump(c, 0x91f5a4u); return;
}
__attribute__((noinline)) void fn_0091f5a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091f5a4 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x14u));  /* 0091f5a7 MOV EDI,dword ptr [ECX + 0x14] */
    c->r[0] = rd32(0xb4f420u);  /* 0091f5aa MOV EAX,dword ptr [0xb4f420] */
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 0091f5af MOV EBX,dword ptr [EDI + 0x4] */
    {   /* 0091f5b2 ADD EDI,0x4 */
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
    {   /* 0091f5b5 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0091f5b7 MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_zf) { c->eip = 0x91f5bbu; recomp_jump(c, 0x91f5efu); return; }  /* 0091f5bb JE 0x91f5ef */
    c->eip = 0x91f5bbu; recomp_jump(c, 0x91f5bdu); return;
}
__attribute__((noinline)) void fn_0091f5bd(X86 *RECOMP_CTX c) {
    {   /* 0091f5bd TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f5bfu; recomp_jump(c, 0x91f5dfu); return; }  /* 0091f5bf JE 0x91f5df */
    c->eip = 0x91f5bfu; recomp_jump(c, 0x91f5c1u); return;
}
__attribute__((noinline)) void fn_0091f5c1(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 0091f5c1 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 0091f5c4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f5c5 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f5cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f5c5u; recomp_jump(c, 0x91f5cbu); return;
}
__attribute__((noinline)) void fn_0091f5cb(X86 *RECOMP_CTX c) {
    {   /* 0091f5cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f5cdu; recomp_jump(c, 0x91f5dbu); return; }  /* 0091f5cd JNE 0x91f5db */
    c->eip = 0x91f5cdu; recomp_jump(c, 0x91f5cfu); return;
}
__attribute__((noinline)) void fn_0091f5cf(X86 *RECOMP_CTX c) {
    {   /* 0091f5cf TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f5d1u; recomp_jump(c, 0x91f5dbu); return; }  /* 0091f5d1 JE 0x91f5db */
    c->eip = 0x91f5d1u; recomp_jump(c, 0x91f5d3u); return;
}
__attribute__((noinline)) void fn_0091f5d3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0091f5d3 MOV EAX,dword ptr [EBX] */
    {   /* 0091f5d5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091f5d7 MOV ECX,EBX */
    {   /* 0091f5d9 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f5dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f5d9u; recomp_jump(c, 0x91f5dbu); return;
}
__attribute__((noinline)) void fn_0091f5db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0091f5db MOV EAX,dword ptr [ESP + 0x2c] */
    c->eip = 0x91f5dbu; recomp_jump(c, 0x91f5dfu); return;
}
__attribute__((noinline)) void fn_0091f5df(X86 *RECOMP_CTX c) {
    {   /* 0091f5df TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0091f5e1 MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x91f5e3u; recomp_jump(c, 0x91f5efu); return; }  /* 0091f5e3 JE 0x91f5ef */
    c->eip = 0x91f5e3u; recomp_jump(c, 0x91f5e5u); return;
}
__attribute__((noinline)) void fn_0091f5e5(X86 *RECOMP_CTX c) {
    {   /* 0091f5e5 ADD EAX,0x4 */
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
    {   /* 0091f5e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f5e9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f5efu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f5e9u; recomp_jump(c, 0x91f5efu); return;
}
__attribute__((noinline)) void fn_0091f5ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091f5ef MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x18u));  /* 0091f5f2 MOV EDI,dword ptr [ECX + 0x18] */
    c->r[0] = rd32(0xb4f414u);  /* 0091f5f5 MOV EAX,dword ptr [0xb4f414] */
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 0091f5fa MOV EBX,dword ptr [EDI + 0x4] */
    {   /* 0091f5fd ADD EDI,0x4 */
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
    {   /* 0091f600 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0091f602 MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_zf) { c->eip = 0x91f606u; recomp_jump(c, 0x91f63au); return; }  /* 0091f606 JE 0x91f63a */
    c->eip = 0x91f606u; recomp_jump(c, 0x91f608u); return;
}
__attribute__((noinline)) void fn_0091f608(X86 *RECOMP_CTX c) {
    {   /* 0091f608 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f60au; recomp_jump(c, 0x91f62au); return; }  /* 0091f60a JE 0x91f62a */
    c->eip = 0x91f60au; recomp_jump(c, 0x91f60cu); return;
}
__attribute__((noinline)) void fn_0091f60c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 0091f60c LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 0091f60f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f610 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f616u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f610u; recomp_jump(c, 0x91f616u); return;
}
__attribute__((noinline)) void fn_0091f616(X86 *RECOMP_CTX c) {
    {   /* 0091f616 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f618u; recomp_jump(c, 0x91f626u); return; }  /* 0091f618 JNE 0x91f626 */
    c->eip = 0x91f618u; recomp_jump(c, 0x91f61au); return;
}
__attribute__((noinline)) void fn_0091f61a(X86 *RECOMP_CTX c) {
    {   /* 0091f61a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f61cu; recomp_jump(c, 0x91f626u); return; }  /* 0091f61c JE 0x91f626 */
    c->eip = 0x91f61cu; recomp_jump(c, 0x91f61eu); return;
}
__attribute__((noinline)) void fn_0091f61e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0091f61e MOV EAX,dword ptr [EBX] */
    {   /* 0091f620 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091f622 MOV ECX,EBX */
    {   /* 0091f624 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f626u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f624u; recomp_jump(c, 0x91f626u); return;
}
__attribute__((noinline)) void fn_0091f626(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0091f626 MOV EAX,dword ptr [ESP + 0x2c] */
    c->eip = 0x91f626u; recomp_jump(c, 0x91f62au); return;
}
__attribute__((noinline)) void fn_0091f62a(X86 *RECOMP_CTX c) {
    {   /* 0091f62a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0091f62c MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x91f62eu; recomp_jump(c, 0x91f63au); return; }  /* 0091f62e JE 0x91f63a */
    c->eip = 0x91f62eu; recomp_jump(c, 0x91f630u); return;
}
__attribute__((noinline)) void fn_0091f630(X86 *RECOMP_CTX c) {
    {   /* 0091f630 ADD EAX,0x4 */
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
    {   /* 0091f633 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f634 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f63au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f634u; recomp_jump(c, 0x91f63au); return;
}
__attribute__((noinline)) void fn_0091f63a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091f63a MOV ECX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32((c->r[1] + 0x1cu));  /* 0091f63d MOV EBX,dword ptr [ECX + 0x1c] */
    c->r[0] = rd32(0xb4f3c8u);  /* 0091f640 MOV EAX,dword ptr [0xb4f3c8] */
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 0091f645 MOV EDI,dword ptr [EBX + 0x4] */
    {   /* 0091f648 CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 0091f64a MOV ECX,EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 0091f64c MOV dword ptr [ESP + 0x2c],ECX */
    if (c->eflags_zf) { c->eip = 0x91f650u; recomp_jump(c, 0x91f685u); return; }  /* 0091f650 JE 0x91f685 */
    c->eip = 0x91f650u; recomp_jump(c, 0x91f652u); return;
}
__attribute__((noinline)) void fn_0091f652(X86 *RECOMP_CTX c) {
    {   /* 0091f652 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f654u; recomp_jump(c, 0x91f674u); return; }  /* 0091f654 JE 0x91f674 */
    c->eip = 0x91f654u; recomp_jump(c, 0x91f656u); return;
}
__attribute__((noinline)) void fn_0091f656(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0091f656 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0091f659 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f65a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f660u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f65au; recomp_jump(c, 0x91f660u); return;
}
__attribute__((noinline)) void fn_0091f660(X86 *RECOMP_CTX c) {
    {   /* 0091f660 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f662u; recomp_jump(c, 0x91f670u); return; }  /* 0091f662 JNE 0x91f670 */
    c->eip = 0x91f662u; recomp_jump(c, 0x91f664u); return;
}
__attribute__((noinline)) void fn_0091f664(X86 *RECOMP_CTX c) {
    {   /* 0091f664 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f666u; recomp_jump(c, 0x91f670u); return; }  /* 0091f666 JE 0x91f670 */
    c->eip = 0x91f666u; recomp_jump(c, 0x91f668u); return;
}
__attribute__((noinline)) void fn_0091f668(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0091f668 MOV EAX,dword ptr [EDI] */
    {   /* 0091f66a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091f66c MOV ECX,EDI */
    {   /* 0091f66e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f670u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f66eu; recomp_jump(c, 0x91f670u); return;
}
__attribute__((noinline)) void fn_0091f670(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0091f670 MOV ECX,dword ptr [ESP + 0x2c] */
    c->eip = 0x91f670u; recomp_jump(c, 0x91f674u); return;
}
__attribute__((noinline)) void fn_0091f674(X86 *RECOMP_CTX c) {
    {   /* 0091f674 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[1]));  /* 0091f676 MOV dword ptr [EBX + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x91f679u; recomp_jump(c, 0x91f685u); return; }  /* 0091f679 JE 0x91f685 */
    c->eip = 0x91f679u; recomp_jump(c, 0x91f67bu); return;
}
__attribute__((noinline)) void fn_0091f67b(X86 *RECOMP_CTX c) {
    {   /* 0091f67b ADD ECX,0x4 */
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
    {   /* 0091f67e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f67f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f685u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f67fu; recomp_jump(c, 0x91f685u); return;
}
__attribute__((noinline)) void fn_0091f685(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x60u));  /* 0091f685 MOV EDI,dword ptr [EBP + 0x60] */
    {   /* 0091f688 INC EDI */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 0091f689 MOV dword ptr [ESP + 0x2c],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[7]));  /* 0091f68d MOV dword ptr [EBP + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 0091f690 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x2cu);  /* 0091f693 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0091f697 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f698 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0091f699 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0091f69c MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 0091f6a4 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f6a9u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x91f6a4u; recomp_jump(c, 0x91f6a9u); return;
}
__attribute__((noinline)) void fn_0091f6a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 0091f6a9 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 0091f6ac DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0091f6ad MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 0091f6b5 MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x91f6b8u; recomp_jump(c, 0x91f6c1u); return; }  /* 0091f6b8 JNE 0x91f6c1 */
    c->eip = 0x91f6b8u; recomp_jump(c, 0x91f6bau); return;
}
__attribute__((noinline)) void fn_0091f6ba(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0091f6ba MOV ECX,EBP */
    {   /* 0091f6bc CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f6c1u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x91f6bcu; recomp_jump(c, 0x91f6c1u); return;
}
__attribute__((noinline)) void fn_0091f6c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0091f6c1 MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0091f6c4 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0091f6c8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0091f6c9 INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0091f6ca MOV dword ptr [ESI + 0x38],EAX */
    {   /* 0091f6cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0091f6ce POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0091f6cf MOV dword ptr FS:[0x0],ECX */
    {   /* 0091f6d6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0091f6d7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0091f6da RET 0x10 */
}
__attribute__((noinline)) void fn_0091f6e0(X86 *RECOMP_CTX c) {
    {   /* 0091f6e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f6e2 PUSH 0x9956d8 */
        uint32_t v_ = 0x9956d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0091f6e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0091f6ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0091f6ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0091f6f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f6f6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f6f7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0091f6f8 MOV EBP,dword ptr [ESP + 0x24] */
    {   /* 0091f6fc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0091f6fd MOV ESI,dword ptr [EBP + 0xc] */
    {   /* 0091f700 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb539a4u);  /* 0091f701 MOV EDI,dword ptr [0xb539a4] */
    c->r[3] = c->r[1];  /* 0091f707 MOV EBX,ECX */
    {   /* 0091f709 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0091f70a MOV dword ptr [ESP + 0x14],EBX */
    {   /* 0091f70e CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f713u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x91f70eu; recomp_jump(c, 0x91f713u); return;
}
__attribute__((noinline)) void fn_0091f713(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x10u));  /* 0091f713 MOV EBP,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0091f716 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32(c->r[3]);  /* 0091f71a MOV EAX,dword ptr [EBX] */
    {   /* 0091f71c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f71d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f71e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091f71f MOV ECX,EBX */
    {   /* 0091f721 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x91f727u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f721u; recomp_jump(c, 0x91f727u); return;
}
__attribute__((noinline)) void fn_0091f727(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x24u));  /* 0091f727 MOV EDX,dword ptr [EDI + 0x24] */
    c->r[3] = rd32((c->r[4] + 0x30u));  /* 0091f72a MOV EBX,dword ptr [ESP + 0x30] */
    c->r[6] = rd32(c->r[2]);  /* 0091f72e MOV ESI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[3]);  /* 0091f730 MOV EAX,dword ptr [EBX] */
    {   /* 0091f732 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091f734 MOV ECX,EBX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 0091f736 MOV dword ptr [ESP + 0x30],ESI */
    {   /* 0091f73a CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x91f740u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f73au; recomp_jump(c, 0x91f740u); return;
}
__attribute__((noinline)) void fn_0091f740(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0091f740 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[5] = c->r[0];  /* 0091f743 MOV EBP,EAX */
    {   /* 0091f745 CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x91f747u; recomp_jump(c, 0x91f77cu); return; }  /* 0091f747 JE 0x91f77c */
    c->eip = 0x91f747u; recomp_jump(c, 0x91f749u); return;
}
__attribute__((noinline)) void fn_0091f749(X86 *RECOMP_CTX c) {
    {   /* 0091f749 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f74bu; recomp_jump(c, 0x91f767u); return; }  /* 0091f74b JE 0x91f767 */
    c->eip = 0x91f74bu; recomp_jump(c, 0x91f74du); return;
}
__attribute__((noinline)) void fn_0091f74d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0091f74d LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0091f750 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f751 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f757u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f751u; recomp_jump(c, 0x91f757u); return;
}
__attribute__((noinline)) void fn_0091f757(X86 *RECOMP_CTX c) {
    {   /* 0091f757 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f759u; recomp_jump(c, 0x91f767u); return; }  /* 0091f759 JNE 0x91f767 */
    c->eip = 0x91f759u; recomp_jump(c, 0x91f75bu); return;
}
__attribute__((noinline)) void fn_0091f75b(X86 *RECOMP_CTX c) {
    {   /* 0091f75b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f75du; recomp_jump(c, 0x91f767u); return; }  /* 0091f75d JE 0x91f767 */
    c->eip = 0x91f75du; recomp_jump(c, 0x91f75fu); return;
}
__attribute__((noinline)) void fn_0091f75f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0091f75f MOV EDX,dword ptr [ESI] */
    {   /* 0091f761 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f763 MOV ECX,ESI */
    {   /* 0091f765 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f767u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f765u; recomp_jump(c, 0x91f767u); return;
}
__attribute__((noinline)) void fn_0091f767(X86 *RECOMP_CTX c) {
    {   /* 0091f767 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0091f769 MOV EAX,dword ptr [ESP + 0x2c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0091f76d MOV dword ptr [EAX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x91f770u; recomp_jump(c, 0x91f77cu); return; }  /* 0091f770 JE 0x91f77c */
    c->eip = 0x91f770u; recomp_jump(c, 0x91f772u); return;
}
__attribute__((noinline)) void fn_0091f772(X86 *RECOMP_CTX c) {
    {   /* 0091f772 ADD EBP,0x4 */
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
    {   /* 0091f775 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f776 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f77cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f776u; recomp_jump(c, 0x91f77cu); return;
}
__attribute__((noinline)) void fn_0091f77c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 0091f77c MOV ECX,dword ptr [EDI + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0091f77f MOV ESI,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0091f782 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0091f786 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f788 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 0091f789 MOV dword ptr [ESP + 0x34],ESI */
    {   /* 0091f78d CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f792u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x91f78du; recomp_jump(c, 0x91f792u); return;
}
__attribute__((noinline)) void fn_0091f792(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0091f792 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[5] = c->r[0];  /* 0091f795 MOV EBP,EAX */
    {   /* 0091f797 CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x91f799u; recomp_jump(c, 0x91f7ceu); return; }  /* 0091f799 JE 0x91f7ce */
    c->eip = 0x91f799u; recomp_jump(c, 0x91f79bu); return;
}
__attribute__((noinline)) void fn_0091f79b(X86 *RECOMP_CTX c) {
    {   /* 0091f79b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f79du; recomp_jump(c, 0x91f7b9u); return; }  /* 0091f79d JE 0x91f7b9 */
    c->eip = 0x91f79du; recomp_jump(c, 0x91f79fu); return;
}
__attribute__((noinline)) void fn_0091f79f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0091f79f LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0091f7a2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f7a3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f7a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f7a3u; recomp_jump(c, 0x91f7a9u); return;
}
__attribute__((noinline)) void fn_0091f7a9(X86 *RECOMP_CTX c) {
    {   /* 0091f7a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f7abu; recomp_jump(c, 0x91f7b9u); return; }  /* 0091f7ab JNE 0x91f7b9 */
    c->eip = 0x91f7abu; recomp_jump(c, 0x91f7adu); return;
}
__attribute__((noinline)) void fn_0091f7ad(X86 *RECOMP_CTX c) {
    {   /* 0091f7ad TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f7afu; recomp_jump(c, 0x91f7b9u); return; }  /* 0091f7af JE 0x91f7b9 */
    c->eip = 0x91f7afu; recomp_jump(c, 0x91f7b1u); return;
}
__attribute__((noinline)) void fn_0091f7b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0091f7b1 MOV EAX,dword ptr [ESI] */
    {   /* 0091f7b3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f7b5 MOV ECX,ESI */
    {   /* 0091f7b7 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f7b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f7b7u; recomp_jump(c, 0x91f7b9u); return;
}
__attribute__((noinline)) void fn_0091f7b9(X86 *RECOMP_CTX c) {
    {   /* 0091f7b9 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0091f7bb MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[5]));  /* 0091f7bf MOV dword ptr [ECX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x91f7c2u; recomp_jump(c, 0x91f7ceu); return; }  /* 0091f7c2 JE 0x91f7ce */
    c->eip = 0x91f7c2u; recomp_jump(c, 0x91f7c4u); return;
}
__attribute__((noinline)) void fn_0091f7c4(X86 *RECOMP_CTX c) {
    {   /* 0091f7c4 ADD EBP,0x4 */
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
    {   /* 0091f7c7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f7c8 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f7ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f7c8u; recomp_jump(c, 0x91f7ceu); return;
}
__attribute__((noinline)) void fn_0091f7ce(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x24u));  /* 0091f7ce MOV EDX,dword ptr [EDI + 0x24] */
    c->r[0] = rd32(c->r[3]);  /* 0091f7d1 MOV EAX,dword ptr [EBX] */
    c->r[5] = rd32((c->r[2] + 0x10u));  /* 0091f7d3 MOV EBP,dword ptr [EDX + 0x10] */
    {   /* 0091f7d6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091f7d8 MOV ECX,EBX */
    {   /* 0091f7da CALL dword ptr [EAX + 0x90] */
        uint32_t t_ = rd32((c->r[0] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x91f7e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f7dau; recomp_jump(c, 0x91f7e0u); return;
}
__attribute__((noinline)) void fn_0091f7e0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x4u));  /* 0091f7e0 MOV ESI,dword ptr [EBP + 0x4] */
    c->r[3] = c->r[0];  /* 0091f7e3 MOV EBX,EAX */
    {   /* 0091f7e5 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x91f7e7u; recomp_jump(c, 0x91f818u); return; }  /* 0091f7e7 JE 0x91f818 */
    c->eip = 0x91f7e7u; recomp_jump(c, 0x91f7e9u); return;
}
__attribute__((noinline)) void fn_0091f7e9(X86 *RECOMP_CTX c) {
    {   /* 0091f7e9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f7ebu; recomp_jump(c, 0x91f807u); return; }  /* 0091f7eb JE 0x91f807 */
    c->eip = 0x91f7ebu; recomp_jump(c, 0x91f7edu); return;
}
__attribute__((noinline)) void fn_0091f7ed(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0091f7ed LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0091f7f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f7f1 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f7f7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f7f1u; recomp_jump(c, 0x91f7f7u); return;
}
__attribute__((noinline)) void fn_0091f7f7(X86 *RECOMP_CTX c) {
    {   /* 0091f7f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f7f9u; recomp_jump(c, 0x91f807u); return; }  /* 0091f7f9 JNE 0x91f807 */
    c->eip = 0x91f7f9u; recomp_jump(c, 0x91f7fbu); return;
}
__attribute__((noinline)) void fn_0091f7fb(X86 *RECOMP_CTX c) {
    {   /* 0091f7fb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f7fdu; recomp_jump(c, 0x91f807u); return; }  /* 0091f7fd JE 0x91f807 */
    c->eip = 0x91f7fdu; recomp_jump(c, 0x91f7ffu); return;
}
__attribute__((noinline)) void fn_0091f7ff(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0091f7ff MOV EDX,dword ptr [ESI] */
    {   /* 0091f801 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f803 MOV ECX,ESI */
    {   /* 0091f805 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f807u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f805u; recomp_jump(c, 0x91f807u); return;
}
__attribute__((noinline)) void fn_0091f807(X86 *RECOMP_CTX c) {
    {   /* 0091f807 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[3]));  /* 0091f809 MOV dword ptr [EBP + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x91f80cu; recomp_jump(c, 0x91f818u); return; }  /* 0091f80c JE 0x91f818 */
    c->eip = 0x91f80cu; recomp_jump(c, 0x91f80eu); return;
}
__attribute__((noinline)) void fn_0091f80e(X86 *RECOMP_CTX c) {
    {   /* 0091f80e ADD EBX,0x4 */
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
    {   /* 0091f811 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f812 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f818u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f812u; recomp_jump(c, 0x91f818u); return;
}
__attribute__((noinline)) void fn_0091f818(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 0091f818 MOV ECX,dword ptr [EDI + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 0091f81b MOV ESI,dword ptr [ECX + 0x14] */
    c->r[0] = rd32(0xb4f420u);  /* 0091f81e MOV EAX,dword ptr [0xb4f420] */
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 0091f823 MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 0091f826 ADD ESI,0x4 */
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
    {   /* 0091f829 CMP EBX,EAX */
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
    c->r[5] = c->r[0];  /* 0091f82b MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x91f82du; recomp_jump(c, 0x91f85du); return; }  /* 0091f82d JE 0x91f85d */
    c->eip = 0x91f82du; recomp_jump(c, 0x91f82fu); return;
}
__attribute__((noinline)) void fn_0091f82f(X86 *RECOMP_CTX c) {
    {   /* 0091f82f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f831u; recomp_jump(c, 0x91f84du); return; }  /* 0091f831 JE 0x91f84d */
    c->eip = 0x91f831u; recomp_jump(c, 0x91f833u); return;
}
__attribute__((noinline)) void fn_0091f833(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 0091f833 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 0091f836 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f837 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f83du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f837u; recomp_jump(c, 0x91f83du); return;
}
__attribute__((noinline)) void fn_0091f83d(X86 *RECOMP_CTX c) {
    {   /* 0091f83d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f83fu; recomp_jump(c, 0x91f84du); return; }  /* 0091f83f JNE 0x91f84d */
    c->eip = 0x91f83fu; recomp_jump(c, 0x91f841u); return;
}
__attribute__((noinline)) void fn_0091f841(X86 *RECOMP_CTX c) {
    {   /* 0091f841 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f843u; recomp_jump(c, 0x91f84du); return; }  /* 0091f843 JE 0x91f84d */
    c->eip = 0x91f843u; recomp_jump(c, 0x91f845u); return;
}
__attribute__((noinline)) void fn_0091f845(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0091f845 MOV EAX,dword ptr [EBX] */
    {   /* 0091f847 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091f849 MOV ECX,EBX */
    {   /* 0091f84b CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f84du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f84bu; recomp_jump(c, 0x91f84du); return;
}
__attribute__((noinline)) void fn_0091f84d(X86 *RECOMP_CTX c) {
    {   /* 0091f84d TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 0091f84f MOV dword ptr [ESI],EBP */
    if (c->eflags_zf) { c->eip = 0x91f851u; recomp_jump(c, 0x91f85du); return; }  /* 0091f851 JE 0x91f85d */
    c->eip = 0x91f851u; recomp_jump(c, 0x91f853u); return;
}
__attribute__((noinline)) void fn_0091f853(X86 *RECOMP_CTX c) {
    {   /* 0091f853 ADD EBP,0x4 */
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
    {   /* 0091f856 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f857 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f85du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f857u; recomp_jump(c, 0x91f85du); return;
}
__attribute__((noinline)) void fn_0091f85d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 0091f85d MOV ECX,dword ptr [EDI + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x18u));  /* 0091f860 MOV ESI,dword ptr [ECX + 0x18] */
    c->r[0] = rd32(0xb4f414u);  /* 0091f863 MOV EAX,dword ptr [0xb4f414] */
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 0091f868 MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 0091f86b ADD ESI,0x4 */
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
    {   /* 0091f86e CMP EBX,EAX */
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
    c->r[5] = c->r[0];  /* 0091f870 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x91f872u; recomp_jump(c, 0x91f8a2u); return; }  /* 0091f872 JE 0x91f8a2 */
    c->eip = 0x91f872u; recomp_jump(c, 0x91f874u); return;
}
__attribute__((noinline)) void fn_0091f874(X86 *RECOMP_CTX c) {
    {   /* 0091f874 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f876u; recomp_jump(c, 0x91f892u); return; }  /* 0091f876 JE 0x91f892 */
    c->eip = 0x91f876u; recomp_jump(c, 0x91f878u); return;
}
__attribute__((noinline)) void fn_0091f878(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 0091f878 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 0091f87b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f87c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f882u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f87cu; recomp_jump(c, 0x91f882u); return;
}
__attribute__((noinline)) void fn_0091f882(X86 *RECOMP_CTX c) {
    {   /* 0091f882 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f884u; recomp_jump(c, 0x91f892u); return; }  /* 0091f884 JNE 0x91f892 */
    c->eip = 0x91f884u; recomp_jump(c, 0x91f886u); return;
}
__attribute__((noinline)) void fn_0091f886(X86 *RECOMP_CTX c) {
    {   /* 0091f886 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f888u; recomp_jump(c, 0x91f892u); return; }  /* 0091f888 JE 0x91f892 */
    c->eip = 0x91f888u; recomp_jump(c, 0x91f88au); return;
}
__attribute__((noinline)) void fn_0091f88a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0091f88a MOV EAX,dword ptr [EBX] */
    {   /* 0091f88c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091f88e MOV ECX,EBX */
    {   /* 0091f890 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f892u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f890u; recomp_jump(c, 0x91f892u); return;
}
__attribute__((noinline)) void fn_0091f892(X86 *RECOMP_CTX c) {
    {   /* 0091f892 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 0091f894 MOV dword ptr [ESI],EBP */
    if (c->eflags_zf) { c->eip = 0x91f896u; recomp_jump(c, 0x91f8a2u); return; }  /* 0091f896 JE 0x91f8a2 */
    c->eip = 0x91f896u; recomp_jump(c, 0x91f898u); return;
}
__attribute__((noinline)) void fn_0091f898(X86 *RECOMP_CTX c) {
    {   /* 0091f898 ADD EBP,0x4 */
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
    {   /* 0091f89b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f89c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f8a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f89cu; recomp_jump(c, 0x91f8a2u); return;
}
__attribute__((noinline)) void fn_0091f8a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 0091f8a2 MOV ECX,dword ptr [EDI + 0x24] */
    c->r[3] = rd32((c->r[1] + 0x1cu));  /* 0091f8a5 MOV EBX,dword ptr [ECX + 0x1c] */
    c->r[0] = rd32(0xb4f3c8u);  /* 0091f8a8 MOV EAX,dword ptr [0xb4f3c8] */
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0091f8ad MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0091f8b0 CMP ESI,EAX */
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
    c->r[5] = c->r[0];  /* 0091f8b2 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x91f8b4u; recomp_jump(c, 0x91f8e5u); return; }  /* 0091f8b4 JE 0x91f8e5 */
    c->eip = 0x91f8b4u; recomp_jump(c, 0x91f8b6u); return;
}
__attribute__((noinline)) void fn_0091f8b6(X86 *RECOMP_CTX c) {
    {   /* 0091f8b6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f8b8u; recomp_jump(c, 0x91f8d4u); return; }  /* 0091f8b8 JE 0x91f8d4 */
    c->eip = 0x91f8b8u; recomp_jump(c, 0x91f8bau); return;
}
__attribute__((noinline)) void fn_0091f8ba(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0091f8ba LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0091f8bd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f8be CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f8c4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f8beu; recomp_jump(c, 0x91f8c4u); return;
}
__attribute__((noinline)) void fn_0091f8c4(X86 *RECOMP_CTX c) {
    {   /* 0091f8c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f8c6u; recomp_jump(c, 0x91f8d4u); return; }  /* 0091f8c6 JNE 0x91f8d4 */
    c->eip = 0x91f8c6u; recomp_jump(c, 0x91f8c8u); return;
}
__attribute__((noinline)) void fn_0091f8c8(X86 *RECOMP_CTX c) {
    {   /* 0091f8c8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f8cau; recomp_jump(c, 0x91f8d4u); return; }  /* 0091f8ca JE 0x91f8d4 */
    c->eip = 0x91f8cau; recomp_jump(c, 0x91f8ccu); return;
}
__attribute__((noinline)) void fn_0091f8cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0091f8cc MOV EAX,dword ptr [ESI] */
    {   /* 0091f8ce PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f8d0 MOV ECX,ESI */
    {   /* 0091f8d2 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f8d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f8d2u; recomp_jump(c, 0x91f8d4u); return;
}
__attribute__((noinline)) void fn_0091f8d4(X86 *RECOMP_CTX c) {
    {   /* 0091f8d4 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0091f8d6 MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x91f8d9u; recomp_jump(c, 0x91f8e5u); return; }  /* 0091f8d9 JE 0x91f8e5 */
    c->eip = 0x91f8d9u; recomp_jump(c, 0x91f8dbu); return;
}
__attribute__((noinline)) void fn_0091f8db(X86 *RECOMP_CTX c) {
    {   /* 0091f8db ADD EBP,0x4 */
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
    {   /* 0091f8de PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f8df CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f8e5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f8dfu; recomp_jump(c, 0x91f8e5u); return;
}
__attribute__((noinline)) void fn_0091f8e5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x60u));  /* 0091f8e5 MOV ESI,dword ptr [EDI + 0x60] */
    {   /* 0091f8e8 INC ESI */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0091f8e9 MOV dword ptr [ESP + 0x2c],EDI */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[6]));  /* 0091f8ed MOV dword ptr [EDI + 0x60],ESI */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0091f8f0 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 0091f8f4 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x2cu);  /* 0091f8f7 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0091f8fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f8fc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0091f8fd LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0091f900 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 0091f908 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f90du);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x91f908u; recomp_jump(c, 0x91f90du); return;
}
__attribute__((noinline)) void fn_0091f90d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x60u));  /* 0091f90d MOV EAX,dword ptr [EDI + 0x60] */
    {   /* 0091f910 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0091f911 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[0]));  /* 0091f919 MOV dword ptr [EDI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x91f91cu; recomp_jump(c, 0x91f925u); return; }  /* 0091f91c JNE 0x91f925 */
    c->eip = 0x91f91cu; recomp_jump(c, 0x91f91eu); return;
}
__attribute__((noinline)) void fn_0091f91e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0091f91e MOV ECX,EDI */
    {   /* 0091f920 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f925u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x91f920u; recomp_jump(c, 0x91f925u); return;
}
__attribute__((noinline)) void fn_0091f925(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0091f925 MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0091f928 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0091f92c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0091f92d INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0091f92e MOV dword ptr [ESI + 0x38],EAX */
    {   /* 0091f931 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0091f932 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0091f933 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0091f934 MOV dword ptr FS:[0x0],ECX */
    {   /* 0091f93b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0091f93e RET 0x10 */
}
__attribute__((noinline)) void fn_0091f950(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0091f950 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0091f956 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f958 PUSH 0x9956b8 */
        uint32_t v_ = 0x9956b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f95d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0091f95e MOV dword ptr FS:[0x0],ESP */
    {   /* 0091f965 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f966 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xb539a8u);  /* 0091f967 MOV EBP,dword ptr [0xb539a8] */
    {   /* 0091f96d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f96e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0091f96f MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 0091f973 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 0091f976 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0091f977 MOV ESI,ECX */
    {   /* 0091f979 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f97eu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x91f979u; recomp_jump(c, 0x91f97eu); return;
}
__attribute__((noinline)) void fn_0091f97e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0xcu));  /* 0091f97e MOV EBX,dword ptr [EDI + 0xc] */
    {   /* 0091f981 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f982 MOV ECX,ESI */
    {   /* 0091f984 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91f989u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x91f984u; recomp_jump(c, 0x91f989u); return;
}
__attribute__((noinline)) void fn_0091f989(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 0091f989 MOV EDI,dword ptr [EDI + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0091f98c MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0091f990 MOV EAX,dword ptr [ESI] */
    {   /* 0091f992 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f993 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f994 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f995 MOV ECX,ESI */
    {   /* 0091f997 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x91f99du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f997u; recomp_jump(c, 0x91f99du); return;
}
__attribute__((noinline)) void fn_0091f99d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 0091f99d MOV EDX,dword ptr [EBP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0091f9a0 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32(c->r[2]);  /* 0091f9a4 MOV EDI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[1]);  /* 0091f9a6 MOV EAX,dword ptr [ECX] */
    {   /* 0091f9a8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0091f9aa MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 0091f9ae CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x91f9b4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f9aeu; recomp_jump(c, 0x91f9b4u); return;
}
__attribute__((noinline)) void fn_0091f9b4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0091f9b4 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 0091f9b7 MOV EBX,EAX */
    {   /* 0091f9b9 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x91f9bbu; recomp_jump(c, 0x91f9f0u); return; }  /* 0091f9bb JE 0x91f9f0 */
    c->eip = 0x91f9bbu; recomp_jump(c, 0x91f9bdu); return;
}
__attribute__((noinline)) void fn_0091f9bd(X86 *RECOMP_CTX c) {
    {   /* 0091f9bd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f9bfu; recomp_jump(c, 0x91f9dbu); return; }  /* 0091f9bf JE 0x91f9db */
    c->eip = 0x91f9bfu; recomp_jump(c, 0x91f9c1u); return;
}
__attribute__((noinline)) void fn_0091f9c1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0091f9c1 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0091f9c4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f9c5 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91f9cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f9c5u; recomp_jump(c, 0x91f9cbu); return;
}
__attribute__((noinline)) void fn_0091f9cb(X86 *RECOMP_CTX c) {
    {   /* 0091f9cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91f9cdu; recomp_jump(c, 0x91f9dbu); return; }  /* 0091f9cd JNE 0x91f9db */
    c->eip = 0x91f9cdu; recomp_jump(c, 0x91f9cfu); return;
}
__attribute__((noinline)) void fn_0091f9cf(X86 *RECOMP_CTX c) {
    {   /* 0091f9cf TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91f9d1u; recomp_jump(c, 0x91f9dbu); return; }  /* 0091f9d1 JE 0x91f9db */
    c->eip = 0x91f9d1u; recomp_jump(c, 0x91f9d3u); return;
}
__attribute__((noinline)) void fn_0091f9d3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0091f9d3 MOV EDX,dword ptr [EDI] */
    {   /* 0091f9d5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091f9d7 MOV ECX,EDI */
    {   /* 0091f9d9 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91f9dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f9d9u; recomp_jump(c, 0x91f9dbu); return;
}
__attribute__((noinline)) void fn_0091f9db(X86 *RECOMP_CTX c) {
    {   /* 0091f9db TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0091f9dd MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0091f9e1 MOV dword ptr [EAX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x91f9e4u; recomp_jump(c, 0x91f9f0u); return; }  /* 0091f9e4 JE 0x91f9f0 */
    c->eip = 0x91f9e4u; recomp_jump(c, 0x91f9e6u); return;
}
__attribute__((noinline)) void fn_0091f9e6(X86 *RECOMP_CTX c) {
    {   /* 0091f9e6 ADD EBX,0x4 */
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
    {   /* 0091f9e9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f9ea CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91f9f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91f9eau; recomp_jump(c, 0x91f9f0u); return;
}
__attribute__((noinline)) void fn_0091f9f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091f9f0 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 0091f9f3 MOV EDI,dword ptr [ECX + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0091f9f6 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0091f9fa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091f9fc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091f9fd MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 0091f9ff MOV dword ptr [ESP + 0x30],EDI */
    {   /* 0091fa03 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x91fa08u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x91fa03u; recomp_jump(c, 0x91fa08u); return;
}
__attribute__((noinline)) void fn_0091fa08(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0091fa08 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 0091fa0b MOV EBX,EAX */
    {   /* 0091fa0d CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x91fa0fu; recomp_jump(c, 0x91fa44u); return; }  /* 0091fa0f JE 0x91fa44 */
    c->eip = 0x91fa0fu; recomp_jump(c, 0x91fa11u); return;
}
__attribute__((noinline)) void fn_0091fa11(X86 *RECOMP_CTX c) {
    {   /* 0091fa11 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fa13u; recomp_jump(c, 0x91fa2fu); return; }  /* 0091fa13 JE 0x91fa2f */
    c->eip = 0x91fa13u; recomp_jump(c, 0x91fa15u); return;
}
__attribute__((noinline)) void fn_0091fa15(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0091fa15 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0091fa18 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fa19 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91fa1fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fa19u; recomp_jump(c, 0x91fa1fu); return;
}
__attribute__((noinline)) void fn_0091fa1f(X86 *RECOMP_CTX c) {
    {   /* 0091fa1f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fa21u; recomp_jump(c, 0x91fa2fu); return; }  /* 0091fa21 JNE 0x91fa2f */
    c->eip = 0x91fa21u; recomp_jump(c, 0x91fa23u); return;
}
__attribute__((noinline)) void fn_0091fa23(X86 *RECOMP_CTX c) {
    {   /* 0091fa23 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fa25u; recomp_jump(c, 0x91fa2fu); return; }  /* 0091fa25 JE 0x91fa2f */
    c->eip = 0x91fa25u; recomp_jump(c, 0x91fa27u); return;
}
__attribute__((noinline)) void fn_0091fa27(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0091fa27 MOV EDX,dword ptr [EDI] */
    {   /* 0091fa29 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091fa2b MOV ECX,EDI */
    {   /* 0091fa2d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fa2fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fa2du; recomp_jump(c, 0x91fa2fu); return;
}
__attribute__((noinline)) void fn_0091fa2f(X86 *RECOMP_CTX c) {
    {   /* 0091fa2f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0091fa31 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0091fa35 MOV dword ptr [EAX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x91fa38u; recomp_jump(c, 0x91fa44u); return; }  /* 0091fa38 JE 0x91fa44 */
    c->eip = 0x91fa38u; recomp_jump(c, 0x91fa3au); return;
}
__attribute__((noinline)) void fn_0091fa3a(X86 *RECOMP_CTX c) {
    {   /* 0091fa3a ADD EBX,0x4 */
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
    {   /* 0091fa3d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fa3e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fa44u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fa3eu; recomp_jump(c, 0x91fa44u); return;
}
__attribute__((noinline)) void fn_0091fa44(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091fa44 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x14u));  /* 0091fa47 MOV EDI,dword ptr [ECX + 0x14] */
    c->r[0] = rd32(0xb4f420u);  /* 0091fa4a MOV EAX,dword ptr [0xb4f420] */
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 0091fa4f MOV EBX,dword ptr [EDI + 0x4] */
    {   /* 0091fa52 ADD EDI,0x4 */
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
    {   /* 0091fa55 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0091fa57 MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_zf) { c->eip = 0x91fa5bu; recomp_jump(c, 0x91fa8fu); return; }  /* 0091fa5b JE 0x91fa8f */
    c->eip = 0x91fa5bu; recomp_jump(c, 0x91fa5du); return;
}
__attribute__((noinline)) void fn_0091fa5d(X86 *RECOMP_CTX c) {
    {   /* 0091fa5d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fa5fu; recomp_jump(c, 0x91fa7fu); return; }  /* 0091fa5f JE 0x91fa7f */
    c->eip = 0x91fa5fu; recomp_jump(c, 0x91fa61u); return;
}
__attribute__((noinline)) void fn_0091fa61(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 0091fa61 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 0091fa64 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fa65 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91fa6bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fa65u; recomp_jump(c, 0x91fa6bu); return;
}
__attribute__((noinline)) void fn_0091fa6b(X86 *RECOMP_CTX c) {
    {   /* 0091fa6b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fa6du; recomp_jump(c, 0x91fa7bu); return; }  /* 0091fa6d JNE 0x91fa7b */
    c->eip = 0x91fa6du; recomp_jump(c, 0x91fa6fu); return;
}
__attribute__((noinline)) void fn_0091fa6f(X86 *RECOMP_CTX c) {
    {   /* 0091fa6f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fa71u; recomp_jump(c, 0x91fa7bu); return; }  /* 0091fa71 JE 0x91fa7b */
    c->eip = 0x91fa71u; recomp_jump(c, 0x91fa73u); return;
}
__attribute__((noinline)) void fn_0091fa73(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0091fa73 MOV EAX,dword ptr [EBX] */
    {   /* 0091fa75 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091fa77 MOV ECX,EBX */
    {   /* 0091fa79 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fa7bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fa79u; recomp_jump(c, 0x91fa7bu); return;
}
__attribute__((noinline)) void fn_0091fa7b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0091fa7b MOV EAX,dword ptr [ESP + 0x2c] */
    c->eip = 0x91fa7bu; recomp_jump(c, 0x91fa7fu); return;
}
__attribute__((noinline)) void fn_0091fa7f(X86 *RECOMP_CTX c) {
    {   /* 0091fa7f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0091fa81 MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x91fa83u; recomp_jump(c, 0x91fa8fu); return; }  /* 0091fa83 JE 0x91fa8f */
    c->eip = 0x91fa83u; recomp_jump(c, 0x91fa85u); return;
}
__attribute__((noinline)) void fn_0091fa85(X86 *RECOMP_CTX c) {
    {   /* 0091fa85 ADD EAX,0x4 */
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
    {   /* 0091fa88 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fa89 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fa8fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fa89u; recomp_jump(c, 0x91fa8fu); return;
}
__attribute__((noinline)) void fn_0091fa8f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091fa8f MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x18u));  /* 0091fa92 MOV EDI,dword ptr [ECX + 0x18] */
    c->r[0] = rd32(0xb4f414u);  /* 0091fa95 MOV EAX,dword ptr [0xb4f414] */
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 0091fa9a MOV EBX,dword ptr [EDI + 0x4] */
    {   /* 0091fa9d ADD EDI,0x4 */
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
    {   /* 0091faa0 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0091faa2 MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_zf) { c->eip = 0x91faa6u; recomp_jump(c, 0x91fadau); return; }  /* 0091faa6 JE 0x91fada */
    c->eip = 0x91faa6u; recomp_jump(c, 0x91faa8u); return;
}
__attribute__((noinline)) void fn_0091faa8(X86 *RECOMP_CTX c) {
    {   /* 0091faa8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91faaau; recomp_jump(c, 0x91facau); return; }  /* 0091faaa JE 0x91faca */
    c->eip = 0x91faaau; recomp_jump(c, 0x91faacu); return;
}
__attribute__((noinline)) void fn_0091faac(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 0091faac LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 0091faaf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fab0 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91fab6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fab0u; recomp_jump(c, 0x91fab6u); return;
}
__attribute__((noinline)) void fn_0091fab6(X86 *RECOMP_CTX c) {
    {   /* 0091fab6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fab8u; recomp_jump(c, 0x91fac6u); return; }  /* 0091fab8 JNE 0x91fac6 */
    c->eip = 0x91fab8u; recomp_jump(c, 0x91fabau); return;
}
__attribute__((noinline)) void fn_0091faba(X86 *RECOMP_CTX c) {
    {   /* 0091faba TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fabcu; recomp_jump(c, 0x91fac6u); return; }  /* 0091fabc JE 0x91fac6 */
    c->eip = 0x91fabcu; recomp_jump(c, 0x91fabeu); return;
}
__attribute__((noinline)) void fn_0091fabe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0091fabe MOV EAX,dword ptr [EBX] */
    {   /* 0091fac0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091fac2 MOV ECX,EBX */
    {   /* 0091fac4 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fac6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fac4u; recomp_jump(c, 0x91fac6u); return;
}
__attribute__((noinline)) void fn_0091fac6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0091fac6 MOV EAX,dword ptr [ESP + 0x2c] */
    c->eip = 0x91fac6u; recomp_jump(c, 0x91facau); return;
}
__attribute__((noinline)) void fn_0091faca(X86 *RECOMP_CTX c) {
    {   /* 0091faca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0091facc MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x91faceu; recomp_jump(c, 0x91fadau); return; }  /* 0091face JE 0x91fada */
    c->eip = 0x91faceu; recomp_jump(c, 0x91fad0u); return;
}
__attribute__((noinline)) void fn_0091fad0(X86 *RECOMP_CTX c) {
    {   /* 0091fad0 ADD EAX,0x4 */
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
    {   /* 0091fad3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fad4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fadau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fad4u; recomp_jump(c, 0x91fadau); return;
}
__attribute__((noinline)) void fn_0091fada(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091fada MOV ECX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32((c->r[1] + 0x1cu));  /* 0091fadd MOV EBX,dword ptr [ECX + 0x1c] */
    c->r[0] = rd32(0xb4f3c8u);  /* 0091fae0 MOV EAX,dword ptr [0xb4f3c8] */
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 0091fae5 MOV EDI,dword ptr [EBX + 0x4] */
    {   /* 0091fae8 CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 0091faea MOV ECX,EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 0091faec MOV dword ptr [ESP + 0x2c],ECX */
    if (c->eflags_zf) { c->eip = 0x91faf0u; recomp_jump(c, 0x91fb25u); return; }  /* 0091faf0 JE 0x91fb25 */
    c->eip = 0x91faf0u; recomp_jump(c, 0x91faf2u); return;
}
__attribute__((noinline)) void fn_0091faf2(X86 *RECOMP_CTX c) {
    {   /* 0091faf2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91faf4u; recomp_jump(c, 0x91fb14u); return; }  /* 0091faf4 JE 0x91fb14 */
    c->eip = 0x91faf4u; recomp_jump(c, 0x91faf6u); return;
}
__attribute__((noinline)) void fn_0091faf6(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0091faf6 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0091faf9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fafa CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91fb00u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fafau; recomp_jump(c, 0x91fb00u); return;
}
__attribute__((noinline)) void fn_0091fb00(X86 *RECOMP_CTX c) {
    {   /* 0091fb00 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fb02u; recomp_jump(c, 0x91fb10u); return; }  /* 0091fb02 JNE 0x91fb10 */
    c->eip = 0x91fb02u; recomp_jump(c, 0x91fb04u); return;
}
__attribute__((noinline)) void fn_0091fb04(X86 *RECOMP_CTX c) {
    {   /* 0091fb04 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fb06u; recomp_jump(c, 0x91fb10u); return; }  /* 0091fb06 JE 0x91fb10 */
    c->eip = 0x91fb06u; recomp_jump(c, 0x91fb08u); return;
}
__attribute__((noinline)) void fn_0091fb08(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0091fb08 MOV EAX,dword ptr [EDI] */
    {   /* 0091fb0a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091fb0c MOV ECX,EDI */
    {   /* 0091fb0e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fb10u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fb0eu; recomp_jump(c, 0x91fb10u); return;
}
__attribute__((noinline)) void fn_0091fb10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0091fb10 MOV ECX,dword ptr [ESP + 0x2c] */
    c->eip = 0x91fb10u; recomp_jump(c, 0x91fb14u); return;
}
__attribute__((noinline)) void fn_0091fb14(X86 *RECOMP_CTX c) {
    {   /* 0091fb14 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[1]));  /* 0091fb16 MOV dword ptr [EBX + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x91fb19u; recomp_jump(c, 0x91fb25u); return; }  /* 0091fb19 JE 0x91fb25 */
    c->eip = 0x91fb19u; recomp_jump(c, 0x91fb1bu); return;
}
__attribute__((noinline)) void fn_0091fb1b(X86 *RECOMP_CTX c) {
    {   /* 0091fb1b ADD ECX,0x4 */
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
    {   /* 0091fb1e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fb1f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fb25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fb1fu; recomp_jump(c, 0x91fb25u); return;
}
__attribute__((noinline)) void fn_0091fb25(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x60u));  /* 0091fb25 MOV EDI,dword ptr [EBP + 0x60] */
    {   /* 0091fb28 INC EDI */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 0091fb29 MOV dword ptr [ESP + 0x2c],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[7]));  /* 0091fb2d MOV dword ptr [EBP + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 0091fb30 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x2cu);  /* 0091fb33 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0091fb37 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fb38 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0091fb39 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0091fb3c MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 0091fb44 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x91fb49u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x91fb44u; recomp_jump(c, 0x91fb49u); return;
}
__attribute__((noinline)) void fn_0091fb49(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 0091fb49 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 0091fb4c DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0091fb4d MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 0091fb55 MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x91fb58u; recomp_jump(c, 0x91fb61u); return; }  /* 0091fb58 JNE 0x91fb61 */
    c->eip = 0x91fb58u; recomp_jump(c, 0x91fb5au); return;
}
__attribute__((noinline)) void fn_0091fb5a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0091fb5a MOV ECX,EBP */
    {   /* 0091fb5c CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x91fb61u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x91fb5cu; recomp_jump(c, 0x91fb61u); return;
}
__attribute__((noinline)) void fn_0091fb61(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0091fb61 MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0091fb64 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0091fb68 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0091fb69 INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0091fb6a MOV dword ptr [ESI + 0x38],EAX */
    {   /* 0091fb6d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0091fb6e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0091fb6f MOV dword ptr FS:[0x0],ECX */
    {   /* 0091fb76 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0091fb77 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0091fb7a RET 0x10 */
}
__attribute__((noinline)) void fn_0091fb80(X86 *RECOMP_CTX c) {
    {   /* 0091fb80 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fb82 PUSH 0x9956d8 */
        uint32_t v_ = 0x9956d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0091fb87 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0091fb8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0091fb8e MOV dword ptr FS:[0x0],ESP */
    {   /* 0091fb95 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fb96 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fb97 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0091fb98 MOV EBP,dword ptr [ESP + 0x24] */
    {   /* 0091fb9c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0091fb9d MOV ESI,dword ptr [EBP + 0xc] */
    {   /* 0091fba0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb539acu);  /* 0091fba1 MOV EDI,dword ptr [0xb539ac] */
    c->r[3] = c->r[1];  /* 0091fba7 MOV EBX,ECX */
    {   /* 0091fba9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0091fbaa MOV dword ptr [ESP + 0x14],EBX */
    {   /* 0091fbae CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91fbb3u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x91fbaeu; recomp_jump(c, 0x91fbb3u); return;
}
__attribute__((noinline)) void fn_0091fbb3(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x10u));  /* 0091fbb3 MOV EBP,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0091fbb6 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32(c->r[3]);  /* 0091fbba MOV EAX,dword ptr [EBX] */
    {   /* 0091fbbc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fbbd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fbbe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091fbbf MOV ECX,EBX */
    {   /* 0091fbc1 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x91fbc7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fbc1u; recomp_jump(c, 0x91fbc7u); return;
}
__attribute__((noinline)) void fn_0091fbc7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x24u));  /* 0091fbc7 MOV EDX,dword ptr [EDI + 0x24] */
    c->r[3] = rd32((c->r[4] + 0x30u));  /* 0091fbca MOV EBX,dword ptr [ESP + 0x30] */
    c->r[6] = rd32(c->r[2]);  /* 0091fbce MOV ESI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[3]);  /* 0091fbd0 MOV EAX,dword ptr [EBX] */
    {   /* 0091fbd2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091fbd4 MOV ECX,EBX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 0091fbd6 MOV dword ptr [ESP + 0x30],ESI */
    {   /* 0091fbda CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x91fbe0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fbdau; recomp_jump(c, 0x91fbe0u); return;
}
__attribute__((noinline)) void fn_0091fbe0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0091fbe0 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[5] = c->r[0];  /* 0091fbe3 MOV EBP,EAX */
    {   /* 0091fbe5 CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x91fbe7u; recomp_jump(c, 0x91fc1cu); return; }  /* 0091fbe7 JE 0x91fc1c */
    c->eip = 0x91fbe7u; recomp_jump(c, 0x91fbe9u); return;
}
__attribute__((noinline)) void fn_0091fbe9(X86 *RECOMP_CTX c) {
    {   /* 0091fbe9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fbebu; recomp_jump(c, 0x91fc07u); return; }  /* 0091fbeb JE 0x91fc07 */
    c->eip = 0x91fbebu; recomp_jump(c, 0x91fbedu); return;
}
__attribute__((noinline)) void fn_0091fbed(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0091fbed LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0091fbf0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fbf1 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91fbf7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fbf1u; recomp_jump(c, 0x91fbf7u); return;
}
__attribute__((noinline)) void fn_0091fbf7(X86 *RECOMP_CTX c) {
    {   /* 0091fbf7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fbf9u; recomp_jump(c, 0x91fc07u); return; }  /* 0091fbf9 JNE 0x91fc07 */
    c->eip = 0x91fbf9u; recomp_jump(c, 0x91fbfbu); return;
}
__attribute__((noinline)) void fn_0091fbfb(X86 *RECOMP_CTX c) {
    {   /* 0091fbfb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fbfdu; recomp_jump(c, 0x91fc07u); return; }  /* 0091fbfd JE 0x91fc07 */
    c->eip = 0x91fbfdu; recomp_jump(c, 0x91fbffu); return;
}
__attribute__((noinline)) void fn_0091fbff(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0091fbff MOV EDX,dword ptr [ESI] */
    {   /* 0091fc01 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091fc03 MOV ECX,ESI */
    {   /* 0091fc05 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fc07u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fc05u; recomp_jump(c, 0x91fc07u); return;
}
__attribute__((noinline)) void fn_0091fc07(X86 *RECOMP_CTX c) {
    {   /* 0091fc07 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0091fc09 MOV EAX,dword ptr [ESP + 0x2c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0091fc0d MOV dword ptr [EAX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x91fc10u; recomp_jump(c, 0x91fc1cu); return; }  /* 0091fc10 JE 0x91fc1c */
    c->eip = 0x91fc10u; recomp_jump(c, 0x91fc12u); return;
}
__attribute__((noinline)) void fn_0091fc12(X86 *RECOMP_CTX c) {
    {   /* 0091fc12 ADD EBP,0x4 */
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
    {   /* 0091fc15 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fc16 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fc1cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fc16u; recomp_jump(c, 0x91fc1cu); return;
}
__attribute__((noinline)) void fn_0091fc1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 0091fc1c MOV ECX,dword ptr [EDI + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0091fc1f MOV ESI,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0091fc22 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0091fc26 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fc28 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 0091fc29 MOV dword ptr [ESP + 0x34],ESI */
    {   /* 0091fc2d CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x91fc32u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x91fc2du; recomp_jump(c, 0x91fc32u); return;
}
__attribute__((noinline)) void fn_0091fc32(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0091fc32 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[5] = c->r[0];  /* 0091fc35 MOV EBP,EAX */
    {   /* 0091fc37 CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x91fc39u; recomp_jump(c, 0x91fc6eu); return; }  /* 0091fc39 JE 0x91fc6e */
    c->eip = 0x91fc39u; recomp_jump(c, 0x91fc3bu); return;
}
__attribute__((noinline)) void fn_0091fc3b(X86 *RECOMP_CTX c) {
    {   /* 0091fc3b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fc3du; recomp_jump(c, 0x91fc59u); return; }  /* 0091fc3d JE 0x91fc59 */
    c->eip = 0x91fc3du; recomp_jump(c, 0x91fc3fu); return;
}
__attribute__((noinline)) void fn_0091fc3f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0091fc3f LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0091fc42 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fc43 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91fc49u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fc43u; recomp_jump(c, 0x91fc49u); return;
}
__attribute__((noinline)) void fn_0091fc49(X86 *RECOMP_CTX c) {
    {   /* 0091fc49 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fc4bu; recomp_jump(c, 0x91fc59u); return; }  /* 0091fc4b JNE 0x91fc59 */
    c->eip = 0x91fc4bu; recomp_jump(c, 0x91fc4du); return;
}
__attribute__((noinline)) void fn_0091fc4d(X86 *RECOMP_CTX c) {
    {   /* 0091fc4d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fc4fu; recomp_jump(c, 0x91fc59u); return; }  /* 0091fc4f JE 0x91fc59 */
    c->eip = 0x91fc4fu; recomp_jump(c, 0x91fc51u); return;
}
__attribute__((noinline)) void fn_0091fc51(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0091fc51 MOV EAX,dword ptr [ESI] */
    {   /* 0091fc53 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091fc55 MOV ECX,ESI */
    {   /* 0091fc57 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fc59u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fc57u; recomp_jump(c, 0x91fc59u); return;
}
__attribute__((noinline)) void fn_0091fc59(X86 *RECOMP_CTX c) {
    {   /* 0091fc59 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0091fc5b MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[5]));  /* 0091fc5f MOV dword ptr [ECX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x91fc62u; recomp_jump(c, 0x91fc6eu); return; }  /* 0091fc62 JE 0x91fc6e */
    c->eip = 0x91fc62u; recomp_jump(c, 0x91fc64u); return;
}
__attribute__((noinline)) void fn_0091fc64(X86 *RECOMP_CTX c) {
    {   /* 0091fc64 ADD EBP,0x4 */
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
    {   /* 0091fc67 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fc68 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fc6eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fc68u; recomp_jump(c, 0x91fc6eu); return;
}
__attribute__((noinline)) void fn_0091fc6e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x24u));  /* 0091fc6e MOV EDX,dword ptr [EDI + 0x24] */
    c->r[0] = rd32(c->r[3]);  /* 0091fc71 MOV EAX,dword ptr [EBX] */
    c->r[5] = rd32((c->r[2] + 0x10u));  /* 0091fc73 MOV EBP,dword ptr [EDX + 0x10] */
    {   /* 0091fc76 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091fc78 MOV ECX,EBX */
    {   /* 0091fc7a CALL dword ptr [EAX + 0x90] */
        uint32_t t_ = rd32((c->r[0] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x91fc80u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fc7au; recomp_jump(c, 0x91fc80u); return;
}
__attribute__((noinline)) void fn_0091fc80(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x4u));  /* 0091fc80 MOV ESI,dword ptr [EBP + 0x4] */
    c->r[3] = c->r[0];  /* 0091fc83 MOV EBX,EAX */
    {   /* 0091fc85 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x91fc87u; recomp_jump(c, 0x91fcb8u); return; }  /* 0091fc87 JE 0x91fcb8 */
    c->eip = 0x91fc87u; recomp_jump(c, 0x91fc89u); return;
}
__attribute__((noinline)) void fn_0091fc89(X86 *RECOMP_CTX c) {
    {   /* 0091fc89 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fc8bu; recomp_jump(c, 0x91fca7u); return; }  /* 0091fc8b JE 0x91fca7 */
    c->eip = 0x91fc8bu; recomp_jump(c, 0x91fc8du); return;
}
__attribute__((noinline)) void fn_0091fc8d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0091fc8d LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0091fc90 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fc91 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91fc97u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fc91u; recomp_jump(c, 0x91fc97u); return;
}
__attribute__((noinline)) void fn_0091fc97(X86 *RECOMP_CTX c) {
    {   /* 0091fc97 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fc99u; recomp_jump(c, 0x91fca7u); return; }  /* 0091fc99 JNE 0x91fca7 */
    c->eip = 0x91fc99u; recomp_jump(c, 0x91fc9bu); return;
}
__attribute__((noinline)) void fn_0091fc9b(X86 *RECOMP_CTX c) {
    {   /* 0091fc9b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fc9du; recomp_jump(c, 0x91fca7u); return; }  /* 0091fc9d JE 0x91fca7 */
    c->eip = 0x91fc9du; recomp_jump(c, 0x91fc9fu); return;
}
__attribute__((noinline)) void fn_0091fc9f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0091fc9f MOV EDX,dword ptr [ESI] */
    {   /* 0091fca1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091fca3 MOV ECX,ESI */
    {   /* 0091fca5 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fca7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fca5u; recomp_jump(c, 0x91fca7u); return;
}
__attribute__((noinline)) void fn_0091fca7(X86 *RECOMP_CTX c) {
    {   /* 0091fca7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[3]));  /* 0091fca9 MOV dword ptr [EBP + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x91fcacu; recomp_jump(c, 0x91fcb8u); return; }  /* 0091fcac JE 0x91fcb8 */
    c->eip = 0x91fcacu; recomp_jump(c, 0x91fcaeu); return;
}
__attribute__((noinline)) void fn_0091fcae(X86 *RECOMP_CTX c) {
    {   /* 0091fcae ADD EBX,0x4 */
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
    {   /* 0091fcb1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fcb2 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fcb8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fcb2u; recomp_jump(c, 0x91fcb8u); return;
}
__attribute__((noinline)) void fn_0091fcb8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 0091fcb8 MOV ECX,dword ptr [EDI + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 0091fcbb MOV ESI,dword ptr [ECX + 0x14] */
    c->r[0] = rd32(0xb4f420u);  /* 0091fcbe MOV EAX,dword ptr [0xb4f420] */
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 0091fcc3 MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 0091fcc6 ADD ESI,0x4 */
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
    {   /* 0091fcc9 CMP EBX,EAX */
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
    c->r[5] = c->r[0];  /* 0091fccb MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x91fccdu; recomp_jump(c, 0x91fcfdu); return; }  /* 0091fccd JE 0x91fcfd */
    c->eip = 0x91fccdu; recomp_jump(c, 0x91fccfu); return;
}
__attribute__((noinline)) void fn_0091fccf(X86 *RECOMP_CTX c) {
    {   /* 0091fccf TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fcd1u; recomp_jump(c, 0x91fcedu); return; }  /* 0091fcd1 JE 0x91fced */
    c->eip = 0x91fcd1u; recomp_jump(c, 0x91fcd3u); return;
}
__attribute__((noinline)) void fn_0091fcd3(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 0091fcd3 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 0091fcd6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fcd7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91fcddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fcd7u; recomp_jump(c, 0x91fcddu); return;
}
__attribute__((noinline)) void fn_0091fcdd(X86 *RECOMP_CTX c) {
    {   /* 0091fcdd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fcdfu; recomp_jump(c, 0x91fcedu); return; }  /* 0091fcdf JNE 0x91fced */
    c->eip = 0x91fcdfu; recomp_jump(c, 0x91fce1u); return;
}
__attribute__((noinline)) void fn_0091fce1(X86 *RECOMP_CTX c) {
    {   /* 0091fce1 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fce3u; recomp_jump(c, 0x91fcedu); return; }  /* 0091fce3 JE 0x91fced */
    c->eip = 0x91fce3u; recomp_jump(c, 0x91fce5u); return;
}
__attribute__((noinline)) void fn_0091fce5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0091fce5 MOV EAX,dword ptr [EBX] */
    {   /* 0091fce7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091fce9 MOV ECX,EBX */
    {   /* 0091fceb CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fcedu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fcebu; recomp_jump(c, 0x91fcedu); return;
}
__attribute__((noinline)) void fn_0091fced(X86 *RECOMP_CTX c) {
    {   /* 0091fced TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 0091fcef MOV dword ptr [ESI],EBP */
    if (c->eflags_zf) { c->eip = 0x91fcf1u; recomp_jump(c, 0x91fcfdu); return; }  /* 0091fcf1 JE 0x91fcfd */
    c->eip = 0x91fcf1u; recomp_jump(c, 0x91fcf3u); return;
}
__attribute__((noinline)) void fn_0091fcf3(X86 *RECOMP_CTX c) {
    {   /* 0091fcf3 ADD EBP,0x4 */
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
    {   /* 0091fcf6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fcf7 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fcfdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fcf7u; recomp_jump(c, 0x91fcfdu); return;
}
__attribute__((noinline)) void fn_0091fcfd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 0091fcfd MOV ECX,dword ptr [EDI + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x18u));  /* 0091fd00 MOV ESI,dword ptr [ECX + 0x18] */
    c->r[0] = rd32(0xb4f414u);  /* 0091fd03 MOV EAX,dword ptr [0xb4f414] */
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 0091fd08 MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 0091fd0b ADD ESI,0x4 */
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
    {   /* 0091fd0e CMP EBX,EAX */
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
    c->r[5] = c->r[0];  /* 0091fd10 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x91fd12u; recomp_jump(c, 0x91fd42u); return; }  /* 0091fd12 JE 0x91fd42 */
    c->eip = 0x91fd12u; recomp_jump(c, 0x91fd14u); return;
}
__attribute__((noinline)) void fn_0091fd14(X86 *RECOMP_CTX c) {
    {   /* 0091fd14 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fd16u; recomp_jump(c, 0x91fd32u); return; }  /* 0091fd16 JE 0x91fd32 */
    c->eip = 0x91fd16u; recomp_jump(c, 0x91fd18u); return;
}
__attribute__((noinline)) void fn_0091fd18(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 0091fd18 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 0091fd1b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fd1c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91fd22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fd1cu; recomp_jump(c, 0x91fd22u); return;
}
__attribute__((noinline)) void fn_0091fd22(X86 *RECOMP_CTX c) {
    {   /* 0091fd22 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fd24u; recomp_jump(c, 0x91fd32u); return; }  /* 0091fd24 JNE 0x91fd32 */
    c->eip = 0x91fd24u; recomp_jump(c, 0x91fd26u); return;
}
__attribute__((noinline)) void fn_0091fd26(X86 *RECOMP_CTX c) {
    {   /* 0091fd26 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fd28u; recomp_jump(c, 0x91fd32u); return; }  /* 0091fd28 JE 0x91fd32 */
    c->eip = 0x91fd28u; recomp_jump(c, 0x91fd2au); return;
}
__attribute__((noinline)) void fn_0091fd2a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0091fd2a MOV EAX,dword ptr [EBX] */
    {   /* 0091fd2c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0091fd2e MOV ECX,EBX */
    {   /* 0091fd30 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fd32u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fd30u; recomp_jump(c, 0x91fd32u); return;
}
__attribute__((noinline)) void fn_0091fd32(X86 *RECOMP_CTX c) {
    {   /* 0091fd32 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 0091fd34 MOV dword ptr [ESI],EBP */
    if (c->eflags_zf) { c->eip = 0x91fd36u; recomp_jump(c, 0x91fd42u); return; }  /* 0091fd36 JE 0x91fd42 */
    c->eip = 0x91fd36u; recomp_jump(c, 0x91fd38u); return;
}
__attribute__((noinline)) void fn_0091fd38(X86 *RECOMP_CTX c) {
    {   /* 0091fd38 ADD EBP,0x4 */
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
    {   /* 0091fd3b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fd3c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fd42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fd3cu; recomp_jump(c, 0x91fd42u); return;
}
__attribute__((noinline)) void fn_0091fd42(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 0091fd42 MOV ECX,dword ptr [EDI + 0x24] */
    c->r[3] = rd32((c->r[1] + 0x1cu));  /* 0091fd45 MOV EBX,dword ptr [ECX + 0x1c] */
    c->r[0] = rd32(0xb4f3c8u);  /* 0091fd48 MOV EAX,dword ptr [0xb4f3c8] */
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0091fd4d MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0091fd50 CMP ESI,EAX */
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
    c->r[5] = c->r[0];  /* 0091fd52 MOV EBP,EAX */
    if (c->eflags_zf) { c->eip = 0x91fd54u; recomp_jump(c, 0x91fd85u); return; }  /* 0091fd54 JE 0x91fd85 */
    c->eip = 0x91fd54u; recomp_jump(c, 0x91fd56u); return;
}
__attribute__((noinline)) void fn_0091fd56(X86 *RECOMP_CTX c) {
    {   /* 0091fd56 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fd58u; recomp_jump(c, 0x91fd74u); return; }  /* 0091fd58 JE 0x91fd74 */
    c->eip = 0x91fd58u; recomp_jump(c, 0x91fd5au); return;
}
__attribute__((noinline)) void fn_0091fd5a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0091fd5a LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0091fd5d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fd5e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91fd64u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fd5eu; recomp_jump(c, 0x91fd64u); return;
}
__attribute__((noinline)) void fn_0091fd64(X86 *RECOMP_CTX c) {
    {   /* 0091fd64 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fd66u; recomp_jump(c, 0x91fd74u); return; }  /* 0091fd66 JNE 0x91fd74 */
    c->eip = 0x91fd66u; recomp_jump(c, 0x91fd68u); return;
}
__attribute__((noinline)) void fn_0091fd68(X86 *RECOMP_CTX c) {
    {   /* 0091fd68 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fd6au; recomp_jump(c, 0x91fd74u); return; }  /* 0091fd6a JE 0x91fd74 */
    c->eip = 0x91fd6au; recomp_jump(c, 0x91fd6cu); return;
}
__attribute__((noinline)) void fn_0091fd6c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0091fd6c MOV EAX,dword ptr [ESI] */
    {   /* 0091fd6e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091fd70 MOV ECX,ESI */
    {   /* 0091fd72 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fd74u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fd72u; recomp_jump(c, 0x91fd74u); return;
}
__attribute__((noinline)) void fn_0091fd74(X86 *RECOMP_CTX c) {
    {   /* 0091fd74 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0091fd76 MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x91fd79u; recomp_jump(c, 0x91fd85u); return; }  /* 0091fd79 JE 0x91fd85 */
    c->eip = 0x91fd79u; recomp_jump(c, 0x91fd7bu); return;
}
__attribute__((noinline)) void fn_0091fd7b(X86 *RECOMP_CTX c) {
    {   /* 0091fd7b ADD EBP,0x4 */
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
    {   /* 0091fd7e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fd7f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fd85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fd7fu; recomp_jump(c, 0x91fd85u); return;
}
__attribute__((noinline)) void fn_0091fd85(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x60u));  /* 0091fd85 MOV ESI,dword ptr [EDI + 0x60] */
    {   /* 0091fd88 INC ESI */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0091fd89 MOV dword ptr [ESP + 0x2c],EDI */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[6]));  /* 0091fd8d MOV dword ptr [EDI + 0x60],ESI */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0091fd90 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 0091fd94 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x2cu);  /* 0091fd97 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0091fd9b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fd9c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0091fd9d LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0091fda0 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 0091fda8 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x91fdadu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x91fda8u; recomp_jump(c, 0x91fdadu); return;
}
__attribute__((noinline)) void fn_0091fdad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x60u));  /* 0091fdad MOV EAX,dword ptr [EDI + 0x60] */
    {   /* 0091fdb0 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0091fdb1 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[0]));  /* 0091fdb9 MOV dword ptr [EDI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x91fdbcu; recomp_jump(c, 0x91fdc5u); return; }  /* 0091fdbc JNE 0x91fdc5 */
    c->eip = 0x91fdbcu; recomp_jump(c, 0x91fdbeu); return;
}
__attribute__((noinline)) void fn_0091fdbe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0091fdbe MOV ECX,EDI */
    {   /* 0091fdc0 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x91fdc5u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x91fdc0u; recomp_jump(c, 0x91fdc5u); return;
}
__attribute__((noinline)) void fn_0091fdc5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0091fdc5 MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0091fdc8 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0091fdcc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0091fdcd INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0091fdce MOV dword ptr [ESI + 0x38],EAX */
    {   /* 0091fdd1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0091fdd2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0091fdd3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0091fdd4 MOV dword ptr FS:[0x0],ECX */
    {   /* 0091fddb ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0091fdde RET 0x10 */
}
__attribute__((noinline)) void fn_0091fdf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0091fdf0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0091fdf6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fdf8 PUSH 0x9956b8 */
        uint32_t v_ = 0x9956b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fdfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0091fdfe MOV dword ptr FS:[0x0],ESP */
    {   /* 0091fe05 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fe06 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xb539b0u);  /* 0091fe07 MOV EBP,dword ptr [0xb539b0] */
    {   /* 0091fe0d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fe0e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0091fe0f MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 0091fe13 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 0091fe16 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0091fe17 MOV ESI,ECX */
    {   /* 0091fe19 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91fe1eu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x91fe19u; recomp_jump(c, 0x91fe1eu); return;
}
__attribute__((noinline)) void fn_0091fe1e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0xcu));  /* 0091fe1e MOV EBX,dword ptr [EDI + 0xc] */
    {   /* 0091fe21 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091fe22 MOV ECX,ESI */
    {   /* 0091fe24 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91fe29u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x91fe24u; recomp_jump(c, 0x91fe29u); return;
}
__attribute__((noinline)) void fn_0091fe29(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 0091fe29 MOV EDI,dword ptr [EDI + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0091fe2c MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0091fe30 MOV EAX,dword ptr [ESI] */
    {   /* 0091fe32 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fe33 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fe34 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091fe35 MOV ECX,ESI */
    {   /* 0091fe37 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x91fe3du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fe37u; recomp_jump(c, 0x91fe3du); return;
}
__attribute__((noinline)) void fn_0091fe3d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 0091fe3d MOV EDX,dword ptr [EBP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0091fe40 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32(c->r[2]);  /* 0091fe44 MOV EDI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[1]);  /* 0091fe46 MOV EAX,dword ptr [ECX] */
    {   /* 0091fe48 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0091fe4a MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 0091fe4e CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x91fe54u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fe4eu; recomp_jump(c, 0x91fe54u); return;
}
__attribute__((noinline)) void fn_0091fe54(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0091fe54 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 0091fe57 MOV EBX,EAX */
    {   /* 0091fe59 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x91fe5bu; recomp_jump(c, 0x91fe90u); return; }  /* 0091fe5b JE 0x91fe90 */
    c->eip = 0x91fe5bu; recomp_jump(c, 0x91fe5du); return;
}
__attribute__((noinline)) void fn_0091fe5d(X86 *RECOMP_CTX c) {
    {   /* 0091fe5d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fe5fu; recomp_jump(c, 0x91fe7bu); return; }  /* 0091fe5f JE 0x91fe7b */
    c->eip = 0x91fe5fu; recomp_jump(c, 0x91fe61u); return;
}
__attribute__((noinline)) void fn_0091fe61(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0091fe61 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0091fe64 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fe65 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91fe6bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fe65u; recomp_jump(c, 0x91fe6bu); return;
}
__attribute__((noinline)) void fn_0091fe6b(X86 *RECOMP_CTX c) {
    {   /* 0091fe6b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fe6du; recomp_jump(c, 0x91fe7bu); return; }  /* 0091fe6d JNE 0x91fe7b */
    c->eip = 0x91fe6du; recomp_jump(c, 0x91fe6fu); return;
}
__attribute__((noinline)) void fn_0091fe6f(X86 *RECOMP_CTX c) {
    {   /* 0091fe6f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fe71u; recomp_jump(c, 0x91fe7bu); return; }  /* 0091fe71 JE 0x91fe7b */
    c->eip = 0x91fe71u; recomp_jump(c, 0x91fe73u); return;
}
__attribute__((noinline)) void fn_0091fe73(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0091fe73 MOV EDX,dword ptr [EDI] */
    {   /* 0091fe75 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091fe77 MOV ECX,EDI */
    {   /* 0091fe79 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fe7bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fe79u; recomp_jump(c, 0x91fe7bu); return;
}
__attribute__((noinline)) void fn_0091fe7b(X86 *RECOMP_CTX c) {
    {   /* 0091fe7b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0091fe7d MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0091fe81 MOV dword ptr [EAX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x91fe84u; recomp_jump(c, 0x91fe90u); return; }  /* 0091fe84 JE 0x91fe90 */
    c->eip = 0x91fe84u; recomp_jump(c, 0x91fe86u); return;
}
__attribute__((noinline)) void fn_0091fe86(X86 *RECOMP_CTX c) {
    {   /* 0091fe86 ADD EBX,0x4 */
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
    {   /* 0091fe89 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fe8a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fe90u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fe8au; recomp_jump(c, 0x91fe90u); return;
}
__attribute__((noinline)) void fn_0091fe90(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091fe90 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 0091fe93 MOV EDI,dword ptr [ECX + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0091fe96 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0091fe9a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fe9c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091fe9d MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 0091fe9f MOV dword ptr [ESP + 0x30],EDI */
    {   /* 0091fea3 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x91fea8u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x91fea3u; recomp_jump(c, 0x91fea8u); return;
}
__attribute__((noinline)) void fn_0091fea8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0091fea8 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 0091feab MOV EBX,EAX */
    {   /* 0091fead CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x91feafu; recomp_jump(c, 0x91fee4u); return; }  /* 0091feaf JE 0x91fee4 */
    c->eip = 0x91feafu; recomp_jump(c, 0x91feb1u); return;
}
__attribute__((noinline)) void fn_0091feb1(X86 *RECOMP_CTX c) {
    {   /* 0091feb1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91feb3u; recomp_jump(c, 0x91fecfu); return; }  /* 0091feb3 JE 0x91fecf */
    c->eip = 0x91feb3u; recomp_jump(c, 0x91feb5u); return;
}
__attribute__((noinline)) void fn_0091feb5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0091feb5 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0091feb8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091feb9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91febfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91feb9u; recomp_jump(c, 0x91febfu); return;
}
__attribute__((noinline)) void fn_0091febf(X86 *RECOMP_CTX c) {
    {   /* 0091febf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91fec1u; recomp_jump(c, 0x91fecfu); return; }  /* 0091fec1 JNE 0x91fecf */
    c->eip = 0x91fec1u; recomp_jump(c, 0x91fec3u); return;
}
__attribute__((noinline)) void fn_0091fec3(X86 *RECOMP_CTX c) {
    {   /* 0091fec3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fec5u; recomp_jump(c, 0x91fecfu); return; }  /* 0091fec5 JE 0x91fecf */
    c->eip = 0x91fec5u; recomp_jump(c, 0x91fec7u); return;
}
__attribute__((noinline)) void fn_0091fec7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0091fec7 MOV EDX,dword ptr [EDI] */
    {   /* 0091fec9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091fecb MOV ECX,EDI */
    {   /* 0091fecd CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x91fecfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fecdu; recomp_jump(c, 0x91fecfu); return;
}
__attribute__((noinline)) void fn_0091fecf(X86 *RECOMP_CTX c) {
    {   /* 0091fecf TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0091fed1 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0091fed5 MOV dword ptr [EAX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x91fed8u; recomp_jump(c, 0x91fee4u); return; }  /* 0091fed8 JE 0x91fee4 */
    c->eip = 0x91fed8u; recomp_jump(c, 0x91fedau); return;
}
__attribute__((noinline)) void fn_0091feda(X86 *RECOMP_CTX c) {
    {   /* 0091feda ADD EBX,0x4 */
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
    {   /* 0091fedd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091fede CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91fee4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91fedeu; recomp_jump(c, 0x91fee4u); return;
}
__attribute__((noinline)) void fn_0091fee4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0091fee4 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32((c->r[1] + 0x14u));  /* 0091fee7 MOV EBX,dword ptr [ECX + 0x14] */
    c->r[0] = rd32(0xb4f420u);  /* 0091feea MOV EAX,dword ptr [0xb4f420] */
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 0091feef MOV EDI,dword ptr [EBX + 0x4] */
    {   /* 0091fef2 CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 0091fef4 MOV ECX,EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 0091fef6 MOV dword ptr [ESP + 0x2c],ECX */
    if (c->eflags_zf) { c->eip = 0x91fefau; recomp_jump(c, 0x91ff2fu); return; }  /* 0091fefa JE 0x91ff2f */
    c->eip = 0x91fefau; recomp_jump(c, 0x91fefcu); return;
}
__attribute__((noinline)) void fn_0091fefc(X86 *RECOMP_CTX c) {
    {   /* 0091fefc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fefeu; recomp_jump(c, 0x91ff1eu); return; }  /* 0091fefe JE 0x91ff1e */
    c->eip = 0x91fefeu; recomp_jump(c, 0x91ff00u); return;
}
__attribute__((noinline)) void fn_0091ff00(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0091ff00 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0091ff03 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091ff04 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x91ff0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91ff04u; recomp_jump(c, 0x91ff0au); return;
}
__attribute__((noinline)) void fn_0091ff0a(X86 *RECOMP_CTX c) {
    {   /* 0091ff0a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x91ff0cu; recomp_jump(c, 0x91ff1au); return; }  /* 0091ff0c JNE 0x91ff1a */
    c->eip = 0x91ff0cu; recomp_jump(c, 0x91ff0eu); return;
}
__attribute__((noinline)) void fn_0091ff0e(X86 *RECOMP_CTX c) {
    {   /* 0091ff0e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91ff10u; recomp_jump(c, 0x91ff1au); return; }  /* 0091ff10 JE 0x91ff1a */
    c->eip = 0x91ff10u; recomp_jump(c, 0x91ff12u); return;
}
__attribute__((noinline)) void fn_0091ff12(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0091ff12 MOV EAX,dword ptr [EDI] */
    {   /* 0091ff14 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0091ff16 MOV ECX,EDI */
    {   /* 0091ff18 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x91ff1au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91ff18u; recomp_jump(c, 0x91ff1au); return;
}
__attribute__((noinline)) void fn_0091ff1a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0091ff1a MOV ECX,dword ptr [ESP + 0x2c] */
    c->eip = 0x91ff1au; recomp_jump(c, 0x91ff1eu); return;
}
__attribute__((noinline)) void fn_0091ff1e(X86 *RECOMP_CTX c) {
    {   /* 0091ff1e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[1]));  /* 0091ff20 MOV dword ptr [EBX + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x91ff23u; recomp_jump(c, 0x91ff2fu); return; }  /* 0091ff23 JE 0x91ff2f */
    c->eip = 0x91ff23u; recomp_jump(c, 0x91ff25u); return;
}
__attribute__((noinline)) void fn_0091ff25(X86 *RECOMP_CTX c) {
    {   /* 0091ff25 ADD ECX,0x4 */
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
    {   /* 0091ff28 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091ff29 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x91ff2fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91ff29u; recomp_jump(c, 0x91ff2fu); return;
}
__attribute__((noinline)) void fn_0091ff2f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x60u));  /* 0091ff2f MOV EDI,dword ptr [EBP + 0x60] */
    {   /* 0091ff32 INC EDI */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 0091ff33 MOV dword ptr [ESP + 0x2c],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[7]));  /* 0091ff37 MOV dword ptr [EBP + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 0091ff3a MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x2cu);  /* 0091ff3d LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0091ff41 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091ff42 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0091ff43 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0091ff46 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 0091ff4e CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x91ff53u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x91ff4eu; recomp_jump(c, 0x91ff53u); return;
}
__attribute__((noinline)) void fn_0091ff53(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 0091ff53 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 0091ff56 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0091ff57 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 0091ff5f MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x91ff62u; recomp_jump(c, 0x91ff6bu); return; }  /* 0091ff62 JNE 0x91ff6b */
    c->eip = 0x91ff62u; recomp_jump(c, 0x91ff64u); return;
}
__attribute__((noinline)) void fn_0091ff64(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0091ff64 MOV ECX,EBP */
    {   /* 0091ff66 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x91ff6bu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x91ff66u; recomp_jump(c, 0x91ff6bu); return;
}
__attribute__((noinline)) void fn_0091ff6b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0091ff6b MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0091ff6e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0091ff72 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0091ff73 INC EAX */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0091ff74 MOV dword ptr [ESI + 0x38],EAX */
    {   /* 0091ff77 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0091ff78 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0091ff79 MOV dword ptr FS:[0x0],ECX */
    {   /* 0091ff80 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0091ff81 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0091ff84 RET 0x10 */
}
__attribute__((noinline)) void fn_0091ff90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0091ff90 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0091ff96 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091ff98 PUSH 0x9956d8 */
        uint32_t v_ = 0x9956d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091ff9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0091ff9e MOV dword ptr FS:[0x0],ESP */
    {   /* 0091ffa5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb539b4u);  /* 0091ffa6 MOV EBX,dword ptr [0xb539b4] */
    {   /* 0091ffac PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 0091ffad MOV EBP,dword ptr [ESP + 0x20] */
    {   /* 0091ffb1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091ffb2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 0091ffb3 MOV EDI,dword ptr [EBP + 0xc] */
    {   /* 0091ffb6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0091ffb7 MOV ESI,ECX */
    {   /* 0091ffb9 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x91ffbeu);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x91ffb9u; recomp_jump(c, 0x91ffbeu); return;
}
__attribute__((noinline)) void fn_0091ffbe(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x10u));  /* 0091ffbe MOV EBP,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0091ffc1 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0091ffc5 MOV EAX,dword ptr [ESI] */
    {   /* 0091ffc7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091ffc8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091ffc9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0091ffca MOV ECX,ESI */
    {   /* 0091ffcc CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x91ffd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91ffccu; recomp_jump(c, 0x91ffd2u); return;
}
__attribute__((noinline)) void fn_0091ffd2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 0091ffd2 MOV EDX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 0091ffd5 MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32(c->r[2]);  /* 0091ffd9 MOV EDI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[5]);  /* 0091ffdb MOV EAX,dword ptr [EBP] */
    {   /* 0091ffde PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0091ffe0 MOV ECX,EBP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0091ffe2 MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 0091ffe6 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x91ffecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91ffe6u; recomp_jump(c, 0x91ffecu); return;
}
__attribute__((noinline)) void fn_0091ffec(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0091ffec MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0091ffef CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0091fff1 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x91fff5u; recomp_jump(c, 0x92002eu); return; }  /* 0091fff5 JE 0x92002e */
    c->eip = 0x91fff5u; recomp_jump(c, 0x91fff7u); return;
}
__attribute__((noinline)) void fn_0091fff7(X86 *RECOMP_CTX c) {
    {   /* 0091fff7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x91fff9u; recomp_jump(c, 0x920019u); return; }  /* 0091fff9 JE 0x920019 */
    c->eip = 0x91fff9u; recomp_jump(c, 0x91fffbu); return;
}
__attribute__((noinline)) void fn_0091fffb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0091fffb LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0091fffe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0091ffff CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x920005u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x91ffffu; recomp_jump(c, 0x920005u); return;
}
bool unit_0091f0aa(X86* c, uint32_t va) {
    switch (va) {
    case 0x91f0aa: fn_0091f0aa(c); return true;
    case 0x91f0b2: fn_0091f0b2(c); return true;
    case 0x91f0b6: fn_0091f0b6(c); return true;
    case 0x91f0bd: fn_0091f0bd(c); return true;
    case 0x91f0c7: fn_0091f0c7(c); return true;
    case 0x91f0eb: fn_0091f0eb(c); return true;
    case 0x91f0fc: fn_0091f0fc(c); return true;
    case 0x91f103: fn_0091f103(c); return true;
    case 0x91f120: fn_0091f120(c); return true;
    case 0x91f14e: fn_0091f14e(c); return true;
    case 0x91f159: fn_0091f159(c); return true;
    case 0x91f16d: fn_0091f16d(c); return true;
    case 0x91f184: fn_0091f184(c); return true;
    case 0x91f18d: fn_0091f18d(c); return true;
    case 0x91f191: fn_0091f191(c); return true;
    case 0x91f19b: fn_0091f19b(c); return true;
    case 0x91f19f: fn_0091f19f(c); return true;
    case 0x91f1a3: fn_0091f1a3(c); return true;
    case 0x91f1ab: fn_0091f1ab(c); return true;
    case 0x91f1b6: fn_0091f1b6(c); return true;
    case 0x91f1c0: fn_0091f1c0(c); return true;
    case 0x91f1d8: fn_0091f1d8(c); return true;
    case 0x91f1e1: fn_0091f1e1(c); return true;
    case 0x91f1e5: fn_0091f1e5(c); return true;
    case 0x91f1ef: fn_0091f1ef(c); return true;
    case 0x91f1f3: fn_0091f1f3(c); return true;
    case 0x91f1f7: fn_0091f1f7(c); return true;
    case 0x91f1ff: fn_0091f1ff(c); return true;
    case 0x91f20a: fn_0091f20a(c); return true;
    case 0x91f214: fn_0091f214(c); return true;
    case 0x91f22c: fn_0091f22c(c); return true;
    case 0x91f230: fn_0091f230(c); return true;
    case 0x91f23a: fn_0091f23a(c); return true;
    case 0x91f23e: fn_0091f23e(c); return true;
    case 0x91f242: fn_0091f242(c); return true;
    case 0x91f24a: fn_0091f24a(c); return true;
    case 0x91f24e: fn_0091f24e(c); return true;
    case 0x91f255: fn_0091f255(c); return true;
    case 0x91f25f: fn_0091f25f(c); return true;
    case 0x91f283: fn_0091f283(c); return true;
    case 0x91f294: fn_0091f294(c); return true;
    case 0x91f29b: fn_0091f29b(c); return true;
    case 0x91f2c0: fn_0091f2c0(c); return true;
    case 0x91f2ee: fn_0091f2ee(c); return true;
    case 0x91f302: fn_0091f302(c); return true;
    case 0x91f31c: fn_0091f31c(c); return true;
    case 0x91f327: fn_0091f327(c); return true;
    case 0x91f32b: fn_0091f32b(c); return true;
    case 0x91f335: fn_0091f335(c); return true;
    case 0x91f339: fn_0091f339(c); return true;
    case 0x91f33d: fn_0091f33d(c); return true;
    case 0x91f345: fn_0091f345(c); return true;
    case 0x91f349: fn_0091f349(c); return true;
    case 0x91f354: fn_0091f354(c); return true;
    case 0x91f35e: fn_0091f35e(c); return true;
    case 0x91f372: fn_0091f372(c); return true;
    case 0x91f37d: fn_0091f37d(c); return true;
    case 0x91f381: fn_0091f381(c); return true;
    case 0x91f38b: fn_0091f38b(c); return true;
    case 0x91f38f: fn_0091f38f(c); return true;
    case 0x91f393: fn_0091f393(c); return true;
    case 0x91f39b: fn_0091f39b(c); return true;
    case 0x91f39f: fn_0091f39f(c); return true;
    case 0x91f3aa: fn_0091f3aa(c); return true;
    case 0x91f3b4: fn_0091f3b4(c); return true;
    case 0x91f3cb: fn_0091f3cb(c); return true;
    case 0x91f3d8: fn_0091f3d8(c); return true;
    case 0x91f3dc: fn_0091f3dc(c); return true;
    case 0x91f3e6: fn_0091f3e6(c); return true;
    case 0x91f3ea: fn_0091f3ea(c); return true;
    case 0x91f3ee: fn_0091f3ee(c); return true;
    case 0x91f3f7: fn_0091f3f7(c); return true;
    case 0x91f402: fn_0091f402(c); return true;
    case 0x91f40c: fn_0091f40c(c); return true;
    case 0x91f424: fn_0091f424(c); return true;
    case 0x91f428: fn_0091f428(c); return true;
    case 0x91f432: fn_0091f432(c); return true;
    case 0x91f436: fn_0091f436(c); return true;
    case 0x91f43a: fn_0091f43a(c); return true;
    case 0x91f442: fn_0091f442(c); return true;
    case 0x91f446: fn_0091f446(c); return true;
    case 0x91f44d: fn_0091f44d(c); return true;
    case 0x91f457: fn_0091f457(c); return true;
    case 0x91f47b: fn_0091f47b(c); return true;
    case 0x91f48c: fn_0091f48c(c); return true;
    case 0x91f493: fn_0091f493(c); return true;
    case 0x91f4b0: fn_0091f4b0(c); return true;
    case 0x91f4de: fn_0091f4de(c); return true;
    case 0x91f4e9: fn_0091f4e9(c); return true;
    case 0x91f4fd: fn_0091f4fd(c); return true;
    case 0x91f514: fn_0091f514(c); return true;
    case 0x91f51d: fn_0091f51d(c); return true;
    case 0x91f521: fn_0091f521(c); return true;
    case 0x91f52b: fn_0091f52b(c); return true;
    case 0x91f52f: fn_0091f52f(c); return true;
    case 0x91f533: fn_0091f533(c); return true;
    case 0x91f53b: fn_0091f53b(c); return true;
    case 0x91f546: fn_0091f546(c); return true;
    case 0x91f550: fn_0091f550(c); return true;
    case 0x91f568: fn_0091f568(c); return true;
    case 0x91f571: fn_0091f571(c); return true;
    case 0x91f575: fn_0091f575(c); return true;
    case 0x91f57f: fn_0091f57f(c); return true;
    case 0x91f583: fn_0091f583(c); return true;
    case 0x91f587: fn_0091f587(c); return true;
    case 0x91f58f: fn_0091f58f(c); return true;
    case 0x91f59a: fn_0091f59a(c); return true;
    case 0x91f5a4: fn_0091f5a4(c); return true;
    case 0x91f5bd: fn_0091f5bd(c); return true;
    case 0x91f5c1: fn_0091f5c1(c); return true;
    case 0x91f5cb: fn_0091f5cb(c); return true;
    case 0x91f5cf: fn_0091f5cf(c); return true;
    case 0x91f5d3: fn_0091f5d3(c); return true;
    case 0x91f5db: fn_0091f5db(c); return true;
    case 0x91f5df: fn_0091f5df(c); return true;
    case 0x91f5e5: fn_0091f5e5(c); return true;
    case 0x91f5ef: fn_0091f5ef(c); return true;
    case 0x91f608: fn_0091f608(c); return true;
    case 0x91f60c: fn_0091f60c(c); return true;
    case 0x91f616: fn_0091f616(c); return true;
    case 0x91f61a: fn_0091f61a(c); return true;
    case 0x91f61e: fn_0091f61e(c); return true;
    case 0x91f626: fn_0091f626(c); return true;
    case 0x91f62a: fn_0091f62a(c); return true;
    case 0x91f630: fn_0091f630(c); return true;
    case 0x91f63a: fn_0091f63a(c); return true;
    case 0x91f652: fn_0091f652(c); return true;
    case 0x91f656: fn_0091f656(c); return true;
    case 0x91f660: fn_0091f660(c); return true;
    case 0x91f664: fn_0091f664(c); return true;
    case 0x91f668: fn_0091f668(c); return true;
    case 0x91f670: fn_0091f670(c); return true;
    case 0x91f674: fn_0091f674(c); return true;
    case 0x91f67b: fn_0091f67b(c); return true;
    case 0x91f685: fn_0091f685(c); return true;
    case 0x91f6a9: fn_0091f6a9(c); return true;
    case 0x91f6ba: fn_0091f6ba(c); return true;
    case 0x91f6c1: fn_0091f6c1(c); return true;
    case 0x91f6e0: fn_0091f6e0(c); return true;
    case 0x91f713: fn_0091f713(c); return true;
    case 0x91f727: fn_0091f727(c); return true;
    case 0x91f740: fn_0091f740(c); return true;
    case 0x91f749: fn_0091f749(c); return true;
    case 0x91f74d: fn_0091f74d(c); return true;
    case 0x91f757: fn_0091f757(c); return true;
    case 0x91f75b: fn_0091f75b(c); return true;
    case 0x91f75f: fn_0091f75f(c); return true;
    case 0x91f767: fn_0091f767(c); return true;
    case 0x91f772: fn_0091f772(c); return true;
    case 0x91f77c: fn_0091f77c(c); return true;
    case 0x91f792: fn_0091f792(c); return true;
    case 0x91f79b: fn_0091f79b(c); return true;
    case 0x91f79f: fn_0091f79f(c); return true;
    case 0x91f7a9: fn_0091f7a9(c); return true;
    case 0x91f7ad: fn_0091f7ad(c); return true;
    case 0x91f7b1: fn_0091f7b1(c); return true;
    case 0x91f7b9: fn_0091f7b9(c); return true;
    case 0x91f7c4: fn_0091f7c4(c); return true;
    case 0x91f7ce: fn_0091f7ce(c); return true;
    case 0x91f7e0: fn_0091f7e0(c); return true;
    case 0x91f7e9: fn_0091f7e9(c); return true;
    case 0x91f7ed: fn_0091f7ed(c); return true;
    case 0x91f7f7: fn_0091f7f7(c); return true;
    case 0x91f7fb: fn_0091f7fb(c); return true;
    case 0x91f7ff: fn_0091f7ff(c); return true;
    case 0x91f807: fn_0091f807(c); return true;
    case 0x91f80e: fn_0091f80e(c); return true;
    case 0x91f818: fn_0091f818(c); return true;
    case 0x91f82f: fn_0091f82f(c); return true;
    case 0x91f833: fn_0091f833(c); return true;
    case 0x91f83d: fn_0091f83d(c); return true;
    case 0x91f841: fn_0091f841(c); return true;
    case 0x91f845: fn_0091f845(c); return true;
    case 0x91f84d: fn_0091f84d(c); return true;
    case 0x91f853: fn_0091f853(c); return true;
    case 0x91f85d: fn_0091f85d(c); return true;
    case 0x91f874: fn_0091f874(c); return true;
    case 0x91f878: fn_0091f878(c); return true;
    case 0x91f882: fn_0091f882(c); return true;
    case 0x91f886: fn_0091f886(c); return true;
    case 0x91f88a: fn_0091f88a(c); return true;
    case 0x91f892: fn_0091f892(c); return true;
    case 0x91f898: fn_0091f898(c); return true;
    case 0x91f8a2: fn_0091f8a2(c); return true;
    case 0x91f8b6: fn_0091f8b6(c); return true;
    case 0x91f8ba: fn_0091f8ba(c); return true;
    case 0x91f8c4: fn_0091f8c4(c); return true;
    case 0x91f8c8: fn_0091f8c8(c); return true;
    case 0x91f8cc: fn_0091f8cc(c); return true;
    case 0x91f8d4: fn_0091f8d4(c); return true;
    case 0x91f8db: fn_0091f8db(c); return true;
    case 0x91f8e5: fn_0091f8e5(c); return true;
    case 0x91f90d: fn_0091f90d(c); return true;
    case 0x91f91e: fn_0091f91e(c); return true;
    case 0x91f925: fn_0091f925(c); return true;
    case 0x91f950: fn_0091f950(c); return true;
    case 0x91f97e: fn_0091f97e(c); return true;
    case 0x91f989: fn_0091f989(c); return true;
    case 0x91f99d: fn_0091f99d(c); return true;
    case 0x91f9b4: fn_0091f9b4(c); return true;
    case 0x91f9bd: fn_0091f9bd(c); return true;
    case 0x91f9c1: fn_0091f9c1(c); return true;
    case 0x91f9cb: fn_0091f9cb(c); return true;
    case 0x91f9cf: fn_0091f9cf(c); return true;
    case 0x91f9d3: fn_0091f9d3(c); return true;
    case 0x91f9db: fn_0091f9db(c); return true;
    case 0x91f9e6: fn_0091f9e6(c); return true;
    case 0x91f9f0: fn_0091f9f0(c); return true;
    case 0x91fa08: fn_0091fa08(c); return true;
    case 0x91fa11: fn_0091fa11(c); return true;
    case 0x91fa15: fn_0091fa15(c); return true;
    case 0x91fa1f: fn_0091fa1f(c); return true;
    case 0x91fa23: fn_0091fa23(c); return true;
    case 0x91fa27: fn_0091fa27(c); return true;
    case 0x91fa2f: fn_0091fa2f(c); return true;
    case 0x91fa3a: fn_0091fa3a(c); return true;
    case 0x91fa44: fn_0091fa44(c); return true;
    case 0x91fa5d: fn_0091fa5d(c); return true;
    case 0x91fa61: fn_0091fa61(c); return true;
    case 0x91fa6b: fn_0091fa6b(c); return true;
    case 0x91fa6f: fn_0091fa6f(c); return true;
    case 0x91fa73: fn_0091fa73(c); return true;
    case 0x91fa7b: fn_0091fa7b(c); return true;
    case 0x91fa7f: fn_0091fa7f(c); return true;
    case 0x91fa85: fn_0091fa85(c); return true;
    case 0x91fa8f: fn_0091fa8f(c); return true;
    case 0x91faa8: fn_0091faa8(c); return true;
    case 0x91faac: fn_0091faac(c); return true;
    case 0x91fab6: fn_0091fab6(c); return true;
    case 0x91faba: fn_0091faba(c); return true;
    case 0x91fabe: fn_0091fabe(c); return true;
    case 0x91fac6: fn_0091fac6(c); return true;
    case 0x91faca: fn_0091faca(c); return true;
    case 0x91fad0: fn_0091fad0(c); return true;
    case 0x91fada: fn_0091fada(c); return true;
    case 0x91faf2: fn_0091faf2(c); return true;
    case 0x91faf6: fn_0091faf6(c); return true;
    case 0x91fb00: fn_0091fb00(c); return true;
    case 0x91fb04: fn_0091fb04(c); return true;
    case 0x91fb08: fn_0091fb08(c); return true;
    case 0x91fb10: fn_0091fb10(c); return true;
    case 0x91fb14: fn_0091fb14(c); return true;
    case 0x91fb1b: fn_0091fb1b(c); return true;
    case 0x91fb25: fn_0091fb25(c); return true;
    case 0x91fb49: fn_0091fb49(c); return true;
    case 0x91fb5a: fn_0091fb5a(c); return true;
    case 0x91fb61: fn_0091fb61(c); return true;
    case 0x91fb80: fn_0091fb80(c); return true;
    case 0x91fbb3: fn_0091fbb3(c); return true;
    case 0x91fbc7: fn_0091fbc7(c); return true;
    case 0x91fbe0: fn_0091fbe0(c); return true;
    case 0x91fbe9: fn_0091fbe9(c); return true;
    case 0x91fbed: fn_0091fbed(c); return true;
    case 0x91fbf7: fn_0091fbf7(c); return true;
    case 0x91fbfb: fn_0091fbfb(c); return true;
    case 0x91fbff: fn_0091fbff(c); return true;
    case 0x91fc07: fn_0091fc07(c); return true;
    case 0x91fc12: fn_0091fc12(c); return true;
    case 0x91fc1c: fn_0091fc1c(c); return true;
    case 0x91fc32: fn_0091fc32(c); return true;
    case 0x91fc3b: fn_0091fc3b(c); return true;
    case 0x91fc3f: fn_0091fc3f(c); return true;
    case 0x91fc49: fn_0091fc49(c); return true;
    case 0x91fc4d: fn_0091fc4d(c); return true;
    case 0x91fc51: fn_0091fc51(c); return true;
    case 0x91fc59: fn_0091fc59(c); return true;
    case 0x91fc64: fn_0091fc64(c); return true;
    case 0x91fc6e: fn_0091fc6e(c); return true;
    case 0x91fc80: fn_0091fc80(c); return true;
    case 0x91fc89: fn_0091fc89(c); return true;
    case 0x91fc8d: fn_0091fc8d(c); return true;
    case 0x91fc97: fn_0091fc97(c); return true;
    case 0x91fc9b: fn_0091fc9b(c); return true;
    case 0x91fc9f: fn_0091fc9f(c); return true;
    case 0x91fca7: fn_0091fca7(c); return true;
    case 0x91fcae: fn_0091fcae(c); return true;
    case 0x91fcb8: fn_0091fcb8(c); return true;
    case 0x91fccf: fn_0091fccf(c); return true;
    case 0x91fcd3: fn_0091fcd3(c); return true;
    case 0x91fcdd: fn_0091fcdd(c); return true;
    case 0x91fce1: fn_0091fce1(c); return true;
    case 0x91fce5: fn_0091fce5(c); return true;
    case 0x91fced: fn_0091fced(c); return true;
    case 0x91fcf3: fn_0091fcf3(c); return true;
    case 0x91fcfd: fn_0091fcfd(c); return true;
    case 0x91fd14: fn_0091fd14(c); return true;
    case 0x91fd18: fn_0091fd18(c); return true;
    case 0x91fd22: fn_0091fd22(c); return true;
    case 0x91fd26: fn_0091fd26(c); return true;
    case 0x91fd2a: fn_0091fd2a(c); return true;
    case 0x91fd32: fn_0091fd32(c); return true;
    case 0x91fd38: fn_0091fd38(c); return true;
    case 0x91fd42: fn_0091fd42(c); return true;
    case 0x91fd56: fn_0091fd56(c); return true;
    case 0x91fd5a: fn_0091fd5a(c); return true;
    case 0x91fd64: fn_0091fd64(c); return true;
    case 0x91fd68: fn_0091fd68(c); return true;
    case 0x91fd6c: fn_0091fd6c(c); return true;
    case 0x91fd74: fn_0091fd74(c); return true;
    case 0x91fd7b: fn_0091fd7b(c); return true;
    case 0x91fd85: fn_0091fd85(c); return true;
    case 0x91fdad: fn_0091fdad(c); return true;
    case 0x91fdbe: fn_0091fdbe(c); return true;
    case 0x91fdc5: fn_0091fdc5(c); return true;
    case 0x91fdf0: fn_0091fdf0(c); return true;
    case 0x91fe1e: fn_0091fe1e(c); return true;
    case 0x91fe29: fn_0091fe29(c); return true;
    case 0x91fe3d: fn_0091fe3d(c); return true;
    case 0x91fe54: fn_0091fe54(c); return true;
    case 0x91fe5d: fn_0091fe5d(c); return true;
    case 0x91fe61: fn_0091fe61(c); return true;
    case 0x91fe6b: fn_0091fe6b(c); return true;
    case 0x91fe6f: fn_0091fe6f(c); return true;
    case 0x91fe73: fn_0091fe73(c); return true;
    case 0x91fe7b: fn_0091fe7b(c); return true;
    case 0x91fe86: fn_0091fe86(c); return true;
    case 0x91fe90: fn_0091fe90(c); return true;
    case 0x91fea8: fn_0091fea8(c); return true;
    case 0x91feb1: fn_0091feb1(c); return true;
    case 0x91feb5: fn_0091feb5(c); return true;
    case 0x91febf: fn_0091febf(c); return true;
    case 0x91fec3: fn_0091fec3(c); return true;
    case 0x91fec7: fn_0091fec7(c); return true;
    case 0x91fecf: fn_0091fecf(c); return true;
    case 0x91feda: fn_0091feda(c); return true;
    case 0x91fee4: fn_0091fee4(c); return true;
    case 0x91fefc: fn_0091fefc(c); return true;
    case 0x91ff00: fn_0091ff00(c); return true;
    case 0x91ff0a: fn_0091ff0a(c); return true;
    case 0x91ff0e: fn_0091ff0e(c); return true;
    case 0x91ff12: fn_0091ff12(c); return true;
    case 0x91ff1a: fn_0091ff1a(c); return true;
    case 0x91ff1e: fn_0091ff1e(c); return true;
    case 0x91ff25: fn_0091ff25(c); return true;
    case 0x91ff2f: fn_0091ff2f(c); return true;
    case 0x91ff53: fn_0091ff53(c); return true;
    case 0x91ff64: fn_0091ff64(c); return true;
    case 0x91ff6b: fn_0091ff6b(c); return true;
    case 0x91ff90: fn_0091ff90(c); return true;
    case 0x91ffbe: fn_0091ffbe(c); return true;
    case 0x91ffd2: fn_0091ffd2(c); return true;
    case 0x91ffec: fn_0091ffec(c); return true;
    case 0x91fff7: fn_0091fff7(c); return true;
    case 0x91fffb: fn_0091fffb(c); return true;
    default: return false;
    }
}
