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
__attribute__((noinline)) void fn_00850004(X86 *RECOMP_CTX c) {
    {   /* 00850004 ADD ESP,0x4 */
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
    {   /* 00850007 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x850009u; recomp_jump(c, 0x85052eu); return;  /* 00850009 JMP 0x85052e */
}
__attribute__((noinline)) void fn_0085000e(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + c->r[7]);  /* 0085000e LEA ESI,dword ptr [EDI + EDI*0x1] */
    c->r[1] = (c->r[6] + c->r[6] * 2u);  /* 00850011 LEA ECX,dword ptr [ESI + ESI*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 00850014 SHL ECX,0x2 */
    {   /* 00850017 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00850018 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85001du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x850018u; recomp_jump(c, 0x85001du); return;
}
__attribute__((noinline)) void fn_0085001d(X86 *RECOMP_CTX c) {
    {   /* 0085001d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 00850020 MOV dword ptr [ESP + 0x50],EAX */
    {   /* 00850024 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x5u));  /* 00850026 MOV dword ptr [ESP + 0x90],0x5 */
    if (c->eflags_zf) { c->eip = 0x850031u; recomp_jump(c, 0x850047u); return; }  /* 00850031 JE 0x850047 */
    c->eip = 0x850031u; recomp_jump(c, 0x850033u); return;
}
__attribute__((noinline)) void fn_00850033(X86 *RECOMP_CTX c) {
    {   /* 00850033 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00850038 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00850039 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085003b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085003c CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x850041u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x85003cu; recomp_jump(c, 0x850041u); return;
}
__attribute__((noinline)) void fn_00850041(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x50u));  /* 00850041 MOV ESI,dword ptr [ESP + 0x50] */
    c->eip = 0x850045u; recomp_jump(c, 0x850049u); return;  /* 00850045 JMP 0x850049 */
}
__attribute__((noinline)) void fn_00850047(X86 *RECOMP_CTX c) {
    {   /* 00850047 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x850047u; recomp_jump(c, 0x850049u); return;
}
__attribute__((noinline)) void fn_00850049(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + c->r[7] * 2u);  /* 00850049 LEA EAX,dword ptr [EDI + EDI*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0085004c SHL EAX,0x2 */
    c->r[1] = (c->r[7] + c->r[7] * 2u);  /* 0085004f LEA ECX,dword ptr [EDI + EDI*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x3u);  /* 00850052 SHL ECX,0x3 */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 00850055 MOV dword ptr [ESP + 0x3c],EAX */
    {   /* 00850059 ADD EAX,ESI */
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
    c->r[2] = c->r[1];  /* 0085005b MOV EDX,ECX */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[0]));  /* 0085005d MOV dword ptr [ESP + 0x60],EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 00850061 SHR ECX,0x2 */
    {   /* 00850064 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[6];  /* 00850066 MOV EDI,ESI */
    rep_stosd(c);  /* 00850068 STOSD.REP */
    c->r[1] = c->r[2];  /* 0085006a MOV ECX,EDX */
    {   /* 0085006c AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 0085006f STOSB.REP */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 00850071 MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 00850075 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x94u), (uint32_t)(0xffffffffu));  /* 00850076 MOV dword ptr [ESP + 0x94],0xffffffff */
    {   /* 00850081 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x850086u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x850081u; recomp_jump(c, 0x850086u); return;
}
__attribute__((noinline)) void fn_00850086(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00850086 MOV EDI,EAX */
    {   /* 00850088 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[7]));  /* 0085008b MOV dword ptr [ESP + 0x50],EDI */
    {   /* 0085008f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x6u));  /* 00850091 MOV dword ptr [ESP + 0x90],0x6 */
    if (c->eflags_zf) { c->eip = 0x85009cu; recomp_jump(c, 0x8500b6u); return; }  /* 0085009c JE 0x8500b6 */
    c->eip = 0x85009cu; recomp_jump(c, 0x85009eu); return;
}
__attribute__((noinline)) void fn_0085009e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0085009e MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008500a2 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008500a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008500a8 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008500aa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008500ab CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x8500b0u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x8500abu; recomp_jump(c, 0x8500b0u); return;
}
__attribute__((noinline)) void fn_008500b0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 008500b0 MOV dword ptr [ESP + 0x38],EDI */
    c->eip = 0x8500b4u; recomp_jump(c, 0x8500beu); return;  /* 008500b4 JMP 0x8500be */
}
__attribute__((noinline)) void fn_008500b6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 008500b6 MOV dword ptr [ESP + 0x38],0x0 */
    c->eip = 0x8500b6u; recomp_jump(c, 0x8500beu); return;
}
__attribute__((noinline)) void fn_008500be(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 008500be MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 008500c2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x94u), (uint32_t)(0xffffffffu));  /* 008500c3 MOV dword ptr [ESP + 0x94],0xffffffff */
    {   /* 008500ce CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8500d3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8500ceu; recomp_jump(c, 0x8500d3u); return;
}
__attribute__((noinline)) void fn_008500d3(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 008500d3 MOV EDI,EAX */
    {   /* 008500d5 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[7]));  /* 008500d8 MOV dword ptr [ESP + 0x50],EDI */
    {   /* 008500dc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x7u));  /* 008500de MOV dword ptr [ESP + 0x90],0x7 */
    if (c->eflags_zf) { c->eip = 0x8500e9u; recomp_jump(c, 0x850103u); return; }  /* 008500e9 JE 0x850103 */
    c->eip = 0x8500e9u; recomp_jump(c, 0x8500ebu); return;
}
__attribute__((noinline)) void fn_008500eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 008500eb MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 008500ef PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008500f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008500f5 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008500f7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008500f8 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x8500fdu);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x8500f8u; recomp_jump(c, 0x8500fdu); return;
}
__attribute__((noinline)) void fn_008500fd(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 008500fd MOV dword ptr [ESP + 0x3c],EDI */
    c->eip = 0x850101u; recomp_jump(c, 0x85010bu); return;  /* 00850101 JMP 0x85010b */
}
__attribute__((noinline)) void fn_00850103(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 00850103 MOV dword ptr [ESP + 0x3c],0x0 */
    c->eip = 0x850103u; recomp_jump(c, 0x85010bu); return;
}
__attribute__((noinline)) void fn_0085010b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 0085010b MOV EAX,dword ptr [ESP + 0x54] */
    {   /* 0085010f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00850111 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x90u), (uint32_t)(0xffffffffu));  /* 00850113 MOV dword ptr [ESP + 0x90],0xffffffff */
    wr8((c->r[4] + 0x12u), (uint8_t)(0x0u));  /* 0085011e MOV byte ptr [ESP + 0x12],0x0 */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 00850123 MOV dword ptr [ESP + 0x34],ECX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x850127u; recomp_jump(c, 0x8503f7u); return; }  /* 00850127 JBE 0x8503f7 */
    c->eip = 0x850127u; recomp_jump(c, 0x85012du); return;
}
__attribute__((noinline)) void fn_0085012d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0085012d LEA ECX,dword ptr [ECX] */
    c->eip = 0x85012du; recomp_jump(c, 0x850130u); return;
}
__attribute__((noinline)) void fn_00850130(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 00850130 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 00850134 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x850136u; recomp_jump(c, 0x85017fu); return; }  /* 00850136 JE 0x85017f */
    c->eip = 0x850136u; recomp_jump(c, 0x850138u); return;
}
__attribute__((noinline)) void fn_00850138(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 00850138 MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 0085013c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] + c->r[1] * 2u))) & 0xffffu);  /* 0085013e MOV AX,word ptr [EDX + ECX*0x2] */
    {   /* 00850142 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[2] + c->r[1] * 2u + 0x2u))) & 0xffffu);  /* 00850144 MOV DI,word ptr [EDX + ECX*0x2 + 0x2] */
    c->r[1] = (uint32_t)(rd16((c->r[2] + c->r[1] * 2u + 0x4u)));  /* 00850149 MOVZX ECX,word ptr [EDX + ECX*0x2 + 0x4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0085014e MOV DL,byte ptr [ESP + 0x12] */
    {   /* 00850152 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00850154 MOV dword ptr [ESP + 0x28],EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 00850158 MOV dword ptr [ESP + 0x2c],EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0085015c MOV dword ptr [ESP + 0x18],ECX */
    if (c->eflags_zf) { c->eip = 0x850160u; recomp_jump(c, 0x850176u); return; }  /* 00850160 JE 0x850176 */
    c->eip = 0x850160u; recomp_jump(c, 0x850162u); return;
}
__attribute__((noinline)) void fn_00850162(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[1];  /* 00850162 MOV EDX,ECX */
    c->r[1] = c->r[0];  /* 00850164 MOV ECX,EAX */
    c->r[0] = c->r[2];  /* 00850166 MOV EAX,EDX */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 00850168 MOV DL,byte ptr [ESP + 0x12] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0085016c MOV dword ptr [ESP + 0x18],ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00850170 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 00850174 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x850174u; recomp_jump(c, 0x850176u); return;
}
__attribute__((noinline)) void fn_00850176(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00850176 SETE DL */
    wr8((c->r[4] + 0x12u), (uint8_t)((uint8_t)c->r[2]));  /* 00850179 MOV byte ptr [ESP + 0x12],DL */
    c->eip = 0x85017du; recomp_jump(c, 0x8501aeu); return;  /* 0085017d JMP 0x8501ae */
}
__attribute__((noinline)) void fn_0085017f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x5cu));  /* 0085017f MOV EAX,dword ptr [ESP + 0x5c] */
    c->r[1] = rd32((c->r[0] + 0x208u));  /* 00850183 MOV ECX,dword ptr [EAX + 0x208] */
    c->r[2] = rd32(c->r[1]);  /* 00850189 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x18u);  /* 0085018b LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0085018f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x30u);  /* 00850190 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 00850194 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x30u);  /* 00850195 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 00850199 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0085019a MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0085019e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085019f CALL dword ptr [EDX + 0x60] */
        uint32_t t_ = rd32((c->r[2] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x8501a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85019fu; recomp_jump(c, 0x8501a2u); return;
}
__attribute__((noinline)) void fn_008501a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008501a2 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 008501a6 MOV EDI,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 008501aa MOV EAX,dword ptr [ESP + 0x28] */
    c->eip = 0x8501aau; recomp_jump(c, 0x8501aeu); return;
}
__attribute__((noinline)) void fn_008501ae(X86 *RECOMP_CTX c) {
    {   /* 008501ae CMP AX,DI */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8501b1u; recomp_jump(c, 0x8503e1u); return; }  /* 008501b1 JE 0x8503e1 */
    c->eip = 0x8501b1u; recomp_jump(c, 0x8501b7u); return;
}
__attribute__((noinline)) void fn_008501b7(X86 *RECOMP_CTX c) {
    {   /* 008501b7 CMP DI,CX */
        uint32_t a_ = (uint16_t)c->r[7], b_ = (uint16_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8501bau; recomp_jump(c, 0x8503e1u); return; }  /* 008501ba JE 0x8503e1 */
    c->eip = 0x8501bau; recomp_jump(c, 0x8501c0u); return;
}
__attribute__((noinline)) void fn_008501c0(X86 *RECOMP_CTX c) {
    {   /* 008501c0 CMP AX,CX */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8501c3u; recomp_jump(c, 0x8503e1u); return; }  /* 008501c3 JE 0x8503e1 */
    c->eip = 0x8501c3u; recomp_jump(c, 0x8501c9u); return;
}
__attribute__((noinline)) void fn_008501c9(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[7]);  /* 008501c9 MOVZX EDX,DI */
    c->r[7] = (c->r[2] + c->r[2] * 2u);  /* 008501cc LEA EDI,dword ptr [EDX + EDX*0x2] */
    c->r[7] = (c->r[3] + c->r[7] * 4u);  /* 008501cf LEA EDI,dword ptr [EBX + EDI*0x4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 008501d2 MOV dword ptr [ESP + 0x24],EDI */
    c->r[7] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 008501d6 MOVZX EDI,word ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 008501db MOV dword ptr [ESP + 0x14],EDI */
    c->r[7] = (c->r[7] + c->r[7] * 2u);  /* 008501df LEA EDI,dword ptr [EDI + EDI*0x2] */
    c->r[7] = (c->r[3] + c->r[7] * 4u);  /* 008501e2 LEA EDI,dword ptr [EBX + EDI*0x4] */
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 008501e5 MOVZX ECX,AX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 008501e8 MOV dword ptr [ESP + 0x20],EDI */
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 008501ec MOV EDI,dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[1] + c->r[1] * 2u);  /* 008501f0 LEA EAX,dword ptr [ECX + ECX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 008501f3 SHL EAX,0x2 */
    fpush(c, (double)rdf32(c->r[7]));  /* 008501f6 FLD float ptr [EDI] */
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 008501f8 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 008501fc FSUB float ptr [EAX + EBX*0x1] */
        double v_ = (double)rdf32((c->r[0] + c->r[3]));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(c->r[7]));  /* 008501ff FLD float ptr [EDI] */
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 00850201 MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 00850205 FSUB float ptr [EAX + EBX*0x1] */
        double v_ = (double)rdf32((c->r[0] + c->r[3]));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[7] + 0x4u)));  /* 00850208 FLD float ptr [EDI + 0x4] */
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0085020b MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 0085020f FSUB float ptr [EAX + EBX*0x1 + 0x4] */
        double v_ = (double)rdf32((c->r[0] + c->r[3] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00850213 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[7] + 0x4u)));  /* 00850217 FLD float ptr [EDI + 0x4] */
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0085021a MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 0085021e FSUB float ptr [EAX + EBX*0x1 + 0x4] */
        double v_ = (double)rdf32((c->r[0] + c->r[3] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00850222 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[7] + 0x8u)));  /* 00850226 FLD float ptr [EDI + 0x8] */
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 00850229 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 0085022d FSUB float ptr [EAX + EBX*0x1 + 0x8] */
        double v_ = (double)rdf32((c->r[0] + c->r[3] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00850231 FSTP float ptr [ESP + 0x50] */
        wrf32((c->r[4] + 0x50u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[7] + 0x8u)));  /* 00850235 FLD float ptr [EDI + 0x8] */
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00850238 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0085023c FSUB float ptr [EAX + EBX*0x1 + 0x8] */
        double v_ = (double)rdf32((c->r[0] + c->r[3] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00850240 FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[5] + c->r[2] * 8u)));  /* 00850244 FLD float ptr [EBP + EDX*0x8] */
    {   /* 00850248 FSUB float ptr [EBP + ECX*0x8] */
        double v_ = (double)rdf32((c->r[5] + c->r[1] * 8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0085024c FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[5] + c->r[7] * 8u)));  /* 00850250 FLD float ptr [EBP + EDI*0x8] */
    {   /* 00850254 FSUB float ptr [EBP + ECX*0x8] */
        double v_ = (double)rdf32((c->r[5] + c->r[1] * 8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = (c->r[5] + c->r[1] * 8u + 0x4u);  /* 00850258 LEA ECX,dword ptr [EBP + ECX*0x8 + 0x4] */
    {   /* 0085025c FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[5] + c->r[2] * 8u + 0x4u)));  /* 00850260 FLD float ptr [EBP + EDX*0x8 + 0x4] */
    {   /* 00850264 FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[5] + c->r[7] * 8u + 0x4u)));  /* 00850266 FLD float ptr [EBP + EDI*0x8 + 0x4] */
    {   /* 0085026a FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0085026c FLD float ptr [ESP + 0x20] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00850270 FMUL ST1 */
    fpush_st(c, 2);  /* 00850272 FLD ST2 */
    {   /* 00850274 FMUL float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00850278 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 0085027a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 00850280 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 00850284 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 00850286 FMUL ST4 */
    fpush_st(c, 2);  /* 00850288 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0085028a FMUL ST4 */
    {   /* 0085028c FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 0085028e FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00850292 FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 00850296 FLD float ptr [ESP + 0x48] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0085029a FMUL ST1 */
    fpush_st(c, 2);  /* 0085029c FLD ST2 */
    {   /* 0085029e FMUL float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 008502a2 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 008502a4 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 008502a8 FSTP float ptr [ESP + 0x68] */
        wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 008502ac FMUL float ptr [ESP + 0x50] */
        double v_ = (double)rdf32((c->r[4] + 0x50u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fxch(c, 1);  /* 008502b0 FXCH ST0,ST1 */
    {   /* 008502b2 FMUL float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 008502b6 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 008502b8 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 008502bc FSTP float ptr [ESP + 0x6c] */
        wrf32((c->r[4] + 0x6cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 008502c0 FLD float ptr [ESP + 0x20] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 008502c4 FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 008502c6 FLD float ptr [ESP + 0x24] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 008502ca FMUL ST3 */
    {   /* 008502cc FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 008502ce FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 008502d2 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 008502d4 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x44u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008502e6 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 008502e8 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x4cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x50u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008502fc FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 008502fe FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00850302 FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x64u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + c->r[6]));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0085030d FSTP float ptr [EAX + ESI*0x1] */
        wrf32((c->r[0] + c->r[6]), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x68u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + c->r[6] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00850318 FSTP float ptr [EAX + ESI*0x1 + 0x4] */
        wrf32((c->r[0] + c->r[6] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] + c->r[6] + 0x8u);  /* 0085031c LEA EAX,dword ptr [EAX + ESI*0x1 + 0x8] */
    { const uint32_t left_ = rd32((c->r[4] + 0x6cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00850326 FSTP float ptr [EAX] */
        wrf32(c->r[0], reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x2cu)));  /* 00850328 MOVZX EAX,word ptr [ESP + 0x2c] */
    fpush(c, (double)rdf32((c->r[4] + 0x64u)));  /* 0085032d FLD float ptr [ESP + 0x64] */
    c->r[1] = (c->r[0] + c->r[0] * 2u);  /* 00850331 LEA ECX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[6] + c->r[1] * 4u);  /* 00850334 LEA EAX,dword ptr [ESI + ECX*0x4] */
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 00850337 MOV ECX,dword ptr [ESP + 0x60] */
    {   /* 0085033b FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0085033d FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x68u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00850346 FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x6cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00850350 FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 00850353 MOVZX EAX,word ptr [ESP + 0x18] */
    fpush(c, (double)rdf32((c->r[4] + 0x64u)));  /* 00850358 FLD float ptr [ESP + 0x64] */
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 0085035c LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[6] + c->r[2] * 4u);  /* 0085035f LEA EAX,dword ptr [ESI + EDX*0x4] */
    {   /* 00850362 FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00850364 FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x68u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0085036d FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x6cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00850377 FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x28u)));  /* 0085037a MOVZX EAX,word ptr [ESP + 0x28] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0085037f LEA EAX,dword ptr [EAX + EAX*0x2] */
    fpush_st(c, 1);  /* 00850382 FLD ST1 */
    c->r[0] = (c->r[1] + c->r[0] * 4u);  /* 00850384 LEA EAX,dword ptr [ECX + EAX*0x4] */
    {   /* 00850387 FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00850389 FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 0085038b FLD ST0 */
    {   /* 0085038d FADD float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00850390 FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x78u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0085039a FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x2cu)));  /* 0085039d MOVZX EAX,word ptr [ESP + 0x2c] */
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 008503a2 LEA EDX,dword ptr [EAX + EAX*0x2] */
    fpush_st(c, 1);  /* 008503a5 FLD ST1 */
    c->r[0] = (c->r[1] + c->r[2] * 4u);  /* 008503a7 LEA EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 008503aa FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 008503ac FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 008503ae FLD ST0 */
    {   /* 008503b0 FADD float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 008503b3 FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x78u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 008503bd FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 008503c0 MOVZX EAX,word ptr [ESP + 0x18] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 008503c5 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[1] + c->r[0] * 4u);  /* 008503c8 LEA EAX,dword ptr [ECX + EAX*0x4] */
    fxch(c, 1);  /* 008503cb FXCH ST0,ST1 */
    {   /* 008503cd FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 008503cf FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 008503d1 FADD float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 008503d4 FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x78u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 008503de FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x8503deu; recomp_jump(c, 0x8503e1u); return;
}
__attribute__((noinline)) void fn_008503e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008503e1 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 008503e5 INC EAX */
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
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 008503e6 MOVZX ECX,AX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 008503e9 MOV dword ptr [ESP + 0x34],EAX */
    {   /* 008503ed CMP ECX,dword ptr [ESP + 0x54] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[4] + 0x54u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x8503f1u; recomp_jump(c, 0x850130u); return; }  /* 008503f1 JB 0x850130 */
    c->eip = 0x8503f1u; recomp_jump(c, 0x8503f7u); return;
}
__attribute__((noinline)) void fn_008503f7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008503f7 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008503fb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008503fd CMP ECX,EAX */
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
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 008503ff MOV dword ptr [ESP + 0x54],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x850403u; recomp_jump(c, 0x850511u); return; }  /* 00850403 JBE 0x850511 */
    c->eip = 0x850403u; recomp_jump(c, 0x850409u); return;
}
__attribute__((noinline)) void fn_00850409(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00850409 LEA ESP,dword ptr [ESP] */
    c->eip = 0x850409u; recomp_jump(c, 0x850410u); return;
}
__attribute__((noinline)) void fn_00850410(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x58u));  /* 00850410 MOV EDX,dword ptr [ESP + 0x58] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 00850414 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 00850417 SHL EAX,0x2 */
    fpush(c, (double)rdf32((c->r[2] + c->r[0])));  /* 0085041a FLD float ptr [EDX + EAX*0x1] */
    c->r[3] = (c->r[2] + c->r[0] + 0x4u);  /* 0085041d LEA EBX,dword ptr [EDX + EAX*0x1 + 0x4] */
    {   /* 00850421 FMUL float ptr [ESI + EAX*0x1] */
        double v_ = (double)rdf32((c->r[6] + c->r[0]));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 00850424 MOV ECX,dword ptr [ESP + 0x38] */
    fpush(c, (double)rdf32(c->r[3]));  /* 00850428 FLD float ptr [EBX] */
    {   /* 0085042a ADD ECX,EAX */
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
    {   /* 0085042c FMUL float ptr [ESI + EAX*0x1 + 0x4] */
        double v_ = (double)rdf32((c->r[6] + c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[7] = c->r[1];  /* 00850430 MOV EDI,ECX */
    {   /* 00850432 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[2] + c->r[0] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0085043c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 0085043e FLD ST0 */
    {   /* 00850440 FMUL float ptr [EDX + EAX*0x1] */
        double v_ = (double)rdf32((c->r[2] + c->r[0]));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 00850443 FLD ST1 */
    {   /* 00850445 FMUL float ptr [EBX] */
        double v_ = (double)rdf32(c->r[3]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00850447 FSTP float ptr [ESP + 0x80] */
        wrf32((c->r[4] + 0x80u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0085044e FXCH ST0,ST1 */
    {   /* 00850450 FMUL float ptr [EDX + EAX*0x1 + 0x8] */
        double v_ = (double)rdf32((c->r[2] + c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00850454 FSTP float ptr [ESP + 0x84] */
        wrf32((c->r[4] + 0x84u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[6] + c->r[0])));  /* 0085045b FLD float ptr [ESI + EAX*0x1] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0085045e FSUB ST1 */
    {   /* 00850460 FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x64u));  /* 00850464 MOV EBP,dword ptr [ESP + 0x64] */
    fdrop(c);  /* 00850468 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[6] + c->r[0] + 0x4u)));  /* 0085046a FLD float ptr [ESI + EAX*0x1 + 0x4] */
    {   /* 0085046e FSUB float ptr [ESP + 0x80] */
        double v_ = (double)rdf32((c->r[4] + 0x80u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00850475 FSTP float ptr [ESP + 0x68] */
        wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[6] + c->r[0] + 0x8u)));  /* 00850479 FLD float ptr [ESI + EAX*0x1 + 0x8] */
    wr32(c->r[7], (uint32_t)(c->r[5]));  /* 0085047d MOV dword ptr [EDI],EBP */
    {   /* 0085047f FSUB float ptr [ESP + 0x84] */
        double v_ = (double)rdf32((c->r[4] + 0x84u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[5] = rd32((c->r[4] + 0x68u));  /* 00850486 MOV EBP,dword ptr [ESP + 0x68] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[5]));  /* 0085048a MOV dword ptr [EDI + 0x4],EBP */
    {   /* 0085048d FSTP float ptr [ESP + 0x6c] */
        wrf32((c->r[4] + 0x6cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x6cu));  /* 00850491 MOV EBP,dword ptr [ESP + 0x6c] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[5]));  /* 00850495 MOV dword ptr [EDI + 0x8],EBP */
    { const uint32_t left_ = rd32((c->r[1] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[3]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[2] + c->r[0] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008504a4 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 008504a6 FSTP float ptr [ESP + 0x70] */
        wrf32((c->r[4] + 0x70u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32(c->r[1]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[2] + c->r[0]));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 008504b6 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 008504b8 FSTP float ptr [ESP + 0x74] */
        wrf32((c->r[4] + 0x74u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[2] + c->r[0])));  /* 008504bc FLD float ptr [EDX + EAX*0x1] */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 008504bf MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 008504c3 FMUL float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[7] = (c->r[2] + c->r[0]);  /* 008504c6 LEA EDI,dword ptr [EDX + EAX*0x1] */
    fpush(c, (double)rdf32(c->r[1]));  /* 008504c9 FLD float ptr [ECX] */
    c->r[2] = rd32((c->r[4] + 0x70u));  /* 008504cb MOV EDX,dword ptr [ESP + 0x70] */
    {   /* 008504cf FMUL float ptr [EBX] */
        double v_ = (double)rdf32(c->r[3]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[0] = c->r[7];  /* 008504d1 MOV EAX,EDI */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 008504d3 MOV dword ptr [EAX],EDX */
    c->r[2] = rd32((c->r[4] + 0x74u));  /* 008504d5 MOV EDX,dword ptr [ESP + 0x74] */
    {   /* 008504d9 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 008504db MOV dword ptr [EAX + 0x4],EDX */
    {   /* 008504de FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x78u));  /* 008504e2 MOV EDX,dword ptr [ESP + 0x78] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 008504e6 MOV dword ptr [EAX + 0x8],EDX */
    {   /* 008504e9 CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x8504eeu);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x8504e9u; recomp_jump(c, 0x8504eeu); return;
}
__attribute__((noinline)) void fn_008504ee(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008504ee FSTP ST0 */
    c->r[1] = c->r[7];  /* 008504f0 MOV ECX,EDI */
    {   /* 008504f2 CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x8504f7u);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x8504f2u; recomp_jump(c, 0x8504f7u); return;
}
__attribute__((noinline)) void fn_008504f7(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 008504f7 FSTP ST0 */
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 008504f9 MOV EAX,dword ptr [ESP + 0x54] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008504fd MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00850501 INC EAX */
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
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 00850502 MOV dword ptr [ESP + 0x54],EAX */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 00850506 MOVZX EAX,AX */
    {   /* 00850509 CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x85050bu; recomp_jump(c, 0x850410u); return; }  /* 0085050b JB 0x850410 */
    c->eip = 0x85050bu; recomp_jump(c, 0x850511u); return;
}
__attribute__((noinline)) void fn_00850511(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 00850511 MOV EDI,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 00850515 MOV EAX,dword ptr [ESP + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 00850519 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 0085051d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[0]));  /* 0085051e MOV dword ptr [EDI + 0xc],EAX */
    wr32((c->r[7] + 0x10u), (uint32_t)(c->r[1]));  /* 00850521 MOV dword ptr [EDI + 0x10],ECX */
    {   /* 00850524 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x850529u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x850524u; recomp_jump(c, 0x850529u); return;
}
__attribute__((noinline)) void fn_00850529(X86 *RECOMP_CTX c) {
    {   /* 00850529 ADD ESP,0x4 */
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
    c->r[0] = c->r[7];  /* 0085052c MOV EAX,EDI */
    c->eip = 0x85052cu; recomp_jump(c, 0x85052eu); return;
}
__attribute__((noinline)) void fn_0085052e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x88u));  /* 0085052e MOV ECX,dword ptr [ESP + 0x88] */
    {   /* 00850535 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00850536 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00850537 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00850538 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00850539 MOV dword ptr FS:[0x0],ECX */
    {   /* 00850540 ADD ESP,0x84 */
        uint32_t a_ = c->r[4], b_ = 0x84u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00850546 RET */
}
bool unit_00850004(X86* c, uint32_t va) {
    switch (va) {
    case 0x850004: fn_00850004(c); return true;
    case 0x85000e: fn_0085000e(c); return true;
    case 0x85001d: fn_0085001d(c); return true;
    case 0x850033: fn_00850033(c); return true;
    case 0x850041: fn_00850041(c); return true;
    case 0x850047: fn_00850047(c); return true;
    case 0x850049: fn_00850049(c); return true;
    case 0x850086: fn_00850086(c); return true;
    case 0x85009e: fn_0085009e(c); return true;
    case 0x8500b0: fn_008500b0(c); return true;
    case 0x8500b6: fn_008500b6(c); return true;
    case 0x8500be: fn_008500be(c); return true;
    case 0x8500d3: fn_008500d3(c); return true;
    case 0x8500eb: fn_008500eb(c); return true;
    case 0x8500fd: fn_008500fd(c); return true;
    case 0x850103: fn_00850103(c); return true;
    case 0x85010b: fn_0085010b(c); return true;
    case 0x85012d: fn_0085012d(c); return true;
    case 0x850130: fn_00850130(c); return true;
    case 0x850138: fn_00850138(c); return true;
    case 0x850162: fn_00850162(c); return true;
    case 0x850176: fn_00850176(c); return true;
    case 0x85017f: fn_0085017f(c); return true;
    case 0x8501a2: fn_008501a2(c); return true;
    case 0x8501ae: fn_008501ae(c); return true;
    case 0x8501b7: fn_008501b7(c); return true;
    case 0x8501c0: fn_008501c0(c); return true;
    case 0x8501c9: fn_008501c9(c); return true;
    case 0x8503e1: fn_008503e1(c); return true;
    case 0x8503f7: fn_008503f7(c); return true;
    case 0x850409: fn_00850409(c); return true;
    case 0x850410: fn_00850410(c); return true;
    case 0x8504ee: fn_008504ee(c); return true;
    case 0x8504f7: fn_008504f7(c); return true;
    case 0x850511: fn_00850511(c); return true;
    case 0x850529: fn_00850529(c); return true;
    case 0x85052e: fn_0085052e(c); return true;
    default: return false;
    }
}
