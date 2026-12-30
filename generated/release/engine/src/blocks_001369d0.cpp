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
__attribute__((noinline)) void fn_005369d0(X86 *RECOMP_CTX c) {
    {   /* 005369d0 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005369d2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5369d7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5369d2u; recomp_jump(c, 0x5369d7u); return;
}
__attribute__((noinline)) void fn_005369d7(X86 *RECOMP_CTX c) {
    {   /* 005369d7 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 005369da MOV dword ptr [ESP + 0x20],EAX */
    {   /* 005369de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x5u));  /* 005369e0 MOV dword ptr [ESP + 0x18],0x5 */
    if (c->eflags_zf) { c->eip = 0x5369e8u; recomp_jump(c, 0x5369f3u); return; }  /* 005369e8 JE 0x5369f3 */
    c->eip = 0x5369e8u; recomp_jump(c, 0x5369eau); return;
}
__attribute__((noinline)) void fn_005369ea(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005369ea MOV ECX,EAX */
    {   /* 005369ec CALL 0x532550 */
        c->r[4] -= 4; wr32(c->r[4], 0x5369f1u);
        recomp_call(c, 0x532550u);
    }
    c->eip = 0x5369ecu; recomp_jump(c, 0x5369f1u); return;
}
__attribute__((noinline)) void fn_005369f1(X86 *RECOMP_CTX c) {
    c->eip = 0x5369f1u; recomp_jump(c, 0x5369f5u); return;  /* 005369f1 JMP 0x5369f5 */
}
__attribute__((noinline)) void fn_005369f3(X86 *RECOMP_CTX c) {
    {   /* 005369f3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5369f3u; recomp_jump(c, 0x5369f5u); return;
}
__attribute__((noinline)) void fn_005369f5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005369f5 MOV ECX,EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 005369f7 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 005369ff MOV dword ptr [ESI + 0x38],EAX */
    {   /* 00536a02 CALL 0x5326d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x536a07u);
        recomp_call(c, 0x5326d0u);
    }
    c->eip = 0x536a02u; recomp_jump(c, 0x536a07u); return;
}
__attribute__((noinline)) void fn_00536a07(X86 *RECOMP_CTX c) {
    c->eip = 0x536a07u; recomp_jump(c, 0x536a10u); return;  /* 00536a07 JMP 0x536a10 */
}
__attribute__((noinline)) void fn_00536a09(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x38u), (uint32_t)(0x0u));  /* 00536a09 MOV dword ptr [ESI + 0x38],0x0 */
    c->eip = 0x536a09u; recomp_jump(c, 0x536a10u); return;
}
__attribute__((noinline)) void fn_00536a10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 00536a10 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 00536a13 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x536a15u; recomp_jump(c, 0x536a1du); return; }  /* 00536a15 JE 0x536a1d */
    c->eip = 0x536a15u; recomp_jump(c, 0x536a17u); return;
}
__attribute__((noinline)) void fn_00536a17(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00536a17 MOV EDX,dword ptr [ECX] */
    {   /* 00536a19 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00536a1b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x536a1du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x536a1bu; recomp_jump(c, 0x536a1du); return;
}
__attribute__((noinline)) void fn_00536a1d(X86 *RECOMP_CTX c) {
    {   /* 00536a1d PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00536a1f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x536a24u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x536a1fu; recomp_jump(c, 0x536a24u); return;
}
__attribute__((noinline)) void fn_00536a24(X86 *RECOMP_CTX c) {
    {   /* 00536a24 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00536a27 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 00536a2b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x6u));  /* 00536a2d MOV dword ptr [ESP + 0x18],0x6 */
    if (c->eflags_zf) { c->eip = 0x536a35u; recomp_jump(c, 0x536a40u); return; }  /* 00536a35 JE 0x536a40 */
    c->eip = 0x536a35u; recomp_jump(c, 0x536a37u); return;
}
__attribute__((noinline)) void fn_00536a37(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00536a37 MOV ECX,EAX */
    {   /* 00536a39 CALL 0x530800 */
        c->r[4] -= 4; wr32(c->r[4], 0x536a3eu);
        recomp_call(c, 0x530800u);
    }
    c->eip = 0x536a39u; recomp_jump(c, 0x536a3eu); return;
}
__attribute__((noinline)) void fn_00536a3e(X86 *RECOMP_CTX c) {
    c->eip = 0x536a3eu; recomp_jump(c, 0x536a42u); return;  /* 00536a3e JMP 0x536a42 */
}
__attribute__((noinline)) void fn_00536a40(X86 *RECOMP_CTX c) {
    {   /* 00536a40 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x536a40u; recomp_jump(c, 0x536a42u); return;
}
__attribute__((noinline)) void fn_00536a42(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00536a42 MOV ECX,dword ptr [ESI + 0x4] */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 00536a45 MOV dword ptr [ESI + 0x2c],EAX */
    c->r[2] = rd32(c->r[0]);  /* 00536a48 MOV EDX,dword ptr [EAX] */
    {   /* 00536a4a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00536a4b MOV ECX,EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00536a4d MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 00536a55 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x536a58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x536a55u; recomp_jump(c, 0x536a58u); return;
}
__attribute__((noinline)) void fn_00536a58(X86 *RECOMP_CTX c) {
    {   /* 00536a58 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00536a5d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x536a62u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x536a5du; recomp_jump(c, 0x536a62u); return;
}
__attribute__((noinline)) void fn_00536a62(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00536a62 MOV EDI,EAX */
    {   /* 00536a64 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 00536a67 MOV dword ptr [ESP + 0x20],EDI */
    {   /* 00536a6b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x7u));  /* 00536a6d MOV dword ptr [ESP + 0x18],0x7 */
    if (c->eflags_zf) { c->eip = 0x536a75u; recomp_jump(c, 0x536a96u); return; }  /* 00536a75 JE 0x536a96 */
    c->eip = 0x536a75u; recomp_jump(c, 0x536a77u); return;
}
__attribute__((noinline)) void fn_00536a77(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00536a77 MOV ECX,EDI */
    {   /* 00536a79 CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x536a7eu);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x536a79u; recomp_jump(c, 0x536a7eu); return;
}
__attribute__((noinline)) void fn_00536a7e(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x9f9294u));  /* 00536a7e MOV dword ptr [EDI],0x9f9294 */
    wr16((c->r[7] + 0x100u), (uint16_t)(0xecu));  /* 00536a84 MOV word ptr [EDI + 0x100],0xec */
    wr8((c->r[7] + 0x102u), (uint8_t)(0x0u));  /* 00536a8d MOV byte ptr [EDI + 0x102],0x0 */
    c->eip = 0x536a94u; recomp_jump(c, 0x536a98u); return;  /* 00536a94 JMP 0x536a98 */
}
__attribute__((noinline)) void fn_00536a96(X86 *RECOMP_CTX c) {
    {   /* 00536a96 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x536a96u; recomp_jump(c, 0x536a98u); return;
}
__attribute__((noinline)) void fn_00536a98(X86 *RECOMP_CTX c) {
    {   /* 00536a98 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 00536a9a MOV dword ptr [ESP + 0x20],EDI */
    if (c->eflags_zf) { c->eip = 0x536a9eu; recomp_jump(c, 0x536aaau); return; }  /* 00536a9e JE 0x536aaa */
    c->eip = 0x536a9eu; recomp_jump(c, 0x536aa0u); return;
}
__attribute__((noinline)) void fn_00536aa0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00536aa0 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00536aa3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00536aa4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x536aaau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x536aa4u; recomp_jump(c, 0x536aaau); return;
}
__attribute__((noinline)) void fn_00536aaa(X86 *RECOMP_CTX c) {
    {   /* 00536aaa XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0x100u))) & 0xffffu);  /* 00536aac MOV CX,word ptr [EDI + 0x100] */
    {   /* 00536ab3 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = 0x8u;  /* 00536ab5 MOV EBP,0x8 */
    {   /* 00536aba PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 00536abb MOV dword ptr [ESP + 0x1c],EBP */
    {   /* 00536abf AND ECX,0xffed */
        uint32_t r_ = (c->r[1] & 0xffedu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00536ac5 OR ECX,0xc */
        uint32_t r_ = (c->r[1] | 0xcu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | (((uint16_t)c->r[1]) & 0xffffu);  /* 00536ac8 MOV DX,CX */
    wr16((c->r[7] + 0x100u), (uint16_t)((uint16_t)c->r[1]));  /* 00536acb MOV word ptr [EDI + 0x100],CX */
    {   /* 00536ad2 AND EDX,0xfeff */
        uint32_t r_ = (c->r[2] & 0xfeffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00536ad8 OR EDX,0xe0 */
        uint32_t r_ = (c->r[2] | 0xe0u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[7] + 0x100u), (uint16_t)((uint16_t)c->r[2]));  /* 00536ade MOV word ptr [EDI + 0x100],DX */
    {   /* 00536ae5 OR byte ptr [EDI + 0x100],0x1 */
        uint32_t ad_ = (c->r[7] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00536aec OR byte ptr [EDI + 0x101],0x20 */
        uint32_t ad_ = (c->r[7] + 0x101u);
        uint32_t r_ = (rd8(ad_) | 0x20u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00536af3 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00536af6 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x536afbu);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x536af6u; recomp_jump(c, 0x536afbu); return;
}
__attribute__((noinline)) void fn_00536afb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00536afb LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00536afe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00536aff CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x536b05u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x536affu; recomp_jump(c, 0x536b05u); return;
}
__attribute__((noinline)) void fn_00536b05(X86 *RECOMP_CTX c) {
    {   /* 00536b05 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x536b07u; recomp_jump(c, 0x536b11u); return; }  /* 00536b07 JNE 0x536b11 */
    c->eip = 0x536b07u; recomp_jump(c, 0x536b09u); return;
}
__attribute__((noinline)) void fn_00536b09(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00536b09 MOV EDX,dword ptr [EDI] */
    {   /* 00536b0b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00536b0d MOV ECX,EDI */
    {   /* 00536b0f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x536b11u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x536b0fu; recomp_jump(c, 0x536b11u); return;
}
__attribute__((noinline)) void fn_00536b11(X86 *RECOMP_CTX c) {
    {   /* 00536b11 PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00536b16 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 00536b1e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x536b23u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x536b1eu; recomp_jump(c, 0x536b23u); return;
}
__attribute__((noinline)) void fn_00536b23(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00536b23 MOV EDI,EAX */
    {   /* 00536b25 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 00536b28 MOV dword ptr [ESP + 0x20],EDI */
    {   /* 00536b2c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x9u));  /* 00536b2e MOV dword ptr [ESP + 0x18],0x9 */
    if (c->eflags_zf) { c->eip = 0x536b36u; recomp_jump(c, 0x536b4eu); return; }  /* 00536b36 JE 0x536b4e */
    c->eip = 0x536b36u; recomp_jump(c, 0x536b38u); return;
}
__attribute__((noinline)) void fn_00536b38(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00536b38 MOV ECX,EDI */
    {   /* 00536b3a CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x536b3fu);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x536b3au; recomp_jump(c, 0x536b3fu); return;
}
__attribute__((noinline)) void fn_00536b3f(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x9eb78cu));  /* 00536b3f MOV dword ptr [EDI],0x9eb78c */
    wr16((c->r[7] + 0x100u), (uint16_t)((uint16_t)c->r[5]));  /* 00536b45 MOV word ptr [EDI + 0x100],BP */
    c->eip = 0x536b4cu; recomp_jump(c, 0x536b50u); return;  /* 00536b4c JMP 0x536b50 */
}
__attribute__((noinline)) void fn_00536b4e(X86 *RECOMP_CTX c) {
    {   /* 00536b4e XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x536b4eu; recomp_jump(c, 0x536b50u); return;
}
__attribute__((noinline)) void fn_00536b50(X86 *RECOMP_CTX c) {
    {   /* 00536b50 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 00536b52 MOV dword ptr [ESP + 0x20],EDI */
    {   /* 00536b56 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x536b57u; recomp_jump(c, 0x536b63u); return; }  /* 00536b57 JE 0x536b63 */
    c->eip = 0x536b57u; recomp_jump(c, 0x536b59u); return;
}
__attribute__((noinline)) void fn_00536b59(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00536b59 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00536b5c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00536b5d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x536b63u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x536b5du; recomp_jump(c, 0x536b63u); return;
}
__attribute__((noinline)) void fn_00536b63(X86 *RECOMP_CTX c) {
    {   /* 00536b63 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0x100u))) & 0xffffu);  /* 00536b65 MOV CX,word ptr [EDI + 0x100] */
    {   /* 00536b6c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xau));  /* 00536b6d MOV dword ptr [ESP + 0x18],0xa */
    {   /* 00536b75 AND ECX,0xffef */
        uint32_t r_ = (c->r[1] & 0xffefu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00536b7b OR ECX,0x20 */
        uint32_t r_ = (c->r[1] | 0x20u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[7] + 0x100u), (uint16_t)((uint16_t)c->r[1]));  /* 00536b7e MOV word ptr [EDI + 0x100],CX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00536b85 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00536b88 CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x536b8du);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x536b88u; recomp_jump(c, 0x536b8du); return;
}
__attribute__((noinline)) void fn_00536b8d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00536b8d LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00536b90 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00536b91 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x536b97u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x536b91u; recomp_jump(c, 0x536b97u); return;
}
__attribute__((noinline)) void fn_00536b97(X86 *RECOMP_CTX c) {
    {   /* 00536b97 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x536b99u; recomp_jump(c, 0x536ba3u); return; }  /* 00536b99 JNE 0x536ba3 */
    c->eip = 0x536b99u; recomp_jump(c, 0x536b9bu); return;
}
__attribute__((noinline)) void fn_00536b9b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00536b9b MOV EAX,dword ptr [EDI] */
    {   /* 00536b9d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00536b9f MOV ECX,EDI */
    {   /* 00536ba1 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x536ba3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x536ba1u; recomp_jump(c, 0x536ba3u); return;
}
__attribute__((noinline)) void fn_00536ba3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 00536ba3 MOV AL,byte ptr [0xb4f365] */
    {   /* 00536ba8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00536baa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00536bab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x536bacu; recomp_jump(c, 0x536bc2u); return; }  /* 00536bac JE 0x536bc2 */
    c->eip = 0x536bacu; recomp_jump(c, 0x536baeu); return;
}
__attribute__((noinline)) void fn_00536bae(X86 *RECOMP_CTX c) {
    wr32(0xad203cu, (uint32_t)(0x3f800000u));  /* 00536bae MOV dword ptr [0xad203c],0x3f800000 */
    wr32(0xad2040u, (uint32_t)(0x3f800000u));  /* 00536bb8 MOV dword ptr [0xad2040],0x3f800000 */
    c->eip = 0x536bb8u; recomp_jump(c, 0x536bc2u); return;
}
__attribute__((noinline)) void fn_00536bc2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00536bc2 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00536bc6 MOV dword ptr FS:[0x0],ECX */
    {   /* 00536bcd ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00536bd0 RET 0x8 */
}
__attribute__((noinline)) void fn_00536be0(X86 *RECOMP_CTX c) {
    {   /* 00536be0 SUB ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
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
    {   /* 00536be3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00536be4 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xdcu));  /* 00536be6 MOV EAX,dword ptr [ESI + 0xdc] */
    {   /* 00536bec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00536bee PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x536befu; recomp_jump(c, 0x536d27u); return; }  /* 00536bef JNE 0x536d27 */
    c->eip = 0x536befu; recomp_jump(c, 0x536bf5u); return;
}
__attribute__((noinline)) void fn_00536bf5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x6cu);  /* 00536bf5 LEA EAX,dword ptr [ESI + 0x6c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f733333u));  /* 00536bf8 MOV dword ptr [ESP + 0x18],0x3f733333 */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00536c00 MOV ECX,dword ptr [ESP + 0x18] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00536c04 MOV dword ptr [EAX],ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3f59999au));  /* 00536c06 MOV dword ptr [ESP + 0x1c],0x3f59999a */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00536c0e MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00536c12 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f59999au));  /* 00536c15 MOV dword ptr [ESP + 0x20],0x3f59999a */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00536c1d MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 00536c21 MOV dword ptr [EAX + 0x8],ECX */
    c->r[2] = (c->r[6] + 0x60u);  /* 00536c24 LEA EDX,dword ptr [ESI + 0x60] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3eb33333u));  /* 00536c27 MOV dword ptr [ESP + 0x18],0x3eb33333 */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00536c2f MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 00536c33 MOV dword ptr [EDX],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3eb33333u));  /* 00536c35 MOV dword ptr [ESP + 0x1c],0x3eb33333 */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00536c3d MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 00536c41 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = (c->r[6] + 0xa8u);  /* 00536c44 LEA ECX,dword ptr [ESI + 0xa8] */
    c->r[7] = c->r[1];  /* 00536c4a MOV EDI,ECX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3edc28f6u));  /* 00536c4c MOV dword ptr [ESP + 0x20],0x3edc28f6 */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00536c54 MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 00536c58 MOV dword ptr [EDX + 0x8],EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3dcccccdu));  /* 00536c5b MOV dword ptr [ESP + 0x18],0x3dcccccd */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00536c63 MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 00536c67 MOV dword ptr [EDI],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3dcccccdu));  /* 00536c69 MOV dword ptr [ESP + 0x1c],0x3dcccccd */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00536c71 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[1]));  /* 00536c75 MOV dword ptr [EDI + 0x4],ECX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3dcccccdu));  /* 00536c78 MOV dword ptr [ESP + 0x20],0x3dcccccd */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00536c80 MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[2]));  /* 00536c84 MOV dword ptr [EDI + 0x8],EDX */
    c->r[7] = (c->r[6] + 0x54u);  /* 00536c87 LEA EDI,dword ptr [ESI + 0x54] */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 00536c8a MOV dword ptr [EDI],EAX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[1]));  /* 00536c8c MOV dword ptr [EDI + 0x4],ECX */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[2]));  /* 00536c8f MOV dword ptr [EDI + 0x8],EDX */
    c->r[1] = rd32(0xb483f0u);  /* 00536c92 MOV ECX,dword ptr [0xb483f0] */
    c->r[0] = (c->r[6] + 0xb4u);  /* 00536c98 LEA EAX,dword ptr [ESI + 0xb4] */
    c->r[2] = c->r[0];  /* 00536c9e MOV EDX,EAX */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 00536ca0 MOV dword ptr [EDX],ECX */
    c->r[1] = rd32(0xb483f4u);  /* 00536ca2 MOV ECX,dword ptr [0xb483f4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 00536ca8 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32(0xb483f8u);  /* 00536cab MOV ECX,dword ptr [0xb483f8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 00536cb1 MOV dword ptr [EDX + 0x8],ECX */
    c->r[2] = (c->r[6] + 0x9cu);  /* 00536cb4 LEA EDX,dword ptr [ESI + 0x9c] */
    c->r[1] = c->r[0];  /* 00536cba MOV ECX,EAX */
    c->r[7] = rd32(c->r[1]);  /* 00536cbc MOV EDI,dword ptr [ECX] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 00536cbe MOV dword ptr [EDX],EDI */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 00536cc0 MOV EDI,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00536cc3 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[7]));  /* 00536cc6 MOV dword ptr [EDX + 0x4],EDI */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 00536cc9 MOV dword ptr [EDX + 0x8],ECX */
    c->r[2] = (c->r[6] + 0x78u);  /* 00536ccc LEA EDX,dword ptr [ESI + 0x78] */
    c->r[1] = c->r[0];  /* 00536ccf MOV ECX,EAX */
    c->r[7] = rd32(c->r[1]);  /* 00536cd1 MOV EDI,dword ptr [ECX] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 00536cd3 MOV dword ptr [EDX],EDI */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 00536cd5 MOV EDI,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00536cd8 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[7]));  /* 00536cdb MOV dword ptr [EDX + 0x4],EDI */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 00536cde MOV dword ptr [EDX + 0x8],ECX */
    c->r[2] = (c->r[6] + 0x3cu);  /* 00536ce1 LEA EDX,dword ptr [ESI + 0x3c] */
    c->r[1] = c->r[0];  /* 00536ce4 MOV ECX,EAX */
    c->r[7] = rd32(c->r[1]);  /* 00536ce6 MOV EDI,dword ptr [ECX] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 00536ce8 MOV dword ptr [EDX],EDI */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 00536cea MOV EDI,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00536ced MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[7]));  /* 00536cf0 MOV dword ptr [EDX + 0x4],EDI */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 00536cf3 MOV dword ptr [EDX + 0x8],ECX */
    c->r[2] = (c->r[6] + 0x48u);  /* 00536cf6 LEA EDX,dword ptr [ESI + 0x48] */
    c->r[1] = c->r[0];  /* 00536cf9 MOV ECX,EAX */
    c->r[7] = rd32(c->r[1]);  /* 00536cfb MOV EDI,dword ptr [ECX] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 00536cfd MOV dword ptr [EDX],EDI */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 00536cff MOV EDI,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00536d02 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[7]));  /* 00536d05 MOV dword ptr [EDX + 0x4],EDI */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 00536d08 MOV dword ptr [EDX + 0x8],ECX */
    c->r[2] = rd32(c->r[0]);  /* 00536d0b MOV EDX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00536d0d MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 00536d10 ADD ESI,0x90 */
        uint32_t a_ = c->r[6], b_ = 0x90u;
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
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 00536d16 MOV dword ptr [ESI],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 00536d18 MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 00536d1b MOV dword ptr [ESI + 0x4],ECX */
    {   /* 00536d1e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 00536d1f MOV dword ptr [ESI + 0x8],EDX */
    {   /* 00536d22 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00536d23 ADD ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00536d26 RET */
}
__attribute__((noinline)) void fn_00536d27(X86 *RECOMP_CTX c) {
    {   /* 00536d27 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x536d2au; recomp_jump(c, 0x536e17u); return; }  /* 00536d2a JNE 0x536e17 */
    c->eip = 0x536d2au; recomp_jump(c, 0x536d30u); return;
}
__attribute__((noinline)) void fn_00536d30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51b0u);  /* 00536d30 MOV EAX,dword ptr [0xad51b0] */
    {   /* 00536d35 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x536d37u; recomp_jump(c, 0x536e17u); return; }  /* 00536d37 JE 0x536e17 */
    c->eip = 0x536d37u; recomp_jump(c, 0x536d3du); return;
}
__attribute__((noinline)) void fn_00536d3d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x34u));  /* 00536d3d MOV ECX,dword ptr [EAX + 0x34] */
    {   /* 00536d40 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x536d42u; recomp_jump(c, 0x536e17u); return; }  /* 00536d42 JE 0x536e17 */
    c->eip = 0x536d42u; recomp_jump(c, 0x536d48u); return;
}
__attribute__((noinline)) void fn_00536d48(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x6cu);  /* 00536d48 LEA EAX,dword ptr [ESI + 0x6c] */
    {   /* 00536d4b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00536d4c CALL 0x4c0840 */
        c->r[4] -= 4; wr32(c->r[4], 0x536d51u);
        recomp_call(c, 0x4c0840u);
    }
    c->eip = 0x536d4cu; recomp_jump(c, 0x536d51u); return;
}
__attribute__((noinline)) void fn_00536d51(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51b0u);  /* 00536d51 MOV EDX,dword ptr [0xad51b0] */
    c->r[1] = (c->r[6] + 0x60u);  /* 00536d57 LEA ECX,dword ptr [ESI + 0x60] */
    {   /* 00536d5a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[2] + 0x34u));  /* 00536d5b MOV ECX,dword ptr [EDX + 0x34] */
    {   /* 00536d5e CALL 0x4c07e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x536d63u);
        recomp_call(c, 0x4c07e0u);
    }
    c->eip = 0x536d5eu; recomp_jump(c, 0x536d63u); return;
}
__attribute__((noinline)) void fn_00536d63(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51b0u);  /* 00536d63 MOV EAX,dword ptr [0xad51b0] */
    c->r[1] = rd32((c->r[0] + 0x34u));  /* 00536d68 MOV ECX,dword ptr [EAX + 0x34] */
    c->r[7] = (c->r[6] + 0x48u);  /* 00536d6b LEA EDI,dword ptr [ESI + 0x48] */
    {   /* 00536d6e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00536d6f CALL 0x4c08e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x536d74u);
        recomp_call(c, 0x4c08e0u);
    }
    c->eip = 0x536d6fu; recomp_jump(c, 0x536d74u); return;
}
__attribute__((noinline)) void fn_00536d74(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xb4u);  /* 00536d74 LEA ECX,dword ptr [ESI + 0xb4] */
    c->r[2] = c->r[7];  /* 00536d7a MOV EDX,EDI */
    c->r[0] = rd32(c->r[2]);  /* 00536d7c MOV EAX,dword ptr [EDX] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 00536d7e MOV dword ptr [ECX],EAX */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 00536d80 MOV EAX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 00536d83 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00536d86 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 00536d89 MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = (c->r[6] + 0x9cu);  /* 00536d8c LEA EAX,dword ptr [ESI + 0x9c] */
    c->r[1] = c->r[7];  /* 00536d92 MOV ECX,EDI */
    c->r[2] = rd32(c->r[1]);  /* 00536d94 MOV EDX,dword ptr [ECX] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 00536d96 MOV dword ptr [EAX],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 00536d98 MOV EDX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00536d9b MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00536d9e MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 00536da1 MOV dword ptr [EAX + 0x8],ECX */
    c->r[2] = (c->r[6] + 0x78u);  /* 00536da4 LEA EDX,dword ptr [ESI + 0x78] */
    c->r[0] = c->r[7];  /* 00536da7 MOV EAX,EDI */
    c->r[1] = rd32(c->r[0]);  /* 00536da9 MOV ECX,dword ptr [EAX] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 00536dab MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00536dad MOV ECX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00536db0 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 00536db3 MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 00536db6 MOV dword ptr [EDX + 0x8],EAX */
    c->r[1] = (c->r[6] + 0xa8u);  /* 00536db9 LEA ECX,dword ptr [ESI + 0xa8] */
    c->r[2] = c->r[7];  /* 00536dbf MOV EDX,EDI */
    c->r[0] = rd32(c->r[2]);  /* 00536dc1 MOV EAX,dword ptr [EDX] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 00536dc3 MOV dword ptr [ECX],EAX */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 00536dc5 MOV EAX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 00536dc8 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00536dcb MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 00536dce MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = (c->r[6] + 0x54u);  /* 00536dd1 LEA EAX,dword ptr [ESI + 0x54] */
    c->r[1] = c->r[7];  /* 00536dd4 MOV ECX,EDI */
    c->r[2] = rd32(c->r[1]);  /* 00536dd6 MOV EDX,dword ptr [ECX] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 00536dd8 MOV dword ptr [EAX],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 00536dda MOV EDX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00536ddd MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00536de0 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 00536de3 MOV dword ptr [EAX + 0x8],ECX */
    c->r[2] = (c->r[6] + 0x3cu);  /* 00536de6 LEA EDX,dword ptr [ESI + 0x3c] */
    c->r[0] = c->r[7];  /* 00536de9 MOV EAX,EDI */
    c->r[1] = rd32(c->r[0]);  /* 00536deb MOV ECX,dword ptr [EAX] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 00536ded MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00536def MOV ECX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00536df2 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 00536df5 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32(c->r[7]);  /* 00536df8 MOV ECX,dword ptr [EDI] */
    {   /* 00536dfa ADD ESI,0x90 */
        uint32_t a_ = c->r[6], b_ = 0x90u;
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
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 00536e00 MOV dword ptr [EDX + 0x8],EAX */
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 00536e03 MOV EDX,dword ptr [EDI + 0x4] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 00536e06 MOV EAX,dword ptr [EDI + 0x8] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 00536e09 MOV dword ptr [ESI],ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 00536e0b MOV dword ptr [ESI + 0x4],EDX */
    {   /* 00536e0e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00536e0f MOV dword ptr [ESI + 0x8],EAX */
    {   /* 00536e12 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00536e13 ADD ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00536e16 RET */
}
__attribute__((noinline)) void fn_00536e17(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 00536e17 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 00536e1a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x536e1cu; recomp_jump(c, 0x5370e0u); return; }  /* 00536e1c JE 0x5370e0 */
    c->eip = 0x536e1cu; recomp_jump(c, 0x536e22u); return;
}
__attribute__((noinline)) void fn_00536e22(X86 *RECOMP_CTX c) {
    {   /* 00536e22 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00536e23 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00536e24 MOV ECX,ESI */
    {   /* 00536e26 CALL 0x534990 */
        c->r[4] -= 4; wr32(c->r[4], 0x536e2bu);
        recomp_call(c, 0x534990u);
    }
    c->eip = 0x536e26u; recomp_jump(c, 0x536e2bu); return;
}
__attribute__((noinline)) void fn_00536e2b(X86 *RECOMP_CTX c) {
    {   /* 00536e2b FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 00536e2f MOV ECX,ESI */
    {   /* 00536e31 CALL 0x491bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x536e36u);
        recomp_call(c, 0x491bb0u);
    }
    c->eip = 0x536e31u; recomp_jump(c, 0x536e36u); return;
}
__attribute__((noinline)) void fn_00536e36(X86 *RECOMP_CTX c) {
    {   /* 00536e36 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 00536e3a MOV ECX,ESI */
    {   /* 00536e3c CALL 0x491c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x536e41u);
        recomp_call(c, 0x491c00u);
    }
    c->eip = 0x536e3cu; recomp_jump(c, 0x536e41u); return;
}
__attribute__((noinline)) void fn_00536e41(X86 *RECOMP_CTX c) {
    {   /* 00536e41 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 00536e45 MOV ECX,ESI */
    {   /* 00536e47 CALL 0x534a20 */
        c->r[4] -= 4; wr32(c->r[4], 0x536e4cu);
        recomp_call(c, 0x534a20u);
    }
    c->eip = 0x536e47u; recomp_jump(c, 0x536e4cu); return;
}
__attribute__((noinline)) void fn_00536e4c(X86 *RECOMP_CTX c) {
    {   /* 00536e4c FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00536e50 FLD float ptr [ESP + 0x14] */
    {   /* 00536e54 FCOMP float ptr [ESI + 0xd0] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0xd0u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00536e5a FNSTSW AX */
    {   /* 00536e5c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x536e5fu; recomp_jump(c, 0x536ec6u); return; }  /* 00536e5f JP 0x536ec6 */
    c->eip = 0x536e5fu; recomp_jump(c, 0x536e61u); return;
}
__attribute__((noinline)) void fn_00536e61(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xd0u)));  /* 00536e61 FLD float ptr [ESI + 0xd0] */
    {   /* 00536e67 FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00536e6b FNSTSW AX */
    {   /* 00536e6d TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x536e70u; recomp_jump(c, 0x536ec6u); return; }  /* 00536e70 JP 0x536ec6 */
    c->eip = 0x536e70u; recomp_jump(c, 0x536e72u); return;
}
__attribute__((noinline)) void fn_00536e72(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00536e72 FLD float ptr [ESP + 0x18] */
    {   /* 00536e76 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00536e78 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00536e7c FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00536e82 FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00536e86 FADD ST1 */
    fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0xd0u)));  /* 00536e88 FCOM float ptr [ESI + 0xd0] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00536e8e FNSTSW AX */
    {   /* 00536e90 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x536e93u; recomp_jump(c, 0x536ea8u); return; }  /* 00536e93 JNE 0x536ea8 */
    c->eip = 0x536e93u; recomp_jump(c, 0x536e95u); return;
}
__attribute__((noinline)) void fn_00536e95(X86 *RECOMP_CTX c) {
    {   /* 00536e95 FSUB float ptr [ESI + 0xd0] */
        double v_ = (double)rdf32((c->r[6] + 0xd0u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00536e9b FDIVRP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));
        fdrop(c);
    }
    {   /* 00536e9d FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->eip = 0x536ea3u; recomp_jump(c, 0x536fa8u); return;  /* 00536ea3 JMP 0x536fa8 */
}
__attribute__((noinline)) void fn_00536ea8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xd0u)));  /* 00536ea8 FLD float ptr [ESI + 0xd0] */
    c->r[3] = 0x1u;  /* 00536eae MOV EBX,0x1 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 00536eb3 FSUB ST1 */
    {   /* 00536eb5 FDIVRP ST2 */
        fset(c, 2, fx87(c, fdivz(c, ST(c, 0), ST(c, 2))));
        fdrop(c);
    }
    fxch(c, 1);  /* 00536eb7 FXCH ST0,ST1 */
    {   /* 00536eb9 FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 00536ebf FSTP ST1 */
        fcopy(c, 1, 0);
        fdrop(c);
    }
    c->eip = 0x536ec1u; recomp_jump(c, 0x536fadu); return;  /* 00536ec1 JMP 0x536fad */
}
__attribute__((noinline)) void fn_00536ec6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00536ec6 FLD float ptr [ESP + 0x18] */
    {   /* 00536eca FCOMP float ptr [ESI + 0xd0] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0xd0u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00536ed0 FNSTSW AX */
    {   /* 00536ed2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x536ed5u; recomp_jump(c, 0x536eecu); return; }  /* 00536ed5 JP 0x536eec */
    c->eip = 0x536ed5u; recomp_jump(c, 0x536ed7u); return;
}
bool unit_005369d0(X86* c, uint32_t va) {
    switch (va) {
    case 0x5369d0: fn_005369d0(c); return true;
    case 0x5369d7: fn_005369d7(c); return true;
    case 0x5369ea: fn_005369ea(c); return true;
    case 0x5369f1: fn_005369f1(c); return true;
    case 0x5369f3: fn_005369f3(c); return true;
    case 0x5369f5: fn_005369f5(c); return true;
    case 0x536a07: fn_00536a07(c); return true;
    case 0x536a09: fn_00536a09(c); return true;
    case 0x536a10: fn_00536a10(c); return true;
    case 0x536a17: fn_00536a17(c); return true;
    case 0x536a1d: fn_00536a1d(c); return true;
    case 0x536a24: fn_00536a24(c); return true;
    case 0x536a37: fn_00536a37(c); return true;
    case 0x536a3e: fn_00536a3e(c); return true;
    case 0x536a40: fn_00536a40(c); return true;
    case 0x536a42: fn_00536a42(c); return true;
    case 0x536a58: fn_00536a58(c); return true;
    case 0x536a62: fn_00536a62(c); return true;
    case 0x536a77: fn_00536a77(c); return true;
    case 0x536a7e: fn_00536a7e(c); return true;
    case 0x536a96: fn_00536a96(c); return true;
    case 0x536a98: fn_00536a98(c); return true;
    case 0x536aa0: fn_00536aa0(c); return true;
    case 0x536aaa: fn_00536aaa(c); return true;
    case 0x536afb: fn_00536afb(c); return true;
    case 0x536b05: fn_00536b05(c); return true;
    case 0x536b09: fn_00536b09(c); return true;
    case 0x536b11: fn_00536b11(c); return true;
    case 0x536b23: fn_00536b23(c); return true;
    case 0x536b38: fn_00536b38(c); return true;
    case 0x536b3f: fn_00536b3f(c); return true;
    case 0x536b4e: fn_00536b4e(c); return true;
    case 0x536b50: fn_00536b50(c); return true;
    case 0x536b59: fn_00536b59(c); return true;
    case 0x536b63: fn_00536b63(c); return true;
    case 0x536b8d: fn_00536b8d(c); return true;
    case 0x536b97: fn_00536b97(c); return true;
    case 0x536b9b: fn_00536b9b(c); return true;
    case 0x536ba3: fn_00536ba3(c); return true;
    case 0x536bae: fn_00536bae(c); return true;
    case 0x536bc2: fn_00536bc2(c); return true;
    case 0x536be0: fn_00536be0(c); return true;
    case 0x536bf5: fn_00536bf5(c); return true;
    case 0x536d27: fn_00536d27(c); return true;
    case 0x536d30: fn_00536d30(c); return true;
    case 0x536d3d: fn_00536d3d(c); return true;
    case 0x536d48: fn_00536d48(c); return true;
    case 0x536d51: fn_00536d51(c); return true;
    case 0x536d63: fn_00536d63(c); return true;
    case 0x536d74: fn_00536d74(c); return true;
    case 0x536e17: fn_00536e17(c); return true;
    case 0x536e22: fn_00536e22(c); return true;
    case 0x536e2b: fn_00536e2b(c); return true;
    case 0x536e36: fn_00536e36(c); return true;
    case 0x536e41: fn_00536e41(c); return true;
    case 0x536e4c: fn_00536e4c(c); return true;
    case 0x536e61: fn_00536e61(c); return true;
    case 0x536e72: fn_00536e72(c); return true;
    case 0x536e95: fn_00536e95(c); return true;
    case 0x536ea8: fn_00536ea8(c); return true;
    case 0x536ec6: fn_00536ec6(c); return true;
    default: return false;
    }
}
