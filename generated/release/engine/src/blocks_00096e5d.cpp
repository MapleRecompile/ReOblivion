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
__attribute__((noinline)) void fn_00496e5d(X86 *RECOMP_CTX c) {
    {   /* 00496e5d ADD EAX,0x2c */
        uint32_t a_ = c->r[0], b_ = 0x2cu;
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
    c->r[2] = rd32(c->r[0]);  /* 00496e60 MOV EDX,dword ptr [EAX] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00496e62 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00496e64 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 00496e67 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00496e6a MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 00496e6d MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x496e70u; recomp_jump(c, 0x496e86u); return;  /* 00496e70 JMP 0x496e86 */
}
__attribute__((noinline)) void fn_00496e72(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00496e72 MOV EDX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00496e76 MOV EAX,dword ptr [ESP + 0x8] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00496e7a MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 00496e7c MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00496e80 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 00496e83 MOV dword ptr [ECX + 0x8],EDX */
    c->eip = 0x496e83u; recomp_jump(c, 0x496e86u); return;
}
__attribute__((noinline)) void fn_00496e86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad97e0u);  /* 00496e86 MOV ECX,dword ptr [0xad97e0] */
    c->r[0] = rd32(c->r[1]);  /* 00496e8c MOV EAX,dword ptr [ECX] */
    {   /* 00496e8e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496e90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496e91 CALL dword ptr [EAX + 0x84] */
        uint32_t t_ = rd32((c->r[0] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x496e97u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x496e91u; recomp_jump(c, 0x496e97u); return;
}
__attribute__((noinline)) void fn_00496e97(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00496e97 MOV ECX,ESI */
    {   /* 00496e99 CALL 0x6fd780 */
        c->r[4] -= 4; wr32(c->r[4], 0x496e9eu);
        recomp_call(c, 0x6fd780u);
    }
    c->eip = 0x496e99u; recomp_jump(c, 0x496e9eu); return;
}
__attribute__((noinline)) void fn_00496e9e(X86 *RECOMP_CTX c) {
    {   /* 00496e9e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496ea0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496ea2 PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496ea4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496ea5 CALL 0x850f20 */
        c->r[4] -= 4; wr32(c->r[4], 0x496eaau);
        recomp_call(c, 0x850f20u);
    }
    c->eip = 0x496ea5u; recomp_jump(c, 0x496eaau); return;
}
__attribute__((noinline)) void fn_00496eaa(X86 *RECOMP_CTX c) {
    {   /* 00496eaa ADD ESP,0x10 */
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
    c->r[0] = c->r[6];  /* 00496ead MOV EAX,ESI */
    {   /* 00496eaf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00496eb0 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00496eb3 RET 0x8 */
}
__attribute__((noinline)) void fn_00496ec0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad97e0u);  /* 00496ec0 MOV EAX,dword ptr [0xad97e0] */
    {   /* 00496ec5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00496ec7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00496ec8 MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x496ecau; recomp_jump(c, 0x496f47u); return; }  /* 00496eca JE 0x496f47 */
    c->eip = 0x496ecau; recomp_jump(c, 0x496eccu); return;
}
__attribute__((noinline)) void fn_00496ecc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad97e8u)) & 0xffu);  /* 00496ecc MOV AL,byte ptr [0xad97e8] */
    {   /* 00496ed1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x496ed3u; recomp_jump(c, 0x496f47u); return; }  /* 00496ed3 JE 0x496f47 */
    c->eip = 0x496ed3u; recomp_jump(c, 0x496ed5u); return;
}
__attribute__((noinline)) void fn_00496ed5(X86 *RECOMP_CTX c) {
    {   /* 00496ed5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496ed6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496ed7 CALL 0x494160 */
        c->r[4] -= 4; wr32(c->r[4], 0x496edcu);
        recomp_call(c, 0x494160u);
    }
    c->eip = 0x496ed7u; recomp_jump(c, 0x496edcu); return;
}
__attribute__((noinline)) void fn_00496edc(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00496edc MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 00496ee0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 00496ee1 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 00496ee4 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x496ee9u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x496ee4u; recomp_jump(c, 0x496ee9u); return;
}
__attribute__((noinline)) void fn_00496ee9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f410u);  /* 00496ee9 MOV EAX,dword ptr [0xb4f410] */
    c->r[1] = rd32(0xb4f248u);  /* 00496eee MOV ECX,dword ptr [0xb4f248] */
    {   /* 00496ef4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496ef6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496ef8 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496efa PUSH 0x100 */
        uint32_t v_ = 0x100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496eff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0xcu);  /* 00496f00 LEA EDI,dword ptr [ESI + 0xc] */
    {   /* 00496f03 CALL 0x86d1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x496f08u);
        recomp_call(c, 0x86d1b0u);
    }
    c->eip = 0x496f03u; recomp_jump(c, 0x496f08u); return;
}
__attribute__((noinline)) void fn_00496f08(X86 *RECOMP_CTX c) {
    {   /* 00496f08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00496f09 MOV ECX,EDI */
    {   /* 00496f0b CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x496f10u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x496f0bu; recomp_jump(c, 0x496f10u); return;
}
__attribute__((noinline)) void fn_00496f10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad97e0u);  /* 00496f10 MOV ECX,dword ptr [0xad97e0] */
    {   /* 00496f16 PUSH 0x44800000 */
        uint32_t v_ = 0x44800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496f1b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00496f1c MOV ECX,EBX */
    {   /* 00496f1e CALL 0x496e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x496f23u);
        recomp_call(c, 0x496e10u);
    }
    c->eip = 0x496f1eu; recomp_jump(c, 0x496f23u); return;
}
__attribute__((noinline)) void fn_00496f23(X86 *RECOMP_CTX c) {
    {   /* 00496f23 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00496f25 MOV ECX,EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 00496f27 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 00496f2a CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x496f2fu);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x496f2au; recomp_jump(c, 0x496f2fu); return;
}
__attribute__((noinline)) void fn_00496f2f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00496f2f MOV ESI,EAX */
    wr8((c->r[6] + 0x204u), (uint8_t)(0x1u));  /* 00496f31 MOV byte ptr [ESI + 0x204],0x1 */
    c->r[1] = rd32(c->r[7]);  /* 00496f38 MOV ECX,dword ptr [EDI] */
    {   /* 00496f3a CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x496f3fu);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x496f3au; recomp_jump(c, 0x496f3fu); return;
}
__attribute__((noinline)) void fn_00496f3f(X86 *RECOMP_CTX c) {
    {   /* 00496f3f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x200u), (uint32_t)(c->r[0]));  /* 00496f40 MOV dword ptr [ESI + 0x200],EAX */
    {   /* 00496f46 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x496f46u; recomp_jump(c, 0x496f47u); return;
}
__attribute__((noinline)) void fn_00496f47(X86 *RECOMP_CTX c) {
    {   /* 00496f47 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00496f48 RET 0x4 */
}
__attribute__((noinline)) void fn_00496f50(X86 *RECOMP_CTX c) {
    {   /* 00496f50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496f52 PUSH 0x97876b */
        uint32_t v_ = 0x97876bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00496f57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00496f5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00496f5e MOV dword ptr FS:[0x0],ESP */
    {   /* 00496f65 SUB ESP,0x224 */
        uint32_t a_ = c->r[4], b_ = 0x224u;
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
    c->r[0] = rd32(0xad3404u);  /* 00496f6b MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x220u), (uint32_t)(c->r[0]));  /* 00496f70 MOV dword ptr [ESP + 0x220],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad977cu)) & 0xffu);  /* 00496f77 MOV AL,byte ptr [0xad977c] */
    {   /* 00496f7c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00496f7e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 00496f7f MOV EBP,ECX */
    if (c->eflags_zf) { c->eip = 0x496f81u; recomp_jump(c, 0x496f8fu); return; }  /* 00496f81 JE 0x496f8f */
    c->eip = 0x496f81u; recomp_jump(c, 0x496f83u); return;
}
__attribute__((noinline)) void fn_00496f83(X86 *RECOMP_CTX c) {
    wr8(0xad977cu, (uint8_t)(0x0u));  /* 00496f83 MOV byte ptr [0xad977c],0x0 */
    c->eip = 0x496f8au; recomp_jump(c, 0x497ad8u); return;  /* 00496f8a JMP 0x497ad8 */
}
__attribute__((noinline)) void fn_00496f8f(X86 *RECOMP_CTX c) {
    {   /* 00496f8f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496f91 CALL 0x579270 */
        c->r[4] -= 4; wr32(c->r[4], 0x496f96u);
        recomp_call(c, 0x579270u);
    }
    c->eip = 0x496f91u; recomp_jump(c, 0x496f96u); return;
}
__attribute__((noinline)) void fn_00496f96(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x31u))) & 0xffu);  /* 00496f96 MOV CL,byte ptr [EAX + 0x31] */
    {   /* 00496f99 ADD ESP,0x4 */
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
    {   /* 00496f9c TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x496f9eu; recomp_jump(c, 0x497ad8u); return; }  /* 00496f9e JG 0x497ad8 */
    c->eip = 0x496f9eu; recomp_jump(c, 0x496fa4u); return;
}
__attribute__((noinline)) void fn_00496fa4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00496fa4 MOV ECX,dword ptr [0xad51d4] */
    {   /* 00496faa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00496fac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x496fadu; recomp_jump(c, 0x496fcfu); return; }  /* 00496fad JE 0x496fcf */
    c->eip = 0x496fadu; recomp_jump(c, 0x496fafu); return;
}
__attribute__((noinline)) void fn_00496faf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad981cu);  /* 00496faf MOV EAX,dword ptr [0xad981c] */
    fpush_int(c, (int32_t)rd32(0xad981cu));  /* 00496fb4 FILD dword ptr [0xad981c] */
    {   /* 00496fba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x496fbcu; recomp_jump(c, 0x496fc4u); return; }  /* 00496fbc JGE 0x496fc4 */
    c->eip = 0x496fbcu; recomp_jump(c, 0x496fbeu); return;
}
__attribute__((noinline)) void fn_00496fbe(X86 *RECOMP_CTX c) {
    {   /* 00496fbe FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x496fbeu; recomp_jump(c, 0x496fc4u); return;
}
__attribute__((noinline)) void fn_00496fc4(X86 *RECOMP_CTX c) {
    {   /* 00496fc4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00496fc5 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00496fc8 CALL 0x648b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x496fcdu);
        recomp_call(c, 0x648b50u);
    }
    c->eip = 0x496fc8u; recomp_jump(c, 0x496fcdu); return;
}
__attribute__((noinline)) void fn_00496fcd(X86 *RECOMP_CTX c) {
    c->eip = 0x496fcdu; recomp_jump(c, 0x496fdau); return;  /* 00496fcd JMP 0x496fda */
}
__attribute__((noinline)) void fn_00496fcf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51b0u);  /* 00496fcf MOV ECX,dword ptr [0xad51b0] */
    {   /* 00496fd5 CALL 0x43cd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x496fdau);
        recomp_call(c, 0x43cd30u);
    }
    c->eip = 0x496fd5u; recomp_jump(c, 0x496fdau); return;
}
__attribute__((noinline)) void fn_00496fda(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00496fda MOV EDI,EAX */
    {   /* 00496fdc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xad9778u);  /* 00496fde MOV EAX,dword ptr [0xad9778] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 00496fe3 MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_zf) { c->eip = 0x496fe7u; recomp_jump(c, 0x496fefu); return; }  /* 00496fe7 JE 0x496fef */
    c->eip = 0x496fe7u; recomp_jump(c, 0x496fe9u); return;
}
__attribute__((noinline)) void fn_00496fe9(X86 *RECOMP_CTX c) {
    {   /* 00496fe9 CMP EDI,EAX */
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
    if (c->eflags_zf) { c->eip = 0x496febu; recomp_jump(c, 0x497011u); return; }  /* 00496feb JE 0x497011 */
    c->eip = 0x496febu; recomp_jump(c, 0x496fedu); return;
}
__attribute__((noinline)) void fn_00496fed(X86 *RECOMP_CTX c) {
    c->eip = 0x496fedu; recomp_jump(c, 0x497004u); return;  /* 00496fed JMP 0x497004 */
}
__attribute__((noinline)) void fn_00496fef(X86 *RECOMP_CTX c) {
    {   /* 00496fef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x496ff1u; recomp_jump(c, 0x497011u); return; }  /* 00496ff1 JNE 0x497011 */
    c->eip = 0x496ff1u; recomp_jump(c, 0x496ff3u); return;
}
__attribute__((noinline)) void fn_00496ff3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51b0u);  /* 00496ff3 MOV ECX,dword ptr [0xad51b0] */
    {   /* 00496ff9 CALL 0x43cd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x496ffeu);
        recomp_call(c, 0x43cd30u);
    }
    c->eip = 0x496ff9u; recomp_jump(c, 0x496ffeu); return;
}
__attribute__((noinline)) void fn_00496ffe(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00496ffe MOV EDI,EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 00497000 MOV dword ptr [ESP + 0x10],EDI */
    c->eip = 0x497000u; recomp_jump(c, 0x497004u); return;
}
bool unit_00496e5d(X86* c, uint32_t va) {
    switch (va) {
    case 0x496e5d: fn_00496e5d(c); return true;
    case 0x496e72: fn_00496e72(c); return true;
    case 0x496e86: fn_00496e86(c); return true;
    case 0x496e97: fn_00496e97(c); return true;
    case 0x496e9e: fn_00496e9e(c); return true;
    case 0x496eaa: fn_00496eaa(c); return true;
    case 0x496ec0: fn_00496ec0(c); return true;
    case 0x496ecc: fn_00496ecc(c); return true;
    case 0x496ed5: fn_00496ed5(c); return true;
    case 0x496edc: fn_00496edc(c); return true;
    case 0x496ee9: fn_00496ee9(c); return true;
    case 0x496f08: fn_00496f08(c); return true;
    case 0x496f10: fn_00496f10(c); return true;
    case 0x496f23: fn_00496f23(c); return true;
    case 0x496f2f: fn_00496f2f(c); return true;
    case 0x496f3f: fn_00496f3f(c); return true;
    case 0x496f47: fn_00496f47(c); return true;
    case 0x496f50: fn_00496f50(c); return true;
    case 0x496f83: fn_00496f83(c); return true;
    case 0x496f8f: fn_00496f8f(c); return true;
    case 0x496f96: fn_00496f96(c); return true;
    case 0x496fa4: fn_00496fa4(c); return true;
    case 0x496faf: fn_00496faf(c); return true;
    case 0x496fbe: fn_00496fbe(c); return true;
    case 0x496fc4: fn_00496fc4(c); return true;
    case 0x496fcd: fn_00496fcd(c); return true;
    case 0x496fcf: fn_00496fcf(c); return true;
    case 0x496fda: fn_00496fda(c); return true;
    case 0x496fe9: fn_00496fe9(c); return true;
    case 0x496fed: fn_00496fed(c); return true;
    case 0x496fef: fn_00496fef(c); return true;
    case 0x496ff3: fn_00496ff3(c); return true;
    case 0x496ffe: fn_00496ffe(c); return true;
    default: return false;
    }
}
