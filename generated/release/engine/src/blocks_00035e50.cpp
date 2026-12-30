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
__attribute__((noinline)) void fn_00435e50(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 00435e50 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00435e54 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 00435e55 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00435e59 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 00435e5a LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 00435e5e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[5]);  /* 00435e5f MOV ECX,dword ptr [EBP] */
    {   /* 00435e62 CALL 0x6e0fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x435e67u);
        recomp_call(c, 0x6e0fb0u);
    }
    c->eip = 0x435e62u; recomp_jump(c, 0x435e67u); return;
}
__attribute__((noinline)) void fn_00435e67(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 00435e67 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 00435e6b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x435e6du; recomp_jump(c, 0x435e9du); return; }  /* 00435e6d JE 0x435e9d */
    c->eip = 0x435e6du; recomp_jump(c, 0x435e6fu); return;
}
__attribute__((noinline)) void fn_00435e6f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x4u))) & 0xffffu);  /* 00435e6f MOV AX,word ptr [ESI + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 00435e73 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 00435e77 MOVZX EAX,AX */
    {   /* 00435e7a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435e7b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435e7c PUSH 0x9f28c0 */
        uint32_t v_ = 0x9f28c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435e81 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x435e86u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x435e81u; recomp_jump(c, 0x435e86u); return;
}
__attribute__((noinline)) void fn_00435e86(X86 *RECOMP_CTX c) {
    {   /* 00435e86 ADD ESP,0xc */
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
    c->r[1] = c->r[6];  /* 00435e89 MOV ECX,ESI */
    {   /* 00435e8b CALL 0x432f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x435e90u);
        recomp_call(c, 0x432f40u);
    }
    c->eip = 0x435e8bu; recomp_jump(c, 0x435e90u); return;
}
__attribute__((noinline)) void fn_00435e90(X86 *RECOMP_CTX c) {
    {   /* 00435e90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435e91 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x435e96u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x435e91u; recomp_jump(c, 0x435e96u); return;
}
__attribute__((noinline)) void fn_00435e96(X86 *RECOMP_CTX c) {
    c->eip = 0x435e96u; recomp_jump(c, 0x435ea7u); return;  /* 00435e96 JMP 0x435ea7 */
}
__attribute__((noinline)) void fn_00435e98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[0] * 4u));  /* 00435e98 MOV EAX,dword ptr [ESI + EAX*0x4] */
    c->eip = 0x435e9bu; recomp_jump(c, 0x435e46u); return;  /* 00435e9b JMP 0x435e46 */
}
__attribute__((noinline)) void fn_00435e9d(X86 *RECOMP_CTX c) {
    {   /* 00435e9d PUSH 0x9f28b0 */
        uint32_t v_ = 0x9f28b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435ea2 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x435ea7u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x435ea2u; recomp_jump(c, 0x435ea7u); return;
}
__attribute__((noinline)) void fn_00435ea7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00435ea7 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00435eab ADD ESP,0x4 */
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
    {   /* 00435eae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x435eb0u; recomp_jump(c, 0x435e50u); return; }  /* 00435eb0 JNE 0x435e50 */
    c->eip = 0x435eb0u; recomp_jump(c, 0x435eb2u); return;
}
__attribute__((noinline)) void fn_00435eb2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 00435eb2 MOV ECX,dword ptr [EBP] */
    {   /* 00435eb5 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x435ebau);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x435eb5u; recomp_jump(c, 0x435ebau); return;
}
__attribute__((noinline)) void fn_00435eba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 00435eba MOV ECX,dword ptr [EBP + 0x4] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 00435ebd MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 00435ec0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00435ec2 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x435ec4u; recomp_jump(c, 0x435ee1u); return; }  /* 00435ec4 JBE 0x435ee1 */
    c->eip = 0x435ec4u; recomp_jump(c, 0x435ec6u); return;
}
__attribute__((noinline)) void fn_00435ec6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 00435ec6 MOV ESI,dword ptr [ECX + 0x8] */
    c->r[1] = c->r[6];  /* 00435ec9 MOV ECX,ESI */
    c->eip = 0x435ecbu; recomp_jump(c, 0x435ed0u); return;  /* 00435ecb JMP 0x435ed0 */
}
__attribute__((noinline)) void fn_00435ed0(X86 *RECOMP_CTX c) {
    {   /* 00435ed0 CMP dword ptr [ECX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x435ed3u; recomp_jump(c, 0x435ff4u); return; }  /* 00435ed3 JNE 0x435ff4 */
    c->eip = 0x435ed3u; recomp_jump(c, 0x435ed9u); return;
}
__attribute__((noinline)) void fn_00435ed9(X86 *RECOMP_CTX c) {
    {   /* 00435ed9 INC EAX */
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
    {   /* 00435eda ADD ECX,0x4 */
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
    {   /* 00435edd CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x435edfu; recomp_jump(c, 0x435ed0u); return; }  /* 00435edf JB 0x435ed0 */
    c->eip = 0x435edfu; recomp_jump(c, 0x435ee1u); return;
}
__attribute__((noinline)) void fn_00435ee1(X86 *RECOMP_CTX c) {
    {   /* 00435ee1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x435ee1u; recomp_jump(c, 0x435ee3u); return;
}
__attribute__((noinline)) void fn_00435ee3(X86 *RECOMP_CTX c) {
    {   /* 00435ee3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 00435ee5 MOV ESI,EAX */
    if (c->eflags_zf) { c->eip = 0x435ee7u; recomp_jump(c, 0x435f65u); return; }  /* 00435ee7 JE 0x435f65 */
    c->eip = 0x435ee7u; recomp_jump(c, 0x435ee9u); return;
}
__attribute__((noinline)) void fn_00435ee9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00435ee9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x435ee9u; recomp_jump(c, 0x435ef0u); return;
}
__attribute__((noinline)) void fn_00435ef0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00435ef0 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[3] = rd32((c->r[6] + 0x8u));  /* 00435ef3 MOV EBX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 00435ef6 MOV ESI,dword ptr [ESI] */
    {   /* 00435ef8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 00435efa MOV EDI,dword ptr [EBP + 0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00435efd MOV dword ptr [ESP + 0x14],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 00435f01 MOV dword ptr [ESP + 0x1c],EBX */
    if (!c->eflags_zf) { c->eip = 0x435f05u; recomp_jump(c, 0x435f30u); return; }  /* 00435f05 JNE 0x435f30 */
    c->eip = 0x435f05u; recomp_jump(c, 0x435f07u); return;
}
__attribute__((noinline)) void fn_00435f07(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00435f07 MOV EDX,dword ptr [EDI] */
    {   /* 00435f09 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00435f0a MOV ECX,EDI */
    {   /* 00435f0c CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x435f0fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x435f0cu; recomp_jump(c, 0x435f0fu); return;
}
__attribute__((noinline)) void fn_00435f0f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 00435f0f MOV EDX,dword ptr [EDI + 0x4] */
    {   /* 00435f12 INC EAX */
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
    {   /* 00435f13 CMP EAX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x435f15u; recomp_jump(c, 0x435f2eu); return; }  /* 00435f15 JAE 0x435f2e */
    c->eip = 0x435f15u; recomp_jump(c, 0x435f17u); return;
}
__attribute__((noinline)) void fn_00435f17(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 00435f17 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[1] = (c->r[1] + c->r[0] * 4u);  /* 00435f1a LEA ECX,dword ptr [ECX + EAX*0x4] */
    c->r[1] = c->r[1];  /* 00435f1d LEA ECX,dword ptr [ECX] */
    c->eip = 0x435f1du; recomp_jump(c, 0x435f20u); return;
}
__attribute__((noinline)) void fn_00435f20(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 00435f20 MOV ESI,dword ptr [ECX] */
    {   /* 00435f22 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x435f24u; recomp_jump(c, 0x435f30u); return; }  /* 00435f24 JNE 0x435f30 */
    c->eip = 0x435f24u; recomp_jump(c, 0x435f26u); return;
}
__attribute__((noinline)) void fn_00435f26(X86 *RECOMP_CTX c) {
    {   /* 00435f26 INC EAX */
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
    {   /* 00435f27 ADD ECX,0x4 */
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
    {   /* 00435f2a CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x435f2cu; recomp_jump(c, 0x435f20u); return; }  /* 00435f2c JB 0x435f20 */
    c->eip = 0x435f2cu; recomp_jump(c, 0x435f2eu); return;
}
__attribute__((noinline)) void fn_00435f2e(X86 *RECOMP_CTX c) {
    {   /* 00435f2e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x435f2eu; recomp_jump(c, 0x435f30u); return;
}
__attribute__((noinline)) void fn_00435f30(X86 *RECOMP_CTX c) {
    {   /* 00435f30 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x435f32u; recomp_jump(c, 0x435f61u); return; }  /* 00435f32 JE 0x435f61 */
    c->eip = 0x435f32u; recomp_jump(c, 0x435f34u); return;
}
__attribute__((noinline)) void fn_00435f34(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 00435f34 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 00435f37 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x435f39u; recomp_jump(c, 0x435f44u); return; }  /* 00435f39 JE 0x435f44 */
    c->eip = 0x435f39u; recomp_jump(c, 0x435f3bu); return;
}
__attribute__((noinline)) void fn_00435f3b(X86 *RECOMP_CTX c) {
    {   /* 00435f3b CALL 0x510290 */
        c->r[4] -= 4; wr32(c->r[4], 0x435f40u);
        recomp_call(c, 0x510290u);
    }
    c->eip = 0x435f3bu; recomp_jump(c, 0x435f40u); return;
}
__attribute__((noinline)) void fn_00435f40(X86 *RECOMP_CTX c) {
    {   /* 00435f40 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x435f42u; recomp_jump(c, 0x435f61u); return; }  /* 00435f42 JE 0x435f61 */
    c->eip = 0x435f42u; recomp_jump(c, 0x435f44u); return;
}
__attribute__((noinline)) void fn_00435f44(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00435f44 MOV ECX,EBX */
    {   /* 00435f46 CALL 0x4336e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x435f4bu);
        recomp_call(c, 0x4336e0u);
    }
    c->eip = 0x435f46u; recomp_jump(c, 0x435f4bu); return;
}
__attribute__((noinline)) void fn_00435f4b(X86 *RECOMP_CTX c) {
    {   /* 00435f4b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435f4c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x435f51u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x435f4cu; recomp_jump(c, 0x435f51u); return;
}
__attribute__((noinline)) void fn_00435f51(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00435f51 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 00435f55 MOV ECX,dword ptr [EBP + 0x4] */
    {   /* 00435f58 ADD ESP,0x4 */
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
    {   /* 00435f5b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435f5c CALL 0x6e2f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x435f61u);
        recomp_call(c, 0x6e2f60u);
    }
    c->eip = 0x435f5cu; recomp_jump(c, 0x435f61u); return;
}
__attribute__((noinline)) void fn_00435f61(X86 *RECOMP_CTX c) {
    {   /* 00435f61 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x435f63u; recomp_jump(c, 0x435ef0u); return; }  /* 00435f63 JNE 0x435ef0 */
    c->eip = 0x435f63u; recomp_jump(c, 0x435f65u); return;
}
__attribute__((noinline)) void fn_00435f65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 00435f65 MOV EAX,dword ptr [EBP + 0x4] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00435f68 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 00435f6b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x435f6du; recomp_jump(c, 0x43601eu); return; }  /* 00435f6d JE 0x43601e */
    c->eip = 0x435f6du; recomp_jump(c, 0x435f73u); return;
}
__attribute__((noinline)) void fn_00435f73(X86 *RECOMP_CTX c) {
    {   /* 00435f73 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435f74 PUSH 0x9f2888 */
        uint32_t v_ = 0x9f2888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435f79 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x435f7eu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x435f79u; recomp_jump(c, 0x435f7eu); return;
}
__attribute__((noinline)) void fn_00435f7e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x4u));  /* 00435f7e MOV EDX,dword ptr [EBP + 0x4] */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 00435f81 MOV ECX,dword ptr [EDX + 0x4] */
    {   /* 00435f84 ADD ESP,0x8 */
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
    {   /* 00435f87 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00435f89 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x435f8bu; recomp_jump(c, 0x435f9fu); return; }  /* 00435f8b JBE 0x435f9f */
    c->eip = 0x435f8bu; recomp_jump(c, 0x435f8du); return;
}
__attribute__((noinline)) void fn_00435f8d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[2] + 0x8u));  /* 00435f8d MOV ESI,dword ptr [EDX + 0x8] */
    c->r[2] = c->r[6];  /* 00435f90 MOV EDX,ESI */
    c->eip = 0x435f90u; recomp_jump(c, 0x435f92u); return;
}
__attribute__((noinline)) void fn_00435f92(X86 *RECOMP_CTX c) {
    {   /* 00435f92 CMP dword ptr [EDX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x435f95u; recomp_jump(c, 0x435ffcu); return; }  /* 00435f95 JNE 0x435ffc */
    c->eip = 0x435f95u; recomp_jump(c, 0x435f97u); return;
}
__attribute__((noinline)) void fn_00435f97(X86 *RECOMP_CTX c) {
    {   /* 00435f97 INC EAX */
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
    {   /* 00435f98 ADD EDX,0x4 */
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
    {   /* 00435f9b CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x435f9du; recomp_jump(c, 0x435f92u); return; }  /* 00435f9d JB 0x435f92 */
    c->eip = 0x435f9du; recomp_jump(c, 0x435f9fu); return;
}
__attribute__((noinline)) void fn_00435f9f(X86 *RECOMP_CTX c) {
    {   /* 00435f9f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x435f9fu; recomp_jump(c, 0x435fa1u); return;
}
__attribute__((noinline)) void fn_00435fa1(X86 *RECOMP_CTX c) {
    {   /* 00435fa1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00435fa3 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_zf) { c->eip = 0x435fa7u; recomp_jump(c, 0x436016u); return; }  /* 00435fa7 JE 0x436016 */
    c->eip = 0x435fa7u; recomp_jump(c, 0x435fa9u); return;
}
__attribute__((noinline)) void fn_00435fa9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00435fa9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x435fa9u; recomp_jump(c, 0x435fb0u); return;
}
__attribute__((noinline)) void fn_00435fb0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 00435fb0 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00435fb4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 00435fb5 MOV ECX,dword ptr [EBP + 0x4] */
    c->r[2] = (c->r[4] + 0x18u);  /* 00435fb8 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 00435fbc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 00435fbd LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 00435fc1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435fc2 CALL 0x6e0fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x435fc7u);
        recomp_call(c, 0x6e0fb0u);
    }
    c->eip = 0x435fc2u; recomp_jump(c, 0x435fc7u); return;
}
__attribute__((noinline)) void fn_00435fc7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 00435fc7 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 00435fcb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x435fcdu; recomp_jump(c, 0x436001u); return; }  /* 00435fcd JE 0x436001 */
    c->eip = 0x435fcdu; recomp_jump(c, 0x435fcfu); return;
}
__attribute__((noinline)) void fn_00435fcf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00435fcf MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00435fd3 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00435fd6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435fd7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435fd8 PUSH 0x9f28c0 */
        uint32_t v_ = 0x9f28c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00435fdd CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x435fe2u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x435fddu; recomp_jump(c, 0x435fe2u); return;
}
bool unit_00435e50(X86* c, uint32_t va) {
    switch (va) {
    case 0x435e50: fn_00435e50(c); return true;
    case 0x435e67: fn_00435e67(c); return true;
    case 0x435e6f: fn_00435e6f(c); return true;
    case 0x435e86: fn_00435e86(c); return true;
    case 0x435e90: fn_00435e90(c); return true;
    case 0x435e96: fn_00435e96(c); return true;
    case 0x435e98: fn_00435e98(c); return true;
    case 0x435e9d: fn_00435e9d(c); return true;
    case 0x435ea7: fn_00435ea7(c); return true;
    case 0x435eb2: fn_00435eb2(c); return true;
    case 0x435eba: fn_00435eba(c); return true;
    case 0x435ec6: fn_00435ec6(c); return true;
    case 0x435ed0: fn_00435ed0(c); return true;
    case 0x435ed9: fn_00435ed9(c); return true;
    case 0x435ee1: fn_00435ee1(c); return true;
    case 0x435ee3: fn_00435ee3(c); return true;
    case 0x435ee9: fn_00435ee9(c); return true;
    case 0x435ef0: fn_00435ef0(c); return true;
    case 0x435f07: fn_00435f07(c); return true;
    case 0x435f0f: fn_00435f0f(c); return true;
    case 0x435f17: fn_00435f17(c); return true;
    case 0x435f20: fn_00435f20(c); return true;
    case 0x435f26: fn_00435f26(c); return true;
    case 0x435f2e: fn_00435f2e(c); return true;
    case 0x435f30: fn_00435f30(c); return true;
    case 0x435f34: fn_00435f34(c); return true;
    case 0x435f3b: fn_00435f3b(c); return true;
    case 0x435f40: fn_00435f40(c); return true;
    case 0x435f44: fn_00435f44(c); return true;
    case 0x435f4b: fn_00435f4b(c); return true;
    case 0x435f51: fn_00435f51(c); return true;
    case 0x435f61: fn_00435f61(c); return true;
    case 0x435f65: fn_00435f65(c); return true;
    case 0x435f73: fn_00435f73(c); return true;
    case 0x435f7e: fn_00435f7e(c); return true;
    case 0x435f8d: fn_00435f8d(c); return true;
    case 0x435f92: fn_00435f92(c); return true;
    case 0x435f97: fn_00435f97(c); return true;
    case 0x435f9f: fn_00435f9f(c); return true;
    case 0x435fa1: fn_00435fa1(c); return true;
    case 0x435fa9: fn_00435fa9(c); return true;
    case 0x435fb0: fn_00435fb0(c); return true;
    case 0x435fc7: fn_00435fc7(c); return true;
    case 0x435fcf: fn_00435fcf(c); return true;
    default: return false;
    }
}
