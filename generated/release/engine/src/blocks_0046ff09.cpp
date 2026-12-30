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
__attribute__((noinline)) void fn_0086ff09(X86 *RECOMP_CTX c) {
    {   /* 0086ff09 DEC EAX */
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
    {   /* 0086ff0a CMP EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x86ff0du; recomp_jump(c, 0x86ff26u); return; }  /* 0086ff0d JG 0x86ff26 */
    c->eip = 0x86ff0du; recomp_jump(c, 0x86ff0fu); return;
}
__attribute__((noinline)) void fn_0086ff0f(X86 *RECOMP_CTX c) {
    {   /* 0086ff0f CALL 0x4f68c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86ff14u);
        recomp_call(c, 0x4f68c0u);
    }
    c->eip = 0x86ff0fu; recomp_jump(c, 0x86ff14u); return;
}
__attribute__((noinline)) void fn_0086ff14(X86 *RECOMP_CTX c) {
    {   /* 0086ff14 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x86ff19u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x86ff14u; recomp_jump(c, 0x86ff19u); return;
}
__attribute__((noinline)) void fn_0086ff19(X86 *RECOMP_CTX c) {
    {   /* 0086ff19 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0086ff1a MOV dword ptr [ESP + 0x18],EAX */
    if (!c->eflags_sf) { c->eip = 0x86ff1eu; recomp_jump(c, 0x86ff26u); return; }  /* 0086ff1e JNS 0x86ff26 */
    c->eip = 0x86ff1eu; recomp_jump(c, 0x86ff20u); return;
}
__attribute__((noinline)) void fn_0086ff20(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0086ff20 MOV dword ptr [ESP + 0x18],ESI */
    c->eip = 0x86ff24u; recomp_jump(c, 0x86ff4fu); return;  /* 0086ff24 JMP 0x86ff4f */
}
__attribute__((noinline)) void fn_0086ff26(X86 *RECOMP_CTX c) {
    {   /* 0086ff26 CALL 0x4f68c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86ff2bu);
        recomp_call(c, 0x4f68c0u);
    }
    c->eip = 0x86ff26u; recomp_jump(c, 0x86ff2bu); return;
}
__attribute__((noinline)) void fn_0086ff2b(X86 *RECOMP_CTX c) {
    {   /* 0086ff2b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x86ff30u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x86ff2bu; recomp_jump(c, 0x86ff30u); return;
}
__attribute__((noinline)) void fn_0086ff30(X86 *RECOMP_CTX c) {
    {   /* 0086ff30 DEC EAX */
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
    {   /* 0086ff31 CMP EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x86ff34u; recomp_jump(c, 0x86ff40u); return; }  /* 0086ff34 JLE 0x86ff40 */
    c->eip = 0x86ff34u; recomp_jump(c, 0x86ff36u); return;
}
__attribute__((noinline)) void fn_0086ff36(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x6u));  /* 0086ff36 MOV dword ptr [ESP + 0x18],0x6 */
    c->eip = 0x86ff3eu; recomp_jump(c, 0x86ff4fu); return;  /* 0086ff3e JMP 0x86ff4f */
}
__attribute__((noinline)) void fn_0086ff40(X86 *RECOMP_CTX c) {
    {   /* 0086ff40 CALL 0x4f68c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86ff45u);
        recomp_call(c, 0x4f68c0u);
    }
    c->eip = 0x86ff40u; recomp_jump(c, 0x86ff45u); return;
}
__attribute__((noinline)) void fn_0086ff45(X86 *RECOMP_CTX c) {
    {   /* 0086ff45 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x86ff4au);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x86ff45u; recomp_jump(c, 0x86ff4au); return;
}
__attribute__((noinline)) void fn_0086ff4a(X86 *RECOMP_CTX c) {
    {   /* 0086ff4a DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0086ff4b MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x86ff4bu; recomp_jump(c, 0x86ff4fu); return;
}
__attribute__((noinline)) void fn_0086ff4f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xd8u);  /* 0086ff4f LEA EAX,dword ptr [EBP + 0xd8] */
    {   /* 0086ff55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0086ff56 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0086ff5a CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x86ff5fu);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x86ff5au; recomp_jump(c, 0x86ff5fu); return;
}
__attribute__((noinline)) void fn_0086ff5f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0086ff5f MOV EBX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 0086ff63 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32(c->r[1]);  /* 0086ff66 MOV EAX,dword ptr [ECX] */
    {   /* 0086ff68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0086ff69 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0086ff6d CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86ff72u);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x86ff6du; recomp_jump(c, 0x86ff72u); return;
}
__attribute__((noinline)) void fn_0086ff72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x7cu));  /* 0086ff72 MOV ECX,dword ptr [EBP + 0x7c] */
    {   /* 0086ff75 CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86ff7au);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x86ff75u; recomp_jump(c, 0x86ff7au); return;
}
__attribute__((noinline)) void fn_0086ff7a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0086ff7a MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0086ff7e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0086ff7f CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x86ff84u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x86ff7fu; recomp_jump(c, 0x86ff84u); return;
}
__attribute__((noinline)) void fn_0086ff84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x7cu));  /* 0086ff84 MOV EAX,dword ptr [EBP + 0x7c] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0086ff87 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0086ff8a CMP ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x86ff8cu; recomp_jump(c, 0x86ff95u); return; }  /* 0086ff8c JE 0x86ff95 */
    c->eip = 0x86ff8cu; recomp_jump(c, 0x86ff8eu); return;
}
__attribute__((noinline)) void fn_0086ff8e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0086ff8e MOV EDX,dword ptr [ECX] */
    {   /* 0086ff90 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x86ff93u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x86ff90u; recomp_jump(c, 0x86ff93u); return;
}
__attribute__((noinline)) void fn_0086ff93(X86 *RECOMP_CTX c) {
    c->eip = 0x86ff93u; recomp_jump(c, 0x86ff97u); return;  /* 0086ff93 JMP 0x86ff97 */
}
__attribute__((noinline)) void fn_0086ff95(X86 *RECOMP_CTX c) {
    {   /* 0086ff95 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x86ff95u; recomp_jump(c, 0x86ff97u); return;
}
__attribute__((noinline)) void fn_0086ff97(X86 *RECOMP_CTX c) {
    {   /* 0086ff97 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0086ff99 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0086ff9d FILD dword ptr [ESP + 0x1c] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x86ffa1u; recomp_jump(c, 0x86ffa9u); return; }  /* 0086ffa1 JGE 0x86ffa9 */
    c->eip = 0x86ffa1u; recomp_jump(c, 0x86ffa3u); return;
}
__attribute__((noinline)) void fn_0086ffa3(X86 *RECOMP_CTX c) {
    {   /* 0086ffa3 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x86ffa3u; recomp_jump(c, 0x86ffa9u); return;
}
__attribute__((noinline)) void fn_0086ffa9(X86 *RECOMP_CTX c) {
    {   /* 0086ffa9 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0086ffaf MOV ESI,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0086ffb3 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = 0x3cu;  /* 0086ffb7 MOV ECX,0x3c */
    c->r[7] = 0xb4f888u;  /* 0086ffbc MOV EDI,0xb4f888 */
    wr32(0xad21a4u, (uint32_t)(0x0u));  /* 0086ffc1 MOV dword ptr [0xad21a4],0x0 */
    c->r[6] = imul2_32_f(c, c->r[6], 0xf0u);  /* 0086ffcb IMUL ESI,ESI,0xf0 */
    {   /* 0086ffd1 FSTP float ptr [0xad21a0] */
        wrf32(0xad21a0u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0086ffd7 FLD float ptr [0x9eb4e0] */
    {   /* 0086ffdd FDIV float ptr [EAX*0x4 + 0xa58e48] */
        double v_ = (double)rdf32((c->r[0] * 4u + 0xa58e48u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0086ffe4 ADD ESI,0xa58e68 */
        uint32_t a_ = c->r[6], b_ = 0xa58e68u;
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
    rep_movsd(c);  /* 0086ffea MOVSD.REP */
    c->r[0] = 0xb4f8a0u;  /* 0086ffec MOV EAX,0xb4f8a0 */
    c->eip = 0x86ffecu; recomp_jump(c, 0x86fff1u); return;
}
__attribute__((noinline)) void fn_0086fff1(X86 *RECOMP_CTX c) {
L_0086fff1: ;
    fpush_st(c, 0);  /* 0086fff1 FLD ST0 */
    {   /* 0086fff3 ADD EAX,0x50 */
        uint32_t a_ = c->r[0], b_ = 0x50u;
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
    {   /* 0086fff6 CMP EAX,0xb4f990 */
        uint32_t a_ = c->r[0], b_ = 0xb4f990u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0086fffb FMUL float ptr [EAX + -0x60] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffa0u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0086fffe FSTP float ptr [EAX + -0x60] */
        wrf32((c->r[0] + 0xffffffa0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 00870001 FLD ST0 */
    {   /* 00870003 FMUL float ptr [EAX + -0x50] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffb0u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00870006 FSTP float ptr [EAX + -0x50] */
        wrf32((c->r[0] + 0xffffffb0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 00870009 FLD ST0 */
    {   /* 0087000b FMUL float ptr [EAX + -0x40] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffc0u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0087000e FSTP float ptr [EAX + -0x40] */
        wrf32((c->r[0] + 0xffffffc0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 00870011 FLD ST0 */
    {   /* 00870013 FMUL float ptr [EAX + -0x30] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffd0u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00870016 FSTP float ptr [EAX + -0x30] */
        wrf32((c->r[0] + 0xffffffd0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 00870019 FLD ST0 */
    {   /* 0087001b FMUL float ptr [EAX + -0x20] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffe0u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0087001e FSTP float ptr [EAX + -0x20] */
        wrf32((c->r[0] + 0xffffffe0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0086fff1u); }  /* 00870021 JL 0x86fff1 */
    c->eip = 0x870021u; recomp_jump(c, 0x870023u); return;
}
bool unit_0086ff09(X86* c, uint32_t va) {
    switch (va) {
    case 0x86ff09: fn_0086ff09(c); return true;
    case 0x86ff0f: fn_0086ff0f(c); return true;
    case 0x86ff14: fn_0086ff14(c); return true;
    case 0x86ff19: fn_0086ff19(c); return true;
    case 0x86ff20: fn_0086ff20(c); return true;
    case 0x86ff26: fn_0086ff26(c); return true;
    case 0x86ff2b: fn_0086ff2b(c); return true;
    case 0x86ff30: fn_0086ff30(c); return true;
    case 0x86ff36: fn_0086ff36(c); return true;
    case 0x86ff40: fn_0086ff40(c); return true;
    case 0x86ff45: fn_0086ff45(c); return true;
    case 0x86ff4a: fn_0086ff4a(c); return true;
    case 0x86ff4f: fn_0086ff4f(c); return true;
    case 0x86ff5f: fn_0086ff5f(c); return true;
    case 0x86ff72: fn_0086ff72(c); return true;
    case 0x86ff7a: fn_0086ff7a(c); return true;
    case 0x86ff84: fn_0086ff84(c); return true;
    case 0x86ff8e: fn_0086ff8e(c); return true;
    case 0x86ff93: fn_0086ff93(c); return true;
    case 0x86ff95: fn_0086ff95(c); return true;
    case 0x86ff97: fn_0086ff97(c); return true;
    case 0x86ffa3: fn_0086ffa3(c); return true;
    case 0x86ffa9: fn_0086ffa9(c); return true;
    case 0x86fff1: fn_0086fff1(c); return true;
    default: return false;
    }
}
