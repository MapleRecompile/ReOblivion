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
__attribute__((noinline)) void fn_0052c030(X86 *RECOMP_CTX c) {
    {   /* 0052c030 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c032u; recomp_jump(c, 0x52c041u); return; }  /* 0052c032 JE 0x52c041 */
    c->eip = 0x52c032u; recomp_jump(c, 0x52c034u); return;
}
__attribute__((noinline)) void fn_0052c034(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0052c034 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0052c038 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c039 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c03a CALL 0x52be20 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c03fu);
        recomp_call(c, 0x52be20u);
    }
    c->eip = 0x52c03au; recomp_jump(c, 0x52c03fu); return;
}
__attribute__((noinline)) void fn_0052c03f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0052c03f MOV AL,0x1 */
    c->eip = 0x52c03fu; recomp_jump(c, 0x52c041u); return;
}
__attribute__((noinline)) void fn_0052c041(X86 *RECOMP_CTX c) {
    {   /* 0052c041 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x52c041u; recomp_jump(c, 0x52c042u); return;
}
__attribute__((noinline)) void fn_0052c042(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0052c042 RET 0x8 */
}
__attribute__((noinline)) void fn_0052c050(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0052c050 MOV EAX,ECX */
    {   /* 0052c052 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[0] + 0x4u), (uint8_t)((uint8_t)c->r[1]));  /* 0052c054 MOV byte ptr [EAX + 0x4],CL */
    wr32(c->r[0], (uint32_t)(0xa124a4u));  /* 0052c057 MOV dword ptr [EAX],0xa124a4 */
    c->r[2] = (c->r[0] + 0x14u);  /* 0052c05d LEA EDX,dword ptr [EAX + 0x14] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0052c060 MOV dword ptr [EAX + 0x8],EDX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0052c063 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(0x80000010u));  /* 0052c066 MOV dword ptr [EAX + 0x10],0x80000010 */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0052c06d MOV dword ptr [EAX + 0xc],ECX */
    wr8((c->r[0] + 0x4u), (uint8_t)((uint8_t)c->r[1]));  /* 0052c070 MOV byte ptr [EAX + 0x4],CL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052c073 RET */
}
__attribute__((noinline)) void fn_0052c080(X86 *RECOMP_CTX c) {
    {   /* 0052c080 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c082 PUSH 0x97dc78 */
        uint32_t v_ = 0x97dc78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052c087 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052c08d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052c08e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052c095 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c096 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052c097 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0052c099 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa124a4u));  /* 0052c09d MOV dword ptr [ESI],0xa124a4 */
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0052c0a3 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0052c0a6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0052c0a8 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_sf) { c->eip = 0x52c0b0u; recomp_jump(c, 0x52c0e6u); return; }  /* 0052c0b0 JS 0x52c0e6 */
    c->eip = 0x52c0b0u; recomp_jump(c, 0x52c0b2u); return;
}
__attribute__((noinline)) void fn_0052c0b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0052c0b2 MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0052c0b8 MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0052c0bf MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0052c0c2 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0052c0c8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c0cau; recomp_jump(c, 0x52c0d2u); return; }  /* 0052c0ca JNE 0x52c0d2 */
    c->eip = 0x52c0cau; recomp_jump(c, 0x52c0ccu); return;
}
__attribute__((noinline)) void fn_0052c0cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0052c0cc MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x52c0ccu; recomp_jump(c, 0x52c0d2u); return;
}
__attribute__((noinline)) void fn_0052c0d2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0052c0d2 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0052c0d5 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c0da PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0052c0dc SHL EAX,0x4 */
    {   /* 0052c0df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c0e0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c0e1 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c0e6u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x52c0e1u; recomp_jump(c, 0x52c0e6u); return;
}
__attribute__((noinline)) void fn_0052c0e6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0052c0e6 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa12460u));  /* 0052c0ea MOV dword ptr [ESI],0xa12460 */
    {   /* 0052c0f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052c0f1 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052c0f8 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052c0fb RET */
}
__attribute__((noinline)) void fn_0052c100(X86 *RECOMP_CTX c) {
    {   /* 0052c100 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c102 PUSH 0x97dcb1 */
        uint32_t v_ = 0x97dcb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0052c107 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0052c10d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0052c10e MOV dword ptr FS:[0x0],ESP */
    {   /* 0052c115 SUB ESP,0x138 */
        uint32_t a_ = c->r[4], b_ = 0x138u;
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
    {   /* 0052c11b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052c11c MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0052c11e MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0052c121 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c122 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c124 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0052c126 MOV dword ptr [ESP + 0x1c],ESI */
    wr8((c->r[4] + 0xau), (uint8_t)(0x0u));  /* 0052c12a MOV byte ptr [ESP + 0xa],0x0 */
    if (c->eflags_zf) { c->eip = 0x52c12fu; recomp_jump(c, 0x52c52cu); return; }  /* 0052c12f JE 0x52c52c */
    c->eip = 0x52c12fu; recomp_jump(c, 0x52c135u); return;
}
__attribute__((noinline)) void fn_0052c135(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0052c135 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[2] = c->r[0];  /* 0052c138 MOV EDX,EAX */
    c->r[2] = shr32_f(c, c->r[2], 0xbu);  /* 0052c13a SHR EDX,0xb */
    {   /* 0052c13d TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c140u; recomp_jump(c, 0x52c52cu); return; }  /* 0052c140 JNE 0x52c52c */
    c->eip = 0x52c140u; recomp_jump(c, 0x52c146u); return;
}
__attribute__((noinline)) void fn_0052c146(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 0052c146 SHR EAX,0x5 */
    {   /* 0052c149 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c14bu; recomp_jump(c, 0x52c52cu); return; }  /* 0052c14b JNE 0x52c52c */
    c->eip = 0x52c14bu; recomp_jump(c, 0x52c151u); return;
}
__attribute__((noinline)) void fn_0052c151(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0052c151 MOV EAX,dword ptr [ECX] */
    {   /* 0052c153 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c159u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c153u; recomp_jump(c, 0x52c159u); return;
}
__attribute__((noinline)) void fn_0052c159(X86 *RECOMP_CTX c) {
    {   /* 0052c159 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c15bu; recomp_jump(c, 0x52c52cu); return; }  /* 0052c15b JE 0x52c52c */
    c->eip = 0x52c15bu; recomp_jump(c, 0x52c161u); return;
}
__attribute__((noinline)) void fn_0052c161(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0052c161 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0052c164 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c165 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[0] + 0x10u));  /* 0052c166 MOV EBP,dword ptr [EAX + 0x10] */
    c->r[2] = rd32((c->r[5] + c->r[0]));  /* 0052c169 MOV EDX,dword ptr [EBP + EAX*0x1] */
    {   /* 0052c16d ADD EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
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
    c->r[1] = c->r[5];  /* 0052c16f MOV ECX,EBP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 0052c171 MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 0052c175 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c178u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c175u; recomp_jump(c, 0x52c178u); return;
}
__attribute__((noinline)) void fn_0052c178(X86 *RECOMP_CTX c) {
    {   /* 0052c178 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x52c17bu; recomp_jump(c, 0x52c3c2u); return; }  /* 0052c17b JNE 0x52c3c2 */
    c->eip = 0x52c17bu; recomp_jump(c, 0x52c181u); return;
}
__attribute__((noinline)) void fn_0052c181(X86 *RECOMP_CTX c) {
    {   /* 0052c181 CMP dword ptr [EBP + 0x124],EDI */
        uint32_t ad_ = (c->r[5] + 0x124u);
        uint32_t a_ = rd32(ad_), b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0052c187 SETE AL */
    {   /* 0052c18a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c18cu; recomp_jump(c, 0x52c524u); return; }  /* 0052c18c JNE 0x52c524 */
    c->eip = 0x52c18cu; recomp_jump(c, 0x52c192u); return;
}
__attribute__((noinline)) void fn_0052c192(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x34u);  /* 0052c192 LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0052c196 CALL 0x52c050 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c19bu);
        recomp_call(c, 0x52c050u);
    }
    c->eip = 0x52c196u; recomp_jump(c, 0x52c19bu); return;
}
__attribute__((noinline)) void fn_0052c19b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0052c19b MOV EAX,dword ptr [EBP] */
    c->r[1] = (c->r[4] + 0x34u);  /* 0052c19e LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0052c1a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0052c1a3 MOV ECX,EBP */
    wr32((c->r[4] + 0x154u), (uint32_t)(c->r[7]));  /* 0052c1a5 MOV dword ptr [ESP + 0x154],EDI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 0052c1ac MOV dword ptr [ESP + 0x44],EDI */
    wr8((c->r[4] + 0x3cu), (uint8_t)(0x0u));  /* 0052c1b0 MOV byte ptr [ESP + 0x3c],0x0 */
    {   /* 0052c1b5 CALL dword ptr [EAX + 0x38] */
        uint32_t t_ = rd32((c->r[0] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c1b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c1b5u; recomp_jump(c, 0x52c1b8u); return;
}
__attribute__((noinline)) void fn_0052c1b8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0052c1b8 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0052c1bc CMP EAX,EDI */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0052c1be SETE CL */
    {   /* 0052c1c1 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c1c3u; recomp_jump(c, 0x52c3a3u); return; }  /* 0052c1c3 JNE 0x52c3a3 */
    c->eip = 0x52c1c3u; recomp_jump(c, 0x52c1c9u); return;
}
__attribute__((noinline)) void fn_0052c1c9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0052c1c9 MOV ESI,EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0052c1cb MOV dword ptr [ESP + 0x14],EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0052c1cf MOV dword ptr [ESP + 0x18],EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x80000000u));  /* 0052c1d3 MOV dword ptr [ESP + 0x1c],0x80000000 */
    {   /* 0052c1db CMP EAX,EDI */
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
    wr8((c->r[4] + 0x150u), (uint8_t)(0x1u));  /* 0052c1dd MOV byte ptr [ESP + 0x150],0x1 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x52c1e5u; recomp_jump(c, 0x52c201u); return; }  /* 0052c1e5 JLE 0x52c201 */
    c->eip = 0x52c1e5u; recomp_jump(c, 0x52c1e7u); return;
}
__attribute__((noinline)) void fn_0052c1e7(X86 *RECOMP_CTX c) {
    {   /* 0052c1e7 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c1e9 CMP EAX,EDI */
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_sf != c->eflags_of) ? 1u : 0u) & 0xffu);  /* 0052c1eb SETL DL */
    {   /* 0052c1ee PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c1f0 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c1f1 AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c1f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0052c1f4 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0052c1f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c1f9 CALL 0x7495f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c1feu);
        recomp_call(c, 0x7495f0u);
    }
    c->eip = 0x52c1f9u; recomp_jump(c, 0x52c1feu); return;
}
__attribute__((noinline)) void fn_0052c1fe(X86 *RECOMP_CTX c) {
    {   /* 0052c1fe ADD ESP,0xc */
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
    c->eip = 0x52c1feu; recomp_jump(c, 0x52c201u); return;
}
__attribute__((noinline)) void fn_0052c201(X86 *RECOMP_CTX c) {
    {   /* 0052c201 CMP ESI,EDI */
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
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0052c203 MOV byte ptr [ESP + 0x13],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x52c208u; recomp_jump(c, 0x52c35eu); return; }  /* 0052c208 JLE 0x52c35e */
    c->eip = 0x52c208u; recomp_jump(c, 0x52c20eu); return;
}
__attribute__((noinline)) void fn_0052c20e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 0052c20e MOV dword ptr [ESP + 0x28],EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 0052c212 MOV dword ptr [ESP + 0x20],ESI */
    c->eip = 0x52c212u; recomp_jump(c, 0x52c216u); return;
}
__attribute__((noinline)) void fn_0052c216(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0052c216 MOV ECX,dword ptr [ESP + 0x3c] */
    c->r[5] = rd32((c->r[7] + c->r[1] + 0x8u));  /* 0052c21a MOV EBP,dword ptr [EDI + ECX*0x1 + 0x8] */
    {   /* 0052c21e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c220u; recomp_jump(c, 0x52c342u); return; }  /* 0052c220 JE 0x52c342 */
    c->eip = 0x52c220u; recomp_jump(c, 0x52c226u); return;
}
__attribute__((noinline)) void fn_0052c226(X86 *RECOMP_CTX c) {
    {   /* 0052c226 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c227 CALL 0x52b280 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c22cu);
        recomp_call(c, 0x52b280u);
    }
    c->eip = 0x52c227u; recomp_jump(c, 0x52c22cu); return;
}
__attribute__((noinline)) void fn_0052c22c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0052c22c MOV ESI,EAX */
    {   /* 0052c22e ADD ESP,0x4 */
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
    {   /* 0052c231 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c233u; recomp_jump(c, 0x52c342u); return; }  /* 0052c233 JE 0x52c342 */
    c->eip = 0x52c233u; recomp_jump(c, 0x52c239u); return;
}
__attribute__((noinline)) void fn_0052c239(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0052c239 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0052c23d MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0052c241 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c243 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x52c245u; recomp_jump(c, 0x52c25cu); return; }  /* 0052c245 JLE 0x52c25c */
    c->eip = 0x52c245u; recomp_jump(c, 0x52c247u); return;
}
__attribute__((noinline)) void fn_0052c247(X86 *RECOMP_CTX c) {
    {   /* 0052c247 CMP dword ptr [EDX + EAX*0x4],ESI */
        uint32_t ad_ = (c->r[2] + c->r[0] * 4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c24au; recomp_jump(c, 0x52c253u); return; }  /* 0052c24a JE 0x52c253 */
    c->eip = 0x52c24au; recomp_jump(c, 0x52c24cu); return;
}
__attribute__((noinline)) void fn_0052c24c(X86 *RECOMP_CTX c) {
    {   /* 0052c24c INC EAX */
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
    {   /* 0052c24d CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x52c24fu; recomp_jump(c, 0x52c247u); return; }  /* 0052c24f JL 0x52c247 */
    c->eip = 0x52c24fu; recomp_jump(c, 0x52c251u); return;
}
__attribute__((noinline)) void fn_0052c251(X86 *RECOMP_CTX c) {
    c->eip = 0x52c251u; recomp_jump(c, 0x52c25cu); return;  /* 0052c251 JMP 0x52c25c */
}
__attribute__((noinline)) void fn_0052c253(X86 *RECOMP_CTX c) {
    {   /* 0052c253 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c256u; recomp_jump(c, 0x52c342u); return; }  /* 0052c256 JNE 0x52c342 */
    c->eip = 0x52c256u; recomp_jump(c, 0x52c25cu); return;
}
__attribute__((noinline)) void fn_0052c25c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0052c25c MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0052c260 AND EDX,0x3fffffff */
        uint32_t r_ = (c->r[2] & 0x3fffffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c266 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c268u; recomp_jump(c, 0x52c27du); return; }  /* 0052c268 JNE 0x52c27d */
    c->eip = 0x52c268u; recomp_jump(c, 0x52c26au); return;
}
__attribute__((noinline)) void fn_0052c26a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0052c26a LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0052c26e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c270 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c271 CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c276u);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x52c271u; recomp_jump(c, 0x52c276u); return;
}
__attribute__((noinline)) void fn_0052c276(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0052c276 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0052c27a ADD ESP,0x8 */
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
    c->eip = 0x52c27au; recomp_jump(c, 0x52c27du); return;
}
__attribute__((noinline)) void fn_0052c27d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0052c27d MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0052c281 MOV EAX,dword ptr [ESP + 0x24] */
    wr32((c->r[2] + c->r[1] * 4u), (uint32_t)(c->r[6]));  /* 0052c285 MOV dword ptr [EDX + ECX*0x4],ESI */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0052c288 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0052c28c MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0052c28f INC EDI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0052c290 MOV dword ptr [ESP + 0x18],EDI */
    c->r[7] = (c->r[0] + 0x44u);  /* 0052c294 LEA EDI,dword ptr [EAX + 0x44] */
    {   /* 0052c297 PUSH 0x10000000 */
        uint32_t v_ = 0x10000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c29c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c29d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c29e CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c2a3u);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x52c29eu; recomp_jump(c, 0x52c2a3u); return;
}
__attribute__((noinline)) void fn_0052c2a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0052c2a3 MOV EDX,dword ptr [ESI] */
    {   /* 0052c2a5 ADD ESP,0xc */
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
    c->r[1] = c->r[6];  /* 0052c2a8 MOV ECX,ESI */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0052c2aa MOV BL,AL */
    {   /* 0052c2ac CALL dword ptr [EDX + 0x188] */
        uint32_t t_ = rd32((c->r[2] + 0x188u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c2b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c2acu; recomp_jump(c, 0x52c2b2u); return;
}
__attribute__((noinline)) void fn_0052c2b2(X86 *RECOMP_CTX c) {
    {   /* 0052c2b2 NEG AL */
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
    {   /* 0052c2b4 SBB EAX,EAX */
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
    {   /* 0052c2b6 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0052c2b8 MOV dword ptr [ESP + 0x30],EAX */
    if (c->eflags_zf) { c->eip = 0x52c2bcu; recomp_jump(c, 0x52c302u); return; }  /* 0052c2bc JE 0x52c302 */
    c->eip = 0x52c2bcu; recomp_jump(c, 0x52c2beu); return;
}
__attribute__((noinline)) void fn_0052c2be(X86 *RECOMP_CTX c) {
    {   /* 0052c2be PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c2c3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c2c4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c2c5 CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c2cau);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x52c2c5u; recomp_jump(c, 0x52c2cau); return;
}
__attribute__((noinline)) void fn_0052c2ca(X86 *RECOMP_CTX c) {
    {   /* 0052c2ca OR BL,AL */
        uint32_t r_ = ((uint8_t)c->r[3] | (uint8_t)c->r[0]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0052c2cc MOV EAX,dword ptr [ESI] */
    {   /* 0052c2ce ADD ESP,0xc */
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
    c->r[1] = c->r[6];  /* 0052c2d1 MOV ECX,ESI */
    {   /* 0052c2d3 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c2d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c2d3u; recomp_jump(c, 0x52c2d9u); return;
}
__attribute__((noinline)) void fn_0052c2d9(X86 *RECOMP_CTX c) {
    {   /* 0052c2d9 NEG AL */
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
    {   /* 0052c2db SBB EAX,EAX */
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
    {   /* 0052c2dd AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 0052c2df MOV ECX,EAX */
    if (c->eflags_zf) { c->eip = 0x52c2e1u; recomp_jump(c, 0x52c302u); return; }  /* 0052c2e1 JE 0x52c302 */
    c->eip = 0x52c2e1u; recomp_jump(c, 0x52c2e3u); return;
}
__attribute__((noinline)) void fn_0052c2e3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0052c2e3 MOV EDX,dword ptr [ECX] */
    {   /* 0052c2e5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c2e7 CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c2edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c2e7u; recomp_jump(c, 0x52c2edu); return;
}
__attribute__((noinline)) void fn_0052c2ed(X86 *RECOMP_CTX c) {
    {   /* 0052c2ed TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c2efu; recomp_jump(c, 0x52c302u); return; }  /* 0052c2ef JNE 0x52c302 */
    c->eip = 0x52c2efu; recomp_jump(c, 0x52c2f1u); return;
}
__attribute__((noinline)) void fn_0052c2f1(X86 *RECOMP_CTX c) {
    {   /* 0052c2f1 PUSH 0x20000000 */
        uint32_t v_ = 0x20000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c2f6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c2f7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c2f8 CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c2fdu);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x52c2f8u; recomp_jump(c, 0x52c2fdu); return;
}
__attribute__((noinline)) void fn_0052c2fd(X86 *RECOMP_CTX c) {
    {   /* 0052c2fd ADD ESP,0xc */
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
    {   /* 0052c300 OR BL,AL */
        uint32_t r_ = ((uint8_t)c->r[3] | (uint8_t)c->r[0]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52c300u; recomp_jump(c, 0x52c302u); return;
}
__attribute__((noinline)) void fn_0052c302(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0052c302 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0052c306 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c308u; recomp_jump(c, 0x52c31cu); return; }  /* 0052c308 JNE 0x52c31c */
    c->eip = 0x52c308u; recomp_jump(c, 0x52c30au); return;
}
__attribute__((noinline)) void fn_0052c30a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0052c30a MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0052c30e MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0052c311 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c312 CALL 0x4ce740 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c317u);
        recomp_call(c, 0x4ce740u);
    }
    c->eip = 0x52c312u; recomp_jump(c, 0x52c317u); return;
}
__attribute__((noinline)) void fn_0052c317(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 0052c317 MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x52c317u; recomp_jump(c, 0x52c31cu); return;
}
__attribute__((noinline)) void fn_0052c31c(X86 *RECOMP_CTX c) {
    {   /* 0052c31c TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c31eu; recomp_jump(c, 0x52c327u); return; }  /* 0052c31e JE 0x52c327 */
    c->eip = 0x52c31eu; recomp_jump(c, 0x52c320u); return;
}
__attribute__((noinline)) void fn_0052c320(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 0052c320 MOV byte ptr [ESP + 0x12],0x1 */
    c->eip = 0x52c325u; recomp_jump(c, 0x52c342u); return;  /* 0052c325 JMP 0x52c342 */
}
__attribute__((noinline)) void fn_0052c327(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0052c327 MOV ECX,dword ptr [0xad7800] */
    c->r[2] = rd32((c->r[1] + 0x18u));  /* 0052c32d MOV EDX,dword ptr [ECX + 0x18] */
    c->r[2] = shr32_f(c, c->r[2], 0xbu);  /* 0052c330 SHR EDX,0xb */
    {   /* 0052c333 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c336u; recomp_jump(c, 0x52c342u); return; }  /* 0052c336 JNE 0x52c342 */
    c->eip = 0x52c336u; recomp_jump(c, 0x52c338u); return;
}
__attribute__((noinline)) void fn_0052c338(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0052c338 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32(c->r[1]);  /* 0052c33c MOV EAX,dword ptr [ECX] */
    {   /* 0052c33e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c33f CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c342u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c33fu; recomp_jump(c, 0x52c342u); return;
}
__attribute__((noinline)) void fn_0052c342(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0052c342 MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0052c346 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0052c34a ADD EDI,0x10 */
        uint32_t a_ = c->r[7], b_ = 0x10u;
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
    {   /* 0052c34d DEC EAX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 0052c34e MOV dword ptr [ESP + 0x28],EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0052c352 MOV dword ptr [ESP + 0x20],EAX */
    if (!c->eflags_zf) { c->eip = 0x52c356u; recomp_jump(c, 0x52c216u); return; }  /* 0052c356 JNE 0x52c216 */
    c->eip = 0x52c356u; recomp_jump(c, 0x52c35cu); return;
}
__attribute__((noinline)) void fn_0052c35c(X86 *RECOMP_CTX c) {
    {   /* 0052c35c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52c35cu; recomp_jump(c, 0x52c35eu); return;
}
__attribute__((noinline)) void fn_0052c35e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0052c35e MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0052c362 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x150u), (uint8_t)(0x0u));  /* 0052c364 MOV byte ptr [ESP + 0x150],0x0 */
    if (c->eflags_sf) { c->eip = 0x52c36cu; recomp_jump(c, 0x52c3a3u); return; }  /* 0052c36c JS 0x52c3a3 */
    c->eip = 0x52c36cu; recomp_jump(c, 0x52c36eu); return;
}
__attribute__((noinline)) void fn_0052c36e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0052c36e MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0052c374 MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0052c37b MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0052c37e MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0052c384 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c386u; recomp_jump(c, 0x52c38eu); return; }  /* 0052c386 JNE 0x52c38e */
    c->eip = 0x52c386u; recomp_jump(c, 0x52c388u); return;
}
__attribute__((noinline)) void fn_0052c388(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0052c388 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x52c388u; recomp_jump(c, 0x52c38eu); return;
}
__attribute__((noinline)) void fn_0052c38e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0052c38e MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0052c392 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c397 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0052c399 SHL EAX,0x2 */
    {   /* 0052c39c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c39d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c39e CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c3a3u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x52c39eu; recomp_jump(c, 0x52c3a3u); return;
}
__attribute__((noinline)) void fn_0052c3a3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x34u);  /* 0052c3a3 LEA ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x150u), (uint32_t)(0xffffffffu));  /* 0052c3a7 MOV dword ptr [ESP + 0x150],0xffffffff */
    {   /* 0052c3b2 CALL 0x52c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c3b7u);
        recomp_call(c, 0x52c080u);
    }
    c->eip = 0x52c3b2u; recomp_jump(c, 0x52c3b7u); return;
}
__attribute__((noinline)) void fn_0052c3b7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0052c3b7 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 0052c3bb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0052c3bc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x52c3bdu; recomp_jump(c, 0x52c52eu); return;  /* 0052c3bd JMP 0x52c52e */
}
__attribute__((noinline)) void fn_0052c3c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0052c3c2 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0052c3c5 MOV ECX,EBP */
    {   /* 0052c3c7 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c3cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c3c7u; recomp_jump(c, 0x52c3cau); return;
}
__attribute__((noinline)) void fn_0052c3ca(X86 *RECOMP_CTX c) {
    {   /* 0052c3ca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c3ccu; recomp_jump(c, 0x52c524u); return; }  /* 0052c3cc JNE 0x52c524 */
    c->eip = 0x52c3ccu; recomp_jump(c, 0x52c3d2u); return;
}
__attribute__((noinline)) void fn_0052c3d2(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x94u));  /* 0052c3d2 MOV EBX,dword ptr [EBP + 0x94] */
    {   /* 0052c3d8 CMP EBX,EDI */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0052c3da SETE AL */
    {   /* 0052c3dd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c3dfu; recomp_jump(c, 0x52c524u); return; }  /* 0052c3df JNE 0x52c524 */
    c->eip = 0x52c3dfu; recomp_jump(c, 0x52c3e5u); return;
}
__attribute__((noinline)) void fn_0052c3e5(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0052c3e5 MOV dword ptr [ESP + 0x14],EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0052c3e9 MOV dword ptr [ESP + 0x18],EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x80000000u));  /* 0052c3ed MOV dword ptr [ESP + 0x1c],0x80000000 */
    {   /* 0052c3f5 CMP EBX,EDI */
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
    wr32((c->r[4] + 0x150u), (uint32_t)(0x2u));  /* 0052c3f7 MOV dword ptr [ESP + 0x150],0x2 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x52c402u; recomp_jump(c, 0x52c41eu); return; }  /* 0052c402 JLE 0x52c41e */
    c->eip = 0x52c402u; recomp_jump(c, 0x52c404u); return;
}
__attribute__((noinline)) void fn_0052c404(X86 *RECOMP_CTX c) {
    {   /* 0052c404 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c406 CMP EBX,EDI */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_sf != c->eflags_of) ? 1u : 0u) & 0xffu);  /* 0052c408 SETL AL */
    {   /* 0052c40b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0052c40d LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0052c411 DEC EAX */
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
    {   /* 0052c412 AND EAX,EBX */
        uint32_t r_ = (c->r[0] & c->r[3]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c414 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c415 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c416 CALL 0x7495f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c41bu);
        recomp_call(c, 0x7495f0u);
    }
    c->eip = 0x52c416u; recomp_jump(c, 0x52c41bu); return;
}
__attribute__((noinline)) void fn_0052c41b(X86 *RECOMP_CTX c) {
    {   /* 0052c41b ADD ESP,0xc */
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
    c->eip = 0x52c41bu; recomp_jump(c, 0x52c41eu); return;
}
__attribute__((noinline)) void fn_0052c41e(X86 *RECOMP_CTX c) {
    {   /* 0052c41e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c420 CMP EBX,EDI */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0052c422 MOV dword ptr [ESP + 0x20],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x52c426u; recomp_jump(c, 0x52c4dcu); return; }  /* 0052c426 JLE 0x52c4dc */
    c->eip = 0x52c426u; recomp_jump(c, 0x52c42cu); return;
}
__attribute__((noinline)) void fn_0052c42c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0052c42c LEA ESP,dword ptr [ESP] */
    c->eip = 0x52c42cu; recomp_jump(c, 0x52c430u); return;
}
__attribute__((noinline)) void fn_0052c430(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x90u));  /* 0052c430 MOV EDX,dword ptr [EBP + 0x90] */
    c->r[7] = rd32((c->r[2] + c->r[0] * 4u));  /* 0052c436 MOV EDI,dword ptr [EDX + EAX*0x4] */
    {   /* 0052c439 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c43bu; recomp_jump(c, 0x52c4c9u); return; }  /* 0052c43b JE 0x52c4c9 */
    c->eip = 0x52c43bu; recomp_jump(c, 0x52c441u); return;
}
__attribute__((noinline)) void fn_0052c441(X86 *RECOMP_CTX c) {
    {   /* 0052c441 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c442 CALL 0x52b280 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c447u);
        recomp_call(c, 0x52b280u);
    }
    c->eip = 0x52c442u; recomp_jump(c, 0x52c447u); return;
}
__attribute__((noinline)) void fn_0052c447(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0052c447 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0052c44b MOV EDX,dword ptr [ESP + 0x18] */
    c->r[6] = c->r[0];  /* 0052c44f MOV ESI,EAX */
    {   /* 0052c451 ADD ESP,0x4 */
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
    {   /* 0052c454 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c456 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x52c458u; recomp_jump(c, 0x52c471u); return; }  /* 0052c458 JLE 0x52c471 */
    c->eip = 0x52c458u; recomp_jump(c, 0x52c45au); return;
}
__attribute__((noinline)) void fn_0052c45a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0052c45a LEA EBX,dword ptr [EBX] */
    c->eip = 0x52c45au; recomp_jump(c, 0x52c460u); return;
}
__attribute__((noinline)) void fn_0052c460(X86 *RECOMP_CTX c) {
    {   /* 0052c460 CMP dword ptr [EDX + EAX*0x4],ESI */
        uint32_t ad_ = (c->r[2] + c->r[0] * 4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c463u; recomp_jump(c, 0x52c46cu); return; }  /* 0052c463 JE 0x52c46c */
    c->eip = 0x52c463u; recomp_jump(c, 0x52c465u); return;
}
__attribute__((noinline)) void fn_0052c465(X86 *RECOMP_CTX c) {
    {   /* 0052c465 INC EAX */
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
    {   /* 0052c466 CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x52c468u; recomp_jump(c, 0x52c460u); return; }  /* 0052c468 JL 0x52c460 */
    c->eip = 0x52c468u; recomp_jump(c, 0x52c46au); return;
}
__attribute__((noinline)) void fn_0052c46a(X86 *RECOMP_CTX c) {
    c->eip = 0x52c46au; recomp_jump(c, 0x52c471u); return;  /* 0052c46a JMP 0x52c471 */
}
__attribute__((noinline)) void fn_0052c46c(X86 *RECOMP_CTX c) {
    {   /* 0052c46c CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c46fu; recomp_jump(c, 0x52c4c9u); return; }  /* 0052c46f JNE 0x52c4c9 */
    c->eip = 0x52c46fu; recomp_jump(c, 0x52c471u); return;
}
__attribute__((noinline)) void fn_0052c471(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0052c471 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0052c475 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c47a CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x52c47cu; recomp_jump(c, 0x52c491u); return; }  /* 0052c47c JNE 0x52c491 */
    c->eip = 0x52c47cu; recomp_jump(c, 0x52c47eu); return;
}
__attribute__((noinline)) void fn_0052c47e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 0052c47e LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0052c482 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c484 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c485 CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c48au);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x52c485u; recomp_jump(c, 0x52c48au); return;
}
__attribute__((noinline)) void fn_0052c48a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0052c48a MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0052c48e ADD ESP,0x8 */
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
    c->eip = 0x52c48eu; recomp_jump(c, 0x52c491u); return;
}
__attribute__((noinline)) void fn_0052c491(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0052c491 MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[2] + c->r[1] * 4u), (uint32_t)(c->r[6]));  /* 0052c495 MOV dword ptr [EDX + ECX*0x4],ESI */
    {   /* 0052c498 INC dword ptr [ESP + 0x18] */
        uint32_t ad_ = (c->r[4] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0052c49c MOV EAX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0052c4a0 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0052c4a3 PUSH 0x10000000 */
        uint32_t v_ = 0x10000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c4a8 ADD EAX,0x44 */
        uint32_t a_ = c->r[0], b_ = 0x44u;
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
    {   /* 0052c4ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c4ac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c4ad CALL 0x4f1f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c4b2u);
        recomp_call(c, 0x4f1f80u);
    }
    c->eip = 0x52c4adu; recomp_jump(c, 0x52c4b2u); return;
}
__attribute__((noinline)) void fn_0052c4b2(X86 *RECOMP_CTX c) {
    {   /* 0052c4b2 ADD ESP,0xc */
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
    {   /* 0052c4b5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c4b7u; recomp_jump(c, 0x52c4c0u); return; }  /* 0052c4b7 JE 0x52c4c0 */
    c->eip = 0x52c4b7u; recomp_jump(c, 0x52c4b9u); return;
}
__attribute__((noinline)) void fn_0052c4b9(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 0052c4b9 MOV byte ptr [ESP + 0x12],0x1 */
    c->eip = 0x52c4beu; recomp_jump(c, 0x52c4c9u); return;  /* 0052c4be JMP 0x52c4c9 */
}
__attribute__((noinline)) void fn_0052c4c0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0052c4c0 MOV EDX,dword ptr [EBP] */
    {   /* 0052c4c3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0052c4c4 MOV ECX,EBP */
    {   /* 0052c4c6 CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c4c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c4c6u; recomp_jump(c, 0x52c4c9u); return;
}
__attribute__((noinline)) void fn_0052c4c9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0052c4c9 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0052c4cd INC EAX */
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
    {   /* 0052c4ce CMP EAX,EBX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0052c4d0 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x52c4d4u; recomp_jump(c, 0x52c430u); return; }  /* 0052c4d4 JL 0x52c430 */
    c->eip = 0x52c4d4u; recomp_jump(c, 0x52c4dau); return;
}
__attribute__((noinline)) void fn_0052c4da(X86 *RECOMP_CTX c) {
    {   /* 0052c4da XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52c4dau; recomp_jump(c, 0x52c4dcu); return;
}
__attribute__((noinline)) void fn_0052c4dc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0052c4dc MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0052c4e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x150u), (uint32_t)(0xffffffffu));  /* 0052c4e2 MOV dword ptr [ESP + 0x150],0xffffffff */
    if (c->eflags_sf) { c->eip = 0x52c4edu; recomp_jump(c, 0x52c524u); return; }  /* 0052c4ed JS 0x52c524 */
    c->eip = 0x52c4edu; recomp_jump(c, 0x52c4efu); return;
}
__attribute__((noinline)) void fn_0052c4ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0052c4ef MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0052c4f5 MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0052c4fc MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0052c4ff MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0052c505 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c507u; recomp_jump(c, 0x52c50fu); return; }  /* 0052c507 JNE 0x52c50f */
    c->eip = 0x52c507u; recomp_jump(c, 0x52c509u); return;
}
__attribute__((noinline)) void fn_0052c509(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0052c509 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x52c509u; recomp_jump(c, 0x52c50fu); return;
}
__attribute__((noinline)) void fn_0052c50f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0052c50f MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0052c513 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c518 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0052c51a SHL EAX,0x2 */
    {   /* 0052c51d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c51e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c51f CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c524u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x52c51fu; recomp_jump(c, 0x52c524u); return;
}
__attribute__((noinline)) void fn_0052c524(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0052c524 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 0052c528 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0052c529 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x52c52au; recomp_jump(c, 0x52c52eu); return;  /* 0052c52a JMP 0x52c52e */
}
__attribute__((noinline)) void fn_0052c52c(X86 *RECOMP_CTX c) {
    {   /* 0052c52c XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x52c52cu; recomp_jump(c, 0x52c52eu); return;
}
__attribute__((noinline)) void fn_0052c52e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x140u));  /* 0052c52e MOV ECX,dword ptr [ESP + 0x140] */
    {   /* 0052c535 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052c536 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0052c537 MOV dword ptr FS:[0x0],ECX */
    {   /* 0052c53e ADD ESP,0x144 */
        uint32_t a_ = c->r[4], b_ = 0x144u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052c544 RET 0x4 */
}
__attribute__((noinline)) void fn_0052c550(X86 *RECOMP_CTX c) {
    {   /* 0052c550 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0052c551 MOV ESI,ECX */
    {   /* 0052c553 CALL 0x52beb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c558u);
        recomp_call(c, 0x52beb0u);
    }
    c->eip = 0x52c553u; recomp_jump(c, 0x52c558u); return;
}
__attribute__((noinline)) void fn_0052c558(X86 *RECOMP_CTX c) {
    {   /* 0052c558 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c55du; recomp_jump(c, 0x52c568u); return; }  /* 0052c55d JE 0x52c568 */
    c->eip = 0x52c55du; recomp_jump(c, 0x52c55fu); return;
}
__attribute__((noinline)) void fn_0052c55f(X86 *RECOMP_CTX c) {
    {   /* 0052c55f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c560 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c565u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x52c560u; recomp_jump(c, 0x52c565u); return;
}
__attribute__((noinline)) void fn_0052c565(X86 *RECOMP_CTX c) {
    {   /* 0052c565 ADD ESP,0x4 */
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
    c->eip = 0x52c565u; recomp_jump(c, 0x52c568u); return;
}
__attribute__((noinline)) void fn_0052c568(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0052c568 MOV EAX,ESI */
    {   /* 0052c56a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0052c56b RET 0x4 */
}
__attribute__((noinline)) void fn_0052c570(X86 *RECOMP_CTX c) {
    {   /* 0052c570 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c571 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 0052c572 MOV EBP,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[5] + 0x28u));  /* 0052c576 MOV EAX,dword ptr [EBP + 0x28] */
    {   /* 0052c579 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c57a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c57b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c57c XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c57e CALL 0x52b280 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c583u);
        recomp_call(c, 0x52b280u);
    }
    c->eip = 0x52c57eu; recomp_jump(c, 0x52c583u); return;
}
__attribute__((noinline)) void fn_0052c583(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 0052c583 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 0052c586 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0052c587 MOV ESI,EAX */
    {   /* 0052c589 CALL 0x52b280 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c58eu);
        recomp_call(c, 0x52b280u);
    }
    c->eip = 0x52c589u; recomp_jump(c, 0x52c58eu); return;
}
__attribute__((noinline)) void fn_0052c58e(X86 *RECOMP_CTX c) {
    {   /* 0052c58e ADD ESP,0x8 */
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
    {   /* 0052c591 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0052c593 MOV EDI,EAX */
    if (c->eflags_zf) { c->eip = 0x52c595u; recomp_jump(c, 0x52c5e5u); return; }  /* 0052c595 JE 0x52c5e5 */
    c->eip = 0x52c595u; recomp_jump(c, 0x52c597u); return;
}
__attribute__((noinline)) void fn_0052c597(X86 *RECOMP_CTX c) {
    {   /* 0052c597 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c599u; recomp_jump(c, 0x52c5e5u); return; }  /* 0052c599 JE 0x52c5e5 */
    c->eip = 0x52c599u; recomp_jump(c, 0x52c59bu); return;
}
__attribute__((noinline)) void fn_0052c59b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0052c59b MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0052c59d MOV ECX,EDI */
    {   /* 0052c59f CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c5a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c59fu; recomp_jump(c, 0x52c5a5u); return;
}
__attribute__((noinline)) void fn_0052c5a5(X86 *RECOMP_CTX c) {
    {   /* 0052c5a5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c5a7u; recomp_jump(c, 0x52c5e5u); return; }  /* 0052c5a7 JE 0x52c5e5 */
    c->eip = 0x52c5a7u; recomp_jump(c, 0x52c5a9u); return;
}
__attribute__((noinline)) void fn_0052c5a9(X86 *RECOMP_CTX c) {
    {   /* 0052c5a9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c5aa CALL 0x52be60 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c5afu);
        recomp_call(c, 0x52be60u);
    }
    c->eip = 0x52c5aau; recomp_jump(c, 0x52c5afu); return;
}
__attribute__((noinline)) void fn_0052c5af(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0052c5af MOV ECX,EAX */
    {   /* 0052c5b1 ADD ESP,0x4 */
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
    {   /* 0052c5b4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c5b6u; recomp_jump(c, 0x52c5e5u); return; }  /* 0052c5b6 JE 0x52c5e5 */
    c->eip = 0x52c5b6u; recomp_jump(c, 0x52c5b8u); return;
}
__attribute__((noinline)) void fn_0052c5b8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0052c5b8 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0052c5bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c5beu; recomp_jump(c, 0x52c5d4u); return; }  /* 0052c5be JNE 0x52c5d4 */
    c->eip = 0x52c5beu; recomp_jump(c, 0x52c5c0u); return;
}
__attribute__((noinline)) void fn_0052c5c0(X86 *RECOMP_CTX c) {
    {   /* 0052c5c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c5c2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c5c3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c5c4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c5c5 CALL 0x52bbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c5cau);
        recomp_call(c, 0x52bbc0u);
    }
    c->eip = 0x52c5c5u; recomp_jump(c, 0x52c5cau); return;
}
__attribute__((noinline)) void fn_0052c5ca(X86 *RECOMP_CTX c) {
    {   /* 0052c5ca POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052c5cb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0052c5cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c5ce POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0052c5cf SETNE AL */
    {   /* 0052c5d2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052c5d3 RET */
}
__attribute__((noinline)) void fn_0052c5d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x28u));  /* 0052c5d4 MOV EAX,dword ptr [EBP + 0x28] */
    {   /* 0052c5d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c5d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c5d9 CALL 0x52c010 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c5deu);
        recomp_call(c, 0x52c010u);
    }
    c->eip = 0x52c5d9u; recomp_jump(c, 0x52c5deu); return;
}
__attribute__((noinline)) void fn_0052c5de(X86 *RECOMP_CTX c) {
    {   /* 0052c5de POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052c5df POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0052c5e0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0052c5e1 MOV AL,0x1 */
    {   /* 0052c5e3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052c5e4 RET */
}
__attribute__((noinline)) void fn_0052c5e5(X86 *RECOMP_CTX c) {
    {   /* 0052c5e5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0052c5e6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0052c5e7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0052c5e8 MOV AL,BL */
    {   /* 0052c5ea POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052c5eb RET */
}
__attribute__((noinline)) void fn_0052c5f0(X86 *RECOMP_CTX c) {
    wr32(0xb4889cu, (uint32_t)(0x52c570u));  /* 0052c5f0 MOV dword ptr [0xb4889c],0x52c570 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0052c5fa RET */
}
__attribute__((noinline)) void fn_0052c600(X86 *RECOMP_CTX c) {
    {   /* 0052c600 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c601 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0052c602 MOV EBX,ECX */
    c->r[6] = rd32((c->r[3] + 0x1cu));  /* 0052c604 MOV ESI,dword ptr [EBX + 0x1c] */
    {   /* 0052c607 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0052c609 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x52c60au; recomp_jump(c, 0x52c61fu); return; }  /* 0052c60a JE 0x52c61f */
    c->eip = 0x52c60au; recomp_jump(c, 0x52c60cu); return;
}
__attribute__((noinline)) void fn_0052c60c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0052c60c MOV EDI,dword ptr [ESP + 0x10] */
    c->eip = 0x52c60cu; recomp_jump(c, 0x52c610u); return;
}
__attribute__((noinline)) void fn_0052c610(X86 *RECOMP_CTX c) {
    {   /* 0052c610 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0052c611 MOV ECX,ESI */
    {   /* 0052c613 CALL 0x52c100 */
        c->r[4] -= 4; wr32(c->r[4], 0x52c618u);
        recomp_call(c, 0x52c100u);
    }
    c->eip = 0x52c613u; recomp_jump(c, 0x52c618u); return;
}
__attribute__((noinline)) void fn_0052c618(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0052c618 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0052c61b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x52c61du; recomp_jump(c, 0x52c610u); return; }  /* 0052c61d JNE 0x52c610 */
    c->eip = 0x52c61du; recomp_jump(c, 0x52c61fu); return;
}
__attribute__((noinline)) void fn_0052c61f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x18u));  /* 0052c61f MOV EDI,dword ptr [EBX + 0x18] */
    {   /* 0052c622 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c624u; recomp_jump(c, 0x52c64du); return; }  /* 0052c624 JE 0x52c64d */
    c->eip = 0x52c624u; recomp_jump(c, 0x52c626u); return;
}
__attribute__((noinline)) void fn_0052c626(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 0052c626 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 0052c629 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x52c62bu; recomp_jump(c, 0x52c646u); return; }  /* 0052c62b JE 0x52c646 */
    c->eip = 0x52c62bu; recomp_jump(c, 0x52c62du); return;
}
__attribute__((noinline)) void fn_0052c62d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0052c62d LEA ECX,dword ptr [ECX] */
    c->eip = 0x52c62du; recomp_jump(c, 0x52c630u); return;
}
__attribute__((noinline)) void fn_0052c630(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0052c630 MOV ECX,dword ptr [EAX + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 0052c633 MOV EDX,dword ptr [ECX] */
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 0052c635 MOV ESI,dword ptr [EAX + 0x4] */
    {   /* 0052c638 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c639 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0052c63a CALL dword ptr [EDX + 0x110] */
        uint32_t t_ = rd32((c->r[2] + 0x110u));
        c->r[4] -= 4; wr32(c->r[4], 0x52c640u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x52c63au; recomp_jump(c, 0x52c640u); return;
}
bool unit_0052c030(X86* c, uint32_t va) {
    switch (va) {
    case 0x52c030: fn_0052c030(c); return true;
    case 0x52c034: fn_0052c034(c); return true;
    case 0x52c03f: fn_0052c03f(c); return true;
    case 0x52c041: fn_0052c041(c); return true;
    case 0x52c042: fn_0052c042(c); return true;
    case 0x52c050: fn_0052c050(c); return true;
    case 0x52c080: fn_0052c080(c); return true;
    case 0x52c0b2: fn_0052c0b2(c); return true;
    case 0x52c0cc: fn_0052c0cc(c); return true;
    case 0x52c0d2: fn_0052c0d2(c); return true;
    case 0x52c0e6: fn_0052c0e6(c); return true;
    case 0x52c100: fn_0052c100(c); return true;
    case 0x52c135: fn_0052c135(c); return true;
    case 0x52c146: fn_0052c146(c); return true;
    case 0x52c151: fn_0052c151(c); return true;
    case 0x52c159: fn_0052c159(c); return true;
    case 0x52c161: fn_0052c161(c); return true;
    case 0x52c178: fn_0052c178(c); return true;
    case 0x52c181: fn_0052c181(c); return true;
    case 0x52c192: fn_0052c192(c); return true;
    case 0x52c19b: fn_0052c19b(c); return true;
    case 0x52c1b8: fn_0052c1b8(c); return true;
    case 0x52c1c9: fn_0052c1c9(c); return true;
    case 0x52c1e7: fn_0052c1e7(c); return true;
    case 0x52c1fe: fn_0052c1fe(c); return true;
    case 0x52c201: fn_0052c201(c); return true;
    case 0x52c20e: fn_0052c20e(c); return true;
    case 0x52c216: fn_0052c216(c); return true;
    case 0x52c226: fn_0052c226(c); return true;
    case 0x52c22c: fn_0052c22c(c); return true;
    case 0x52c239: fn_0052c239(c); return true;
    case 0x52c247: fn_0052c247(c); return true;
    case 0x52c24c: fn_0052c24c(c); return true;
    case 0x52c251: fn_0052c251(c); return true;
    case 0x52c253: fn_0052c253(c); return true;
    case 0x52c25c: fn_0052c25c(c); return true;
    case 0x52c26a: fn_0052c26a(c); return true;
    case 0x52c276: fn_0052c276(c); return true;
    case 0x52c27d: fn_0052c27d(c); return true;
    case 0x52c2a3: fn_0052c2a3(c); return true;
    case 0x52c2b2: fn_0052c2b2(c); return true;
    case 0x52c2be: fn_0052c2be(c); return true;
    case 0x52c2ca: fn_0052c2ca(c); return true;
    case 0x52c2d9: fn_0052c2d9(c); return true;
    case 0x52c2e3: fn_0052c2e3(c); return true;
    case 0x52c2ed: fn_0052c2ed(c); return true;
    case 0x52c2f1: fn_0052c2f1(c); return true;
    case 0x52c2fd: fn_0052c2fd(c); return true;
    case 0x52c302: fn_0052c302(c); return true;
    case 0x52c30a: fn_0052c30a(c); return true;
    case 0x52c317: fn_0052c317(c); return true;
    case 0x52c31c: fn_0052c31c(c); return true;
    case 0x52c320: fn_0052c320(c); return true;
    case 0x52c327: fn_0052c327(c); return true;
    case 0x52c338: fn_0052c338(c); return true;
    case 0x52c342: fn_0052c342(c); return true;
    case 0x52c35c: fn_0052c35c(c); return true;
    case 0x52c35e: fn_0052c35e(c); return true;
    case 0x52c36e: fn_0052c36e(c); return true;
    case 0x52c388: fn_0052c388(c); return true;
    case 0x52c38e: fn_0052c38e(c); return true;
    case 0x52c3a3: fn_0052c3a3(c); return true;
    case 0x52c3b7: fn_0052c3b7(c); return true;
    case 0x52c3c2: fn_0052c3c2(c); return true;
    case 0x52c3ca: fn_0052c3ca(c); return true;
    case 0x52c3d2: fn_0052c3d2(c); return true;
    case 0x52c3e5: fn_0052c3e5(c); return true;
    case 0x52c404: fn_0052c404(c); return true;
    case 0x52c41b: fn_0052c41b(c); return true;
    case 0x52c41e: fn_0052c41e(c); return true;
    case 0x52c42c: fn_0052c42c(c); return true;
    case 0x52c430: fn_0052c430(c); return true;
    case 0x52c441: fn_0052c441(c); return true;
    case 0x52c447: fn_0052c447(c); return true;
    case 0x52c45a: fn_0052c45a(c); return true;
    case 0x52c460: fn_0052c460(c); return true;
    case 0x52c465: fn_0052c465(c); return true;
    case 0x52c46a: fn_0052c46a(c); return true;
    case 0x52c46c: fn_0052c46c(c); return true;
    case 0x52c471: fn_0052c471(c); return true;
    case 0x52c47e: fn_0052c47e(c); return true;
    case 0x52c48a: fn_0052c48a(c); return true;
    case 0x52c491: fn_0052c491(c); return true;
    case 0x52c4b2: fn_0052c4b2(c); return true;
    case 0x52c4b9: fn_0052c4b9(c); return true;
    case 0x52c4c0: fn_0052c4c0(c); return true;
    case 0x52c4c9: fn_0052c4c9(c); return true;
    case 0x52c4da: fn_0052c4da(c); return true;
    case 0x52c4dc: fn_0052c4dc(c); return true;
    case 0x52c4ef: fn_0052c4ef(c); return true;
    case 0x52c509: fn_0052c509(c); return true;
    case 0x52c50f: fn_0052c50f(c); return true;
    case 0x52c524: fn_0052c524(c); return true;
    case 0x52c52c: fn_0052c52c(c); return true;
    case 0x52c52e: fn_0052c52e(c); return true;
    case 0x52c550: fn_0052c550(c); return true;
    case 0x52c558: fn_0052c558(c); return true;
    case 0x52c55f: fn_0052c55f(c); return true;
    case 0x52c565: fn_0052c565(c); return true;
    case 0x52c568: fn_0052c568(c); return true;
    case 0x52c570: fn_0052c570(c); return true;
    case 0x52c583: fn_0052c583(c); return true;
    case 0x52c58e: fn_0052c58e(c); return true;
    case 0x52c597: fn_0052c597(c); return true;
    case 0x52c59b: fn_0052c59b(c); return true;
    case 0x52c5a5: fn_0052c5a5(c); return true;
    case 0x52c5a9: fn_0052c5a9(c); return true;
    case 0x52c5af: fn_0052c5af(c); return true;
    case 0x52c5b8: fn_0052c5b8(c); return true;
    case 0x52c5c0: fn_0052c5c0(c); return true;
    case 0x52c5ca: fn_0052c5ca(c); return true;
    case 0x52c5d4: fn_0052c5d4(c); return true;
    case 0x52c5de: fn_0052c5de(c); return true;
    case 0x52c5e5: fn_0052c5e5(c); return true;
    case 0x52c5f0: fn_0052c5f0(c); return true;
    case 0x52c600: fn_0052c600(c); return true;
    case 0x52c60c: fn_0052c60c(c); return true;
    case 0x52c610: fn_0052c610(c); return true;
    case 0x52c618: fn_0052c618(c); return true;
    case 0x52c61f: fn_0052c61f(c); return true;
    case 0x52c626: fn_0052c626(c); return true;
    case 0x52c62d: fn_0052c62d(c); return true;
    case 0x52c630: fn_0052c630(c); return true;
    default: return false;
    }
}
