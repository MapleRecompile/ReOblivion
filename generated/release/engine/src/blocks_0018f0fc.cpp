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
__attribute__((noinline)) void fn_0058f0fc(X86 *RECOMP_CTX c) {
    {   /* 0058f0fc FSTP float ptr [ESI + 0xdc] */
        wrf32((c->r[6] + 0xdcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0058f102 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 0058f105 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f10a CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f10fu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x58f10au; recomp_jump(c, 0x58f10fu); return;
}
__attribute__((noinline)) void fn_0058f10f(X86 *RECOMP_CTX c) {
    {   /* 0058f10f FSTP float ptr [ESI + 0xe0] */
        wrf32((c->r[6] + 0xe0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0058f115 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 0058f118 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f119 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f11e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f123u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58f11eu; recomp_jump(c, 0x58f123u); return;
}
__attribute__((noinline)) void fn_0058f123(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0058f123 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 0058f126 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f127 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f12c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f131u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58f12cu; recomp_jump(c, 0x58f131u); return;
}
__attribute__((noinline)) void fn_0058f131(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0058f131 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0058f134 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f139 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f13e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f143u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58f13eu; recomp_jump(c, 0x58f143u); return;
}
__attribute__((noinline)) void fn_0058f143(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0058f143 MOV dword ptr [ESP + 0x10],EBX */
    wr16((c->r[4] + 0x14u), (uint16_t)((uint16_t)c->r[3]));  /* 0058f147 MOV word ptr [ESP + 0x14],BX */
    wr16((c->r[4] + 0x16u), (uint16_t)((uint16_t)c->r[3]));  /* 0058f14c MOV word ptr [ESP + 0x16],BX */
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 0058f151 MOV ECX,dword ptr [ESI + 0x5c] */
    c->r[0] = rd32((c->r[1] * 4u + 0xadfb40u));  /* 0058f154 MOV EAX,dword ptr [ECX*0x4 + 0xadfb40] */
    {   /* 0058f15b CMP EAX,EBX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0058f15d MOV dword ptr [ESP + 0x34],EBX */
    if (c->eflags_zf) { c->eip = 0x58f161u; recomp_jump(c, 0x58f167u); return; }  /* 0058f161 JE 0x58f167 */
    c->eip = 0x58f161u; recomp_jump(c, 0x58f163u); return;
}
__attribute__((noinline)) void fn_0058f163(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0058f163 MOV EAX,dword ptr [EAX] */
    c->eip = 0x58f165u; recomp_jump(c, 0x58f169u); return;  /* 0058f165 JMP 0x58f169 */
}
__attribute__((noinline)) void fn_0058f167(X86 *RECOMP_CTX c) {
    {   /* 0058f167 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x58f167u; recomp_jump(c, 0x58f169u); return;
}
__attribute__((noinline)) void fn_0058f169(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 0058f169 LEA EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[1];  /* 0058f16d LEA ECX,dword ptr [ECX] */
    c->eip = 0x58f16du; recomp_jump(c, 0x58f170u); return;
}
__attribute__((noinline)) void fn_0058f170(X86 *RECOMP_CTX c) {
L_0058f170: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0058f170 MOV CL,byte ptr [EAX] */
    {   /* 0058f172 INC EAX */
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
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[1]));  /* 0058f173 MOV byte ptr [EDX],CL */
    {   /* 0058f175 INC EDX */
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
    {   /* 0058f176 CMP CL,BL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0058f170u); }  /* 0058f178 JNE 0x58f170 */
    c->eip = 0x58f178u; recomp_jump(c, 0x58f17au); return;
}
__attribute__((noinline)) void fn_0058f17a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadee98u);  /* 0058f17a MOV EDX,dword ptr [0xadee98] */
    c->r[7] = rd32(0xadf568u);  /* 0058f180 MOV EDI,dword ptr [0xadf568] */
    {   /* 0058f186 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0058f187 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0058f18b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f18c CALL 0x963d26 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f191u);
        recomp_call(c, 0x963d26u);
    }
    c->eip = 0x58f18cu; recomp_jump(c, 0x58f191u); return;
}
__attribute__((noinline)) void fn_0058f191(X86 *RECOMP_CTX c) {
    {   /* 0058f191 ADD ESP,0x4 */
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
    {   /* 0058f194 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f195 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0058f196 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0058f19a PUSH 0xa27d04 */
        uint32_t v_ = 0xa27d04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f19f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f1a0 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f1a5u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x58f1a0u; recomp_jump(c, 0x58f1a5u); return;
}
__attribute__((noinline)) void fn_0058f1a5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0058f1a5 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 0058f1a9 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 0058f1ac ADD ESP,0x14 */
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
    {   /* 0058f1af PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f1b0 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f1b5 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f1bau);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x58f1b5u; recomp_jump(c, 0x58f1bau); return;
}
__attribute__((noinline)) void fn_0058f1ba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0058f1ba MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 0058f1be PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[2]));  /* 0058f1bf MOV dword ptr [ESI + 0xd8],EDX */
    {   /* 0058f1c5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f1cau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x58f1c5u; recomp_jump(c, 0x58f1cau); return;
}
__attribute__((noinline)) void fn_0058f1ca(X86 *RECOMP_CTX c) {
    {   /* 0058f1ca ADD ESP,0x4 */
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
    {   /* 0058f1cd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0058f1ce POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x58f1ceu; recomp_jump(c, 0x58f1cfu); return;
}
__attribute__((noinline)) void fn_0058f1cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0058f1cf MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0058f1d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0058f1d4 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0058f1db MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0058f1df POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0058f1e0 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x58f1e5u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x58f1e0u; recomp_jump(c, 0x58f1e5u); return;
}
__attribute__((noinline)) void fn_0058f1e5(X86 *RECOMP_CTX c) {
    {   /* 0058f1e5 ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0058f1e8 RET 0x4 */
}
__attribute__((noinline)) void fn_0058f1f0(X86 *RECOMP_CTX c) {
    {   /* 0058f1f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f1f2 PUSH 0x982338 */
        uint32_t v_ = 0x982338u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0058f1f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0058f1fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0058f1fe MOV dword ptr FS:[0x0],ESP */
    {   /* 0058f205 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    c->r[0] = rd32(0xad3404u);  /* 0058f208 MOV EAX,dword ptr [0xad3404] */
    {   /* 0058f20d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f20e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0058f20f MOV ESI,ECX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0058f211 MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 0058f215 MOV EAX,dword ptr [ESI + 0xd8] */
    {   /* 0058f21b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058f21d CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x58f21fu; recomp_jump(c, 0x58f454u); return; }  /* 0058f21f JNE 0x58f454 */
    c->eip = 0x58f21fu; recomp_jump(c, 0x58f225u); return;
}
__attribute__((noinline)) void fn_0058f225(X86 *RECOMP_CTX c) {
    {   /* 0058f225 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x3cu));  /* 0058f226 MOV EBP,dword ptr [ESP + 0x3c] */
    {   /* 0058f22a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x3cu));  /* 0058f22b MOV EDI,dword ptr [ESP + 0x3c] */
    {   /* 0058f22f CMP EDI,EBX */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x58f231u; recomp_jump(c, 0x58f43du); return; }  /* 0058f231 JLE 0x58f43d */
    c->eip = 0x58f231u; recomp_jump(c, 0x58f237u); return;
}
__attribute__((noinline)) void fn_0058f237(X86 *RECOMP_CTX c) {
    {   /* 0058f237 CMP EDI,0xd */
        uint32_t a_ = c->r[7], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x58f23au; recomp_jump(c, 0x58f442u); return; }  /* 0058f23a JG 0x58f442 */
    c->eip = 0x58f23au; recomp_jump(c, 0x58f240u); return;
}
__attribute__((noinline)) void fn_0058f240(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0xffffffffu);  /* 0058f240 LEA EAX,dword ptr [EDI + -0x1] */
    {   /* 0058f243 CMP EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x58f246u; recomp_jump(c, 0x58f43du); return; }  /* 0058f246 JA 0x58f43d */
    c->eip = 0x58f246u; recomp_jump(c, 0x58f24cu); return;
}
__attribute__((noinline)) void fn_0058f24c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x58f48cu)));  /* 0058f24c MOVZX EAX,byte ptr [EAX + 0x58f48c] */
    {   /* 0058f253 JMP dword ptr [EAX*0x4 + 0x58f470] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x58f470u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0058f25a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0058f25a MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0058f25d PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f262 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f267u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x58f262u; recomp_jump(c, 0x58f267u); return;
}
__attribute__((noinline)) void fn_0058f267(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0058f267 FLD float ptr [0x9f5b50] */
    {   /* 0058f26d FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0058f26f FNSTSW AX */
    {   /* 0058f271 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x58f274u; recomp_jump(c, 0x58f28du); return; }  /* 0058f274 JP 0x58f28d */
    c->eip = 0x58f274u; recomp_jump(c, 0x58f276u); return;
}
__attribute__((noinline)) void fn_0058f276(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0058f276 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0058f279 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f27e PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f283 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f288u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58f283u; recomp_jump(c, 0x58f288u); return;
}
__attribute__((noinline)) void fn_0058f288(X86 *RECOMP_CTX c) {
    c->eip = 0x58f288u; recomp_jump(c, 0x58f43du); return;  /* 0058f288 JMP 0x58f43d */
}
__attribute__((noinline)) void fn_0058f28d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0058f28d MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0058f290 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f295 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f29au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x58f295u; recomp_jump(c, 0x58f29au); return;
}
__attribute__((noinline)) void fn_0058f29a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 0058f29a MOV ECX,dword ptr [0xad51a8] */
    {   /* 0058f2a0 FMUL float ptr [0xa27d10] */
        double v_ = (double)rdf32(0xa27d10u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0058f2a6 FADD float ptr [0xa15c18] */
        double v_ = (double)rdf32(0xa15c18u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0058f2ac FSTP float ptr [0xae484c] */
        wrf32(0xae484cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[1] + 0x1cu));  /* 0058f2b2 MOV ECX,dword ptr [ECX + 0x1c] */
    {   /* 0058f2b5 CALL 0x403f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f2bau);
        recomp_call(c, 0x403f70u);
    }
    c->eip = 0x58f2b5u; recomp_jump(c, 0x58f2bau); return;
}
__attribute__((noinline)) void fn_0058f2ba(X86 *RECOMP_CTX c) {
    {   /* 0058f2ba CALL 0x58e680 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f2bfu);
        recomp_call(c, 0x58e680u);
    }
    c->eip = 0x58f2bau; recomp_jump(c, 0x58f2bfu); return;
}
__attribute__((noinline)) void fn_0058f2bf(X86 *RECOMP_CTX c) {
    {   /* 0058f2bf CALL 0x5aedb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f2c4u);
        recomp_call(c, 0x5aedb0u);
    }
    c->eip = 0x58f2bfu; recomp_jump(c, 0x58f2c4u); return;
}
__attribute__((noinline)) void fn_0058f2c4(X86 *RECOMP_CTX c) {
    c->eip = 0x58f2c4u; recomp_jump(c, 0x58f43du); return;  /* 0058f2c4 JMP 0x58f43d */
}
__attribute__((noinline)) void fn_0058f2c9(X86 *RECOMP_CTX c) {
    {   /* 0058f2c9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f2cb CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f2d0u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x58f2cbu; recomp_jump(c, 0x58f2d0u); return;
}
__attribute__((noinline)) void fn_0058f2d0(X86 *RECOMP_CTX c) {
    {   /* 0058f2d0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0058f2d3 MOV dword ptr [ESP + 0x10],EBX */
    wr16((c->r[4] + 0x14u), (uint16_t)((uint16_t)c->r[3]));  /* 0058f2d7 MOV word ptr [ESP + 0x14],BX */
    wr16((c->r[4] + 0x16u), (uint16_t)((uint16_t)c->r[3]));  /* 0058f2dc MOV word ptr [ESP + 0x16],BX */
    c->r[2] = rd32((c->r[6] + 0x5cu));  /* 0058f2e1 MOV EDX,dword ptr [ESI + 0x5c] */
    c->r[0] = rd32((c->r[2] * 4u + 0xadfb40u));  /* 0058f2e4 MOV EAX,dword ptr [EDX*0x4 + 0xadfb40] */
    {   /* 0058f2eb CMP EAX,EBX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0058f2ed MOV dword ptr [ESP + 0x34],EBX */
    if (c->eflags_zf) { c->eip = 0x58f2f1u; recomp_jump(c, 0x58f2f7u); return; }  /* 0058f2f1 JE 0x58f2f7 */
    c->eip = 0x58f2f1u; recomp_jump(c, 0x58f2f3u); return;
}
__attribute__((noinline)) void fn_0058f2f3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0058f2f3 MOV ECX,dword ptr [EAX] */
    c->eip = 0x58f2f5u; recomp_jump(c, 0x58f2f9u); return;  /* 0058f2f5 JMP 0x58f2f9 */
}
__attribute__((noinline)) void fn_0058f2f7(X86 *RECOMP_CTX c) {
    {   /* 0058f2f7 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x58f2f7u; recomp_jump(c, 0x58f2f9u); return;
}
__attribute__((noinline)) void fn_0058f2f9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 0058f2f9 LEA EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[1];  /* 0058f2fd LEA ECX,dword ptr [ECX] */
    c->eip = 0x58f2fdu; recomp_jump(c, 0x58f300u); return;
}
__attribute__((noinline)) void fn_0058f300(X86 *RECOMP_CTX c) {
L_0058f300: ;
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0058f300 MOV AL,byte ptr [ECX] */
    {   /* 0058f302 INC ECX */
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
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[0]));  /* 0058f303 MOV byte ptr [EDX],AL */
    {   /* 0058f305 INC EDX */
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
    {   /* 0058f306 CMP AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0058f300u); }  /* 0058f308 JNE 0x58f300 */
    c->eip = 0x58f308u; recomp_jump(c, 0x58f30au); return;
}
__attribute__((noinline)) void fn_0058f30a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 0058f30a LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0058f30e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f30f CALL 0x963d26 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f314u);
        recomp_call(c, 0x963d26u);
    }
    c->eip = 0x58f30fu; recomp_jump(c, 0x58f314u); return;
}
__attribute__((noinline)) void fn_0058f314(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf240u);  /* 0058f314 MOV ECX,dword ptr [0xadf240] */
    c->r[0] = rd32(0xadf8b0u);  /* 0058f31a MOV EAX,dword ptr [0xadf8b0] */
    {   /* 0058f31f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0058f320 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0058f324 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f325 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0058f326 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0058f32a PUSH 0xa27af0 */
        uint32_t v_ = 0xa27af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f32f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f330 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f335u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x58f330u; recomp_jump(c, 0x58f335u); return;
}
__attribute__((noinline)) void fn_0058f335(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf0c0u);  /* 0058f335 MOV EDX,dword ptr [0xadf0c0] */
    c->r[0] = rd32(0xadf130u);  /* 0058f33b MOV EAX,dword ptr [0xadf130] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0058f340 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0058f344 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f345 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f346 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f347 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f349 PUSH 0x58e560 */
        uint32_t v_ = 0x58e560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f34e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f34f CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f354u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x58f34fu; recomp_jump(c, 0x58f354u); return;
}
__attribute__((noinline)) void fn_0058f354(X86 *RECOMP_CTX c) {
    {   /* 0058f354 ADD ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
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
    c->r[1] = (c->r[4] + 0x10u);  /* 0058f357 LEA ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 0058f35b MOV dword ptr [ESP + 0x34],0xffffffff */
    {   /* 0058f363 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f368u);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x58f363u; recomp_jump(c, 0x58f368u); return;
}
__attribute__((noinline)) void fn_0058f368(X86 *RECOMP_CTX c) {
    c->eip = 0x58f368u; recomp_jump(c, 0x58f43du); return;  /* 0058f368 JMP 0x58f43d */
}
__attribute__((noinline)) void fn_0058f36d(X86 *RECOMP_CTX c) {
    {   /* 0058f36d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f36f CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f374u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x58f36fu; recomp_jump(c, 0x58f374u); return;
}
__attribute__((noinline)) void fn_0058f374(X86 *RECOMP_CTX c) {
    {   /* 0058f374 ADD ESP,0x4 */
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
    {   /* 0058f377 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0058f378 MOV ECX,ESI */
    {   /* 0058f37a CALL 0x58e380 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f37fu);
        recomp_call(c, 0x58e380u);
    }
    c->eip = 0x58f37au; recomp_jump(c, 0x58f37fu); return;
}
__attribute__((noinline)) void fn_0058f37f(X86 *RECOMP_CTX c) {
    {   /* 0058f37f CMP EAX,0xb */
        uint32_t a_ = c->r[0], b_ = 0xbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0058f382 MOV ECX,ESI */
    if (!c->eflags_zf) { c->eip = 0x58f384u; recomp_jump(c, 0x58f38du); return; }  /* 0058f384 JNE 0x58f38d */
    c->eip = 0x58f384u; recomp_jump(c, 0x58f386u); return;
}
__attribute__((noinline)) void fn_0058f386(X86 *RECOMP_CTX c) {
    {   /* 0058f386 CALL 0x58e620 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f38bu);
        recomp_call(c, 0x58e620u);
    }
    c->eip = 0x58f386u; recomp_jump(c, 0x58f38bu); return;
}
__attribute__((noinline)) void fn_0058f38b(X86 *RECOMP_CTX c) {
    c->eip = 0x58f38bu; recomp_jump(c, 0x58f392u); return;  /* 0058f38b JMP 0x58f392 */
}
__attribute__((noinline)) void fn_0058f38d(X86 *RECOMP_CTX c) {
    {   /* 0058f38d CALL 0x58e5c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f392u);
        recomp_call(c, 0x58e5c0u);
    }
    c->eip = 0x58f38du; recomp_jump(c, 0x58f392u); return;
}
__attribute__((noinline)) void fn_0058f392(X86 *RECOMP_CTX c) {
    {   /* 0058f392 CMP AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f394u; recomp_jump(c, 0x58f2bau); return; }  /* 0058f394 JE 0x58f2ba */
    c->eip = 0x58f394u; recomp_jump(c, 0x58f39au); return;
}
__attribute__((noinline)) void fn_0058f39a(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0xd4u), (uint8_t)(0x1u));  /* 0058f39a MOV byte ptr [ESI + 0xd4],0x1 */
    c->eip = 0x58f3a1u; recomp_jump(c, 0x58f43du); return;  /* 0058f3a1 JMP 0x58f43d */
}
__attribute__((noinline)) void fn_0058f3a6(X86 *RECOMP_CTX c) {
    {   /* 0058f3a6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f3a8 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f3adu);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x58f3a8u; recomp_jump(c, 0x58f3adu); return;
}
__attribute__((noinline)) void fn_0058f3ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0058f3ad MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0058f3b0 ADD ESP,0x4 */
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
    {   /* 0058f3b3 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f3b8 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f3bd CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f3c2u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58f3bdu; recomp_jump(c, 0x58f3c2u); return;
}
__attribute__((noinline)) void fn_0058f3c2(X86 *RECOMP_CTX c) {
    c->eip = 0x58f3c2u; recomp_jump(c, 0x58f43du); return;  /* 0058f3c2 JMP 0x58f43d */
}
__attribute__((noinline)) void fn_0058f3c4(X86 *RECOMP_CTX c) {
    {   /* 0058f3c4 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f3c6 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f3cbu);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x58f3c6u; recomp_jump(c, 0x58f3cbu); return;
}
__attribute__((noinline)) void fn_0058f3cb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae477cu);  /* 0058f3cb MOV ECX,dword ptr [0xae477c] */
    c->r[0] = rd32(0xae47d0u);  /* 0058f3d1 MOV EAX,dword ptr [0xae47d0] */
    {   /* 0058f3d6 XOR EAX,ECX */
        uint32_t r_ = (c->r[0] ^ c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058f3d8 XOR ECX,EAX */
        uint32_t r_ = (c->r[1] ^ c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058f3da XOR EAX,ECX */
        uint32_t r_ = (c->r[0] ^ c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae47d0u, (uint32_t)(c->r[0]));  /* 0058f3dc MOV dword ptr [0xae47d0],EAX */
    c->r[0] = rd32(0xae47fcu);  /* 0058f3e1 MOV EAX,dword ptr [0xae47fc] */
    wr32(0xae477cu, (uint32_t)(c->r[1]));  /* 0058f3e6 MOV dword ptr [0xae477c],ECX */
    c->r[1] = rd32(0xae483cu);  /* 0058f3ec MOV ECX,dword ptr [0xae483c] */
    {   /* 0058f3f2 XOR EAX,ECX */
        uint32_t r_ = (c->r[0] ^ c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058f3f4 XOR ECX,EAX */
        uint32_t r_ = (c->r[1] ^ c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058f3f6 ADD ESP,0x4 */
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
    {   /* 0058f3f9 XOR EAX,ECX */
        uint32_t r_ = (c->r[0] ^ c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae483cu, (uint32_t)(c->r[1]));  /* 0058f3fb MOV dword ptr [0xae483c],ECX */
    wr32(0xae47fcu, (uint32_t)(c->r[0]));  /* 0058f401 MOV dword ptr [0xae47fc],EAX */
    wr8((c->r[6] + 0xd4u), (uint8_t)(0x1u));  /* 0058f406 MOV byte ptr [ESI + 0xd4],0x1 */
    c->eip = 0x58f40du; recomp_jump(c, 0x58f43du); return;  /* 0058f40d JMP 0x58f43d */
}
__attribute__((noinline)) void fn_0058f40f(X86 *RECOMP_CTX c) {
    {   /* 0058f40f PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f411 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f416u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x58f411u; recomp_jump(c, 0x58f416u); return;
}
__attribute__((noinline)) void fn_0058f416(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xae4844u)) & 0xffu);  /* 0058f416 MOV DL,byte ptr [0xae4844] */
    {   /* 0058f41c ADD ESP,0x4 */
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
    {   /* 0058f41f CMP DL,BL */
        uint32_t a_ = (uint8_t)c->r[2], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0058f421 SETE DL */
    c->r[1] = 0xae4844u;  /* 0058f424 MOV ECX,0xae4844 */
    wr8(0xae4844u, (uint8_t)((uint8_t)c->r[2]));  /* 0058f429 MOV byte ptr [0xae4844],DL */
    {   /* 0058f42f CALL 0x4045b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f434u);
        recomp_call(c, 0x4045b0u);
    }
    c->eip = 0x58f42fu; recomp_jump(c, 0x58f434u); return;
}
__attribute__((noinline)) void fn_0058f434(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0058f434 MOV ECX,ESI */
    {   /* 0058f436 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f437 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f438 CALL 0x58e2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f43du);
        recomp_call(c, 0x58e2e0u);
    }
    c->eip = 0x58f438u; recomp_jump(c, 0x58f43du); return;
}
__attribute__((noinline)) void fn_0058f43d(X86 *RECOMP_CTX c) {
    {   /* 0058f43d CMP EDI,0xd */
        uint32_t a_ = c->r[7], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x58f440u; recomp_jump(c, 0x58f452u); return; }  /* 0058f440 JLE 0x58f452 */
    c->eip = 0x58f440u; recomp_jump(c, 0x58f442u); return;
}
__attribute__((noinline)) void fn_0058f442(X86 *RECOMP_CTX c) {
    {   /* 0058f442 CMP byte ptr [ESI + 0xe4],BL */
        uint32_t ad_ = (c->r[6] + 0xe4u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58f448u; recomp_jump(c, 0x58f452u); return; }  /* 0058f448 JNE 0x58f452 */
    c->eip = 0x58f448u; recomp_jump(c, 0x58f44au); return;
}
__attribute__((noinline)) void fn_0058f44a(X86 *RECOMP_CTX c) {
    {   /* 0058f44a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0058f44b MOV ECX,ESI */
    {   /* 0058f44d CALL 0x58f030 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f452u);
        recomp_call(c, 0x58f030u);
    }
    c->eip = 0x58f44du; recomp_jump(c, 0x58f452u); return;
}
__attribute__((noinline)) void fn_0058f452(X86 *RECOMP_CTX c) {
    {   /* 0058f452 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0058f453 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x58f453u; recomp_jump(c, 0x58f454u); return;
}
__attribute__((noinline)) void fn_0058f454(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0058f454 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0058f458 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0058f459 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0058f460 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0058f464 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0058f465 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x58f46au);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x58f465u; recomp_jump(c, 0x58f46au); return;
}
__attribute__((noinline)) void fn_0058f46a(X86 *RECOMP_CTX c) {
    {   /* 0058f46a ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0058f46d RET 0x8 */
}
__attribute__((noinline)) void fn_0058f4a0(X86 *RECOMP_CTX c) {
    {   /* 0058f4a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0058f4a1 MOV ESI,ECX */
    {   /* 0058f4a3 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f4a8u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x58f4a3u; recomp_jump(c, 0x58f4a8u); return;
}
__attribute__((noinline)) void fn_0058f4a8(X86 *RECOMP_CTX c) {
    {   /* 0058f4a8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa27d24u));  /* 0058f4aa MOV dword ptr [ESI],0xa27d24 */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 0058f4b0 MOV dword ptr [ESI + 0x4c],EAX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[0]));  /* 0058f4b3 MOV dword ptr [ESI + 0x50],EAX */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[0]));  /* 0058f4b6 MOV dword ptr [ESI + 0x54],EAX */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[0]));  /* 0058f4b9 MOV dword ptr [ESI + 0x58],EAX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 0058f4bc MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0058f4bf MOV dword ptr [ESI + 0x30],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 0058f4c2 MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0058f4c5 MOV dword ptr [ESI + 0x38],EAX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 0058f4c8 MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[0]));  /* 0058f4cb MOV dword ptr [ESI + 0x44],EAX */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 0058f4ce MOV dword ptr [ESI + 0x48],EAX */
    c->r[1] = 0x1u;  /* 0058f4d1 MOV ECX,0x1 */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[1]));  /* 0058f4d6 MOV dword ptr [ESI + 0x3c],ECX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[1]));  /* 0058f4d9 MOV dword ptr [ESI + 0x40],ECX */
    c->r[0] = rd32(0xacf830u);  /* 0058f4dc MOV EAX,dword ptr [0xacf830] */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 0058f4e1 MOV dword ptr [ESI + 0x4c],EAX */
    c->r[2] = rd32(0xacf834u);  /* 0058f4e4 MOV EDX,dword ptr [0xacf834] */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[2]));  /* 0058f4ea MOV dword ptr [ESI + 0x50],EDX */
    c->r[0] = rd32(0xacf838u);  /* 0058f4ed MOV EAX,dword ptr [0xacf838] */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[0]));  /* 0058f4f2 MOV dword ptr [ESI + 0x54],EAX */
    c->r[2] = rd32(0xacf83cu);  /* 0058f4f5 MOV EDX,dword ptr [0xacf83c] */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[2]));  /* 0058f4fb MOV dword ptr [ESI + 0x58],EDX */
    c->r[0] = c->r[6];  /* 0058f4fe MOV EAX,ESI */
    wr8(0xae27ccu, (uint8_t)((uint8_t)c->r[1]));  /* 0058f500 MOV byte ptr [0xae27cc],CL */
    {   /* 0058f506 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0058f507 RET */
}
__attribute__((noinline)) void fn_0058f510(X86 *RECOMP_CTX c) {
    c->r[0] = 0x417u;  /* 0058f510 MOV EAX,0x417 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0058f515 RET */
}
__attribute__((noinline)) void fn_0058f520(X86 *RECOMP_CTX c) {
    {   /* 0058f520 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f522 PUSH 0x982358 */
        uint32_t v_ = 0x982358u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0058f527 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0058f52d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0058f52e MOV dword ptr FS:[0x0],ESP */
    {   /* 0058f535 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f536 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0058f537 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0058f539 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa27d24u));  /* 0058f53d MOV dword ptr [ESI],0xa27d24 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae27ccu)) & 0xffu);  /* 0058f543 MOV AL,byte ptr [0xae27cc] */
    {   /* 0058f548 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0058f54a MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x58f552u; recomp_jump(c, 0x58f58eu); return; }  /* 0058f552 JE 0x58f58e */
    c->eip = 0x58f552u; recomp_jump(c, 0x58f554u); return;
}
__attribute__((noinline)) void fn_0058f554(X86 *RECOMP_CTX c) {
    {   /* 0058f554 PUSH 0x414 */
        uint32_t v_ = 0x414u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f559 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f55eu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x58f559u; recomp_jump(c, 0x58f55eu); return;
}
__attribute__((noinline)) void fn_0058f55e(X86 *RECOMP_CTX c) {
    {   /* 0058f55e ADD ESP,0x4 */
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
    {   /* 0058f561 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f563u; recomp_jump(c, 0x58f58eu); return; }  /* 0058f563 JE 0x58f58e */
    c->eip = 0x58f563u; recomp_jump(c, 0x58f565u); return;
}
__attribute__((noinline)) void fn_0058f565(X86 *RECOMP_CTX c) {
    {   /* 0058f565 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f567 PUSH 0xabf47c */
        uint32_t v_ = 0xabf47cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f56c PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f571 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0058f573 MOV ECX,EAX */
    {   /* 0058f575 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f57au);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x58f575u; recomp_jump(c, 0x58f57au); return;
}
__attribute__((noinline)) void fn_0058f57a(X86 *RECOMP_CTX c) {
    {   /* 0058f57a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f57b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x58f580u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x58f57bu; recomp_jump(c, 0x58f580u); return;
}
__attribute__((noinline)) void fn_0058f580(X86 *RECOMP_CTX c) {
    {   /* 0058f580 ADD ESP,0x14 */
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
    {   /* 0058f583 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f585u; recomp_jump(c, 0x58f58eu); return; }  /* 0058f585 JE 0x58f58e */
    c->eip = 0x58f585u; recomp_jump(c, 0x58f587u); return;
}
__attribute__((noinline)) void fn_0058f587(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0058f587 MOV ECX,EAX */
    {   /* 0058f589 CALL 0x5a7630 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f58eu);
        recomp_call(c, 0x5a7630u);
    }
    c->eip = 0x58f589u; recomp_jump(c, 0x58f58eu); return;
}
__attribute__((noinline)) void fn_0058f58e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0058f58e MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 0058f590 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0058f598 CALL 0x578930 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f59du);
        recomp_call(c, 0x578930u);
    }
    c->eip = 0x58f598u; recomp_jump(c, 0x58f59du); return;
}
__attribute__((noinline)) void fn_0058f59d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0058f59d MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0058f5a1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0058f5a2 MOV dword ptr FS:[0x0],ECX */
    {   /* 0058f5a9 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0058f5ac RET */
}
__attribute__((noinline)) void fn_0058f5b0(X86 *RECOMP_CTX c) {
    {   /* 0058f5b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f5b1 PUSH 0x417 */
        uint32_t v_ = 0x417u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f5b6 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f5bbu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x58f5b6u; recomp_jump(c, 0x58f5bbu); return;
}
__attribute__((noinline)) void fn_0058f5bb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0058f5bb MOV ESI,EAX */
    {   /* 0058f5bd ADD ESP,0x4 */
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
    {   /* 0058f5c0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f5c2u; recomp_jump(c, 0x58f623u); return; }  /* 0058f5c2 JE 0x58f623 */
    c->eip = 0x58f5c2u; recomp_jump(c, 0x58f5c4u); return;
}
__attribute__((noinline)) void fn_0058f5c4(X86 *RECOMP_CTX c) {
    {   /* 0058f5c4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0058f5c5 MOV ECX,ESI */
    {   /* 0058f5c7 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f5ccu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x58f5c7u; recomp_jump(c, 0x58f5ccu); return;
}
__attribute__((noinline)) void fn_0058f5cc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0058f5cc MOV EDI,EAX */
    {   /* 0058f5ce TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f5d0u; recomp_jump(c, 0x58f622u); return; }  /* 0058f5d0 JE 0x58f622 */
    c->eip = 0x58f5d0u; recomp_jump(c, 0x58f5d2u); return;
}
__attribute__((noinline)) void fn_0058f5d2(X86 *RECOMP_CTX c) {
    {   /* 0058f5d2 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f5d7 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0058f5dc MOV ECX,ESI */
    {   /* 0058f5de CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f5e3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x58f5deu; recomp_jump(c, 0x58f5e3u); return;
}
__attribute__((noinline)) void fn_0058f5e3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0058f5e3 MOV ECX,EDI */
    {   /* 0058f5e5 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f5eau);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x58f5e5u; recomp_jump(c, 0x58f5eau); return;
}
__attribute__((noinline)) void fn_0058f5ea(X86 *RECOMP_CTX c) {
    {   /* 0058f5ea PUSH 0x414 */
        uint32_t v_ = 0x414u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f5ef CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f5f4u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x58f5efu; recomp_jump(c, 0x58f5f4u); return;
}
__attribute__((noinline)) void fn_0058f5f4(X86 *RECOMP_CTX c) {
    {   /* 0058f5f4 ADD ESP,0x4 */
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
    {   /* 0058f5f7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f5f9 PUSH 0xabf47c */
        uint32_t v_ = 0xabf47cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f5fe PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f603 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0058f605 MOV ECX,EAX */
    {   /* 0058f607 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f60cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x58f607u; recomp_jump(c, 0x58f60cu); return;
}
__attribute__((noinline)) void fn_0058f60c(X86 *RECOMP_CTX c) {
    {   /* 0058f60c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f60d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x58f612u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x58f60du; recomp_jump(c, 0x58f612u); return;
}
__attribute__((noinline)) void fn_0058f612(X86 *RECOMP_CTX c) {
    {   /* 0058f612 ADD ESP,0x14 */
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
    {   /* 0058f615 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f617u; recomp_jump(c, 0x58f622u); return; }  /* 0058f617 JE 0x58f622 */
    c->eip = 0x58f617u; recomp_jump(c, 0x58f619u); return;
}
__attribute__((noinline)) void fn_0058f619(X86 *RECOMP_CTX c) {
    {   /* 0058f619 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = c->r[0];  /* 0058f61a MOV ECX,EAX */
    {   /* 0058f61c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x58f61du; recomp_jump(c, 0x5a7630u); return;  /* 0058f61d JMP 0x5a7630 */
}
__attribute__((noinline)) void fn_0058f622(X86 *RECOMP_CTX c) {
    {   /* 0058f622 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x58f622u; recomp_jump(c, 0x58f623u); return;
}
__attribute__((noinline)) void fn_0058f623(X86 *RECOMP_CTX c) {
    {   /* 0058f623 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0058f624 RET */
}
__attribute__((noinline)) void fn_0058f630(X86 *RECOMP_CTX c) {
    {   /* 0058f630 CMP dword ptr [ESP + 0x4],0x1 */
        uint32_t ad_ = (c->r[4] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x58f635u; recomp_jump(c, 0x58f63eu); return; }  /* 0058f635 JNE 0x58f63e */
    c->eip = 0x58f635u; recomp_jump(c, 0x58f637u); return;
}
__attribute__((noinline)) void fn_0058f637(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0058f637 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 0058f63b MOV dword ptr [ECX + 0x28],EAX */
    c->eip = 0x58f63bu; recomp_jump(c, 0x58f63eu); return;
}
__attribute__((noinline)) void fn_0058f63e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0058f63e RET 0x8 */
}
__attribute__((noinline)) void fn_0058f650(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 0058f650 MOV EAX,dword ptr [0xad51a8] */
    {   /* 0058f655 SUB ESP,0xc */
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
    {   /* 0058f658 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f659 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x1cu));  /* 0058f65a MOV EDI,dword ptr [EAX + 0x1c] */
    {   /* 0058f65d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0058f65f MOV ESI,ECX */
    {   /* 0058f661 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058f663 MOV ECX,EDI */
    {   /* 0058f665 CALL 0x4031a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f66au);
        recomp_call(c, 0x4031a0u);
    }
    c->eip = 0x58f665u; recomp_jump(c, 0x58f66au); return;
}
__attribute__((noinline)) void fn_0058f66a(X86 *RECOMP_CTX c) {
    {   /* 0058f66a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58f66cu; recomp_jump(c, 0x58f68bu); return; }  /* 0058f66c JNE 0x58f68b */
    c->eip = 0x58f66cu; recomp_jump(c, 0x58f66eu); return;
}
__attribute__((noinline)) void fn_0058f66e(X86 *RECOMP_CTX c) {
    {   /* 0058f66e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f670 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058f672 MOV ECX,EDI */
    {   /* 0058f674 CALL 0x4034d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f679u);
        recomp_call(c, 0x4034d0u);
    }
    c->eip = 0x58f674u; recomp_jump(c, 0x58f679u); return;
}
__attribute__((noinline)) void fn_0058f679(X86 *RECOMP_CTX c) {
    {   /* 0058f679 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58f67bu; recomp_jump(c, 0x58f68bu); return; }  /* 0058f67b JNE 0x58f68b */
    c->eip = 0x58f67bu; recomp_jump(c, 0x58f67du); return;
}
__attribute__((noinline)) void fn_0058f67d(X86 *RECOMP_CTX c) {
    {   /* 0058f67d PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058f67f MOV ECX,EDI */
    {   /* 0058f681 CALL 0x758ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f686u);
        recomp_call(c, 0x758ec0u);
    }
    c->eip = 0x58f681u; recomp_jump(c, 0x58f686u); return;
}
__attribute__((noinline)) void fn_0058f686(X86 *RECOMP_CTX c) {
    {   /* 0058f686 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x58f689u; recomp_jump(c, 0x58f690u); return; }  /* 0058f689 JNE 0x58f690 */
    c->eip = 0x58f689u; recomp_jump(c, 0x58f68bu); return;
}
__attribute__((noinline)) void fn_0058f68b(X86 *RECOMP_CTX c) {
    {   /* 0058f68b CALL 0x58f5b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f690u);
        recomp_call(c, 0x58f5b0u);
    }
    c->eip = 0x58f68bu; recomp_jump(c, 0x58f690u); return;
}
__attribute__((noinline)) void fn_0058f690(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0058f690 MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 0058f693 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f695u; recomp_jump(c, 0x58f6f6u); return; }  /* 0058f695 JE 0x58f6f6 */
    c->eip = 0x58f695u; recomp_jump(c, 0x58f697u); return;
}
__attribute__((noinline)) void fn_0058f697(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae2808u));  /* 0058f697 FLD float ptr [0xae2808] */
    {   /* 0058f69d ADD EAX,0x13c */
        uint32_t a_ = c->r[0], b_ = 0x13cu;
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
    {   /* 0058f6a2 FMUL float ptr [0xad7ee4] */
        double v_ = (double)rdf32(0xad7ee4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[7] = c->r[0];  /* 0058f6a8 MOV EDI,EAX */
    c->r[1] = rd32(c->r[7]);  /* 0058f6aa MOV ECX,dword ptr [EDI] */
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0058f6ac MOV EDX,dword ptr [EDI + 0x4] */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0058f6af MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0058f6b2 MOV dword ptr [ESP + 0x10],EDI */
    {   /* 0058f6b6 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0058f6ba MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0058f6bc MOV dword ptr [EAX + 0x4],EDX */
    {   /* 0058f6bf FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0058f6c3 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0058f6c7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0058f6c9 MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0058f6cc MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 0058f6cf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f6d1 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f6d6u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x58f6d1u; recomp_jump(c, 0x58f6d6u); return;
}
__attribute__((noinline)) void fn_0058f6d6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x2cu));  /* 0058f6d6 MOV EDX,dword ptr [ESI + 0x2c] */
    fpush(c, (double)rdf32((c->r[2] + 0x114u)));  /* 0058f6d9 FLD float ptr [EDX + 0x114] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0058f6df FADD ST0,ST0 */
    {   /* 0058f6e1 FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0058f6e5 FNSTSW AX */
    {   /* 0058f6e7 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x58f6eau; recomp_jump(c, 0x58f6f6u); return; }  /* 0058f6ea JP 0x58f6f6 */
    c->eip = 0x58f6eau; recomp_jump(c, 0x58f6ecu); return;
}
__attribute__((noinline)) void fn_0058f6ec(X86 *RECOMP_CTX c) {
    {   /* 0058f6ec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0058f6ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0058f6ee ADD ESP,0xc */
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
    c->eip = 0x58f6f1u; recomp_jump(c, 0x58f5b0u); return;  /* 0058f6f1 JMP 0x58f5b0 */
}
__attribute__((noinline)) void fn_0058f6f6(X86 *RECOMP_CTX c) {
    {   /* 0058f6f6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0058f6f7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0058f6f8 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0058f6fb RET */
}
__attribute__((noinline)) void fn_0058f700(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0058f700 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0058f704 CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x58f707u; recomp_jump(c, 0x58f73cu); return; }  /* 0058f707 JE 0x58f73c */
    c->eip = 0x58f707u; recomp_jump(c, 0x58f709u); return;
}
__attribute__((noinline)) void fn_0058f709(X86 *RECOMP_CTX c) {
    {   /* 0058f709 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f70bu; recomp_jump(c, 0x58f73cu); return; }  /* 0058f70b JE 0x58f73c */
    c->eip = 0x58f70bu; recomp_jump(c, 0x58f70du); return;
}
__attribute__((noinline)) void fn_0058f70d(X86 *RECOMP_CTX c) {
    {   /* 0058f70d CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x58f710u; recomp_jump(c, 0x58f73cu); return; }  /* 0058f710 JE 0x58f73c */
    c->eip = 0x58f710u; recomp_jump(c, 0x58f712u); return;
}
__attribute__((noinline)) void fn_0058f712(X86 *RECOMP_CTX c) {
    {   /* 0058f712 CMP EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f715u; recomp_jump(c, 0x58f73cu); return; }  /* 0058f715 JE 0x58f73c */
    c->eip = 0x58f715u; recomp_jump(c, 0x58f717u); return;
}
__attribute__((noinline)) void fn_0058f717(X86 *RECOMP_CTX c) {
    {   /* 0058f717 CMP EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x58f71au; recomp_jump(c, 0x58f73cu); return; }  /* 0058f71a JE 0x58f73c */
    c->eip = 0x58f71au; recomp_jump(c, 0x58f71cu); return;
}
__attribute__((noinline)) void fn_0058f71c(X86 *RECOMP_CTX c) {
    {   /* 0058f71c CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x58f71fu; recomp_jump(c, 0x58f73cu); return; }  /* 0058f71f JE 0x58f73c */
    c->eip = 0x58f71fu; recomp_jump(c, 0x58f721u); return;
}
__attribute__((noinline)) void fn_0058f721(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0058f721 FLD float ptr [ESP + 0x8] */
    {   /* 0058f725 FCOMP double ptr [0x9ebfb8] */
        fcom(c, ST(c, 0), rdf64(0x9ebfb8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0058f72b FNSTSW AX */
    {   /* 0058f72d TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58f730u; recomp_jump(c, 0x58f73cu); return; }  /* 0058f730 JNE 0x58f73c */
    c->eip = 0x58f730u; recomp_jump(c, 0x58f732u); return;
}
__attribute__((noinline)) void fn_0058f732(X86 *RECOMP_CTX c) {
    {   /* 0058f732 CALL 0x58f5b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f737u);
        recomp_call(c, 0x58f5b0u);
    }
    c->eip = 0x58f732u; recomp_jump(c, 0x58f737u); return;
}
__attribute__((noinline)) void fn_0058f737(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0058f737 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0058f739 RET 0x8 */
}
__attribute__((noinline)) void fn_0058f73c(X86 *RECOMP_CTX c) {
    {   /* 0058f73c XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0058f73e RET 0x8 */
}
__attribute__((noinline)) void fn_0058f750(X86 *RECOMP_CTX c) {
    {   /* 0058f750 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0058f751 MOV ESI,ECX */
    {   /* 0058f753 CALL 0x58f520 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f758u);
        recomp_call(c, 0x58f520u);
    }
    c->eip = 0x58f753u; recomp_jump(c, 0x58f758u); return;
}
__attribute__((noinline)) void fn_0058f758(X86 *RECOMP_CTX c) {
    {   /* 0058f758 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f75du; recomp_jump(c, 0x58f768u); return; }  /* 0058f75d JE 0x58f768 */
    c->eip = 0x58f75du; recomp_jump(c, 0x58f75fu); return;
}
__attribute__((noinline)) void fn_0058f75f(X86 *RECOMP_CTX c) {
    {   /* 0058f75f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f760 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f765u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x58f760u; recomp_jump(c, 0x58f765u); return;
}
__attribute__((noinline)) void fn_0058f765(X86 *RECOMP_CTX c) {
    {   /* 0058f765 ADD ESP,0x4 */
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
    c->eip = 0x58f765u; recomp_jump(c, 0x58f768u); return;
}
__attribute__((noinline)) void fn_0058f768(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0058f768 MOV EAX,ESI */
    {   /* 0058f76a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0058f76b RET 0x4 */
}
__attribute__((noinline)) void fn_0058f770(X86 *RECOMP_CTX c) {
    {   /* 0058f770 SUB ESP,0x108 */
        uint32_t a_ = c->r[4], b_ = 0x108u;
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
    c->r[0] = rd32(0xad3404u);  /* 0058f776 MOV EAX,dword ptr [0xad3404] */
    {   /* 0058f77b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[1] + 0x38u));  /* 0058f77c MOV EBX,dword ptr [ECX + 0x38] */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[0]));  /* 0058f77f MOV dword ptr [ESP + 0x108],EAX */
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 0058f786 MOV EAX,dword ptr [ECX + 0x30] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[3] + c->r[0]))) & 0xffu);  /* 0058f789 MOV DL,byte ptr [EBX + EAX*0x1] */
    {   /* 0058f78c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f78d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058f78f CMP DL,0xd */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f792u; recomp_jump(c, 0x58f7c4u); return; }  /* 0058f792 JE 0x58f7c4 */
    c->eip = 0x58f792u; recomp_jump(c, 0x58f794u); return;
}
__attribute__((noinline)) void fn_0058f794(X86 *RECOMP_CTX c) {
    {   /* 0058f794 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x58f794u; recomp_jump(c, 0x58f795u); return;
}
__attribute__((noinline)) void fn_0058f795(X86 *RECOMP_CTX c) {
    {   /* 0058f795 CMP DL,0x3c */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f798u; recomp_jump(c, 0x58f7c3u); return; }  /* 0058f798 JE 0x58f7c3 */
    c->eip = 0x58f798u; recomp_jump(c, 0x58f79au); return;
}
__attribute__((noinline)) void fn_0058f79a(X86 *RECOMP_CTX c) {
    {   /* 0058f79a CMP DL,0x3e */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x3eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f79du; recomp_jump(c, 0x58f7c3u); return; }  /* 0058f79d JE 0x58f7c3 */
    c->eip = 0x58f79du; recomp_jump(c, 0x58f79fu); return;
}
__attribute__((noinline)) void fn_0058f79f(X86 *RECOMP_CTX c) {
    {   /* 0058f79f CMP DL,0x2a */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x2au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58f7a2u; recomp_jump(c, 0x58f7c3u); return; }  /* 0058f7a2 JE 0x58f7c3 */
    c->eip = 0x58f7a2u; recomp_jump(c, 0x58f7a4u); return;
}
__attribute__((noinline)) void fn_0058f7a4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + 0x34u));  /* 0058f7a4 MOV ESI,dword ptr [ECX + 0x34] */
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 0058f7a7 MOV EAX,dword ptr [ECX + 0x30] */
    {   /* 0058f7aa CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x58f7acu; recomp_jump(c, 0x58f7c3u); return; }  /* 0058f7ac JAE 0x58f7c3 */
    c->eip = 0x58f7acu; recomp_jump(c, 0x58f7aeu); return;
}
__attribute__((noinline)) void fn_0058f7ae(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + c->r[7] + 0xcu), (uint8_t)((uint8_t)c->r[2]));  /* 0058f7ae MOV byte ptr [ESP + EDI*0x1 + 0xc],DL */
    {   /* 0058f7b2 INC EDI */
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
    {   /* 0058f7b3 INC EAX */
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
    {   /* 0058f7b4 CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[0]));  /* 0058f7b6 MOV dword ptr [ECX + 0x30],EAX */
    if (!c->eflags_cf) { c->eip = 0x58f7b9u; recomp_jump(c, 0x58f7beu); return; }  /* 0058f7b9 JAE 0x58f7be */
    c->eip = 0x58f7b9u; recomp_jump(c, 0x58f7bbu); return;
}
__attribute__((noinline)) void fn_0058f7bb(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + c->r[3]))) & 0xffu);  /* 0058f7bb MOV DL,byte ptr [EAX + EBX*0x1] */
    c->eip = 0x58f7bbu; recomp_jump(c, 0x58f7beu); return;
}
__attribute__((noinline)) void fn_0058f7be(X86 *RECOMP_CTX c) {
    {   /* 0058f7be CMP DL,0xd */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58f7c1u; recomp_jump(c, 0x58f795u); return; }  /* 0058f7c1 JNE 0x58f795 */
    c->eip = 0x58f7c1u; recomp_jump(c, 0x58f7c3u); return;
}
__attribute__((noinline)) void fn_0058f7c3(X86 *RECOMP_CTX c) {
    {   /* 0058f7c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x58f7c3u; recomp_jump(c, 0x58f7c4u); return;
}
__attribute__((noinline)) void fn_0058f7c4(X86 *RECOMP_CTX c) {
    {   /* 0058f7c4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0058f7c6 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0058f7ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x11cu));  /* 0058f7cb MOV ECX,dword ptr [ESP + 0x11c] */
    wr8((c->r[4] + c->r[7] + 0x10u), (uint8_t)(0x0u));  /* 0058f7d2 MOV byte ptr [ESP + EDI*0x1 + 0x10],0x0 */
    {   /* 0058f7d7 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f7dcu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x58f7d7u; recomp_jump(c, 0x58f7dcu); return;
}
__attribute__((noinline)) void fn_0058f7dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10cu));  /* 0058f7dc MOV ECX,dword ptr [ESP + 0x10c] */
    {   /* 0058f7e3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0058f7e4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0058f7e5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x58f7eau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x58f7e5u; recomp_jump(c, 0x58f7eau); return;
}
__attribute__((noinline)) void fn_0058f7ea(X86 *RECOMP_CTX c) {
    {   /* 0058f7ea ADD ESP,0x108 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0058f7f0 RET 0x4 */
}
__attribute__((noinline)) void fn_0058f800(X86 *RECOMP_CTX c) {
    {   /* 0058f800 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f802 PUSH 0x9823af */
        uint32_t v_ = 0x9823afu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0058f807 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0058f80d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0058f80e MOV dword ptr FS:[0x0],ESP */
    {   /* 0058f815 SUB ESP,0x18 */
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
    {   /* 0058f818 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f819 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f81a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f81b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058f81c PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0058f81e MOV dword ptr [ESP + 0x14],ECX */
    {   /* 0058f822 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f827u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58f822u; recomp_jump(c, 0x58f827u); return;
}
__attribute__((noinline)) void fn_0058f827(X86 *RECOMP_CTX c) {
    {   /* 0058f827 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0058f829 MOV EBX,EAX */
    {   /* 0058f82b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f830u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58f82bu; recomp_jump(c, 0x58f830u); return;
}
__attribute__((noinline)) void fn_0058f830(X86 *RECOMP_CTX c) {
    {   /* 0058f830 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0058f832 MOV ESI,EAX */
    {   /* 0058f834 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f839u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58f834u; recomp_jump(c, 0x58f839u); return;
}
__attribute__((noinline)) void fn_0058f839(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0058f839 MOV EBP,EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0058f83b MOV dword ptr [ESP + 0x28],0x0 */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0058f843 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3c23d70au));  /* 0058f847 MOV dword ptr [ESP + 0x2c],0x3c23d70a */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0058f84f MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[0] = c->r[3];  /* 0058f853 MOV EAX,EBX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0058f855 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0058f857 MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 0058f85a MOV EDX,dword ptr [ESP + 0x4c] */
    {   /* 0058f85e NEG EDX */
        uint32_t b_ = c->r[2], a_ = 0u;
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[2]));  /* 0058f860 MOV dword ptr [ESP + 0x4c],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x4cu)));  /* 0058f864 FILD dword ptr [ESP + 0x4c] */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 0058f868 MOV dword ptr [ESP + 0x30],0x0 */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0058f870 MOV ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0058f874 MOV dword ptr [EAX + 0x8],ECX */
    wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));  /* 0058f877 FST float ptr [ESP + 0x30] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x48u)));  /* 0058f87b FILD dword ptr [ESP + 0x48] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0058f87f MOV dword ptr [ESP + 0x28],0x0 */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0058f887 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[0] = (c->r[3] + 0xcu);  /* 0058f88b LEA EAX,dword ptr [EBX + 0xc] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0058f88e MOV dword ptr [EAX],ECX */
    wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));  /* 0058f890 FST float ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0058f894 MOV ECX,dword ptr [ESP + 0x30] */
    wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));  /* 0058f898 FST float ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3c23d70au));  /* 0058f89c MOV dword ptr [ESP + 0x2c],0x3c23d70a */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0058f8a4 MOV EDX,dword ptr [ESP + 0x2c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0058f8a8 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0058f8ab MOV dword ptr [EAX + 0x8],ECX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0058f8ae MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0058f8b2 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (c->r[3] + 0x18u);  /* 0058f8b6 LEA EDX,dword ptr [EBX + 0x18] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0058f8b9 MOV dword ptr [EDX],EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3c23d70au));  /* 0058f8bb MOV dword ptr [ESP + 0x2c],0x3c23d70a */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0058f8c3 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0058f8c7 MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 0058f8ca MOV dword ptr [ESP + 0x30],0x0 */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0058f8d2 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0058f8d6 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0058f8da MOV dword ptr [EDX + 0x8],EAX */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0058f8dd MOV EDX,dword ptr [ESP + 0x28] */
    c->r[1] = (c->r[3] + 0x24u);  /* 0058f8e1 LEA ECX,dword ptr [EBX + 0x24] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0058f8e4 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0058f8e6 MOV EDX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3c23d70au));  /* 0058f8ea MOV dword ptr [ESP + 0x2c],0x3c23d70a */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0058f8f2 MOV EAX,dword ptr [ESP + 0x2c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0058f8f6 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0058f8f9 MOV dword ptr [ECX + 0x8],EDX */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0058f8fc MOV dword ptr [ESP + 0x28],0x0 */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0058f904 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0058f908 MOV dword ptr [ESP + 0x2c],0x0 */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0058f910 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0058f914 MOV dword ptr [ESP + 0x28],0x0 */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0058f91c MOV EDX,dword ptr [ESP + 0x28] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0058f920 MOV dword ptr [ESI],EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 0058f922 MOV dword ptr [ESP + 0x2c],0x3f800000 */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0058f92a MOV EAX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 0058f92e MOV dword ptr [ESP + 0x28],0x3f800000 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0058f936 MOV dword ptr [ESP + 0x2c],0x0 */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0058f93e MOV dword ptr [ESI + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0058f941 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0058f945 MOV dword ptr [ESI + 0x8],EDX */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0058f948 MOV EDX,dword ptr [ESP + 0x2c] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0058f94c MOV dword ptr [ESI + 0xc],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 0058f94f MOV dword ptr [ESP + 0x28],0x3f800000 */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0058f957 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[1]));  /* 0058f95b MOV dword ptr [ESI + 0x10],ECX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[2]));  /* 0058f95e MOV dword ptr [ESI + 0x14],EDX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 0058f961 MOV dword ptr [ESP + 0x2c],0x3f800000 */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0058f969 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0058f96d MOV dword ptr [ESI + 0x18],EAX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[1]));  /* 0058f970 MOV dword ptr [ESI + 0x1c],ECX */
    c->r[1] = 0x1u;  /* 0058f973 MOV ECX,0x1 */
    c->r[0] = 0x2u;  /* 0058f978 MOV EAX,0x2 */
    {   /* 0058f97d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058f97f PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr16(c->r[5], (uint16_t)((uint16_t)c->r[7]));  /* 0058f984 MOV word ptr [EBP],DI */
    wr16((c->r[5] + 0x2u), (uint16_t)((uint16_t)c->r[1]));  /* 0058f988 MOV word ptr [EBP + 0x2],CX */
    wr16((c->r[5] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0058f98c MOV word ptr [EBP + 0x4],AX */
    wr16((c->r[5] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 0058f990 MOV word ptr [EBP + 0x6],AX */
    wr16((c->r[5] + 0x8u), (uint16_t)((uint16_t)c->r[1]));  /* 0058f994 MOV word ptr [EBP + 0x8],CX */
    wr16((c->r[5] + 0xau), (uint16_t)(0x3u));  /* 0058f998 MOV word ptr [EBP + 0xa],0x3 */
    {   /* 0058f99e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f9a3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58f99eu; recomp_jump(c, 0x58f9a3u); return;
}
__attribute__((noinline)) void fn_0058f9a3(X86 *RECOMP_CTX c) {
    {   /* 0058f9a3 ADD ESP,0x10 */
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
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0058f9a6 MOV dword ptr [ESP + 0x40],EAX */
    {   /* 0058f9aa CMP EAX,EDI */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 0058f9ac MOV dword ptr [ESP + 0x30],EDI */
    if (c->eflags_zf) { c->eip = 0x58f9b0u; recomp_jump(c, 0x58f9bcu); return; }  /* 0058f9b0 JE 0x58f9bc */
    c->eip = 0x58f9b0u; recomp_jump(c, 0x58f9b2u); return;
}
__attribute__((noinline)) void fn_0058f9b2(X86 *RECOMP_CTX c) {
    {   /* 0058f9b2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0058f9b3 MOV ECX,EAX */
    {   /* 0058f9b5 CALL 0x702600 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f9bau);
        recomp_call(c, 0x702600u);
    }
    c->eip = 0x58f9b5u; recomp_jump(c, 0x58f9bau); return;
}
__attribute__((noinline)) void fn_0058f9ba(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0058f9ba MOV EDI,EAX */
    c->eip = 0x58f9bau; recomp_jump(c, 0x58f9bcu); return;
}
__attribute__((noinline)) void fn_0058f9bc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 0058f9bc MOV EDX,dword ptr [ESP + 0x38] */
    c->r[0] = rd32(c->r[2]);  /* 0058f9c0 MOV EAX,dword ptr [EDX] */
    {   /* 0058f9c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058f9c3 MOV ECX,EDI */
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 0058f9c5 MOV dword ptr [ESP + 0x34],0xffffffff */
    {   /* 0058f9cd CALL 0x6f14d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f9d2u);
        recomp_call(c, 0x6f14d0u);
    }
    c->eip = 0x58f9cdu; recomp_jump(c, 0x58f9d2u); return;
}
__attribute__((noinline)) void fn_0058f9d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0058f9d2 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[1] + 0x40u));  /* 0058f9d6 MOV EAX,dword ptr [ECX + 0x40] */
    {   /* 0058f9d9 CMP EAX,0x2 */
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
    c->r[2] = rd32((c->r[1] + 0x44u));  /* 0058f9dc MOV EDX,dword ptr [ECX + 0x44] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 0058f9df MOV dword ptr [ESP + 0x40],EDX */
    if (!c->eflags_zf) { c->eip = 0x58f9e3u; recomp_jump(c, 0x58fa04u); return; }  /* 0058f9e3 JNE 0x58fa04 */
    c->eip = 0x58f9e3u; recomp_jump(c, 0x58f9e5u); return;
}
__attribute__((noinline)) void fn_0058f9e5(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x40u)));  /* 0058f9e5 FILD dword ptr [ESP + 0x40] */
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0058f9f3 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 0058f9f5 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x58f9fau);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x58f9f5u; recomp_jump(c, 0x58f9fau); return;
}
__attribute__((noinline)) void fn_0058f9fa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0058f9fa MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0058f9fe MOV dword ptr [ESP + 0x40],EAX */
    c->eip = 0x58fa02u; recomp_jump(c, 0x58fa11u); return;  /* 0058fa02 JMP 0x58fa11 */
}
__attribute__((noinline)) void fn_0058fa04(X86 *RECOMP_CTX c) {
    {   /* 0058fa04 CMP EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58fa07u; recomp_jump(c, 0x58fa11u); return; }  /* 0058fa07 JNE 0x58fa11 */
    c->eip = 0x58fa07u; recomp_jump(c, 0x58fa09u); return;
}
__attribute__((noinline)) void fn_0058fa09(X86 *RECOMP_CTX c) {
    {   /* 0058fa09 SUB EDX,dword ptr [ESP + 0x3c] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[4] + 0x3cu));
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
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 0058fa0d MOV dword ptr [ESP + 0x40],EDX */
    c->eip = 0x58fa0du; recomp_jump(c, 0x58fa11u); return;
}
__attribute__((noinline)) void fn_0058fa11(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[1] + 0x48u)));  /* 0058fa11 FILD dword ptr [ECX + 0x48] */
    c->r[0] = (c->r[7] + 0x13cu);  /* 0058fa14 LEA EAX,dword ptr [EDI + 0x13c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x40u)));  /* 0058fa1a FILD dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0058fa1e MOV dword ptr [ESP + 0x20],0x0 */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0058fa26 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0058fa2a PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fa2f FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0058fa33 MOV ECX,dword ptr [ESP + 0x20] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0058fa37 MOV dword ptr [EAX],ECX */
    {   /* 0058fa39 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0058fa3d MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0058fa41 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0058fa44 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0058fa47 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fa4cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58fa47u; recomp_jump(c, 0x58fa4cu); return;
}
__attribute__((noinline)) void fn_0058fa4c(X86 *RECOMP_CTX c) {
    {   /* 0058fa4c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0058fa4f MOV dword ptr [ESP + 0x3c],EAX */
    {   /* 0058fa53 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0x1u));  /* 0058fa55 MOV dword ptr [ESP + 0x30],0x1 */
    if (c->eflags_zf) { c->eip = 0x58fa5du; recomp_jump(c, 0x58fa82u); return; }  /* 0058fa5d JE 0x58fa82 */
    c->eip = 0x58fa5du; recomp_jump(c, 0x58fa5fu); return;
}
__attribute__((noinline)) void fn_0058fa5f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0058fa5f MOV ECX,EAX */
    {   /* 0058fa61 CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fa66u);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x58fa61u; recomp_jump(c, 0x58fa66u); return;
}
__attribute__((noinline)) void fn_0058fa66(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0058fa66 MOV EAX,dword ptr [ESP + 0x3c] */
    wr32(c->r[0], (uint32_t)(0x9f9294u));  /* 0058fa6a MOV dword ptr [EAX],0x9f9294 */
    wr16((c->r[0] + 0x100u), (uint16_t)(0xecu));  /* 0058fa70 MOV word ptr [EAX + 0x100],0xec */
    wr8((c->r[0] + 0x102u), (uint8_t)(0x0u));  /* 0058fa79 MOV byte ptr [EAX + 0x102],0x0 */
    c->eip = 0x58fa80u; recomp_jump(c, 0x58fa84u); return;  /* 0058fa80 JMP 0x58fa84 */
}
__attribute__((noinline)) void fn_0058fa82(X86 *RECOMP_CTX c) {
    {   /* 0058fa82 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x58fa82u; recomp_jump(c, 0x58fa84u); return;
}
__attribute__((noinline)) void fn_0058fa84(X86 *RECOMP_CTX c) {
    {   /* 0058fa84 OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058fa8b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058fa8c MOV ECX,EDI */
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 0058fa8e MOV dword ptr [ESP + 0x34],0xffffffff */
    {   /* 0058fa96 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fa9bu);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x58fa96u; recomp_jump(c, 0x58fa9bu); return;
}
__attribute__((noinline)) void fn_0058fa9b(X86 *RECOMP_CTX c) {
    {   /* 0058fa9b PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058faa0 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58faa5u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58faa0u; recomp_jump(c, 0x58faa5u); return;
}
__attribute__((noinline)) void fn_0058faa5(X86 *RECOMP_CTX c) {
    {   /* 0058faa5 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0058faa8 MOV dword ptr [ESP + 0x3c],EAX */
    {   /* 0058faac TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0x2u));  /* 0058faae MOV dword ptr [ESP + 0x30],0x2 */
    if (c->eflags_zf) { c->eip = 0x58fab6u; recomp_jump(c, 0x58fad2u); return; }  /* 0058fab6 JE 0x58fad2 */
    c->eip = 0x58fab6u; recomp_jump(c, 0x58fab8u); return;
}
__attribute__((noinline)) void fn_0058fab8(X86 *RECOMP_CTX c) {
    {   /* 0058fab8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fab9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fabb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fabd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fabf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fac0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fac2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fac4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fac5 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0058fac7 MOV ECX,EAX */
    {   /* 0058fac9 CALL 0x72bef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58faceu);
        recomp_call(c, 0x72bef0u);
    }
    c->eip = 0x58fac9u; recomp_jump(c, 0x58faceu); return;
}
__attribute__((noinline)) void fn_0058face(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0058face MOV ESI,EAX */
    c->eip = 0x58fad0u; recomp_jump(c, 0x58fad4u); return;  /* 0058fad0 JMP 0x58fad4 */
}
__attribute__((noinline)) void fn_0058fad2(X86 *RECOMP_CTX c) {
    {   /* 0058fad2 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x58fad2u; recomp_jump(c, 0x58fad4u); return;
}
__attribute__((noinline)) void fn_0058fad4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0058fad4 MOV EDX,dword ptr [EDI] */
    {   /* 0058fad6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fad8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058fad9 MOV ECX,EDI */
    wr32((c->r[4] + 0x38u), (uint32_t)(0xffffffffu));  /* 0058fadb MOV dword ptr [ESP + 0x38],0xffffffff */
    {   /* 0058fae3 CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x58fae9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x58fae3u; recomp_jump(c, 0x58fae9u); return;
}
__attribute__((noinline)) void fn_0058fae9(X86 *RECOMP_CTX c) {
    {   /* 0058fae9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0058faeb MOV dword ptr [ESP + 0x14],EAX */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[0]));  /* 0058faef MOV word ptr [ESP + 0x18],AX */
    wr16((c->r[4] + 0x1au), (uint16_t)((uint16_t)c->r[0]));  /* 0058faf4 MOV word ptr [ESP + 0x1a],AX */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0058faf9 MOV EAX,dword ptr [ESP + 0x38] */
    c->r[0] = rd32(c->r[0]);  /* 0058fafd MOV EAX,dword ptr [EAX] */
    {   /* 0058faff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0058fb00 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0058fb04 PUSH 0xa27d60 */
        uint32_t v_ = 0xa27d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fb09 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3u));  /* 0058fb0a MOV dword ptr [ESP + 0x3c],0x3 */
    {   /* 0058fb12 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fb17u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x58fb12u; recomp_jump(c, 0x58fb17u); return;
}
__attribute__((noinline)) void fn_0058fb17(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 0058fb17 MOV EBP,dword ptr [ESP + 0x20] */
    {   /* 0058fb1b ADD ESP,0xc */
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
    {   /* 0058fb1e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0058fb1f MOV ECX,ESI */
    {   /* 0058fb21 CALL 0x6f14d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fb26u);
        recomp_call(c, 0x6f14d0u);
    }
    c->eip = 0x58fb21u; recomp_jump(c, 0x58fb26u); return;
}
__attribute__((noinline)) void fn_0058fb26(X86 *RECOMP_CTX c) {
    {   /* 0058fb26 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fb28 PUSH 0xacf768 */
        uint32_t v_ = 0xacf768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fb2d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fb2e CALL 0x6f3710 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fb33u);
        recomp_call(c, 0x6f3710u);
    }
    c->eip = 0x58fb2eu; recomp_jump(c, 0x58fb33u); return;
}
__attribute__((noinline)) void fn_0058fb33(X86 *RECOMP_CTX c) {
    {   /* 0058fb33 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 0058fb38 MOV dword ptr [ESP + 0x4c],EAX */
    {   /* 0058fb3c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fb41u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58fb3cu; recomp_jump(c, 0x58fb41u); return;
}
__attribute__((noinline)) void fn_0058fb41(X86 *RECOMP_CTX c) {
    {   /* 0058fb41 ADD ESP,0x10 */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0058fb44 MOV dword ptr [ESP + 0x38],EAX */
    {   /* 0058fb48 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x30u), (uint8_t)(0x4u));  /* 0058fb4a MOV byte ptr [ESP + 0x30],0x4 */
    if (c->eflags_zf) { c->eip = 0x58fb4fu; recomp_jump(c, 0x58fb5cu); return; }  /* 0058fb4f JE 0x58fb5c */
    c->eip = 0x58fb4fu; recomp_jump(c, 0x58fb51u); return;
}
__attribute__((noinline)) void fn_0058fb51(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0058fb51 MOV ECX,EAX */
    {   /* 0058fb53 CALL 0x6fa150 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fb58u);
        recomp_call(c, 0x6fa150u);
    }
    c->eip = 0x58fb53u; recomp_jump(c, 0x58fb58u); return;
}
__attribute__((noinline)) void fn_0058fb58(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0058fb58 MOV EBP,EAX */
    c->eip = 0x58fb5au; recomp_jump(c, 0x58fb5eu); return;  /* 0058fb5a JMP 0x58fb5e */
}
__attribute__((noinline)) void fn_0058fb5c(X86 *RECOMP_CTX c) {
    {   /* 0058fb5c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x58fb5cu; recomp_jump(c, 0x58fb5eu); return;
}
__attribute__((noinline)) void fn_0058fb5e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0058fb5e MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 0058fb62 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0058fb63 MOV ECX,EBP */
    wr8((c->r[4] + 0x34u), (uint8_t)(0x3u));  /* 0058fb65 MOV byte ptr [ESP + 0x34],0x3 */
    {   /* 0058fb6a CALL 0x405130 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fb6fu);
        recomp_call(c, 0x405130u);
    }
    c->eip = 0x58fb6au; recomp_jump(c, 0x58fb6fu); return;
}
__attribute__((noinline)) void fn_0058fb6f(X86 *RECOMP_CTX c) {
    {   /* 0058fb6f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[5] + 0x100u))) & 0xffffu);  /* 0058fb71 MOV AX,word ptr [EBP + 0x100] */
    {   /* 0058fb78 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0058fb79 MOV ECX,ESI */
    {   /* 0058fb7b AND EAX,0xfff5 */
        uint32_t r_ = (c->r[0] & 0xfff5u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058fb80 OR EAX,0x4 */
        uint32_t r_ = (c->r[0] | 0x4u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[5] + 0x100u), (uint16_t)((uint16_t)c->r[0]));  /* 0058fb83 MOV word ptr [EBP + 0x100],AX */
    {   /* 0058fb8a CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fb8fu);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x58fb8au; recomp_jump(c, 0x58fb8fu); return;
}
__attribute__((noinline)) void fn_0058fb8f(X86 *RECOMP_CTX c) {
    {   /* 0058fb8f PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fb94 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fb99u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58fb94u; recomp_jump(c, 0x58fb99u); return;
}
__attribute__((noinline)) void fn_0058fb99(X86 *RECOMP_CTX c) {
    {   /* 0058fb99 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0058fb9c MOV dword ptr [ESP + 0x3c],EAX */
    {   /* 0058fba0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x30u), (uint8_t)(0x5u));  /* 0058fba2 MOV byte ptr [ESP + 0x30],0x5 */
    if (c->eflags_zf) { c->eip = 0x58fba7u; recomp_jump(c, 0x58fbb2u); return; }  /* 0058fba7 JE 0x58fbb2 */
    c->eip = 0x58fba7u; recomp_jump(c, 0x58fba9u); return;
}
__attribute__((noinline)) void fn_0058fba9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0058fba9 MOV ECX,EAX */
    {   /* 0058fbab CALL 0x6ffd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fbb0u);
        recomp_call(c, 0x6ffd60u);
    }
    c->eip = 0x58fbabu; recomp_jump(c, 0x58fbb0u); return;
}
__attribute__((noinline)) void fn_0058fbb0(X86 *RECOMP_CTX c) {
    c->eip = 0x58fbb0u; recomp_jump(c, 0x58fbb4u); return;  /* 0058fbb0 JMP 0x58fbb4 */
}
__attribute__((noinline)) void fn_0058fbb2(X86 *RECOMP_CTX c) {
    {   /* 0058fbb2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x58fbb2u; recomp_jump(c, 0x58fbb4u); return;
}
__attribute__((noinline)) void fn_0058fbb4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xacf814u);  /* 0058fbb4 MOV EDX,dword ptr [0xacf814] */
    c->r[1] = (c->r[0] + 0x128u);  /* 0058fbba LEA ECX,dword ptr [EAX + 0x128] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0058fbc0 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xacf818u);  /* 0058fbc2 MOV EDX,dword ptr [0xacf818] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0058fbc8 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xacf81cu);  /* 0058fbcb MOV EDX,dword ptr [0xacf81c] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0058fbd1 MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32((c->r[0] + 0x13cu));  /* 0058fbd4 MOV EDX,dword ptr [EAX + 0x13c] */
    {   /* 0058fbda INC EDX */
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
    wr32((c->r[0] + 0x13cu), (uint32_t)(c->r[2]));  /* 0058fbdb MOV dword ptr [EAX + 0x13c],EDX */
    c->r[5] = rd32(0xacf814u);  /* 0058fbe1 MOV EBP,dword ptr [0xacf814] */
    c->r[1] = c->r[2];  /* 0058fbe7 MOV ECX,EDX */
    c->r[2] = (c->r[0] + 0x104u);  /* 0058fbe9 LEA EDX,dword ptr [EAX + 0x104] */
    wr32(c->r[2], (uint32_t)(c->r[5]));  /* 0058fbef MOV dword ptr [EDX],EBP */
    c->r[5] = rd32(0xacf818u);  /* 0058fbf1 MOV EBP,dword ptr [0xacf818] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[5]));  /* 0058fbf7 MOV dword ptr [EDX + 0x4],EBP */
    c->r[5] = rd32(0xacf81cu);  /* 0058fbfa MOV EBP,dword ptr [0xacf81c] */
    {   /* 0058fc00 INC ECX */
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
    wr32((c->r[0] + 0x13cu), (uint32_t)(c->r[1]));  /* 0058fc01 MOV dword ptr [EAX + 0x13c],ECX */
    {   /* 0058fc07 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0058fc08 MOV ECX,ESI */
    wr8((c->r[4] + 0x34u), (uint8_t)(0x3u));  /* 0058fc0a MOV byte ptr [ESP + 0x34],0x3 */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[5]));  /* 0058fc0f MOV dword ptr [EDX + 0x8],EBP */
    {   /* 0058fc12 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fc17u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x58fc12u; recomp_jump(c, 0x58fc17u); return;
}
__attribute__((noinline)) void fn_0058fc17(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x208u));  /* 0058fc17 MOV ESI,dword ptr [ESI + 0x208] */
    {   /* 0058fc1d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc1e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xcu);  /* 0058fc20 LEA ECX,dword ptr [ESI + 0xc] */
    {   /* 0058fc23 CALL 0x749860 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fc28u);
        recomp_call(c, 0x749860u);
    }
    c->eip = 0x58fc23u; recomp_jump(c, 0x58fc28u); return;
}
__attribute__((noinline)) void fn_0058fc28(X86 *RECOMP_CTX c) {
    {   /* 0058fc28 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc2a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc2c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc2e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc2f CALL 0x850f20 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fc34u);
        recomp_call(c, 0x850f20u);
    }
    c->eip = 0x58fc2fu; recomp_jump(c, 0x58fc34u); return;
}
__attribute__((noinline)) void fn_0058fc34(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 0058fc34 MOV EAX,dword ptr [ESP + 0x54] */
    {   /* 0058fc38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc39 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc3a CALL 0x49b0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fc3fu);
        recomp_call(c, 0x49b0c0u);
    }
    c->eip = 0x58fc3au; recomp_jump(c, 0x58fc3fu); return;
}
__attribute__((noinline)) void fn_0058fc3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0058fc3f MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0058fc43 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc44 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fc49u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x58fc44u; recomp_jump(c, 0x58fc49u); return;
}
__attribute__((noinline)) void fn_0058fc49(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0058fc49 MOV ECX,dword ptr [ESP + 0x44] */
    {   /* 0058fc4d ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    c->r[0] = c->r[7];  /* 0058fc50 MOV EAX,EDI */
    {   /* 0058fc52 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0058fc53 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0058fc54 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0058fc55 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0058fc56 MOV dword ptr FS:[0x0],ECX */
    {   /* 0058fc5d ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0058fc60 RET 0x10 */
}
__attribute__((noinline)) void fn_0058fc70(X86 *RECOMP_CTX c) {
    {   /* 0058fc70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0058fc71 MOV EBP,ESP */
    {   /* 0058fc73 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058fc76 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc78 PUSH 0x9823f2 */
        uint32_t v_ = 0x9823f2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0058fc7d MOV EAX,dword ptr FS:[0x0] */
    {   /* 0058fc83 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0058fc84 MOV dword ptr FS:[0x0],ESP */
    {   /* 0058fc8b SUB ESP,0x188 */
        uint32_t a_ = c->r[4], b_ = 0x188u;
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
    c->r[0] = rd32(0xad3404u);  /* 0058fc91 MOV EAX,dword ptr [0xad3404] */
    {   /* 0058fc96 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc97 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc98 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc99 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058fc9b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fc9c PUSH 0x2800 */
        uint32_t v_ = 0x2800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fca1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0058fca2 MOV ESI,ECX */
    {   /* 0058fca4 PUSH 0xa27d90 */
        uint32_t v_ = 0xa27d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x40u);  /* 0058fca9 LEA ECX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x19cu), (uint32_t)(c->r[0]));  /* 0058fcad MOV dword ptr [ESP + 0x19c],EAX */
    {   /* 0058fcb4 CALL 0x42f170 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fcb9u);
        recomp_call(c, 0x42f170u);
    }
    c->eip = 0x58fcb4u; recomp_jump(c, 0x58fcb9u); return;
}
__attribute__((noinline)) void fn_0058fcb9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0058fcb9 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = (c->r[4] + 0x30u);  /* 0058fcbd LEA ECX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x19cu), (uint32_t)(c->r[7]));  /* 0058fcc1 MOV dword ptr [ESP + 0x19c],EDI */
    {   /* 0058fcc8 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x58fccbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x58fcc8u; recomp_jump(c, 0x58fccbu); return;
}
__attribute__((noinline)) void fn_0058fccb(X86 *RECOMP_CTX c) {
    {   /* 0058fccb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0058fccd LEA ECX,dword ptr [ESP + 0x30] */
    if (c->eflags_zf) { c->eip = 0x58fcd1u; recomp_jump(c, 0x59024cu); return; }  /* 0058fcd1 JE 0x59024c */
    c->eip = 0x58fcd1u; recomp_jump(c, 0x58fcd7u); return;
}
__attribute__((noinline)) void fn_0058fcd7(X86 *RECOMP_CTX c) {
    {   /* 0058fcd7 CALL 0x42eaa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fcdcu);
        recomp_call(c, 0x42eaa0u);
    }
    c->eip = 0x58fcd7u; recomp_jump(c, 0x58fcdcu); return;
}
__attribute__((noinline)) void fn_0058fcdc(X86 *RECOMP_CTX c) {
    {   /* 0058fcdc INC EAX */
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
    {   /* 0058fcdd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 0058fcde MOV dword ptr [ESI + 0x34],EAX */
    {   /* 0058fce1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fce6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58fce1u; recomp_jump(c, 0x58fce6u); return;
}
__attribute__((noinline)) void fn_0058fce6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0058fce6 MOV ECX,dword ptr [ESI + 0x34] */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0058fce9 MOV dword ptr [ESI + 0x38],EAX */
    wr8((c->r[1] + c->r[0] + 0xffffffffu), (uint8_t)(0x0u));  /* 0058fcec MOV byte ptr [ECX + EAX*0x1 + -0x1],0x0 */
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 0058fcf1 MOV EAX,dword ptr [ESI + 0x34] */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0058fcf4 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[3] = 0x1u;  /* 0058fcf7 MOV EBX,0x1 */
    {   /* 0058fcfc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0058fcfd LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0058fd01 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fd02 DEC EAX */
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
    {   /* 0058fd03 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fd04 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x44u);  /* 0058fd05 LEA EAX,dword ptr [ESP + 0x44] */
    {   /* 0058fd09 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 0058fd0a MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 0058fd0e CALL dword ptr [ESP + 0x4c] */
        uint32_t t_ = rd32((c->r[4] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x58fd12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x58fd0eu; recomp_jump(c, 0x58fd12u); return;
}
__attribute__((noinline)) void fn_0058fd12(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0058fd12 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 0058fd15 ADD ESP,0x18 */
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
    {   /* 0058fd18 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0058fd19 CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x58fd1bu; recomp_jump(c, 0x58fd2eu); return; }  /* 0058fd1b JE 0x58fd2e */
    c->eip = 0x58fd1bu; recomp_jump(c, 0x58fd1du); return;
}
__attribute__((noinline)) void fn_0058fd1d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0058fd1d MOV EAX,dword ptr [ESI + 0x38] */
    {   /* 0058fd20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fd21 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fd26u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x58fd21u; recomp_jump(c, 0x58fd26u); return;
}
__attribute__((noinline)) void fn_0058fd26(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[7]));  /* 0058fd26 MOV dword ptr [ESI + 0x38],EDI */
    c->eip = 0x58fd29u; recomp_jump(c, 0x590245u); return;  /* 0058fd29 JMP 0x590245 */
}
__attribute__((noinline)) void fn_0058fd2e(X86 *RECOMP_CTX c) {
    {   /* 0058fd2e PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fd33 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fd38u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58fd33u; recomp_jump(c, 0x58fd38u); return;
}
__attribute__((noinline)) void fn_0058fd38(X86 *RECOMP_CTX c) {
    {   /* 0058fd38 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0058fd3b MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0058fd3f CMP EAX,EDI */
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
    wr8((c->r[4] + 0x19cu), (uint8_t)(0x1u));  /* 0058fd41 MOV byte ptr [ESP + 0x19c],0x1 */
    if (c->eflags_zf) { c->eip = 0x58fd49u; recomp_jump(c, 0x58fd55u); return; }  /* 0058fd49 JE 0x58fd55 */
    c->eip = 0x58fd49u; recomp_jump(c, 0x58fd4bu); return;
}
__attribute__((noinline)) void fn_0058fd4b(X86 *RECOMP_CTX c) {
    {   /* 0058fd4b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0058fd4c MOV ECX,EAX */
    {   /* 0058fd4e CALL 0x702600 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fd53u);
        recomp_call(c, 0x702600u);
    }
    c->eip = 0x58fd4eu; recomp_jump(c, 0x58fd53u); return;
}
__attribute__((noinline)) void fn_0058fd53(X86 *RECOMP_CTX c) {
    c->eip = 0x58fd53u; recomp_jump(c, 0x58fd57u); return;  /* 0058fd53 JMP 0x58fd57 */
}
__attribute__((noinline)) void fn_0058fd55(X86 *RECOMP_CTX c) {
    {   /* 0058fd55 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x58fd55u; recomp_jump(c, 0x58fd57u); return;
}
__attribute__((noinline)) void fn_0058fd57(X86 *RECOMP_CTX c) {
    {   /* 0058fd57 PUSH 0xa27d7c */
        uint32_t v_ = 0xa27d7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0058fd5c MOV ECX,EAX */
    wr8((c->r[4] + 0x1a0u), (uint8_t)(0x0u));  /* 0058fd5e MOV byte ptr [ESP + 0x1a0],0x0 */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 0058fd66 MOV dword ptr [ESI + 0x2c],EAX */
    {   /* 0058fd69 CALL 0x6f14d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fd6eu);
        recomp_call(c, 0x6f14d0u);
    }
    c->eip = 0x58fd69u; recomp_jump(c, 0x58fd6eu); return;
}
__attribute__((noinline)) void fn_0058fd6e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xab3108u);  /* 0058fd6e MOV EDX,dword ptr [0xab3108] */
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0058fd74 MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 0058fd77 NEG EDX */
        uint32_t b_ = c->r[2], a_ = 0u;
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0058fd79 MOV dword ptr [ESP + 0x14],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0058fd7d FILD dword ptr [ESP + 0x14] */
    {   /* 0058fd81 ADD EAX,0x13c */
        uint32_t a_ = c->r[0], b_ = 0x13cu;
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0058fd86 MOV dword ptr [ESP + 0x20],0x0 */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0058fd8e MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0058fd92 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0058fd96 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0058fd98 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0058fd9c MOV dword ptr [ESP + 0x24],0x0 */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0058fda4 MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0058fda8 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0058fdab MOV dword ptr [EAX + 0x8],ECX */
    c->r[2] = rd32((c->r[6] + 0x28u));  /* 0058fdae MOV EDX,dword ptr [ESI + 0x28] */
    c->r[1] = rd32((c->r[2] + 0x24u));  /* 0058fdb1 MOV ECX,dword ptr [EDX + 0x24] */
    c->r[2] = rd32((c->r[6] + 0x2cu));  /* 0058fdb4 MOV EDX,dword ptr [ESI + 0x2c] */
    c->r[0] = rd32(c->r[1]);  /* 0058fdb7 MOV EAX,dword ptr [ECX] */
    {   /* 0058fdb9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fdba PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fdbb CALL dword ptr [EAX + 0x84] */
        uint32_t t_ = rd32((c->r[0] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x58fdc1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x58fdbbu; recomp_jump(c, 0x58fdc1u); return;
}
__attribute__((noinline)) void fn_0058fdc1(X86 *RECOMP_CTX c) {
    {   /* 0058fdc1 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fdc6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fdcbu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x58fdc6u; recomp_jump(c, 0x58fdcbu); return;
}
__attribute__((noinline)) void fn_0058fdcb(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0058fdcb MOV EDI,EAX */
    {   /* 0058fdcd ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0058fdd0 MOV dword ptr [ESP + 0x10],EDI */
    {   /* 0058fdd4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x19cu), (uint8_t)(0x2u));  /* 0058fdd6 MOV byte ptr [ESP + 0x19c],0x2 */
    if (c->eflags_zf) { c->eip = 0x58fddeu; recomp_jump(c, 0x58fdffu); return; }  /* 0058fdde JE 0x58fdff */
    c->eip = 0x58fddeu; recomp_jump(c, 0x58fde0u); return;
}
__attribute__((noinline)) void fn_0058fde0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0058fde0 MOV ECX,EDI */
    {   /* 0058fde2 CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fde7u);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x58fde2u; recomp_jump(c, 0x58fde7u); return;
}
__attribute__((noinline)) void fn_0058fde7(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x9f9294u));  /* 0058fde7 MOV dword ptr [EDI],0x9f9294 */
    wr16((c->r[7] + 0x100u), (uint16_t)(0xecu));  /* 0058fded MOV word ptr [EDI + 0x100],0xec */
    wr8((c->r[7] + 0x102u), (uint8_t)(0x0u));  /* 0058fdf6 MOV byte ptr [EDI + 0x102],0x0 */
    c->eip = 0x58fdfdu; recomp_jump(c, 0x58fe01u); return;  /* 0058fdfd JMP 0x58fe01 */
}
__attribute__((noinline)) void fn_0058fdff(X86 *RECOMP_CTX c) {
    {   /* 0058fdff XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x58fdffu; recomp_jump(c, 0x58fe01u); return;
}
__attribute__((noinline)) void fn_0058fe01(X86 *RECOMP_CTX c) {
    {   /* 0058fe01 OR word ptr [EDI + 0x100],BX */
        uint32_t ad_ = (c->r[7] + 0x100u);
        uint32_t r_ = (rd16(ad_) | (uint16_t)c->r[3]) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0058fe08 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 0058fe0b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x1a0u), (uint8_t)(0x0u));  /* 0058fe0c MOV byte ptr [ESP + 0x1a0],0x0 */
    {   /* 0058fe14 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fe19u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x58fe14u; recomp_jump(c, 0x58fe19u); return;
}
__attribute__((noinline)) void fn_0058fe19(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0058fe19 MOV EDI,dword ptr [ESI + 0x3c] */
    {   /* 0058fe1c CALL 0x569460 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fe21u);
        recomp_call(c, 0x569460u);
    }
    c->eip = 0x58fe1cu; recomp_jump(c, 0x58fe21u); return;
}
__attribute__((noinline)) void fn_0058fe21(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + c->r[7] * 4u));  /* 0058fe21 MOV EBX,dword ptr [EAX + EDI*0x4] */
    {   /* 0058fe24 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0058fe26 MOV dword ptr [ESP + 0x14],EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0058fe2a MOV dword ptr [ESP + 0x18],EDI */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[7]));  /* 0058fe2e MOV word ptr [ESP + 0x1c],DI */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[7]));  /* 0058fe33 MOV word ptr [ESP + 0x1e],DI */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0058fe38 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0058fe3b CMP EAX,dword ptr [ESI + 0x34] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0x34u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x19cu), (uint8_t)(0x3u));  /* 0058fe3e MOV byte ptr [ESP + 0x19c],0x3 */
    if (!c->eflags_cf) { c->eip = 0x58fe46u; recomp_jump(c, 0x590203u); return; }  /* 0058fe46 JAE 0x590203 */
    c->eip = 0x58fe46u; recomp_jump(c, 0x58fe4cu); return;
}
__attribute__((noinline)) void fn_0058fe4c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0058fe4c LEA ESP,dword ptr [ESP] */
    c->eip = 0x58fe4cu; recomp_jump(c, 0x58fe50u); return;
}
__attribute__((noinline)) void fn_0058fe50(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0058fe50 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 0058fe53 MOV EDX,dword ptr [ESI + 0x30] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + c->r[2]))) & 0xffu);  /* 0058fe56 MOV AL,byte ptr [ECX + EDX*0x1] */
    {   /* 0058fe59 CMP AL,0xd */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[1] + c->r[2]);  /* 0058fe5b LEA EDI,dword ptr [ECX + EDX*0x1] */
    if (!c->eflags_zf) { c->eip = 0x58fe5eu; recomp_jump(c, 0x58fe72u); return; }  /* 0058fe5e JNE 0x58fe72 */
    c->eip = 0x58fe5eu; recomp_jump(c, 0x58fe60u); return;
}
__attribute__((noinline)) void fn_0058fe60(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0x2cu)));  /* 0058fe60 FLD float ptr [EBX + 0x2c] */
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x48u)));  /* 0058fe63 FILD dword ptr [ESI + 0x48] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0058fe66 FSUB ST1 */
    {   /* 0058fe68 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fe6du);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x58fe68u; recomp_jump(c, 0x58fe6du); return;
}
__attribute__((noinline)) void fn_0058fe6d(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0058fe6d FSTP ST0 */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 0058fe6f MOV dword ptr [ESI + 0x48],EAX */
    c->eip = 0x58fe6fu; recomp_jump(c, 0x58fe72u); return;
}
__attribute__((noinline)) void fn_0058fe72(X86 *RECOMP_CTX c) {
    {   /* 0058fe72 CMP byte ptr [EDI],0xa */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd8(ad_), b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58fe75u; recomp_jump(c, 0x5901c7u); return; }  /* 0058fe75 JE 0x5901c7 */
    c->eip = 0x58fe75u; recomp_jump(c, 0x58fe7bu); return;
}
__attribute__((noinline)) void fn_0058fe7b(X86 *RECOMP_CTX c) {
    c->eip = 0x58fe7bu; recomp_jump(c, 0x58fe80u); return;  /* 0058fe7b JMP 0x58fe80 */
}
__attribute__((noinline)) void fn_0058fe80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0058fe80 MOV EAX,dword ptr [ESI + 0x30] */
    c->r[7] = rd32((c->r[6] + 0x34u));  /* 0058fe83 MOV EDI,dword ptr [ESI + 0x34] */
    {   /* 0058fe86 CMP EAX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x58fe88u; recomp_jump(c, 0x5901c7u); return; }  /* 0058fe88 JAE 0x5901c7 */
    c->eip = 0x58fe88u; recomp_jump(c, 0x58fe8eu); return;
}
__attribute__((noinline)) void fn_0058fe8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0058fe8e MOV ECX,dword ptr [ESI + 0x38] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + c->r[1]))) & 0xffu);  /* 0058fe91 MOV DL,byte ptr [EAX + ECX*0x1] */
    {   /* 0058fe94 CMP DL,0x2a */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x2au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58fe97u; recomp_jump(c, 0x59019bu); return; }  /* 0058fe97 JE 0x59019b */
    c->eip = 0x58fe97u; recomp_jump(c, 0x58fe9du); return;
}
__attribute__((noinline)) void fn_0058fe9d(X86 *RECOMP_CTX c) {
    {   /* 0058fe9d CMP DL,0x3c */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x58fea0u; recomp_jump(c, 0x58ff4cu); return; }  /* 0058fea0 JE 0x58ff4c */
    c->eip = 0x58fea0u; recomp_jump(c, 0x58fea6u); return;
}
__attribute__((noinline)) void fn_0058fea6(X86 *RECOMP_CTX c) {
    {   /* 0058fea6 CMP DL,0x20 */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x58fea9u; recomp_jump(c, 0x58feb4u); return; }  /* 0058fea9 JGE 0x58feb4 */
    c->eip = 0x58fea9u; recomp_jump(c, 0x58feabu); return;
}
__attribute__((noinline)) void fn_0058feab(X86 *RECOMP_CTX c) {
    {   /* 0058feab INC EAX */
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
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0058feac MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x58feafu; recomp_jump(c, 0x5901b7u); return;  /* 0058feaf JMP 0x5901b7 */
}
__attribute__((noinline)) void fn_0058feb4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 0058feb4 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0058feb8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0058feb9 MOV ECX,ESI */
    {   /* 0058febb CALL 0x58f770 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fec0u);
        recomp_call(c, 0x58f770u);
    }
    c->eip = 0x58febbu; recomp_jump(c, 0x58fec0u); return;
}
__attribute__((noinline)) void fn_0058fec0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x40u));  /* 0058fec0 MOV EDX,dword ptr [ESI + 0x40] */
    {   /* 0058fec3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4cu);  /* 0058fec5 LEA ECX,dword ptr [ESI + 0x4c] */
    {   /* 0058fec8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fec9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x38u);  /* 0058feca LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 0058fece PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0058fecf LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0058fed3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fed4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fed6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fed8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0058feda MOV ECX,EBX */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x500u));  /* 0058fedc MOV dword ptr [ESP + 0x4c],0x500 */
    {   /* 0058fee4 CALL 0x568890 */
        c->r[4] -= 4; wr32(c->r[4], 0x58fee9u);
        recomp_call(c, 0x568890u);
    }
    c->eip = 0x58fee4u; recomp_jump(c, 0x58fee9u); return;
}
__attribute__((noinline)) void fn_0058fee9(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x48u)));  /* 0058fee9 FILD dword ptr [ESI + 0x48] */
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x44u)));  /* 0058feec FILD dword ptr [ESI + 0x44] */
    c->r[7] = c->r[0];  /* 0058feef MOV EDI,EAX */
    c->r[2] = (c->r[7] + 0x13cu);  /* 0058fef1 LEA EDX,dword ptr [EDI + 0x13c] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0058fef7 MOV dword ptr [ESP + 0x24],0x0 */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0058feff MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0058ff03 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0058ff07 MOV EAX,dword ptr [ESP + 0x20] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0058ff0b MOV dword ptr [EDX],EAX */
    {   /* 0058ff0d FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0058ff11 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0058ff15 MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0058ff18 MOV dword ptr [EDX + 0x8],EAX */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0058ff1b MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0058ff1f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0058ff20 MOV ECX,EDI */
    {   /* 0058ff22 CALL 0x6f14d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x58ff27u);
        recomp_call(c, 0x6f14d0u);
    }
    c->eip = 0x58ff22u; recomp_jump(c, 0x58ff27u); return;
}
__attribute__((noinline)) void fn_0058ff27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0058ff27 MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 0058ff2a MOV EDX,dword ptr [ECX] */
    {   /* 0058ff2c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058ff2e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058ff2f CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x58ff35u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x58ff2fu; recomp_jump(c, 0x58ff35u); return;
}
__attribute__((noinline)) void fn_0058ff35(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0x2cu)));  /* 0058ff35 FLD float ptr [EBX + 0x2c] */
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x48u)));  /* 0058ff38 FILD dword ptr [ESI + 0x48] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0058ff3b FSUB ST1 */
    {   /* 0058ff3d CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x58ff42u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x58ff3du; recomp_jump(c, 0x58ff42u); return;
}
__attribute__((noinline)) void fn_0058ff42(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0058ff42 FSTP ST0 */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 0058ff44 MOV dword ptr [ESI + 0x48],EAX */
    c->eip = 0x58ff47u; recomp_jump(c, 0x5901b7u); return;  /* 0058ff47 JMP 0x5901b7 */
}
__attribute__((noinline)) void fn_0058ff4c(X86 *RECOMP_CTX c) {
    {   /* 0058ff4c INC EAX */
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
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0058ff4d MOV dword ptr [ESI + 0x30],EAX */
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + c->r[1])));  /* 0058ff50 MOVSX EDX,byte ptr [EAX + ECX*0x1] */
    {   /* 0058ff54 ADD EDX,-0x43 */
        uint32_t a_ = c->r[2], b_ = 0xffffffbdu;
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
    {   /* 0058ff57 CMP EDX,0x16 */
        uint32_t a_ = c->r[2], b_ = 0x16u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x58ff5au; recomp_jump(c, 0x59016du); return; }  /* 0058ff5a JA 0x59016d */
    c->eip = 0x58ff5au; recomp_jump(c, 0x58ff60u); return;
}
__attribute__((noinline)) void fn_0058ff60(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[2] + 0x59029cu)));  /* 0058ff60 MOVZX EDX,byte ptr [EDX + 0x59029c] */
    {   /* 0058ff67 JMP dword ptr [EDX*0x4 + 0x590280] */
        uint32_t t_ = rd32((c->r[2] * 4u + 0x590280u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0058ff6e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + c->r[1] + 0x2u))) & 0xffu);  /* 0058ff6e MOV DL,byte ptr [EAX + ECX*0x1 + 0x2] */
    {   /* 0058ff72 CMP DL,0x2b */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x2bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[0] + c->r[1] + 0x2u);  /* 0058ff75 LEA EDI,dword ptr [EAX + ECX*0x1 + 0x2] */
    if (!c->eflags_zf) { c->eip = 0x58ff79u; recomp_jump(c, 0x58ff95u); return; }  /* 0058ff79 JNE 0x58ff95 */
    c->eip = 0x58ff79u; recomp_jump(c, 0x58ff7bu); return;
}
__attribute__((noinline)) void fn_0058ff7b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] + c->r[1] + 0x3u);  /* 0058ff7b LEA EAX,dword ptr [EAX + ECX*0x1 + 0x3] */
    {   /* 0058ff7f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058ff80 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x58ff85u);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x58ff80u; recomp_jump(c, 0x58ff85u); return;
}
__attribute__((noinline)) void fn_0058ff85(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0058ff85 MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 0058ff88 ADD ESP,0x4 */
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
    {   /* 0058ff8b ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[1]));  /* 0058ff8d MOV dword ptr [ESI + 0x44],ECX */
    c->eip = 0x58ff90u; recomp_jump(c, 0x59016du); return;  /* 0058ff90 JMP 0x59016d */
}
__attribute__((noinline)) void fn_0058ff95(X86 *RECOMP_CTX c) {
    {   /* 0058ff95 CMP DL,0x2d */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58ff98u; recomp_jump(c, 0x58ffb4u); return; }  /* 0058ff98 JNE 0x58ffb4 */
    c->eip = 0x58ff98u; recomp_jump(c, 0x58ff9au); return;
}
__attribute__((noinline)) void fn_0058ff9a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + c->r[1] + 0x3u);  /* 0058ff9a LEA ECX,dword ptr [EAX + ECX*0x1 + 0x3] */
    {   /* 0058ff9e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058ff9f CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x58ffa4u);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x58ff9fu; recomp_jump(c, 0x58ffa4u); return;
}
__attribute__((noinline)) void fn_0058ffa4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0058ffa4 MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 0058ffa7 ADD ESP,0x4 */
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
    {   /* 0058ffaa SUB ECX,EAX */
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
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[1]));  /* 0058ffac MOV dword ptr [ESI + 0x44],ECX */
    c->eip = 0x58ffafu; recomp_jump(c, 0x59016du); return;  /* 0058ffaf JMP 0x59016d */
}
__attribute__((noinline)) void fn_0058ffb4(X86 *RECOMP_CTX c) {
    {   /* 0058ffb4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058ffb5 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x58ffbau);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x58ffb5u; recomp_jump(c, 0x58ffbau); return;
}
__attribute__((noinline)) void fn_0058ffba(X86 *RECOMP_CTX c) {
    {   /* 0058ffba ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[0]));  /* 0058ffbd MOV dword ptr [ESI + 0x44],EAX */
    c->eip = 0x58ffc0u; recomp_jump(c, 0x59016du); return;  /* 0058ffc0 JMP 0x59016d */
}
__attribute__((noinline)) void fn_0058ffc5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + c->r[1] + 0x2u))) & 0xffu);  /* 0058ffc5 MOV DL,byte ptr [EAX + ECX*0x1 + 0x2] */
    {   /* 0058ffc9 CMP DL,0x2b */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x2bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[0] + c->r[1] + 0x2u);  /* 0058ffcc LEA EDI,dword ptr [EAX + ECX*0x1 + 0x2] */
    if (!c->eflags_zf) { c->eip = 0x58ffd0u; recomp_jump(c, 0x58ffecu); return; }  /* 0058ffd0 JNE 0x58ffec */
    c->eip = 0x58ffd0u; recomp_jump(c, 0x58ffd2u); return;
}
__attribute__((noinline)) void fn_0058ffd2(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + c->r[1] + 0x3u);  /* 0058ffd2 LEA EDX,dword ptr [EAX + ECX*0x1 + 0x3] */
    {   /* 0058ffd6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058ffd7 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x58ffdcu);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x58ffd7u; recomp_jump(c, 0x58ffdcu); return;
}
__attribute__((noinline)) void fn_0058ffdc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 0058ffdc MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 0058ffdf ADD ESP,0x4 */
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
    {   /* 0058ffe2 SUB ECX,EAX */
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
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[1]));  /* 0058ffe4 MOV dword ptr [ESI + 0x48],ECX */
    c->eip = 0x58ffe7u; recomp_jump(c, 0x59016du); return;  /* 0058ffe7 JMP 0x59016d */
}
__attribute__((noinline)) void fn_0058ffec(X86 *RECOMP_CTX c) {
    {   /* 0058ffec CMP DL,0x2d */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x58ffefu; recomp_jump(c, 0x59000bu); return; }  /* 0058ffef JNE 0x59000b */
    c->eip = 0x58ffefu; recomp_jump(c, 0x58fff1u); return;
}
__attribute__((noinline)) void fn_0058fff1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] + c->r[1] + 0x3u);  /* 0058fff1 LEA EAX,dword ptr [EAX + ECX*0x1 + 0x3] */
    {   /* 0058fff5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0058fff6 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x58fffbu);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x58fff6u; recomp_jump(c, 0x58fffbu); return;
}
__attribute__((noinline)) void fn_0058fffb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 0058fffb MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 0058fffe ADD ESP,0x4 */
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
    {   /* 00590001 ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[1]));  /* 00590003 MOV dword ptr [ESI + 0x48],ECX */
    c->eip = 0x590006u; recomp_jump(c, 0x59016du); return;  /* 00590006 JMP 0x59016d */
}
bool unit_0058f0fc(X86* c, uint32_t va) {
    switch (va) {
    case 0x58f0fc: fn_0058f0fc(c); return true;
    case 0x58f10f: fn_0058f10f(c); return true;
    case 0x58f123: fn_0058f123(c); return true;
    case 0x58f131: fn_0058f131(c); return true;
    case 0x58f143: fn_0058f143(c); return true;
    case 0x58f163: fn_0058f163(c); return true;
    case 0x58f167: fn_0058f167(c); return true;
    case 0x58f169: fn_0058f169(c); return true;
    case 0x58f170: fn_0058f170(c); return true;
    case 0x58f17a: fn_0058f17a(c); return true;
    case 0x58f191: fn_0058f191(c); return true;
    case 0x58f1a5: fn_0058f1a5(c); return true;
    case 0x58f1ba: fn_0058f1ba(c); return true;
    case 0x58f1ca: fn_0058f1ca(c); return true;
    case 0x58f1cf: fn_0058f1cf(c); return true;
    case 0x58f1e5: fn_0058f1e5(c); return true;
    case 0x58f1f0: fn_0058f1f0(c); return true;
    case 0x58f225: fn_0058f225(c); return true;
    case 0x58f237: fn_0058f237(c); return true;
    case 0x58f240: fn_0058f240(c); return true;
    case 0x58f24c: fn_0058f24c(c); return true;
    case 0x58f25a: fn_0058f25a(c); return true;
    case 0x58f267: fn_0058f267(c); return true;
    case 0x58f276: fn_0058f276(c); return true;
    case 0x58f288: fn_0058f288(c); return true;
    case 0x58f28d: fn_0058f28d(c); return true;
    case 0x58f29a: fn_0058f29a(c); return true;
    case 0x58f2ba: fn_0058f2ba(c); return true;
    case 0x58f2bf: fn_0058f2bf(c); return true;
    case 0x58f2c4: fn_0058f2c4(c); return true;
    case 0x58f2c9: fn_0058f2c9(c); return true;
    case 0x58f2d0: fn_0058f2d0(c); return true;
    case 0x58f2f3: fn_0058f2f3(c); return true;
    case 0x58f2f7: fn_0058f2f7(c); return true;
    case 0x58f2f9: fn_0058f2f9(c); return true;
    case 0x58f300: fn_0058f300(c); return true;
    case 0x58f30a: fn_0058f30a(c); return true;
    case 0x58f314: fn_0058f314(c); return true;
    case 0x58f335: fn_0058f335(c); return true;
    case 0x58f354: fn_0058f354(c); return true;
    case 0x58f368: fn_0058f368(c); return true;
    case 0x58f36d: fn_0058f36d(c); return true;
    case 0x58f374: fn_0058f374(c); return true;
    case 0x58f37f: fn_0058f37f(c); return true;
    case 0x58f386: fn_0058f386(c); return true;
    case 0x58f38b: fn_0058f38b(c); return true;
    case 0x58f38d: fn_0058f38d(c); return true;
    case 0x58f392: fn_0058f392(c); return true;
    case 0x58f39a: fn_0058f39a(c); return true;
    case 0x58f3a6: fn_0058f3a6(c); return true;
    case 0x58f3ad: fn_0058f3ad(c); return true;
    case 0x58f3c2: fn_0058f3c2(c); return true;
    case 0x58f3c4: fn_0058f3c4(c); return true;
    case 0x58f3cb: fn_0058f3cb(c); return true;
    case 0x58f40f: fn_0058f40f(c); return true;
    case 0x58f416: fn_0058f416(c); return true;
    case 0x58f434: fn_0058f434(c); return true;
    case 0x58f43d: fn_0058f43d(c); return true;
    case 0x58f442: fn_0058f442(c); return true;
    case 0x58f44a: fn_0058f44a(c); return true;
    case 0x58f452: fn_0058f452(c); return true;
    case 0x58f454: fn_0058f454(c); return true;
    case 0x58f46a: fn_0058f46a(c); return true;
    case 0x58f4a0: fn_0058f4a0(c); return true;
    case 0x58f4a8: fn_0058f4a8(c); return true;
    case 0x58f510: fn_0058f510(c); return true;
    case 0x58f520: fn_0058f520(c); return true;
    case 0x58f554: fn_0058f554(c); return true;
    case 0x58f55e: fn_0058f55e(c); return true;
    case 0x58f565: fn_0058f565(c); return true;
    case 0x58f57a: fn_0058f57a(c); return true;
    case 0x58f580: fn_0058f580(c); return true;
    case 0x58f587: fn_0058f587(c); return true;
    case 0x58f58e: fn_0058f58e(c); return true;
    case 0x58f59d: fn_0058f59d(c); return true;
    case 0x58f5b0: fn_0058f5b0(c); return true;
    case 0x58f5bb: fn_0058f5bb(c); return true;
    case 0x58f5c4: fn_0058f5c4(c); return true;
    case 0x58f5cc: fn_0058f5cc(c); return true;
    case 0x58f5d2: fn_0058f5d2(c); return true;
    case 0x58f5e3: fn_0058f5e3(c); return true;
    case 0x58f5ea: fn_0058f5ea(c); return true;
    case 0x58f5f4: fn_0058f5f4(c); return true;
    case 0x58f60c: fn_0058f60c(c); return true;
    case 0x58f612: fn_0058f612(c); return true;
    case 0x58f619: fn_0058f619(c); return true;
    case 0x58f622: fn_0058f622(c); return true;
    case 0x58f623: fn_0058f623(c); return true;
    case 0x58f630: fn_0058f630(c); return true;
    case 0x58f637: fn_0058f637(c); return true;
    case 0x58f63e: fn_0058f63e(c); return true;
    case 0x58f650: fn_0058f650(c); return true;
    case 0x58f66a: fn_0058f66a(c); return true;
    case 0x58f66e: fn_0058f66e(c); return true;
    case 0x58f679: fn_0058f679(c); return true;
    case 0x58f67d: fn_0058f67d(c); return true;
    case 0x58f686: fn_0058f686(c); return true;
    case 0x58f68b: fn_0058f68b(c); return true;
    case 0x58f690: fn_0058f690(c); return true;
    case 0x58f697: fn_0058f697(c); return true;
    case 0x58f6d6: fn_0058f6d6(c); return true;
    case 0x58f6ec: fn_0058f6ec(c); return true;
    case 0x58f6f6: fn_0058f6f6(c); return true;
    case 0x58f700: fn_0058f700(c); return true;
    case 0x58f709: fn_0058f709(c); return true;
    case 0x58f70d: fn_0058f70d(c); return true;
    case 0x58f712: fn_0058f712(c); return true;
    case 0x58f717: fn_0058f717(c); return true;
    case 0x58f71c: fn_0058f71c(c); return true;
    case 0x58f721: fn_0058f721(c); return true;
    case 0x58f732: fn_0058f732(c); return true;
    case 0x58f737: fn_0058f737(c); return true;
    case 0x58f73c: fn_0058f73c(c); return true;
    case 0x58f750: fn_0058f750(c); return true;
    case 0x58f758: fn_0058f758(c); return true;
    case 0x58f75f: fn_0058f75f(c); return true;
    case 0x58f765: fn_0058f765(c); return true;
    case 0x58f768: fn_0058f768(c); return true;
    case 0x58f770: fn_0058f770(c); return true;
    case 0x58f794: fn_0058f794(c); return true;
    case 0x58f795: fn_0058f795(c); return true;
    case 0x58f79a: fn_0058f79a(c); return true;
    case 0x58f79f: fn_0058f79f(c); return true;
    case 0x58f7a4: fn_0058f7a4(c); return true;
    case 0x58f7ae: fn_0058f7ae(c); return true;
    case 0x58f7bb: fn_0058f7bb(c); return true;
    case 0x58f7be: fn_0058f7be(c); return true;
    case 0x58f7c3: fn_0058f7c3(c); return true;
    case 0x58f7c4: fn_0058f7c4(c); return true;
    case 0x58f7dc: fn_0058f7dc(c); return true;
    case 0x58f7ea: fn_0058f7ea(c); return true;
    case 0x58f800: fn_0058f800(c); return true;
    case 0x58f827: fn_0058f827(c); return true;
    case 0x58f830: fn_0058f830(c); return true;
    case 0x58f839: fn_0058f839(c); return true;
    case 0x58f9a3: fn_0058f9a3(c); return true;
    case 0x58f9b2: fn_0058f9b2(c); return true;
    case 0x58f9ba: fn_0058f9ba(c); return true;
    case 0x58f9bc: fn_0058f9bc(c); return true;
    case 0x58f9d2: fn_0058f9d2(c); return true;
    case 0x58f9e5: fn_0058f9e5(c); return true;
    case 0x58f9fa: fn_0058f9fa(c); return true;
    case 0x58fa04: fn_0058fa04(c); return true;
    case 0x58fa09: fn_0058fa09(c); return true;
    case 0x58fa11: fn_0058fa11(c); return true;
    case 0x58fa4c: fn_0058fa4c(c); return true;
    case 0x58fa5f: fn_0058fa5f(c); return true;
    case 0x58fa66: fn_0058fa66(c); return true;
    case 0x58fa82: fn_0058fa82(c); return true;
    case 0x58fa84: fn_0058fa84(c); return true;
    case 0x58fa9b: fn_0058fa9b(c); return true;
    case 0x58faa5: fn_0058faa5(c); return true;
    case 0x58fab8: fn_0058fab8(c); return true;
    case 0x58face: fn_0058face(c); return true;
    case 0x58fad2: fn_0058fad2(c); return true;
    case 0x58fad4: fn_0058fad4(c); return true;
    case 0x58fae9: fn_0058fae9(c); return true;
    case 0x58fb17: fn_0058fb17(c); return true;
    case 0x58fb26: fn_0058fb26(c); return true;
    case 0x58fb33: fn_0058fb33(c); return true;
    case 0x58fb41: fn_0058fb41(c); return true;
    case 0x58fb51: fn_0058fb51(c); return true;
    case 0x58fb58: fn_0058fb58(c); return true;
    case 0x58fb5c: fn_0058fb5c(c); return true;
    case 0x58fb5e: fn_0058fb5e(c); return true;
    case 0x58fb6f: fn_0058fb6f(c); return true;
    case 0x58fb8f: fn_0058fb8f(c); return true;
    case 0x58fb99: fn_0058fb99(c); return true;
    case 0x58fba9: fn_0058fba9(c); return true;
    case 0x58fbb0: fn_0058fbb0(c); return true;
    case 0x58fbb2: fn_0058fbb2(c); return true;
    case 0x58fbb4: fn_0058fbb4(c); return true;
    case 0x58fc17: fn_0058fc17(c); return true;
    case 0x58fc28: fn_0058fc28(c); return true;
    case 0x58fc34: fn_0058fc34(c); return true;
    case 0x58fc3f: fn_0058fc3f(c); return true;
    case 0x58fc49: fn_0058fc49(c); return true;
    case 0x58fc70: fn_0058fc70(c); return true;
    case 0x58fcb9: fn_0058fcb9(c); return true;
    case 0x58fccb: fn_0058fccb(c); return true;
    case 0x58fcd7: fn_0058fcd7(c); return true;
    case 0x58fcdc: fn_0058fcdc(c); return true;
    case 0x58fce6: fn_0058fce6(c); return true;
    case 0x58fd12: fn_0058fd12(c); return true;
    case 0x58fd1d: fn_0058fd1d(c); return true;
    case 0x58fd26: fn_0058fd26(c); return true;
    case 0x58fd2e: fn_0058fd2e(c); return true;
    case 0x58fd38: fn_0058fd38(c); return true;
    case 0x58fd4b: fn_0058fd4b(c); return true;
    case 0x58fd53: fn_0058fd53(c); return true;
    case 0x58fd55: fn_0058fd55(c); return true;
    case 0x58fd57: fn_0058fd57(c); return true;
    case 0x58fd6e: fn_0058fd6e(c); return true;
    case 0x58fdc1: fn_0058fdc1(c); return true;
    case 0x58fdcb: fn_0058fdcb(c); return true;
    case 0x58fde0: fn_0058fde0(c); return true;
    case 0x58fde7: fn_0058fde7(c); return true;
    case 0x58fdff: fn_0058fdff(c); return true;
    case 0x58fe01: fn_0058fe01(c); return true;
    case 0x58fe19: fn_0058fe19(c); return true;
    case 0x58fe21: fn_0058fe21(c); return true;
    case 0x58fe4c: fn_0058fe4c(c); return true;
    case 0x58fe50: fn_0058fe50(c); return true;
    case 0x58fe60: fn_0058fe60(c); return true;
    case 0x58fe6d: fn_0058fe6d(c); return true;
    case 0x58fe72: fn_0058fe72(c); return true;
    case 0x58fe7b: fn_0058fe7b(c); return true;
    case 0x58fe80: fn_0058fe80(c); return true;
    case 0x58fe8e: fn_0058fe8e(c); return true;
    case 0x58fe9d: fn_0058fe9d(c); return true;
    case 0x58fea6: fn_0058fea6(c); return true;
    case 0x58feab: fn_0058feab(c); return true;
    case 0x58feb4: fn_0058feb4(c); return true;
    case 0x58fec0: fn_0058fec0(c); return true;
    case 0x58fee9: fn_0058fee9(c); return true;
    case 0x58ff27: fn_0058ff27(c); return true;
    case 0x58ff35: fn_0058ff35(c); return true;
    case 0x58ff42: fn_0058ff42(c); return true;
    case 0x58ff4c: fn_0058ff4c(c); return true;
    case 0x58ff60: fn_0058ff60(c); return true;
    case 0x58ff6e: fn_0058ff6e(c); return true;
    case 0x58ff7b: fn_0058ff7b(c); return true;
    case 0x58ff85: fn_0058ff85(c); return true;
    case 0x58ff95: fn_0058ff95(c); return true;
    case 0x58ff9a: fn_0058ff9a(c); return true;
    case 0x58ffa4: fn_0058ffa4(c); return true;
    case 0x58ffb4: fn_0058ffb4(c); return true;
    case 0x58ffba: fn_0058ffba(c); return true;
    case 0x58ffc5: fn_0058ffc5(c); return true;
    case 0x58ffd2: fn_0058ffd2(c); return true;
    case 0x58ffdc: fn_0058ffdc(c); return true;
    case 0x58ffec: fn_0058ffec(c); return true;
    case 0x58fff1: fn_0058fff1(c); return true;
    case 0x58fffb: fn_0058fffb(c); return true;
    default: return false;
    }
}
