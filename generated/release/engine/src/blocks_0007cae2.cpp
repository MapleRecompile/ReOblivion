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
__attribute__((noinline)) void fn_0047cae2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad8500u);  /* 0047cae2 MOV EDX,dword ptr [0xad8500] */
    {   /* 0047cae8 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0047caea MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0047caee POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wrf32(0xad84ecu, fto_float(c, ST(c, 0)));  /* 0047caef FST float ptr [0xad84ec] */
    c->r[0] = c->r[6];  /* 0047caf5 MOV EAX,ESI */
    {   /* 0047caf7 FSUB float ptr [0xad8500] */
        double v_ = (double)rdf32(0xad8500u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0047cafd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(0xad2048u, (uint32_t)(c->r[2]));  /* 0047cafe MOV dword ptr [0xad2048],EDX */
    {   /* 0047cb04 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wrf32(0xad84e8u, fto_float(c, ST(c, 0)));  /* 0047cb05 FST float ptr [0xad84e8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047cb0b MOV dword ptr FS:[0x0],ECX */
    {   /* 0047cb12 FSTP float ptr [0xad2044] */
        wrf32(0xad2044u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0047cb18 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047cb1b RET */
}
__attribute__((noinline)) void fn_0047cb20(X86 *RECOMP_CTX c) {
    {   /* 0047cb20 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cb22 PUSH 0x977da8 */
        uint32_t v_ = 0x977da8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0047cb27 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0047cb2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0047cb2e MOV dword ptr FS:[0x0],ESP */
    {   /* 0047cb35 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cb36 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047cb37 MOV ESI,ECX */
    {   /* 0047cb39 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0047cb3a MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0x9f9484u));  /* 0047cb3e MOV dword ptr [ESI],0x9f9484 */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0047cb44 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0047cb4c CALL 0x4015f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cb51u);
        recomp_call(c, 0x4015f0u);
    }
    c->eip = 0x47cb4cu; recomp_jump(c, 0x47cb51u); return;
}
__attribute__((noinline)) void fn_0047cb51(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0047cb51 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0047cb54 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cb56u; recomp_jump(c, 0x47cb75u); return; }  /* 0047cb56 JE 0x47cb75 */
    c->eip = 0x47cb56u; recomp_jump(c, 0x47cb58u); return;
}
__attribute__((noinline)) void fn_0047cb58(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 0047cb58 MOV ECX,dword ptr [EAX + -0x4] */
    c->r[7] = (c->r[0] + 0xfffffffcu);  /* 0047cb5b LEA EDI,dword ptr [EAX + -0x4] */
    {   /* 0047cb5e PUSH 0x47c6a0 */
        uint32_t v_ = 0x47c6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cb63 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cb64 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cb66 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cb67 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x47cb6cu);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x47cb67u; recomp_jump(c, 0x47cb6cu); return;
}
__attribute__((noinline)) void fn_0047cb6c(X86 *RECOMP_CTX c) {
    {   /* 0047cb6c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cb6d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cb72u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47cb6du; recomp_jump(c, 0x47cb72u); return;
}
__attribute__((noinline)) void fn_0047cb72(X86 *RECOMP_CTX c) {
    {   /* 0047cb72 ADD ESP,0x4 */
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
    c->eip = 0x47cb72u; recomp_jump(c, 0x47cb75u); return;
}
__attribute__((noinline)) void fn_0047cb75(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xad8578u);  /* 0047cb75 MOV EDI,dword ptr [0xad8578] */
    {   /* 0047cb7b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cb7du; recomp_jump(c, 0x47cba3u); return; }  /* 0047cb7d JE 0x47cba3 */
    c->eip = 0x47cb7du; recomp_jump(c, 0x47cb7fu); return;
}
__attribute__((noinline)) void fn_0047cb7f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0047cb7f LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0047cb82 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cb83 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x47cb89u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47cb83u; recomp_jump(c, 0x47cb89u); return;
}
__attribute__((noinline)) void fn_0047cb89(X86 *RECOMP_CTX c) {
    {   /* 0047cb89 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cb8bu; recomp_jump(c, 0x47cb99u); return; }  /* 0047cb8b JNE 0x47cb99 */
    c->eip = 0x47cb8bu; recomp_jump(c, 0x47cb8du); return;
}
__attribute__((noinline)) void fn_0047cb8d(X86 *RECOMP_CTX c) {
    {   /* 0047cb8d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cb8fu; recomp_jump(c, 0x47cb99u); return; }  /* 0047cb8f JE 0x47cb99 */
    c->eip = 0x47cb8fu; recomp_jump(c, 0x47cb91u); return;
}
__attribute__((noinline)) void fn_0047cb91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0047cb91 MOV EAX,dword ptr [EDI] */
    {   /* 0047cb93 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047cb95 MOV ECX,EDI */
    {   /* 0047cb97 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x47cb99u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47cb97u; recomp_jump(c, 0x47cb99u); return;
}
__attribute__((noinline)) void fn_0047cb99(X86 *RECOMP_CTX c) {
    wr32(0xad8578u, (uint32_t)(0x0u));  /* 0047cb99 MOV dword ptr [0xad8578],0x0 */
    c->eip = 0x47cb99u; recomp_jump(c, 0x47cba3u); return;
}
__attribute__((noinline)) void fn_0047cba3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047cba3 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0047cba5 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0047cbad CALL 0x47ab70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cbb2u);
        recomp_call(c, 0x47ab70u);
    }
    c->eip = 0x47cbadu; recomp_jump(c, 0x47cbb2u); return;
}
__attribute__((noinline)) void fn_0047cbb2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047cbb2 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0047cbb6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047cbb7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047cbb8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047cbbf ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0047cbc2 RET */
}
__attribute__((noinline)) void fn_0047cbd0(X86 *RECOMP_CTX c) {
    {   /* 0047cbd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047cbd1 MOV ESI,ECX */
    {   /* 0047cbd3 CALL 0x47cb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cbd8u);
        recomp_call(c, 0x47cb20u);
    }
    c->eip = 0x47cbd3u; recomp_jump(c, 0x47cbd8u); return;
}
__attribute__((noinline)) void fn_0047cbd8(X86 *RECOMP_CTX c) {
    {   /* 0047cbd8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cbddu; recomp_jump(c, 0x47cbe8u); return; }  /* 0047cbdd JE 0x47cbe8 */
    c->eip = 0x47cbddu; recomp_jump(c, 0x47cbdfu); return;
}
__attribute__((noinline)) void fn_0047cbdf(X86 *RECOMP_CTX c) {
    {   /* 0047cbdf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cbe0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cbe5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47cbe0u; recomp_jump(c, 0x47cbe5u); return;
}
__attribute__((noinline)) void fn_0047cbe5(X86 *RECOMP_CTX c) {
    {   /* 0047cbe5 ADD ESP,0x4 */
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
    c->eip = 0x47cbe5u; recomp_jump(c, 0x47cbe8u); return;
}
__attribute__((noinline)) void fn_0047cbe8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0047cbe8 MOV EAX,ESI */
    {   /* 0047cbea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0047cbeb RET 0x4 */
}
__attribute__((noinline)) void fn_0047cbf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0047cbf0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0047cbf6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cbf8 PUSH 0x977dc8 */
        uint32_t v_ = 0x977dc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cbfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0047cbfe MOV dword ptr FS:[0x0],ESP */
    {   /* 0047cc05 SUB ESP,0x18 */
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
    {   /* 0047cc08 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cc09 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 0047cc0a MOV EDI,dword ptr [ESP + 0x30] */
    c->r[6] = c->r[1];  /* 0047cc0e MOV ESI,ECX */
    c->r[1] = c->r[7];  /* 0047cc10 MOV ECX,EDI */
    {   /* 0047cc12 CALL 0x5f7b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cc17u);
        recomp_call(c, 0x5f7b30u);
    }
    c->eip = 0x47cc12u; recomp_jump(c, 0x47cc17u); return;
}
__attribute__((noinline)) void fn_0047cc17(X86 *RECOMP_CTX c) {
    {   /* 0047cc17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cc19u; recomp_jump(c, 0x47cc47u); return; }  /* 0047cc19 JE 0x47cc47 */
    c->eip = 0x47cc19u; recomp_jump(c, 0x47cc1bu); return;
}
__attribute__((noinline)) void fn_0047cc1b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0047cc1b MOV EAX,dword ptr [ESP + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0047cc1f MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0047cc23 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cc24 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047cc25 MOV ECX,EDI */
    {   /* 0047cc27 CALL 0x5f7b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cc2cu);
        recomp_call(c, 0x5f7b30u);
    }
    c->eip = 0x47cc27u; recomp_jump(c, 0x47cc2cu); return;
}
__attribute__((noinline)) void fn_0047cc2c(X86 *RECOMP_CTX c) {
    {   /* 0047cc2c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047cc2d MOV ECX,ESI */
    {   /* 0047cc2f CALL 0x47cbf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cc34u);
        recomp_call(c, 0x47cbf0u);
    }
    c->eip = 0x47cc2fu; recomp_jump(c, 0x47cc34u); return;
}
__attribute__((noinline)) void fn_0047cc34(X86 *RECOMP_CTX c) {
    {   /* 0047cc34 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047cc35 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0047cc36 MOV ECX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047cc3a MOV dword ptr FS:[0x0],ECX */
    {   /* 0047cc41 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047cc44 RET 0xc */
}
__attribute__((noinline)) void fn_0047cc47(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad5e04u);  /* 0047cc47 MOV EAX,dword ptr [0xad5e04] */
    {   /* 0047cc4c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cc4d XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047cc4f CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x47cc51u; recomp_jump(c, 0x47ccf1u); return; }  /* 0047cc51 JE 0x47ccf1 */
    c->eip = 0x47cc51u; recomp_jump(c, 0x47cc57u); return;
}
__attribute__((noinline)) void fn_0047cc57(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x14u));  /* 0047cc57 MOV ESI,dword ptr [EAX + 0x14] */
    {   /* 0047cc5a CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x47cc5cu; recomp_jump(c, 0x47ccf1u); return; }  /* 0047cc5c JE 0x47ccf1 */
    c->eip = 0x47cc5cu; recomp_jump(c, 0x47cc62u); return;
}
__attribute__((noinline)) void fn_0047cc62(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 0047cc62 MOV dword ptr [ESP + 0xc],EBX */
    wr16((c->r[4] + 0x10u), (uint16_t)((uint16_t)c->r[3]));  /* 0047cc66 MOV word ptr [ESP + 0x10],BX */
    wr16((c->r[4] + 0x12u), (uint16_t)((uint16_t)c->r[3]));  /* 0047cc6b MOV word ptr [ESP + 0x12],BX */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0047cc70 MOV EDX,dword ptr [ESP + 0x3c] */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0047cc74 MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 0047cc78 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[7]);  /* 0047cc79 MOV EDX,dword ptr [EDI] */
    {   /* 0047cc7b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0047cc7c MOV ECX,EDI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0047cc7e MOV dword ptr [ESP + 0x34],EBX */
    {   /* 0047cc82 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x47cc88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47cc82u; recomp_jump(c, 0x47cc88u); return;
}
__attribute__((noinline)) void fn_0047cc88(X86 *RECOMP_CTX c) {
    {   /* 0047cc88 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0047cc89 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0047cc8d PUSH 0x9f94ac */
        uint32_t v_ = 0x9f94acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cc92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cc93 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cc98u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x47cc93u; recomp_jump(c, 0x47cc98u); return;
}
__attribute__((noinline)) void fn_0047cc98(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x11cu))) & 0xffu);  /* 0047cc98 MOV AL,byte ptr [ESI + 0x11c] */
    {   /* 0047cc9e ADD ESP,0x14 */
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
    {   /* 0047cca1 CMP AL,BL */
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
    if (!c->eflags_zf) { c->eip = 0x47cca3u; recomp_jump(c, 0x47ccacu); return; }  /* 0047cca3 JNE 0x47ccac */
    c->eip = 0x47cca3u; recomp_jump(c, 0x47cca5u); return;
}
__attribute__((noinline)) void fn_0047cca5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0047cca5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0047cca9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47ccaau; recomp_jump(c, 0x47cce9u); return;  /* 0047ccaa JMP 0x47cce9 */
}
__attribute__((noinline)) void fn_0047ccac(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0047ccac MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0047ccb0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ccb2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0047ccb3 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0047ccb7 CALL 0x70a730 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ccbcu);
        recomp_call(c, 0x70a730u);
    }
    c->eip = 0x47ccb7u; recomp_jump(c, 0x47ccbcu); return;
}
__attribute__((noinline)) void fn_0047ccbc(X86 *RECOMP_CTX c) {
    {   /* 0047ccbc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ccbd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0047ccbe LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0047ccc2 CALL 0x70a730 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ccc7u);
        recomp_call(c, 0x70a730u);
    }
    c->eip = 0x47ccc2u; recomp_jump(c, 0x47ccc7u); return;
}
__attribute__((noinline)) void fn_0047ccc7(X86 *RECOMP_CTX c) {
    {   /* 0047ccc7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0047ccc8 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0047cccc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0047cccd LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0047ccd1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ccd2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ccd3 CALL 0x42bf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x47ccd8u);
        recomp_call(c, 0x42bf70u);
    }
    c->eip = 0x47ccd3u; recomp_jump(c, 0x47ccd8u); return;
}
__attribute__((noinline)) void fn_0047ccd8(X86 *RECOMP_CTX c) {
    {   /* 0047ccd8 ADD ESP,0x10 */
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
    {   /* 0047ccdb CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x47ccddu; recomp_jump(c, 0x47cce8u); return; }  /* 0047ccdd JE 0x47cce8 */
    c->eip = 0x47ccddu; recomp_jump(c, 0x47ccdfu); return;
}
__attribute__((noinline)) void fn_0047ccdf(X86 *RECOMP_CTX c) {
    {   /* 0047ccdf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cce0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047cce1 MOV ECX,ESI */
    {   /* 0047cce3 CALL 0x430e00 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cce8u);
        recomp_call(c, 0x430e00u);
    }
    c->eip = 0x47cce3u; recomp_jump(c, 0x47cce8u); return;
}
__attribute__((noinline)) void fn_0047cce8(X86 *RECOMP_CTX c) {
    {   /* 0047cce8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47cce8u; recomp_jump(c, 0x47cce9u); return;
}
__attribute__((noinline)) void fn_0047cce9(X86 *RECOMP_CTX c) {
    {   /* 0047cce9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cceeu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x47cce9u; recomp_jump(c, 0x47cceeu); return;
}
__attribute__((noinline)) void fn_0047ccee(X86 *RECOMP_CTX c) {
    {   /* 0047ccee ADD ESP,0x4 */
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
    c->eip = 0x47cceeu; recomp_jump(c, 0x47ccf1u); return;
}
__attribute__((noinline)) void fn_0047ccf1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0047ccf1 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0047ccf5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0047ccf6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0047ccf7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0047ccf8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0047ccff ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0047cd02 RET 0xc */
}
__attribute__((noinline)) void fn_0047cd10(X86 *RECOMP_CTX c) {
    {   /* 0047cd10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cd12 PUSH 0x977deb */
        uint32_t v_ = 0x977debu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0047cd17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0047cd1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0047cd1e MOV dword ptr FS:[0x0],ESP */
    {   /* 0047cd25 SUB ESP,0x20 */
        uint32_t a_ = c->r[4], b_ = 0x20u;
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad84f8u)) & 0xffu);  /* 0047cd28 MOV AL,byte ptr [0xad84f8] */
    {   /* 0047cd2d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047cd2f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0047cd30 MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0047cd32 MOV dword ptr [ESP + 0x8],ESI */
    if (c->eflags_zf) { c->eip = 0x47cd36u; recomp_jump(c, 0x47cd4bu); return; }  /* 0047cd36 JE 0x47cd4b */
    c->eip = 0x47cd36u; recomp_jump(c, 0x47cd38u); return;
}
__attribute__((noinline)) void fn_0047cd38(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8510u);  /* 0047cd38 MOV ECX,dword ptr [0xad8510] */
    c->r[0] = rd32(0xad8568u);  /* 0047cd3e MOV EAX,dword ptr [0xad8568] */
    wr32(0xad84f4u, (uint32_t)(c->r[1]));  /* 0047cd43 MOV dword ptr [0xad84f4],ECX */
    c->eip = 0x47cd49u; recomp_jump(c, 0x47cd5cu); return;  /* 0047cd49 JMP 0x47cd5c */
}
__attribute__((noinline)) void fn_0047cd4b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad8554u);  /* 0047cd4b MOV EDX,dword ptr [0xad8554] */
    c->r[0] = rd32(0xad8544u);  /* 0047cd51 MOV EAX,dword ptr [0xad8544] */
    wr32(0xad84f4u, (uint32_t)(c->r[2]));  /* 0047cd56 MOV dword ptr [0xad84f4],EDX */
    c->eip = 0x47cd56u; recomp_jump(c, 0x47cd5cu); return;
}
__attribute__((noinline)) void fn_0047cd5c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xb4f39cu)) & 0xffu);  /* 0047cd5c MOV CL,byte ptr [0xb4f39c] */
    {   /* 0047cd62 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xad84f0u, (uint32_t)(c->r[0]));  /* 0047cd64 MOV dword ptr [0xad84f0],EAX */
    if (c->eflags_zf) { c->eip = 0x47cd69u; recomp_jump(c, 0x47d287u); return; }  /* 0047cd69 JE 0x47d287 */
    c->eip = 0x47cd69u; recomp_jump(c, 0x47cd6fu); return;
}
__attribute__((noinline)) void fn_0047cd6f(X86 *RECOMP_CTX c) {
    {   /* 0047cd6f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cd71u; recomp_jump(c, 0x47d287u); return; }  /* 0047cd71 JE 0x47d287 */
    c->eip = 0x47cd71u; recomp_jump(c, 0x47cd77u); return;
}
__attribute__((noinline)) void fn_0047cd77(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb650u)) & 0xffu);  /* 0047cd77 MOV AL,byte ptr [0xadb650] */
    {   /* 0047cd7c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cd7eu; recomp_jump(c, 0x47cd8du); return; }  /* 0047cd7e JNE 0x47cd8d */
    c->eip = 0x47cd7eu; recomp_jump(c, 0x47cd80u); return;
}
__attribute__((noinline)) void fn_0047cd80(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb680u)) & 0xffu);  /* 0047cd80 MOV AL,byte ptr [0xadb680] */
    {   /* 0047cd85 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cd87u; recomp_jump(c, 0x47d287u); return; }  /* 0047cd87 JE 0x47d287 */
    c->eip = 0x47cd87u; recomp_jump(c, 0x47cd8du); return;
}
__attribute__((noinline)) void fn_0047cd8d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0047cd8d MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0047cd91 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cd93u; recomp_jump(c, 0x47d287u); return; }  /* 0047cd93 JE 0x47d287 */
    c->eip = 0x47cd93u; recomp_jump(c, 0x47cd99u); return;
}
__attribute__((noinline)) void fn_0047cd99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51b0u);  /* 0047cd99 MOV EAX,dword ptr [0xad51b0] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 0047cd9e MOV ECX,dword ptr [EAX + 0x24] */
    c->r[0] = rd32((c->r[0] + 0x20u));  /* 0047cda1 MOV EAX,dword ptr [EAX + 0x20] */
    c->r[2] = rd32(c->r[6]);  /* 0047cda4 MOV EDX,dword ptr [ESI] */
    {   /* 0047cda6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047cda7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0047cda8 MOV ECX,ESI */
    {   /* 0047cdaa CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x47cdadu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47cdaau; recomp_jump(c, 0x47cdadu); return;
}
__attribute__((noinline)) void fn_0047cdad(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0047cdad MOV ECX,ESI */
    {   /* 0047cdaf CALL 0x47c4b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cdb4u);
        recomp_call(c, 0x47c4b0u);
    }
    c->eip = 0x47cdafu; recomp_jump(c, 0x47cdb4u); return;
}
__attribute__((noinline)) void fn_0047cdb4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad8578u);  /* 0047cdb4 MOV EAX,dword ptr [0xad8578] */
    {   /* 0047cdb9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x47cdbbu; recomp_jump(c, 0x47cdeeu); return; }  /* 0047cdbb JNE 0x47cdee */
    c->eip = 0x47cdbbu; recomp_jump(c, 0x47cdbdu); return;
}
__attribute__((noinline)) void fn_0047cdbd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51b0u);  /* 0047cdbd MOV EAX,dword ptr [0xad51b0] */
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 0047cdc2 MOV EAX,dword ptr [EAX + 0x10] */
    c->r[0] = rd32((c->r[0] + 0x104u));  /* 0047cdc5 MOV EAX,dword ptr [EAX + 0x104] */
    {   /* 0047cdcb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0047cdcd MOV ECX,EAX */
    {   /* 0047cdcf CALL 0x405090 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cdd4u);
        recomp_call(c, 0x405090u);
    }
    c->eip = 0x47cdcfu; recomp_jump(c, 0x47cdd4u); return;
}
__attribute__((noinline)) void fn_0047cdd4(X86 *RECOMP_CTX c) {
    {   /* 0047cdd4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47cdd6u; recomp_jump(c, 0x47cde2u); return; }  /* 0047cdd6 JE 0x47cde2 */
    c->eip = 0x47cdd6u; recomp_jump(c, 0x47cdd8u); return;
}
__attribute__((noinline)) void fn_0047cdd8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0047cdd8 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0047cdda MOV ECX,EAX */
    {   /* 0047cddc CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x47cddfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x47cddcu; recomp_jump(c, 0x47cddfu); return;
}
__attribute__((noinline)) void fn_0047cddf(X86 *RECOMP_CTX c) {
    {   /* 0047cddf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47cde0u; recomp_jump(c, 0x47cde4u); return;  /* 0047cde0 JMP 0x47cde4 */
}
__attribute__((noinline)) void fn_0047cde2(X86 *RECOMP_CTX c) {
    {   /* 0047cde2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x47cde2u; recomp_jump(c, 0x47cde4u); return;
}
__attribute__((noinline)) void fn_0047cde4(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad8578u;  /* 0047cde4 MOV ECX,0xad8578 */
    {   /* 0047cde9 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x47cdeeu);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x47cde9u; recomp_jump(c, 0x47cdeeu); return;
}
__attribute__((noinline)) void fn_0047cdee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad84c0u);  /* 0047cdee MOV EAX,dword ptr [0xad84c0] */
    c->r[1] = rd32(0xad84f0u);  /* 0047cdf3 MOV ECX,dword ptr [0xad84f0] */
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 0047cdf9 SHR EAX,0x1 */
    {   /* 0047cdfb ADD ECX,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0047cdfd MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0047ce01 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0047ce04 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047ce05 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0047ce07 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0047ce09 MOV dword ptr [ESP + 0x20],ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 0047ce0d MOV dword ptr [ESP + 0x1c],EBP */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x47ce11u; recomp_jump(c, 0x47d1e3u); return; }  /* 0047ce11 JBE 0x47d1e3 */
    c->eip = 0x47ce11u; recomp_jump(c, 0x47ce17u); return;
}
__attribute__((noinline)) void fn_0047ce17(X86 *RECOMP_CTX c) {
    {   /* 0047ce17 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0047ce18 MOV dword ptr [ESP + 0x18],ECX */
    {   /* 0047ce1c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[1];  /* 0047ce1d LEA ECX,dword ptr [ECX] */
    c->eip = 0x47ce1du; recomp_jump(c, 0x47ce20u); return;
}
__attribute__((noinline)) void fn_0047ce20(X86 *RECOMP_CTX c) {
    {   /* 0047ce20 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0047ce22 MOV dword ptr [ESP + 0x10],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x47ce2au; recomp_jump(c, 0x47d1c4u); return; }  /* 0047ce2a JBE 0x47d1c4 */
    c->eip = 0x47ce2au; recomp_jump(c, 0x47ce30u); return;
}
__attribute__((noinline)) void fn_0047ce30(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0047ce30 MOV EDX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0047ce34 MOV dword ptr [ESP + 0x18],EDX */
    c->eip = 0x47ce38u; recomp_jump(c, 0x47ce40u); return;  /* 0047ce38 JMP 0x47ce40 */
}
__attribute__((noinline)) void fn_0047ce40(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0047ce40 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[5]);  /* 0047ce44 IMUL EAX,EBP */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0047ce47 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[6] = rd32((c->r[1] + 0x10u));  /* 0047ce4b MOV ESI,dword ptr [ECX + 0x10] */
    c->r[7] = rd32(0xad8544u);  /* 0047ce4e MOV EDI,dword ptr [0xad8544] */
    {   /* 0047ce54 ADD EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0047ce56 SHL EAX,0x4 */
    {   /* 0047ce59 ADD EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    {   /* 0047ce5b CMP EBP,EDI */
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
    c->r[6] = c->r[0];  /* 0047ce5d MOV ESI,EAX */
    if (c->eflags_cf) { c->eip = 0x47ce5fu; recomp_jump(c, 0x47ceacu); return; }  /* 0047ce5f JB 0x47ceac */
    c->eip = 0x47ce5fu; recomp_jump(c, 0x47ce61u); return;
}
__attribute__((noinline)) void fn_0047ce61(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad84c0u);  /* 0047ce61 MOV EAX,dword ptr [0xad84c0] */
    {   /* 0047ce66 ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 0047ce68 CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x47ce6au; recomp_jump(c, 0x47ceacu); return; }  /* 0047ce6a JAE 0x47ceac */
    c->eip = 0x47ce6au; recomp_jump(c, 0x47ce6cu); return;
}
__attribute__((noinline)) void fn_0047ce6c(X86 *RECOMP_CTX c) {
    {   /* 0047ce6c CMP EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x47ce6eu; recomp_jump(c, 0x47ceacu); return; }  /* 0047ce6e JB 0x47ceac */
    c->eip = 0x47ce6eu; recomp_jump(c, 0x47ce70u); return;
}
__attribute__((noinline)) void fn_0047ce70(X86 *RECOMP_CTX c) {
    {   /* 0047ce70 CMP EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x47ce72u; recomp_jump(c, 0x47ceacu); return; }  /* 0047ce72 JAE 0x47ceac */
    c->eip = 0x47ce72u; recomp_jump(c, 0x47ce74u); return;
}
__attribute__((noinline)) void fn_0047ce74(X86 *RECOMP_CTX c) {
    {   /* 0047ce74 CMP byte ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x47ce77u; recomp_jump(c, 0x47ceacu); return; }  /* 0047ce77 JE 0x47ceac */
    c->eip = 0x47ce77u; recomp_jump(c, 0x47ce79u); return;
}
__attribute__((noinline)) void fn_0047ce79(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0047ce79 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0047ce7c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x47ce7eu; recomp_jump(c, 0x47ce87u); return; }  /* 0047ce7e JE 0x47ce87 */
    c->eip = 0x47ce7eu; recomp_jump(c, 0x47ce80u); return;
}
__attribute__((noinline)) void fn_0047ce80(X86 *RECOMP_CTX c) {
    {   /* 0047ce80 OR byte ptr [EAX + 0x100],0x1 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x47ce80u; recomp_jump(c, 0x47ce87u); return;
}
bool unit_0047cae2(X86* c, uint32_t va) {
    switch (va) {
    case 0x47cae2: fn_0047cae2(c); return true;
    case 0x47cb20: fn_0047cb20(c); return true;
    case 0x47cb51: fn_0047cb51(c); return true;
    case 0x47cb58: fn_0047cb58(c); return true;
    case 0x47cb6c: fn_0047cb6c(c); return true;
    case 0x47cb72: fn_0047cb72(c); return true;
    case 0x47cb75: fn_0047cb75(c); return true;
    case 0x47cb7f: fn_0047cb7f(c); return true;
    case 0x47cb89: fn_0047cb89(c); return true;
    case 0x47cb8d: fn_0047cb8d(c); return true;
    case 0x47cb91: fn_0047cb91(c); return true;
    case 0x47cb99: fn_0047cb99(c); return true;
    case 0x47cba3: fn_0047cba3(c); return true;
    case 0x47cbb2: fn_0047cbb2(c); return true;
    case 0x47cbd0: fn_0047cbd0(c); return true;
    case 0x47cbd8: fn_0047cbd8(c); return true;
    case 0x47cbdf: fn_0047cbdf(c); return true;
    case 0x47cbe5: fn_0047cbe5(c); return true;
    case 0x47cbe8: fn_0047cbe8(c); return true;
    case 0x47cbf0: fn_0047cbf0(c); return true;
    case 0x47cc17: fn_0047cc17(c); return true;
    case 0x47cc1b: fn_0047cc1b(c); return true;
    case 0x47cc2c: fn_0047cc2c(c); return true;
    case 0x47cc34: fn_0047cc34(c); return true;
    case 0x47cc47: fn_0047cc47(c); return true;
    case 0x47cc57: fn_0047cc57(c); return true;
    case 0x47cc62: fn_0047cc62(c); return true;
    case 0x47cc88: fn_0047cc88(c); return true;
    case 0x47cc98: fn_0047cc98(c); return true;
    case 0x47cca5: fn_0047cca5(c); return true;
    case 0x47ccac: fn_0047ccac(c); return true;
    case 0x47ccbc: fn_0047ccbc(c); return true;
    case 0x47ccc7: fn_0047ccc7(c); return true;
    case 0x47ccd8: fn_0047ccd8(c); return true;
    case 0x47ccdf: fn_0047ccdf(c); return true;
    case 0x47cce8: fn_0047cce8(c); return true;
    case 0x47cce9: fn_0047cce9(c); return true;
    case 0x47ccee: fn_0047ccee(c); return true;
    case 0x47ccf1: fn_0047ccf1(c); return true;
    case 0x47cd10: fn_0047cd10(c); return true;
    case 0x47cd38: fn_0047cd38(c); return true;
    case 0x47cd4b: fn_0047cd4b(c); return true;
    case 0x47cd5c: fn_0047cd5c(c); return true;
    case 0x47cd6f: fn_0047cd6f(c); return true;
    case 0x47cd77: fn_0047cd77(c); return true;
    case 0x47cd80: fn_0047cd80(c); return true;
    case 0x47cd8d: fn_0047cd8d(c); return true;
    case 0x47cd99: fn_0047cd99(c); return true;
    case 0x47cdad: fn_0047cdad(c); return true;
    case 0x47cdb4: fn_0047cdb4(c); return true;
    case 0x47cdbd: fn_0047cdbd(c); return true;
    case 0x47cdd4: fn_0047cdd4(c); return true;
    case 0x47cdd8: fn_0047cdd8(c); return true;
    case 0x47cddf: fn_0047cddf(c); return true;
    case 0x47cde2: fn_0047cde2(c); return true;
    case 0x47cde4: fn_0047cde4(c); return true;
    case 0x47cdee: fn_0047cdee(c); return true;
    case 0x47ce17: fn_0047ce17(c); return true;
    case 0x47ce20: fn_0047ce20(c); return true;
    case 0x47ce30: fn_0047ce30(c); return true;
    case 0x47ce40: fn_0047ce40(c); return true;
    case 0x47ce61: fn_0047ce61(c); return true;
    case 0x47ce6c: fn_0047ce6c(c); return true;
    case 0x47ce70: fn_0047ce70(c); return true;
    case 0x47ce74: fn_0047ce74(c); return true;
    case 0x47ce79: fn_0047ce79(c); return true;
    case 0x47ce80: fn_0047ce80(c); return true;
    default: return false;
    }
}
