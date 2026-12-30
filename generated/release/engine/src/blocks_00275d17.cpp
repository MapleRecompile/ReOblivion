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
__attribute__((noinline)) void fn_00675d17(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 00675d17 MOV dword ptr [EDI],ESI */
    c->eip = 0x675d17u; recomp_jump(c, 0x675d19u); return;
}
__attribute__((noinline)) void fn_00675d19(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00675d19 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00675d1d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 00675d1e MOV EAX,ESI */
    {   /* 00675d20 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00675d21 MOV dword ptr FS:[0x0],ECX */
    {   /* 00675d28 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00675d29 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00675d2c RET 0x8 */
}
__attribute__((noinline)) void fn_00675d30(X86 *RECOMP_CTX c) {
    {   /* 00675d30 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675d32 PUSH 0x985726 */
        uint32_t v_ = 0x985726u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00675d37 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00675d3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00675d3e MOV dword ptr FS:[0x0],ESP */
    {   /* 00675d45 SUB ESP,0x8 */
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
    {   /* 00675d48 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 00675d49 MOV EBX,dword ptr [ESP + 0x24] */
    {   /* 00675d4d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675d4e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675d4f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00675d51 CMP EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[1];  /* 00675d53 MOV EDI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 00675d55 MOV dword ptr [ESP + 0xc],EDI */
    if (c->eflags_zf) { c->eip = 0x675d59u; recomp_jump(c, 0x675e30u); return; }  /* 00675d59 JE 0x675e30 */
    c->eip = 0x675d59u; recomp_jump(c, 0x675d5fu); return;
}
__attribute__((noinline)) void fn_00675d5f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x2cu);  /* 00675d5f LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 00675d63 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675d64 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 00675d65 MOV dword ptr [ESP + 0x34],ESI */
    {   /* 00675d69 CALL 0x675870 */
        c->r[4] -= 4; wr32(c->r[4], 0x675d6eu);
        recomp_call(c, 0x675870u);
    }
    c->eip = 0x675d69u; recomp_jump(c, 0x675d6eu); return;
}
__attribute__((noinline)) void fn_00675d6e(X86 *RECOMP_CTX c) {
    {   /* 00675d6e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x675d70u; recomp_jump(c, 0x675e30u); return; }  /* 00675d70 JE 0x675e30 */
    c->eip = 0x675d70u; recomp_jump(c, 0x675d76u); return;
}
__attribute__((noinline)) void fn_00675d76(X86 *RECOMP_CTX c) {
    {   /* 00675d76 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675d78 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x675d7du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x675d78u; recomp_jump(c, 0x675d7du); return;
}
__attribute__((noinline)) void fn_00675d7d(X86 *RECOMP_CTX c) {
    {   /* 00675d7d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00675d80 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00675d84 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 00675d86 MOV dword ptr [ESP + 0x1c],ESI */
    if (c->eflags_zf) { c->eip = 0x675d8au; recomp_jump(c, 0x675d97u); return; }  /* 00675d8a JE 0x675d97 */
    c->eip = 0x675d8au; recomp_jump(c, 0x675d8cu); return;
}
__attribute__((noinline)) void fn_00675d8c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00675d8c MOV ECX,EAX */
    {   /* 00675d8e CALL 0x6762a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x675d93u);
        recomp_call(c, 0x6762a0u);
    }
    c->eip = 0x675d8eu; recomp_jump(c, 0x675d93u); return;
}
__attribute__((noinline)) void fn_00675d93(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00675d93 MOV EDI,EAX */
    c->eip = 0x675d95u; recomp_jump(c, 0x675d99u); return;  /* 00675d95 JMP 0x675d99 */
}
__attribute__((noinline)) void fn_00675d97(X86 *RECOMP_CTX c) {
    {   /* 00675d97 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x675d97u; recomp_jump(c, 0x675d99u); return;
}
__attribute__((noinline)) void fn_00675d99(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00675d99 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 00675d9d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00675d9e MOV ECX,EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 00675da0 MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 00675da8 CALL 0x429d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x675dadu);
        recomp_call(c, 0x429d20u);
    }
    c->eip = 0x675da8u; recomp_jump(c, 0x675dadu); return;
}
__attribute__((noinline)) void fn_00675dad(X86 *RECOMP_CTX c) {
    {   /* 00675dad PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675daf CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x675db4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x675dafu; recomp_jump(c, 0x675db4u); return;
}
__attribute__((noinline)) void fn_00675db4(X86 *RECOMP_CTX c) {
    {   /* 00675db4 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00675db7 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 00675dbb CMP EAX,ESI */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 00675dbd MOV dword ptr [ESP + 0x1c],0x1 */
    if (c->eflags_zf) { c->eip = 0x675dc5u; recomp_jump(c, 0x675dd0u); return; }  /* 00675dc5 JE 0x675dd0 */
    c->eip = 0x675dc5u; recomp_jump(c, 0x675dc7u); return;
}
__attribute__((noinline)) void fn_00675dc7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00675dc7 MOV ECX,EAX */
    {   /* 00675dc9 CALL 0x6762a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x675dceu);
        recomp_call(c, 0x6762a0u);
    }
    c->eip = 0x675dc9u; recomp_jump(c, 0x675dceu); return;
}
__attribute__((noinline)) void fn_00675dce(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00675dce MOV ESI,EAX */
    c->eip = 0x675dceu; recomp_jump(c, 0x675dd0u); return;
}
__attribute__((noinline)) void fn_00675dd0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 00675dd0 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 00675dd4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00675dd5 MOV ECX,ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 00675dd7 MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 00675ddf CALL 0x429d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x675de4u);
        recomp_call(c, 0x429d20u);
    }
    c->eip = 0x675ddfu; recomp_jump(c, 0x675de4u); return;
}
__attribute__((noinline)) void fn_00675de4(X86 *RECOMP_CTX c) {
    {   /* 00675de4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00675de5 MOV ECX,ESI */
    {   /* 00675de7 CALL 0x66ad30 */
        c->r[4] -= 4; wr32(c->r[4], 0x675decu);
        recomp_call(c, 0x66ad30u);
    }
    c->eip = 0x675de7u; recomp_jump(c, 0x675decu); return;
}
__attribute__((noinline)) void fn_00675dec(X86 *RECOMP_CTX c) {
    {   /* 00675dec PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00675ded MOV ECX,EDI */
    {   /* 00675def CALL 0x66ad30 */
        c->r[4] -= 4; wr32(c->r[4], 0x675df4u);
        recomp_call(c, 0x66ad30u);
    }
    c->eip = 0x675defu; recomp_jump(c, 0x675df4u); return;
}
__attribute__((noinline)) void fn_00675df4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00675df4 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 00675df8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x675dfau; recomp_jump(c, 0x675e16u); return; }  /* 00675dfa JE 0x675e16 */
    c->eip = 0x675dfau; recomp_jump(c, 0x675dfcu); return;
}
__attribute__((noinline)) void fn_00675dfc(X86 *RECOMP_CTX c) {
    {   /* 00675dfc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675dfd CALL 0x66ad30 */
        c->r[4] -= 4; wr32(c->r[4], 0x675e02u);
        recomp_call(c, 0x66ad30u);
    }
    c->eip = 0x675dfdu; recomp_jump(c, 0x675e02u); return;
}
__attribute__((noinline)) void fn_00675e02(X86 *RECOMP_CTX c) {
    {   /* 00675e02 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00675e03 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00675e04 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00675e05 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00675e09 MOV dword ptr FS:[0x0],ECX */
    {   /* 00675e10 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00675e13 RET 0xc */
}
__attribute__((noinline)) void fn_00675e16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00675e16 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00675e1a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 00675e1b MOV dword ptr [EAX],ESI */
    {   /* 00675e1d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00675e1e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00675e1f MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00675e23 MOV dword ptr FS:[0x0],ECX */
    {   /* 00675e2a ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00675e2d RET 0xc */
}
__attribute__((noinline)) void fn_00675e30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00675e30 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 00675e34 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00675e35 MOV ECX,EDI */
    {   /* 00675e37 CALL 0x6757f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x675e3cu);
        recomp_call(c, 0x6757f0u);
    }
    c->eip = 0x675e37u; recomp_jump(c, 0x675e3cu); return;
}
__attribute__((noinline)) void fn_00675e3c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00675e3c MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00675e40 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00675e41 MOV ECX,EDI */
    {   /* 00675e43 CALL 0x6757f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x675e48u);
        recomp_call(c, 0x6757f0u);
    }
    c->eip = 0x675e43u; recomp_jump(c, 0x675e48u); return;
}
__attribute__((noinline)) void fn_00675e48(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00675e48 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00675e4c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00675e4d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00675e4e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00675e4f MOV dword ptr FS:[0x0],ECX */
    {   /* 00675e56 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00675e59 RET 0xc */
}
__attribute__((noinline)) void fn_00675e60(X86 *RECOMP_CTX c) {
    {   /* 00675e60 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675e62 PUSH 0x98573b */
        uint32_t v_ = 0x98573bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00675e67 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00675e6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00675e6e MOV dword ptr FS:[0x0],ESP */
    {   /* 00675e75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675e76 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 00675e77 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 00675e7b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 00675e7d MOV dword ptr [ESP + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x675e81u; recomp_jump(c, 0x675f7du); return; }  /* 00675e81 JE 0x675f7d */
    c->eip = 0x675e81u; recomp_jump(c, 0x675e87u); return;
}
__attribute__((noinline)) void fn_00675e87(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 00675e87 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 00675e8a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675e8b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675e8c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 00675e8d MOV ESI,dword ptr [ESP + 0x28] */
    {   /* 00675e91 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00675e93 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00675e95 MOV dword ptr [ESP + 0x24],EAX */
    if (c->eflags_zf) { c->eip = 0x675e99u; recomp_jump(c, 0x675eacu); return; }  /* 00675e99 JE 0x675eac */
    c->eip = 0x675e99u; recomp_jump(c, 0x675e9bu); return;
}
__attribute__((noinline)) void fn_00675e9b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x24u);  /* 00675e9b LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 00675e9f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675ea0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00675ea1 CALL 0x675870 */
        c->r[4] -= 4; wr32(c->r[4], 0x675ea6u);
        recomp_call(c, 0x675870u);
    }
    c->eip = 0x675ea1u; recomp_jump(c, 0x675ea6u); return;
}
__attribute__((noinline)) void fn_00675ea6(X86 *RECOMP_CTX c) {
    {   /* 00675ea6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x675ea8u; recomp_jump(c, 0x675eacu); return; }  /* 00675ea8 JE 0x675eac */
    c->eip = 0x675ea8u; recomp_jump(c, 0x675eaau); return;
}
bool unit_00675d17(X86* c, uint32_t va) {
    switch (va) {
    case 0x675d17: fn_00675d17(c); return true;
    case 0x675d19: fn_00675d19(c); return true;
    case 0x675d30: fn_00675d30(c); return true;
    case 0x675d5f: fn_00675d5f(c); return true;
    case 0x675d6e: fn_00675d6e(c); return true;
    case 0x675d76: fn_00675d76(c); return true;
    case 0x675d7d: fn_00675d7d(c); return true;
    case 0x675d8c: fn_00675d8c(c); return true;
    case 0x675d93: fn_00675d93(c); return true;
    case 0x675d97: fn_00675d97(c); return true;
    case 0x675d99: fn_00675d99(c); return true;
    case 0x675dad: fn_00675dad(c); return true;
    case 0x675db4: fn_00675db4(c); return true;
    case 0x675dc7: fn_00675dc7(c); return true;
    case 0x675dce: fn_00675dce(c); return true;
    case 0x675dd0: fn_00675dd0(c); return true;
    case 0x675de4: fn_00675de4(c); return true;
    case 0x675dec: fn_00675dec(c); return true;
    case 0x675df4: fn_00675df4(c); return true;
    case 0x675dfc: fn_00675dfc(c); return true;
    case 0x675e02: fn_00675e02(c); return true;
    case 0x675e16: fn_00675e16(c); return true;
    case 0x675e30: fn_00675e30(c); return true;
    case 0x675e3c: fn_00675e3c(c); return true;
    case 0x675e48: fn_00675e48(c); return true;
    case 0x675e60: fn_00675e60(c); return true;
    case 0x675e87: fn_00675e87(c); return true;
    case 0x675e9b: fn_00675e9b(c); return true;
    case 0x675ea6: fn_00675ea6(c); return true;
    default: return false;
    }
}
