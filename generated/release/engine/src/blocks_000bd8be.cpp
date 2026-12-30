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
__attribute__((noinline)) void fn_004bd8be(X86 *RECOMP_CTX c) {
    {   /* 004bd8be NEG EAX */
        uint32_t b_ = c->r[0], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bd8c0 SBB EAX,EAX */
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
    {   /* 004bd8c2 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 004bd8c4 MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x4bd8c8u; recomp_jump(c, 0x4bdef7u); return; }  /* 004bd8c8 JE 0x4bdef7 */
    c->eip = 0x4bd8c8u; recomp_jump(c, 0x4bd8ceu); return;
}
__attribute__((noinline)) void fn_004bd8ce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004bd8ce MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 004bd8d2 MOV EDX,dword ptr [ECX + 0x24] */
    c->r[0] = rd32((c->r[2] + c->r[7] * 4u + 0x30u));  /* 004bd8d5 MOV EAX,dword ptr [EDX + EDI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 004bd8d9 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 004bd8dc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd8deu; recomp_jump(c, 0x4bd8f6u); return; }  /* 004bd8de JE 0x4bd8f6 */
    c->eip = 0x4bd8deu; recomp_jump(c, 0x4bd8e0u); return;
}
__attribute__((noinline)) void fn_004bd8e0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x84u);  /* 004bd8e0 LEA EDX,dword ptr [ESP + 0x84] */
    {   /* 004bd8e7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd8e8 CALL 0x4b7760 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bd8edu);
        recomp_call(c, 0x4b7760u);
    }
    c->eip = 0x4bd8e8u; recomp_jump(c, 0x4bd8edu); return;
}
__attribute__((noinline)) void fn_004bd8ed(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 004bd8ed MOV dword ptr [ESP + 0x24],EAX */
    {   /* 004bd8f1 OR EBX,0x1 */
        uint32_t r_ = (c->r[3] | 0x1u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd8f4u; recomp_jump(c, 0x4bd909u); return;  /* 004bd8f4 JMP 0x4bd909 */
}
__attribute__((noinline)) void fn_004bd8f6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x60u), (uint32_t)(0x0u));  /* 004bd8f6 MOV dword ptr [ESP + 0x60],0x0 */
    c->r[0] = (c->r[4] + 0x60u);  /* 004bd8fe LEA EAX,dword ptr [ESP + 0x60] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 004bd902 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 004bd906 OR EBX,0x2 */
        uint32_t r_ = (c->r[3] | 0x2u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd906u; recomp_jump(c, 0x4bd909u); return;
}
__attribute__((noinline)) void fn_004bd909(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004bd909 MOV ESI,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 004bd90d MOV ECX,dword ptr [ESI + 0x24] */
    c->r[2] = rd32((c->r[1] + c->r[7] * 4u + 0x30u));  /* 004bd910 MOV EDX,dword ptr [ECX + EDI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[2] + 0x18u));  /* 004bd914 MOV ECX,dword ptr [EDX + 0x18] */
    {   /* 004bd917 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bd919 CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd91bu; recomp_jump(c, 0x4bd933u); return; }  /* 004bd91b JE 0x4bd933 */
    c->eip = 0x4bd91bu; recomp_jump(c, 0x4bd91du); return;
}
__attribute__((noinline)) void fn_004bd91d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x80u);  /* 004bd91d LEA EAX,dword ptr [ESP + 0x80] */
    {   /* 004bd924 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd925 CALL 0x4b7760 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bd92au);
        recomp_call(c, 0x4b7760u);
    }
    c->eip = 0x4bd925u; recomp_jump(c, 0x4bd92au); return;
}
__attribute__((noinline)) void fn_004bd92a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 004bd92a MOV dword ptr [ESP + 0x28],EAX */
    {   /* 004bd92e OR EBX,0x4 */
        uint32_t r_ = (c->r[3] | 0x4u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd931u; recomp_jump(c, 0x4bd942u); return;  /* 004bd931 JMP 0x4bd942 */
}
__attribute__((noinline)) void fn_004bd933(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[5]));  /* 004bd933 MOV dword ptr [ESP + 0x5c],EBP */
    c->r[1] = (c->r[4] + 0x5cu);  /* 004bd937 LEA ECX,dword ptr [ESP + 0x5c] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 004bd93b MOV dword ptr [ESP + 0x28],ECX */
    {   /* 004bd93f OR EBX,0x8 */
        uint32_t r_ = (c->r[3] | 0x8u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd93fu; recomp_jump(c, 0x4bd942u); return;
}
__attribute__((noinline)) void fn_004bd942(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 004bd942 MOV EDX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[2] + c->r[7] * 4u + 0x30u));  /* 004bd945 MOV EAX,dword ptr [EDX + EDI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[0] + 0x14u));  /* 004bd949 MOV ECX,dword ptr [EAX + 0x14] */
    {   /* 004bd94c CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd94eu; recomp_jump(c, 0x4bd963u); return; }  /* 004bd94e JE 0x4bd963 */
    c->eip = 0x4bd94eu; recomp_jump(c, 0x4bd950u); return;
}
__attribute__((noinline)) void fn_004bd950(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x7cu);  /* 004bd950 LEA EDX,dword ptr [ESP + 0x7c] */
    {   /* 004bd954 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd955 CALL 0x4b7760 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bd95au);
        recomp_call(c, 0x4b7760u);
    }
    c->eip = 0x4bd955u; recomp_jump(c, 0x4bd95au); return;
}
__attribute__((noinline)) void fn_004bd95a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 004bd95a MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 004bd95e OR EBX,0x10 */
        uint32_t r_ = (c->r[3] | 0x10u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd961u; recomp_jump(c, 0x4bd972u); return;  /* 004bd961 JMP 0x4bd972 */
}
__attribute__((noinline)) void fn_004bd963(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[5]));  /* 004bd963 MOV dword ptr [ESP + 0x58],EBP */
    c->r[0] = (c->r[4] + 0x58u);  /* 004bd967 LEA EAX,dword ptr [ESP + 0x58] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 004bd96b MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 004bd96f OR EBX,0x20 */
        uint32_t r_ = (c->r[3] | 0x20u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd96fu; recomp_jump(c, 0x4bd972u); return;
}
__attribute__((noinline)) void fn_004bd972(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 004bd972 MOV ECX,dword ptr [ESI + 0x24] */
    c->r[2] = rd32((c->r[1] + c->r[7] * 4u + 0x30u));  /* 004bd975 MOV EDX,dword ptr [ECX + EDI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[2] + 0x10u));  /* 004bd979 MOV ECX,dword ptr [EDX + 0x10] */
    {   /* 004bd97c CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd97eu; recomp_jump(c, 0x4bd991u); return; }  /* 004bd97e JE 0x4bd991 */
    c->eip = 0x4bd97eu; recomp_jump(c, 0x4bd980u); return;
}
__attribute__((noinline)) void fn_004bd980(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x78u);  /* 004bd980 LEA EAX,dword ptr [ESP + 0x78] */
    {   /* 004bd984 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd985 CALL 0x4b7760 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bd98au);
        recomp_call(c, 0x4b7760u);
    }
    c->eip = 0x4bd985u; recomp_jump(c, 0x4bd98au); return;
}
__attribute__((noinline)) void fn_004bd98a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004bd98a MOV EDI,EAX */
    {   /* 004bd98c OR EBX,0x40 */
        uint32_t r_ = (c->r[3] | 0x40u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd98fu; recomp_jump(c, 0x4bd9a3u); return;  /* 004bd98f JMP 0x4bd9a3 */
}
__attribute__((noinline)) void fn_004bd991(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x54u), (uint32_t)(0x0u));  /* 004bd991 MOV dword ptr [ESP + 0x54],0x0 */
    c->r[7] = (c->r[4] + 0x54u);  /* 004bd999 LEA EDI,dword ptr [ESP + 0x54] */
    {   /* 004bd99d OR EBX,0x80 */
        uint32_t r_ = (c->r[3] | 0x80u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd99du; recomp_jump(c, 0x4bd9a3u); return;
}
__attribute__((noinline)) void fn_004bd9a3(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 004bd9a3 MOV EBP,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 004bd9a7 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 004bd9aa MOV ESI,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[1] + c->r[6] * 4u + 0x30u));  /* 004bd9ae MOV EDX,dword ptr [ECX + ESI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[2] + 0xcu));  /* 004bd9b2 MOV ECX,dword ptr [EDX + 0xc] */
    {   /* 004bd9b5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd9b7u; recomp_jump(c, 0x4bd9cfu); return; }  /* 004bd9b7 JE 0x4bd9cf */
    c->eip = 0x4bd9b7u; recomp_jump(c, 0x4bd9b9u); return;
}
__attribute__((noinline)) void fn_004bd9b9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x74u);  /* 004bd9b9 LEA EAX,dword ptr [ESP + 0x74] */
    {   /* 004bd9bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd9be CALL 0x4b7760 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bd9c3u);
        recomp_call(c, 0x4b7760u);
    }
    c->eip = 0x4bd9beu; recomp_jump(c, 0x4bd9c3u); return;
}
__attribute__((noinline)) void fn_004bd9c3(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 004bd9c3 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 004bd9c7 OR EBX,0x100 */
        uint32_t r_ = (c->r[3] | 0x100u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd9cdu; recomp_jump(c, 0x4bd9e5u); return;  /* 004bd9cd JMP 0x4bd9e5 */
}
__attribute__((noinline)) void fn_004bd9cf(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x50u), (uint32_t)(0x0u));  /* 004bd9cf MOV dword ptr [ESP + 0x50],0x0 */
    c->r[1] = (c->r[4] + 0x50u);  /* 004bd9d7 LEA ECX,dword ptr [ESP + 0x50] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 004bd9db MOV dword ptr [ESP + 0x30],ECX */
    {   /* 004bd9df OR EBX,0x200 */
        uint32_t r_ = (c->r[3] | 0x200u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bd9dfu; recomp_jump(c, 0x4bd9e5u); return;
}
__attribute__((noinline)) void fn_004bd9e5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 004bd9e5 MOV EDX,dword ptr [EBP + 0x24] */
    c->r[0] = rd32((c->r[2] + c->r[6] * 4u + 0x30u));  /* 004bd9e8 MOV EAX,dword ptr [EDX + ESI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 004bd9ec MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 004bd9ef TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bd9f1u; recomp_jump(c, 0x4bda07u); return; }  /* 004bd9f1 JE 0x4bda07 */
    c->eip = 0x4bd9f1u; recomp_jump(c, 0x4bd9f3u); return;
}
__attribute__((noinline)) void fn_004bd9f3(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x70u);  /* 004bd9f3 LEA EDX,dword ptr [ESP + 0x70] */
    {   /* 004bd9f7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bd9f8 CALL 0x4b7760 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bd9fdu);
        recomp_call(c, 0x4b7760u);
    }
    c->eip = 0x4bd9f8u; recomp_jump(c, 0x4bd9fdu); return;
}
__attribute__((noinline)) void fn_004bd9fd(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004bd9fd MOV EBP,EAX */
    {   /* 004bd9ff OR EBX,0x400 */
        uint32_t r_ = (c->r[3] | 0x400u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bda05u; recomp_jump(c, 0x4bda19u); return;  /* 004bda05 JMP 0x4bda19 */
}
__attribute__((noinline)) void fn_004bda07(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 004bda07 MOV dword ptr [ESP + 0x4c],0x0 */
    c->r[5] = (c->r[4] + 0x4cu);  /* 004bda0f LEA EBP,dword ptr [ESP + 0x4c] */
    {   /* 004bda13 OR EBX,0x800 */
        uint32_t r_ = (c->r[3] | 0x800u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bda13u; recomp_jump(c, 0x4bda19u); return;
}
__attribute__((noinline)) void fn_004bda19(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004bda19 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 004bda1d MOV ECX,dword ptr [EAX + 0x24] */
    c->r[2] = rd32((c->r[1] + c->r[6] * 4u + 0x30u));  /* 004bda20 MOV EDX,dword ptr [ECX + ESI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 004bda24 MOV ECX,dword ptr [EDX + 0x4] */
    {   /* 004bda27 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bda29u; recomp_jump(c, 0x4bda41u); return; }  /* 004bda29 JE 0x4bda41 */
    c->eip = 0x4bda29u; recomp_jump(c, 0x4bda2bu); return;
}
__attribute__((noinline)) void fn_004bda2b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x6cu);  /* 004bda2b LEA EAX,dword ptr [ESP + 0x6c] */
    {   /* 004bda2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bda30 CALL 0x4b7760 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bda35u);
        recomp_call(c, 0x4b7760u);
    }
    c->eip = 0x4bda30u; recomp_jump(c, 0x4bda35u); return;
}
__attribute__((noinline)) void fn_004bda35(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 004bda35 MOV dword ptr [ESP + 0x34],EAX */
    {   /* 004bda39 OR EBX,0x1000 */
        uint32_t r_ = (c->r[3] | 0x1000u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bda3fu; recomp_jump(c, 0x4bda57u); return;  /* 004bda3f JMP 0x4bda57 */
}
__attribute__((noinline)) void fn_004bda41(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x48u), (uint32_t)(0x0u));  /* 004bda41 MOV dword ptr [ESP + 0x48],0x0 */
    c->r[1] = (c->r[4] + 0x48u);  /* 004bda49 LEA ECX,dword ptr [ESP + 0x48] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 004bda4d MOV dword ptr [ESP + 0x34],ECX */
    {   /* 004bda51 OR EBX,0x2000 */
        uint32_t r_ = (c->r[3] | 0x2000u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bda51u; recomp_jump(c, 0x4bda57u); return;
}
__attribute__((noinline)) void fn_004bda57(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004bda57 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[2] + 0x24u));  /* 004bda5b MOV EAX,dword ptr [EDX + 0x24] */
    c->r[1] = rd32((c->r[0] + c->r[6] * 4u + 0x30u));  /* 004bda5e MOV ECX,dword ptr [EAX + ESI*0x4 + 0x30] */
    c->r[1] = rd32(c->r[1]);  /* 004bda62 MOV ECX,dword ptr [ECX] */
    {   /* 004bda64 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bda66u; recomp_jump(c, 0x4bda7eu); return; }  /* 004bda66 JE 0x4bda7e */
    c->eip = 0x4bda66u; recomp_jump(c, 0x4bda68u); return;
}
__attribute__((noinline)) void fn_004bda68(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x68u);  /* 004bda68 LEA EDX,dword ptr [ESP + 0x68] */
    {   /* 004bda6c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bda6d CALL 0x4b7760 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bda72u);
        recomp_call(c, 0x4b7760u);
    }
    c->eip = 0x4bda6du; recomp_jump(c, 0x4bda72u); return;
}
__attribute__((noinline)) void fn_004bda72(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 004bda72 MOV dword ptr [ESP + 0x38],EAX */
    {   /* 004bda76 OR EBX,0x4000 */
        uint32_t r_ = (c->r[3] | 0x4000u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bda7cu; recomp_jump(c, 0x4bda94u); return;  /* 004bda7c JMP 0x4bda94 */
}
__attribute__((noinline)) void fn_004bda7e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 004bda7e MOV dword ptr [ESP + 0x44],0x0 */
    c->r[0] = (c->r[4] + 0x44u);  /* 004bda86 LEA EAX,dword ptr [ESP + 0x44] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 004bda8a MOV dword ptr [ESP + 0x38],EAX */
    {   /* 004bda8e OR EBX,0x8000 */
        uint32_t r_ = (c->r[3] | 0x8000u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bda8eu; recomp_jump(c, 0x4bda94u); return;
}
__attribute__((noinline)) void fn_004bda94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004bda94 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 004bda98 MOV EDX,dword ptr [ECX + 0x24] */
    c->r[1] = rd32((c->r[2] + c->r[6] * 4u + 0x20u));  /* 004bda9b MOV ECX,dword ptr [EDX + ESI*0x4 + 0x20] */
    {   /* 004bda9f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bdaa1u; recomp_jump(c, 0x4bdac4u); return; }  /* 004bdaa1 JE 0x4bdac4 */
    c->eip = 0x4bdaa1u; recomp_jump(c, 0x4bdaa3u); return;
}
__attribute__((noinline)) void fn_004bdaa3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x64u);  /* 004bdaa3 LEA EAX,dword ptr [ESP + 0x64] */
    {   /* 004bdaa7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdaa8 CALL 0x4b7760 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdaadu);
        recomp_call(c, 0x4b7760u);
    }
    c->eip = 0x4bdaa8u; recomp_jump(c, 0x4bdaadu); return;
}
__attribute__((noinline)) void fn_004bdaad(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 004bdaad MOV dword ptr [ESP + 0x3c],EAX */
    wr32((c->r[4] + 0x90u), (uint32_t)(0x10u));  /* 004bdab1 MOV dword ptr [ESP + 0x90],0x10 */
    {   /* 004bdabc OR EBX,0x10000 */
        uint32_t r_ = (c->r[3] | 0x10000u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bdac2u; recomp_jump(c, 0x4bdae5u); return;  /* 004bdac2 JMP 0x4bdae5 */
}
__attribute__((noinline)) void fn_004bdac4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 004bdac4 MOV dword ptr [ESP + 0x40],0x0 */
    c->r[1] = (c->r[4] + 0x40u);  /* 004bdacc LEA ECX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 004bdad0 MOV dword ptr [ESP + 0x3c],ECX */
    wr32((c->r[4] + 0x90u), (uint32_t)(0x11u));  /* 004bdad4 MOV dword ptr [ESP + 0x90],0x11 */
    {   /* 004bdadf OR EBX,0x20000 */
        uint32_t r_ = (c->r[3] | 0x20000u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bdadfu; recomp_jump(c, 0x4bdae5u); return;
}
__attribute__((noinline)) void fn_004bdae5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 004bdae5 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32(c->r[2]);  /* 004bdae9 MOV ECX,dword ptr [EDX] */
    c->r[5] = rd32(c->r[5]);  /* 004bdaeb MOV EBP,dword ptr [EBP] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 004bdaee MOV EAX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32(c->r[0]);  /* 004bdaf2 MOV EDX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 004bdaf4 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[6] = rd32(c->r[0]);  /* 004bdaf8 MOV ESI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 004bdafa MOV EAX,dword ptr [ESP + 0x30] */
    c->r[7] = rd32(c->r[7]);  /* 004bdafe MOV EDI,dword ptr [EDI] */
    c->r[0] = rd32(c->r[0]);  /* 004bdb00 MOV EAX,dword ptr [EAX] */
    {   /* 004bdb02 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[5]));  /* 004bdb03 MOV dword ptr [ESP + 0x34],EBP */
    c->r[5] = rd32((c->r[4] + 0x38u));  /* 004bdb07 MOV EBP,dword ptr [ESP + 0x38] */
    c->r[5] = rd32(c->r[5]);  /* 004bdb0b MOV EBP,dword ptr [EBP] */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 004bdb0e MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 004bdb12 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdb13 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 004bdb14 MOV dword ptr [ESP + 0x40],EBP */
    c->r[5] = rd32((c->r[4] + 0x44u));  /* 004bdb18 MOV EBP,dword ptr [ESP + 0x44] */
    c->r[5] = rd32(c->r[5]);  /* 004bdb1c MOV EBP,dword ptr [EBP] */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 004bdb1f MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 004bdb23 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdb24 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdb25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 004bdb26 MOV ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[5]));  /* 004bdb2a MOV dword ptr [ESP + 0x50],EBP */
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 004bdb2e MOV EAX,dword ptr [ESP + 0x50] */
    c->r[5] = rd32((c->r[4] + 0x54u));  /* 004bdb32 MOV EBP,dword ptr [ESP + 0x54] */
    c->r[5] = rd32(c->r[5]);  /* 004bdb36 MOV EBP,dword ptr [EBP] */
    {   /* 004bdb39 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdb3a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdb3b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 004bdb3c MOV dword ptr [ESP + 0x34],EBX */
    {   /* 004bdb40 CALL 0x87cb10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdb45u);
        recomp_call(c, 0x87cb10u);
    }
    c->eip = 0x4bdb40u; recomp_jump(c, 0x4bdb45u); return;
}
__attribute__((noinline)) void fn_004bdb45(X86 *RECOMP_CTX c) {
    {   /* 004bdb45 TEST EBX,0x20000 */
        uint32_t r_ = (c->r[3] & 0x20000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x10u));  /* 004bdb4b MOV dword ptr [ESP + 0x90],0x10 */
    if (c->eflags_zf) { c->eip = 0x4bdb56u; recomp_jump(c, 0x4bdb6bu); return; }  /* 004bdb56 JE 0x4bdb6b */
    c->eip = 0x4bdb56u; recomp_jump(c, 0x4bdb58u); return;
}
__attribute__((noinline)) void fn_004bdb58(X86 *RECOMP_CTX c) {
    {   /* 004bdb58 AND EBX,0xfffdffff */
        uint32_t r_ = (c->r[3] & 0xfffdffffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x40u);  /* 004bdb5e LEA ECX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdb62 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdb66 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdb6bu);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdb66u; recomp_jump(c, 0x4bdb6bu); return;
}
__attribute__((noinline)) void fn_004bdb6b(X86 *RECOMP_CTX c) {
    {   /* 004bdb6b TEST EBX,0x10000 */
        uint32_t r_ = (c->r[3] & 0x10000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0xfu));  /* 004bdb71 MOV dword ptr [ESP + 0x90],0xf */
    if (c->eflags_zf) { c->eip = 0x4bdb7cu; recomp_jump(c, 0x4bdb91u); return; }  /* 004bdb7c JE 0x4bdb91 */
    c->eip = 0x4bdb7cu; recomp_jump(c, 0x4bdb7eu); return;
}
__attribute__((noinline)) void fn_004bdb7e(X86 *RECOMP_CTX c) {
    {   /* 004bdb7e AND EBX,0xfffeffff */
        uint32_t r_ = (c->r[3] & 0xfffeffffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x64u);  /* 004bdb84 LEA ECX,dword ptr [ESP + 0x64] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdb88 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdb8c CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdb91u);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdb8cu; recomp_jump(c, 0x4bdb91u); return;
}
__attribute__((noinline)) void fn_004bdb91(X86 *RECOMP_CTX c) {
    {   /* 004bdb91 TEST BH,BH */
        uint32_t r_ = ((uint8_t)(c->r[3] >> 8) & (uint8_t)(c->r[3] >> 8)) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0xeu));  /* 004bdb93 MOV dword ptr [ESP + 0x90],0xe */
    if (!c->eflags_sf) { c->eip = 0x4bdb9eu; recomp_jump(c, 0x4bdbb3u); return; }  /* 004bdb9e JNS 0x4bdbb3 */
    c->eip = 0x4bdb9eu; recomp_jump(c, 0x4bdba0u); return;
}
__attribute__((noinline)) void fn_004bdba0(X86 *RECOMP_CTX c) {
    {   /* 004bdba0 AND EBX,0xffff7fff */
        uint32_t r_ = (c->r[3] & 0xffff7fffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 004bdba6 LEA ECX,dword ptr [ESP + 0x44] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdbaa MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdbae CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdbb3u);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdbaeu; recomp_jump(c, 0x4bdbb3u); return;
}
__attribute__((noinline)) void fn_004bdbb3(X86 *RECOMP_CTX c) {
    {   /* 004bdbb3 TEST BH,0x40 */
        uint32_t r_ = ((uint8_t)(c->r[3] >> 8) & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0xdu));  /* 004bdbb6 MOV dword ptr [ESP + 0x90],0xd */
    if (c->eflags_zf) { c->eip = 0x4bdbc1u; recomp_jump(c, 0x4bdbd6u); return; }  /* 004bdbc1 JE 0x4bdbd6 */
    c->eip = 0x4bdbc1u; recomp_jump(c, 0x4bdbc3u); return;
}
__attribute__((noinline)) void fn_004bdbc3(X86 *RECOMP_CTX c) {
    {   /* 004bdbc3 AND EBX,0xffffbfff */
        uint32_t r_ = (c->r[3] & 0xffffbfffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x68u);  /* 004bdbc9 LEA ECX,dword ptr [ESP + 0x68] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdbcd MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdbd1 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdbd6u);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdbd1u; recomp_jump(c, 0x4bdbd6u); return;
}
__attribute__((noinline)) void fn_004bdbd6(X86 *RECOMP_CTX c) {
    {   /* 004bdbd6 TEST BH,0x20 */
        uint32_t r_ = ((uint8_t)(c->r[3] >> 8) & 0x20u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0xcu));  /* 004bdbd9 MOV dword ptr [ESP + 0x90],0xc */
    if (c->eflags_zf) { c->eip = 0x4bdbe4u; recomp_jump(c, 0x4bdbf9u); return; }  /* 004bdbe4 JE 0x4bdbf9 */
    c->eip = 0x4bdbe4u; recomp_jump(c, 0x4bdbe6u); return;
}
__attribute__((noinline)) void fn_004bdbe6(X86 *RECOMP_CTX c) {
    {   /* 004bdbe6 AND EBX,0xffffdfff */
        uint32_t r_ = (c->r[3] & 0xffffdfffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x48u);  /* 004bdbec LEA ECX,dword ptr [ESP + 0x48] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdbf0 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdbf4 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdbf9u);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdbf4u; recomp_jump(c, 0x4bdbf9u); return;
}
__attribute__((noinline)) void fn_004bdbf9(X86 *RECOMP_CTX c) {
    {   /* 004bdbf9 TEST BH,0x10 */
        uint32_t r_ = ((uint8_t)(c->r[3] >> 8) & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0xbu));  /* 004bdbfc MOV dword ptr [ESP + 0x90],0xb */
    if (c->eflags_zf) { c->eip = 0x4bdc07u; recomp_jump(c, 0x4bdc1cu); return; }  /* 004bdc07 JE 0x4bdc1c */
    c->eip = 0x4bdc07u; recomp_jump(c, 0x4bdc09u); return;
}
__attribute__((noinline)) void fn_004bdc09(X86 *RECOMP_CTX c) {
    {   /* 004bdc09 AND EBX,0xffffefff */
        uint32_t r_ = (c->r[3] & 0xffffefffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x6cu);  /* 004bdc0f LEA ECX,dword ptr [ESP + 0x6c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdc13 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdc17 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdc1cu);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdc17u; recomp_jump(c, 0x4bdc1cu); return;
}
__attribute__((noinline)) void fn_004bdc1c(X86 *RECOMP_CTX c) {
    {   /* 004bdc1c TEST BH,0x8 */
        uint32_t r_ = ((uint8_t)(c->r[3] >> 8) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0xau));  /* 004bdc1f MOV dword ptr [ESP + 0x90],0xa */
    if (c->eflags_zf) { c->eip = 0x4bdc2au; recomp_jump(c, 0x4bdc3fu); return; }  /* 004bdc2a JE 0x4bdc3f */
    c->eip = 0x4bdc2au; recomp_jump(c, 0x4bdc2cu); return;
}
__attribute__((noinline)) void fn_004bdc2c(X86 *RECOMP_CTX c) {
    {   /* 004bdc2c AND EBX,0xfffff7ff */
        uint32_t r_ = (c->r[3] & 0xfffff7ffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x4cu);  /* 004bdc32 LEA ECX,dword ptr [ESP + 0x4c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdc36 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdc3a CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdc3fu);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdc3au; recomp_jump(c, 0x4bdc3fu); return;
}
__attribute__((noinline)) void fn_004bdc3f(X86 *RECOMP_CTX c) {
    {   /* 004bdc3f TEST BH,0x4 */
        uint32_t r_ = ((uint8_t)(c->r[3] >> 8) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x9u));  /* 004bdc42 MOV dword ptr [ESP + 0x90],0x9 */
    if (c->eflags_zf) { c->eip = 0x4bdc4du; recomp_jump(c, 0x4bdc62u); return; }  /* 004bdc4d JE 0x4bdc62 */
    c->eip = 0x4bdc4du; recomp_jump(c, 0x4bdc4fu); return;
}
__attribute__((noinline)) void fn_004bdc4f(X86 *RECOMP_CTX c) {
    {   /* 004bdc4f AND EBX,0xfffffbff */
        uint32_t r_ = (c->r[3] & 0xfffffbffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x70u);  /* 004bdc55 LEA ECX,dword ptr [ESP + 0x70] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdc59 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdc5d CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdc62u);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdc5du; recomp_jump(c, 0x4bdc62u); return;
}
__attribute__((noinline)) void fn_004bdc62(X86 *RECOMP_CTX c) {
    {   /* 004bdc62 TEST BH,0x2 */
        uint32_t r_ = ((uint8_t)(c->r[3] >> 8) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x8u));  /* 004bdc65 MOV dword ptr [ESP + 0x90],0x8 */
    if (c->eflags_zf) { c->eip = 0x4bdc70u; recomp_jump(c, 0x4bdc85u); return; }  /* 004bdc70 JE 0x4bdc85 */
    c->eip = 0x4bdc70u; recomp_jump(c, 0x4bdc72u); return;
}
__attribute__((noinline)) void fn_004bdc72(X86 *RECOMP_CTX c) {
    {   /* 004bdc72 AND EBX,0xfffffdff */
        uint32_t r_ = (c->r[3] & 0xfffffdffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x50u);  /* 004bdc78 LEA ECX,dword ptr [ESP + 0x50] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdc7c MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdc80 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdc85u);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdc80u; recomp_jump(c, 0x4bdc85u); return;
}
__attribute__((noinline)) void fn_004bdc85(X86 *RECOMP_CTX c) {
    {   /* 004bdc85 TEST BH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[3] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x7u));  /* 004bdc88 MOV dword ptr [ESP + 0x90],0x7 */
    if (c->eflags_zf) { c->eip = 0x4bdc93u; recomp_jump(c, 0x4bdca8u); return; }  /* 004bdc93 JE 0x4bdca8 */
    c->eip = 0x4bdc93u; recomp_jump(c, 0x4bdc95u); return;
}
__attribute__((noinline)) void fn_004bdc95(X86 *RECOMP_CTX c) {
    {   /* 004bdc95 AND EBX,0xfffffeff */
        uint32_t r_ = (c->r[3] & 0xfffffeffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x74u);  /* 004bdc9b LEA ECX,dword ptr [ESP + 0x74] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdc9f MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdca3 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdca8u);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdca3u; recomp_jump(c, 0x4bdca8u); return;
}
__attribute__((noinline)) void fn_004bdca8(X86 *RECOMP_CTX c) {
    {   /* 004bdca8 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x6u));  /* 004bdcaa MOV dword ptr [ESP + 0x90],0x6 */
    if (!c->eflags_sf) { c->eip = 0x4bdcb5u; recomp_jump(c, 0x4bdccau); return; }  /* 004bdcb5 JNS 0x4bdcca */
    c->eip = 0x4bdcb5u; recomp_jump(c, 0x4bdcb7u); return;
}
__attribute__((noinline)) void fn_004bdcb7(X86 *RECOMP_CTX c) {
    {   /* 004bdcb7 AND EBX,0xffffff7f */
        uint32_t r_ = (c->r[3] & 0xffffff7fu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 004bdcbd LEA ECX,dword ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdcc1 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdcc5 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdccau);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdcc5u; recomp_jump(c, 0x4bdccau); return;
}
__attribute__((noinline)) void fn_004bdcca(X86 *RECOMP_CTX c) {
    {   /* 004bdcca TEST BL,0x40 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x5u));  /* 004bdccd MOV dword ptr [ESP + 0x90],0x5 */
    if (c->eflags_zf) { c->eip = 0x4bdcd8u; recomp_jump(c, 0x4bdceau); return; }  /* 004bdcd8 JE 0x4bdcea */
    c->eip = 0x4bdcd8u; recomp_jump(c, 0x4bdcdau); return;
}
__attribute__((noinline)) void fn_004bdcda(X86 *RECOMP_CTX c) {
    {   /* 004bdcda AND EBX,0xffffffbf */
        uint32_t r_ = (c->r[3] & 0xffffffbfu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x78u);  /* 004bdcdd LEA ECX,dword ptr [ESP + 0x78] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdce1 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdce5 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdceau);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdce5u; recomp_jump(c, 0x4bdceau); return;
}
__attribute__((noinline)) void fn_004bdcea(X86 *RECOMP_CTX c) {
    {   /* 004bdcea TEST BL,0x20 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x20u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x4u));  /* 004bdced MOV dword ptr [ESP + 0x90],0x4 */
    if (c->eflags_zf) { c->eip = 0x4bdcf8u; recomp_jump(c, 0x4bdd0au); return; }  /* 004bdcf8 JE 0x4bdd0a */
    c->eip = 0x4bdcf8u; recomp_jump(c, 0x4bdcfau); return;
}
__attribute__((noinline)) void fn_004bdcfa(X86 *RECOMP_CTX c) {
    {   /* 004bdcfa AND EBX,0xffffffdf */
        uint32_t r_ = (c->r[3] & 0xffffffdfu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 004bdcfd LEA ECX,dword ptr [ESP + 0x58] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdd01 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdd05 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdd0au);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdd05u; recomp_jump(c, 0x4bdd0au); return;
}
__attribute__((noinline)) void fn_004bdd0a(X86 *RECOMP_CTX c) {
    {   /* 004bdd0a TEST BL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x3u));  /* 004bdd0d MOV dword ptr [ESP + 0x90],0x3 */
    if (c->eflags_zf) { c->eip = 0x4bdd18u; recomp_jump(c, 0x4bdd2au); return; }  /* 004bdd18 JE 0x4bdd2a */
    c->eip = 0x4bdd18u; recomp_jump(c, 0x4bdd1au); return;
}
__attribute__((noinline)) void fn_004bdd1a(X86 *RECOMP_CTX c) {
    {   /* 004bdd1a AND EBX,0xffffffef */
        uint32_t r_ = (c->r[3] & 0xffffffefu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x7cu);  /* 004bdd1d LEA ECX,dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdd21 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdd25 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdd2au);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdd25u; recomp_jump(c, 0x4bdd2au); return;
}
__attribute__((noinline)) void fn_004bdd2a(X86 *RECOMP_CTX c) {
    {   /* 004bdd2a TEST BL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x2u));  /* 004bdd2d MOV dword ptr [ESP + 0x90],0x2 */
    if (c->eflags_zf) { c->eip = 0x4bdd38u; recomp_jump(c, 0x4bdd4au); return; }  /* 004bdd38 JE 0x4bdd4a */
    c->eip = 0x4bdd38u; recomp_jump(c, 0x4bdd3au); return;
}
__attribute__((noinline)) void fn_004bdd3a(X86 *RECOMP_CTX c) {
    {   /* 004bdd3a AND EBX,0xfffffff7 */
        uint32_t r_ = (c->r[3] & 0xfffffff7u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 004bdd3d LEA ECX,dword ptr [ESP + 0x5c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdd41 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdd45 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdd4au);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdd45u; recomp_jump(c, 0x4bdd4au); return;
}
__attribute__((noinline)) void fn_004bdd4a(X86 *RECOMP_CTX c) {
    {   /* 004bdd4a TEST BL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0x1u));  /* 004bdd4d MOV dword ptr [ESP + 0x90],0x1 */
    if (c->eflags_zf) { c->eip = 0x4bdd58u; recomp_jump(c, 0x4bdd6du); return; }  /* 004bdd58 JE 0x4bdd6d */
    c->eip = 0x4bdd58u; recomp_jump(c, 0x4bdd5au); return;
}
__attribute__((noinline)) void fn_004bdd5a(X86 *RECOMP_CTX c) {
    {   /* 004bdd5a AND EBX,0xfffffffb */
        uint32_t r_ = (c->r[3] & 0xfffffffbu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x80u);  /* 004bdd5d LEA ECX,dword ptr [ESP + 0x80] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdd64 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdd68 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdd6du);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdd68u; recomp_jump(c, 0x4bdd6du); return;
}
__attribute__((noinline)) void fn_004bdd6d(X86 *RECOMP_CTX c) {
    {   /* 004bdd6d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bdd6f TEST BL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[7]));  /* 004bdd72 MOV dword ptr [ESP + 0x90],EDI */
    if (c->eflags_zf) { c->eip = 0x4bdd79u; recomp_jump(c, 0x4bdd8bu); return; }  /* 004bdd79 JE 0x4bdd8b */
    c->eip = 0x4bdd79u; recomp_jump(c, 0x4bdd7bu); return;
}
__attribute__((noinline)) void fn_004bdd7b(X86 *RECOMP_CTX c) {
    {   /* 004bdd7b AND EBX,0xfffffffd */
        uint32_t r_ = (c->r[3] & 0xfffffffdu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x60u);  /* 004bdd7e LEA ECX,dword ptr [ESP + 0x60] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004bdd82 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 004bdd86 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdd8bu);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdd86u; recomp_jump(c, 0x4bdd8bu); return;
}
__attribute__((noinline)) void fn_004bdd8b(X86 *RECOMP_CTX c) {
    {   /* 004bdd8b TEST BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0xffffffffu));  /* 004bdd8e MOV dword ptr [ESP + 0x90],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x4bdd99u; recomp_jump(c, 0x4bddaau); return; }  /* 004bdd99 JE 0x4bddaa */
    c->eip = 0x4bdd99u; recomp_jump(c, 0x4bdd9bu); return;
}
__attribute__((noinline)) void fn_004bdd9b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x84u);  /* 004bdd9b LEA ECX,dword ptr [ESP + 0x84] */
    {   /* 004bdda2 AND EBX,0xfffffffe */
        uint32_t r_ = (c->r[3] & 0xfffffffeu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bdda5 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bddaau);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x4bdda5u; recomp_jump(c, 0x4bddaau); return;
}
__attribute__((noinline)) void fn_004bddaa(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 004bddaa MOV EBP,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 004bddae MOV ECX,dword ptr [EBP + 0x24] */
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 004bddb1 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[1] + c->r[6] * 4u + 0x30u));  /* 004bddb5 MOV EDX,dword ptr [ECX + ESI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[2] + 0x1cu));  /* 004bddb9 MOV ECX,dword ptr [EDX + 0x1c] */
    {   /* 004bddbc CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x4bddbeu; recomp_jump(c, 0x4bddceu); return; }  /* 004bddbe JE 0x4bddce */
    c->eip = 0x4bddbeu; recomp_jump(c, 0x4bddc0u); return;
}
__attribute__((noinline)) void fn_004bddc0(X86 *RECOMP_CTX c) {
    {   /* 004bddc0 CALL 0x4bfd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bddc5u);
        recomp_call(c, 0x4bfd30u);
    }
    c->eip = 0x4bddc0u; recomp_jump(c, 0x4bddc5u); return;
}
__attribute__((noinline)) void fn_004bddc5(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 004bddc5 MOVZX EAX,AL */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 004bddc8 MOV dword ptr [ESP + 0x3c],EAX */
    c->eip = 0x4bddccu; recomp_jump(c, 0x4bddd2u); return;  /* 004bddcc JMP 0x4bddd2 */
}
__attribute__((noinline)) void fn_004bddce(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 004bddce MOV dword ptr [ESP + 0x3c],EDI */
    c->eip = 0x4bddceu; recomp_jump(c, 0x4bddd2u); return;
}
__attribute__((noinline)) void fn_004bddd2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 004bddd2 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[2] = rd32((c->r[1] + c->r[6] * 4u + 0x30u));  /* 004bddd5 MOV EDX,dword ptr [ECX + ESI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[2] + 0x18u));  /* 004bddd9 MOV ECX,dword ptr [EDX + 0x18] */
    {   /* 004bdddc CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x4bdddeu; recomp_jump(c, 0x4bddeeu); return; }  /* 004bddde JE 0x4bddee */
    c->eip = 0x4bdddeu; recomp_jump(c, 0x4bdde0u); return;
}
__attribute__((noinline)) void fn_004bdde0(X86 *RECOMP_CTX c) {
    {   /* 004bdde0 CALL 0x4bfd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdde5u);
        recomp_call(c, 0x4bfd30u);
    }
    c->eip = 0x4bdde0u; recomp_jump(c, 0x4bdde5u); return;
}
__attribute__((noinline)) void fn_004bdde5(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 004bdde5 MOVZX EAX,AL */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 004bdde8 MOV dword ptr [ESP + 0x38],EAX */
    c->eip = 0x4bddecu; recomp_jump(c, 0x4bddf2u); return;  /* 004bddec JMP 0x4bddf2 */
}
__attribute__((noinline)) void fn_004bddee(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 004bddee MOV dword ptr [ESP + 0x38],EDI */
    c->eip = 0x4bddeeu; recomp_jump(c, 0x4bddf2u); return;
}
__attribute__((noinline)) void fn_004bddf2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 004bddf2 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[2] = rd32((c->r[1] + c->r[6] * 4u + 0x30u));  /* 004bddf5 MOV EDX,dword ptr [ECX + ESI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[2] + 0x14u));  /* 004bddf9 MOV ECX,dword ptr [EDX + 0x14] */
    {   /* 004bddfc CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x4bddfeu; recomp_jump(c, 0x4bde0eu); return; }  /* 004bddfe JE 0x4bde0e */
    c->eip = 0x4bddfeu; recomp_jump(c, 0x4bde00u); return;
}
__attribute__((noinline)) void fn_004bde00(X86 *RECOMP_CTX c) {
    {   /* 004bde00 CALL 0x4bfd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bde05u);
        recomp_call(c, 0x4bfd30u);
    }
    c->eip = 0x4bde00u; recomp_jump(c, 0x4bde05u); return;
}
__attribute__((noinline)) void fn_004bde05(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 004bde05 MOVZX EAX,AL */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 004bde08 MOV dword ptr [ESP + 0x34],EAX */
    c->eip = 0x4bde0cu; recomp_jump(c, 0x4bde12u); return;  /* 004bde0c JMP 0x4bde12 */
}
__attribute__((noinline)) void fn_004bde0e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 004bde0e MOV dword ptr [ESP + 0x34],EDI */
    c->eip = 0x4bde0eu; recomp_jump(c, 0x4bde12u); return;
}
__attribute__((noinline)) void fn_004bde12(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 004bde12 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[2] = rd32((c->r[1] + c->r[6] * 4u + 0x30u));  /* 004bde15 MOV EDX,dword ptr [ECX + ESI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[2] + 0x10u));  /* 004bde19 MOV ECX,dword ptr [EDX + 0x10] */
    {   /* 004bde1c CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x4bde1eu; recomp_jump(c, 0x4bde2eu); return; }  /* 004bde1e JE 0x4bde2e */
    c->eip = 0x4bde1eu; recomp_jump(c, 0x4bde20u); return;
}
__attribute__((noinline)) void fn_004bde20(X86 *RECOMP_CTX c) {
    {   /* 004bde20 CALL 0x4bfd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bde25u);
        recomp_call(c, 0x4bfd30u);
    }
    c->eip = 0x4bde20u; recomp_jump(c, 0x4bde25u); return;
}
__attribute__((noinline)) void fn_004bde25(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 004bde25 MOVZX EAX,AL */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 004bde28 MOV dword ptr [ESP + 0x30],EAX */
    c->eip = 0x4bde2cu; recomp_jump(c, 0x4bde32u); return;  /* 004bde2c JMP 0x4bde32 */
}
__attribute__((noinline)) void fn_004bde2e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 004bde2e MOV dword ptr [ESP + 0x30],EDI */
    c->eip = 0x4bde2eu; recomp_jump(c, 0x4bde32u); return;
}
__attribute__((noinline)) void fn_004bde32(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 004bde32 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[2] = rd32((c->r[1] + c->r[6] * 4u + 0x30u));  /* 004bde35 MOV EDX,dword ptr [ECX + ESI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[2] + 0xcu));  /* 004bde39 MOV ECX,dword ptr [EDX + 0xc] */
    {   /* 004bde3c CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x4bde3eu; recomp_jump(c, 0x4bde4eu); return; }  /* 004bde3e JE 0x4bde4e */
    c->eip = 0x4bde3eu; recomp_jump(c, 0x4bde40u); return;
}
__attribute__((noinline)) void fn_004bde40(X86 *RECOMP_CTX c) {
    {   /* 004bde40 CALL 0x4bfd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bde45u);
        recomp_call(c, 0x4bfd30u);
    }
    c->eip = 0x4bde40u; recomp_jump(c, 0x4bde45u); return;
}
__attribute__((noinline)) void fn_004bde45(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 004bde45 MOVZX EAX,AL */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 004bde48 MOV dword ptr [ESP + 0x2c],EAX */
    c->eip = 0x4bde4cu; recomp_jump(c, 0x4bde52u); return;  /* 004bde4c JMP 0x4bde52 */
}
__attribute__((noinline)) void fn_004bde4e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 004bde4e MOV dword ptr [ESP + 0x2c],EDI */
    c->eip = 0x4bde4eu; recomp_jump(c, 0x4bde52u); return;
}
__attribute__((noinline)) void fn_004bde52(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 004bde52 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[2] = rd32((c->r[1] + c->r[6] * 4u + 0x30u));  /* 004bde55 MOV EDX,dword ptr [ECX + ESI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 004bde59 MOV ECX,dword ptr [EDX + 0x8] */
    {   /* 004bde5c CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x4bde5eu; recomp_jump(c, 0x4bde68u); return; }  /* 004bde5e JE 0x4bde68 */
    c->eip = 0x4bde5eu; recomp_jump(c, 0x4bde60u); return;
}
__attribute__((noinline)) void fn_004bde60(X86 *RECOMP_CTX c) {
    {   /* 004bde60 CALL 0x4bfd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bde65u);
        recomp_call(c, 0x4bfd30u);
    }
    c->eip = 0x4bde60u; recomp_jump(c, 0x4bde65u); return;
}
__attribute__((noinline)) void fn_004bde65(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)((uint8_t)c->r[0]);  /* 004bde65 MOVZX EDI,AL */
    c->eip = 0x4bde65u; recomp_jump(c, 0x4bde68u); return;
}
__attribute__((noinline)) void fn_004bde68(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bde68 MOV EAX,dword ptr [EBP + 0x24] */
    c->r[1] = rd32((c->r[0] + c->r[6] * 4u + 0x30u));  /* 004bde6b MOV ECX,dword ptr [EAX + ESI*0x4 + 0x30] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 004bde6f MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 004bde72 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bde74u; recomp_jump(c, 0x4bde80u); return; }  /* 004bde74 JE 0x4bde80 */
    c->eip = 0x4bde74u; recomp_jump(c, 0x4bde76u); return;
}
__attribute__((noinline)) void fn_004bde76(X86 *RECOMP_CTX c) {
    {   /* 004bde76 CALL 0x4bfd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bde7bu);
        recomp_call(c, 0x4bfd30u);
    }
    c->eip = 0x4bde76u; recomp_jump(c, 0x4bde7bu); return;
}
__attribute__((noinline)) void fn_004bde7b(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)((uint8_t)c->r[0]);  /* 004bde7b MOVZX EBP,AL */
    c->eip = 0x4bde7eu; recomp_jump(c, 0x4bde82u); return;  /* 004bde7e JMP 0x4bde82 */
}
__attribute__((noinline)) void fn_004bde80(X86 *RECOMP_CTX c) {
    {   /* 004bde80 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bde80u; recomp_jump(c, 0x4bde82u); return;
}
__attribute__((noinline)) void fn_004bde82(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004bde82 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[2] + 0x24u));  /* 004bde86 MOV EAX,dword ptr [EDX + 0x24] */
    c->r[1] = rd32((c->r[0] + c->r[6] * 4u + 0x30u));  /* 004bde89 MOV ECX,dword ptr [EAX + ESI*0x4 + 0x30] */
    c->r[1] = rd32(c->r[1]);  /* 004bde8d MOV ECX,dword ptr [ECX] */
    {   /* 004bde8f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bde91u; recomp_jump(c, 0x4bde9du); return; }  /* 004bde91 JE 0x4bde9d */
    c->eip = 0x4bde91u; recomp_jump(c, 0x4bde93u); return;
}
__attribute__((noinline)) void fn_004bde93(X86 *RECOMP_CTX c) {
    {   /* 004bde93 CALL 0x4bfd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bde98u);
        recomp_call(c, 0x4bfd30u);
    }
    c->eip = 0x4bde93u; recomp_jump(c, 0x4bde98u); return;
}
__attribute__((noinline)) void fn_004bde98(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)((uint8_t)c->r[0]);  /* 004bde98 MOVZX ESI,AL */
    c->eip = 0x4bde9bu; recomp_jump(c, 0x4bde9fu); return;  /* 004bde9b JMP 0x4bde9f */
}
__attribute__((noinline)) void fn_004bde9d(X86 *RECOMP_CTX c) {
    {   /* 004bde9d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bde9du; recomp_jump(c, 0x4bde9fu); return;
}
__attribute__((noinline)) void fn_004bde9f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004bde9f MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[2] + 0x24u));  /* 004bdea3 MOV EAX,dword ptr [EDX + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 004bdea6 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[0] + c->r[1] * 4u + 0x20u));  /* 004bdeaa MOV ECX,dword ptr [EAX + ECX*0x4 + 0x20] */
    {   /* 004bdeae TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bdeb0u; recomp_jump(c, 0x4bdebcu); return; }  /* 004bdeb0 JE 0x4bdebc */
    c->eip = 0x4bdeb0u; recomp_jump(c, 0x4bdeb2u); return;
}
__attribute__((noinline)) void fn_004bdeb2(X86 *RECOMP_CTX c) {
    {   /* 004bdeb2 CALL 0x4bfd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdeb7u);
        recomp_call(c, 0x4bfd30u);
    }
    c->eip = 0x4bdeb2u; recomp_jump(c, 0x4bdeb7u); return;
}
__attribute__((noinline)) void fn_004bdeb7(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 004bdeb7 MOVZX EAX,AL */
    c->eip = 0x4bdebau; recomp_jump(c, 0x4bdebeu); return;  /* 004bdeba JMP 0x4bdebe */
}
__attribute__((noinline)) void fn_004bdebc(X86 *RECOMP_CTX c) {
    {   /* 004bdebc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bdebcu; recomp_jump(c, 0x4bdebeu); return;
}
__attribute__((noinline)) void fn_004bdebe(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 004bdebe MOV EDX,dword ptr [ESP + 0x3c] */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 004bdec2 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 004bdec6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdec8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 004bdec9 MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 004bdecd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 004bdece MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 004bded2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 004bded3 MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 004bded7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 004bded8 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 004bdedc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdedd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdede PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdedf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdee0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdee1 CALL 0x87b380 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdee6u);
        recomp_call(c, 0x87b380u);
    }
    c->eip = 0x4bdee1u; recomp_jump(c, 0x4bdee6u); return;
}
__attribute__((noinline)) void fn_004bdee6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004bdee6 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 004bdeea CALL 0x8881b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdeefu);
        recomp_call(c, 0x8881b0u);
    }
    c->eip = 0x4bdeeau; recomp_jump(c, 0x4bdeefu); return;
}
__attribute__((noinline)) void fn_004bdeef(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 004bdeef MOV EBP,dword ptr [ESP + 0x20] */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004bdef3 MOV EDI,dword ptr [ESP + 0x18] */
    c->eip = 0x4bdef3u; recomp_jump(c, 0x4bdef7u); return;
}
__attribute__((noinline)) void fn_004bdef7(X86 *RECOMP_CTX c) {
    {   /* 004bdef7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdef9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004bdefb MOV ECX,EBP */
    {   /* 004bdefd CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdf02u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x4bdefdu; recomp_jump(c, 0x4bdf02u); return;
}
__attribute__((noinline)) void fn_004bdf02(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x98u))) & 0xffu);  /* 004bdf02 MOV AL,byte ptr [ESP + 0x98] */
    {   /* 004bdf09 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bdf0bu; recomp_jump(c, 0x4bdf1bu); return; }  /* 004bdf0b JE 0x4bdf1b */
    c->eip = 0x4bdf0bu; recomp_jump(c, 0x4bdf0du); return;
}
__attribute__((noinline)) void fn_004bdf0d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004bdf0d MOV ECX,EBP */
    {   /* 004bdf0f CALL 0x6fd780 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdf14u);
        recomp_call(c, 0x6fd780u);
    }
    c->eip = 0x4bdf0fu; recomp_jump(c, 0x4bdf14u); return;
}
__attribute__((noinline)) void fn_004bdf14(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004bdf14 MOV ECX,EBP */
    {   /* 004bdf16 CALL 0x6fd410 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdf1bu);
        recomp_call(c, 0x6fd410u);
    }
    c->eip = 0x4bdf16u; recomp_jump(c, 0x4bdf1bu); return;
}
__attribute__((noinline)) void fn_004bdf1b(X86 *RECOMP_CTX c) {
    {   /* 004bdf1b INC EDI */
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
    {   /* 004bdf1c CMP EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 004bdf1f MOV dword ptr [ESP + 0x18],EDI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bdf23u; recomp_jump(c, 0x4bd7d0u); return; }  /* 004bdf23 JL 0x4bd7d0 */
    c->eip = 0x4bdf23u; recomp_jump(c, 0x4bdf29u); return;
}
__attribute__((noinline)) void fn_004bdf29(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x98u))) & 0xffu);  /* 004bdf29 MOV AL,byte ptr [ESP + 0x98] */
    {   /* 004bdf30 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bdf32 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bdf33 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4bdf34u; recomp_jump(c, 0x4bdf5au); return; }  /* 004bdf34 JE 0x4bdf5a */
    c->eip = 0x4bdf34u; recomp_jump(c, 0x4bdf36u); return;
}
__attribute__((noinline)) void fn_004bdf36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51b0u);  /* 004bdf36 MOV EAX,dword ptr [0xad51b0] */
    {   /* 004bdf3b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x53u))) & 0xffu);  /* 004bdf3d MOV CL,byte ptr [EAX + 0x53] */
    {   /* 004bdf40 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004bdf41 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004bdf45 CALL 0x4bbfd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdf4au);
        recomp_call(c, 0x4bbfd0u);
    }
    c->eip = 0x4bdf45u; recomp_jump(c, 0x4bdf4au); return;
}
__attribute__((noinline)) void fn_004bdf4a(X86 *RECOMP_CTX c) {
    c->eip = 0x4bdf4au; recomp_jump(c, 0x4bdf5au); return;  /* 004bdf4a JMP 0x4bdf5a */
}
__attribute__((noinline)) void fn_004bdf4c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bdf4c MOV ECX,ESI */
    {   /* 004bdf4e CALL 0x4bd550 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdf53u);
        recomp_call(c, 0x4bd550u);
    }
    c->eip = 0x4bdf4eu; recomp_jump(c, 0x4bdf53u); return;
}
__attribute__((noinline)) void fn_004bdf53(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bdf53 MOV ECX,ESI */
    {   /* 004bdf55 CALL 0x4bba40 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdf5au);
        recomp_call(c, 0x4bba40u);
    }
    c->eip = 0x4bdf55u; recomp_jump(c, 0x4bdf5au); return;
}
__attribute__((noinline)) void fn_004bdf5a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x80u));  /* 004bdf5a MOV ECX,dword ptr [ESP + 0x80] */
    {   /* 004bdf61 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004bdf62 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004bdf63 MOV dword ptr FS:[0x0],ECX */
    {   /* 004bdf6a ADD ESP,0x84 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004bdf70 RET 0x8 */
}
__attribute__((noinline)) void fn_004bdf80(X86 *RECOMP_CTX c) {
    {   /* 004bdf80 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdf82 PUSH 0x97a988 */
        uint32_t v_ = 0x97a988u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004bdf87 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004bdf8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004bdf8e MOV dword ptr FS:[0x0],ESP */
    {   /* 004bdf95 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdf96 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdf97 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004bdf98 MOV EDI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 004bdf9a MOV dword ptr [ESP + 0x8],EDI */
    wr32(c->r[7], (uint32_t)(0xa01f14u));  /* 004bdf9e MOV dword ptr [EDI],0xa01f14 */
    wr32((c->r[7] + 0x18u), (uint32_t)(0xa01f0cu));  /* 004bdfa4 MOV dword ptr [EDI + 0x18],0xa01f0c */
    {   /* 004bdfab XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 004bdfad MOV dword ptr [ESP + 0x14],EBX */
    {   /* 004bdfb1 CALL 0x4bd2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdfb6u);
        recomp_call(c, 0x4bd2f0u);
    }
    c->eip = 0x4bdfb1u; recomp_jump(c, 0x4bdfb6u); return;
}
__attribute__((noinline)) void fn_004bdfb6(X86 *RECOMP_CTX c) {
    {   /* 004bdfb6 DEC dword ptr [0xadb068] */
        uint32_t ad_ = 0xadb068u;
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bdfbcu; recomp_jump(c, 0x4be063u); return; }  /* 004bdfbc JNE 0x4be063 */
    c->eip = 0x4bdfbcu; recomp_jump(c, 0x4bdfc2u); return;
}
__attribute__((noinline)) void fn_004bdfc2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadb050u);  /* 004bdfc2 MOV EAX,dword ptr [0xadb050] */
    {   /* 004bdfc7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdfc8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdfc9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdfceu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4bdfc9u; recomp_jump(c, 0x4bdfceu); return;
}
__attribute__((noinline)) void fn_004bdfce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadb054u);  /* 004bdfce MOV ECX,dword ptr [0xadb054] */
    {   /* 004bdfd4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdfd5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdfdau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4bdfd5u; recomp_jump(c, 0x4bdfdau); return;
}
__attribute__((noinline)) void fn_004bdfda(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadb058u);  /* 004bdfda MOV EDX,dword ptr [0xadb058] */
    {   /* 004bdfe0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdfe1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdfe6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4bdfe1u; recomp_jump(c, 0x4bdfe6u); return;
}
__attribute__((noinline)) void fn_004bdfe6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadb05cu);  /* 004bdfe6 MOV EAX,dword ptr [0xadb05c] */
    {   /* 004bdfeb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdfec CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdff1u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4bdfecu; recomp_jump(c, 0x4bdff1u); return;
}
__attribute__((noinline)) void fn_004bdff1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadb060u);  /* 004bdff1 MOV ECX,dword ptr [0xadb060] */
    {   /* 004bdff7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bdff8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bdffdu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4bdff8u; recomp_jump(c, 0x4bdffdu); return;
}
__attribute__((noinline)) void fn_004bdffd(X86 *RECOMP_CTX c) {
    {   /* 004bdffd ADD ESP,0x14 */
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
    c->r[6] = 0xadb030u;  /* 004be000 MOV ESI,0xadb030 */
    c->eip = 0x4be000u; recomp_jump(c, 0x4be005u); return;
}
__attribute__((noinline)) void fn_004be005(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004be005 MOV EAX,dword ptr [ESI] */
    {   /* 004be007 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be008 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be00du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4be008u; recomp_jump(c, 0x4be00du); return;
}
__attribute__((noinline)) void fn_004be00d(X86 *RECOMP_CTX c) {
    {   /* 004be00d ADD ESI,0x4 */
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
    {   /* 004be010 ADD ESP,0x4 */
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
    {   /* 004be013 CMP ESI,0xadb040 */
        uint32_t a_ = c->r[6], b_ = 0xadb040u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4be019u; recomp_jump(c, 0x4be005u); return; }  /* 004be019 JL 0x4be005 */
    c->eip = 0x4be019u; recomp_jump(c, 0x4be01bu); return;
}
__attribute__((noinline)) void fn_004be01b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadb06cu);  /* 004be01b MOV ECX,dword ptr [0xadb06c] */
    {   /* 004be021 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(0xadb064u, (uint8_t)((uint8_t)c->r[3]));  /* 004be023 MOV byte ptr [0xadb064],BL */
    if (c->eflags_zf) { c->eip = 0x4be029u; recomp_jump(c, 0x4be032u); return; }  /* 004be029 JE 0x4be032 */
    c->eip = 0x4be029u; recomp_jump(c, 0x4be02bu); return;
}
__attribute__((noinline)) void fn_004be02b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004be02b MOV EDX,dword ptr [ECX] */
    {   /* 004be02d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be02f CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x4be032u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4be02fu; recomp_jump(c, 0x4be032u); return;
}
__attribute__((noinline)) void fn_004be032(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xadb0ecu);  /* 004be032 MOV ESI,dword ptr [0xadb0ec] */
    {   /* 004be038 CMP ESI,EBX */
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
    wr32(0xadb06cu, (uint32_t)(c->r[3]));  /* 004be03a MOV dword ptr [0xadb06c],EBX */
    if (c->eflags_zf) { c->eip = 0x4be040u; recomp_jump(c, 0x4be062u); return; }  /* 004be040 JE 0x4be062 */
    c->eip = 0x4be040u; recomp_jump(c, 0x4be042u); return;
}
__attribute__((noinline)) void fn_004be042(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 004be042 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 004be045 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be046 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x4be04cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4be046u; recomp_jump(c, 0x4be04cu); return;
}
__attribute__((noinline)) void fn_004be04c(X86 *RECOMP_CTX c) {
    {   /* 004be04c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be04eu; recomp_jump(c, 0x4be05cu); return; }  /* 004be04e JNE 0x4be05c */
    c->eip = 0x4be04eu; recomp_jump(c, 0x4be050u); return;
}
__attribute__((noinline)) void fn_004be050(X86 *RECOMP_CTX c) {
    {   /* 004be050 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4be052u; recomp_jump(c, 0x4be05cu); return; }  /* 004be052 JE 0x4be05c */
    c->eip = 0x4be052u; recomp_jump(c, 0x4be054u); return;
}
__attribute__((noinline)) void fn_004be054(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004be054 MOV EDX,dword ptr [ESI] */
    {   /* 004be056 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004be058 MOV ECX,ESI */
    {   /* 004be05a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x4be05cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4be05au; recomp_jump(c, 0x4be05cu); return;
}
__attribute__((noinline)) void fn_004be05c(X86 *RECOMP_CTX c) {
    wr32(0xadb0ecu, (uint32_t)(c->r[3]));  /* 004be05c MOV dword ptr [0xadb0ec],EBX */
    c->eip = 0x4be05cu; recomp_jump(c, 0x4be062u); return;
}
__attribute__((noinline)) void fn_004be062(X86 *RECOMP_CTX c) {
    {   /* 004be062 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4be062u; recomp_jump(c, 0x4be063u); return;
}
__attribute__((noinline)) void fn_004be063(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004be063 MOV ECX,EDI */
    {   /* 004be065 CALL 0x465820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be06au);
        recomp_call(c, 0x465820u);
    }
    c->eip = 0x4be065u; recomp_jump(c, 0x4be06au); return;
}
__attribute__((noinline)) void fn_004be06a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004be06a MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 004be06c MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 004be074 CALL 0x465dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be079u);
        recomp_call(c, 0x465dd0u);
    }
    c->eip = 0x4be074u; recomp_jump(c, 0x4be079u); return;
}
__attribute__((noinline)) void fn_004be079(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 004be079 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 004be07d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004be07e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004be07f MOV dword ptr FS:[0x0],ECX */
    {   /* 004be086 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004be089 RET */
}
__attribute__((noinline)) void fn_004be090(X86 *RECOMP_CTX c) {
    c->r[0] = 0x2f1cu;  /* 004be090 MOV EAX,0x2f1c */
    {   /* 004be095 CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be09au);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x4be095u; recomp_jump(c, 0x4be09au); return;
}
__attribute__((noinline)) void fn_004be09a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad3404u);  /* 004be09a MOV EAX,dword ptr [0xad3404] */
    {   /* 004be09f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x2f24u));  /* 004be0a0 MOV EBP,dword ptr [ESP + 0x2f24] */
    {   /* 004be0a7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004be0a8 MOV ESI,ECX */
    c->r[1] = c->r[5];  /* 004be0aa MOV ECX,EBP */
    wr32((c->r[4] + 0x2f20u), (uint32_t)(c->r[0]));  /* 004be0ac MOV dword ptr [ESP + 0x2f20],EAX */
    {   /* 004be0b3 CALL 0x44be10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be0b8u);
        recomp_call(c, 0x44be10u);
    }
    c->eip = 0x4be0b3u; recomp_jump(c, 0x4be0b8u); return;
}
__attribute__((noinline)) void fn_004be0b8(X86 *RECOMP_CTX c) {
    {   /* 004be0b8 CMP AL,0x36 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x36u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be0bau; recomp_jump(c, 0x4be0d5u); return; }  /* 004be0ba JE 0x4be0d5 */
    c->eip = 0x4be0bau; recomp_jump(c, 0x4be0bcu); return;
}
__attribute__((noinline)) void fn_004be0bc(X86 *RECOMP_CTX c) {
    {   /* 004be0bc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004be0bd XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be0bf POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x2f18u));  /* 004be0c0 MOV ECX,dword ptr [ESP + 0x2f18] */
    {   /* 004be0c7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x4be0ccu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x4be0c7u; recomp_jump(c, 0x4be0ccu); return;
}
__attribute__((noinline)) void fn_004be0cc(X86 *RECOMP_CTX c) {
    {   /* 004be0cc ADD ESP,0x2f1c */
        uint32_t a_ = c->r[4], b_ = 0x2f1cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004be0d2 RET 0x4 */
}
__attribute__((noinline)) void fn_004be0d5(X86 *RECOMP_CTX c) {
    {   /* 004be0d5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be0d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0xcu));  /* 004be0d7 MOV EDI,dword ptr [ESI + 0xc] */
    {   /* 004be0da PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004be0db MOV ECX,EBP */
    {   /* 004be0dd CALL 0x44be60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be0e2u);
        recomp_call(c, 0x44be60u);
    }
    c->eip = 0x4be0ddu; recomp_jump(c, 0x4be0e2u); return;
}
__attribute__((noinline)) void fn_004be0e2(X86 *RECOMP_CTX c) {
    {   /* 004be0e2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be0e4u; recomp_jump(c, 0x4be0ffu); return; }  /* 004be0e4 JE 0x4be0ff */
    c->eip = 0x4be0e4u; recomp_jump(c, 0x4be0e6u); return;
}
__attribute__((noinline)) void fn_004be0e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004be0e6 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 004be0e9 CMP EDI,EAX */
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
    if (c->eflags_zf) { c->eip = 0x4be0ebu; recomp_jump(c, 0x4be0ffu); return; }  /* 004be0eb JE 0x4be0ff */
    c->eip = 0x4be0ebu; recomp_jump(c, 0x4be0edu); return;
}
__attribute__((noinline)) void fn_004be0ed(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x1cu);  /* 004be0ed LEA ECX,dword ptr [EBP + 0x1c] */
    {   /* 004be0f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be0f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be0f2 PUSH 0xa02198 */
        uint32_t v_ = 0xa02198u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be0f7 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be0fcu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4be0f7u; recomp_jump(c, 0x4be0fcu); return;
}
__attribute__((noinline)) void fn_004be0fc(X86 *RECOMP_CTX c) {
    {   /* 004be0fc ADD ESP,0xc */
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
    c->eip = 0x4be0fcu; recomp_jump(c, 0x4be0ffu); return;
}
__attribute__((noinline)) void fn_004be0ff(X86 *RECOMP_CTX c) {
    {   /* 004be0ff OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[5];  /* 004be102 MOV ECX,EBP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 004be104 MOV dword ptr [ESP + 0x28],EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 004be108 MOV dword ptr [ESP + 0x24],EAX */
    wr8((c->r[4] + 0x12u), (uint8_t)(0x0u));  /* 004be10c MOV byte ptr [ESP + 0x12],0x0 */
    {   /* 004be111 CALL 0x44a800 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be116u);
        recomp_call(c, 0x44a800u);
    }
    c->eip = 0x4be111u; recomp_jump(c, 0x4be116u); return;
}
__attribute__((noinline)) void fn_004be116(X86 *RECOMP_CTX c) {
    {   /* 004be116 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be118u; recomp_jump(c, 0x4be123u); return; }  /* 004be118 JNE 0x4be123 */
    c->eip = 0x4be118u; recomp_jump(c, 0x4be11au); return;
}
__attribute__((noinline)) void fn_004be11a(X86 *RECOMP_CTX c) {
    {   /* 004be11a CALL 0x4c1630 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be11fu);
        recomp_call(c, 0x4c1630u);
    }
    c->eip = 0x4be11au; recomp_jump(c, 0x4be11fu); return;
}
__attribute__((noinline)) void fn_004be11f(X86 *RECOMP_CTX c) {
    {   /* 004be11f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be121u; recomp_jump(c, 0x4be137u); return; }  /* 004be121 JE 0x4be137 */
    c->eip = 0x4be121u; recomp_jump(c, 0x4be123u); return;
}
__attribute__((noinline)) void fn_004be123(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 004be123 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 004be126 TEST AH,0x4 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be129u; recomp_jump(c, 0x4be137u); return; }  /* 004be129 JNE 0x4be137 */
    c->eip = 0x4be129u; recomp_jump(c, 0x4be12bu); return;
}
__attribute__((noinline)) void fn_004be12b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004be12b MOV ECX,ESI */
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 004be12d MOV byte ptr [ESP + 0x12],0x1 */
    {   /* 004be132 CALL 0x4bd550 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be137u);
        recomp_call(c, 0x4bd550u);
    }
    c->eip = 0x4be132u; recomp_jump(c, 0x4be137u); return;
}
__attribute__((noinline)) void fn_004be137(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad5e04u);  /* 004be137 MOV EAX,dword ptr [0xad5e04] */
    {   /* 004be13c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 004be13e MOV byte ptr [ESP + 0x13],0x0 */
    if (c->eflags_zf) { c->eip = 0x4be143u; recomp_jump(c, 0x4be160u); return; }  /* 004be143 JE 0x4be160 */
    c->eip = 0x4be143u; recomp_jump(c, 0x4be145u); return;
}
__attribute__((noinline)) void fn_004be145(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x14u));  /* 004be145 MOV EDI,dword ptr [EAX + 0x14] */
    {   /* 004be148 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 004be14a MOV dword ptr [ESP + 0x34],EDI */
    if (c->eflags_zf) { c->eip = 0x4be14eu; recomp_jump(c, 0x4be16cu); return; }  /* 004be14e JE 0x4be16c */
    c->eip = 0x4be14eu; recomp_jump(c, 0x4be150u); return;
}
__attribute__((noinline)) void fn_004be150(X86 *RECOMP_CTX c) {
    {   /* 004be150 CALL 0x56f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be155u);
        recomp_call(c, 0x56f0b0u);
    }
    c->eip = 0x4be150u; recomp_jump(c, 0x4be155u); return;
}
__attribute__((noinline)) void fn_004be155(X86 *RECOMP_CTX c) {
    {   /* 004be155 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be157u; recomp_jump(c, 0x4be16cu); return; }  /* 004be157 JE 0x4be16c */
    c->eip = 0x4be157u; recomp_jump(c, 0x4be159u); return;
}
__attribute__((noinline)) void fn_004be159(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 004be159 MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x4be15eu; recomp_jump(c, 0x4be16cu); return;  /* 004be15e JMP 0x4be16c */
}
__attribute__((noinline)) void fn_004be160(X86 *RECOMP_CTX c) {
    {   /* 004be160 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 004be162 MOV dword ptr [ESP + 0x34],EDI */
    c->eip = 0x4be166u; recomp_jump(c, 0x4be16cu); return;  /* 004be166 JMP 0x4be16c */
}
__attribute__((noinline)) void fn_004be168(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 004be168 MOV EDI,dword ptr [ESP + 0x34] */
    c->eip = 0x4be168u; recomp_jump(c, 0x4be16cu); return;
}
__attribute__((noinline)) void fn_004be16c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004be16c MOV ECX,EBP */
    c->r[3] = 0x7u;  /* 004be16e MOV EBX,0x7 */
    {   /* 004be173 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be178u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x4be173u; recomp_jump(c, 0x4be178u); return;
}
__attribute__((noinline)) void fn_004be178(X86 *RECOMP_CTX c) {
    {   /* 004be178 CMP EAX,0x54474856 */
        uint32_t a_ = c->r[0], b_ = 0x54474856u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4be17du; recomp_jump(c, 0x4be62au); return; }  /* 004be17d JG 0x4be62a */
    c->eip = 0x4be17du; recomp_jump(c, 0x4be183u); return;
}
__attribute__((noinline)) void fn_004be183(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x4be183u; recomp_jump(c, 0x4be49fu); return; }  /* 004be183 JE 0x4be49f */
    c->eip = 0x4be183u; recomp_jump(c, 0x4be189u); return;
}
__attribute__((noinline)) void fn_004be189(X86 *RECOMP_CTX c) {
    {   /* 004be189 CMP EAX,0x4c4d4e56 */
        uint32_t a_ = c->r[0], b_ = 0x4c4d4e56u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4be18eu; recomp_jump(c, 0x4be38eu); return; }  /* 004be18e JG 0x4be38e */
    c->eip = 0x4be18eu; recomp_jump(c, 0x4be194u); return;
}
__attribute__((noinline)) void fn_004be194(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x4be194u; recomp_jump(c, 0x4be277u); return; }  /* 004be194 JE 0x4be277 */
    c->eip = 0x4be194u; recomp_jump(c, 0x4be19au); return;
}
__attribute__((noinline)) void fn_004be19a(X86 *RECOMP_CTX c) {
    {   /* 004be19a CMP EAX,0x41544144 */
        uint32_t a_ = c->r[0], b_ = 0x41544144u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be19fu; recomp_jump(c, 0x4be23cu); return; }  /* 004be19f JE 0x4be23c */
    c->eip = 0x4be19fu; recomp_jump(c, 0x4be1a5u); return;
}
__attribute__((noinline)) void fn_004be1a5(X86 *RECOMP_CTX c) {
    {   /* 004be1a5 CMP EAX,0x4443504d */
        uint32_t a_ = c->r[0], b_ = 0x4443504du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be1aau; recomp_jump(c, 0x4be9a5u); return; }  /* 004be1aa JNE 0x4be9a5 */
    c->eip = 0x4be1aau; recomp_jump(c, 0x4be1b0u); return;
}
__attribute__((noinline)) void fn_004be1b0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 004be1b0 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 004be1b4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be1b6u; recomp_jump(c, 0x4be9a5u); return; }  /* 004be1b6 JE 0x4be9a5 */
    c->eip = 0x4be1b6u; recomp_jump(c, 0x4be1bcu); return;
}
__attribute__((noinline)) void fn_004be1bc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x254u));  /* 004be1bc MOV EDI,dword ptr [EBP + 0x254] */
    {   /* 004be1c2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be1c3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be1c8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4be1c3u; recomp_jump(c, 0x4be1c8u); return;
}
__attribute__((noinline)) void fn_004be1c8(X86 *RECOMP_CTX c) {
    {   /* 004be1c8 ADD ESP,0x4 */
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
    c->r[3] = c->r[0];  /* 004be1cb MOV EBX,EAX */
    {   /* 004be1cd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be1ce PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004be1cf MOV ECX,EBP */
    {   /* 004be1d1 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be1d6u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4be1d1u; recomp_jump(c, 0x4be1d6u); return;
}
__attribute__((noinline)) void fn_004be1d6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 004be1d6 MOV EDX,dword ptr [ESI + 0x24] */
    c->r[1] = rd32((c->r[2] + 0x50u));  /* 004be1d9 MOV ECX,dword ptr [EDX + 0x50] */
    {   /* 004be1dc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be1deu; recomp_jump(c, 0x4be202u); return; }  /* 004be1de JE 0x4be202 */
    c->eip = 0x4be1deu; recomp_jump(c, 0x4be1e0u); return;
}
__attribute__((noinline)) void fn_004be1e0(X86 *RECOMP_CTX c) {
    {   /* 004be1e0 CMP word ptr [ECX + 0x4],0x0 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be1e5u; recomp_jump(c, 0x4be1f8u); return; }  /* 004be1e5 JE 0x4be1f8 */
    c->eip = 0x4be1e5u; recomp_jump(c, 0x4be1e7u); return;
}
__attribute__((noinline)) void fn_004be1e7(X86 *RECOMP_CTX c) {
    {   /* 004be1e7 DEC word ptr [ECX + 0x6] */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be1eb CMP word ptr [ECX + 0x6],0x0 */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be1f0u; recomp_jump(c, 0x4be1f8u); return; }  /* 004be1f0 JNE 0x4be1f8 */
    c->eip = 0x4be1f0u; recomp_jump(c, 0x4be1f2u); return;
}
__attribute__((noinline)) void fn_004be1f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 004be1f2 MOV EAX,dword ptr [ECX] */
    {   /* 004be1f4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be1f6 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x4be1f8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4be1f6u; recomp_jump(c, 0x4be1f8u); return;
}
__attribute__((noinline)) void fn_004be1f8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 004be1f8 MOV ECX,dword ptr [ESI + 0x24] */
    wr32((c->r[1] + 0x50u), (uint32_t)(0x0u));  /* 004be1fb MOV dword ptr [ECX + 0x50],0x0 */
    c->eip = 0x4be1fbu; recomp_jump(c, 0x4be202u); return;
}
__attribute__((noinline)) void fn_004be202(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 004be202 MOV EDX,dword ptr [ESI + 0x24] */
    {   /* 004be205 ADD EDX,0x50 */
        uint32_t a_ = c->r[2], b_ = 0x50u;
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
    {   /* 004be208 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be209 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be20a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004be20b MOV ECX,ESI */
    {   /* 004be20d CALL 0x4bc740 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be212u);
        recomp_call(c, 0x4bc740u);
    }
    c->eip = 0x4be20du; recomp_jump(c, 0x4be212u); return;
}
__attribute__((noinline)) void fn_004be212(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004be212 MOV EAX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[0] + 0x50u));  /* 004be215 MOV EAX,dword ptr [EAX + 0x50] */
    {   /* 004be218 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be21au; recomp_jump(c, 0x4be22eu); return; }  /* 004be21a JE 0x4be22e */
    c->eip = 0x4be21au; recomp_jump(c, 0x4be21cu); return;
}
__attribute__((noinline)) void fn_004be21c(X86 *RECOMP_CTX c) {
    {   /* 004be21c CMP word ptr [EAX + 0x4],0x0 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be221u; recomp_jump(c, 0x4be227u); return; }  /* 004be221 JE 0x4be227 */
    c->eip = 0x4be221u; recomp_jump(c, 0x4be223u); return;
}
__attribute__((noinline)) void fn_004be223(X86 *RECOMP_CTX c) {
    {   /* 004be223 INC word ptr [EAX + 0x6] */
        uint32_t ad_ = (c->r[0] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be223u; recomp_jump(c, 0x4be227u); return;
}
__attribute__((noinline)) void fn_004be227(X86 *RECOMP_CTX c) {
    {   /* 004be227 OR dword ptr [ESI + 0x1c],0x800 */
        uint32_t ad_ = (c->r[6] + 0x1cu);
        uint32_t r_ = (rd32(ad_) | 0x800u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be227u; recomp_jump(c, 0x4be22eu); return;
}
__attribute__((noinline)) void fn_004be22e(X86 *RECOMP_CTX c) {
    {   /* 004be22e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be22f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be234u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4be22fu; recomp_jump(c, 0x4be234u); return;
}
__attribute__((noinline)) void fn_004be234(X86 *RECOMP_CTX c) {
    {   /* 004be234 ADD ESP,0x4 */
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
    c->eip = 0x4be237u; recomp_jump(c, 0x4be9a5u); return;  /* 004be237 JMP 0x4be9a5 */
}
__attribute__((noinline)) void fn_004be23c(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x1cu));  /* 004be23c MOV EBX,dword ptr [ESI + 0x1c] */
    c->r[7] = (c->r[6] + 0x1cu);  /* 004be23f LEA EDI,dword ptr [ESI + 0x1c] */
    {   /* 004be242 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = shr32_f(c, c->r[3], 0xau);  /* 004be244 SHR EBX,0xa */
    {   /* 004be247 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004be248 MOV ECX,EBP */
    {   /* 004be24a AND BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be24d CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be252u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4be24du; recomp_jump(c, 0x4be252u); return;
}
__attribute__((noinline)) void fn_004be252(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004be252 MOV EDX,dword ptr [EDI] */
    {   /* 004be254 AND EDX,0xfffffff7 */
        uint32_t r_ = (c->r[2] & 0xfffffff7u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be257 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[2]));  /* 004be259 MOV dword ptr [EDI],EDX */
    c->r[0] = c->r[2];  /* 004be25b MOV EAX,EDX */
    if (c->eflags_zf) { c->eip = 0x4be25du; recomp_jump(c, 0x4be26bu); return; }  /* 004be25d JE 0x4be26b */
    c->eip = 0x4be25du; recomp_jump(c, 0x4be25fu); return;
}
__attribute__((noinline)) void fn_004be25f(X86 *RECOMP_CTX c) {
    {   /* 004be25f OR EAX,0x400 */
        uint32_t r_ = (c->r[0] | 0x400u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 004be264 MOV dword ptr [EDI],EAX */
    c->eip = 0x4be266u; recomp_jump(c, 0x4be9a5u); return;  /* 004be266 JMP 0x4be9a5 */
}
__attribute__((noinline)) void fn_004be26b(X86 *RECOMP_CTX c) {
    {   /* 004be26b AND EAX,0xfffffbff */
        uint32_t r_ = (c->r[0] & 0xfffffbffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 004be270 MOV dword ptr [EDI],EAX */
    c->eip = 0x4be272u; recomp_jump(c, 0x4be9a5u); return;  /* 004be272 JMP 0x4be9a5 */
}
__attribute__((noinline)) void fn_004be277(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 004be277 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 004be27b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be27du; recomp_jump(c, 0x4be9a5u); return; }  /* 004be27d JE 0x4be9a5 */
    c->eip = 0x4be27du; recomp_jump(c, 0x4be283u); return;
}
__attribute__((noinline)) void fn_004be283(X86 *RECOMP_CTX c) {
    {   /* 004be283 TEST byte ptr [ESI + 0x1c],0x1 */
        uint32_t r_ = (rd8((c->r[6] + 0x1cu)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be287u; recomp_jump(c, 0x4be9a5u); return; }  /* 004be287 JE 0x4be9a5 */
    c->eip = 0x4be287u; recomp_jump(c, 0x4be28du); return;
}
__attribute__((noinline)) void fn_004be28d(X86 *RECOMP_CTX c) {
    {   /* 004be28d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xd1cu);  /* 004be28f LEA ECX,dword ptr [ESP + 0xd1c] */
    {   /* 004be296 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x2f38u));  /* 004be297 MOV ECX,dword ptr [ESP + 0x2f38] */
    {   /* 004be29e CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be2a3u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4be29eu; recomp_jump(c, 0x4be2a3u); return;
}
__attribute__((noinline)) void fn_004be2a3(X86 *RECOMP_CTX c) {
    {   /* 004be2a3 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be2a3u; recomp_jump(c, 0x4be2a5u); return;
}
__attribute__((noinline)) void fn_004be2a5(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 004be2a5 MOV EAX,EBP */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004be2a7 CDQ */
    {   /* 004be2a8 SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 004be2aa MOV EBX,EAX */
    c->r[3] = sar32_f(c, c->r[3], 0x1u);  /* 004be2ac SAR EBX,0x1 */
    c->r[2] = c->r[5];  /* 004be2ae MOV EDX,EBP */
    c->r[3] = imul2_32_f(c, c->r[3], 0x21u);  /* 004be2b0 IMUL EBX,EBX,0x21 */
    {   /* 004be2b3 AND EDX,0x80000001 */
        uint32_t r_ = (c->r[2] & 0x80000001u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x4be2b9u; recomp_jump(c, 0x4be2c0u); return; }  /* 004be2b9 JNS 0x4be2c0 */
    c->eip = 0x4be2b9u; recomp_jump(c, 0x4be2bbu); return;
}
__attribute__((noinline)) void fn_004be2bb(X86 *RECOMP_CTX c) {
    {   /* 004be2bb DEC EDX */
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
    {   /* 004be2bc OR EDX,0xfffffffe */
        uint32_t r_ = (c->r[2] | 0xfffffffeu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be2bf INC EDX */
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
    c->eip = 0x4be2bfu; recomp_jump(c, 0x4be2c0u); return;
}
__attribute__((noinline)) void fn_004be2c0(X86 *RECOMP_CTX c) {
    {   /* 004be2c0 ADD EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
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
    c->r[3] = shl32_f(c, c->r[3], 0x4u);  /* 004be2c2 SHL EBX,0x4 */
    {   /* 004be2c5 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 004be2c7 MOV dword ptr [ESP + 0x18],EDI */
    c->eip = 0x4be2cbu; recomp_jump(c, 0x4be2d0u); return;  /* 004be2cb JMP 0x4be2d0 */
}
__attribute__((noinline)) void fn_004be2d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004be2d0 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004be2d4 CDQ */
    c->r[1] = 0x11u;  /* 004be2d5 MOV ECX,0x11 */
    {   /* 004be2da IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x4be2dau);
        if (reob_fault) return;
    }
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 004be2dc MOV ECX,dword ptr [ESI + 0x24] */
    c->r[0] = imul2_32_f(c, c->r[0], 0x21u);  /* 004be2df IMUL EAX,EAX,0x21 */
    {   /* 004be2e2 ADD EAX,EDX */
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
    {   /* 004be2e4 ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 004be2e6 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[4] + c->r[0] + 0xd18u)));  /* 004be2e9 MOVSX EDX,byte ptr [ESP + EAX*0x1 + 0xd18] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004be2f1 MOV dword ptr [ESP + 0x14],EDX */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004be2f5 MOV EDX,dword ptr [ECX + 0x8] */
    c->r[1] = rd32((c->r[2] + c->r[5] * 4u));  /* 004be2f8 MOV ECX,dword ptr [EDX + EBP*0x4] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 004be2fb FILD dword ptr [ESP + 0x14] */
    {   /* 004be2ff FMUL float ptr [0xa02144] */
        double v_ = (double)rdf32(0xa02144u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004be305 FSTP float ptr [EDI + ECX*0x1] */
        wrf32((c->r[7] + c->r[1]), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[4] + c->r[0] + 0xd19u)));  /* 004be308 MOVSX EDX,byte ptr [ESP + EAX*0x1 + 0xd19] */
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 004be310 MOV ECX,dword ptr [ESI + 0x24] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004be313 MOV dword ptr [ESP + 0x14],EDX */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004be317 MOV EDX,dword ptr [ECX + 0x8] */
    c->r[1] = rd32((c->r[2] + c->r[5] * 4u));  /* 004be31a MOV ECX,dword ptr [EDX + EBP*0x4] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 004be31d FILD dword ptr [ESP + 0x14] */
    {   /* 004be321 FMUL float ptr [0xa02144] */
        double v_ = (double)rdf32(0xa02144u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004be327 FSTP float ptr [ECX + EDI*0x1 + 0x4] */
        wrf32((c->r[1] + c->r[7] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[4] + c->r[0] + 0xd1au)));  /* 004be32b MOVSX EDX,byte ptr [ESP + EAX*0x1 + 0xd1a] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004be333 MOV EAX,dword ptr [ESI + 0x24] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 004be336 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004be339 MOV dword ptr [ESP + 0x14],EDX */
    c->r[2] = rd32((c->r[1] + c->r[5] * 4u));  /* 004be33d MOV EDX,dword ptr [ECX + EBP*0x4] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 004be340 FILD dword ptr [ESP + 0x14] */
    {   /* 004be344 FMUL float ptr [0xa02144] */
        double v_ = (double)rdf32(0xa02144u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004be34a FSTP float ptr [EDX + EDI*0x1 + 0x8] */
        wrf32((c->r[2] + c->r[7] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004be34e MOV EAX,dword ptr [ESI + 0x24] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 004be351 MOV ECX,dword ptr [EAX + 0x8] */
    c->r[1] = rd32((c->r[1] + c->r[5] * 4u));  /* 004be354 MOV ECX,dword ptr [ECX + EBP*0x4] */
    {   /* 004be357 ADD ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 004be359 CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be35eu);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x4be359u; recomp_jump(c, 0x4be35eu); return;
}
__attribute__((noinline)) void fn_004be35e(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004be35e FSTP ST0 */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 004be360 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 004be364 INC EDX */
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
    {   /* 004be365 ADD EDI,0xc */
        uint32_t a_ = c->r[7], b_ = 0xcu;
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
    {   /* 004be368 CMP EDI,0xd8c */
        uint32_t a_ = c->r[7], b_ = 0xd8cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 004be36e MOV dword ptr [ESP + 0x18],EDX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4be372u; recomp_jump(c, 0x4be2d0u); return; }  /* 004be372 JL 0x4be2d0 */
    c->eip = 0x4be372u; recomp_jump(c, 0x4be378u); return;
}
__attribute__((noinline)) void fn_004be378(X86 *RECOMP_CTX c) {
    {   /* 004be378 INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be379 CMP EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4be37cu; recomp_jump(c, 0x4be2a5u); return; }  /* 004be37c JL 0x4be2a5 */
    c->eip = 0x4be37cu; recomp_jump(c, 0x4be382u); return;
}
__attribute__((noinline)) void fn_004be382(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x2f30u));  /* 004be382 MOV EBP,dword ptr [ESP + 0x2f30] */
    c->eip = 0x4be389u; recomp_jump(c, 0x4be9a5u); return;  /* 004be389 JMP 0x4be9a5 */
}
__attribute__((noinline)) void fn_004be38e(X86 *RECOMP_CTX c) {
    {   /* 004be38e CMP EAX,0x524c4356 */
        uint32_t a_ = c->r[0], b_ = 0x524c4356u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be393u; recomp_jump(c, 0x4be9a5u); return; }  /* 004be393 JNE 0x4be9a5 */
    c->eip = 0x4be393u; recomp_jump(c, 0x4be399u); return;
}
__attribute__((noinline)) void fn_004be399(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 004be399 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 004be39d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be39fu; recomp_jump(c, 0x4be9a5u); return; }  /* 004be39f JE 0x4be9a5 */
    c->eip = 0x4be39fu; recomp_jump(c, 0x4be3a5u); return;
}
__attribute__((noinline)) void fn_004be3a5(X86 *RECOMP_CTX c) {
    {   /* 004be3a5 TEST byte ptr [ESI + 0x1c],0x2 */
        uint32_t r_ = (rd8((c->r[6] + 0x1cu)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be3a9u; recomp_jump(c, 0x4be9a5u); return; }  /* 004be3a9 JE 0x4be9a5 */
    c->eip = 0x4be3a9u; recomp_jump(c, 0x4be3afu); return;
}
__attribute__((noinline)) void fn_004be3af(X86 *RECOMP_CTX c) {
    {   /* 004be3af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 004be3b1 LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 004be3b5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004be3b6 MOV ECX,EBP */
    {   /* 004be3b8 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be3bdu);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4be3b8u; recomp_jump(c, 0x4be3bdu); return;
}
__attribute__((noinline)) void fn_004be3bd(X86 *RECOMP_CTX c) {
    {   /* 004be3bd XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 004be3bf MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x50u), (uint32_t)(0x3f800000u));  /* 004be3c3 MOV dword ptr [ESP + 0x50],0x3f800000 */
    c->eip = 0x4be3cbu; recomp_jump(c, 0x4be3d0u); return;  /* 004be3cb JMP 0x4be3d0 */
}
__attribute__((noinline)) void fn_004be3d0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 004be3d0 MOV EAX,EBX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004be3d2 CDQ */
    {   /* 004be3d3 SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 004be3d5 MOV EDI,EAX */
    c->r[7] = sar32_f(c, c->r[7], 0x1u);  /* 004be3d7 SAR EDI,0x1 */
    c->r[7] = imul2_32_f(c, c->r[7], 0x21u);  /* 004be3d9 IMUL EDI,EDI,0x21 */
    {   /* 004be3dc AND EBX,0x80000001 */
        uint32_t r_ = (c->r[3] & 0x80000001u) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x4be3e2u; recomp_jump(c, 0x4be3e9u); return; }  /* 004be3e2 JNS 0x4be3e9 */
    c->eip = 0x4be3e2u; recomp_jump(c, 0x4be3e4u); return;
}
__attribute__((noinline)) void fn_004be3e4(X86 *RECOMP_CTX c) {
    {   /* 004be3e4 DEC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be3e5 OR EBX,0xfffffffe */
        uint32_t r_ = (c->r[3] | 0xfffffffeu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be3e8 INC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be3e8u; recomp_jump(c, 0x4be3e9u); return;
}
__attribute__((noinline)) void fn_004be3e9(X86 *RECOMP_CTX c) {
    {   /* 004be3e9 ADD EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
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
    c->r[7] = shl32_f(c, c->r[7], 0x4u);  /* 004be3eb SHL EDI,0x4 */
    {   /* 004be3ee XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be3f0 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be3f0u; recomp_jump(c, 0x4be3f2u); return;
}
__attribute__((noinline)) void fn_004be3f2(X86 *RECOMP_CTX c) {
L_004be3f2: ;
    c->r[0] = c->r[5];  /* 004be3f2 MOV EAX,EBP */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004be3f4 CDQ */
    c->r[3] = 0x11u;  /* 004be3f5 MOV EBX,0x11 */
    {   /* 004be3fa IDIV EBX */
        idiv32(c, (uint32_t)(c->r[3]), 0x4be3fau);
        if (reob_fault) return;
    }
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 004be3fc MOV EBX,dword ptr [ESP + 0x18] */
    c->r[0] = imul2_32_f(c, c->r[0], 0x21u);  /* 004be400 IMUL EAX,EAX,0x21 */
    {   /* 004be403 ADD EAX,EDX */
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
    {   /* 004be405 ADD EAX,EDI */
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
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 004be407 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[2] = (uint32_t)(rd8((c->r[4] + c->r[0] + 0x54u)));  /* 004be40a MOVZX EDX,byte ptr [ESP + EAX*0x1 + 0x54] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004be40f MOV dword ptr [ESP + 0x14],EDX */
    c->r[2] = (uint32_t)(rd8((c->r[4] + c->r[0] + 0x55u)));  /* 004be413 MOVZX EDX,byte ptr [ESP + EAX*0x1 + 0x55] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 004be418 FILD dword ptr [ESP + 0x14] */
    c->r[0] = (uint32_t)(rd8((c->r[4] + c->r[0] + 0x56u)));  /* 004be41c MOVZX EAX,byte ptr [ESP + EAX*0x1 + 0x56] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004be421 MOV dword ptr [ESP + 0x14],EDX */
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 004be425 MOV EDX,dword ptr [ESI + 0x24] */
    {   /* 004be428 FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004be42e FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 004be432 FILD dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 004be436 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 004be43a MOV EAX,dword ptr [EDX + 0xc] */
    c->r[2] = rd32((c->r[0] + c->r[3] * 4u));  /* 004be43d MOV EDX,dword ptr [EAX + EBX*0x4] */
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 004be440 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 004be444 FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004be44a ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 004be44c MOV dword ptr [EDX],EAX */
    {   /* 004be44e FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 004be452 MOV EAX,dword ptr [ESP + 0x48] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 004be456 FILD dword ptr [ESP + 0x14] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 004be45a MOV dword ptr [EDX + 0x4],EAX */
    {   /* 004be45d ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 004be460 INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be461 CMP ECX,0x1210 */
        uint32_t a_ = c->r[1], b_ = 0x1210u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be467 FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004be46d FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 004be471 MOV EAX,dword ptr [ESP + 0x4c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 004be475 MOV dword ptr [EDX + 0x8],EAX */
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 004be478 MOV EAX,dword ptr [ESP + 0x50] */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[0]));  /* 004be47c MOV dword ptr [EDX + 0xc],EAX */
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x004be3f2u); }  /* 004be47f JL 0x4be3f2 */
    c->eip = 0x4be47fu; recomp_jump(c, 0x4be485u); return;
}
__attribute__((noinline)) void fn_004be485(X86 *RECOMP_CTX c) {
    {   /* 004be485 INC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be486 CMP EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 004be489 MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4be48du; recomp_jump(c, 0x4be3d0u); return; }  /* 004be48d JL 0x4be3d0 */
    c->eip = 0x4be48du; recomp_jump(c, 0x4be493u); return;
}
__attribute__((noinline)) void fn_004be493(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x2f30u));  /* 004be493 MOV EBP,dword ptr [ESP + 0x2f30] */
    c->eip = 0x4be49au; recomp_jump(c, 0x4be9a5u); return;  /* 004be49a JMP 0x4be9a5 */
}
__attribute__((noinline)) void fn_004be49f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 004be49f MOV AL,byte ptr [ESP + 0x12] */
    {   /* 004be4a3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be4a5u; recomp_jump(c, 0x4be9a5u); return; }  /* 004be4a5 JE 0x4be9a5 */
    c->eip = 0x4be4a5u; recomp_jump(c, 0x4be4abu); return;
}
__attribute__((noinline)) void fn_004be4ab(X86 *RECOMP_CTX c) {
    {   /* 004be4ab TEST byte ptr [ESI + 0x1c],0x1 */
        uint32_t r_ = (rd8((c->r[6] + 0x1cu)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be4afu; recomp_jump(c, 0x4be9a5u); return; }  /* 004be4af JE 0x4be9a5 */
    c->eip = 0x4be4afu; recomp_jump(c, 0x4be4b5u); return;
}
__attribute__((noinline)) void fn_004be4b5(X86 *RECOMP_CTX c) {
    {   /* 004be4b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2ae4u);  /* 004be4b7 LEA ECX,dword ptr [ESP + 0x2ae4] */
    {   /* 004be4be PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004be4bf MOV ECX,EBP */
    {   /* 004be4c1 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be4c6u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4be4c1u; recomp_jump(c, 0x4be4c6u); return;
}
__attribute__((noinline)) void fn_004be4c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 004be4c6 MOV EDX,dword ptr [ESI + 0x24] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x7f7fffffu));  /* 004be4c9 MOV dword ptr [ESP + 0x3c],0x7f7fffff */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 004be4d1 MOV EAX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x40u), (uint32_t)(0xff7fffffu));  /* 004be4d5 MOV dword ptr [ESP + 0x40],0xff7fffff */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 004be4dd MOV ECX,dword ptr [ESP + 0x40] */
    wr32((c->r[2] + 0x18u), (uint32_t)(c->r[0]));  /* 004be4e1 MOV dword ptr [EDX + 0x18],EAX */
    wr32((c->r[2] + 0x1cu), (uint32_t)(c->r[1]));  /* 004be4e4 MOV dword ptr [EDX + 0x1c],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x2ae0u)));  /* 004be4e7 FLD float ptr [ESP + 0x2ae0] */
    c->r[1] = 0x1u;  /* 004be4ee MOV ECX,0x1 */
    c->r[7] = (c->r[4] + 0x19dcu);  /* 004be4f3 LEA EDI,dword ptr [ESP + 0x19dc] */
    c->r[3] = c->r[3];  /* 004be4fa LEA EBX,dword ptr [EBX] */
    c->eip = 0x4be4fau; recomp_jump(c, 0x4be500u); return;
}
__attribute__((noinline)) void fn_004be500(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[4] + c->r[1] + 0x2ae3u)));  /* 004be500 MOVSX EDX,byte ptr [ESP + ECX*0x1 + 0x2ae3] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004be508 MOV dword ptr [ESP + 0x14],EDX */
    c->r[0] = c->r[1];  /* 004be50c MOV EAX,ECX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004be50e CDQ */
    {   /* 004be50f FIADD dword ptr [ESP + 0x14] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[3] = 0x21u;  /* 004be513 MOV EBX,0x21 */
    {   /* 004be518 IDIV EBX */
        idiv32(c, (uint32_t)(c->r[3]), 0x4be518u);
        if (reob_fault) return;
    }
    wrf32(c->r[7], fto_float(c, ST(c, 0)));  /* 004be51a FST float ptr [EDI] */
    {   /* 004be51c TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be51eu; recomp_jump(c, 0x4be525u); return; }  /* 004be51e JNE 0x4be525 */
    c->eip = 0x4be51eu; recomp_jump(c, 0x4be520u); return;
}
__attribute__((noinline)) void fn_004be520(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004be520 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[7] + 0xffffff80u)));  /* 004be522 FLD float ptr [EDI + -0x80] */
    c->eip = 0x4be522u; recomp_jump(c, 0x4be525u); return;
}
__attribute__((noinline)) void fn_004be525(X86 *RECOMP_CTX c) {
    {   /* 004be525 ADD EDI,0x4 */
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
    {   /* 004be528 INC ECX */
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
    {   /* 004be529 CMP ECX,0x442 */
        uint32_t a_ = c->r[1], b_ = 0x442u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4be52fu; recomp_jump(c, 0x4be500u); return; }  /* 004be52f JL 0x4be500 */
    c->eip = 0x4be52fu; recomp_jump(c, 0x4be531u); return;
}
__attribute__((noinline)) void fn_004be531(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004be531 FSTP ST0 */
    {   /* 004be533 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be533u; recomp_jump(c, 0x4be535u); return;
}
__attribute__((noinline)) void fn_004be535(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 004be535 MOV EAX,ECX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004be537 CDQ */
    {   /* 004be538 SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 004be53a SAR EAX,0x1 */
    c->r[2] = c->r[1];  /* 004be53c MOV EDX,ECX */
    c->r[0] = imul2_32_f(c, c->r[0], 0x21u);  /* 004be53e IMUL EAX,EAX,0x21 */
    {   /* 004be541 AND EDX,0x80000001 */
        uint32_t r_ = (c->r[2] & 0x80000001u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x4be547u; recomp_jump(c, 0x4be54eu); return; }  /* 004be547 JNS 0x4be54e */
    c->eip = 0x4be547u; recomp_jump(c, 0x4be549u); return;
}
__attribute__((noinline)) void fn_004be549(X86 *RECOMP_CTX c) {
    {   /* 004be549 DEC EDX */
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
    {   /* 004be54a OR EDX,0xfffffffe */
        uint32_t r_ = (c->r[2] | 0xfffffffeu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be54d INC EDX */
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
    c->eip = 0x4be54du; recomp_jump(c, 0x4be54eu); return;
}
__attribute__((noinline)) void fn_004be54e(X86 *RECOMP_CTX c) {
    {   /* 004be54e ADD EAX,EDX */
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
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 004be550 SHL EAX,0x4 */
    {   /* 004be553 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 004be555 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 004be559 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be55bu; recomp_jump(c, 0x4be560u); return;  /* 004be55b JMP 0x4be560 */
}
__attribute__((noinline)) void fn_004be560(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 004be560 MOV EAX,EBP */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004be562 CDQ */
    c->r[3] = 0x11u;  /* 004be563 MOV EBX,0x11 */
    {   /* 004be568 IDIV EBX */
        idiv32(c, (uint32_t)(c->r[3]), 0x4be568u);
        if (reob_fault) return;
    }
    c->r[3] = c->r[0];  /* 004be56a MOV EBX,EAX */
    c->r[3] = imul2_32_f(c, c->r[3], 0x21u);  /* 004be56c IMUL EBX,EBX,0x21 */
    {   /* 004be56f ADD EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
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
    {   /* 004be571 ADD EBX,dword ptr [ESP + 0x14] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[4] + 0x14u));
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
    fpush(c, (double)rdf32((c->r[4] + c->r[3] * 4u + 0x19dcu)));  /* 004be575 FLD float ptr [ESP + EBX*0x4 + 0x19dc] */
    {   /* 004be57c FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 004be580 FLD float ptr [ESP + 0x18] */
    {   /* 004be584 FISTP dword ptr [ESP + 0x38] */
        wr32((c->r[4] + 0x38u), (uint32_t)fist_i32(c));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x38u));  /* 004be588 MOV EBX,dword ptr [ESP + 0x38] */
    c->r[2] = shl32_f(c, c->r[2], 0x7u);  /* 004be58c SHL EDX,0x7 */
    c->r[3] = shl32_f(c, c->r[3], 0x3u);  /* 004be58f SHL EBX,0x3 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 004be592 MOV dword ptr [ESP + 0x18],EBX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 004be596 FILD dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 004be59a MOV dword ptr [ESP + 0x18],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 004be59e FILD dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 004be5a2 MOV EDX,dword ptr [ESI + 0x24] */
    c->r[2] = rd32((c->r[2] + 0x4u));  /* 004be5a5 MOV EDX,dword ptr [EDX + 0x4] */
    {   /* 004be5a8 FADD float ptr [ECX*0x4 + 0xadb040] */
        double v_ = (double)rdf32((c->r[1] * 4u + 0xadb040u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[2] = rd32((c->r[2] + c->r[1] * 4u));  /* 004be5af MOV EDX,dword ptr [EDX + ECX*0x4] */
    c->r[0] = shl32_f(c, c->r[0], 0x7u);  /* 004be5b2 SHL EAX,0x7 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004be5b5 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 004be5b9 FSTP float ptr [EDI + EDX*0x1] */
        wrf32((c->r[7] + c->r[2]), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004be5bc MOV EAX,dword ptr [ESI + 0x24] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 004be5bf MOV EDX,dword ptr [EAX + 0x4] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 004be5c2 FILD dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[2] + c->r[1] * 4u));  /* 004be5c6 MOV EAX,dword ptr [EDX + ECX*0x4] */
    {   /* 004be5c9 FADD float ptr [ECX*0x4 + 0xadb020] */
        double v_ = (double)rdf32((c->r[1] * 4u + 0xadb020u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 004be5d0 FSTP float ptr [EAX + EDI*0x1 + 0x4] */
        wrf32((c->r[0] + c->r[7] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 004be5d4 MOV EDX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 004be5d7 MOV EAX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[0] + c->r[1] * 4u));  /* 004be5da MOV EDX,dword ptr [EAX + ECX*0x4] */
    wrf32((c->r[2] + c->r[7] + 0x8u), fto_float(c, ST(c, 0)));  /* 004be5dd FST float ptr [EDX + EDI*0x1 + 0x8] */
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 004be5e1 MOV EDX,dword ptr [ESI + 0x24] */
    fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x18u)));  /* 004be5e4 FCOM float ptr [EDX + 0x18] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004be5e7 FNSTSW AX */
    {   /* 004be5e9 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4be5ecu; recomp_jump(c, 0x4be5f3u); return; }  /* 004be5ec JP 0x4be5f3 */
    c->eip = 0x4be5ecu; recomp_jump(c, 0x4be5eeu); return;
}
__attribute__((noinline)) void fn_004be5ee(X86 *RECOMP_CTX c) {
    {   /* 004be5ee FSTP float ptr [EDX + 0x18] */
        wrf32((c->r[2] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x4be5f1u; recomp_jump(c, 0x4be604u); return;  /* 004be5f1 JMP 0x4be604 */
}
__attribute__((noinline)) void fn_004be5f3(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x1cu)));  /* 004be5f3 FCOM float ptr [EDX + 0x1c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004be5f6 FNSTSW AX */
    {   /* 004be5f8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be5fbu; recomp_jump(c, 0x4be602u); return; }  /* 004be5fb JNE 0x4be602 */
    c->eip = 0x4be5fbu; recomp_jump(c, 0x4be5fdu); return;
}
__attribute__((noinline)) void fn_004be5fd(X86 *RECOMP_CTX c) {
    {   /* 004be5fd FSTP float ptr [EDX + 0x1c] */
        wrf32((c->r[2] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x4be600u; recomp_jump(c, 0x4be604u); return;  /* 004be600 JMP 0x4be604 */
}
__attribute__((noinline)) void fn_004be602(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004be602 FSTP ST0 */
    c->eip = 0x4be602u; recomp_jump(c, 0x4be604u); return;
}
__attribute__((noinline)) void fn_004be604(X86 *RECOMP_CTX c) {
    {   /* 004be604 ADD EDI,0xc */
        uint32_t a_ = c->r[7], b_ = 0xcu;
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
    {   /* 004be607 INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be608 CMP EDI,0xd8c */
        uint32_t a_ = c->r[7], b_ = 0xd8cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4be60eu; recomp_jump(c, 0x4be560u); return; }  /* 004be60e JL 0x4be560 */
    c->eip = 0x4be60eu; recomp_jump(c, 0x4be614u); return;
}
__attribute__((noinline)) void fn_004be614(X86 *RECOMP_CTX c) {
    {   /* 004be614 INC ECX */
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
    {   /* 004be615 CMP ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4be618u; recomp_jump(c, 0x4be535u); return; }  /* 004be618 JL 0x4be535 */
    c->eip = 0x4be618u; recomp_jump(c, 0x4be61eu); return;
}
__attribute__((noinline)) void fn_004be61e(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x2f30u));  /* 004be61e MOV EBP,dword ptr [ESP + 0x2f30] */
    c->eip = 0x4be625u; recomp_jump(c, 0x4be9a5u); return;  /* 004be625 JMP 0x4be9a5 */
}
__attribute__((noinline)) void fn_004be62a(X86 *RECOMP_CTX c) {
    {   /* 004be62a SUB EAX,0x54585441 */
        uint32_t a_ = c->r[0], b_ = 0x54585441u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be62fu; recomp_jump(c, 0x4be836u); return; }  /* 004be62f JE 0x4be836 */
    c->eip = 0x4be62fu; recomp_jump(c, 0x4be635u); return;
}
__attribute__((noinline)) void fn_004be635(X86 *RECOMP_CTX c) {
    {   /* 004be635 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x4be636u; recomp_jump(c, 0x4be751u); return; }  /* 004be636 JE 0x4be751 */
    c->eip = 0x4be636u; recomp_jump(c, 0x4be63cu); return;
}
__attribute__((noinline)) void fn_004be63c(X86 *RECOMP_CTX c) {
    {   /* 004be63c SUB EAX,0x14 */
        uint32_t a_ = c->r[0], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be63fu; recomp_jump(c, 0x4be9a5u); return; }  /* 004be63f JNE 0x4be9a5 */
    c->eip = 0x4be63fu; recomp_jump(c, 0x4be645u); return;
}
__attribute__((noinline)) void fn_004be645(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 004be645 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 004be649 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be64bu; recomp_jump(c, 0x4be9a5u); return; }  /* 004be64b JE 0x4be9a5 */
    c->eip = 0x4be64bu; recomp_jump(c, 0x4be651u); return;
}
__attribute__((noinline)) void fn_004be651(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 004be651 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 004be655 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4be657u; recomp_jump(c, 0x4be72du); return; }  /* 004be657 JL 0x4be72d */
    c->eip = 0x4be657u; recomp_jump(c, 0x4be65du); return;
}
__attribute__((noinline)) void fn_004be65d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 004be65d MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 004be661 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4be663u; recomp_jump(c, 0x4be72du); return; }  /* 004be663 JL 0x4be72d */
    c->eip = 0x4be663u; recomp_jump(c, 0x4be669u); return;
}
__attribute__((noinline)) void fn_004be669(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x254u));  /* 004be669 MOV EBX,dword ptr [EBP + 0x254] */
    {   /* 004be66f TEST BL,0x7 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x7u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be672u; recomp_jump(c, 0x4be6fcu); return; }  /* 004be672 JNE 0x4be6fc */
    c->eip = 0x4be672u; recomp_jump(c, 0x4be678u); return;
}
__attribute__((noinline)) void fn_004be678(X86 *RECOMP_CTX c) {
    {   /* 004be678 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be67a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 004be67b MOV ECX,0xaae940 */
    {   /* 004be680 CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be685u);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x4be680u; recomp_jump(c, 0x4be685u); return;
}
__attribute__((noinline)) void fn_004be685(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2f30u));  /* 004be685 MOV ECX,dword ptr [ESP + 0x2f30] */
    c->r[5] = c->r[0];  /* 004be68c MOV EBP,EAX */
    {   /* 004be68e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be68f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be690 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be695u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4be690u; recomp_jump(c, 0x4be695u); return;
}
__attribute__((noinline)) void fn_004be695(X86 *RECOMP_CTX c) {
    c->r[3] = shr32_f(c, c->r[3], 0x3u);  /* 004be695 SHR EBX,0x3 */
    {   /* 004be698 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4be69au; recomp_jump(c, 0x4be6dau); return; }  /* 004be69a JBE 0x4be6da */
    c->eip = 0x4be69au; recomp_jump(c, 0x4be69cu); return;
}
__attribute__((noinline)) void fn_004be69c(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[5] + 0x4u);  /* 004be69c LEA EDI,dword ptr [EBP + 0x4] */
    ;  /* 004be69f NOP */
    c->eip = 0x4be69fu; recomp_jump(c, 0x4be6a0u); return;
}
__attribute__((noinline)) void fn_004be6a0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[7]));  /* 004be6a0 FLD float ptr [EDI] */
    {   /* 004be6a2 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004be6a8 FNSTSW AX */
    {   /* 004be6aa TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be6adu; recomp_jump(c, 0x4be6b9u); return; }  /* 004be6ad JNE 0x4be6b9 */
    c->eip = 0x4be6adu; recomp_jump(c, 0x4be6afu); return;
}
__attribute__((noinline)) void fn_004be6af(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(c->r[7]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2a94u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 004be6b7 FSTP float ptr [EDI] */
        wrf32(c->r[7], reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x4be6b7u; recomp_jump(c, 0x4be6b9u); return;
}
__attribute__((noinline)) void fn_004be6b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004be6b9 MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 004be6bb MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 004be6bf XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[7] + 0xfffffffcu))) & 0xffffu);  /* 004be6c1 MOV DX,word ptr [EDI + -0x4] */
    {   /* 004be6c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 004be6c6 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 004be6ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004be6cb MOV ECX,ESI */
    {   /* 004be6cd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be6ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be6cf CALL 0x4b6660 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be6d4u);
        recomp_call(c, 0x4b6660u);
    }
    c->eip = 0x4be6cfu; recomp_jump(c, 0x4be6d4u); return;
}
__attribute__((noinline)) void fn_004be6d4(X86 *RECOMP_CTX c) {
    {   /* 004be6d4 ADD EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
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
    {   /* 004be6d7 DEC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be6d8u; recomp_jump(c, 0x4be6a0u); return; }  /* 004be6d8 JNE 0x4be6a0 */
    c->eip = 0x4be6d8u; recomp_jump(c, 0x4be6dau); return;
}
__attribute__((noinline)) void fn_004be6da(X86 *RECOMP_CTX c) {
    {   /* 004be6da PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 004be6db MOV ECX,0xaae940 */
    {   /* 004be6e0 CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be6e5u);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x4be6e0u; recomp_jump(c, 0x4be6e5u); return;
}
__attribute__((noinline)) void fn_004be6e5(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x2f30u));  /* 004be6e5 MOV EBP,dword ptr [ESP + 0x2f30] */
    {   /* 004be6ec OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 004be6ef MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 004be6f3 MOV dword ptr [ESP + 0x28],EAX */
    c->eip = 0x4be6f7u; recomp_jump(c, 0x4be9a5u); return;  /* 004be6f7 JMP 0x4be9a5 */
}
__attribute__((noinline)) void fn_004be6fc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x1cu);  /* 004be6fc LEA ECX,dword ptr [EBP + 0x1c] */
    {   /* 004be6ff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004be700 MOV ECX,ESI */
    {   /* 004be702 CALL 0x4b6110 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be707u);
        recomp_call(c, 0x4b6110u);
    }
    c->eip = 0x4be702u; recomp_jump(c, 0x4be707u); return;
}
__attribute__((noinline)) void fn_004be707(X86 *RECOMP_CTX c) {
    {   /* 004be707 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004be708 MOV ECX,ESI */
    {   /* 004be70a CALL 0x4b60f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be70fu);
        recomp_call(c, 0x4b60f0u);
    }
    c->eip = 0x4be70au; recomp_jump(c, 0x4be70fu); return;
}
__attribute__((noinline)) void fn_004be70f(X86 *RECOMP_CTX c) {
    {   /* 004be70f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be710 PUSH 0xa02100 */
        uint32_t v_ = 0xa02100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be715 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be71au);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4be715u; recomp_jump(c, 0x4be71au); return;
}
__attribute__((noinline)) void fn_004be71a(X86 *RECOMP_CTX c) {
    {   /* 004be71a ADD ESP,0x10 */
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
    {   /* 004be71d OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 004be720 MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 004be724 MOV dword ptr [ESP + 0x28],EAX */
    c->eip = 0x4be728u; recomp_jump(c, 0x4be9a5u); return;  /* 004be728 JMP 0x4be9a5 */
}
__attribute__((noinline)) void fn_004be72d(X86 *RECOMP_CTX c) {
    {   /* 004be72d PUSH 0x3b8 */
        uint32_t v_ = 0x3b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be732 PUSH 0xa01d10 */
        uint32_t v_ = 0xa01d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be737 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be739 CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be73eu);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x4be739u; recomp_jump(c, 0x4be73eu); return;
}
__attribute__((noinline)) void fn_004be73e(X86 *RECOMP_CTX c) {
    {   /* 004be73e ADD ESP,0xc */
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
    {   /* 004be741 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 004be744 MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 004be748 MOV dword ptr [ESP + 0x28],EAX */
    c->eip = 0x4be74cu; recomp_jump(c, 0x4be9a5u); return;  /* 004be74c JMP 0x4be9a5 */
}
__attribute__((noinline)) void fn_004be751(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 004be751 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 004be755 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be757u; recomp_jump(c, 0x4be9a5u); return; }  /* 004be757 JE 0x4be9a5 */
    c->eip = 0x4be757u; recomp_jump(c, 0x4be75du); return;
}
__attribute__((noinline)) void fn_004be75d(X86 *RECOMP_CTX c) {
    {   /* 004be75d XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be75f PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x30u);  /* 004be761 LEA EAX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 004be765 MOV dword ptr [ESP + 0x30],EDX */
    {   /* 004be769 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004be76a MOV ECX,EBP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 004be76c MOV dword ptr [ESP + 0x38],EDX */
    {   /* 004be770 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be775u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4be770u; recomp_jump(c, 0x4be775u); return;
}
__attribute__((noinline)) void fn_004be775(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x2cu);  /* 004be775 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 004be779 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be77a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be77b CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be780u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4be77bu; recomp_jump(c, 0x4be780u); return;
}
__attribute__((noinline)) void fn_004be780(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 004be780 MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 004be784 ADD ESP,0x8 */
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
    {   /* 004be787 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be789 PUSH 0xab1974 */
        uint32_t v_ = 0xab1974u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be78e PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be793 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be795 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be796 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be79bu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4be796u; recomp_jump(c, 0x4be79bu); return;
}
__attribute__((noinline)) void fn_004be79b(X86 *RECOMP_CTX c) {
    {   /* 004be79b ADD ESP,0x4 */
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
    {   /* 004be79e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be79f CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4be7a4u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4be79fu; recomp_jump(c, 0x4be7a4u); return;
}
__attribute__((noinline)) void fn_004be7a4(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[4] + 0x44u)));  /* 004be7a4 MOVZX ECX,byte ptr [ESP + 0x44] */
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 004be7a9 MOV EDX,dword ptr [ESI + 0x24] */
    wr32((c->r[2] + c->r[1] * 4u + 0x20u), (uint32_t)(c->r[0]));  /* 004be7ac MOV dword ptr [EDX + ECX*0x4 + 0x20],EAX */
    c->r[1] = (uint32_t)(rd8((c->r[4] + 0x44u)));  /* 004be7b0 MOVZX ECX,byte ptr [ESP + 0x44] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004be7b5 MOV EAX,dword ptr [ESI + 0x24] */
    c->r[1] = rd32((c->r[0] + c->r[1] * 4u + 0x20u));  /* 004be7b8 MOV ECX,dword ptr [EAX + ECX*0x4 + 0x20] */
    {   /* 004be7bc ADD ESP,0x14 */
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
    {   /* 004be7bf TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be7c1u; recomp_jump(c, 0x4be81fu); return; }  /* 004be7c1 JNE 0x4be81f */
    c->eip = 0x4be7c1u; recomp_jump(c, 0x4be7c3u); return;
}
__attribute__((noinline)) void fn_004be7c3(X86 *RECOMP_CTX c) {
    {   /* 004be7c3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be7c5u; recomp_jump(c, 0x4be7cfu); return; }  /* 004be7c5 JE 0x4be7cf */
    c->eip = 0x4be7c5u; recomp_jump(c, 0x4be7c7u); return;
}
__attribute__((noinline)) void fn_004be7c7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x9cu));  /* 004be7c7 MOV EDI,dword ptr [EAX + 0x9c] */
    c->eip = 0x4be7cdu; recomp_jump(c, 0x4be7e1u); return;  /* 004be7cd JMP 0x4be7e1 */
}
__attribute__((noinline)) void fn_004be7cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 004be7cf MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 004be7d2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be7d4u; recomp_jump(c, 0x4be7dfu); return; }  /* 004be7d4 JE 0x4be7df */
    c->eip = 0x4be7d4u; recomp_jump(c, 0x4be7d6u); return;
}
__attribute__((noinline)) void fn_004be7d6(X86 *RECOMP_CTX c) {
    {   /* 004be7d6 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be7dbu);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4be7d6u; recomp_jump(c, 0x4be7dbu); return;
}
__attribute__((noinline)) void fn_004be7db(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004be7db MOV EDI,EAX */
    c->eip = 0x4be7ddu; recomp_jump(c, 0x4be7e1u); return;  /* 004be7dd JMP 0x4be7e1 */
}
__attribute__((noinline)) void fn_004be7df(X86 *RECOMP_CTX c) {
    {   /* 004be7df XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be7dfu; recomp_jump(c, 0x4be7e1u); return;
}
__attribute__((noinline)) void fn_004be7e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004be7e1 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 004be7e4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be7e6u; recomp_jump(c, 0x4be7f0u); return; }  /* 004be7e6 JE 0x4be7f0 */
    c->eip = 0x4be7e6u; recomp_jump(c, 0x4be7e8u); return;
}
__attribute__((noinline)) void fn_004be7e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004be7e8 MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4be7eeu; recomp_jump(c, 0x4be800u); return;  /* 004be7ee JMP 0x4be800 */
}
__attribute__((noinline)) void fn_004be7f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 004be7f0 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 004be7f3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be7f5u; recomp_jump(c, 0x4be7feu); return; }  /* 004be7f5 JE 0x4be7fe */
    c->eip = 0x4be7f5u; recomp_jump(c, 0x4be7f7u); return;
}
__attribute__((noinline)) void fn_004be7f7(X86 *RECOMP_CTX c) {
    {   /* 004be7f7 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be7fcu);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4be7f7u; recomp_jump(c, 0x4be7fcu); return;
}
__attribute__((noinline)) void fn_004be7fc(X86 *RECOMP_CTX c) {
    c->eip = 0x4be7fcu; recomp_jump(c, 0x4be800u); return;  /* 004be7fc JMP 0x4be800 */
}
__attribute__((noinline)) void fn_004be7fe(X86 *RECOMP_CTX c) {
    {   /* 004be7fe XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be7feu; recomp_jump(c, 0x4be800u); return;
}
__attribute__((noinline)) void fn_004be800(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x30u)));  /* 004be800 MOVZX EDX,byte ptr [ESP + 0x30] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 004be805 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 004be809 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be80a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be80b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be80c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be80d PUSH 0xa020b8 */
        uint32_t v_ = 0xa020b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be812 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be817u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4be812u; recomp_jump(c, 0x4be817u); return;
}
__attribute__((noinline)) void fn_004be817(X86 *RECOMP_CTX c) {
    {   /* 004be817 ADD ESP,0x14 */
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
    c->eip = 0x4be81au; recomp_jump(c, 0x4be9a5u); return;  /* 004be81a JMP 0x4be9a5 */
}
__attribute__((noinline)) void fn_004be81f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 004be81f MOV AL,byte ptr [ESP + 0x13] */
    {   /* 004be823 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be825u; recomp_jump(c, 0x4be9a5u); return; }  /* 004be825 JE 0x4be9a5 */
    c->eip = 0x4be825u; recomp_jump(c, 0x4be82bu); return;
}
__attribute__((noinline)) void fn_004be82b(X86 *RECOMP_CTX c) {
    {   /* 004be82b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be82c CALL 0x4c04b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be831u);
        recomp_call(c, 0x4c04b0u);
    }
    c->eip = 0x4be82cu; recomp_jump(c, 0x4be831u); return;
}
__attribute__((noinline)) void fn_004be831(X86 *RECOMP_CTX c) {
    c->eip = 0x4be831u; recomp_jump(c, 0x4be9a5u); return;  /* 004be831 JMP 0x4be9a5 */
}
__attribute__((noinline)) void fn_004be836(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 004be836 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 004be83a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be83cu; recomp_jump(c, 0x4be9a5u); return; }  /* 004be83c JE 0x4be9a5 */
    c->eip = 0x4be83cu; recomp_jump(c, 0x4be842u); return;
}
__attribute__((noinline)) void fn_004be842(X86 *RECOMP_CTX c) {
    {   /* 004be842 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be844 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 004be846 LEA EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 004be84a MOV dword ptr [ESP + 0x20],EDX */
    {   /* 004be84e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004be84f MOV ECX,EBP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 004be851 MOV dword ptr [ESP + 0x28],EDX */
    {   /* 004be855 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be85au);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4be855u; recomp_jump(c, 0x4be85au); return;
}
__attribute__((noinline)) void fn_004be85a(X86 *RECOMP_CTX c) {
    {   /* 004be85a CMP word ptr [ESP + 0x22],BX */
        uint32_t ad_ = (c->r[4] + 0x22u);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4be85fu; recomp_jump(c, 0x4be8c1u); return; }  /* 004be85f JBE 0x4be8c1 */
    c->eip = 0x4be85fu; recomp_jump(c, 0x4be861u); return;
}
__attribute__((noinline)) void fn_004be861(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004be861 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 004be864 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be866u; recomp_jump(c, 0x4be870u); return; }  /* 004be866 JE 0x4be870 */
    c->eip = 0x4be866u; recomp_jump(c, 0x4be868u); return;
}
__attribute__((noinline)) void fn_004be868(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x9cu));  /* 004be868 MOV EDI,dword ptr [EAX + 0x9c] */
    c->eip = 0x4be86eu; recomp_jump(c, 0x4be882u); return;  /* 004be86e JMP 0x4be882 */
}
__attribute__((noinline)) void fn_004be870(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 004be870 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 004be873 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be875u; recomp_jump(c, 0x4be880u); return; }  /* 004be875 JE 0x4be880 */
    c->eip = 0x4be875u; recomp_jump(c, 0x4be877u); return;
}
__attribute__((noinline)) void fn_004be877(X86 *RECOMP_CTX c) {
    {   /* 004be877 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be87cu);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4be877u; recomp_jump(c, 0x4be87cu); return;
}
__attribute__((noinline)) void fn_004be87c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004be87c MOV EDI,EAX */
    c->eip = 0x4be87eu; recomp_jump(c, 0x4be882u); return;  /* 004be87e JMP 0x4be882 */
}
__attribute__((noinline)) void fn_004be880(X86 *RECOMP_CTX c) {
    {   /* 004be880 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be880u; recomp_jump(c, 0x4be882u); return;
}
__attribute__((noinline)) void fn_004be882(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004be882 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 004be885 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be887u; recomp_jump(c, 0x4be891u); return; }  /* 004be887 JE 0x4be891 */
    c->eip = 0x4be887u; recomp_jump(c, 0x4be889u); return;
}
__attribute__((noinline)) void fn_004be889(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004be889 MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4be88fu; recomp_jump(c, 0x4be8a1u); return;  /* 004be88f JMP 0x4be8a1 */
}
__attribute__((noinline)) void fn_004be891(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 004be891 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 004be894 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be896u; recomp_jump(c, 0x4be89fu); return; }  /* 004be896 JE 0x4be89f */
    c->eip = 0x4be896u; recomp_jump(c, 0x4be898u); return;
}
__attribute__((noinline)) void fn_004be898(X86 *RECOMP_CTX c) {
    {   /* 004be898 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be89du);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4be898u; recomp_jump(c, 0x4be89du); return;
}
__attribute__((noinline)) void fn_004be89d(X86 *RECOMP_CTX c) {
    c->eip = 0x4be89du; recomp_jump(c, 0x4be8a1u); return;  /* 004be89d JMP 0x4be8a1 */
}
__attribute__((noinline)) void fn_004be89f(X86 *RECOMP_CTX c) {
    {   /* 004be89f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be89fu; recomp_jump(c, 0x4be8a1u); return;
}
__attribute__((noinline)) void fn_004be8a1(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[4] + 0x20u)));  /* 004be8a1 MOVZX ECX,byte ptr [ESP + 0x20] */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x22u)));  /* 004be8a6 MOVZX EDX,word ptr [ESP + 0x22] */
    {   /* 004be8ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8ac PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8ad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8af PUSH 0xa02080 */
        uint32_t v_ = 0xa02080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8b4 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be8b9u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4be8b4u; recomp_jump(c, 0x4be8b9u); return;
}
__attribute__((noinline)) void fn_004be8b9(X86 *RECOMP_CTX c) {
    {   /* 004be8b9 ADD ESP,0x14 */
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
    wr16((c->r[4] + 0x22u), (uint16_t)((uint16_t)c->r[3]));  /* 004be8bc MOV word ptr [ESP + 0x22],BX */
    c->eip = 0x4be8bcu; recomp_jump(c, 0x4be8c1u); return;
}
__attribute__((noinline)) void fn_004be8c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 004be8c1 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 004be8c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be8c7u; recomp_jump(c, 0x4be961u); return; }  /* 004be8c7 JE 0x4be961 */
    c->eip = 0x4be8c7u; recomp_jump(c, 0x4be8cdu); return;
}
__attribute__((noinline)) void fn_004be8cd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 004be8cd LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 004be8d1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8d3 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be8d8u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4be8d3u; recomp_jump(c, 0x4be8d8u); return;
}
__attribute__((noinline)) void fn_004be8d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 004be8d8 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 004be8dc ADD ESP,0x8 */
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
    {   /* 004be8df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8e1 PUSH 0xab1974 */
        uint32_t v_ = 0xab1974u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8e6 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8ed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8ee CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be8f3u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4be8eeu; recomp_jump(c, 0x4be8f3u); return;
}
__attribute__((noinline)) void fn_004be8f3(X86 *RECOMP_CTX c) {
    {   /* 004be8f3 ADD ESP,0x4 */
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
    {   /* 004be8f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be8f7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4be8fcu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4be8f7u; recomp_jump(c, 0x4be8fcu); return;
}
__attribute__((noinline)) void fn_004be8fc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004be8fc MOV EDI,EAX */
    {   /* 004be8fe ADD ESP,0x14 */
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
    {   /* 004be901 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be903u; recomp_jump(c, 0x4be967u); return; }  /* 004be903 JNE 0x4be967 */
    c->eip = 0x4be903u; recomp_jump(c, 0x4be905u); return;
}
__attribute__((noinline)) void fn_004be905(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004be905 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 004be908 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be90au; recomp_jump(c, 0x4be914u); return; }  /* 004be90a JE 0x4be914 */
    c->eip = 0x4be90au; recomp_jump(c, 0x4be90cu); return;
}
__attribute__((noinline)) void fn_004be90c(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x9cu));  /* 004be90c MOV EBX,dword ptr [EAX + 0x9c] */
    c->eip = 0x4be912u; recomp_jump(c, 0x4be926u); return;  /* 004be912 JMP 0x4be926 */
}
__attribute__((noinline)) void fn_004be914(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 004be914 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 004be917 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be919u; recomp_jump(c, 0x4be924u); return; }  /* 004be919 JE 0x4be924 */
    c->eip = 0x4be919u; recomp_jump(c, 0x4be91bu); return;
}
__attribute__((noinline)) void fn_004be91b(X86 *RECOMP_CTX c) {
    {   /* 004be91b CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be920u);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4be91bu; recomp_jump(c, 0x4be920u); return;
}
__attribute__((noinline)) void fn_004be920(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 004be920 MOV EBX,EAX */
    c->eip = 0x4be922u; recomp_jump(c, 0x4be926u); return;  /* 004be922 JMP 0x4be926 */
}
__attribute__((noinline)) void fn_004be924(X86 *RECOMP_CTX c) {
    {   /* 004be924 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be924u; recomp_jump(c, 0x4be926u); return;
}
__attribute__((noinline)) void fn_004be926(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004be926 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 004be929 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be92bu; recomp_jump(c, 0x4be935u); return; }  /* 004be92b JE 0x4be935 */
    c->eip = 0x4be92bu; recomp_jump(c, 0x4be92du); return;
}
__attribute__((noinline)) void fn_004be92d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004be92d MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4be933u; recomp_jump(c, 0x4be945u); return;  /* 004be933 JMP 0x4be945 */
}
__attribute__((noinline)) void fn_004be935(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 004be935 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 004be938 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be93au; recomp_jump(c, 0x4be943u); return; }  /* 004be93a JE 0x4be943 */
    c->eip = 0x4be93au; recomp_jump(c, 0x4be93cu); return;
}
__attribute__((noinline)) void fn_004be93c(X86 *RECOMP_CTX c) {
    {   /* 004be93c CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be941u);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4be93cu; recomp_jump(c, 0x4be941u); return;
}
__attribute__((noinline)) void fn_004be941(X86 *RECOMP_CTX c) {
    c->eip = 0x4be941u; recomp_jump(c, 0x4be945u); return;  /* 004be941 JMP 0x4be945 */
}
__attribute__((noinline)) void fn_004be943(X86 *RECOMP_CTX c) {
    {   /* 004be943 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be943u; recomp_jump(c, 0x4be945u); return;
}
__attribute__((noinline)) void fn_004be945(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x20u)));  /* 004be945 MOVZX EDX,byte ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004be94a MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 004be94e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be94f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be950 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be951 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be952 PUSH 0xa02038 */
        uint32_t v_ = 0xa02038u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004be957 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be95cu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4be957u; recomp_jump(c, 0x4be95cu); return;
}
__attribute__((noinline)) void fn_004be95c(X86 *RECOMP_CTX c) {
    {   /* 004be95c ADD ESP,0x14 */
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
    c->eip = 0x4be95fu; recomp_jump(c, 0x4be967u); return;  /* 004be95f JMP 0x4be967 */
}
__attribute__((noinline)) void fn_004be961(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xadb06cu);  /* 004be961 MOV EDI,dword ptr [0xadb06c] */
    c->eip = 0x4be961u; recomp_jump(c, 0x4be967u); return;
}
__attribute__((noinline)) void fn_004be967(X86 *RECOMP_CTX c) {
    {   /* 004be967 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (uint32_t)(rd8((c->r[4] + 0x20u)));  /* 004be969 MOVZX EDX,byte ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004be96e MOV EAX,dword ptr [ESI + 0x24] */
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x22u)));  /* 004be971 MOVZX ECX,word ptr [ESP + 0x22] */
    c->r[2] = rd32((c->r[0] + c->r[2] * 4u + 0x30u));  /* 004be976 MOV EDX,dword ptr [EAX + EDX*0x4 + 0x30] */
    wr32((c->r[2] + c->r[1] * 4u), (uint32_t)(c->r[7]));  /* 004be97a MOV dword ptr [EDX + ECX*0x4],EDI */
    if (c->eflags_zf) { c->eip = 0x4be97du; recomp_jump(c, 0x4be993u); return; }  /* 004be97d JE 0x4be993 */
    c->eip = 0x4be97du; recomp_jump(c, 0x4be97fu); return;
}
__attribute__((noinline)) void fn_004be97f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 004be97f MOV AL,byte ptr [ESP + 0x13] */
    {   /* 004be983 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4be985u; recomp_jump(c, 0x4be993u); return; }  /* 004be985 JE 0x4be993 */
    c->eip = 0x4be985u; recomp_jump(c, 0x4be987u); return;
}
__attribute__((noinline)) void fn_004be987(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 004be987 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 004be98b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004be98c MOV ECX,EDI */
    {   /* 004be98e CALL 0x4c04b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be993u);
        recomp_call(c, 0x4c04b0u);
    }
    c->eip = 0x4be98eu; recomp_jump(c, 0x4be993u); return;
}
__attribute__((noinline)) void fn_004be993(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[4] + 0x20u)));  /* 004be993 MOVZX ECX,byte ptr [ESP + 0x20] */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x22u)));  /* 004be998 MOVZX EDX,word ptr [ESP + 0x22] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 004be99d MOV dword ptr [ESP + 0x24],ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 004be9a1 MOV dword ptr [ESP + 0x28],EDX */
    c->eip = 0x4be9a1u; recomp_jump(c, 0x4be9a5u); return;
}
__attribute__((noinline)) void fn_004be9a5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004be9a5 MOV ECX,EBP */
    {   /* 004be9a7 CALL 0x44abf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be9acu);
        recomp_call(c, 0x44abf0u);
    }
    c->eip = 0x4be9a7u; recomp_jump(c, 0x4be9acu); return;
}
__attribute__((noinline)) void fn_004be9ac(X86 *RECOMP_CTX c) {
    {   /* 004be9ac TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be9aeu; recomp_jump(c, 0x4be168u); return; }  /* 004be9ae JNE 0x4be168 */
    c->eip = 0x4be9aeu; recomp_jump(c, 0x4be9b4u); return;
}
__attribute__((noinline)) void fn_004be9b4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 004be9b4 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 004be9b8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004be9ba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004be9bb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4be9bcu; recomp_jump(c, 0x4be9d5u); return; }  /* 004be9bc JE 0x4be9d5 */
    c->eip = 0x4be9bcu; recomp_jump(c, 0x4be9beu); return;
}
__attribute__((noinline)) void fn_004be9be(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xbu))) & 0xffu);  /* 004be9be MOV AL,byte ptr [ESP + 0xb] */
    {   /* 004be9c2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4be9c4u; recomp_jump(c, 0x4be9cdu); return; }  /* 004be9c4 JNE 0x4be9cd */
    c->eip = 0x4be9c4u; recomp_jump(c, 0x4be9c6u); return;
}
__attribute__((noinline)) void fn_004be9c6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004be9c6 MOV ECX,ESI */
    {   /* 004be9c8 CALL 0x4b7c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4be9cdu);
        recomp_call(c, 0x4b7c80u);
    }
    c->eip = 0x4be9c8u; recomp_jump(c, 0x4be9cdu); return;
}
__attribute__((noinline)) void fn_004be9cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 004be9cd MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 004be9d0 OR EAX,0x8 */
        uint32_t r_ = (c->r[0] | 0x8u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be9d3u; recomp_jump(c, 0x4be9dbu); return;  /* 004be9d3 JMP 0x4be9db */
}
__attribute__((noinline)) void fn_004be9d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 004be9d5 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 004be9d8 AND EAX,0xfffffff7 */
        uint32_t r_ = (c->r[0] & 0xfffffff7u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4be9d8u; recomp_jump(c, 0x4be9dbu); return;
}
__attribute__((noinline)) void fn_004be9db(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2f20u));  /* 004be9db MOV ECX,dword ptr [ESP + 0x2f20] */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 004be9e2 MOV dword ptr [ESI + 0x1c],EAX */
    {   /* 004be9e5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004be9e6 MOV AL,0x1 */
    {   /* 004be9e8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004be9e9 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x4be9eeu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x4be9e9u; recomp_jump(c, 0x4be9eeu); return;
}
__attribute__((noinline)) void fn_004be9ee(X86 *RECOMP_CTX c) {
    {   /* 004be9ee ADD ESP,0x2f1c */
        uint32_t a_ = c->r[4], b_ = 0x2f1cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004be9f4 RET 0x4 */
}
__attribute__((noinline)) void fn_004bea00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad5e04u);  /* 004bea00 MOV EAX,dword ptr [0xad5e04] */
    {   /* 004bea05 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bea07 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bea08 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004bea09 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x4bea0bu; recomp_jump(c, 0x4bea21u); return; }  /* 004bea0b JE 0x4bea21 */
    c->eip = 0x4bea0bu; recomp_jump(c, 0x4bea0du); return;
}
__attribute__((noinline)) void fn_004bea0d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x14u));  /* 004bea0d MOV ECX,dword ptr [EAX + 0x14] */
    {   /* 004bea10 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bea12u; recomp_jump(c, 0x4bea21u); return; }  /* 004bea12 JE 0x4bea21 */
    c->eip = 0x4bea12u; recomp_jump(c, 0x4bea14u); return;
}
__attribute__((noinline)) void fn_004bea14(X86 *RECOMP_CTX c) {
    {   /* 004bea14 CALL 0x56f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bea19u);
        recomp_call(c, 0x56f0b0u);
    }
    c->eip = 0x4bea14u; recomp_jump(c, 0x4bea19u); return;
}
__attribute__((noinline)) void fn_004bea19(X86 *RECOMP_CTX c) {
    {   /* 004bea19 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bea1bu; recomp_jump(c, 0x4bea21u); return; }  /* 004bea1b JE 0x4bea21 */
    c->eip = 0x4bea1bu; recomp_jump(c, 0x4bea1du); return;
}
__attribute__((noinline)) void fn_004bea1d(X86 *RECOMP_CTX c) {
    {   /* 004bea1d XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bea1fu; recomp_jump(c, 0x4bea25u); return;  /* 004bea1f JMP 0x4bea25 */
}
__attribute__((noinline)) void fn_004bea21(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 004bea21 MOV BL,byte ptr [ESP + 0xc] */
    c->eip = 0x4bea21u; recomp_jump(c, 0x4bea25u); return;
}
__attribute__((noinline)) void fn_004bea25(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 004bea25 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 004bea28 TEST AL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bea2au; recomp_jump(c, 0x4bea36u); return; }  /* 004bea2a JE 0x4bea36 */
    c->eip = 0x4bea2au; recomp_jump(c, 0x4bea2cu); return;
}
__attribute__((noinline)) void fn_004bea2c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004bea2c MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 004bea2f CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (!c->eflags_zf) { c->eip = 0x4bea32u; recomp_jump(c, 0x4bea5eu); return; }  /* 004bea32 JNE 0x4bea5e */
    c->eip = 0x4bea32u; recomp_jump(c, 0x4bea34u); return;
}
__attribute__((noinline)) void fn_004bea34(X86 *RECOMP_CTX c) {
    c->eip = 0x4bea34u; recomp_jump(c, 0x4bea53u); return;  /* 004bea34 JMP 0x4bea53 */
}
__attribute__((noinline)) void fn_004bea36(X86 *RECOMP_CTX c) {
    {   /* 004bea36 TEST AH,0x4 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bea39u; recomp_jump(c, 0x4bea65u); return; }  /* 004bea39 JNE 0x4bea65 */
    c->eip = 0x4bea39u; recomp_jump(c, 0x4bea3bu); return;
}
__attribute__((noinline)) void fn_004bea3b(X86 *RECOMP_CTX c) {
    {   /* 004bea3b TEST AL,0x7 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x7u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bea3du; recomp_jump(c, 0x4bea4cu); return; }  /* 004bea3d JE 0x4bea4c */
    c->eip = 0x4bea3du; recomp_jump(c, 0x4bea3fu); return;
}
__attribute__((noinline)) void fn_004bea3f(X86 *RECOMP_CTX c) {
    {   /* 004bea3f PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004bea41 MOV ECX,ESI */
    {   /* 004bea43 CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bea48u);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x4bea43u; recomp_jump(c, 0x4bea48u); return;
}
__attribute__((noinline)) void fn_004bea48(X86 *RECOMP_CTX c) {
    {   /* 004bea48 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bea4au; recomp_jump(c, 0x4bea65u); return; }  /* 004bea4a JNE 0x4bea65 */
    c->eip = 0x4bea4au; recomp_jump(c, 0x4bea4cu); return;
}
__attribute__((noinline)) void fn_004bea4c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bea4c MOV ECX,ESI */
    {   /* 004bea4e CALL 0x4bd550 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bea53u);
        recomp_call(c, 0x4bd550u);
    }
    c->eip = 0x4bea4eu; recomp_jump(c, 0x4bea53u); return;
}
__attribute__((noinline)) void fn_004bea53(X86 *RECOMP_CTX c) {
    {   /* 004bea53 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bea55u; recomp_jump(c, 0x4bea5eu); return; }  /* 004bea55 JE 0x4bea5e */
    c->eip = 0x4bea55u; recomp_jump(c, 0x4bea57u); return;
}
__attribute__((noinline)) void fn_004bea57(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bea57 MOV ECX,ESI */
    {   /* 004bea59 CALL 0x4bba40 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bea5eu);
        recomp_call(c, 0x4bba40u);
    }
    c->eip = 0x4bea59u; recomp_jump(c, 0x4bea5eu); return;
}
__attribute__((noinline)) void fn_004bea5e(X86 *RECOMP_CTX c) {
    {   /* 004bea5e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004bea5f MOV AL,0x1 */
    {   /* 004bea61 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004bea62 RET 0x4 */
}
__attribute__((noinline)) void fn_004bea65(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bea65 MOV ECX,ESI */
    {   /* 004bea67 CALL 0x4bd550 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bea6cu);
        recomp_call(c, 0x4bd550u);
    }
    c->eip = 0x4bea67u; recomp_jump(c, 0x4bea6cu); return;
}
__attribute__((noinline)) void fn_004bea6c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bea6c MOV ECX,ESI */
    {   /* 004bea6e CALL 0x4bc910 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bea73u);
        recomp_call(c, 0x4bc910u);
    }
    c->eip = 0x4bea6eu; recomp_jump(c, 0x4bea73u); return;
}
__attribute__((noinline)) void fn_004bea73(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 004bea73 MOV ECX,dword ptr [ESI + 0x1c] */
    {   /* 004bea76 OR ECX,0x8 */
        uint32_t r_ = (c->r[1] | 0x8u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bea79 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 004bea7b MOV byte ptr [ESP + 0xc],AL */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[1]));  /* 004bea7f MOV dword ptr [ESI + 0x1c],ECX */
    if (c->eflags_zf) { c->eip = 0x4bea82u; recomp_jump(c, 0x4bea8bu); return; }  /* 004bea82 JE 0x4bea8b */
    c->eip = 0x4bea82u; recomp_jump(c, 0x4bea84u); return;
}
__attribute__((noinline)) void fn_004bea84(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bea84 MOV ECX,ESI */
    {   /* 004bea86 CALL 0x4bba40 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bea8bu);
        recomp_call(c, 0x4bba40u);
    }
    c->eip = 0x4bea86u; recomp_jump(c, 0x4bea8bu); return;
}
__attribute__((noinline)) void fn_004bea8b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 004bea8b MOV AL,byte ptr [ESP + 0xc] */
    {   /* 004bea8f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004bea90 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004bea91 RET 0x4 */
}
__attribute__((noinline)) void fn_004beaa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004beaa0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004beaa4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004beaa5 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004beaa7 CMP EAX,EBX */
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
    {   /* 004beaa9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 004beaaa MOV EBP,ECX */
    if (c->eflags_zf) { c->eip = 0x4beaacu; recomp_jump(c, 0x4bf138u); return; }  /* 004beaac JE 0x4bf138 */
    c->eip = 0x4beaacu; recomp_jump(c, 0x4beab2u); return;
}
__attribute__((noinline)) void fn_004beab2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004beab2 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004beab5 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004beab7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x4beab8u; recomp_jump(c, 0x4beac3u); return; }  /* 004beab8 JE 0x4beac3 */
    c->eip = 0x4beab8u; recomp_jump(c, 0x4beabau); return;
}
__attribute__((noinline)) void fn_004beaba(X86 *RECOMP_CTX c) {
    {   /* 004beaba CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beabfu);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x4beabau; recomp_jump(c, 0x4beabfu); return;
}
__attribute__((noinline)) void fn_004beabf(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004beabf MOV EDI,EAX */
    c->eip = 0x4beac1u; recomp_jump(c, 0x4beac5u); return;  /* 004beac1 JMP 0x4beac5 */
}
__attribute__((noinline)) void fn_004beac3(X86 *RECOMP_CTX c) {
    {   /* 004beac3 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4beac3u; recomp_jump(c, 0x4beac5u); return;
}
__attribute__((noinline)) void fn_004beac5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004beac5 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004beac8 CMP EAX,EBX */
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
    {   /* 004beaca PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x4beacbu; recomp_jump(c, 0x4bead5u); return; }  /* 004beacb JE 0x4bead5 */
    c->eip = 0x4beacbu; recomp_jump(c, 0x4beacdu); return;
}
__attribute__((noinline)) void fn_004beacd(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x9cu));  /* 004beacd MOV ESI,dword ptr [EAX + 0x9c] */
    c->eip = 0x4bead3u; recomp_jump(c, 0x4beae7u); return;  /* 004bead3 JMP 0x4beae7 */
}
__attribute__((noinline)) void fn_004bead5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bead5 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bead8 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4beadau; recomp_jump(c, 0x4beae5u); return; }  /* 004beada JE 0x4beae5 */
    c->eip = 0x4beadau; recomp_jump(c, 0x4beadcu); return;
}
__attribute__((noinline)) void fn_004beadc(X86 *RECOMP_CTX c) {
    {   /* 004beadc CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beae1u);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4beadcu; recomp_jump(c, 0x4beae1u); return;
}
__attribute__((noinline)) void fn_004beae1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004beae1 MOV ESI,EAX */
    c->eip = 0x4beae3u; recomp_jump(c, 0x4beae7u); return;  /* 004beae3 JMP 0x4beae7 */
}
__attribute__((noinline)) void fn_004beae5(X86 *RECOMP_CTX c) {
    {   /* 004beae5 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4beae5u; recomp_jump(c, 0x4beae7u); return;
}
__attribute__((noinline)) void fn_004beae7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004beae7 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004beaea CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4beaecu; recomp_jump(c, 0x4beaf6u); return; }  /* 004beaec JE 0x4beaf6 */
    c->eip = 0x4beaecu; recomp_jump(c, 0x4beaeeu); return;
}
__attribute__((noinline)) void fn_004beaee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004beaee MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4beaf4u; recomp_jump(c, 0x4beb06u); return;  /* 004beaf4 JMP 0x4beb06 */
}
__attribute__((noinline)) void fn_004beaf6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004beaf6 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004beaf9 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4beafbu; recomp_jump(c, 0x4beb04u); return; }  /* 004beafb JE 0x4beb04 */
    c->eip = 0x4beafbu; recomp_jump(c, 0x4beafdu); return;
}
__attribute__((noinline)) void fn_004beafd(X86 *RECOMP_CTX c) {
    {   /* 004beafd CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beb02u);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4beafdu; recomp_jump(c, 0x4beb02u); return;
}
__attribute__((noinline)) void fn_004beb02(X86 *RECOMP_CTX c) {
    c->eip = 0x4beb02u; recomp_jump(c, 0x4beb06u); return;  /* 004beb02 JMP 0x4beb06 */
}
__attribute__((noinline)) void fn_004beb04(X86 *RECOMP_CTX c) {
    {   /* 004beb04 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4beb04u; recomp_jump(c, 0x4beb06u); return;
}
__attribute__((noinline)) void fn_004beb06(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 004beb06 MOV ECX,dword ptr [0xad76b4] */
    {   /* 004beb0c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004beb0d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004beb0e INC ESI */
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
    {   /* 004beb0f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004beb10 DEC EAX */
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
    {   /* 004beb11 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004beb12 CALL 0x443c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beb17u);
        recomp_call(c, 0x443c70u);
    }
    c->eip = 0x4beb12u; recomp_jump(c, 0x4beb17u); return;
}
__attribute__((noinline)) void fn_004beb17(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004beb17 MOV ESI,EAX */
    {   /* 004beb19 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4beb1bu; recomp_jump(c, 0x4beb7au); return; }  /* 004beb1b JE 0x4beb7a */
    c->eip = 0x4beb1bu; recomp_jump(c, 0x4beb1du); return;
}
__attribute__((noinline)) void fn_004beb1d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004beb1d MOV ECX,ESI */
    {   /* 004beb1f CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beb24u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4beb1fu; recomp_jump(c, 0x4beb24u); return;
}
__attribute__((noinline)) void fn_004beb24(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004beb24 MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004beb27 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4beb29u; recomp_jump(c, 0x4beb3fu); return; }  /* 004beb29 JE 0x4beb3f */
    c->eip = 0x4beb29u; recomp_jump(c, 0x4beb2bu); return;
}
__attribute__((noinline)) void fn_004beb2b(X86 *RECOMP_CTX c) {
    {   /* 004beb2b CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4beb2eu; recomp_jump(c, 0x4beb3fu); return; }  /* 004beb2e JE 0x4beb3f */
    c->eip = 0x4beb2eu; recomp_jump(c, 0x4beb30u); return;
}
__attribute__((noinline)) void fn_004beb30(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004beb30 MOV ECX,ESI */
    {   /* 004beb32 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beb37u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4beb32u; recomp_jump(c, 0x4beb37u); return;
}
__attribute__((noinline)) void fn_004beb37(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004beb37 MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 004beb3b MOV dword ptr [ECX],EAX */
    c->eip = 0x4beb3du; recomp_jump(c, 0x4beb80u); return;  /* 004beb3d JMP 0x4beb80 */
}
__attribute__((noinline)) void fn_004beb3f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004beb3f MOV ECX,ESI */
    {   /* 004beb41 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beb46u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4beb41u; recomp_jump(c, 0x4beb46u); return;
}
__attribute__((noinline)) void fn_004beb46(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004beb46 MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004beb49 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4beb4bu; recomp_jump(c, 0x4beb52u); return; }  /* 004beb4b JE 0x4beb52 */
    c->eip = 0x4beb4bu; recomp_jump(c, 0x4beb4du); return;
}
__attribute__((noinline)) void fn_004beb4d(X86 *RECOMP_CTX c) {
    {   /* 004beb4d CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4beb50u; recomp_jump(c, 0x4beb7au); return; }  /* 004beb50 JNE 0x4beb7a */
    c->eip = 0x4beb50u; recomp_jump(c, 0x4beb52u); return;
}
__attribute__((noinline)) void fn_004beb52(X86 *RECOMP_CTX c) {
    {   /* 004beb52 CMP byte ptr [ESP + 0x18],BL */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x4beb56u; recomp_jump(c, 0x4beb7au); return; }  /* 004beb56 JE 0x4beb7a */
    c->eip = 0x4beb56u; recomp_jump(c, 0x4beb58u); return;
}
__attribute__((noinline)) void fn_004beb58(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004beb58 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 004beb5c CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4beb5eu; recomp_jump(c, 0x4beb7au); return; }  /* 004beb5e JE 0x4beb7a */
    c->eip = 0x4beb5eu; recomp_jump(c, 0x4beb60u); return;
}
__attribute__((noinline)) void fn_004beb60(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004beb60 MOV ECX,ESI */
    {   /* 004beb62 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beb67u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4beb62u; recomp_jump(c, 0x4beb67u); return;
}
__attribute__((noinline)) void fn_004beb67(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004beb67 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 004beb6b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004beb6c MOV ECX,EAX */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 004beb6e MOV dword ptr [EDX],EAX */
    {   /* 004beb70 CALL 0x4bea00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beb75u);
        recomp_call(c, 0x4bea00u);
    }
    c->eip = 0x4beb70u; recomp_jump(c, 0x4beb75u); return;
}
__attribute__((noinline)) void fn_004beb75(X86 *RECOMP_CTX c) {
    wr8(c->r[7], (uint8_t)(0x1u));  /* 004beb75 MOV byte ptr [EDI],0x1 */
    c->eip = 0x4beb78u; recomp_jump(c, 0x4beb80u); return;  /* 004beb78 JMP 0x4beb80 */
}
__attribute__((noinline)) void fn_004beb7a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004beb7a MOV EAX,dword ptr [ESP + 0x14] */
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 004beb7e MOV dword ptr [EAX],EBX */
    c->eip = 0x4beb7eu; recomp_jump(c, 0x4beb80u); return;
}
__attribute__((noinline)) void fn_004beb80(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004beb80 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004beb83 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4beb85u; recomp_jump(c, 0x4beb90u); return; }  /* 004beb85 JE 0x4beb90 */
    c->eip = 0x4beb85u; recomp_jump(c, 0x4beb87u); return;
}
__attribute__((noinline)) void fn_004beb87(X86 *RECOMP_CTX c) {
    {   /* 004beb87 CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beb8cu);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x4beb87u; recomp_jump(c, 0x4beb8cu); return;
}
__attribute__((noinline)) void fn_004beb8c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004beb8c MOV EDI,EAX */
    c->eip = 0x4beb8eu; recomp_jump(c, 0x4beb92u); return;  /* 004beb8e JMP 0x4beb92 */
}
__attribute__((noinline)) void fn_004beb90(X86 *RECOMP_CTX c) {
    {   /* 004beb90 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4beb90u; recomp_jump(c, 0x4beb92u); return;
}
__attribute__((noinline)) void fn_004beb92(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004beb92 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004beb95 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4beb97u; recomp_jump(c, 0x4beba1u); return; }  /* 004beb97 JE 0x4beba1 */
    c->eip = 0x4beb97u; recomp_jump(c, 0x4beb99u); return;
}
__attribute__((noinline)) void fn_004beb99(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x9cu));  /* 004beb99 MOV ESI,dword ptr [EAX + 0x9c] */
    c->eip = 0x4beb9fu; recomp_jump(c, 0x4bebb3u); return;  /* 004beb9f JMP 0x4bebb3 */
}
__attribute__((noinline)) void fn_004beba1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004beba1 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004beba4 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4beba6u; recomp_jump(c, 0x4bebb1u); return; }  /* 004beba6 JE 0x4bebb1 */
    c->eip = 0x4beba6u; recomp_jump(c, 0x4beba8u); return;
}
__attribute__((noinline)) void fn_004beba8(X86 *RECOMP_CTX c) {
    {   /* 004beba8 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bebadu);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4beba8u; recomp_jump(c, 0x4bebadu); return;
}
__attribute__((noinline)) void fn_004bebad(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bebad MOV ESI,EAX */
    c->eip = 0x4bebafu; recomp_jump(c, 0x4bebb3u); return;  /* 004bebaf JMP 0x4bebb3 */
}
__attribute__((noinline)) void fn_004bebb1(X86 *RECOMP_CTX c) {
    {   /* 004bebb1 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bebb1u; recomp_jump(c, 0x4bebb3u); return;
}
__attribute__((noinline)) void fn_004bebb3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bebb3 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004bebb6 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bebb8u; recomp_jump(c, 0x4bebc2u); return; }  /* 004bebb8 JE 0x4bebc2 */
    c->eip = 0x4bebb8u; recomp_jump(c, 0x4bebbau); return;
}
__attribute__((noinline)) void fn_004bebba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004bebba MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4bebc0u; recomp_jump(c, 0x4bebd2u); return;  /* 004bebc0 JMP 0x4bebd2 */
}
__attribute__((noinline)) void fn_004bebc2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bebc2 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bebc5 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bebc7u; recomp_jump(c, 0x4bebd0u); return; }  /* 004bebc7 JE 0x4bebd0 */
    c->eip = 0x4bebc7u; recomp_jump(c, 0x4bebc9u); return;
}
__attribute__((noinline)) void fn_004bebc9(X86 *RECOMP_CTX c) {
    {   /* 004bebc9 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bebceu);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4bebc9u; recomp_jump(c, 0x4bebceu); return;
}
__attribute__((noinline)) void fn_004bebce(X86 *RECOMP_CTX c) {
    c->eip = 0x4bebceu; recomp_jump(c, 0x4bebd2u); return;  /* 004bebce JMP 0x4bebd2 */
}
__attribute__((noinline)) void fn_004bebd0(X86 *RECOMP_CTX c) {
    {   /* 004bebd0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bebd0u; recomp_jump(c, 0x4bebd2u); return;
}
__attribute__((noinline)) void fn_004bebd2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 004bebd2 MOV ECX,dword ptr [0xad76b4] */
    {   /* 004bebd8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bebd9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bebda INC ESI */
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
    {   /* 004bebdb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bebdc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bebdd CALL 0x443c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bebe2u);
        recomp_call(c, 0x443c70u);
    }
    c->eip = 0x4bebddu; recomp_jump(c, 0x4bebe2u); return;
}
__attribute__((noinline)) void fn_004bebe2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bebe2 MOV ESI,EAX */
    {   /* 004bebe4 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bebe6u; recomp_jump(c, 0x4bec48u); return; }  /* 004bebe6 JE 0x4bec48 */
    c->eip = 0x4bebe6u; recomp_jump(c, 0x4bebe8u); return;
}
__attribute__((noinline)) void fn_004bebe8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bebe8 MOV ECX,ESI */
    {   /* 004bebea CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bebefu);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bebeau; recomp_jump(c, 0x4bebefu); return;
}
__attribute__((noinline)) void fn_004bebef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bebef MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bebf2 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bebf4u; recomp_jump(c, 0x4bec0bu); return; }  /* 004bebf4 JE 0x4bec0b */
    c->eip = 0x4bebf4u; recomp_jump(c, 0x4bebf6u); return;
}
__attribute__((noinline)) void fn_004bebf6(X86 *RECOMP_CTX c) {
    {   /* 004bebf6 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bebf9u; recomp_jump(c, 0x4bec0bu); return; }  /* 004bebf9 JE 0x4bec0b */
    c->eip = 0x4bebf9u; recomp_jump(c, 0x4bebfbu); return;
}
__attribute__((noinline)) void fn_004bebfb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bebfb MOV ECX,ESI */
    {   /* 004bebfd CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bec02u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bebfdu; recomp_jump(c, 0x4bec02u); return;
}
__attribute__((noinline)) void fn_004bec02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004bec02 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 004bec06 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x4bec09u; recomp_jump(c, 0x4bec4fu); return;  /* 004bec09 JMP 0x4bec4f */
}
__attribute__((noinline)) void fn_004bec0b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bec0b MOV ECX,ESI */
    {   /* 004bec0d CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bec12u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bec0du; recomp_jump(c, 0x4bec12u); return;
}
__attribute__((noinline)) void fn_004bec12(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bec12 MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bec15 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bec17u; recomp_jump(c, 0x4bec1eu); return; }  /* 004bec17 JE 0x4bec1e */
    c->eip = 0x4bec17u; recomp_jump(c, 0x4bec19u); return;
}
__attribute__((noinline)) void fn_004bec19(X86 *RECOMP_CTX c) {
    {   /* 004bec19 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bec1cu; recomp_jump(c, 0x4bec48u); return; }  /* 004bec1c JNE 0x4bec48 */
    c->eip = 0x4bec1cu; recomp_jump(c, 0x4bec1eu); return;
}
__attribute__((noinline)) void fn_004bec1e(X86 *RECOMP_CTX c) {
    {   /* 004bec1e CMP byte ptr [ESP + 0x18],BL */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x4bec22u; recomp_jump(c, 0x4bec48u); return; }  /* 004bec22 JE 0x4bec48 */
    c->eip = 0x4bec22u; recomp_jump(c, 0x4bec24u); return;
}
__attribute__((noinline)) void fn_004bec24(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004bec24 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 004bec28 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bec2au; recomp_jump(c, 0x4bec48u); return; }  /* 004bec2a JE 0x4bec48 */
    c->eip = 0x4bec2au; recomp_jump(c, 0x4bec2cu); return;
}
__attribute__((noinline)) void fn_004bec2c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bec2c MOV ECX,ESI */
    {   /* 004bec2e CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bec33u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bec2eu; recomp_jump(c, 0x4bec33u); return;
}
__attribute__((noinline)) void fn_004bec33(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004bec33 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 004bec37 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004bec38 MOV ECX,EAX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 004bec3a MOV dword ptr [EDX + 0x4],EAX */
    {   /* 004bec3d CALL 0x4bea00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bec42u);
        recomp_call(c, 0x4bea00u);
    }
    c->eip = 0x4bec3du; recomp_jump(c, 0x4bec42u); return;
}
__attribute__((noinline)) void fn_004bec42(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x1u), (uint8_t)(0x1u));  /* 004bec42 MOV byte ptr [EDI + 0x1],0x1 */
    c->eip = 0x4bec46u; recomp_jump(c, 0x4bec4fu); return;  /* 004bec46 JMP 0x4bec4f */
}
__attribute__((noinline)) void fn_004bec48(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004bec48 MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 004bec4c MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x4bec4cu; recomp_jump(c, 0x4bec4fu); return;
}
__attribute__((noinline)) void fn_004bec4f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bec4f MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bec52 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bec54u; recomp_jump(c, 0x4bec5fu); return; }  /* 004bec54 JE 0x4bec5f */
    c->eip = 0x4bec54u; recomp_jump(c, 0x4bec56u); return;
}
__attribute__((noinline)) void fn_004bec56(X86 *RECOMP_CTX c) {
    {   /* 004bec56 CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bec5bu);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x4bec56u; recomp_jump(c, 0x4bec5bu); return;
}
__attribute__((noinline)) void fn_004bec5b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004bec5b MOV EDI,EAX */
    c->eip = 0x4bec5du; recomp_jump(c, 0x4bec61u); return;  /* 004bec5d JMP 0x4bec61 */
}
__attribute__((noinline)) void fn_004bec5f(X86 *RECOMP_CTX c) {
    {   /* 004bec5f XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bec5fu; recomp_jump(c, 0x4bec61u); return;
}
__attribute__((noinline)) void fn_004bec61(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bec61 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004bec64 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bec66u; recomp_jump(c, 0x4bec70u); return; }  /* 004bec66 JE 0x4bec70 */
    c->eip = 0x4bec66u; recomp_jump(c, 0x4bec68u); return;
}
__attribute__((noinline)) void fn_004bec68(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x9cu));  /* 004bec68 MOV ESI,dword ptr [EAX + 0x9c] */
    c->eip = 0x4bec6eu; recomp_jump(c, 0x4bec82u); return;  /* 004bec6e JMP 0x4bec82 */
}
__attribute__((noinline)) void fn_004bec70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bec70 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bec73 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bec75u; recomp_jump(c, 0x4bec80u); return; }  /* 004bec75 JE 0x4bec80 */
    c->eip = 0x4bec75u; recomp_jump(c, 0x4bec77u); return;
}
__attribute__((noinline)) void fn_004bec77(X86 *RECOMP_CTX c) {
    {   /* 004bec77 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bec7cu);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4bec77u; recomp_jump(c, 0x4bec7cu); return;
}
__attribute__((noinline)) void fn_004bec7c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bec7c MOV ESI,EAX */
    c->eip = 0x4bec7eu; recomp_jump(c, 0x4bec82u); return;  /* 004bec7e JMP 0x4bec82 */
}
__attribute__((noinline)) void fn_004bec80(X86 *RECOMP_CTX c) {
    {   /* 004bec80 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bec80u; recomp_jump(c, 0x4bec82u); return;
}
__attribute__((noinline)) void fn_004bec82(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bec82 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004bec85 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bec87u; recomp_jump(c, 0x4bec91u); return; }  /* 004bec87 JE 0x4bec91 */
    c->eip = 0x4bec87u; recomp_jump(c, 0x4bec89u); return;
}
__attribute__((noinline)) void fn_004bec89(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004bec89 MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4bec8fu; recomp_jump(c, 0x4beca1u); return;  /* 004bec8f JMP 0x4beca1 */
}
__attribute__((noinline)) void fn_004bec91(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bec91 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bec94 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bec96u; recomp_jump(c, 0x4bec9fu); return; }  /* 004bec96 JE 0x4bec9f */
    c->eip = 0x4bec96u; recomp_jump(c, 0x4bec98u); return;
}
__attribute__((noinline)) void fn_004bec98(X86 *RECOMP_CTX c) {
    {   /* 004bec98 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bec9du);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4bec98u; recomp_jump(c, 0x4bec9du); return;
}
__attribute__((noinline)) void fn_004bec9d(X86 *RECOMP_CTX c) {
    c->eip = 0x4bec9du; recomp_jump(c, 0x4beca1u); return;  /* 004bec9d JMP 0x4beca1 */
}
__attribute__((noinline)) void fn_004bec9f(X86 *RECOMP_CTX c) {
    {   /* 004bec9f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bec9fu; recomp_jump(c, 0x4beca1u); return;
}
__attribute__((noinline)) void fn_004beca1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 004beca1 MOV ECX,dword ptr [0xad76b4] */
    {   /* 004beca7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004beca8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004beca9 INC ESI */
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
    {   /* 004becaa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004becab INC EAX */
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
    {   /* 004becac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004becad CALL 0x443c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4becb2u);
        recomp_call(c, 0x443c70u);
    }
    c->eip = 0x4becadu; recomp_jump(c, 0x4becb2u); return;
}
__attribute__((noinline)) void fn_004becb2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004becb2 MOV ESI,EAX */
    {   /* 004becb4 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4becb6u; recomp_jump(c, 0x4bed18u); return; }  /* 004becb6 JE 0x4bed18 */
    c->eip = 0x4becb6u; recomp_jump(c, 0x4becb8u); return;
}
__attribute__((noinline)) void fn_004becb8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004becb8 MOV ECX,ESI */
    {   /* 004becba CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4becbfu);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4becbau; recomp_jump(c, 0x4becbfu); return;
}
__attribute__((noinline)) void fn_004becbf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004becbf MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004becc2 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4becc4u; recomp_jump(c, 0x4becdbu); return; }  /* 004becc4 JE 0x4becdb */
    c->eip = 0x4becc4u; recomp_jump(c, 0x4becc6u); return;
}
__attribute__((noinline)) void fn_004becc6(X86 *RECOMP_CTX c) {
    {   /* 004becc6 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4becc9u; recomp_jump(c, 0x4becdbu); return; }  /* 004becc9 JE 0x4becdb */
    c->eip = 0x4becc9u; recomp_jump(c, 0x4beccbu); return;
}
__attribute__((noinline)) void fn_004beccb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004beccb MOV ECX,ESI */
    {   /* 004beccd CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4becd2u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4beccdu; recomp_jump(c, 0x4becd2u); return;
}
__attribute__((noinline)) void fn_004becd2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004becd2 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 004becd6 MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x4becd9u; recomp_jump(c, 0x4bed1fu); return;  /* 004becd9 JMP 0x4bed1f */
}
__attribute__((noinline)) void fn_004becdb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004becdb MOV ECX,ESI */
    {   /* 004becdd CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bece2u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4becddu; recomp_jump(c, 0x4bece2u); return;
}
__attribute__((noinline)) void fn_004bece2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bece2 MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bece5 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bece7u; recomp_jump(c, 0x4beceeu); return; }  /* 004bece7 JE 0x4becee */
    c->eip = 0x4bece7u; recomp_jump(c, 0x4bece9u); return;
}
__attribute__((noinline)) void fn_004bece9(X86 *RECOMP_CTX c) {
    {   /* 004bece9 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bececu; recomp_jump(c, 0x4bed18u); return; }  /* 004becec JNE 0x4bed18 */
    c->eip = 0x4bececu; recomp_jump(c, 0x4beceeu); return;
}
__attribute__((noinline)) void fn_004becee(X86 *RECOMP_CTX c) {
    {   /* 004becee CMP byte ptr [ESP + 0x18],BL */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x4becf2u; recomp_jump(c, 0x4bed18u); return; }  /* 004becf2 JE 0x4bed18 */
    c->eip = 0x4becf2u; recomp_jump(c, 0x4becf4u); return;
}
__attribute__((noinline)) void fn_004becf4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004becf4 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 004becf8 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4becfau; recomp_jump(c, 0x4bed18u); return; }  /* 004becfa JE 0x4bed18 */
    c->eip = 0x4becfau; recomp_jump(c, 0x4becfcu); return;
}
__attribute__((noinline)) void fn_004becfc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004becfc MOV ECX,ESI */
    {   /* 004becfe CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bed03u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4becfeu; recomp_jump(c, 0x4bed03u); return;
}
__attribute__((noinline)) void fn_004bed03(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004bed03 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 004bed07 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004bed08 MOV ECX,EAX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 004bed0a MOV dword ptr [EDX + 0x8],EAX */
    {   /* 004bed0d CALL 0x4bea00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bed12u);
        recomp_call(c, 0x4bea00u);
    }
    c->eip = 0x4bed0du; recomp_jump(c, 0x4bed12u); return;
}
__attribute__((noinline)) void fn_004bed12(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x2u), (uint8_t)(0x1u));  /* 004bed12 MOV byte ptr [EDI + 0x2],0x1 */
    c->eip = 0x4bed16u; recomp_jump(c, 0x4bed1fu); return;  /* 004bed16 JMP 0x4bed1f */
}
__attribute__((noinline)) void fn_004bed18(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004bed18 MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[3]));  /* 004bed1c MOV dword ptr [EAX + 0x8],EBX */
    c->eip = 0x4bed1cu; recomp_jump(c, 0x4bed1fu); return;
}
__attribute__((noinline)) void fn_004bed1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bed1f MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bed22 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bed24u; recomp_jump(c, 0x4bed2fu); return; }  /* 004bed24 JE 0x4bed2f */
    c->eip = 0x4bed24u; recomp_jump(c, 0x4bed26u); return;
}
__attribute__((noinline)) void fn_004bed26(X86 *RECOMP_CTX c) {
    {   /* 004bed26 CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bed2bu);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x4bed26u; recomp_jump(c, 0x4bed2bu); return;
}
__attribute__((noinline)) void fn_004bed2b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004bed2b MOV EDI,EAX */
    c->eip = 0x4bed2du; recomp_jump(c, 0x4bed31u); return;  /* 004bed2d JMP 0x4bed31 */
}
__attribute__((noinline)) void fn_004bed2f(X86 *RECOMP_CTX c) {
    {   /* 004bed2f XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bed2fu; recomp_jump(c, 0x4bed31u); return;
}
__attribute__((noinline)) void fn_004bed31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bed31 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004bed34 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bed36u; recomp_jump(c, 0x4bed40u); return; }  /* 004bed36 JE 0x4bed40 */
    c->eip = 0x4bed36u; recomp_jump(c, 0x4bed38u); return;
}
__attribute__((noinline)) void fn_004bed38(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x9cu));  /* 004bed38 MOV ESI,dword ptr [EAX + 0x9c] */
    c->eip = 0x4bed3eu; recomp_jump(c, 0x4bed52u); return;  /* 004bed3e JMP 0x4bed52 */
}
__attribute__((noinline)) void fn_004bed40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bed40 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bed43 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bed45u; recomp_jump(c, 0x4bed50u); return; }  /* 004bed45 JE 0x4bed50 */
    c->eip = 0x4bed45u; recomp_jump(c, 0x4bed47u); return;
}
__attribute__((noinline)) void fn_004bed47(X86 *RECOMP_CTX c) {
    {   /* 004bed47 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bed4cu);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4bed47u; recomp_jump(c, 0x4bed4cu); return;
}
__attribute__((noinline)) void fn_004bed4c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bed4c MOV ESI,EAX */
    c->eip = 0x4bed4eu; recomp_jump(c, 0x4bed52u); return;  /* 004bed4e JMP 0x4bed52 */
}
__attribute__((noinline)) void fn_004bed50(X86 *RECOMP_CTX c) {
    {   /* 004bed50 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bed50u; recomp_jump(c, 0x4bed52u); return;
}
__attribute__((noinline)) void fn_004bed52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bed52 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004bed55 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bed57u; recomp_jump(c, 0x4bed61u); return; }  /* 004bed57 JE 0x4bed61 */
    c->eip = 0x4bed57u; recomp_jump(c, 0x4bed59u); return;
}
__attribute__((noinline)) void fn_004bed59(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004bed59 MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4bed5fu; recomp_jump(c, 0x4bed71u); return;  /* 004bed5f JMP 0x4bed71 */
}
__attribute__((noinline)) void fn_004bed61(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bed61 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bed64 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bed66u; recomp_jump(c, 0x4bed6fu); return; }  /* 004bed66 JE 0x4bed6f */
    c->eip = 0x4bed66u; recomp_jump(c, 0x4bed68u); return;
}
__attribute__((noinline)) void fn_004bed68(X86 *RECOMP_CTX c) {
    {   /* 004bed68 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bed6du);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4bed68u; recomp_jump(c, 0x4bed6du); return;
}
__attribute__((noinline)) void fn_004bed6d(X86 *RECOMP_CTX c) {
    c->eip = 0x4bed6du; recomp_jump(c, 0x4bed71u); return;  /* 004bed6d JMP 0x4bed71 */
}
__attribute__((noinline)) void fn_004bed6f(X86 *RECOMP_CTX c) {
    {   /* 004bed6f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bed6fu; recomp_jump(c, 0x4bed71u); return;
}
__attribute__((noinline)) void fn_004bed71(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 004bed71 MOV ECX,dword ptr [0xad76b4] */
    {   /* 004bed77 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bed78 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bed79 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bed7a DEC EAX */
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
    {   /* 004bed7b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bed7c CALL 0x443c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bed81u);
        recomp_call(c, 0x443c70u);
    }
    c->eip = 0x4bed7cu; recomp_jump(c, 0x4bed81u); return;
}
__attribute__((noinline)) void fn_004bed81(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bed81 MOV ESI,EAX */
    {   /* 004bed83 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bed85u; recomp_jump(c, 0x4bede7u); return; }  /* 004bed85 JE 0x4bede7 */
    c->eip = 0x4bed85u; recomp_jump(c, 0x4bed87u); return;
}
__attribute__((noinline)) void fn_004bed87(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bed87 MOV ECX,ESI */
    {   /* 004bed89 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bed8eu);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bed89u; recomp_jump(c, 0x4bed8eu); return;
}
__attribute__((noinline)) void fn_004bed8e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bed8e MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bed91 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bed93u; recomp_jump(c, 0x4bedaau); return; }  /* 004bed93 JE 0x4bedaa */
    c->eip = 0x4bed93u; recomp_jump(c, 0x4bed95u); return;
}
__attribute__((noinline)) void fn_004bed95(X86 *RECOMP_CTX c) {
    {   /* 004bed95 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bed98u; recomp_jump(c, 0x4bedaau); return; }  /* 004bed98 JE 0x4bedaa */
    c->eip = 0x4bed98u; recomp_jump(c, 0x4bed9au); return;
}
__attribute__((noinline)) void fn_004bed9a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bed9a MOV ECX,ESI */
    {   /* 004bed9c CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beda1u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bed9cu; recomp_jump(c, 0x4beda1u); return;
}
__attribute__((noinline)) void fn_004beda1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004beda1 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 004beda5 MOV dword ptr [ECX + 0xc],EAX */
    c->eip = 0x4beda8u; recomp_jump(c, 0x4bedeeu); return;  /* 004beda8 JMP 0x4bedee */
}
__attribute__((noinline)) void fn_004bedaa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bedaa MOV ECX,ESI */
    {   /* 004bedac CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bedb1u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bedacu; recomp_jump(c, 0x4bedb1u); return;
}
__attribute__((noinline)) void fn_004bedb1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bedb1 MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bedb4 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bedb6u; recomp_jump(c, 0x4bedbdu); return; }  /* 004bedb6 JE 0x4bedbd */
    c->eip = 0x4bedb6u; recomp_jump(c, 0x4bedb8u); return;
}
__attribute__((noinline)) void fn_004bedb8(X86 *RECOMP_CTX c) {
    {   /* 004bedb8 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bedbbu; recomp_jump(c, 0x4bede7u); return; }  /* 004bedbb JNE 0x4bede7 */
    c->eip = 0x4bedbbu; recomp_jump(c, 0x4bedbdu); return;
}
__attribute__((noinline)) void fn_004bedbd(X86 *RECOMP_CTX c) {
    {   /* 004bedbd CMP byte ptr [ESP + 0x18],BL */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x4bedc1u; recomp_jump(c, 0x4bede7u); return; }  /* 004bedc1 JE 0x4bede7 */
    c->eip = 0x4bedc1u; recomp_jump(c, 0x4bedc3u); return;
}
__attribute__((noinline)) void fn_004bedc3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004bedc3 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 004bedc7 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bedc9u; recomp_jump(c, 0x4bede7u); return; }  /* 004bedc9 JE 0x4bede7 */
    c->eip = 0x4bedc9u; recomp_jump(c, 0x4bedcbu); return;
}
__attribute__((noinline)) void fn_004bedcb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bedcb MOV ECX,ESI */
    {   /* 004bedcd CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bedd2u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bedcdu; recomp_jump(c, 0x4bedd2u); return;
}
__attribute__((noinline)) void fn_004bedd2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004bedd2 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 004bedd6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004bedd7 MOV ECX,EAX */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[0]));  /* 004bedd9 MOV dword ptr [EDX + 0xc],EAX */
    {   /* 004beddc CALL 0x4bea00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bede1u);
        recomp_call(c, 0x4bea00u);
    }
    c->eip = 0x4beddcu; recomp_jump(c, 0x4bede1u); return;
}
__attribute__((noinline)) void fn_004bede1(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x3u), (uint8_t)(0x1u));  /* 004bede1 MOV byte ptr [EDI + 0x3],0x1 */
    c->eip = 0x4bede5u; recomp_jump(c, 0x4bedeeu); return;  /* 004bede5 JMP 0x4bedee */
}
__attribute__((noinline)) void fn_004bede7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004bede7 MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[3]));  /* 004bedeb MOV dword ptr [EAX + 0xc],EBX */
    c->eip = 0x4bedebu; recomp_jump(c, 0x4bedeeu); return;
}
__attribute__((noinline)) void fn_004bedee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bedee MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bedf1 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bedf3u; recomp_jump(c, 0x4bedfeu); return; }  /* 004bedf3 JE 0x4bedfe */
    c->eip = 0x4bedf3u; recomp_jump(c, 0x4bedf5u); return;
}
__attribute__((noinline)) void fn_004bedf5(X86 *RECOMP_CTX c) {
    {   /* 004bedf5 CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bedfau);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x4bedf5u; recomp_jump(c, 0x4bedfau); return;
}
__attribute__((noinline)) void fn_004bedfa(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004bedfa MOV EDI,EAX */
    c->eip = 0x4bedfcu; recomp_jump(c, 0x4bee00u); return;  /* 004bedfc JMP 0x4bee00 */
}
__attribute__((noinline)) void fn_004bedfe(X86 *RECOMP_CTX c) {
    {   /* 004bedfe XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bedfeu; recomp_jump(c, 0x4bee00u); return;
}
__attribute__((noinline)) void fn_004bee00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bee00 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004bee03 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bee05u; recomp_jump(c, 0x4bee0fu); return; }  /* 004bee05 JE 0x4bee0f */
    c->eip = 0x4bee05u; recomp_jump(c, 0x4bee07u); return;
}
__attribute__((noinline)) void fn_004bee07(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x9cu));  /* 004bee07 MOV ESI,dword ptr [EAX + 0x9c] */
    c->eip = 0x4bee0du; recomp_jump(c, 0x4bee21u); return;  /* 004bee0d JMP 0x4bee21 */
}
__attribute__((noinline)) void fn_004bee0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bee0f MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bee12 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bee14u; recomp_jump(c, 0x4bee1fu); return; }  /* 004bee14 JE 0x4bee1f */
    c->eip = 0x4bee14u; recomp_jump(c, 0x4bee16u); return;
}
__attribute__((noinline)) void fn_004bee16(X86 *RECOMP_CTX c) {
    {   /* 004bee16 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bee1bu);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4bee16u; recomp_jump(c, 0x4bee1bu); return;
}
__attribute__((noinline)) void fn_004bee1b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bee1b MOV ESI,EAX */
    c->eip = 0x4bee1du; recomp_jump(c, 0x4bee21u); return;  /* 004bee1d JMP 0x4bee21 */
}
__attribute__((noinline)) void fn_004bee1f(X86 *RECOMP_CTX c) {
    {   /* 004bee1f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bee1fu; recomp_jump(c, 0x4bee21u); return;
}
__attribute__((noinline)) void fn_004bee21(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bee21 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004bee24 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bee26u; recomp_jump(c, 0x4bee30u); return; }  /* 004bee26 JE 0x4bee30 */
    c->eip = 0x4bee26u; recomp_jump(c, 0x4bee28u); return;
}
__attribute__((noinline)) void fn_004bee28(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004bee28 MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4bee2eu; recomp_jump(c, 0x4bee40u); return;  /* 004bee2e JMP 0x4bee40 */
}
__attribute__((noinline)) void fn_004bee30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bee30 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bee33 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bee35u; recomp_jump(c, 0x4bee3eu); return; }  /* 004bee35 JE 0x4bee3e */
    c->eip = 0x4bee35u; recomp_jump(c, 0x4bee37u); return;
}
__attribute__((noinline)) void fn_004bee37(X86 *RECOMP_CTX c) {
    {   /* 004bee37 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bee3cu);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4bee37u; recomp_jump(c, 0x4bee3cu); return;
}
__attribute__((noinline)) void fn_004bee3c(X86 *RECOMP_CTX c) {
    c->eip = 0x4bee3cu; recomp_jump(c, 0x4bee40u); return;  /* 004bee3c JMP 0x4bee40 */
}
__attribute__((noinline)) void fn_004bee3e(X86 *RECOMP_CTX c) {
    {   /* 004bee3e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bee3eu; recomp_jump(c, 0x4bee40u); return;
}
__attribute__((noinline)) void fn_004bee40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 004bee40 MOV ECX,dword ptr [0xad76b4] */
    {   /* 004bee46 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bee47 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bee48 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bee49 INC EAX */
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
    {   /* 004bee4a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bee4b CALL 0x443c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bee50u);
        recomp_call(c, 0x443c70u);
    }
    c->eip = 0x4bee4bu; recomp_jump(c, 0x4bee50u); return;
}
__attribute__((noinline)) void fn_004bee50(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bee50 MOV ESI,EAX */
    {   /* 004bee52 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bee54u; recomp_jump(c, 0x4beeb6u); return; }  /* 004bee54 JE 0x4beeb6 */
    c->eip = 0x4bee54u; recomp_jump(c, 0x4bee56u); return;
}
__attribute__((noinline)) void fn_004bee56(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bee56 MOV ECX,ESI */
    {   /* 004bee58 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bee5du);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bee58u; recomp_jump(c, 0x4bee5du); return;
}
__attribute__((noinline)) void fn_004bee5d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bee5d MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bee60 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bee62u; recomp_jump(c, 0x4bee79u); return; }  /* 004bee62 JE 0x4bee79 */
    c->eip = 0x4bee62u; recomp_jump(c, 0x4bee64u); return;
}
__attribute__((noinline)) void fn_004bee64(X86 *RECOMP_CTX c) {
    {   /* 004bee64 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bee67u; recomp_jump(c, 0x4bee79u); return; }  /* 004bee67 JE 0x4bee79 */
    c->eip = 0x4bee67u; recomp_jump(c, 0x4bee69u); return;
}
__attribute__((noinline)) void fn_004bee69(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bee69 MOV ECX,ESI */
    {   /* 004bee6b CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bee70u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bee6bu; recomp_jump(c, 0x4bee70u); return;
}
__attribute__((noinline)) void fn_004bee70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004bee70 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[0]));  /* 004bee74 MOV dword ptr [ECX + 0x10],EAX */
    c->eip = 0x4bee77u; recomp_jump(c, 0x4beebdu); return;  /* 004bee77 JMP 0x4beebd */
}
__attribute__((noinline)) void fn_004bee79(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bee79 MOV ECX,ESI */
    {   /* 004bee7b CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bee80u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bee7bu; recomp_jump(c, 0x4bee80u); return;
}
__attribute__((noinline)) void fn_004bee80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bee80 MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bee83 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bee85u; recomp_jump(c, 0x4bee8cu); return; }  /* 004bee85 JE 0x4bee8c */
    c->eip = 0x4bee85u; recomp_jump(c, 0x4bee87u); return;
}
__attribute__((noinline)) void fn_004bee87(X86 *RECOMP_CTX c) {
    {   /* 004bee87 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bee8au; recomp_jump(c, 0x4beeb6u); return; }  /* 004bee8a JNE 0x4beeb6 */
    c->eip = 0x4bee8au; recomp_jump(c, 0x4bee8cu); return;
}
__attribute__((noinline)) void fn_004bee8c(X86 *RECOMP_CTX c) {
    {   /* 004bee8c CMP byte ptr [ESP + 0x18],BL */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x4bee90u; recomp_jump(c, 0x4beeb6u); return; }  /* 004bee90 JE 0x4beeb6 */
    c->eip = 0x4bee90u; recomp_jump(c, 0x4bee92u); return;
}
__attribute__((noinline)) void fn_004bee92(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004bee92 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 004bee96 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bee98u; recomp_jump(c, 0x4beeb6u); return; }  /* 004bee98 JE 0x4beeb6 */
    c->eip = 0x4bee98u; recomp_jump(c, 0x4bee9au); return;
}
__attribute__((noinline)) void fn_004bee9a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bee9a MOV ECX,ESI */
    {   /* 004bee9c CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beea1u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bee9cu; recomp_jump(c, 0x4beea1u); return;
}
__attribute__((noinline)) void fn_004beea1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004beea1 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 004beea5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004beea6 MOV ECX,EAX */
    wr32((c->r[2] + 0x10u), (uint32_t)(c->r[0]));  /* 004beea8 MOV dword ptr [EDX + 0x10],EAX */
    {   /* 004beeab CALL 0x4bea00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beeb0u);
        recomp_call(c, 0x4bea00u);
    }
    c->eip = 0x4beeabu; recomp_jump(c, 0x4beeb0u); return;
}
__attribute__((noinline)) void fn_004beeb0(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x4u), (uint8_t)(0x1u));  /* 004beeb0 MOV byte ptr [EDI + 0x4],0x1 */
    c->eip = 0x4beeb4u; recomp_jump(c, 0x4beebdu); return;  /* 004beeb4 JMP 0x4beebd */
}
__attribute__((noinline)) void fn_004beeb6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004beeb6 MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[3]));  /* 004beeba MOV dword ptr [EAX + 0x10],EBX */
    c->eip = 0x4beebau; recomp_jump(c, 0x4beebdu); return;
}
__attribute__((noinline)) void fn_004beebd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004beebd MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004beec0 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4beec2u; recomp_jump(c, 0x4beecdu); return; }  /* 004beec2 JE 0x4beecd */
    c->eip = 0x4beec2u; recomp_jump(c, 0x4beec4u); return;
}
__attribute__((noinline)) void fn_004beec4(X86 *RECOMP_CTX c) {
    {   /* 004beec4 CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beec9u);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x4beec4u; recomp_jump(c, 0x4beec9u); return;
}
__attribute__((noinline)) void fn_004beec9(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004beec9 MOV EDI,EAX */
    c->eip = 0x4beecbu; recomp_jump(c, 0x4beecfu); return;  /* 004beecb JMP 0x4beecf */
}
__attribute__((noinline)) void fn_004beecd(X86 *RECOMP_CTX c) {
    {   /* 004beecd XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4beecdu; recomp_jump(c, 0x4beecfu); return;
}
__attribute__((noinline)) void fn_004beecf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004beecf MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004beed2 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4beed4u; recomp_jump(c, 0x4beedeu); return; }  /* 004beed4 JE 0x4beede */
    c->eip = 0x4beed4u; recomp_jump(c, 0x4beed6u); return;
}
__attribute__((noinline)) void fn_004beed6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x9cu));  /* 004beed6 MOV ESI,dword ptr [EAX + 0x9c] */
    c->eip = 0x4beedcu; recomp_jump(c, 0x4beef0u); return;  /* 004beedc JMP 0x4beef0 */
}
__attribute__((noinline)) void fn_004beede(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004beede MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004beee1 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4beee3u; recomp_jump(c, 0x4beeeeu); return; }  /* 004beee3 JE 0x4beeee */
    c->eip = 0x4beee3u; recomp_jump(c, 0x4beee5u); return;
}
__attribute__((noinline)) void fn_004beee5(X86 *RECOMP_CTX c) {
    {   /* 004beee5 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beeeau);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4beee5u; recomp_jump(c, 0x4beeeau); return;
}
__attribute__((noinline)) void fn_004beeea(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004beeea MOV ESI,EAX */
    c->eip = 0x4beeecu; recomp_jump(c, 0x4beef0u); return;  /* 004beeec JMP 0x4beef0 */
}
__attribute__((noinline)) void fn_004beeee(X86 *RECOMP_CTX c) {
    {   /* 004beeee XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4beeeeu; recomp_jump(c, 0x4beef0u); return;
}
__attribute__((noinline)) void fn_004beef0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004beef0 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004beef3 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4beef5u; recomp_jump(c, 0x4beeffu); return; }  /* 004beef5 JE 0x4beeff */
    c->eip = 0x4beef5u; recomp_jump(c, 0x4beef7u); return;
}
__attribute__((noinline)) void fn_004beef7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004beef7 MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4beefdu; recomp_jump(c, 0x4bef0fu); return;  /* 004beefd JMP 0x4bef0f */
}
__attribute__((noinline)) void fn_004beeff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004beeff MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bef02 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bef04u; recomp_jump(c, 0x4bef0du); return; }  /* 004bef04 JE 0x4bef0d */
    c->eip = 0x4bef04u; recomp_jump(c, 0x4bef06u); return;
}
__attribute__((noinline)) void fn_004bef06(X86 *RECOMP_CTX c) {
    {   /* 004bef06 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bef0bu);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4bef06u; recomp_jump(c, 0x4bef0bu); return;
}
__attribute__((noinline)) void fn_004bef0b(X86 *RECOMP_CTX c) {
    c->eip = 0x4bef0bu; recomp_jump(c, 0x4bef0fu); return;  /* 004bef0b JMP 0x4bef0f */
}
__attribute__((noinline)) void fn_004bef0d(X86 *RECOMP_CTX c) {
    {   /* 004bef0d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bef0du; recomp_jump(c, 0x4bef0fu); return;
}
__attribute__((noinline)) void fn_004bef0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 004bef0f MOV ECX,dword ptr [0xad76b4] */
    {   /* 004bef15 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bef16 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bef17 DEC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bef18 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bef19 DEC EAX */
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
    {   /* 004bef1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bef1b CALL 0x443c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bef20u);
        recomp_call(c, 0x443c70u);
    }
    c->eip = 0x4bef1bu; recomp_jump(c, 0x4bef20u); return;
}
__attribute__((noinline)) void fn_004bef20(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bef20 MOV ESI,EAX */
    {   /* 004bef22 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bef24u; recomp_jump(c, 0x4bef86u); return; }  /* 004bef24 JE 0x4bef86 */
    c->eip = 0x4bef24u; recomp_jump(c, 0x4bef26u); return;
}
__attribute__((noinline)) void fn_004bef26(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bef26 MOV ECX,ESI */
    {   /* 004bef28 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bef2du);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bef28u; recomp_jump(c, 0x4bef2du); return;
}
__attribute__((noinline)) void fn_004bef2d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bef2d MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bef30 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bef32u; recomp_jump(c, 0x4bef49u); return; }  /* 004bef32 JE 0x4bef49 */
    c->eip = 0x4bef32u; recomp_jump(c, 0x4bef34u); return;
}
__attribute__((noinline)) void fn_004bef34(X86 *RECOMP_CTX c) {
    {   /* 004bef34 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bef37u; recomp_jump(c, 0x4bef49u); return; }  /* 004bef37 JE 0x4bef49 */
    c->eip = 0x4bef37u; recomp_jump(c, 0x4bef39u); return;
}
__attribute__((noinline)) void fn_004bef39(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bef39 MOV ECX,ESI */
    {   /* 004bef3b CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bef40u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bef3bu; recomp_jump(c, 0x4bef40u); return;
}
__attribute__((noinline)) void fn_004bef40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004bef40 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[0]));  /* 004bef44 MOV dword ptr [ECX + 0x14],EAX */
    c->eip = 0x4bef47u; recomp_jump(c, 0x4bef8du); return;  /* 004bef47 JMP 0x4bef8d */
}
__attribute__((noinline)) void fn_004bef49(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bef49 MOV ECX,ESI */
    {   /* 004bef4b CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bef50u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bef4bu; recomp_jump(c, 0x4bef50u); return;
}
__attribute__((noinline)) void fn_004bef50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bef50 MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bef53 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bef55u; recomp_jump(c, 0x4bef5cu); return; }  /* 004bef55 JE 0x4bef5c */
    c->eip = 0x4bef55u; recomp_jump(c, 0x4bef57u); return;
}
__attribute__((noinline)) void fn_004bef57(X86 *RECOMP_CTX c) {
    {   /* 004bef57 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bef5au; recomp_jump(c, 0x4bef86u); return; }  /* 004bef5a JNE 0x4bef86 */
    c->eip = 0x4bef5au; recomp_jump(c, 0x4bef5cu); return;
}
__attribute__((noinline)) void fn_004bef5c(X86 *RECOMP_CTX c) {
    {   /* 004bef5c CMP byte ptr [ESP + 0x18],BL */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x4bef60u; recomp_jump(c, 0x4bef86u); return; }  /* 004bef60 JE 0x4bef86 */
    c->eip = 0x4bef60u; recomp_jump(c, 0x4bef62u); return;
}
__attribute__((noinline)) void fn_004bef62(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004bef62 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 004bef66 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bef68u; recomp_jump(c, 0x4bef86u); return; }  /* 004bef68 JE 0x4bef86 */
    c->eip = 0x4bef68u; recomp_jump(c, 0x4bef6au); return;
}
__attribute__((noinline)) void fn_004bef6a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bef6a MOV ECX,ESI */
    {   /* 004bef6c CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bef71u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bef6cu; recomp_jump(c, 0x4bef71u); return;
}
__attribute__((noinline)) void fn_004bef71(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004bef71 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 004bef75 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004bef76 MOV ECX,EAX */
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[0]));  /* 004bef78 MOV dword ptr [EDX + 0x14],EAX */
    {   /* 004bef7b CALL 0x4bea00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bef80u);
        recomp_call(c, 0x4bea00u);
    }
    c->eip = 0x4bef7bu; recomp_jump(c, 0x4bef80u); return;
}
__attribute__((noinline)) void fn_004bef80(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x5u), (uint8_t)(0x1u));  /* 004bef80 MOV byte ptr [EDI + 0x5],0x1 */
    c->eip = 0x4bef84u; recomp_jump(c, 0x4bef8du); return;  /* 004bef84 JMP 0x4bef8d */
}
__attribute__((noinline)) void fn_004bef86(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004bef86 MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[3]));  /* 004bef8a MOV dword ptr [EAX + 0x14],EBX */
    c->eip = 0x4bef8au; recomp_jump(c, 0x4bef8du); return;
}
__attribute__((noinline)) void fn_004bef8d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bef8d MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bef90 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bef92u; recomp_jump(c, 0x4bef9du); return; }  /* 004bef92 JE 0x4bef9d */
    c->eip = 0x4bef92u; recomp_jump(c, 0x4bef94u); return;
}
__attribute__((noinline)) void fn_004bef94(X86 *RECOMP_CTX c) {
    {   /* 004bef94 CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bef99u);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x4bef94u; recomp_jump(c, 0x4bef99u); return;
}
__attribute__((noinline)) void fn_004bef99(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004bef99 MOV EDI,EAX */
    c->eip = 0x4bef9bu; recomp_jump(c, 0x4bef9fu); return;  /* 004bef9b JMP 0x4bef9f */
}
__attribute__((noinline)) void fn_004bef9d(X86 *RECOMP_CTX c) {
    {   /* 004bef9d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bef9du; recomp_jump(c, 0x4bef9fu); return;
}
__attribute__((noinline)) void fn_004bef9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bef9f MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004befa2 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4befa4u; recomp_jump(c, 0x4befaeu); return; }  /* 004befa4 JE 0x4befae */
    c->eip = 0x4befa4u; recomp_jump(c, 0x4befa6u); return;
}
__attribute__((noinline)) void fn_004befa6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x9cu));  /* 004befa6 MOV ESI,dword ptr [EAX + 0x9c] */
    c->eip = 0x4befacu; recomp_jump(c, 0x4befc0u); return;  /* 004befac JMP 0x4befc0 */
}
__attribute__((noinline)) void fn_004befae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004befae MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004befb1 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4befb3u; recomp_jump(c, 0x4befbeu); return; }  /* 004befb3 JE 0x4befbe */
    c->eip = 0x4befb3u; recomp_jump(c, 0x4befb5u); return;
}
__attribute__((noinline)) void fn_004befb5(X86 *RECOMP_CTX c) {
    {   /* 004befb5 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4befbau);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4befb5u; recomp_jump(c, 0x4befbau); return;
}
__attribute__((noinline)) void fn_004befba(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004befba MOV ESI,EAX */
    c->eip = 0x4befbcu; recomp_jump(c, 0x4befc0u); return;  /* 004befbc JMP 0x4befc0 */
}
__attribute__((noinline)) void fn_004befbe(X86 *RECOMP_CTX c) {
    {   /* 004befbe XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4befbeu; recomp_jump(c, 0x4befc0u); return;
}
__attribute__((noinline)) void fn_004befc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004befc0 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004befc3 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4befc5u; recomp_jump(c, 0x4befcfu); return; }  /* 004befc5 JE 0x4befcf */
    c->eip = 0x4befc5u; recomp_jump(c, 0x4befc7u); return;
}
__attribute__((noinline)) void fn_004befc7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004befc7 MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4befcdu; recomp_jump(c, 0x4befdfu); return;  /* 004befcd JMP 0x4befdf */
}
__attribute__((noinline)) void fn_004befcf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004befcf MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004befd2 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4befd4u; recomp_jump(c, 0x4befddu); return; }  /* 004befd4 JE 0x4befdd */
    c->eip = 0x4befd4u; recomp_jump(c, 0x4befd6u); return;
}
__attribute__((noinline)) void fn_004befd6(X86 *RECOMP_CTX c) {
    {   /* 004befd6 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4befdbu);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4befd6u; recomp_jump(c, 0x4befdbu); return;
}
__attribute__((noinline)) void fn_004befdb(X86 *RECOMP_CTX c) {
    c->eip = 0x4befdbu; recomp_jump(c, 0x4befdfu); return;  /* 004befdb JMP 0x4befdf */
}
__attribute__((noinline)) void fn_004befdd(X86 *RECOMP_CTX c) {
    {   /* 004befdd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4befddu; recomp_jump(c, 0x4befdfu); return;
}
__attribute__((noinline)) void fn_004befdf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 004befdf MOV ECX,dword ptr [0xad76b4] */
    {   /* 004befe5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004befe6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004befe7 DEC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004befe8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004befe9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004befea CALL 0x443c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4befefu);
        recomp_call(c, 0x443c70u);
    }
    c->eip = 0x4befeau; recomp_jump(c, 0x4befefu); return;
}
__attribute__((noinline)) void fn_004befef(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004befef MOV ESI,EAX */
    {   /* 004beff1 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4beff3u; recomp_jump(c, 0x4bf055u); return; }  /* 004beff3 JE 0x4bf055 */
    c->eip = 0x4beff3u; recomp_jump(c, 0x4beff5u); return;
}
__attribute__((noinline)) void fn_004beff5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004beff5 MOV ECX,ESI */
    {   /* 004beff7 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4beffcu);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4beff7u; recomp_jump(c, 0x4beffcu); return;
}
__attribute__((noinline)) void fn_004beffc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004beffc MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004befff CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bf001u; recomp_jump(c, 0x4bf018u); return; }  /* 004bf001 JE 0x4bf018 */
    c->eip = 0x4bf001u; recomp_jump(c, 0x4bf003u); return;
}
__attribute__((noinline)) void fn_004bf003(X86 *RECOMP_CTX c) {
    {   /* 004bf003 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf006u; recomp_jump(c, 0x4bf018u); return; }  /* 004bf006 JE 0x4bf018 */
    c->eip = 0x4bf006u; recomp_jump(c, 0x4bf008u); return;
}
__attribute__((noinline)) void fn_004bf008(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bf008 MOV ECX,ESI */
    {   /* 004bf00a CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf00fu);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bf00au; recomp_jump(c, 0x4bf00fu); return;
}
__attribute__((noinline)) void fn_004bf00f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004bf00f MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x18u), (uint32_t)(c->r[0]));  /* 004bf013 MOV dword ptr [ECX + 0x18],EAX */
    c->eip = 0x4bf016u; recomp_jump(c, 0x4bf05cu); return;  /* 004bf016 JMP 0x4bf05c */
}
__attribute__((noinline)) void fn_004bf018(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bf018 MOV ECX,ESI */
    {   /* 004bf01a CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf01fu);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bf01au; recomp_jump(c, 0x4bf01fu); return;
}
__attribute__((noinline)) void fn_004bf01f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bf01f MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bf022 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bf024u; recomp_jump(c, 0x4bf02bu); return; }  /* 004bf024 JE 0x4bf02b */
    c->eip = 0x4bf024u; recomp_jump(c, 0x4bf026u); return;
}
__attribute__((noinline)) void fn_004bf026(X86 *RECOMP_CTX c) {
    {   /* 004bf026 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf029u; recomp_jump(c, 0x4bf055u); return; }  /* 004bf029 JNE 0x4bf055 */
    c->eip = 0x4bf029u; recomp_jump(c, 0x4bf02bu); return;
}
__attribute__((noinline)) void fn_004bf02b(X86 *RECOMP_CTX c) {
    {   /* 004bf02b CMP byte ptr [ESP + 0x18],BL */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x4bf02fu; recomp_jump(c, 0x4bf055u); return; }  /* 004bf02f JE 0x4bf055 */
    c->eip = 0x4bf02fu; recomp_jump(c, 0x4bf031u); return;
}
__attribute__((noinline)) void fn_004bf031(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004bf031 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 004bf035 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bf037u; recomp_jump(c, 0x4bf055u); return; }  /* 004bf037 JE 0x4bf055 */
    c->eip = 0x4bf037u; recomp_jump(c, 0x4bf039u); return;
}
__attribute__((noinline)) void fn_004bf039(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bf039 MOV ECX,ESI */
    {   /* 004bf03b CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf040u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bf03bu; recomp_jump(c, 0x4bf040u); return;
}
__attribute__((noinline)) void fn_004bf040(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004bf040 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 004bf044 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004bf045 MOV ECX,EAX */
    wr32((c->r[2] + 0x18u), (uint32_t)(c->r[0]));  /* 004bf047 MOV dword ptr [EDX + 0x18],EAX */
    {   /* 004bf04a CALL 0x4bea00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf04fu);
        recomp_call(c, 0x4bea00u);
    }
    c->eip = 0x4bf04au; recomp_jump(c, 0x4bf04fu); return;
}
__attribute__((noinline)) void fn_004bf04f(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x6u), (uint8_t)(0x1u));  /* 004bf04f MOV byte ptr [EDI + 0x6],0x1 */
    c->eip = 0x4bf053u; recomp_jump(c, 0x4bf05cu); return;  /* 004bf053 JMP 0x4bf05c */
}
__attribute__((noinline)) void fn_004bf055(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004bf055 MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[3]));  /* 004bf059 MOV dword ptr [EAX + 0x18],EBX */
    c->eip = 0x4bf059u; recomp_jump(c, 0x4bf05cu); return;
}
__attribute__((noinline)) void fn_004bf05c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bf05c MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bf05f CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf061u; recomp_jump(c, 0x4bf06cu); return; }  /* 004bf061 JE 0x4bf06c */
    c->eip = 0x4bf061u; recomp_jump(c, 0x4bf063u); return;
}
__attribute__((noinline)) void fn_004bf063(X86 *RECOMP_CTX c) {
    {   /* 004bf063 CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf068u);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x4bf063u; recomp_jump(c, 0x4bf068u); return;
}
__attribute__((noinline)) void fn_004bf068(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004bf068 MOV EDI,EAX */
    c->eip = 0x4bf06au; recomp_jump(c, 0x4bf06eu); return;  /* 004bf06a JMP 0x4bf06e */
}
__attribute__((noinline)) void fn_004bf06c(X86 *RECOMP_CTX c) {
    {   /* 004bf06c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf06cu; recomp_jump(c, 0x4bf06eu); return;
}
__attribute__((noinline)) void fn_004bf06e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bf06e MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004bf071 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bf073u; recomp_jump(c, 0x4bf07du); return; }  /* 004bf073 JE 0x4bf07d */
    c->eip = 0x4bf073u; recomp_jump(c, 0x4bf075u); return;
}
__attribute__((noinline)) void fn_004bf075(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x9cu));  /* 004bf075 MOV ESI,dword ptr [EAX + 0x9c] */
    c->eip = 0x4bf07bu; recomp_jump(c, 0x4bf08fu); return;  /* 004bf07b JMP 0x4bf08f */
}
__attribute__((noinline)) void fn_004bf07d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bf07d MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bf080 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf082u; recomp_jump(c, 0x4bf08du); return; }  /* 004bf082 JE 0x4bf08d */
    c->eip = 0x4bf082u; recomp_jump(c, 0x4bf084u); return;
}
__attribute__((noinline)) void fn_004bf084(X86 *RECOMP_CTX c) {
    {   /* 004bf084 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf089u);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4bf084u; recomp_jump(c, 0x4bf089u); return;
}
__attribute__((noinline)) void fn_004bf089(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bf089 MOV ESI,EAX */
    c->eip = 0x4bf08bu; recomp_jump(c, 0x4bf08fu); return;  /* 004bf08b JMP 0x4bf08f */
}
__attribute__((noinline)) void fn_004bf08d(X86 *RECOMP_CTX c) {
    {   /* 004bf08d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf08du; recomp_jump(c, 0x4bf08fu); return;
}
__attribute__((noinline)) void fn_004bf08f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bf08f MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 004bf092 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bf094u; recomp_jump(c, 0x4bf09eu); return; }  /* 004bf094 JE 0x4bf09e */
    c->eip = 0x4bf094u; recomp_jump(c, 0x4bf096u); return;
}
__attribute__((noinline)) void fn_004bf096(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004bf096 MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4bf09cu; recomp_jump(c, 0x4bf0aeu); return;  /* 004bf09c JMP 0x4bf0ae */
}
__attribute__((noinline)) void fn_004bf09e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bf09e MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 004bf0a1 CMP ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf0a3u; recomp_jump(c, 0x4bf0acu); return; }  /* 004bf0a3 JE 0x4bf0ac */
    c->eip = 0x4bf0a3u; recomp_jump(c, 0x4bf0a5u); return;
}
__attribute__((noinline)) void fn_004bf0a5(X86 *RECOMP_CTX c) {
    {   /* 004bf0a5 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf0aau);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4bf0a5u; recomp_jump(c, 0x4bf0aau); return;
}
__attribute__((noinline)) void fn_004bf0aa(X86 *RECOMP_CTX c) {
    c->eip = 0x4bf0aau; recomp_jump(c, 0x4bf0aeu); return;  /* 004bf0aa JMP 0x4bf0ae */
}
__attribute__((noinline)) void fn_004bf0ac(X86 *RECOMP_CTX c) {
    {   /* 004bf0ac XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf0acu; recomp_jump(c, 0x4bf0aeu); return;
}
__attribute__((noinline)) void fn_004bf0ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 004bf0ae MOV ECX,dword ptr [0xad76b4] */
    {   /* 004bf0b4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf0b5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf0b6 DEC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf0b7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf0b8 INC EAX */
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
    {   /* 004bf0b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf0ba CALL 0x443c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf0bfu);
        recomp_call(c, 0x443c70u);
    }
    c->eip = 0x4bf0bau; recomp_jump(c, 0x4bf0bfu); return;
}
__attribute__((noinline)) void fn_004bf0bf(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bf0bf MOV ESI,EAX */
    {   /* 004bf0c1 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bf0c3u; recomp_jump(c, 0x4bf12fu); return; }  /* 004bf0c3 JE 0x4bf12f */
    c->eip = 0x4bf0c3u; recomp_jump(c, 0x4bf0c5u); return;
}
__attribute__((noinline)) void fn_004bf0c5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bf0c5 MOV ECX,ESI */
    {   /* 004bf0c7 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf0ccu);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bf0c7u; recomp_jump(c, 0x4bf0ccu); return;
}
__attribute__((noinline)) void fn_004bf0cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bf0cc MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bf0cf CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bf0d1u; recomp_jump(c, 0x4bf0edu); return; }  /* 004bf0d1 JE 0x4bf0ed */
    c->eip = 0x4bf0d1u; recomp_jump(c, 0x4bf0d3u); return;
}
__attribute__((noinline)) void fn_004bf0d3(X86 *RECOMP_CTX c) {
    {   /* 004bf0d3 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf0d6u; recomp_jump(c, 0x4bf0edu); return; }  /* 004bf0d6 JE 0x4bf0ed */
    c->eip = 0x4bf0d6u; recomp_jump(c, 0x4bf0d8u); return;
}
__attribute__((noinline)) void fn_004bf0d8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bf0d8 MOV ECX,ESI */
    {   /* 004bf0da CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf0dfu);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bf0dau; recomp_jump(c, 0x4bf0dfu); return;
}
__attribute__((noinline)) void fn_004bf0df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004bf0df MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 004bf0e3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004bf0e4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bf0e5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 004bf0e6 MOV dword ptr [ECX + 0x1c],EAX */
    {   /* 004bf0e9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 004bf0ea RET 0xc */
}
__attribute__((noinline)) void fn_004bf0ed(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bf0ed MOV ECX,ESI */
    {   /* 004bf0ef CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf0f4u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bf0efu; recomp_jump(c, 0x4bf0f4u); return;
}
__attribute__((noinline)) void fn_004bf0f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 004bf0f4 MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 004bf0f7 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bf0f9u; recomp_jump(c, 0x4bf100u); return; }  /* 004bf0f9 JE 0x4bf100 */
    c->eip = 0x4bf0f9u; recomp_jump(c, 0x4bf0fbu); return;
}
__attribute__((noinline)) void fn_004bf0fb(X86 *RECOMP_CTX c) {
    {   /* 004bf0fb CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf0feu; recomp_jump(c, 0x4bf12fu); return; }  /* 004bf0fe JNE 0x4bf12f */
    c->eip = 0x4bf0feu; recomp_jump(c, 0x4bf100u); return;
}
__attribute__((noinline)) void fn_004bf100(X86 *RECOMP_CTX c) {
    {   /* 004bf100 CMP byte ptr [ESP + 0x18],BL */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x4bf104u; recomp_jump(c, 0x4bf12fu); return; }  /* 004bf104 JE 0x4bf12f */
    c->eip = 0x4bf104u; recomp_jump(c, 0x4bf106u); return;
}
__attribute__((noinline)) void fn_004bf106(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004bf106 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 004bf10a CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4bf10cu; recomp_jump(c, 0x4bf12fu); return; }  /* 004bf10c JE 0x4bf12f */
    c->eip = 0x4bf10cu; recomp_jump(c, 0x4bf10eu); return;
}
__attribute__((noinline)) void fn_004bf10e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bf10e MOV ECX,ESI */
    {   /* 004bf110 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf115u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4bf110u; recomp_jump(c, 0x4bf115u); return;
}
__attribute__((noinline)) void fn_004bf115(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004bf115 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 004bf119 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004bf11a MOV ECX,EAX */
    wr32((c->r[2] + 0x1cu), (uint32_t)(c->r[0]));  /* 004bf11c MOV dword ptr [EDX + 0x1c],EAX */
    {   /* 004bf11f CALL 0x4bea00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf124u);
        recomp_call(c, 0x4bea00u);
    }
    c->eip = 0x4bf11fu; recomp_jump(c, 0x4bf124u); return;
}
__attribute__((noinline)) void fn_004bf124(X86 *RECOMP_CTX c) {
    {   /* 004bf124 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[7] + 0x7u), (uint8_t)(0x1u));  /* 004bf125 MOV byte ptr [EDI + 0x7],0x1 */
    {   /* 004bf129 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bf12a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004bf12b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 004bf12c RET 0xc */
}
__attribute__((noinline)) void fn_004bf12f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004bf12f MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004bf133 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[3]));  /* 004bf134 MOV dword ptr [EAX + 0x1c],EBX */
    {   /* 004bf137 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x4bf137u; recomp_jump(c, 0x4bf138u); return;
}
__attribute__((noinline)) void fn_004bf138(X86 *RECOMP_CTX c) {
    {   /* 004bf138 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004bf139 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 004bf13a RET 0xc */
}
__attribute__((noinline)) void fn_004bf140(X86 *RECOMP_CTX c) {
    {   /* 004bf140 SUB ESP,0x20 */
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
    {   /* 004bf143 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 004bf144 MOV EBX,ECX */
    {   /* 004bf146 TEST byte ptr [EBX + 0x1c],0x8 */
        uint32_t r_ = (rd8((c->r[3] + 0x1cu)) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf14au; recomp_jump(c, 0x4bf22cu); return; }  /* 004bf14a JE 0x4bf22c */
    c->eip = 0x4bf14au; recomp_jump(c, 0x4bf150u); return;
}
__attribute__((noinline)) void fn_004bf150(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 004bf150 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 004bf154 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf156u; recomp_jump(c, 0x4bf16eu); return; }  /* 004bf156 JNE 0x4bf16e */
    c->eip = 0x4bf156u; recomp_jump(c, 0x4bf158u); return;
}
__attribute__((noinline)) void fn_004bf158(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x4u);  /* 004bf158 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 004bf15c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004bf15e MOV ECX,EAX */
    {   /* 004bf160 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf162 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004bf163 MOV ECX,EBX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 004bf165 MOV dword ptr [ESP + 0x34],EAX */
    {   /* 004bf169 CALL 0x4beaa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf16eu);
        recomp_call(c, 0x4beaa0u);
    }
    c->eip = 0x4bf169u; recomp_jump(c, 0x4bf16eu); return;
}
__attribute__((noinline)) void fn_004bf16e(X86 *RECOMP_CTX c) {
    {   /* 004bf16e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf16f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf170 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf171 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf171u; recomp_jump(c, 0x4bf173u); return;
}
__attribute__((noinline)) void fn_004bf173(X86 *RECOMP_CTX c) {
    {   /* 004bf173 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf175 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf175u; recomp_jump(c, 0x4bf177u); return;
}
__attribute__((noinline)) void fn_004bf177(X86 *RECOMP_CTX c) {
    {   /* 004bf177 CMP ESI,0xcc */
        uint32_t a_ = c->r[6], b_ = 0xccu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bf17du; recomp_jump(c, 0x4bf19fu); return; }  /* 004bf17d JL 0x4bf19f */
    c->eip = 0x4bf17du; recomp_jump(c, 0x4bf17fu); return;
}
__attribute__((noinline)) void fn_004bf17f(X86 *RECOMP_CTX c) {
    {   /* 004bf17f CMP ESI,0xcc0 */
        uint32_t a_ = c->r[6], b_ = 0xcc0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4bf185u; recomp_jump(c, 0x4bf19fu); return; }  /* 004bf185 JG 0x4bf19f */
    c->eip = 0x4bf185u; recomp_jump(c, 0x4bf187u); return;
}
__attribute__((noinline)) void fn_004bf187(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 004bf187 MOV EAX,EDI */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004bf189 CDQ */
    c->r[1] = 0x11u;  /* 004bf18a MOV ECX,0x11 */
    {   /* 004bf18f IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x4bf18fu);
        if (reob_fault) return;
    }
    {   /* 004bf191 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf193u; recomp_jump(c, 0x4bf19fu); return; }  /* 004bf193 JE 0x4bf19f */
    c->eip = 0x4bf193u; recomp_jump(c, 0x4bf195u); return;
}
__attribute__((noinline)) void fn_004bf195(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x1u);  /* 004bf195 LEA EAX,dword ptr [EDI + 0x1] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004bf198 CDQ */
    {   /* 004bf199 IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x4bf199u);
        if (reob_fault) return;
    }
    {   /* 004bf19b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf19du; recomp_jump(c, 0x4bf1d9u); return; }  /* 004bf19d JNE 0x4bf1d9 */
    c->eip = 0x4bf19du; recomp_jump(c, 0x4bf19fu); return;
}
__attribute__((noinline)) void fn_004bf19f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 004bf19f MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 004bf1a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf1a5u; recomp_jump(c, 0x4bf1bfu); return; }  /* 004bf1a5 JE 0x4bf1bf */
    c->eip = 0x4bf1a5u; recomp_jump(c, 0x4bf1a7u); return;
}
__attribute__((noinline)) void fn_004bf1a7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 004bf1a7 MOV EDX,dword ptr [EBX + 0x24] */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 004bf1aa MOV ECX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[1] + c->r[5] * 4u));  /* 004bf1ad MOV EDX,dword ptr [ECX + EBP*0x4] */
    {   /* 004bf1b0 ADD EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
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
    {   /* 004bf1b2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf1b3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004bf1b4 MOV ECX,EBX */
    {   /* 004bf1b6 CALL 0x4b7130 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf1bbu);
        recomp_call(c, 0x4b7130u);
    }
    c->eip = 0x4bf1b6u; recomp_jump(c, 0x4bf1bbu); return;
}
__attribute__((noinline)) void fn_004bf1bb(X86 *RECOMP_CTX c) {
    {   /* 004bf1bb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf1bdu; recomp_jump(c, 0x4bf1d9u); return; }  /* 004bf1bd JE 0x4bf1d9 */
    c->eip = 0x4bf1bdu; recomp_jump(c, 0x4bf1bfu); return;
}
__attribute__((noinline)) void fn_004bf1bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 004bf1bf MOV ECX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 004bf1c2 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004bf1c6 MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 004bf1c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[2] + c->r[5] * 4u));  /* 004bf1ca MOV EAX,dword ptr [EDX + EBP*0x4] */
    {   /* 004bf1cd ADD EAX,ESI */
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
    {   /* 004bf1cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf1d0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf1d1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004bf1d2 MOV ECX,EBX */
    {   /* 004bf1d4 CALL 0x4ba400 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf1d9u);
        recomp_call(c, 0x4ba400u);
    }
    c->eip = 0x4bf1d4u; recomp_jump(c, 0x4bf1d9u); return;
}
__attribute__((noinline)) void fn_004bf1d9(X86 *RECOMP_CTX c) {
    {   /* 004bf1d9 ADD ESI,0xc */
        uint32_t a_ = c->r[6], b_ = 0xcu;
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
    {   /* 004bf1dc INC EDI */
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
    {   /* 004bf1dd CMP ESI,0xd8c */
        uint32_t a_ = c->r[6], b_ = 0xd8cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bf1e3u; recomp_jump(c, 0x4bf177u); return; }  /* 004bf1e3 JL 0x4bf177 */
    c->eip = 0x4bf1e3u; recomp_jump(c, 0x4bf1e5u); return;
}
__attribute__((noinline)) void fn_004bf1e5(X86 *RECOMP_CTX c) {
    {   /* 004bf1e5 INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf1e6 CMP EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bf1e9u; recomp_jump(c, 0x4bf173u); return; }  /* 004bf1e9 JL 0x4bf173 */
    c->eip = 0x4bf1e9u; recomp_jump(c, 0x4bf1ebu); return;
}
__attribute__((noinline)) void fn_004bf1eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 004bf1eb MOV EAX,dword ptr [ESP + 0x34] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 004bf1ef MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 004bf1f2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf1f4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bf1f5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004bf1f6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4bf1f7u; recomp_jump(c, 0x4bf22cu); return; }  /* 004bf1f7 JE 0x4bf22c */
    c->eip = 0x4bf1f7u; recomp_jump(c, 0x4bf1f9u); return;
}
__attribute__((noinline)) void fn_004bf1f9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 004bf1f9 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 004bf1fc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf1feu; recomp_jump(c, 0x4bf22cu); return; }  /* 004bf1fe JE 0x4bf22c */
    c->eip = 0x4bf1feu; recomp_jump(c, 0x4bf200u); return;
}
__attribute__((noinline)) void fn_004bf200(X86 *RECOMP_CTX c) {
    {   /* 004bf200 CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x4bf203u; recomp_jump(c, 0x4bf22cu); return; }  /* 004bf203 JE 0x4bf22c */
    c->eip = 0x4bf203u; recomp_jump(c, 0x4bf205u); return;
}
__attribute__((noinline)) void fn_004bf205(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 004bf205 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 004bf208 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf20au; recomp_jump(c, 0x4bf22cu); return; }  /* 004bf20a JE 0x4bf22c */
    c->eip = 0x4bf20au; recomp_jump(c, 0x4bf20cu); return;
}
__attribute__((noinline)) void fn_004bf20c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x18u));  /* 004bf20c MOV ECX,dword ptr [EAX + 0x18] */
    {   /* 004bf20f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf211u; recomp_jump(c, 0x4bf22cu); return; }  /* 004bf211 JE 0x4bf22c */
    c->eip = 0x4bf211u; recomp_jump(c, 0x4bf213u); return;
}
__attribute__((noinline)) void fn_004bf213(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x14u));  /* 004bf213 MOV ECX,dword ptr [EAX + 0x14] */
    {   /* 004bf216 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf218u; recomp_jump(c, 0x4bf22cu); return; }  /* 004bf218 JE 0x4bf22c */
    c->eip = 0x4bf218u; recomp_jump(c, 0x4bf21au); return;
}
__attribute__((noinline)) void fn_004bf21a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 004bf21a MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 004bf21d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf21fu; recomp_jump(c, 0x4bf22cu); return; }  /* 004bf21f JE 0x4bf22c */
    c->eip = 0x4bf21fu; recomp_jump(c, 0x4bf221u); return;
}
__attribute__((noinline)) void fn_004bf221(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 004bf221 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 004bf224 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf226u; recomp_jump(c, 0x4bf22cu); return; }  /* 004bf226 JE 0x4bf22c */
    c->eip = 0x4bf226u; recomp_jump(c, 0x4bf228u); return;
}
__attribute__((noinline)) void fn_004bf228(X86 *RECOMP_CTX c) {
    {   /* 004bf228 OR dword ptr [EBX + 0x1c],0x10 */
        uint32_t ad_ = (c->r[3] + 0x1cu);
        uint32_t r_ = (rd32(ad_) | 0x10u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf228u; recomp_jump(c, 0x4bf22cu); return;
}
__attribute__((noinline)) void fn_004bf22c(X86 *RECOMP_CTX c) {
    {   /* 004bf22c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004bf22d ADD ESP,0x20 */
        uint32_t a_ = c->r[4], b_ = 0x20u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004bf230 RET 0x8 */
}
__attribute__((noinline)) void fn_004bf240(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1b1b4u;  /* 004bf240 MOV EAX,0x1b1b4 */
    {   /* 004bf245 CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf24au);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x4bf245u; recomp_jump(c, 0x4bf24au); return;
}
__attribute__((noinline)) void fn_004bf24a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad3404u);  /* 004bf24a MOV EAX,dword ptr [0xad3404] */
    {   /* 004bf24f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 004bf250 MOV EBX,ECX */
    wr32((c->r[4] + 0x1b1b4u), (uint32_t)(c->r[0]));  /* 004bf252 MOV dword ptr [ESP + 0x1b1b4],EAX */
    c->r[0] = rd32((c->r[3] + 0x1cu));  /* 004bf259 MOV EAX,dword ptr [EBX + 0x1c] */
    {   /* 004bf25c TEST AL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf25eu; recomp_jump(c, 0x4bf5cau); return; }  /* 004bf25e JE 0x4bf5ca */
    c->eip = 0x4bf25eu; recomp_jump(c, 0x4bf264u); return;
}
__attribute__((noinline)) void fn_004bf264(X86 *RECOMP_CTX c) {
    {   /* 004bf264 TEST AH,0x4 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf267u; recomp_jump(c, 0x4bf5cau); return; }  /* 004bf267 JNE 0x4bf5ca */
    c->eip = 0x4bf267u; recomp_jump(c, 0x4bf26du); return;
}
__attribute__((noinline)) void fn_004bf26d(X86 *RECOMP_CTX c) {
    {   /* 004bf26d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf26e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf26f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1b1b8u);  /* 004bf270 LEA ECX,dword ptr [ESP + 0x1b1b8] */
    {   /* 004bf277 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf278 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf27a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 004bf27c LEA EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x1b1c0u), (uint32_t)(c->r[0]));  /* 004bf280 MOV dword ptr [ESP + 0x1b1c0],EAX */
    {   /* 004bf287 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004bf288 MOV ECX,EBX */
    wr32((c->r[4] + 0x1b1c8u), (uint32_t)(c->r[0]));  /* 004bf28a MOV dword ptr [ESP + 0x1b1c8],EAX */
    {   /* 004bf291 CALL 0x4beaa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf296u);
        recomp_call(c, 0x4beaa0u);
    }
    c->eip = 0x4bf291u; recomp_jump(c, 0x4bf296u); return;
}
__attribute__((noinline)) void fn_004bf296(X86 *RECOMP_CTX c) {
    {   /* 004bf296 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf29b PUSH 0x2420 */
        uint32_t v_ = 0x2420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf2a0 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x44u);  /* 004bf2a2 LEA EAX,dword ptr [ESP + 0x44] */
    {   /* 004bf2a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf2a7 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf2acu);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x4bf2a7u; recomp_jump(c, 0x4bf2acu); return;
}
__attribute__((noinline)) void fn_004bf2ac(X86 *RECOMP_CTX c) {
    {   /* 004bf2ac XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 004bf2ae MOV dword ptr [ESP + 0x10],ECX */
    c->r[5] = (c->r[4] + 0xdc4u);  /* 004bf2b2 LEA EBP,dword ptr [ESP + 0xdc4] */
    c->r[4] = c->r[4];  /* 004bf2b9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x4bf2b9u; recomp_jump(c, 0x4bf2c0u); return;
}
__attribute__((noinline)) void fn_004bf2c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + c->r[1] * 4u + 0x18u));  /* 004bf2c0 MOV EAX,dword ptr [ESP + ECX*0x4 + 0x18] */
    {   /* 004bf2c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf2c6u; recomp_jump(c, 0x4bf34cu); return; }  /* 004bf2c6 JE 0x4bf34c */
    c->eip = 0x4bf2c6u; recomp_jump(c, 0x4bf2ccu); return;
}
__attribute__((noinline)) void fn_004bf2cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 004bf2cc MOV ECX,dword ptr [EAX + 0x24] */
    {   /* 004bf2cf TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf2d1u; recomp_jump(c, 0x4bf2d8u); return; }  /* 004bf2d1 JE 0x4bf2d8 */
    c->eip = 0x4bf2d1u; recomp_jump(c, 0x4bf2d3u); return;
}
__attribute__((noinline)) void fn_004bf2d3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004bf2d3 MOV EDX,dword ptr [ECX + 0x8] */
    c->eip = 0x4bf2d6u; recomp_jump(c, 0x4bf2dau); return;  /* 004bf2d6 JMP 0x4bf2da */
}
__attribute__((noinline)) void fn_004bf2d8(X86 *RECOMP_CTX c) {
    {   /* 004bf2d8 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf2d8u; recomp_jump(c, 0x4bf2dau); return;
}
__attribute__((noinline)) void fn_004bf2da(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[2]);  /* 004bf2da MOV ESI,dword ptr [EDX] */
    c->r[7] = (c->r[5] + 0xfffff274u);  /* 004bf2dc LEA EDI,dword ptr [EBP + -0xd8c] */
    c->r[1] = 0x363u;  /* 004bf2e2 MOV ECX,0x363 */
    rep_movsd(c);  /* 004bf2e7 MOVSD.REP */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 004bf2e9 MOV ECX,dword ptr [EAX + 0x24] */
    {   /* 004bf2ec TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf2eeu; recomp_jump(c, 0x4bf2f5u); return; }  /* 004bf2ee JE 0x4bf2f5 */
    c->eip = 0x4bf2eeu; recomp_jump(c, 0x4bf2f0u); return;
}
__attribute__((noinline)) void fn_004bf2f0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004bf2f0 MOV EDX,dword ptr [ECX + 0x8] */
    c->eip = 0x4bf2f3u; recomp_jump(c, 0x4bf2f7u); return;  /* 004bf2f3 JMP 0x4bf2f7 */
}
__attribute__((noinline)) void fn_004bf2f5(X86 *RECOMP_CTX c) {
    {   /* 004bf2f5 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf2f5u; recomp_jump(c, 0x4bf2f7u); return;
}
__attribute__((noinline)) void fn_004bf2f7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[2] + 0x4u));  /* 004bf2f7 MOV ESI,dword ptr [EDX + 0x4] */
    c->r[1] = 0x363u;  /* 004bf2fa MOV ECX,0x363 */
    c->r[7] = c->r[5];  /* 004bf2ff MOV EDI,EBP */
    rep_movsd(c);  /* 004bf301 MOVSD.REP */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 004bf303 MOV ECX,dword ptr [EAX + 0x24] */
    {   /* 004bf306 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf308u; recomp_jump(c, 0x4bf30fu); return; }  /* 004bf308 JE 0x4bf30f */
    c->eip = 0x4bf308u; recomp_jump(c, 0x4bf30au); return;
}
__attribute__((noinline)) void fn_004bf30a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004bf30a MOV EDX,dword ptr [ECX + 0x8] */
    c->eip = 0x4bf30du; recomp_jump(c, 0x4bf311u); return;  /* 004bf30d JMP 0x4bf311 */
}
__attribute__((noinline)) void fn_004bf30f(X86 *RECOMP_CTX c) {
    {   /* 004bf30f XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf30fu; recomp_jump(c, 0x4bf311u); return;
}
__attribute__((noinline)) void fn_004bf311(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[2] + 0x8u));  /* 004bf311 MOV ESI,dword ptr [EDX + 0x8] */
    c->r[7] = (c->r[5] + 0xd8cu);  /* 004bf314 LEA EDI,dword ptr [EBP + 0xd8c] */
    c->r[1] = 0x363u;  /* 004bf31a MOV ECX,0x363 */
    rep_movsd(c);  /* 004bf31f MOVSD.REP */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 004bf321 MOV ECX,dword ptr [EAX + 0x24] */
    {   /* 004bf324 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf326u; recomp_jump(c, 0x4bf32du); return; }  /* 004bf326 JE 0x4bf32d */
    c->eip = 0x4bf326u; recomp_jump(c, 0x4bf328u); return;
}
__attribute__((noinline)) void fn_004bf328(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004bf328 MOV EDX,dword ptr [ECX + 0x8] */
    c->eip = 0x4bf32bu; recomp_jump(c, 0x4bf32fu); return;  /* 004bf32b JMP 0x4bf32f */
}
__attribute__((noinline)) void fn_004bf32d(X86 *RECOMP_CTX c) {
    {   /* 004bf32d XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf32du; recomp_jump(c, 0x4bf32fu); return;
}
__attribute__((noinline)) void fn_004bf32f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[2] + 0xcu));  /* 004bf32f MOV ESI,dword ptr [EDX + 0xc] */
    c->r[7] = (c->r[5] + 0x1b18u);  /* 004bf332 LEA EDI,dword ptr [EBP + 0x1b18] */
    c->r[1] = 0x363u;  /* 004bf338 MOV ECX,0x363 */
    rep_movsd(c);  /* 004bf33d MOVSD.REP */
    {   /* 004bf33f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004bf341 MOV ECX,EAX */
    {   /* 004bf343 CALL 0x4b7210 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf348u);
        recomp_call(c, 0x4b7210u);
    }
    c->eip = 0x4bf343u; recomp_jump(c, 0x4bf348u); return;
}
__attribute__((noinline)) void fn_004bf348(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004bf348 MOV ECX,dword ptr [ESP + 0x10] */
    c->eip = 0x4bf348u; recomp_jump(c, 0x4bf34cu); return;
}
__attribute__((noinline)) void fn_004bf34c(X86 *RECOMP_CTX c) {
    {   /* 004bf34c INC ECX */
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
    {   /* 004bf34d ADD EBP,0x3630 */
        uint32_t a_ = c->r[5], b_ = 0x3630u;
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
    {   /* 004bf353 CMP ECX,0x8 */
        uint32_t a_ = c->r[1], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 004bf356 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bf35au; recomp_jump(c, 0x4bf2c0u); return; }  /* 004bf35a JL 0x4bf2c0 */
    c->eip = 0x4bf35au; recomp_jump(c, 0x4bf360u); return;
}
__attribute__((noinline)) void fn_004bf360(X86 *RECOMP_CTX c) {
    {   /* 004bf360 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004bf362 MOV ECX,EBX */
    {   /* 004bf364 CALL 0x4b7210 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf369u);
        recomp_call(c, 0x4b7210u);
    }
    c->eip = 0x4bf364u; recomp_jump(c, 0x4bf369u); return;
}
__attribute__((noinline)) void fn_004bf369(X86 *RECOMP_CTX c) {
    {   /* 004bf369 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 004bf36b LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 004bf36f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004bf370 MOV ECX,EBX */
    {   /* 004bf372 CALL 0x4bf140 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf377u);
        recomp_call(c, 0x4bf140u);
    }
    c->eip = 0x4bf372u; recomp_jump(c, 0x4bf377u); return;
}
__attribute__((noinline)) void fn_004bf377(X86 *RECOMP_CTX c) {
    {   /* 004bf377 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 004bf379 LEA ESP,dword ptr [ESP] */
    c->eip = 0x4bf379u; recomp_jump(c, 0x4bf380u); return;
}
__attribute__((noinline)) void fn_004bf380(X86 *RECOMP_CTX c) {
    {   /* 004bf380 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf382 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf384u; recomp_jump(c, 0x4bf390u); return;  /* 004bf384 JMP 0x4bf390 */
}
__attribute__((noinline)) void fn_004bf386(X86 *RECOMP_CTX c) {
    {   /* 004bf386 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf388u; recomp_jump(c, 0x4bf390u); return;  /* 004bf388 JMP 0x4bf390 */
}
__attribute__((noinline)) void fn_004bf390(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 004bf390 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 004bf393 MOV ECX,dword ptr [EAX + 0x8] */
    c->r[1] = rd32((c->r[1] + c->r[5]));  /* 004bf396 MOV ECX,dword ptr [ECX + EBP*0x1] */
    fpush(c, (double)rdf32((c->r[1] + c->r[6] + 0x8u)));  /* 004bf399 FLD float ptr [ECX + ESI*0x1 + 0x8] */
    {   /* 004bf39d ADD ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 004bf39f FLD float ptr [ECX + 0x4] */
    fpush(c, (double)rdf32(c->r[1]));  /* 004bf3a2 FLD float ptr [ECX] */
    fpush_st(c, 0);  /* 004bf3a4 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 004bf3a6 FMUL ST1 */
    fpush_st(c, 2);  /* 004bf3a8 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 004bf3aa FMUL ST3 */
    {   /* 004bf3ac FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 004bf3ae FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 004bf3b0 FMUL ST4 */
    {   /* 004bf3b2 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 004bf3b4 FSQRT */
    {   /* 004bf3b6 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 004bf3b8 FSTP ST0 */
    fdrop(c);  /* 004bf3ba FSTP ST0 */
    fcom(c, ST(c, 0), (double)rdf32(0x9f2e7cu));  /* 004bf3bc FCOM float ptr [0x9f2e7c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004bf3c2 FNSTSW AX */
    {   /* 004bf3c4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf3c7u; recomp_jump(c, 0x4bf3e5u); return; }  /* 004bf3c7 JNE 0x4bf3e5 */
    c->eip = 0x4bf3c7u; recomp_jump(c, 0x4bf3c9u); return;
}
__attribute__((noinline)) void fn_004bf3c9(X86 *RECOMP_CTX c) {
    {   /* 004bf3c9 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    fpush_st(c, 0);  /* 004bf3cf FLD ST0 */
    {   /* 004bf3d1 FMUL float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004bf3d3 FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 004bf3d5 FLD ST0 */
    {   /* 004bf3d7 FMUL float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004bf3da FSTP float ptr [ECX + 0x4] */
        wrf32((c->r[1] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004bf3dd FMUL float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004bf3e0 FSTP float ptr [ECX + 0x8] */
        wrf32((c->r[1] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x4bf3e3u; recomp_jump(c, 0x4bf3efu); return;  /* 004bf3e3 JMP 0x4bf3ef */
}
__attribute__((noinline)) void fn_004bf3e5(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004bf3e5 FSTP ST0 */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 004bf3e7 MOV dword ptr [ECX],EDX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 004bf3e9 MOV dword ptr [ECX + 0x4],EDX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 004bf3ec MOV dword ptr [ECX + 0x8],EDX */
    c->eip = 0x4bf3ecu; recomp_jump(c, 0x4bf3efu); return;
}
__attribute__((noinline)) void fn_004bf3ef(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 004bf3ef MOV EDX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 004bf3f2 MOV EAX,dword ptr [EDX + 0x8] */
    c->r[1] = rd32((c->r[0] + c->r[5]));  /* 004bf3f5 MOV ECX,dword ptr [EAX + EBP*0x1] */
    fpush(c, (double)rdf32((c->r[1] + c->r[6] + 0x4u)));  /* 004bf3f8 FLD float ptr [ECX + ESI*0x1 + 0x4] */
    c->r[7] = (c->r[1] + c->r[6]);  /* 004bf3fc LEA EDI,dword ptr [ECX + ESI*0x1] */
    {   /* 004bf3ff FMUL float ptr [0xa021d4] */
        double v_ = (double)rdf32(0xa021d4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004bf405 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf40au);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x4bf405u; recomp_jump(c, 0x4bf40au); return;
}
__attribute__((noinline)) void fn_004bf40a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[7] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d4u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr8((c->r[4] + 0x16u), (uint8_t)((uint8_t)c->r[0]));  /* 004bf413 MOV byte ptr [ESP + 0x16],AL */
    {   /* 004bf417 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf41cu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x4bf417u; recomp_jump(c, 0x4bf41cu); return;
}
__attribute__((noinline)) void fn_004bf41c(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(c->r[7]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d4u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr8((c->r[4] + 0x17u), (uint8_t)((uint8_t)c->r[0]));  /* 004bf424 MOV byte ptr [ESP + 0x17],AL */
    {   /* 004bf428 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf42du);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x4bf428u; recomp_jump(c, 0x4bf42du); return;
}
__attribute__((noinline)) void fn_004bf42d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 004bf42d MOVSX EDX,AL */
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[4] + 0x16u)));  /* 004bf430 MOVSX EAX,byte ptr [ESP + 0x16] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 004bf435 MOV dword ptr [ESP + 0x10],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 004bf439 FILD dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 004bf43d MOV dword ptr [ESP + 0x10],EAX */
    {   /* 004bf441 FMUL float ptr [0xa02144] */
        double v_ = (double)rdf32(0xa02144u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004bf447 FSTP float ptr [EDI] */
        wrf32(c->r[7], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 004bf449 MOV ECX,dword ptr [EBX + 0x24] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 004bf44c FILD dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004bf450 MOV EDX,dword ptr [ECX + 0x8] */
    c->r[0] = rd32((c->r[2] + c->r[5]));  /* 004bf453 MOV EAX,dword ptr [EDX + EBP*0x1] */
    c->r[1] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[4] + 0x17u)));  /* 004bf456 MOVSX ECX,byte ptr [ESP + 0x17] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 004bf45b MOV dword ptr [ESP + 0x10],ECX */
    {   /* 004bf45f FMUL float ptr [0xa02144] */
        double v_ = (double)rdf32(0xa02144u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004bf465 FSTP float ptr [EAX + ESI*0x1 + 0x4] */
        wrf32((c->r[0] + c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 004bf469 MOV EDX,dword ptr [EBX + 0x24] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 004bf46c FILD dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 004bf470 MOV EAX,dword ptr [EDX + 0x8] */
    c->r[1] = rd32((c->r[0] + c->r[5]));  /* 004bf473 MOV ECX,dword ptr [EAX + EBP*0x1] */
    {   /* 004bf476 FMUL float ptr [0xa02144] */
        double v_ = (double)rdf32(0xa02144u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004bf47c FSTP float ptr [ECX + ESI*0x1 + 0x8] */
        wrf32((c->r[1] + c->r[6] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 004bf480 MOV EDX,dword ptr [EBX + 0x24] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 004bf483 MOV EAX,dword ptr [EDX + 0x8] */
    c->r[1] = rd32((c->r[0] + c->r[5]));  /* 004bf486 MOV ECX,dword ptr [EAX + EBP*0x1] */
    fpush(c, (double)rdf32((c->r[1] + c->r[6] + 0x8u)));  /* 004bf489 FLD float ptr [ECX + ESI*0x1 + 0x8] */
    {   /* 004bf48d ADD ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 004bf48f FLD float ptr [ECX + 0x4] */
    fpush(c, (double)rdf32(c->r[1]));  /* 004bf492 FLD float ptr [ECX] */
    fpush_st(c, 0);  /* 004bf494 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 004bf496 FMUL ST1 */
    fpush_st(c, 2);  /* 004bf498 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 004bf49a FMUL ST3 */
    {   /* 004bf49c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 004bf49e FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 004bf4a0 FMUL ST4 */
    {   /* 004bf4a2 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 004bf4a4 FSQRT */
    {   /* 004bf4a6 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 004bf4a8 FSTP ST0 */
    fdrop(c);  /* 004bf4aa FSTP ST0 */
    fcom(c, ST(c, 0), (double)rdf32(0x9f2e7cu));  /* 004bf4ac FCOM float ptr [0x9f2e7c] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004bf4b2 FNSTSW AX */
    {   /* 004bf4b4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf4b7u; recomp_jump(c, 0x4bf4d5u); return; }  /* 004bf4b7 JNE 0x4bf4d5 */
    c->eip = 0x4bf4b7u; recomp_jump(c, 0x4bf4b9u); return;
}
__attribute__((noinline)) void fn_004bf4b9(X86 *RECOMP_CTX c) {
    {   /* 004bf4b9 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    fpush_st(c, 0);  /* 004bf4bf FLD ST0 */
    {   /* 004bf4c1 FMUL float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004bf4c3 FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 004bf4c5 FLD ST0 */
    {   /* 004bf4c7 FMUL float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004bf4ca FSTP float ptr [ECX + 0x4] */
        wrf32((c->r[1] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004bf4cd FMUL float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004bf4d0 FSTP float ptr [ECX + 0x8] */
        wrf32((c->r[1] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x4bf4d3u; recomp_jump(c, 0x4bf4e1u); return;  /* 004bf4d3 JMP 0x4bf4e1 */
}
__attribute__((noinline)) void fn_004bf4d5(X86 *RECOMP_CTX c) {
    {   /* 004bf4d5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fdrop(c);  /* 004bf4d7 FSTP ST0 */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 004bf4d9 MOV dword ptr [ECX],EAX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 004bf4db MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 004bf4de MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x4bf4deu; recomp_jump(c, 0x4bf4e1u); return;
}
__attribute__((noinline)) void fn_004bf4e1(X86 *RECOMP_CTX c) {
    {   /* 004bf4e1 ADD ESI,0xc */
        uint32_t a_ = c->r[6], b_ = 0xcu;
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
    {   /* 004bf4e4 CMP ESI,0xd8c */
        uint32_t a_ = c->r[6], b_ = 0xd8cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bf4eau; recomp_jump(c, 0x4bf386u); return; }  /* 004bf4ea JL 0x4bf386 */
    c->eip = 0x4bf4eau; recomp_jump(c, 0x4bf4f0u); return;
}
__attribute__((noinline)) void fn_004bf4f0(X86 *RECOMP_CTX c) {
    {   /* 004bf4f0 ADD EBP,0x4 */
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
    {   /* 004bf4f3 CMP EBP,0x10 */
        uint32_t a_ = c->r[5], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bf4f6u; recomp_jump(c, 0x4bf380u); return; }  /* 004bf4f6 JL 0x4bf380 */
    c->eip = 0x4bf4f6u; recomp_jump(c, 0x4bf4fcu); return;
}
__attribute__((noinline)) void fn_004bf4fc(X86 *RECOMP_CTX c) {
    {   /* 004bf4fc XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[4] + 0xdc4u);  /* 004bf4fe LEA EBX,dword ptr [ESP + 0xdc4] */
    c->eip = 0x4bf505u; recomp_jump(c, 0x4bf510u); return;  /* 004bf505 JMP 0x4bf510 */
}
__attribute__((noinline)) void fn_004bf510(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + c->r[5] * 4u + 0x18u));  /* 004bf510 MOV EAX,dword ptr [ESP + EBP*0x4 + 0x18] */
    {   /* 004bf514 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf516u; recomp_jump(c, 0x4bf5a1u); return; }  /* 004bf516 JE 0x4bf5a1 */
    c->eip = 0x4bf516u; recomp_jump(c, 0x4bf51cu); return;
}
__attribute__((noinline)) void fn_004bf51c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 004bf51c MOV ECX,dword ptr [EAX + 0x24] */
    {   /* 004bf51f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf521u; recomp_jump(c, 0x4bf528u); return; }  /* 004bf521 JE 0x4bf528 */
    c->eip = 0x4bf521u; recomp_jump(c, 0x4bf523u); return;
}
__attribute__((noinline)) void fn_004bf523(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004bf523 MOV EDX,dword ptr [ECX + 0x8] */
    c->eip = 0x4bf526u; recomp_jump(c, 0x4bf52au); return;  /* 004bf526 JMP 0x4bf52a */
}
__attribute__((noinline)) void fn_004bf528(X86 *RECOMP_CTX c) {
    {   /* 004bf528 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf528u; recomp_jump(c, 0x4bf52au); return;
}
__attribute__((noinline)) void fn_004bf52a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[2]);  /* 004bf52a MOV EDI,dword ptr [EDX] */
    c->r[6] = (c->r[3] + 0xfffff274u);  /* 004bf52c LEA ESI,dword ptr [EBX + -0xd8c] */
    c->r[1] = 0x363u;  /* 004bf532 MOV ECX,0x363 */
    rep_movsd(c);  /* 004bf537 MOVSD.REP */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 004bf539 MOV ECX,dword ptr [EAX + 0x24] */
    {   /* 004bf53c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf53eu; recomp_jump(c, 0x4bf545u); return; }  /* 004bf53e JE 0x4bf545 */
    c->eip = 0x4bf53eu; recomp_jump(c, 0x4bf540u); return;
}
__attribute__((noinline)) void fn_004bf540(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004bf540 MOV EDX,dword ptr [ECX + 0x8] */
    c->eip = 0x4bf543u; recomp_jump(c, 0x4bf547u); return;  /* 004bf543 JMP 0x4bf547 */
}
__attribute__((noinline)) void fn_004bf545(X86 *RECOMP_CTX c) {
    {   /* 004bf545 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf545u; recomp_jump(c, 0x4bf547u); return;
}
__attribute__((noinline)) void fn_004bf547(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 004bf547 MOV EDI,dword ptr [EDX + 0x4] */
    c->r[1] = 0x363u;  /* 004bf54a MOV ECX,0x363 */
    c->r[6] = c->r[3];  /* 004bf54f MOV ESI,EBX */
    rep_movsd(c);  /* 004bf551 MOVSD.REP */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 004bf553 MOV ECX,dword ptr [EAX + 0x24] */
    {   /* 004bf556 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf558u; recomp_jump(c, 0x4bf55fu); return; }  /* 004bf558 JE 0x4bf55f */
    c->eip = 0x4bf558u; recomp_jump(c, 0x4bf55au); return;
}
__attribute__((noinline)) void fn_004bf55a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004bf55a MOV EDX,dword ptr [ECX + 0x8] */
    c->eip = 0x4bf55du; recomp_jump(c, 0x4bf561u); return;  /* 004bf55d JMP 0x4bf561 */
}
__attribute__((noinline)) void fn_004bf55f(X86 *RECOMP_CTX c) {
    {   /* 004bf55f XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf55fu; recomp_jump(c, 0x4bf561u); return;
}
__attribute__((noinline)) void fn_004bf561(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[2] + 0x8u));  /* 004bf561 MOV EDI,dword ptr [EDX + 0x8] */
    c->r[6] = (c->r[3] + 0xd8cu);  /* 004bf564 LEA ESI,dword ptr [EBX + 0xd8c] */
    c->r[1] = 0x363u;  /* 004bf56a MOV ECX,0x363 */
    rep_movsd(c);  /* 004bf56f MOVSD.REP */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 004bf571 MOV ECX,dword ptr [EAX + 0x24] */
    {   /* 004bf574 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf576u; recomp_jump(c, 0x4bf57du); return; }  /* 004bf576 JE 0x4bf57d */
    c->eip = 0x4bf576u; recomp_jump(c, 0x4bf578u); return;
}
__attribute__((noinline)) void fn_004bf578(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004bf578 MOV EDX,dword ptr [ECX + 0x8] */
    c->eip = 0x4bf57bu; recomp_jump(c, 0x4bf57fu); return;  /* 004bf57b JMP 0x4bf57f */
}
__attribute__((noinline)) void fn_004bf57d(X86 *RECOMP_CTX c) {
    {   /* 004bf57d XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf57du; recomp_jump(c, 0x4bf57fu); return;
}
__attribute__((noinline)) void fn_004bf57f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[2] + 0xcu));  /* 004bf57f MOV EDI,dword ptr [EDX + 0xc] */
    c->r[6] = (c->r[3] + 0x1b18u);  /* 004bf582 LEA ESI,dword ptr [EBX + 0x1b18] */
    c->r[1] = 0x363u;  /* 004bf588 MOV ECX,0x363 */
    rep_movsd(c);  /* 004bf58d MOVSD.REP */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + c->r[5] + 0x1b1b8u))) & 0xffu);  /* 004bf58f MOV CL,byte ptr [ESP + EBP*0x1 + 0x1b1b8] */
    {   /* 004bf596 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf598u; recomp_jump(c, 0x4bf5a1u); return; }  /* 004bf598 JE 0x4bf5a1 */
    c->eip = 0x4bf598u; recomp_jump(c, 0x4bf59au); return;
}
__attribute__((noinline)) void fn_004bf59a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004bf59a MOV ECX,EAX */
    {   /* 004bf59c CALL 0x4bd2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf5a1u);
        recomp_call(c, 0x4bd2f0u);
    }
    c->eip = 0x4bf59cu; recomp_jump(c, 0x4bf5a1u); return;
}
__attribute__((noinline)) void fn_004bf5a1(X86 *RECOMP_CTX c) {
    {   /* 004bf5a1 INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf5a2 ADD EBX,0x3630 */
        uint32_t a_ = c->r[3], b_ = 0x3630u;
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
    {   /* 004bf5a8 CMP EBP,0x8 */
        uint32_t a_ = c->r[5], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bf5abu; recomp_jump(c, 0x4bf510u); return; }  /* 004bf5ab JL 0x4bf510 */
    c->eip = 0x4bf5abu; recomp_jump(c, 0x4bf5b1u); return;
}
__attribute__((noinline)) void fn_004bf5b1(X86 *RECOMP_CTX c) {
    {   /* 004bf5b1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bf5b2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004bf5b3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004bf5b4 MOV AL,0x1 */
    {   /* 004bf5b6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x1b1b0u));  /* 004bf5b7 MOV ECX,dword ptr [ESP + 0x1b1b0] */
    {   /* 004bf5be CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf5c3u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x4bf5beu; recomp_jump(c, 0x4bf5c3u); return;
}
__attribute__((noinline)) void fn_004bf5c3(X86 *RECOMP_CTX c) {
    {   /* 004bf5c3 ADD ESP,0x1b1b4 */
        uint32_t a_ = c->r[4], b_ = 0x1b1b4u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004bf5c9 RET */
}
__attribute__((noinline)) void fn_004bf5ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1b1b4u));  /* 004bf5ca MOV ECX,dword ptr [ESP + 0x1b1b4] */
    {   /* 004bf5d1 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf5d3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004bf5d4 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf5d9u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x4bf5d4u; recomp_jump(c, 0x4bf5d9u); return;
}
__attribute__((noinline)) void fn_004bf5d9(X86 *RECOMP_CTX c) {
    {   /* 004bf5d9 ADD ESP,0x1b1b4 */
        uint32_t a_ = c->r[4], b_ = 0x1b1b4u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004bf5df RET */
}
__attribute__((noinline)) void fn_004bf5e0(X86 *RECOMP_CTX c) {
    {   /* 004bf5e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004bf5e1 MOV ESI,ECX */
    {   /* 004bf5e3 CALL 0x4bdf80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf5e8u);
        recomp_call(c, 0x4bdf80u);
    }
    c->eip = 0x4bf5e3u; recomp_jump(c, 0x4bf5e8u); return;
}
__attribute__((noinline)) void fn_004bf5e8(X86 *RECOMP_CTX c) {
    {   /* 004bf5e8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf5edu; recomp_jump(c, 0x4bf5f8u); return; }  /* 004bf5ed JE 0x4bf5f8 */
    c->eip = 0x4bf5edu; recomp_jump(c, 0x4bf5efu); return;
}
__attribute__((noinline)) void fn_004bf5ef(X86 *RECOMP_CTX c) {
    {   /* 004bf5ef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf5f0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf5f5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4bf5f0u; recomp_jump(c, 0x4bf5f5u); return;
}
__attribute__((noinline)) void fn_004bf5f5(X86 *RECOMP_CTX c) {
    {   /* 004bf5f5 ADD ESP,0x4 */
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
    c->eip = 0x4bf5f5u; recomp_jump(c, 0x4bf5f8u); return;
}
__attribute__((noinline)) void fn_004bf5f8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004bf5f8 MOV EAX,ESI */
    {   /* 004bf5fa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004bf5fb RET 0x4 */
}
__attribute__((noinline)) void fn_004bf600(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004bf600 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004bf604 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf605 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf606 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf608 PUSH 0xab4640 */
        uint32_t v_ = 0xab4640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf60d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf612 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf614 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 004bf615 MOV EBX,ECX */
    {   /* 004bf617 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf61cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4bf617u; recomp_jump(c, 0x4bf61cu); return;
}
__attribute__((noinline)) void fn_004bf61c(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004bf61c MOV EBP,EAX */
    {   /* 004bf61e ADD ESP,0x14 */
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
    {   /* 004bf621 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf623u; recomp_jump(c, 0x4bf72fu); return; }  /* 004bf623 JE 0x4bf72f */
    c->eip = 0x4bf623u; recomp_jump(c, 0x4bf629u); return;
}
__attribute__((noinline)) void fn_004bf629(X86 *RECOMP_CTX c) {
    {   /* 004bf629 TEST byte ptr [EBP + 0x1c],0x8 */
        uint32_t r_ = (rd8((c->r[5] + 0x1cu)) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf62du; recomp_jump(c, 0x4bf636u); return; }  /* 004bf62d JE 0x4bf636 */
    c->eip = 0x4bf62du; recomp_jump(c, 0x4bf62fu); return;
}
__attribute__((noinline)) void fn_004bf62f(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0xcu), (uint8_t)(0x1u));  /* 004bf62f MOV byte ptr [ESP + 0xc],0x1 */
    c->eip = 0x4bf634u; recomp_jump(c, 0x4bf644u); return;  /* 004bf634 JMP 0x4bf644 */
}
__attribute__((noinline)) void fn_004bf636(X86 *RECOMP_CTX c) {
    {   /* 004bf636 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004bf638 MOV ECX,EBP */
    wr8((c->r[4] + 0x10u), (uint8_t)(0x0u));  /* 004bf63a MOV byte ptr [ESP + 0x10],0x0 */
    {   /* 004bf63f CALL 0x4bea00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf644u);
        recomp_call(c, 0x4bea00u);
    }
    c->eip = 0x4bf63fu; recomp_jump(c, 0x4bf644u); return;
}
__attribute__((noinline)) void fn_004bf644(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 004bf644 MOV ECX,dword ptr [EBP + 0x20] */
    wr32((c->r[3] + 0x20u), (uint32_t)(c->r[1]));  /* 004bf647 MOV dword ptr [EBX + 0x20],ECX */
    c->r[1] = c->r[3];  /* 004bf64a MOV ECX,EBX */
    {   /* 004bf64c CALL 0x4bd550 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf651u);
        recomp_call(c, 0x4bd550u);
    }
    c->eip = 0x4bf64cu; recomp_jump(c, 0x4bf651u); return;
}
__attribute__((noinline)) void fn_004bf651(X86 *RECOMP_CTX c) {
    {   /* 004bf651 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf652 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf654 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4bf654u; recomp_jump(c, 0x4bf655u); return;
}
__attribute__((noinline)) void fn_004bf655(X86 *RECOMP_CTX c) {
L_004bf655: ;
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 004bf655 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 004bf658 MOV EDI,dword ptr [ECX + 0x4] */
    c->r[7] = rd32((c->r[0] + c->r[7]));  /* 004bf65b MOV EDI,dword ptr [EAX + EDI*0x1] */
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 004bf65e MOV EDX,dword ptr [EBP + 0x24] */
    c->r[2] = rd32((c->r[2] + 0x4u));  /* 004bf661 MOV EDX,dword ptr [EDX + 0x4] */
    c->r[6] = rd32((c->r[0] + c->r[2]));  /* 004bf664 MOV ESI,dword ptr [EAX + EDX*0x1] */
    c->r[1] = 0x363u;  /* 004bf667 MOV ECX,0x363 */
    rep_movsd(c);  /* 004bf66c MOVSD.REP */
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 004bf66e MOV ECX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x8u));  /* 004bf671 MOV EDI,dword ptr [ECX + 0x8] */
    c->r[7] = rd32((c->r[0] + c->r[7]));  /* 004bf674 MOV EDI,dword ptr [EAX + EDI*0x1] */
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 004bf677 MOV EDX,dword ptr [EBP + 0x24] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 004bf67a MOV EDX,dword ptr [EDX + 0x8] */
    c->r[6] = rd32((c->r[0] + c->r[2]));  /* 004bf67d MOV ESI,dword ptr [EAX + EDX*0x1] */
    c->r[1] = 0x363u;  /* 004bf680 MOV ECX,0x363 */
    rep_movsd(c);  /* 004bf685 MOVSD.REP */
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 004bf687 MOV EDX,dword ptr [EBP + 0x24] */
    c->r[2] = rd32((c->r[2] + 0xcu));  /* 004bf68a MOV EDX,dword ptr [EDX + 0xc] */
    c->r[6] = rd32((c->r[2] + c->r[0]));  /* 004bf68d MOV ESI,dword ptr [EDX + EAX*0x1] */
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 004bf690 MOV EDX,dword ptr [EBX + 0x24] */
    c->r[2] = rd32((c->r[2] + 0xcu));  /* 004bf693 MOV EDX,dword ptr [EDX + 0xc] */
    c->r[7] = rd32((c->r[2] + c->r[0]));  /* 004bf696 MOV EDI,dword ptr [EDX + EAX*0x1] */
    c->r[1] = 0x484u;  /* 004bf699 MOV ECX,0x484 */
    rep_movsd(c);  /* 004bf69e MOVSD.REP */
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 004bf6a0 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[2] = rd32((c->r[1] + 0x10u));  /* 004bf6a3 MOV EDX,dword ptr [ECX + 0x10] */
    c->r[6] = rd32((c->r[0] + c->r[2]));  /* 004bf6a6 MOV ESI,dword ptr [EAX + EDX*0x1] */
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 004bf6a9 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x10u));  /* 004bf6ac MOV EDI,dword ptr [ECX + 0x10] */
    c->r[7] = rd32((c->r[0] + c->r[7]));  /* 004bf6af MOV EDI,dword ptr [EAX + EDI*0x1] */
    c->r[1] = 0x48u;  /* 004bf6b2 MOV ECX,0x48 */
    rep_movsd(c);  /* 004bf6b7 MOVSD.REP */
    movsb(c);  /* 004bf6b9 MOVSB */
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 004bf6ba MOV EDX,dword ptr [EBP + 0x24] */
    c->r[2] = rd32((c->r[0] + c->r[2] + 0x40u));  /* 004bf6bd MOV EDX,dword ptr [EAX + EDX*0x1 + 0x40] */
    c->r[6] = rd32(c->r[2]);  /* 004bf6c1 MOV ESI,dword ptr [EDX] */
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 004bf6c3 MOV EDX,dword ptr [EBX + 0x24] */
    c->r[2] = rd32((c->r[0] + c->r[2] + 0x40u));  /* 004bf6c6 MOV EDX,dword ptr [EAX + EDX*0x1 + 0x40] */
    c->r[7] = rd32(c->r[2]);  /* 004bf6ca MOV EDI,dword ptr [EDX] */
    c->r[1] = 0x908u;  /* 004bf6cc MOV ECX,0x908 */
    rep_movsd(c);  /* 004bf6d1 MOVSD.REP */
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 004bf6d3 MOV EDX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[3] + 0x24u));  /* 004bf6d6 MOV EDI,dword ptr [EBX + 0x24] */
    c->r[6] = rd32((c->r[0] + c->r[2] + 0x30u));  /* 004bf6d9 MOV ESI,dword ptr [EAX + EDX*0x1 + 0x30] */
    c->r[7] = rd32((c->r[0] + c->r[7] + 0x30u));  /* 004bf6dd MOV EDI,dword ptr [EAX + EDI*0x1 + 0x30] */
    c->r[1] = 0x8u;  /* 004bf6e1 MOV ECX,0x8 */
    rep_movsd(c);  /* 004bf6e6 MOVSD.REP */
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 004bf6e8 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[1] = rd32((c->r[0] + c->r[1] + 0x20u));  /* 004bf6eb MOV ECX,dword ptr [EAX + ECX*0x1 + 0x20] */
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 004bf6ef MOV EDX,dword ptr [EBX + 0x24] */
    wr32((c->r[0] + c->r[2] + 0x20u), (uint32_t)(c->r[1]));  /* 004bf6f2 MOV dword ptr [EAX + EDX*0x1 + 0x20],ECX */
    {   /* 004bf6f6 ADD EAX,0x4 */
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
    {   /* 004bf6f9 CMP EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x004bf655u); }  /* 004bf6fc JL 0x4bf655 */
    c->eip = 0x4bf6fcu; recomp_jump(c, 0x4bf702u); return;
}
__attribute__((noinline)) void fn_004bf702(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x1cu));  /* 004bf702 MOV EDX,dword ptr [EBP + 0x1c] */
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 004bf705 MOV ECX,dword ptr [EBX + 0x24] */
    wr32((c->r[3] + 0x1cu), (uint32_t)(c->r[2]));  /* 004bf708 MOV dword ptr [EBX + 0x1c],EDX */
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 004bf70b MOV EAX,dword ptr [EBP + 0x24] */
    c->r[2] = rd32((c->r[0] + 0x18u));  /* 004bf70e MOV EDX,dword ptr [EAX + 0x18] */
    wr32((c->r[1] + 0x18u), (uint32_t)(c->r[2]));  /* 004bf711 MOV dword ptr [ECX + 0x18],EDX */
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 004bf714 MOV EAX,dword ptr [EAX + 0x1c] */
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 004bf717 MOV dword ptr [ECX + 0x1c],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 004bf71a MOV AL,byte ptr [ESP + 0x14] */
    {   /* 004bf71e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf720 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bf721 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x4bf722u; recomp_jump(c, 0x4bf72bu); return; }  /* 004bf722 JNE 0x4bf72b */
    c->eip = 0x4bf722u; recomp_jump(c, 0x4bf724u); return;
}
__attribute__((noinline)) void fn_004bf724(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004bf724 MOV ECX,EBP */
    {   /* 004bf726 CALL 0x4bd2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf72bu);
        recomp_call(c, 0x4bd2f0u);
    }
    c->eip = 0x4bf726u; recomp_jump(c, 0x4bf72bu); return;
}
__attribute__((noinline)) void fn_004bf72b(X86 *RECOMP_CTX c) {
    {   /* 004bf72b OR dword ptr [EBX + 0x1c],0x8 */
        uint32_t ad_ = (c->r[3] + 0x1cu);
        uint32_t r_ = (rd32(ad_) | 0x8u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf72bu; recomp_jump(c, 0x4bf72fu); return;
}
__attribute__((noinline)) void fn_004bf72f(X86 *RECOMP_CTX c) {
    {   /* 004bf72f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004bf730 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004bf731 RET 0x4 */
}
__attribute__((noinline)) void fn_004bf740(X86 *RECOMP_CTX c) {
    {   /* 004bf740 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004bf741 MOV EBP,ESP */
    {   /* 004bf743 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x224cu;  /* 004bf746 MOV EAX,0x224c */
    {   /* 004bf74b CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf750u);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x4bf74bu; recomp_jump(c, 0x4bf750u); return;
}
__attribute__((noinline)) void fn_004bf750(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad3404u);  /* 004bf750 MOV EAX,dword ptr [0xad3404] */
    {   /* 004bf755 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf756 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004bf757 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 004bf759 MOV ECX,dword ptr [ESI + 0x1c] */
    {   /* 004bf75c TEST CL,0x7 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x7u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf75f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x1cu);  /* 004bf760 LEA EDI,dword ptr [ESI + 0x1c] */
    wr32((c->r[4] + 0x2254u), (uint32_t)(c->r[0]));  /* 004bf763 MOV dword ptr [ESP + 0x2254],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 004bf76a MOV dword ptr [ESP + 0x1c],ESI */
    if (c->eflags_zf) { c->eip = 0x4bf76eu; recomp_jump(c, 0x4bfd03u); return; }  /* 004bf76e JE 0x4bfd03 */
    c->eip = 0x4bf76eu; recomp_jump(c, 0x4bf774u); return;
}
__attribute__((noinline)) void fn_004bf774(X86 *RECOMP_CTX c) {
    {   /* 004bf774 TEST CL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf777u; recomp_jump(c, 0x4bf7a5u); return; }  /* 004bf777 JNE 0x4bf7a5 */
    c->eip = 0x4bf777u; recomp_jump(c, 0x4bf779u); return;
}
__attribute__((noinline)) void fn_004bf779(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004bf779 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 004bf77c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf77eu; recomp_jump(c, 0x4bfd03u); return; }  /* 004bf77e JE 0x4bfd03 */
    c->eip = 0x4bf77eu; recomp_jump(c, 0x4bf784u); return;
}
__attribute__((noinline)) void fn_004bf784(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 004bf784 MOV EDX,dword ptr [EAX + 0x4] */
    {   /* 004bf787 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf789u; recomp_jump(c, 0x4bfd03u); return; }  /* 004bf789 JE 0x4bfd03 */
    c->eip = 0x4bf789u; recomp_jump(c, 0x4bf78fu); return;
}
__attribute__((noinline)) void fn_004bf78f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 004bf78f MOV EDX,dword ptr [EAX + 0x8] */
    {   /* 004bf792 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf794u; recomp_jump(c, 0x4bfd03u); return; }  /* 004bf794 JE 0x4bfd03 */
    c->eip = 0x4bf794u; recomp_jump(c, 0x4bf79au); return;
}
__attribute__((noinline)) void fn_004bf79a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 004bf79a MOV EDX,dword ptr [EAX + 0xc] */
    {   /* 004bf79d TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf79fu; recomp_jump(c, 0x4bfd03u); return; }  /* 004bf79f JE 0x4bfd03 */
    c->eip = 0x4bf79fu; recomp_jump(c, 0x4bf7a5u); return;
}
__attribute__((noinline)) void fn_004bf7a5(X86 *RECOMP_CTX c) {
    {   /* 004bf7a5 TEST CL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf7a8u; recomp_jump(c, 0x4bf7b1u); return; }  /* 004bf7a8 JNE 0x4bf7b1 */
    c->eip = 0x4bf7a8u; recomp_jump(c, 0x4bf7aau); return;
}
__attribute__((noinline)) void fn_004bf7aa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bf7aa MOV ECX,ESI */
    {   /* 004bf7ac CALL 0x4bf240 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf7b1u);
        recomp_call(c, 0x4bf240u);
    }
    c->eip = 0x4bf7acu; recomp_jump(c, 0x4bf7b1u); return;
}
__attribute__((noinline)) void fn_004bf7b1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004bf7b1 MOV ECX,ESI */
    {   /* 004bf7b3 CALL 0x465060 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf7b8u);
        recomp_call(c, 0x465060u);
    }
    c->eip = 0x4bf7b3u; recomp_jump(c, 0x4bf7b8u); return;
}
__attribute__((noinline)) void fn_004bf7b8(X86 *RECOMP_CTX c) {
    {   /* 004bf7b8 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf7ba PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf7bb PUSH 0x41544144 */
        uint32_t v_ = 0x41544144u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf7c0 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf7c5u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4bf7c0u; recomp_jump(c, 0x4bf7c5u); return;
}
__attribute__((noinline)) void fn_004bf7c5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 004bf7c5 MOV AL,byte ptr [EDI] */
    {   /* 004bf7c7 ADD ESP,0xc */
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
    {   /* 004bf7ca TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf7ccu; recomp_jump(c, 0x4bfa3cu); return; }  /* 004bf7cc JE 0x4bfa3c */
    c->eip = 0x4bf7ccu; recomp_jump(c, 0x4bf7d2u); return;
}
__attribute__((noinline)) void fn_004bf7d2(X86 *RECOMP_CTX c) {
    {   /* 004bf7d2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf7d2u; recomp_jump(c, 0x4bf7d4u); return;
}
__attribute__((noinline)) void fn_004bf7d4(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 004bf7d4 MOV EAX,EBX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004bf7d6 CDQ */
    {   /* 004bf7d7 SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 004bf7d9 SAR EAX,0x1 */
    c->r[1] = c->r[3];  /* 004bf7db MOV ECX,EBX */
    {   /* 004bf7dd AND ECX,0x80000001 */
        uint32_t r_ = (c->r[1] & 0x80000001u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 004bf7e3 MOV dword ptr [ESP + 0x2c],EAX */
    if (!c->eflags_sf) { c->eip = 0x4bf7e7u; recomp_jump(c, 0x4bf7eeu); return; }  /* 004bf7e7 JNS 0x4bf7ee */
    c->eip = 0x4bf7e7u; recomp_jump(c, 0x4bf7e9u); return;
}
__attribute__((noinline)) void fn_004bf7e9(X86 *RECOMP_CTX c) {
    {   /* 004bf7e9 DEC ECX */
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
    {   /* 004bf7ea OR ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] | 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf7ed INC ECX */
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
    c->eip = 0x4bf7edu; recomp_jump(c, 0x4bf7eeu); return;
}
__attribute__((noinline)) void fn_004bf7ee(X86 *RECOMP_CTX c) {
    c->r[0] = imul2_32_f(c, c->r[0], 0x21u);  /* 004bf7ee IMUL EAX,EAX,0x21 */
    {   /* 004bf7f1 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 004bf7f3 SHL EAX,0x4 */
    {   /* 004bf7f6 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 004bf7f8 MOV dword ptr [ESP + 0x28],ECX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 004bf7fc MOV dword ptr [ESP + 0x30],EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 004bf800 MOV dword ptr [ESP + 0x18],EDI */
    c->eip = 0x4bf800u; recomp_jump(c, 0x4bf804u); return;
}
__attribute__((noinline)) void fn_004bf804(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004bf804 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 004bf808 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x11u;  /* 004bf80a MOV ECX,0x11 */
    {   /* 004bf80f DIV ECX */
        div32(c, (uint32_t)(c->r[1]), 0x4bf80fu);
        if (reob_fault) return;
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 004bf811 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[6] = c->r[0];  /* 004bf815 MOV ESI,EAX */
    c->r[6] = imul2_32_f(c, c->r[6], 0x21u);  /* 004bf817 IMUL ESI,ESI,0x21 */
    {   /* 004bf81a ADD ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    {   /* 004bf81c ADD ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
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
    {   /* 004bf81e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf820 CMP EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf823u; recomp_jump(c, 0x4bf834u); return; }  /* 004bf823 JNE 0x4bf834 */
    c->eip = 0x4bf823u; recomp_jump(c, 0x4bf825u); return;
}
__attribute__((noinline)) void fn_004bf825(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 004bf825 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = 0x1u;  /* 004bf829 MOV ECX,0x1 */
    {   /* 004bf82e CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x4bf830u; recomp_jump(c, 0x4bf834u); return; }  /* 004bf830 JNE 0x4bf834 */
    c->eip = 0x4bf830u; recomp_jump(c, 0x4bf832u); return;
}
__attribute__((noinline)) void fn_004bf832(X86 *RECOMP_CTX c) {
    {   /* 004bf832 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf832u; recomp_jump(c, 0x4bf834u); return;
}
__attribute__((noinline)) void fn_004bf834(X86 *RECOMP_CTX c) {
    {   /* 004bf834 CMP EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf837u; recomp_jump(c, 0x4bf840u); return; }  /* 004bf837 JNE 0x4bf840 */
    c->eip = 0x4bf837u; recomp_jump(c, 0x4bf839u); return;
}
__attribute__((noinline)) void fn_004bf839(X86 *RECOMP_CTX c) {
    {   /* 004bf839 CMP dword ptr [ESP + 0x28],0x1 */
        uint32_t ad_ = (c->r[4] + 0x28u);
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
    c->eip = 0x4bf83eu; recomp_jump(c, 0x4bf842u); return;  /* 004bf83e JMP 0x4bf842 */
}
__attribute__((noinline)) void fn_004bf840(X86 *RECOMP_CTX c) {
    {   /* 004bf840 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf840u; recomp_jump(c, 0x4bf842u); return;
}
__attribute__((noinline)) void fn_004bf842(X86 *RECOMP_CTX c) {
    if (!c->eflags_zf) { c->eip = 0x4bf842u; recomp_jump(c, 0x4bf8ecu); return; }  /* 004bf842 JNE 0x4bf8ec */
    c->eip = 0x4bf842u; recomp_jump(c, 0x4bf848u); return;
}
__attribute__((noinline)) void fn_004bf848(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 004bf848 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[0] + 0x24u));  /* 004bf84c MOV EDX,dword ptr [EAX + 0x24] */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 004bf84f MOV ECX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[1] + c->r[3] * 4u));  /* 004bf852 MOV EDX,dword ptr [ECX + EBX*0x4] */
    fpush(c, (double)rdf32((c->r[2] + c->r[7] + 0x8u)));  /* 004bf855 FLD float ptr [EDX + EDI*0x1 + 0x8] */
    {   /* 004bf859 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 004bf85d FLD float ptr [ESP + 0x10] */
    {   /* 004bf861 FISTP dword ptr [ESP + 0x20] */
        wr32((c->r[4] + 0x20u), (uint32_t)fist_i32(c));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 004bf865 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[0] + 0x24u));  /* 004bf869 MOV EDX,dword ptr [EAX + 0x24] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 004bf86c MOV EAX,dword ptr [EDX + 0x8] */
    c->r[1] = sar32_f(c, c->r[1], 0x3u);  /* 004bf86f SAR ECX,0x3 */
    wr32((c->r[4] + c->r[6] * 4u + 0xd00u), (uint32_t)(c->r[1]));  /* 004bf872 MOV dword ptr [ESP + ESI*0x4 + 0xd00],ECX */
    c->r[1] = rd32((c->r[0] + c->r[3] * 4u));  /* 004bf879 MOV ECX,dword ptr [EAX + EBX*0x4] */
    {   /* 004bf87c ADD ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 004bf87e CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf883u);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x4bf87eu; recomp_jump(c, 0x4bf883u); return;
}
__attribute__((noinline)) void fn_004bf883(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004bf883 FSTP ST0 */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004bf885 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004bf889 MOV EAX,dword ptr [ECX + 0x24] */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 004bf88c MOV EDX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[2] + c->r[3] * 4u));  /* 004bf88f MOV EAX,dword ptr [EDX + EBX*0x4] */
    fpush(c, (double)rdf32((c->r[0] + c->r[7])));  /* 004bf892 FLD float ptr [EAX + EDI*0x1] */
    c->r[6] = (c->r[6] + c->r[6] * 2u);  /* 004bf895 LEA ESI,dword ptr [ESI + ESI*0x2] */
    {   /* 004bf898 FMUL float ptr [0xa021d4] */
        double v_ = (double)rdf32(0xa021d4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 004bf89e MOV dword ptr [ESP + 0x10],ESI */
    {   /* 004bf8a2 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf8a7u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x4bf8a2u; recomp_jump(c, 0x4bf8a7u); return;
}
__attribute__((noinline)) void fn_004bf8a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004bf8a7 MOV ECX,dword ptr [ESP + 0x1c] */
    wr8((c->r[4] + c->r[6] + 0x38u), (uint8_t)((uint8_t)c->r[0]));  /* 004bf8ab MOV byte ptr [ESP + ESI*0x1 + 0x38],AL */
    c->r[6] = rd32((c->r[1] + 0x24u));  /* 004bf8af MOV ESI,dword ptr [ECX + 0x24] */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 004bf8b2 MOV EDX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[2] + c->r[3] * 4u));  /* 004bf8b5 MOV EAX,dword ptr [EDX + EBX*0x4] */
    { const uint32_t left_ = rd32((c->r[0] + c->r[7] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d4u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 004bf8c2 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf8c7u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x4bf8c2u; recomp_jump(c, 0x4bf8c7u); return;
}
__attribute__((noinline)) void fn_004bf8c7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004bf8c7 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + c->r[1] + 0x39u), (uint8_t)((uint8_t)c->r[0]));  /* 004bf8cb MOV byte ptr [ESP + ECX*0x1 + 0x39],AL */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 004bf8cf MOV EDX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[2] + c->r[3] * 4u));  /* 004bf8d2 MOV EAX,dword ptr [EDX + EBX*0x4] */
    { const uint32_t left_ = rd32((c->r[0] + c->r[7] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d4u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 004bf8df CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf8e4u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x4bf8dfu; recomp_jump(c, 0x4bf8e4u); return;
}
__attribute__((noinline)) void fn_004bf8e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004bf8e4 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + c->r[1] + 0x3au), (uint8_t)((uint8_t)c->r[0]));  /* 004bf8e8 MOV byte ptr [ESP + ECX*0x1 + 0x3a],AL */
    c->eip = 0x4bf8e8u; recomp_jump(c, 0x4bf8ecu); return;
}
__attribute__((noinline)) void fn_004bf8ec(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 004bf8ec MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 004bf8f0 INC EDX */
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
    {   /* 004bf8f1 ADD EDI,0xc */
        uint32_t a_ = c->r[7], b_ = 0xcu;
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
    {   /* 004bf8f4 CMP EDI,0xd8c */
        uint32_t a_ = c->r[7], b_ = 0xd8cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 004bf8fa MOV dword ptr [ESP + 0x18],EDX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bf8feu; recomp_jump(c, 0x4bf804u); return; }  /* 004bf8fe JL 0x4bf804 */
    c->eip = 0x4bf8feu; recomp_jump(c, 0x4bf904u); return;
}
__attribute__((noinline)) void fn_004bf904(X86 *RECOMP_CTX c) {
    {   /* 004bf904 INC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf905 CMP EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bf908u; recomp_jump(c, 0x4bf7d4u); return; }  /* 004bf908 JL 0x4bf7d4 */
    c->eip = 0x4bf908u; recomp_jump(c, 0x4bf90eu); return;
}
__attribute__((noinline)) void fn_004bf90e(X86 *RECOMP_CTX c) {
    {   /* 004bf90e PUSH 0xcc3 */
        uint32_t v_ = 0xcc3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x3cu);  /* 004bf913 LEA EDX,dword ptr [ESP + 0x3c] */
    {   /* 004bf917 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf918 PUSH 0x4c4d4e56 */
        uint32_t v_ = 0x4c4d4e56u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf91d CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf922u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4bf91du; recomp_jump(c, 0x4bf922u); return;
}
__attribute__((noinline)) void fn_004bf922(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xd0cu)));  /* 004bf922 FILD dword ptr [ESP + 0xd0c] */
    c->r[3] = rd32((c->r[4] + 0xd0cu));  /* 004bf929 MOV EBX,dword ptr [ESP + 0xd0c] */
    {   /* 004bf930 ADD ESP,0xc */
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
    {   /* 004bf933 FSTP float ptr [ESP + 0x1e08] */
        wrf32((c->r[4] + 0x1e08u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr8((c->r[4] + 0x17u), (uint8_t)(0x0u));  /* 004bf93a MOV byte ptr [ESP + 0x17],0x0 */
    {   /* 004bf93f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bf93fu; recomp_jump(c, 0x4bf941u); return;
}
__attribute__((noinline)) void fn_004bf941(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + c->r[1] * 4u + 0xd00u));  /* 004bf941 MOV ESI,dword ptr [ESP + ECX*0x4 + 0xd00] */
    c->r[0] = c->r[6];  /* 004bf948 MOV EAX,ESI */
    {   /* 004bf94a SUB EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004bf94c CDQ */
    {   /* 004bf94d XOR EAX,EDX */
        uint32_t r_ = (c->r[0] ^ c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf94f SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bf951 CMP EAX,0x80 */
        uint32_t a_ = c->r[0], b_ = 0x80u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 004bf956 MOV dword ptr [ESP + 0x20],ESI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bf95au; recomp_jump(c, 0x4bf976u); return; }  /* 004bf95a JL 0x4bf976 */
    c->eip = 0x4bf95au; recomp_jump(c, 0x4bf95cu); return;
}
__attribute__((noinline)) void fn_004bf95c(X86 *RECOMP_CTX c) {
    {   /* 004bf95c CMP ESI,EBX */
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
    wr8((c->r[4] + 0x17u), (uint8_t)(0x1u));  /* 004bf95e MOV byte ptr [ESP + 0x17],0x1 */
    c->r[6] = (c->r[4] + c->r[1] + 0x1e0cu);  /* 004bf963 LEA ESI,dword ptr [ESP + ECX*0x1 + 0x1e0c] */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x4bf96au; recomp_jump(c, 0x4bf971u); return; }  /* 004bf96a JLE 0x4bf971 */
    c->eip = 0x4bf96au; recomp_jump(c, 0x4bf96cu); return;
}
__attribute__((noinline)) void fn_004bf96c(X86 *RECOMP_CTX c) {
    wr8(c->r[6], (uint8_t)(0x7fu));  /* 004bf96c MOV byte ptr [ESI],0x7f */
    c->eip = 0x4bf96fu; recomp_jump(c, 0x4bf988u); return;  /* 004bf96f JMP 0x4bf988 */
}
__attribute__((noinline)) void fn_004bf971(X86 *RECOMP_CTX c) {
    wr8(c->r[6], (uint8_t)(0x81u));  /* 004bf971 MOV byte ptr [ESI],0x81 */
    c->eip = 0x4bf974u; recomp_jump(c, 0x4bf988u); return;  /* 004bf974 JMP 0x4bf988 */
}
__attribute__((noinline)) void fn_004bf976(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + c->r[1] * 4u + 0xd00u))) & 0xffu);  /* 004bf976 MOV AL,byte ptr [ESP + ECX*0x4 + 0xd00] */
    c->r[6] = (c->r[4] + c->r[1] + 0x1e0cu);  /* 004bf97d LEA ESI,dword ptr [ESP + ECX*0x1 + 0x1e0c] */
    {   /* 004bf984 SUB AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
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
    wr8(c->r[6], (uint8_t)((uint8_t)c->r[0]));  /* 004bf986 MOV byte ptr [ESI],AL */
    c->eip = 0x4bf986u; recomp_jump(c, 0x4bf988u); return;
}
__attribute__((noinline)) void fn_004bf988(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0x1u);  /* 004bf988 LEA EAX,dword ptr [ECX + 0x1] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 004bf98b MOV dword ptr [ESP + 0x30],EAX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004bf98f CDQ */
    c->r[7] = 0x21u;  /* 004bf990 MOV EDI,0x21 */
    {   /* 004bf995 IDIV EDI */
        idiv32(c, (uint32_t)(c->r[7]), 0x4bf995u);
        if (reob_fault) return;
    }
    {   /* 004bf997 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf999u; recomp_jump(c, 0x4bf9a4u); return; }  /* 004bf999 JNE 0x4bf9a4 */
    c->eip = 0x4bf999u; recomp_jump(c, 0x4bf99bu); return;
}
__attribute__((noinline)) void fn_004bf99b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + c->r[1] * 4u + 0xc80u));  /* 004bf99b MOV EBX,dword ptr [ESP + ECX*0x4 + 0xc80] */
    c->eip = 0x4bf9a2u; recomp_jump(c, 0x4bf9b7u); return;  /* 004bf9a2 JMP 0x4bf9b7 */
}
__attribute__((noinline)) void fn_004bf9a4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x17u))) & 0xffu);  /* 004bf9a4 MOV AL,byte ptr [ESP + 0x17] */
    {   /* 004bf9a8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bf9aau; recomp_jump(c, 0x4bf9b2u); return; }  /* 004bf9aa JNE 0x4bf9b2 */
    c->eip = 0x4bf9aau; recomp_jump(c, 0x4bf9acu); return;
}
__attribute__((noinline)) void fn_004bf9ac(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 004bf9ac MOV EBX,dword ptr [ESP + 0x20] */
    c->eip = 0x4bf9b0u; recomp_jump(c, 0x4bf9b7u); return;  /* 004bf9b0 JMP 0x4bf9b7 */
}
__attribute__((noinline)) void fn_004bf9b2(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[6]));  /* 004bf9b2 MOVSX ECX,byte ptr [ESI] */
    {   /* 004bf9b5 ADD EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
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
    c->eip = 0x4bf9b5u; recomp_jump(c, 0x4bf9b7u); return;
}
__attribute__((noinline)) void fn_004bf9b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 004bf9b7 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 004bf9bb CMP ECX,0x441 */
        uint32_t a_ = c->r[1], b_ = 0x441u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bf9c1u; recomp_jump(c, 0x4bf941u); return; }  /* 004bf9c1 JL 0x4bf941 */
    c->eip = 0x4bf9c1u; recomp_jump(c, 0x4bf9c7u); return;
}
__attribute__((noinline)) void fn_004bf9c7(X86 *RECOMP_CTX c) {
    {   /* 004bf9c7 PUSH 0x448 */
        uint32_t v_ = 0x448u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1e0cu);  /* 004bf9cc LEA EDX,dword ptr [ESP + 0x1e0c] */
    {   /* 004bf9d3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf9d4 PUSH 0x54474856 */
        uint32_t v_ = 0x54474856u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bf9d9 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bf9deu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4bf9d9u; recomp_jump(c, 0x4bf9deu); return;
}
__attribute__((noinline)) void fn_004bf9de(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x23u))) & 0xffu);  /* 004bf9de MOV AL,byte ptr [ESP + 0x23] */
    {   /* 004bf9e2 ADD ESP,0xc */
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
    {   /* 004bf9e5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf9e7u; recomp_jump(c, 0x4bfa3cu); return; }  /* 004bf9e7 JE 0x4bfa3c */
    c->eip = 0x4bf9e7u; recomp_jump(c, 0x4bf9e9u); return;
}
__attribute__((noinline)) void fn_004bf9e9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 004bf9e9 MOV ESI,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004bf9ed MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 004bf9f0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bf9f2u; recomp_jump(c, 0x4bf9fcu); return; }  /* 004bf9f2 JE 0x4bf9fc */
    c->eip = 0x4bf9f2u; recomp_jump(c, 0x4bf9f4u); return;
}
__attribute__((noinline)) void fn_004bf9f4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x9cu));  /* 004bf9f4 MOV EDI,dword ptr [EAX + 0x9c] */
    c->eip = 0x4bf9fau; recomp_jump(c, 0x4bfa0eu); return;  /* 004bf9fa JMP 0x4bfa0e */
}
__attribute__((noinline)) void fn_004bf9fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 004bf9fc MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 004bf9ff TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfa01u; recomp_jump(c, 0x4bfa0cu); return; }  /* 004bfa01 JE 0x4bfa0c */
    c->eip = 0x4bfa01u; recomp_jump(c, 0x4bfa03u); return;
}
__attribute__((noinline)) void fn_004bfa03(X86 *RECOMP_CTX c) {
    {   /* 004bfa03 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfa08u);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4bfa03u; recomp_jump(c, 0x4bfa08u); return;
}
__attribute__((noinline)) void fn_004bfa08(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004bfa08 MOV EDI,EAX */
    c->eip = 0x4bfa0au; recomp_jump(c, 0x4bfa0eu); return;  /* 004bfa0a JMP 0x4bfa0e */
}
__attribute__((noinline)) void fn_004bfa0c(X86 *RECOMP_CTX c) {
    {   /* 004bfa0c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bfa0cu; recomp_jump(c, 0x4bfa0eu); return;
}
__attribute__((noinline)) void fn_004bfa0e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 004bfa0e MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 004bfa11 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfa13u; recomp_jump(c, 0x4bfa1du); return; }  /* 004bfa13 JE 0x4bfa1d */
    c->eip = 0x4bfa13u; recomp_jump(c, 0x4bfa15u); return;
}
__attribute__((noinline)) void fn_004bfa15(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004bfa15 MOV EAX,dword ptr [EAX + 0x98] */
    c->eip = 0x4bfa1bu; recomp_jump(c, 0x4bfa2du); return;  /* 004bfa1b JMP 0x4bfa2d */
}
__attribute__((noinline)) void fn_004bfa1d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 004bfa1d MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 004bfa20 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfa22u; recomp_jump(c, 0x4bfa2bu); return; }  /* 004bfa22 JE 0x4bfa2b */
    c->eip = 0x4bfa22u; recomp_jump(c, 0x4bfa24u); return;
}
__attribute__((noinline)) void fn_004bfa24(X86 *RECOMP_CTX c) {
    {   /* 004bfa24 CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfa29u);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4bfa24u; recomp_jump(c, 0x4bfa29u); return;
}
__attribute__((noinline)) void fn_004bfa29(X86 *RECOMP_CTX c) {
    c->eip = 0x4bfa29u; recomp_jump(c, 0x4bfa2du); return;  /* 004bfa29 JMP 0x4bfa2d */
}
__attribute__((noinline)) void fn_004bfa2b(X86 *RECOMP_CTX c) {
    {   /* 004bfa2b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bfa2bu; recomp_jump(c, 0x4bfa2du); return;
}
__attribute__((noinline)) void fn_004bfa2d(X86 *RECOMP_CTX c) {
    {   /* 004bfa2d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfa2e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfa2f PUSH 0xa021e0 */
        uint32_t v_ = 0xa021e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfa34 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfa39u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4bfa34u; recomp_jump(c, 0x4bfa39u); return;
}
__attribute__((noinline)) void fn_004bfa39(X86 *RECOMP_CTX c) {
    {   /* 004bfa39 ADD ESP,0xc */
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
    c->eip = 0x4bfa39u; recomp_jump(c, 0x4bfa3cu); return;
}
__attribute__((noinline)) void fn_004bfa3c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004bfa3c MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 004bfa40 TEST byte ptr [ECX + 0x1c],0x2 */
        uint32_t r_ = (rd8((c->r[1] + 0x1cu)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfa44u; recomp_jump(c, 0x4bfb63u); return; }  /* 004bfa44 JE 0x4bfb63 */
    c->eip = 0x4bfa44u; recomp_jump(c, 0x4bfa4au); return;
}
__attribute__((noinline)) void fn_004bfa4a(X86 *RECOMP_CTX c) {
    {   /* 004bfa4a XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 004bfa4c MOV dword ptr [ESP + 0x10],ECX */
    c->eip = 0x4bfa4cu; recomp_jump(c, 0x4bfa50u); return;
}
__attribute__((noinline)) void fn_004bfa50(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 004bfa50 MOV EAX,ECX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004bfa52 CDQ */
    {   /* 004bfa53 SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 004bfa55 SAR EAX,0x1 */
    {   /* 004bfa57 AND ECX,0x80000001 */
        uint32_t r_ = (c->r[1] & 0x80000001u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 004bfa5d MOV dword ptr [ESP + 0x2c],EAX */
    if (!c->eflags_sf) { c->eip = 0x4bfa61u; recomp_jump(c, 0x4bfa68u); return; }  /* 004bfa61 JNS 0x4bfa68 */
    c->eip = 0x4bfa61u; recomp_jump(c, 0x4bfa63u); return;
}
__attribute__((noinline)) void fn_004bfa63(X86 *RECOMP_CTX c) {
    {   /* 004bfa63 DEC ECX */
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
    {   /* 004bfa64 OR ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] | 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bfa67 INC ECX */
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
    c->eip = 0x4bfa67u; recomp_jump(c, 0x4bfa68u); return;
}
__attribute__((noinline)) void fn_004bfa68(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bfa68 MOV ESI,EAX */
    c->r[6] = imul2_32_f(c, c->r[6], 0x21u);  /* 004bfa6a IMUL ESI,ESI,0x21 */
    {   /* 004bfa6d ADD ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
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
    c->r[6] = shl32_f(c, c->r[6], 0x4u);  /* 004bfa6f SHL ESI,0x4 */
    {   /* 004bfa72 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 004bfa74 MOV dword ptr [ESP + 0x28],ECX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 004bfa78 MOV dword ptr [ESP + 0x20],ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004bfa7c MOV dword ptr [ESP + 0x18],EAX */
    {   /* 004bfa80 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bfa80u; recomp_jump(c, 0x4bfa82u); return;
}
__attribute__((noinline)) void fn_004bfa82(X86 *RECOMP_CTX c) {
    {   /* 004bfa82 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x11u;  /* 004bfa84 MOV ECX,0x11 */
    {   /* 004bfa89 DIV ECX */
        div32(c, (uint32_t)(c->r[1]), 0x4bfa89u);
        if (reob_fault) return;
    }
    {   /* 004bfa8b XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 004bfa8d MOV ECX,EAX */
    c->r[1] = imul2_32_f(c, c->r[1], 0x21u);  /* 004bfa8f IMUL ECX,ECX,0x21 */
    {   /* 004bfa92 ADD ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 004bfa94 ADD ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    {   /* 004bfa96 CMP EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfa99u; recomp_jump(c, 0x4bfaaau); return; }  /* 004bfa99 JNE 0x4bfaaa */
    c->eip = 0x4bfa99u; recomp_jump(c, 0x4bfa9bu); return;
}
__attribute__((noinline)) void fn_004bfa9b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 004bfa9b MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[7] = 0x1u;  /* 004bfa9f MOV EDI,0x1 */
    {   /* 004bfaa4 CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x4bfaa6u; recomp_jump(c, 0x4bfaaau); return; }  /* 004bfaa6 JNE 0x4bfaaa */
    c->eip = 0x4bfaa6u; recomp_jump(c, 0x4bfaa8u); return;
}
__attribute__((noinline)) void fn_004bfaa8(X86 *RECOMP_CTX c) {
    {   /* 004bfaa8 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bfaa8u; recomp_jump(c, 0x4bfaaau); return;
}
__attribute__((noinline)) void fn_004bfaaa(X86 *RECOMP_CTX c) {
    {   /* 004bfaaa CMP EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfaadu; recomp_jump(c, 0x4bfab6u); return; }  /* 004bfaad JNE 0x4bfab6 */
    c->eip = 0x4bfaadu; recomp_jump(c, 0x4bfaafu); return;
}
__attribute__((noinline)) void fn_004bfaaf(X86 *RECOMP_CTX c) {
    {   /* 004bfaaf CMP dword ptr [ESP + 0x28],0x1 */
        uint32_t ad_ = (c->r[4] + 0x28u);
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
    c->eip = 0x4bfab4u; recomp_jump(c, 0x4bfab8u); return;  /* 004bfab4 JMP 0x4bfab8 */
}
__attribute__((noinline)) void fn_004bfab6(X86 *RECOMP_CTX c) {
    {   /* 004bfab6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bfab6u; recomp_jump(c, 0x4bfab8u); return;
}
__attribute__((noinline)) void fn_004bfab8(X86 *RECOMP_CTX c) {
    if (!c->eflags_zf) { c->eip = 0x4bfab8u; recomp_jump(c, 0x4bfb1eu); return; }  /* 004bfab8 JNE 0x4bfb1e */
    c->eip = 0x4bfab8u; recomp_jump(c, 0x4bfabau); return;
}
__attribute__((noinline)) void fn_004bfaba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 004bfaba MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[6] = rd32((c->r[2] + 0x24u));  /* 004bfabe MOV ESI,dword ptr [EDX + 0x24] */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004bfac1 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[7] = (c->r[1] + c->r[1] * 2u);  /* 004bfac4 LEA EDI,dword ptr [ECX + ECX*0x2] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004bfac7 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[0] + c->r[1] * 4u));  /* 004bfacb MOV EDX,dword ptr [EAX + ECX*0x4] */
    { const uint32_t left_ = rd32((c->r[2] + c->r[3]));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 004bfad7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfadcu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x4bfad7u; recomp_jump(c, 0x4bfadcu); return;
}
__attribute__((noinline)) void fn_004bfadc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004bfadc MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + c->r[7] + 0x38u), (uint8_t)((uint8_t)c->r[0]));  /* 004bfae0 MOV byte ptr [ESP + EDI*0x1 + 0x38],AL */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004bfae4 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32((c->r[0] + c->r[1] * 4u));  /* 004bfae7 MOV EDX,dword ptr [EAX + ECX*0x4] */
    { const uint32_t left_ = rd32((c->r[2] + c->r[3] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 004bfaf4 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfaf9u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x4bfaf4u; recomp_jump(c, 0x4bfaf9u); return;
}
__attribute__((noinline)) void fn_004bfaf9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004bfaf9 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + c->r[7] + 0x39u), (uint8_t)((uint8_t)c->r[0]));  /* 004bfafd MOV byte ptr [ESP + EDI*0x1 + 0x39],AL */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004bfb01 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32((c->r[0] + c->r[1] * 4u));  /* 004bfb04 MOV EDX,dword ptr [EAX + ECX*0x4] */
    { const uint32_t left_ = rd32((c->r[2] + c->r[3] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa021d8u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 004bfb11 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfb16u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x4bfb11u; recomp_jump(c, 0x4bfb16u); return;
}
__attribute__((noinline)) void fn_004bfb16(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 004bfb16 MOV ESI,dword ptr [ESP + 0x20] */
    wr8((c->r[4] + c->r[7] + 0x3au), (uint8_t)((uint8_t)c->r[0]));  /* 004bfb1a MOV byte ptr [ESP + EDI*0x1 + 0x3a],AL */
    c->eip = 0x4bfb1au; recomp_jump(c, 0x4bfb1eu); return;
}
__attribute__((noinline)) void fn_004bfb1e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004bfb1e MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 004bfb22 INC EAX */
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
    {   /* 004bfb23 ADD EBX,0x10 */
        uint32_t a_ = c->r[3], b_ = 0x10u;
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
    {   /* 004bfb26 CMP EBX,0x1210 */
        uint32_t a_ = c->r[3], b_ = 0x1210u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004bfb2c MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bfb30u; recomp_jump(c, 0x4bfa82u); return; }  /* 004bfb30 JL 0x4bfa82 */
    c->eip = 0x4bfb30u; recomp_jump(c, 0x4bfb36u); return;
}
__attribute__((noinline)) void fn_004bfb36(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004bfb36 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004bfb3a INC ECX */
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
    {   /* 004bfb3b CMP ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 004bfb3e MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bfb42u; recomp_jump(c, 0x4bfa50u); return; }  /* 004bfb42 JL 0x4bfa50 */
    c->eip = 0x4bfb42u; recomp_jump(c, 0x4bfb48u); return;
}
__attribute__((noinline)) void fn_004bfb48(X86 *RECOMP_CTX c) {
    {   /* 004bfb48 PUSH 0xcc3 */
        uint32_t v_ = 0xcc3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x3cu);  /* 004bfb4d LEA EAX,dword ptr [ESP + 0x3c] */
    {   /* 004bfb51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfb52 PUSH 0x524c4356 */
        uint32_t v_ = 0x524c4356u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfb57 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfb5cu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4bfb57u; recomp_jump(c, 0x4bfb5cu); return;
}
__attribute__((noinline)) void fn_004bfb5c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 004bfb5c MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 004bfb60 ADD ESP,0xc */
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
    c->eip = 0x4bfb60u; recomp_jump(c, 0x4bfb63u); return;
}
__attribute__((noinline)) void fn_004bfb63(X86 *RECOMP_CTX c) {
    {   /* 004bfb63 TEST byte ptr [ECX + 0x1c],0x4 */
        uint32_t r_ = (rd8((c->r[1] + 0x1cu)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfb67u; recomp_jump(c, 0x4bfcf9u); return; }  /* 004bfb67 JE 0x4bfcf9 */
    c->eip = 0x4bfb67u; recomp_jump(c, 0x4bfb6du); return;
}
__attribute__((noinline)) void fn_004bfb6d(X86 *RECOMP_CTX c) {
    {   /* 004bfb6d CALL 0x4b88e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfb72u);
        recomp_call(c, 0x4b88e0u);
    }
    c->eip = 0x4bfb6du; recomp_jump(c, 0x4bfb72u); return;
}
__attribute__((noinline)) void fn_004bfb72(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 004bfb72 MOV dword ptr [ESP + 0x10],0x0 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x20u));  /* 004bfb7a MOV dword ptr [ESP + 0x18],0x20 */
    c->eip = 0x4bfb7au; recomp_jump(c, 0x4bfb82u); return;
}
__attribute__((noinline)) void fn_004bfb82(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004bfb82 MOV EDI,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 004bfb86 MOV ECX,dword ptr [EDI + 0x24] */
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 004bfb89 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[0] = (c->r[6] + c->r[1]);  /* 004bfb8d LEA EAX,dword ptr [ESI + ECX*0x1] */
    c->r[1] = rd32(c->r[0]);  /* 004bfb90 MOV ECX,dword ptr [EAX] */
    {   /* 004bfb92 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfb94u; recomp_jump(c, 0x4bfbcau); return; }  /* 004bfb94 JE 0x4bfbca */
    c->eip = 0x4bfb94u; recomp_jump(c, 0x4bfb96u); return;
}
__attribute__((noinline)) void fn_004bfb96(X86 *RECOMP_CTX c) {
    {   /* 004bfb96 CMP ECX,dword ptr [0xadb06c] */
        uint32_t a_ = c->r[1], b_ = rd32(0xadb06cu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfb9cu; recomp_jump(c, 0x4bfbcau); return; }  /* 004bfb9c JE 0x4bfbca */
    c->eip = 0x4bfb9cu; recomp_jump(c, 0x4bfb9eu); return;
}
__attribute__((noinline)) void fn_004bfb9e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 004bfb9e MOV DL,byte ptr [ESP + 0x10] */
    wr8((c->r[4] + 0x24u), (uint8_t)((uint8_t)c->r[2]));  /* 004bfba2 MOV byte ptr [ESP + 0x24],DL */
    {   /* 004bfba6 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 004bfba8 LEA EDX,dword ptr [ESP + 0x24] */
    c->r[0] = c->r[1];  /* 004bfbac MOV EAX,ECX */
    wr16((c->r[4] + 0x2au), (uint16_t)(0xffffu));  /* 004bfbae MOV word ptr [ESP + 0x2a],0xffff */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 004bfbb5 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 004bfbb8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfbb9 PUSH 0x54585442 */
        uint32_t v_ = 0x54585442u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 004bfbbe MOV dword ptr [ESP + 0x2c],ECX */
    {   /* 004bfbc2 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfbc7u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4bfbc2u; recomp_jump(c, 0x4bfbc7u); return;
}
__attribute__((noinline)) void fn_004bfbc7(X86 *RECOMP_CTX c) {
    {   /* 004bfbc7 ADD ESP,0xc */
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
    c->eip = 0x4bfbc7u; recomp_jump(c, 0x4bfbcau); return;
}
__attribute__((noinline)) void fn_004bfbca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 004bfbca MOV EAX,dword ptr [EDI + 0x24] */
    c->r[1] = rd32((c->r[6] + c->r[0] + 0x10u));  /* 004bfbcd MOV ECX,dword ptr [ESI + EAX*0x1 + 0x10] */
    {   /* 004bfbd1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfbd3u; recomp_jump(c, 0x4bfcd8u); return; }  /* 004bfbd3 JE 0x4bfcd8 */
    c->eip = 0x4bfbd3u; recomp_jump(c, 0x4bfbd9u); return;
}
__attribute__((noinline)) void fn_004bfbd9(X86 *RECOMP_CTX c) {
    {   /* 004bfbd9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bfbdbu; recomp_jump(c, 0x4bfbe0u); return;  /* 004bfbdb JMP 0x4bfbe0 */
}
__attribute__((noinline)) void fn_004bfbe0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004bfbe0 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004bfbe4 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[1] + 0x24u));  /* 004bfbe8 MOV EDX,dword ptr [ECX + 0x24] */
    c->r[1] = rd32((c->r[0] + c->r[2] + 0x10u));  /* 004bfbeb MOV ECX,dword ptr [EAX + EDX*0x1 + 0x10] */
    c->r[0] = rd32((c->r[1] + c->r[3] * 4u));  /* 004bfbef MOV EAX,dword ptr [ECX + EBX*0x4] */
    {   /* 004bfbf2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfbf4u; recomp_jump(c, 0x4bfcceu); return; }  /* 004bfbf4 JE 0x4bfcce */
    c->eip = 0x4bfbf4u; recomp_jump(c, 0x4bfbfau); return;
}
__attribute__((noinline)) void fn_004bfbfa(X86 *RECOMP_CTX c) {
    {   /* 004bfbfa CMP EAX,dword ptr [0xadb06c] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadb06cu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 004bfc00 MOV DL,byte ptr [ESP + 0x10] */
    wr8((c->r[4] + 0x34u), (uint8_t)((uint8_t)c->r[2]));  /* 004bfc04 MOV byte ptr [ESP + 0x34],DL */
    wr16((c->r[4] + 0x36u), (uint16_t)((uint16_t)c->r[3]));  /* 004bfc08 MOV word ptr [ESP + 0x36],BX */
    if (c->eflags_zf) { c->eip = 0x4bfc0du; recomp_jump(c, 0x4bfc14u); return; }  /* 004bfc0d JE 0x4bfc14 */
    c->eip = 0x4bfc0du; recomp_jump(c, 0x4bfc0fu); return;
}
__attribute__((noinline)) void fn_004bfc0f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 004bfc0f MOV EAX,dword ptr [EAX + 0xc] */
    c->eip = 0x4bfc12u; recomp_jump(c, 0x4bfc16u); return;  /* 004bfc12 JMP 0x4bfc16 */
}
__attribute__((noinline)) void fn_004bfc14(X86 *RECOMP_CTX c) {
    {   /* 004bfc14 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bfc14u; recomp_jump(c, 0x4bfc16u); return;
}
__attribute__((noinline)) void fn_004bfc16(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 004bfc16 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 004bfc1a PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x34u);  /* 004bfc1c LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 004bfc20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfc21 PUSH 0x54585441 */
        uint32_t v_ = 0x54585441u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfc26 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfc2bu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4bfc26u; recomp_jump(c, 0x4bfc2bu); return;
}
__attribute__((noinline)) void fn_004bfc2b(X86 *RECOMP_CTX c) {
    {   /* 004bfc2b ADD ESP,0xc */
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
    {   /* 004bfc2e XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bfc30 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4bfc30u; recomp_jump(c, 0x4bfc32u); return;
}
__attribute__((noinline)) void fn_004bfc32(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004bfc32 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 004bfc36 MOV EAX,dword ptr [ECX + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 004bfc39 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[2] + c->r[0] + 0x20u));  /* 004bfc3d MOV ECX,dword ptr [EDX + EAX*0x1 + 0x20] */
    {   /* 004bfc41 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfc43u; recomp_jump(c, 0x4bfc8fu); return; }  /* 004bfc43 JE 0x4bfc8f */
    c->eip = 0x4bfc43u; recomp_jump(c, 0x4bfc45u); return;
}
__attribute__((noinline)) void fn_004bfc45(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 004bfc45 MOV CL,byte ptr [ESP + 0x10] */
    {   /* 004bfc49 CMP CL,0x4 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4bfc4cu; recomp_jump(c, 0x4bfca7u); return; }  /* 004bfc4c JAE 0x4bfca7 */
    c->eip = 0x4bfc4cu; recomp_jump(c, 0x4bfc4eu); return;
}
__attribute__((noinline)) void fn_004bfc4e(X86 *RECOMP_CTX c) {
    {   /* 004bfc4e CMP SI,0x121 */
        uint32_t a_ = (uint16_t)c->r[6], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4bfc53u; recomp_jump(c, 0x4bfca7u); return; }  /* 004bfc53 JAE 0x4bfca7 */
    c->eip = 0x4bfc53u; recomp_jump(c, 0x4bfc55u); return;
}
__attribute__((noinline)) void fn_004bfc55(X86 *RECOMP_CTX c) {
    {   /* 004bfc55 CMP BX,0x8 */
        uint32_t a_ = (uint16_t)c->r[3], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4bfc59u; recomp_jump(c, 0x4bfca7u); return; }  /* 004bfc59 JAE 0x4bfca7 */
    c->eip = 0x4bfc59u; recomp_jump(c, 0x4bfc5bu); return;
}
__attribute__((noinline)) void fn_004bfc5b(X86 *RECOMP_CTX c) {
    {   /* 004bfc5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfc5du; recomp_jump(c, 0x4bfca7u); return; }  /* 004bfc5d JE 0x4bfca7 */
    c->eip = 0x4bfc5du; recomp_jump(c, 0x4bfc5fu); return;
}
__attribute__((noinline)) void fn_004bfc5f(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[1]);  /* 004bfc5f MOVZX ECX,CL */
    c->r[0] = rd32((c->r[0] + c->r[1] * 4u + 0x40u));  /* 004bfc62 MOV EAX,dword ptr [EAX + ECX*0x4 + 0x40] */
    {   /* 004bfc66 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfc68u; recomp_jump(c, 0x4bfca7u); return; }  /* 004bfc68 JE 0x4bfca7 */
    c->eip = 0x4bfc68u; recomp_jump(c, 0x4bfc6au); return;
}
__attribute__((noinline)) void fn_004bfc6a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[6]);  /* 004bfc6a MOVZX EDX,SI */
    c->r[2] = rd32((c->r[0] + c->r[2] * 4u));  /* 004bfc6d MOV EDX,dword ptr [EAX + EDX*0x4] */
    c->r[1] = (uint32_t)((uint16_t)c->r[3]);  /* 004bfc70 MOVZX ECX,BX */
    fpush(c, (double)rdf32((c->r[2] + c->r[1] * 4u)));  /* 004bfc73 FLD float ptr [EDX + ECX*0x4] */
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 004bfc76 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004bfc7c FNSTSW AX */
    {   /* 004bfc7e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfc81u; recomp_jump(c, 0x4bfca5u); return; }  /* 004bfc81 JNE 0x4bfca5 */
    c->eip = 0x4bfc81u; recomp_jump(c, 0x4bfc83u); return;
}
__attribute__((noinline)) void fn_004bfc83(X86 *RECOMP_CTX c) {
    {   /* 004bfc83 FSTP float ptr [ESP + EDI*0x8 + 0x3c] */
        wrf32((c->r[4] + c->r[7] * 8u + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr16((c->r[4] + c->r[7] * 8u + 0x38u), (uint16_t)((uint16_t)c->r[6]));  /* 004bfc87 MOV word ptr [ESP + EDI*0x8 + 0x38],SI */
    {   /* 004bfc8c INC EDI */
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
    c->eip = 0x4bfc8du; recomp_jump(c, 0x4bfca7u); return;  /* 004bfc8d JMP 0x4bfca7 */
}
__attribute__((noinline)) void fn_004bfc8f(X86 *RECOMP_CTX c) {
    {   /* 004bfc8f PUSH 0x8bb */
        uint32_t v_ = 0x8bbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfc94 PUSH 0xa01d10 */
        uint32_t v_ = 0xa01d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfc99 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfc9b CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfca0u);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x4bfc9bu; recomp_jump(c, 0x4bfca0u); return;
}
__attribute__((noinline)) void fn_004bfca0(X86 *RECOMP_CTX c) {
    {   /* 004bfca0 ADD ESP,0xc */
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
    c->eip = 0x4bfca3u; recomp_jump(c, 0x4bfca7u); return;  /* 004bfca3 JMP 0x4bfca7 */
}
__attribute__((noinline)) void fn_004bfca5(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004bfca5 FSTP ST0 */
    c->eip = 0x4bfca5u; recomp_jump(c, 0x4bfca7u); return;
}
__attribute__((noinline)) void fn_004bfca7(X86 *RECOMP_CTX c) {
    {   /* 004bfca7 INC ESI */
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
    {   /* 004bfca8 CMP ESI,0x121 */
        uint32_t a_ = c->r[6], b_ = 0x121u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bfcaeu; recomp_jump(c, 0x4bfc32u); return; }  /* 004bfcae JL 0x4bfc32 */
    c->eip = 0x4bfcaeu; recomp_jump(c, 0x4bfcb0u); return;
}
__attribute__((noinline)) void fn_004bfcb0(X86 *RECOMP_CTX c) {
    {   /* 004bfcb0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfcb2u; recomp_jump(c, 0x4bfcceu); return; }  /* 004bfcb2 JE 0x4bfcce */
    c->eip = 0x4bfcb2u; recomp_jump(c, 0x4bfcb4u); return;
}
__attribute__((noinline)) void fn_004bfcb4(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7] * 8u;  /* 004bfcb4 LEA EAX,dword ptr [EDI*0x8] */
    {   /* 004bfcbb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x3cu);  /* 004bfcbc LEA ECX,dword ptr [ESP + 0x3c] */
    {   /* 004bfcc0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfcc1 PUSH 0x54585456 */
        uint32_t v_ = 0x54585456u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfcc6 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfccbu);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4bfcc6u; recomp_jump(c, 0x4bfccbu); return;
}
__attribute__((noinline)) void fn_004bfccb(X86 *RECOMP_CTX c) {
    {   /* 004bfccb ADD ESP,0xc */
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
    c->eip = 0x4bfccbu; recomp_jump(c, 0x4bfcceu); return;
}
__attribute__((noinline)) void fn_004bfcce(X86 *RECOMP_CTX c) {
    {   /* 004bfcce INC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bfccf CMP EBX,0x8 */
        uint32_t a_ = c->r[3], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bfcd2u; recomp_jump(c, 0x4bfbe0u); return; }  /* 004bfcd2 JL 0x4bfbe0 */
    c->eip = 0x4bfcd2u; recomp_jump(c, 0x4bfcd8u); return;
}
__attribute__((noinline)) void fn_004bfcd8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004bfcd8 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004bfcdc MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 004bfce0 ADD EAX,0x4 */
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
    {   /* 004bfce3 INC ESI */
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
    {   /* 004bfce4 CMP EAX,0x30 */
        uint32_t a_ = c->r[0], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 004bfce7 MOV dword ptr [ESP + 0x10],ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004bfceb MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4bfcefu; recomp_jump(c, 0x4bfb82u); return; }  /* 004bfcef JL 0x4bfb82 */
    c->eip = 0x4bfcefu; recomp_jump(c, 0x4bfcf5u); return;
}
__attribute__((noinline)) void fn_004bfcf5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004bfcf5 MOV ECX,dword ptr [ESP + 0x1c] */
    c->eip = 0x4bfcf5u; recomp_jump(c, 0x4bfcf9u); return;
}
__attribute__((noinline)) void fn_004bfcf9(X86 *RECOMP_CTX c) {
    {   /* 004bfcf9 CALL 0x4650c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfcfeu);
        recomp_call(c, 0x4650c0u);
    }
    c->eip = 0x4bfcf9u; recomp_jump(c, 0x4bfcfeu); return;
}
__attribute__((noinline)) void fn_004bfcfe(X86 *RECOMP_CTX c) {
    {   /* 004bfcfe CALL 0x464710 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfd03u);
        recomp_call(c, 0x464710u);
    }
    c->eip = 0x4bfcfeu; recomp_jump(c, 0x4bfd03u); return;
}
__attribute__((noinline)) void fn_004bfd03(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2254u));  /* 004bfd03 MOV ECX,dword ptr [ESP + 0x2254] */
    {   /* 004bfd0a CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfd0fu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x4bfd0au; recomp_jump(c, 0x4bfd0fu); return;
}
__attribute__((noinline)) void fn_004bfd0f(X86 *RECOMP_CTX c) {
    {   /* 004bfd0f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bfd10 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004bfd11 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 004bfd12 MOV ESP,EBP */
    {   /* 004bfd14 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004bfd15 RET */
}
__attribute__((noinline)) void fn_004bfd20(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[1] + 0x28u)));  /* 004bfd20 MOVZX EAX,byte ptr [ECX + 0x28] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004bfd24 RET */
}
__attribute__((noinline)) void fn_004bfd30(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x2bu))) & 0xffu);  /* 004bfd30 MOV AL,byte ptr [ECX + 0x2b] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004bfd33 RET */
}
__attribute__((noinline)) void fn_004bfd40(X86 *RECOMP_CTX c) {
    {   /* 004bfd40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004bfd41 MOV ESI,ECX */
    {   /* 004bfd43 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x24u));  /* 004bfd44 MOV EDI,dword ptr [ESI + 0x24] */
    {   /* 004bfd47 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfd49u; recomp_jump(c, 0x4bfd6cu); return; }  /* 004bfd49 JE 0x4bfd6c */
    c->eip = 0x4bfd49u; recomp_jump(c, 0x4bfd4bu); return;
}
__attribute__((noinline)) void fn_004bfd4b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 004bfd4b LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 004bfd4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfd4f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x4bfd55u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4bfd4fu; recomp_jump(c, 0x4bfd55u); return;
}
__attribute__((noinline)) void fn_004bfd55(X86 *RECOMP_CTX c) {
    {   /* 004bfd55 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfd57u; recomp_jump(c, 0x4bfd65u); return; }  /* 004bfd57 JNE 0x4bfd65 */
    c->eip = 0x4bfd57u; recomp_jump(c, 0x4bfd59u); return;
}
__attribute__((noinline)) void fn_004bfd59(X86 *RECOMP_CTX c) {
    {   /* 004bfd59 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfd5bu; recomp_jump(c, 0x4bfd65u); return; }  /* 004bfd5b JE 0x4bfd65 */
    c->eip = 0x4bfd5bu; recomp_jump(c, 0x4bfd5du); return;
}
__attribute__((noinline)) void fn_004bfd5d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004bfd5d MOV EDX,dword ptr [EDI] */
    {   /* 004bfd5f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004bfd61 MOV ECX,EDI */
    {   /* 004bfd63 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x4bfd65u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4bfd63u; recomp_jump(c, 0x4bfd65u); return;
}
__attribute__((noinline)) void fn_004bfd65(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x24u), (uint32_t)(0x0u));  /* 004bfd65 MOV dword ptr [ESI + 0x24],0x0 */
    c->eip = 0x4bfd65u; recomp_jump(c, 0x4bfd6cu); return;
}
__attribute__((noinline)) void fn_004bfd6c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1eu) & 0xffu);  /* 004bfd6c MOV AL,0x1e */
    {   /* 004bfd6e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + 0x28u), (uint8_t)(0x2u));  /* 004bfd6f MOV byte ptr [ESI + 0x28],0x2 */
    wr8((c->r[6] + 0x29u), (uint8_t)((uint8_t)c->r[0]));  /* 004bfd73 MOV byte ptr [ESI + 0x29],AL */
    wr8((c->r[6] + 0x2au), (uint8_t)((uint8_t)c->r[0]));  /* 004bfd76 MOV byte ptr [ESI + 0x2a],AL */
    wr8((c->r[6] + 0x2bu), (uint8_t)((uint8_t)c->r[0]));  /* 004bfd79 MOV byte ptr [ESI + 0x2b],AL */
    c->r[1] = c->r[6];  /* 004bfd7c MOV ECX,ESI */
    {   /* 004bfd7e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4bfd7fu; recomp_jump(c, 0x465810u); return;  /* 004bfd7f JMP 0x465810 */
}
__attribute__((noinline)) void fn_004bfd90(X86 *RECOMP_CTX c) {
    {   /* 004bfd90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfd91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004bfd92 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x24u));  /* 004bfd94 MOV ESI,dword ptr [EDI + 0x24] */
    {   /* 004bfd97 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfd99u; recomp_jump(c, 0x4bfdbcu); return; }  /* 004bfd99 JE 0x4bfdbc */
    c->eip = 0x4bfd99u; recomp_jump(c, 0x4bfd9bu); return;
}
__attribute__((noinline)) void fn_004bfd9b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 004bfd9b LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 004bfd9e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfd9f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x4bfda5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4bfd9fu; recomp_jump(c, 0x4bfda5u); return;
}
__attribute__((noinline)) void fn_004bfda5(X86 *RECOMP_CTX c) {
    {   /* 004bfda5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfda7u; recomp_jump(c, 0x4bfdb5u); return; }  /* 004bfda7 JNE 0x4bfdb5 */
    c->eip = 0x4bfda7u; recomp_jump(c, 0x4bfda9u); return;
}
__attribute__((noinline)) void fn_004bfda9(X86 *RECOMP_CTX c) {
    {   /* 004bfda9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfdabu; recomp_jump(c, 0x4bfdb5u); return; }  /* 004bfdab JE 0x4bfdb5 */
    c->eip = 0x4bfdabu; recomp_jump(c, 0x4bfdadu); return;
}
__attribute__((noinline)) void fn_004bfdad(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004bfdad MOV EDX,dword ptr [ESI] */
    {   /* 004bfdaf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004bfdb1 MOV ECX,ESI */
    {   /* 004bfdb3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x4bfdb5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4bfdb3u; recomp_jump(c, 0x4bfdb5u); return;
}
__attribute__((noinline)) void fn_004bfdb5(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x24u), (uint32_t)(0x0u));  /* 004bfdb5 MOV dword ptr [EDI + 0x24],0x0 */
    c->eip = 0x4bfdb5u; recomp_jump(c, 0x4bfdbcu); return;
}
__attribute__((noinline)) void fn_004bfdbc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x2cu);  /* 004bfdbc LEA ECX,dword ptr [EDI + 0x2c] */
    {   /* 004bfdbf CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfdc4u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x4bfdbfu; recomp_jump(c, 0x4bfdc4u); return;
}
__attribute__((noinline)) void fn_004bfdc4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004bfdc4 MOV ECX,EDI */
    {   /* 004bfdc6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bfdc7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4bfdc8u; recomp_jump(c, 0x465820u); return;  /* 004bfdc8 JMP 0x465820 */
}
__attribute__((noinline)) void fn_004bfdd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004bfdd0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004bfdd4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfdd5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfdd6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfdd8 PUSH 0xab1974 */
        uint32_t v_ = 0xab1974u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfddd PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfde2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfde4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004bfde5 MOV EDI,ECX */
    {   /* 004bfde7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfdecu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4bfde7u; recomp_jump(c, 0x4bfdecu); return;
}
__attribute__((noinline)) void fn_004bfdec(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004bfdec MOV ESI,EAX */
    {   /* 004bfdee ADD ESP,0x14 */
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
    {   /* 004bfdf1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfdf3u; recomp_jump(c, 0x4bfe43u); return; }  /* 004bfdf3 JE 0x4bfe43 */
    c->eip = 0x4bfdf3u; recomp_jump(c, 0x4bfdf5u); return;
}
__attribute__((noinline)) void fn_004bfdf5(X86 *RECOMP_CTX c) {
    {   /* 004bfdf5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[7] + 0x2cu);  /* 004bfdf6 LEA EBX,dword ptr [EDI + 0x2c] */
    c->r[1] = c->r[3];  /* 004bfdf9 MOV ECX,EBX */
    {   /* 004bfdfb CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfe00u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x4bfdfbu; recomp_jump(c, 0x4bfe00u); return;
}
__attribute__((noinline)) void fn_004bfe00(X86 *RECOMP_CTX c) {
    {   /* 004bfe00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004bfe01 MOV ECX,EDI */
    {   /* 004bfe03 CALL 0x464d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfe08u);
        recomp_call(c, 0x464d10u);
    }
    c->eip = 0x4bfe03u; recomp_jump(c, 0x4bfe08u); return;
}
__attribute__((noinline)) void fn_004bfe08(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x28u);  /* 004bfe08 LEA ECX,dword ptr [ESI + 0x28] */
    {   /* 004bfe0b ADD ESI,0x2c */
        uint32_t a_ = c->r[6], b_ = 0x2cu;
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
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(c->r[1])) & 0xffffu);  /* 004bfe0e MOV AX,word ptr [ECX] */
    c->r[2] = (c->r[7] + 0x28u);  /* 004bfe11 LEA EDX,dword ptr [EDI + 0x28] */
    wr16(c->r[2], (uint16_t)((uint16_t)c->r[0]));  /* 004bfe14 MOV word ptr [EDX],AX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[1] + 0x2u))) & 0xffu);  /* 004bfe17 MOV CL,byte ptr [ECX + 0x2] */
    wr8((c->r[2] + 0x2u), (uint8_t)((uint8_t)c->r[1]));  /* 004bfe1a MOV byte ptr [EDX + 0x2],CL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0xffffffffu))) & 0xffu);  /* 004bfe1d MOV DL,byte ptr [ESI + -0x1] */
    wr8((c->r[7] + 0x2bu), (uint8_t)((uint8_t)c->r[2]));  /* 004bfe20 MOV byte ptr [EDI + 0x2b],DL */
    if (c->eflags_zf) { c->eip = 0x4bfe23u; recomp_jump(c, 0x4bfe42u); return; }  /* 004bfe23 JE 0x4bfe42 */
    c->eip = 0x4bfe23u; recomp_jump(c, 0x4bfe25u); return;
}
__attribute__((noinline)) void fn_004bfe25(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004bfe25 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004bfe28 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfe2au; recomp_jump(c, 0x4bfe31u); return; }  /* 004bfe2a JNE 0x4bfe31 */
    c->eip = 0x4bfe2au; recomp_jump(c, 0x4bfe2cu); return;
}
__attribute__((noinline)) void fn_004bfe2c(X86 *RECOMP_CTX c) {
    {   /* 004bfe2c CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x4bfe2fu; recomp_jump(c, 0x4bfe42u); return; }  /* 004bfe2f JE 0x4bfe42 */
    c->eip = 0x4bfe2fu; recomp_jump(c, 0x4bfe31u); return;
}
__attribute__((noinline)) void fn_004bfe31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004bfe31 MOV EAX,dword ptr [ESI] */
    {   /* 004bfe33 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004bfe34 MOV ECX,EBX */
    {   /* 004bfe36 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfe3bu);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x4bfe36u; recomp_jump(c, 0x4bfe3bu); return;
}
__attribute__((noinline)) void fn_004bfe3b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004bfe3b MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 004bfe3e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfe40u; recomp_jump(c, 0x4bfe25u); return; }  /* 004bfe40 JNE 0x4bfe25 */
    c->eip = 0x4bfe40u; recomp_jump(c, 0x4bfe42u); return;
}
__attribute__((noinline)) void fn_004bfe42(X86 *RECOMP_CTX c) {
    {   /* 004bfe42 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x4bfe42u; recomp_jump(c, 0x4bfe43u); return;
}
__attribute__((noinline)) void fn_004bfe43(X86 *RECOMP_CTX c) {
    {   /* 004bfe43 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bfe44 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004bfe45 RET 0x4 */
}
__attribute__((noinline)) void fn_004bfe50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004bfe50 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004bfe54 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfe55 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfe56 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfe58 PUSH 0xab1974 */
        uint32_t v_ = 0xab1974u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfe5d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfe62 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfe64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 004bfe65 MOV EBP,ECX */
    {   /* 004bfe67 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfe6cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4bfe67u; recomp_jump(c, 0x4bfe6cu); return;
}
__attribute__((noinline)) void fn_004bfe6c(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 004bfe6c MOV EBX,EAX */
    {   /* 004bfe6e ADD ESP,0x14 */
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
    {   /* 004bfe71 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfe73u; recomp_jump(c, 0x4bfe81u); return; }  /* 004bfe73 JE 0x4bfe81 */
    c->eip = 0x4bfe73u; recomp_jump(c, 0x4bfe75u); return;
}
__attribute__((noinline)) void fn_004bfe75(X86 *RECOMP_CTX c) {
    {   /* 004bfe75 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004bfe76 MOV ECX,EBP */
    {   /* 004bfe78 CALL 0x464dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfe7du);
        recomp_call(c, 0x464dc0u);
    }
    c->eip = 0x4bfe78u; recomp_jump(c, 0x4bfe7du); return;
}
__attribute__((noinline)) void fn_004bfe7d(X86 *RECOMP_CTX c) {
    {   /* 004bfe7d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfe7fu; recomp_jump(c, 0x4bfe88u); return; }  /* 004bfe7f JE 0x4bfe88 */
    c->eip = 0x4bfe7fu; recomp_jump(c, 0x4bfe81u); return;
}
__attribute__((noinline)) void fn_004bfe81(X86 *RECOMP_CTX c) {
    {   /* 004bfe81 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004bfe82 MOV AL,0x1 */
    {   /* 004bfe84 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004bfe85 RET 0x4 */
}
__attribute__((noinline)) void fn_004bfe88(X86 *RECOMP_CTX c) {
    {   /* 004bfe88 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfe89 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0x3u;  /* 004bfe8a MOV ECX,0x3 */
    c->r[7] = (c->r[3] + 0x28u);  /* 004bfe8f LEA EDI,dword ptr [EBX + 0x28] */
    c->r[6] = (c->r[5] + 0x28u);  /* 004bfe92 LEA ESI,dword ptr [EBP + 0x28] */
    {   /* 004bfe95 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repe_cmpsb(c);  /* 004bfe97 CMPSB.REPE */
    if (c->eflags_zf) { c->eip = 0x4bfe99u; recomp_jump(c, 0x4bfea4u); return; }  /* 004bfe99 JE 0x4bfea4 */
    c->eip = 0x4bfe99u; recomp_jump(c, 0x4bfe9bu); return;
}
__attribute__((noinline)) void fn_004bfe9b(X86 *RECOMP_CTX c) {
    {   /* 004bfe9b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bfe9c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004bfe9d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004bfe9e MOV AL,0x1 */
    {   /* 004bfea0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004bfea1 RET 0x4 */
}
__attribute__((noinline)) void fn_004bfea4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x2bu))) & 0xffu);  /* 004bfea4 MOV AL,byte ptr [EBP + 0x2b] */
    {   /* 004bfea7 CMP AL,byte ptr [EBX + 0x2b] */
        uint32_t a_ = (uint8_t)c->r[0], b_ = rd8((c->r[3] + 0x2bu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfeaau; recomp_jump(c, 0x4bfe9bu); return; }  /* 004bfeaa JNE 0x4bfe9b */
    c->eip = 0x4bfeaau; recomp_jump(c, 0x4bfeacu); return;
}
__attribute__((noinline)) void fn_004bfeac(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x2cu);  /* 004bfeac LEA EAX,dword ptr [EBP + 0x2c] */
    {   /* 004bfeaf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[3] + 0x2cu);  /* 004bfeb1 LEA ECX,dword ptr [EBX + 0x2c] */
    if (c->eflags_zf) { c->eip = 0x4bfeb4u; recomp_jump(c, 0x4bfecau); return; }  /* 004bfeb4 JE 0x4bfeca */
    c->eip = 0x4bfeb4u; recomp_jump(c, 0x4bfeb6u); return;
}
__attribute__((noinline)) void fn_004bfeb6(X86 *RECOMP_CTX c) {
    {   /* 004bfeb6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfeb8u; recomp_jump(c, 0x4bfeceu); return; }  /* 004bfeb8 JE 0x4bfece */
    c->eip = 0x4bfeb8u; recomp_jump(c, 0x4bfebau); return;
}
__attribute__((noinline)) void fn_004bfeba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004bfeba MOV EDX,dword ptr [EAX] */
    {   /* 004bfebc CMP EDX,dword ptr [ECX] */
        uint32_t a_ = c->r[2], b_ = rd32(c->r[1]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfebeu; recomp_jump(c, 0x4bfe9bu); return; }  /* 004bfebe JNE 0x4bfe9b */
    c->eip = 0x4bfebeu; recomp_jump(c, 0x4bfec0u); return;
}
__attribute__((noinline)) void fn_004bfec0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004bfec0 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004bfec3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 004bfec5 MOV ECX,dword ptr [ECX + 0x4] */
    if (!c->eflags_zf) { c->eip = 0x4bfec8u; recomp_jump(c, 0x4bfeb6u); return; }  /* 004bfec8 JNE 0x4bfeb6 */
    c->eip = 0x4bfec8u; recomp_jump(c, 0x4bfecau); return;
}
__attribute__((noinline)) void fn_004bfeca(X86 *RECOMP_CTX c) {
    {   /* 004bfeca TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfeccu; recomp_jump(c, 0x4bfe9bu); return; }  /* 004bfecc JNE 0x4bfe9b */
    c->eip = 0x4bfeccu; recomp_jump(c, 0x4bfeceu); return;
}
__attribute__((noinline)) void fn_004bfece(X86 *RECOMP_CTX c) {
    {   /* 004bfece TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfed0u; recomp_jump(c, 0x4bfe9bu); return; }  /* 004bfed0 JNE 0x4bfe9b */
    c->eip = 0x4bfed0u; recomp_jump(c, 0x4bfed2u); return;
}
__attribute__((noinline)) void fn_004bfed2(X86 *RECOMP_CTX c) {
    {   /* 004bfed2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bfed3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004bfed4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004bfed5 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bfed7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004bfed8 RET 0x4 */
}
__attribute__((noinline)) void fn_004bfee0(X86 *RECOMP_CTX c) {
    {   /* 004bfee0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfee1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004bfee2 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 004bfee4 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x3u);  /* 004bfee7 SHR EAX,0x3 */
    {   /* 004bfeea TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bfeecu; recomp_jump(c, 0x4bffcau); return; }  /* 004bfeec JNE 0x4bffca */
    c->eip = 0x4bfeecu; recomp_jump(c, 0x4bfef2u); return;
}
__attribute__((noinline)) void fn_004bfef2(X86 *RECOMP_CTX c) {
    {   /* 004bfef2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bfef3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[7] + 0x2cu);  /* 004bfef4 LEA ESI,dword ptr [EDI + 0x2c] */
    {   /* 004bfef7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004bfef9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bfefbu; recomp_jump(c, 0x4bffbfu); return; }  /* 004bfefb JE 0x4bffbf */
    c->eip = 0x4bfefbu; recomp_jump(c, 0x4bff01u); return;
}
__attribute__((noinline)) void fn_004bff01(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004bff01 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004bff04 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bff06u; recomp_jump(c, 0x4bff11u); return; }  /* 004bff06 JNE 0x4bff11 */
    c->eip = 0x4bff06u; recomp_jump(c, 0x4bff08u); return;
}
__attribute__((noinline)) void fn_004bff08(X86 *RECOMP_CTX c) {
    {   /* 004bff08 CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x4bff0bu; recomp_jump(c, 0x4bffbfu); return; }  /* 004bff0b JE 0x4bffbf */
    c->eip = 0x4bff0bu; recomp_jump(c, 0x4bff11u); return;
}
__attribute__((noinline)) void fn_004bff11(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 004bff11 MOV ECX,dword ptr [ESI] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 004bff13 MOV dword ptr [ESP + 0xc],ECX */
    {   /* 004bff17 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004bff19 MOV ECX,EDI */
    {   /* 004bff1b CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bff20u);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x4bff1bu; recomp_jump(c, 0x4bff20u); return;
}
__attribute__((noinline)) void fn_004bff20(X86 *RECOMP_CTX c) {
    {   /* 004bff20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 004bff21 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 004bff25 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bff26 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bff2bu);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4bff26u; recomp_jump(c, 0x4bff2bu); return;
}
__attribute__((noinline)) void fn_004bff2b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004bff2b MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004bff2f ADD ESP,0x8 */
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
    {   /* 004bff32 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bff34 PUSH 0xab3db4 */
        uint32_t v_ = 0xab3db4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bff39 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bff3e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bff40 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bff41 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bff46u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4bff41u; recomp_jump(c, 0x4bff46u); return;
}
__attribute__((noinline)) void fn_004bff46(X86 *RECOMP_CTX c) {
    {   /* 004bff46 ADD ESP,0x4 */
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
    {   /* 004bff49 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bff4a CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4bff4fu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4bff4au; recomp_jump(c, 0x4bff4fu); return;
}
__attribute__((noinline)) void fn_004bff4f(X86 *RECOMP_CTX c) {
    {   /* 004bff4f ADD ESP,0x14 */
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
    {   /* 004bff52 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bff54u; recomp_jump(c, 0x4bffb0u); return; }  /* 004bff54 JNE 0x4bffb0 */
    c->eip = 0x4bff54u; recomp_jump(c, 0x4bff56u); return;
}
__attribute__((noinline)) void fn_004bff56(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 004bff56 MOV EAX,dword ptr [EDI + 0xc] */
    c->r[2] = rd32(c->r[7]);  /* 004bff59 MOV EDX,dword ptr [EDI] */
    {   /* 004bff5b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004bff5c MOV ECX,EDI */
    {   /* 004bff5e CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4bff64u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4bff5eu; recomp_jump(c, 0x4bff64u); return;
}
__attribute__((noinline)) void fn_004bff64(X86 *RECOMP_CTX c) {
    {   /* 004bff64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004bff65 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004bff69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bff6a PUSH 0xa02394 */
        uint32_t v_ = 0xa02394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bff6f CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bff74u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4bff6fu; recomp_jump(c, 0x4bff74u); return;
}
__attribute__((noinline)) void fn_004bff74(X86 *RECOMP_CTX c) {
    {   /* 004bff74 ADD ESP,0x10 */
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
    {   /* 004bff77 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bff79u; recomp_jump(c, 0x4bff8cu); return; }  /* 004bff79 JE 0x4bff8c */
    c->eip = 0x4bff79u; recomp_jump(c, 0x4bff7bu); return;
}
__attribute__((noinline)) void fn_004bff7b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 004bff7b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 004bff7f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004bff80 MOV ECX,EBX */
    {   /* 004bff82 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bff87u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x4bff82u; recomp_jump(c, 0x4bff87u); return;
}
__attribute__((noinline)) void fn_004bff87(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 004bff87 MOV ESI,dword ptr [EBX + 0x4] */
    c->eip = 0x4bff8au; recomp_jump(c, 0x4bffb7u); return;  /* 004bff8a JMP 0x4bffb7 */
}
__attribute__((noinline)) void fn_004bff8c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004bff8c MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004bff8f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bff91u; recomp_jump(c, 0x4bffa8u); return; }  /* 004bff91 JE 0x4bffa8 */
    c->eip = 0x4bff91u; recomp_jump(c, 0x4bff93u); return;
}
__attribute__((noinline)) void fn_004bff93(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 004bff93 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 004bff96 MOV dword ptr [ESI + 0x4],EDX */
    c->r[1] = rd32(c->r[0]);  /* 004bff99 MOV ECX,dword ptr [EAX] */
    {   /* 004bff9b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 004bff9c MOV dword ptr [ESI],ECX */
    {   /* 004bff9e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bffa3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4bff9eu; recomp_jump(c, 0x4bffa3u); return;
}
__attribute__((noinline)) void fn_004bffa3(X86 *RECOMP_CTX c) {
    {   /* 004bffa3 ADD ESP,0x4 */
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
    c->eip = 0x4bffa6u; recomp_jump(c, 0x4bffb7u); return;  /* 004bffa6 JMP 0x4bffb7 */
}
__attribute__((noinline)) void fn_004bffa8(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 004bffa8 MOV dword ptr [ESI],0x0 */
    c->eip = 0x4bffaeu; recomp_jump(c, 0x4bffb7u); return;  /* 004bffae JMP 0x4bffb7 */
}
__attribute__((noinline)) void fn_004bffb0(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 004bffb0 MOV dword ptr [ESI],EAX */
    c->r[3] = c->r[6];  /* 004bffb2 MOV EBX,ESI */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004bffb4 MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x4bffb4u; recomp_jump(c, 0x4bffb7u); return;
}
__attribute__((noinline)) void fn_004bffb7(X86 *RECOMP_CTX c) {
    {   /* 004bffb7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4bffb9u; recomp_jump(c, 0x4bff01u); return; }  /* 004bffb9 JNE 0x4bff01 */
    c->eip = 0x4bffb9u; recomp_jump(c, 0x4bffbfu); return;
}
__attribute__((noinline)) void fn_004bffbf(X86 *RECOMP_CTX c) {
    {   /* 004bffbf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004bffc1 MOV ECX,EDI */
    {   /* 004bffc3 CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bffc8u);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4bffc3u; recomp_jump(c, 0x4bffc8u); return;
}
__attribute__((noinline)) void fn_004bffc8(X86 *RECOMP_CTX c) {
    {   /* 004bffc8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004bffc9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x4bffc9u; recomp_jump(c, 0x4bffcau); return;
}
__attribute__((noinline)) void fn_004bffca(X86 *RECOMP_CTX c) {
    {   /* 004bffca POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bffcb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004bffcc RET */
}
__attribute__((noinline)) void fn_004bffd0(X86 *RECOMP_CTX c) {
    {   /* 004bffd0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004bffd1 MOV EBP,ESP */
    {   /* 004bffd3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bffd4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004bffd5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 004bffd6 MOV EDI,dword ptr [EBP + 0x8] */
    c->r[3] = c->r[1];  /* 004bffd9 MOV EBX,ECX */
    c->r[1] = c->r[7];  /* 004bffdb MOV ECX,EDI */
    {   /* 004bffdd CALL 0x44be10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bffe2u);
        recomp_call(c, 0x44be10u);
    }
    c->eip = 0x4bffddu; recomp_jump(c, 0x4bffe2u); return;
}
__attribute__((noinline)) void fn_004bffe2(X86 *RECOMP_CTX c) {
    {   /* 004bffe2 CMP AL,0xe */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4bffe4u; recomp_jump(c, 0x4bfff2u); return; }  /* 004bffe4 JE 0x4bfff2 */
    c->eip = 0x4bffe4u; recomp_jump(c, 0x4bffe6u); return;
}
__attribute__((noinline)) void fn_004bffe6(X86 *RECOMP_CTX c) {
    {   /* 004bffe6 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = (c->r[5] + 0xfffffff4u);  /* 004bffe8 LEA ESP,dword ptr [EBP + -0xc] */
    {   /* 004bffeb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004bffec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004bffed POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004bffee POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004bffef RET 0x4 */
}
__attribute__((noinline)) void fn_004bfff2(X86 *RECOMP_CTX c) {
    {   /* 004bfff2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004bfff3 MOV ECX,EDI */
    {   /* 004bfff5 CALL 0x44be60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4bfffau);
        recomp_call(c, 0x44be60u);
    }
    c->eip = 0x4bfff5u; recomp_jump(c, 0x4bfffau); return;
}
__attribute__((noinline)) void fn_004bfffa(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 004bfffa LEA EBX,dword ptr [EBX] */
    c->eip = 0x4bfffau; recomp_jump(c, 0x4c0000u); return;
}
bool unit_004bd8be(X86* c, uint32_t va) {
    switch (va) {
    case 0x4bd8be: fn_004bd8be(c); return true;
    case 0x4bd8ce: fn_004bd8ce(c); return true;
    case 0x4bd8e0: fn_004bd8e0(c); return true;
    case 0x4bd8ed: fn_004bd8ed(c); return true;
    case 0x4bd8f6: fn_004bd8f6(c); return true;
    case 0x4bd909: fn_004bd909(c); return true;
    case 0x4bd91d: fn_004bd91d(c); return true;
    case 0x4bd92a: fn_004bd92a(c); return true;
    case 0x4bd933: fn_004bd933(c); return true;
    case 0x4bd942: fn_004bd942(c); return true;
    case 0x4bd950: fn_004bd950(c); return true;
    case 0x4bd95a: fn_004bd95a(c); return true;
    case 0x4bd963: fn_004bd963(c); return true;
    case 0x4bd972: fn_004bd972(c); return true;
    case 0x4bd980: fn_004bd980(c); return true;
    case 0x4bd98a: fn_004bd98a(c); return true;
    case 0x4bd991: fn_004bd991(c); return true;
    case 0x4bd9a3: fn_004bd9a3(c); return true;
    case 0x4bd9b9: fn_004bd9b9(c); return true;
    case 0x4bd9c3: fn_004bd9c3(c); return true;
    case 0x4bd9cf: fn_004bd9cf(c); return true;
    case 0x4bd9e5: fn_004bd9e5(c); return true;
    case 0x4bd9f3: fn_004bd9f3(c); return true;
    case 0x4bd9fd: fn_004bd9fd(c); return true;
    case 0x4bda07: fn_004bda07(c); return true;
    case 0x4bda19: fn_004bda19(c); return true;
    case 0x4bda2b: fn_004bda2b(c); return true;
    case 0x4bda35: fn_004bda35(c); return true;
    case 0x4bda41: fn_004bda41(c); return true;
    case 0x4bda57: fn_004bda57(c); return true;
    case 0x4bda68: fn_004bda68(c); return true;
    case 0x4bda72: fn_004bda72(c); return true;
    case 0x4bda7e: fn_004bda7e(c); return true;
    case 0x4bda94: fn_004bda94(c); return true;
    case 0x4bdaa3: fn_004bdaa3(c); return true;
    case 0x4bdaad: fn_004bdaad(c); return true;
    case 0x4bdac4: fn_004bdac4(c); return true;
    case 0x4bdae5: fn_004bdae5(c); return true;
    case 0x4bdb45: fn_004bdb45(c); return true;
    case 0x4bdb58: fn_004bdb58(c); return true;
    case 0x4bdb6b: fn_004bdb6b(c); return true;
    case 0x4bdb7e: fn_004bdb7e(c); return true;
    case 0x4bdb91: fn_004bdb91(c); return true;
    case 0x4bdba0: fn_004bdba0(c); return true;
    case 0x4bdbb3: fn_004bdbb3(c); return true;
    case 0x4bdbc3: fn_004bdbc3(c); return true;
    case 0x4bdbd6: fn_004bdbd6(c); return true;
    case 0x4bdbe6: fn_004bdbe6(c); return true;
    case 0x4bdbf9: fn_004bdbf9(c); return true;
    case 0x4bdc09: fn_004bdc09(c); return true;
    case 0x4bdc1c: fn_004bdc1c(c); return true;
    case 0x4bdc2c: fn_004bdc2c(c); return true;
    case 0x4bdc3f: fn_004bdc3f(c); return true;
    case 0x4bdc4f: fn_004bdc4f(c); return true;
    case 0x4bdc62: fn_004bdc62(c); return true;
    case 0x4bdc72: fn_004bdc72(c); return true;
    case 0x4bdc85: fn_004bdc85(c); return true;
    case 0x4bdc95: fn_004bdc95(c); return true;
    case 0x4bdca8: fn_004bdca8(c); return true;
    case 0x4bdcb7: fn_004bdcb7(c); return true;
    case 0x4bdcca: fn_004bdcca(c); return true;
    case 0x4bdcda: fn_004bdcda(c); return true;
    case 0x4bdcea: fn_004bdcea(c); return true;
    case 0x4bdcfa: fn_004bdcfa(c); return true;
    case 0x4bdd0a: fn_004bdd0a(c); return true;
    case 0x4bdd1a: fn_004bdd1a(c); return true;
    case 0x4bdd2a: fn_004bdd2a(c); return true;
    case 0x4bdd3a: fn_004bdd3a(c); return true;
    case 0x4bdd4a: fn_004bdd4a(c); return true;
    case 0x4bdd5a: fn_004bdd5a(c); return true;
    case 0x4bdd6d: fn_004bdd6d(c); return true;
    case 0x4bdd7b: fn_004bdd7b(c); return true;
    case 0x4bdd8b: fn_004bdd8b(c); return true;
    case 0x4bdd9b: fn_004bdd9b(c); return true;
    case 0x4bddaa: fn_004bddaa(c); return true;
    case 0x4bddc0: fn_004bddc0(c); return true;
    case 0x4bddc5: fn_004bddc5(c); return true;
    case 0x4bddce: fn_004bddce(c); return true;
    case 0x4bddd2: fn_004bddd2(c); return true;
    case 0x4bdde0: fn_004bdde0(c); return true;
    case 0x4bdde5: fn_004bdde5(c); return true;
    case 0x4bddee: fn_004bddee(c); return true;
    case 0x4bddf2: fn_004bddf2(c); return true;
    case 0x4bde00: fn_004bde00(c); return true;
    case 0x4bde05: fn_004bde05(c); return true;
    case 0x4bde0e: fn_004bde0e(c); return true;
    case 0x4bde12: fn_004bde12(c); return true;
    case 0x4bde20: fn_004bde20(c); return true;
    case 0x4bde25: fn_004bde25(c); return true;
    case 0x4bde2e: fn_004bde2e(c); return true;
    case 0x4bde32: fn_004bde32(c); return true;
    case 0x4bde40: fn_004bde40(c); return true;
    case 0x4bde45: fn_004bde45(c); return true;
    case 0x4bde4e: fn_004bde4e(c); return true;
    case 0x4bde52: fn_004bde52(c); return true;
    case 0x4bde60: fn_004bde60(c); return true;
    case 0x4bde65: fn_004bde65(c); return true;
    case 0x4bde68: fn_004bde68(c); return true;
    case 0x4bde76: fn_004bde76(c); return true;
    case 0x4bde7b: fn_004bde7b(c); return true;
    case 0x4bde80: fn_004bde80(c); return true;
    case 0x4bde82: fn_004bde82(c); return true;
    case 0x4bde93: fn_004bde93(c); return true;
    case 0x4bde98: fn_004bde98(c); return true;
    case 0x4bde9d: fn_004bde9d(c); return true;
    case 0x4bde9f: fn_004bde9f(c); return true;
    case 0x4bdeb2: fn_004bdeb2(c); return true;
    case 0x4bdeb7: fn_004bdeb7(c); return true;
    case 0x4bdebc: fn_004bdebc(c); return true;
    case 0x4bdebe: fn_004bdebe(c); return true;
    case 0x4bdee6: fn_004bdee6(c); return true;
    case 0x4bdeef: fn_004bdeef(c); return true;
    case 0x4bdef7: fn_004bdef7(c); return true;
    case 0x4bdf02: fn_004bdf02(c); return true;
    case 0x4bdf0d: fn_004bdf0d(c); return true;
    case 0x4bdf14: fn_004bdf14(c); return true;
    case 0x4bdf1b: fn_004bdf1b(c); return true;
    case 0x4bdf29: fn_004bdf29(c); return true;
    case 0x4bdf36: fn_004bdf36(c); return true;
    case 0x4bdf4a: fn_004bdf4a(c); return true;
    case 0x4bdf4c: fn_004bdf4c(c); return true;
    case 0x4bdf53: fn_004bdf53(c); return true;
    case 0x4bdf5a: fn_004bdf5a(c); return true;
    case 0x4bdf80: fn_004bdf80(c); return true;
    case 0x4bdfb6: fn_004bdfb6(c); return true;
    case 0x4bdfc2: fn_004bdfc2(c); return true;
    case 0x4bdfce: fn_004bdfce(c); return true;
    case 0x4bdfda: fn_004bdfda(c); return true;
    case 0x4bdfe6: fn_004bdfe6(c); return true;
    case 0x4bdff1: fn_004bdff1(c); return true;
    case 0x4bdffd: fn_004bdffd(c); return true;
    case 0x4be005: fn_004be005(c); return true;
    case 0x4be00d: fn_004be00d(c); return true;
    case 0x4be01b: fn_004be01b(c); return true;
    case 0x4be02b: fn_004be02b(c); return true;
    case 0x4be032: fn_004be032(c); return true;
    case 0x4be042: fn_004be042(c); return true;
    case 0x4be04c: fn_004be04c(c); return true;
    case 0x4be050: fn_004be050(c); return true;
    case 0x4be054: fn_004be054(c); return true;
    case 0x4be05c: fn_004be05c(c); return true;
    case 0x4be062: fn_004be062(c); return true;
    case 0x4be063: fn_004be063(c); return true;
    case 0x4be06a: fn_004be06a(c); return true;
    case 0x4be079: fn_004be079(c); return true;
    case 0x4be090: fn_004be090(c); return true;
    case 0x4be09a: fn_004be09a(c); return true;
    case 0x4be0b8: fn_004be0b8(c); return true;
    case 0x4be0bc: fn_004be0bc(c); return true;
    case 0x4be0cc: fn_004be0cc(c); return true;
    case 0x4be0d5: fn_004be0d5(c); return true;
    case 0x4be0e2: fn_004be0e2(c); return true;
    case 0x4be0e6: fn_004be0e6(c); return true;
    case 0x4be0ed: fn_004be0ed(c); return true;
    case 0x4be0fc: fn_004be0fc(c); return true;
    case 0x4be0ff: fn_004be0ff(c); return true;
    case 0x4be116: fn_004be116(c); return true;
    case 0x4be11a: fn_004be11a(c); return true;
    case 0x4be11f: fn_004be11f(c); return true;
    case 0x4be123: fn_004be123(c); return true;
    case 0x4be12b: fn_004be12b(c); return true;
    case 0x4be137: fn_004be137(c); return true;
    case 0x4be145: fn_004be145(c); return true;
    case 0x4be150: fn_004be150(c); return true;
    case 0x4be155: fn_004be155(c); return true;
    case 0x4be159: fn_004be159(c); return true;
    case 0x4be160: fn_004be160(c); return true;
    case 0x4be168: fn_004be168(c); return true;
    case 0x4be16c: fn_004be16c(c); return true;
    case 0x4be178: fn_004be178(c); return true;
    case 0x4be183: fn_004be183(c); return true;
    case 0x4be189: fn_004be189(c); return true;
    case 0x4be194: fn_004be194(c); return true;
    case 0x4be19a: fn_004be19a(c); return true;
    case 0x4be1a5: fn_004be1a5(c); return true;
    case 0x4be1b0: fn_004be1b0(c); return true;
    case 0x4be1bc: fn_004be1bc(c); return true;
    case 0x4be1c8: fn_004be1c8(c); return true;
    case 0x4be1d6: fn_004be1d6(c); return true;
    case 0x4be1e0: fn_004be1e0(c); return true;
    case 0x4be1e7: fn_004be1e7(c); return true;
    case 0x4be1f2: fn_004be1f2(c); return true;
    case 0x4be1f8: fn_004be1f8(c); return true;
    case 0x4be202: fn_004be202(c); return true;
    case 0x4be212: fn_004be212(c); return true;
    case 0x4be21c: fn_004be21c(c); return true;
    case 0x4be223: fn_004be223(c); return true;
    case 0x4be227: fn_004be227(c); return true;
    case 0x4be22e: fn_004be22e(c); return true;
    case 0x4be234: fn_004be234(c); return true;
    case 0x4be23c: fn_004be23c(c); return true;
    case 0x4be252: fn_004be252(c); return true;
    case 0x4be25f: fn_004be25f(c); return true;
    case 0x4be26b: fn_004be26b(c); return true;
    case 0x4be277: fn_004be277(c); return true;
    case 0x4be283: fn_004be283(c); return true;
    case 0x4be28d: fn_004be28d(c); return true;
    case 0x4be2a3: fn_004be2a3(c); return true;
    case 0x4be2a5: fn_004be2a5(c); return true;
    case 0x4be2bb: fn_004be2bb(c); return true;
    case 0x4be2c0: fn_004be2c0(c); return true;
    case 0x4be2d0: fn_004be2d0(c); return true;
    case 0x4be35e: fn_004be35e(c); return true;
    case 0x4be378: fn_004be378(c); return true;
    case 0x4be382: fn_004be382(c); return true;
    case 0x4be38e: fn_004be38e(c); return true;
    case 0x4be399: fn_004be399(c); return true;
    case 0x4be3a5: fn_004be3a5(c); return true;
    case 0x4be3af: fn_004be3af(c); return true;
    case 0x4be3bd: fn_004be3bd(c); return true;
    case 0x4be3d0: fn_004be3d0(c); return true;
    case 0x4be3e4: fn_004be3e4(c); return true;
    case 0x4be3e9: fn_004be3e9(c); return true;
    case 0x4be3f2: fn_004be3f2(c); return true;
    case 0x4be485: fn_004be485(c); return true;
    case 0x4be493: fn_004be493(c); return true;
    case 0x4be49f: fn_004be49f(c); return true;
    case 0x4be4ab: fn_004be4ab(c); return true;
    case 0x4be4b5: fn_004be4b5(c); return true;
    case 0x4be4c6: fn_004be4c6(c); return true;
    case 0x4be500: fn_004be500(c); return true;
    case 0x4be520: fn_004be520(c); return true;
    case 0x4be525: fn_004be525(c); return true;
    case 0x4be531: fn_004be531(c); return true;
    case 0x4be535: fn_004be535(c); return true;
    case 0x4be549: fn_004be549(c); return true;
    case 0x4be54e: fn_004be54e(c); return true;
    case 0x4be560: fn_004be560(c); return true;
    case 0x4be5ee: fn_004be5ee(c); return true;
    case 0x4be5f3: fn_004be5f3(c); return true;
    case 0x4be5fd: fn_004be5fd(c); return true;
    case 0x4be602: fn_004be602(c); return true;
    case 0x4be604: fn_004be604(c); return true;
    case 0x4be614: fn_004be614(c); return true;
    case 0x4be61e: fn_004be61e(c); return true;
    case 0x4be62a: fn_004be62a(c); return true;
    case 0x4be635: fn_004be635(c); return true;
    case 0x4be63c: fn_004be63c(c); return true;
    case 0x4be645: fn_004be645(c); return true;
    case 0x4be651: fn_004be651(c); return true;
    case 0x4be65d: fn_004be65d(c); return true;
    case 0x4be669: fn_004be669(c); return true;
    case 0x4be678: fn_004be678(c); return true;
    case 0x4be685: fn_004be685(c); return true;
    case 0x4be695: fn_004be695(c); return true;
    case 0x4be69c: fn_004be69c(c); return true;
    case 0x4be6a0: fn_004be6a0(c); return true;
    case 0x4be6af: fn_004be6af(c); return true;
    case 0x4be6b9: fn_004be6b9(c); return true;
    case 0x4be6d4: fn_004be6d4(c); return true;
    case 0x4be6da: fn_004be6da(c); return true;
    case 0x4be6e5: fn_004be6e5(c); return true;
    case 0x4be6fc: fn_004be6fc(c); return true;
    case 0x4be707: fn_004be707(c); return true;
    case 0x4be70f: fn_004be70f(c); return true;
    case 0x4be71a: fn_004be71a(c); return true;
    case 0x4be72d: fn_004be72d(c); return true;
    case 0x4be73e: fn_004be73e(c); return true;
    case 0x4be751: fn_004be751(c); return true;
    case 0x4be75d: fn_004be75d(c); return true;
    case 0x4be775: fn_004be775(c); return true;
    case 0x4be780: fn_004be780(c); return true;
    case 0x4be79b: fn_004be79b(c); return true;
    case 0x4be7a4: fn_004be7a4(c); return true;
    case 0x4be7c3: fn_004be7c3(c); return true;
    case 0x4be7c7: fn_004be7c7(c); return true;
    case 0x4be7cf: fn_004be7cf(c); return true;
    case 0x4be7d6: fn_004be7d6(c); return true;
    case 0x4be7db: fn_004be7db(c); return true;
    case 0x4be7df: fn_004be7df(c); return true;
    case 0x4be7e1: fn_004be7e1(c); return true;
    case 0x4be7e8: fn_004be7e8(c); return true;
    case 0x4be7f0: fn_004be7f0(c); return true;
    case 0x4be7f7: fn_004be7f7(c); return true;
    case 0x4be7fc: fn_004be7fc(c); return true;
    case 0x4be7fe: fn_004be7fe(c); return true;
    case 0x4be800: fn_004be800(c); return true;
    case 0x4be817: fn_004be817(c); return true;
    case 0x4be81f: fn_004be81f(c); return true;
    case 0x4be82b: fn_004be82b(c); return true;
    case 0x4be831: fn_004be831(c); return true;
    case 0x4be836: fn_004be836(c); return true;
    case 0x4be842: fn_004be842(c); return true;
    case 0x4be85a: fn_004be85a(c); return true;
    case 0x4be861: fn_004be861(c); return true;
    case 0x4be868: fn_004be868(c); return true;
    case 0x4be870: fn_004be870(c); return true;
    case 0x4be877: fn_004be877(c); return true;
    case 0x4be87c: fn_004be87c(c); return true;
    case 0x4be880: fn_004be880(c); return true;
    case 0x4be882: fn_004be882(c); return true;
    case 0x4be889: fn_004be889(c); return true;
    case 0x4be891: fn_004be891(c); return true;
    case 0x4be898: fn_004be898(c); return true;
    case 0x4be89d: fn_004be89d(c); return true;
    case 0x4be89f: fn_004be89f(c); return true;
    case 0x4be8a1: fn_004be8a1(c); return true;
    case 0x4be8b9: fn_004be8b9(c); return true;
    case 0x4be8c1: fn_004be8c1(c); return true;
    case 0x4be8cd: fn_004be8cd(c); return true;
    case 0x4be8d8: fn_004be8d8(c); return true;
    case 0x4be8f3: fn_004be8f3(c); return true;
    case 0x4be8fc: fn_004be8fc(c); return true;
    case 0x4be905: fn_004be905(c); return true;
    case 0x4be90c: fn_004be90c(c); return true;
    case 0x4be914: fn_004be914(c); return true;
    case 0x4be91b: fn_004be91b(c); return true;
    case 0x4be920: fn_004be920(c); return true;
    case 0x4be924: fn_004be924(c); return true;
    case 0x4be926: fn_004be926(c); return true;
    case 0x4be92d: fn_004be92d(c); return true;
    case 0x4be935: fn_004be935(c); return true;
    case 0x4be93c: fn_004be93c(c); return true;
    case 0x4be941: fn_004be941(c); return true;
    case 0x4be943: fn_004be943(c); return true;
    case 0x4be945: fn_004be945(c); return true;
    case 0x4be95c: fn_004be95c(c); return true;
    case 0x4be961: fn_004be961(c); return true;
    case 0x4be967: fn_004be967(c); return true;
    case 0x4be97f: fn_004be97f(c); return true;
    case 0x4be987: fn_004be987(c); return true;
    case 0x4be993: fn_004be993(c); return true;
    case 0x4be9a5: fn_004be9a5(c); return true;
    case 0x4be9ac: fn_004be9ac(c); return true;
    case 0x4be9b4: fn_004be9b4(c); return true;
    case 0x4be9be: fn_004be9be(c); return true;
    case 0x4be9c6: fn_004be9c6(c); return true;
    case 0x4be9cd: fn_004be9cd(c); return true;
    case 0x4be9d5: fn_004be9d5(c); return true;
    case 0x4be9db: fn_004be9db(c); return true;
    case 0x4be9ee: fn_004be9ee(c); return true;
    case 0x4bea00: fn_004bea00(c); return true;
    case 0x4bea0d: fn_004bea0d(c); return true;
    case 0x4bea14: fn_004bea14(c); return true;
    case 0x4bea19: fn_004bea19(c); return true;
    case 0x4bea1d: fn_004bea1d(c); return true;
    case 0x4bea21: fn_004bea21(c); return true;
    case 0x4bea25: fn_004bea25(c); return true;
    case 0x4bea2c: fn_004bea2c(c); return true;
    case 0x4bea34: fn_004bea34(c); return true;
    case 0x4bea36: fn_004bea36(c); return true;
    case 0x4bea3b: fn_004bea3b(c); return true;
    case 0x4bea3f: fn_004bea3f(c); return true;
    case 0x4bea48: fn_004bea48(c); return true;
    case 0x4bea4c: fn_004bea4c(c); return true;
    case 0x4bea53: fn_004bea53(c); return true;
    case 0x4bea57: fn_004bea57(c); return true;
    case 0x4bea5e: fn_004bea5e(c); return true;
    case 0x4bea65: fn_004bea65(c); return true;
    case 0x4bea6c: fn_004bea6c(c); return true;
    case 0x4bea73: fn_004bea73(c); return true;
    case 0x4bea84: fn_004bea84(c); return true;
    case 0x4bea8b: fn_004bea8b(c); return true;
    case 0x4beaa0: fn_004beaa0(c); return true;
    case 0x4beab2: fn_004beab2(c); return true;
    case 0x4beaba: fn_004beaba(c); return true;
    case 0x4beabf: fn_004beabf(c); return true;
    case 0x4beac3: fn_004beac3(c); return true;
    case 0x4beac5: fn_004beac5(c); return true;
    case 0x4beacd: fn_004beacd(c); return true;
    case 0x4bead5: fn_004bead5(c); return true;
    case 0x4beadc: fn_004beadc(c); return true;
    case 0x4beae1: fn_004beae1(c); return true;
    case 0x4beae5: fn_004beae5(c); return true;
    case 0x4beae7: fn_004beae7(c); return true;
    case 0x4beaee: fn_004beaee(c); return true;
    case 0x4beaf6: fn_004beaf6(c); return true;
    case 0x4beafd: fn_004beafd(c); return true;
    case 0x4beb02: fn_004beb02(c); return true;
    case 0x4beb04: fn_004beb04(c); return true;
    case 0x4beb06: fn_004beb06(c); return true;
    case 0x4beb17: fn_004beb17(c); return true;
    case 0x4beb1d: fn_004beb1d(c); return true;
    case 0x4beb24: fn_004beb24(c); return true;
    case 0x4beb2b: fn_004beb2b(c); return true;
    case 0x4beb30: fn_004beb30(c); return true;
    case 0x4beb37: fn_004beb37(c); return true;
    case 0x4beb3f: fn_004beb3f(c); return true;
    case 0x4beb46: fn_004beb46(c); return true;
    case 0x4beb4d: fn_004beb4d(c); return true;
    case 0x4beb52: fn_004beb52(c); return true;
    case 0x4beb58: fn_004beb58(c); return true;
    case 0x4beb60: fn_004beb60(c); return true;
    case 0x4beb67: fn_004beb67(c); return true;
    case 0x4beb75: fn_004beb75(c); return true;
    case 0x4beb7a: fn_004beb7a(c); return true;
    case 0x4beb80: fn_004beb80(c); return true;
    case 0x4beb87: fn_004beb87(c); return true;
    case 0x4beb8c: fn_004beb8c(c); return true;
    case 0x4beb90: fn_004beb90(c); return true;
    case 0x4beb92: fn_004beb92(c); return true;
    case 0x4beb99: fn_004beb99(c); return true;
    case 0x4beba1: fn_004beba1(c); return true;
    case 0x4beba8: fn_004beba8(c); return true;
    case 0x4bebad: fn_004bebad(c); return true;
    case 0x4bebb1: fn_004bebb1(c); return true;
    case 0x4bebb3: fn_004bebb3(c); return true;
    case 0x4bebba: fn_004bebba(c); return true;
    case 0x4bebc2: fn_004bebc2(c); return true;
    case 0x4bebc9: fn_004bebc9(c); return true;
    case 0x4bebce: fn_004bebce(c); return true;
    case 0x4bebd0: fn_004bebd0(c); return true;
    case 0x4bebd2: fn_004bebd2(c); return true;
    case 0x4bebe2: fn_004bebe2(c); return true;
    case 0x4bebe8: fn_004bebe8(c); return true;
    case 0x4bebef: fn_004bebef(c); return true;
    case 0x4bebf6: fn_004bebf6(c); return true;
    case 0x4bebfb: fn_004bebfb(c); return true;
    case 0x4bec02: fn_004bec02(c); return true;
    case 0x4bec0b: fn_004bec0b(c); return true;
    case 0x4bec12: fn_004bec12(c); return true;
    case 0x4bec19: fn_004bec19(c); return true;
    case 0x4bec1e: fn_004bec1e(c); return true;
    case 0x4bec24: fn_004bec24(c); return true;
    case 0x4bec2c: fn_004bec2c(c); return true;
    case 0x4bec33: fn_004bec33(c); return true;
    case 0x4bec42: fn_004bec42(c); return true;
    case 0x4bec48: fn_004bec48(c); return true;
    case 0x4bec4f: fn_004bec4f(c); return true;
    case 0x4bec56: fn_004bec56(c); return true;
    case 0x4bec5b: fn_004bec5b(c); return true;
    case 0x4bec5f: fn_004bec5f(c); return true;
    case 0x4bec61: fn_004bec61(c); return true;
    case 0x4bec68: fn_004bec68(c); return true;
    case 0x4bec70: fn_004bec70(c); return true;
    case 0x4bec77: fn_004bec77(c); return true;
    case 0x4bec7c: fn_004bec7c(c); return true;
    case 0x4bec80: fn_004bec80(c); return true;
    case 0x4bec82: fn_004bec82(c); return true;
    case 0x4bec89: fn_004bec89(c); return true;
    case 0x4bec91: fn_004bec91(c); return true;
    case 0x4bec98: fn_004bec98(c); return true;
    case 0x4bec9d: fn_004bec9d(c); return true;
    case 0x4bec9f: fn_004bec9f(c); return true;
    case 0x4beca1: fn_004beca1(c); return true;
    case 0x4becb2: fn_004becb2(c); return true;
    case 0x4becb8: fn_004becb8(c); return true;
    case 0x4becbf: fn_004becbf(c); return true;
    case 0x4becc6: fn_004becc6(c); return true;
    case 0x4beccb: fn_004beccb(c); return true;
    case 0x4becd2: fn_004becd2(c); return true;
    case 0x4becdb: fn_004becdb(c); return true;
    case 0x4bece2: fn_004bece2(c); return true;
    case 0x4bece9: fn_004bece9(c); return true;
    case 0x4becee: fn_004becee(c); return true;
    case 0x4becf4: fn_004becf4(c); return true;
    case 0x4becfc: fn_004becfc(c); return true;
    case 0x4bed03: fn_004bed03(c); return true;
    case 0x4bed12: fn_004bed12(c); return true;
    case 0x4bed18: fn_004bed18(c); return true;
    case 0x4bed1f: fn_004bed1f(c); return true;
    case 0x4bed26: fn_004bed26(c); return true;
    case 0x4bed2b: fn_004bed2b(c); return true;
    case 0x4bed2f: fn_004bed2f(c); return true;
    case 0x4bed31: fn_004bed31(c); return true;
    case 0x4bed38: fn_004bed38(c); return true;
    case 0x4bed40: fn_004bed40(c); return true;
    case 0x4bed47: fn_004bed47(c); return true;
    case 0x4bed4c: fn_004bed4c(c); return true;
    case 0x4bed50: fn_004bed50(c); return true;
    case 0x4bed52: fn_004bed52(c); return true;
    case 0x4bed59: fn_004bed59(c); return true;
    case 0x4bed61: fn_004bed61(c); return true;
    case 0x4bed68: fn_004bed68(c); return true;
    case 0x4bed6d: fn_004bed6d(c); return true;
    case 0x4bed6f: fn_004bed6f(c); return true;
    case 0x4bed71: fn_004bed71(c); return true;
    case 0x4bed81: fn_004bed81(c); return true;
    case 0x4bed87: fn_004bed87(c); return true;
    case 0x4bed8e: fn_004bed8e(c); return true;
    case 0x4bed95: fn_004bed95(c); return true;
    case 0x4bed9a: fn_004bed9a(c); return true;
    case 0x4beda1: fn_004beda1(c); return true;
    case 0x4bedaa: fn_004bedaa(c); return true;
    case 0x4bedb1: fn_004bedb1(c); return true;
    case 0x4bedb8: fn_004bedb8(c); return true;
    case 0x4bedbd: fn_004bedbd(c); return true;
    case 0x4bedc3: fn_004bedc3(c); return true;
    case 0x4bedcb: fn_004bedcb(c); return true;
    case 0x4bedd2: fn_004bedd2(c); return true;
    case 0x4bede1: fn_004bede1(c); return true;
    case 0x4bede7: fn_004bede7(c); return true;
    case 0x4bedee: fn_004bedee(c); return true;
    case 0x4bedf5: fn_004bedf5(c); return true;
    case 0x4bedfa: fn_004bedfa(c); return true;
    case 0x4bedfe: fn_004bedfe(c); return true;
    case 0x4bee00: fn_004bee00(c); return true;
    case 0x4bee07: fn_004bee07(c); return true;
    case 0x4bee0f: fn_004bee0f(c); return true;
    case 0x4bee16: fn_004bee16(c); return true;
    case 0x4bee1b: fn_004bee1b(c); return true;
    case 0x4bee1f: fn_004bee1f(c); return true;
    case 0x4bee21: fn_004bee21(c); return true;
    case 0x4bee28: fn_004bee28(c); return true;
    case 0x4bee30: fn_004bee30(c); return true;
    case 0x4bee37: fn_004bee37(c); return true;
    case 0x4bee3c: fn_004bee3c(c); return true;
    case 0x4bee3e: fn_004bee3e(c); return true;
    case 0x4bee40: fn_004bee40(c); return true;
    case 0x4bee50: fn_004bee50(c); return true;
    case 0x4bee56: fn_004bee56(c); return true;
    case 0x4bee5d: fn_004bee5d(c); return true;
    case 0x4bee64: fn_004bee64(c); return true;
    case 0x4bee69: fn_004bee69(c); return true;
    case 0x4bee70: fn_004bee70(c); return true;
    case 0x4bee79: fn_004bee79(c); return true;
    case 0x4bee80: fn_004bee80(c); return true;
    case 0x4bee87: fn_004bee87(c); return true;
    case 0x4bee8c: fn_004bee8c(c); return true;
    case 0x4bee92: fn_004bee92(c); return true;
    case 0x4bee9a: fn_004bee9a(c); return true;
    case 0x4beea1: fn_004beea1(c); return true;
    case 0x4beeb0: fn_004beeb0(c); return true;
    case 0x4beeb6: fn_004beeb6(c); return true;
    case 0x4beebd: fn_004beebd(c); return true;
    case 0x4beec4: fn_004beec4(c); return true;
    case 0x4beec9: fn_004beec9(c); return true;
    case 0x4beecd: fn_004beecd(c); return true;
    case 0x4beecf: fn_004beecf(c); return true;
    case 0x4beed6: fn_004beed6(c); return true;
    case 0x4beede: fn_004beede(c); return true;
    case 0x4beee5: fn_004beee5(c); return true;
    case 0x4beeea: fn_004beeea(c); return true;
    case 0x4beeee: fn_004beeee(c); return true;
    case 0x4beef0: fn_004beef0(c); return true;
    case 0x4beef7: fn_004beef7(c); return true;
    case 0x4beeff: fn_004beeff(c); return true;
    case 0x4bef06: fn_004bef06(c); return true;
    case 0x4bef0b: fn_004bef0b(c); return true;
    case 0x4bef0d: fn_004bef0d(c); return true;
    case 0x4bef0f: fn_004bef0f(c); return true;
    case 0x4bef20: fn_004bef20(c); return true;
    case 0x4bef26: fn_004bef26(c); return true;
    case 0x4bef2d: fn_004bef2d(c); return true;
    case 0x4bef34: fn_004bef34(c); return true;
    case 0x4bef39: fn_004bef39(c); return true;
    case 0x4bef40: fn_004bef40(c); return true;
    case 0x4bef49: fn_004bef49(c); return true;
    case 0x4bef50: fn_004bef50(c); return true;
    case 0x4bef57: fn_004bef57(c); return true;
    case 0x4bef5c: fn_004bef5c(c); return true;
    case 0x4bef62: fn_004bef62(c); return true;
    case 0x4bef6a: fn_004bef6a(c); return true;
    case 0x4bef71: fn_004bef71(c); return true;
    case 0x4bef80: fn_004bef80(c); return true;
    case 0x4bef86: fn_004bef86(c); return true;
    case 0x4bef8d: fn_004bef8d(c); return true;
    case 0x4bef94: fn_004bef94(c); return true;
    case 0x4bef99: fn_004bef99(c); return true;
    case 0x4bef9d: fn_004bef9d(c); return true;
    case 0x4bef9f: fn_004bef9f(c); return true;
    case 0x4befa6: fn_004befa6(c); return true;
    case 0x4befae: fn_004befae(c); return true;
    case 0x4befb5: fn_004befb5(c); return true;
    case 0x4befba: fn_004befba(c); return true;
    case 0x4befbe: fn_004befbe(c); return true;
    case 0x4befc0: fn_004befc0(c); return true;
    case 0x4befc7: fn_004befc7(c); return true;
    case 0x4befcf: fn_004befcf(c); return true;
    case 0x4befd6: fn_004befd6(c); return true;
    case 0x4befdb: fn_004befdb(c); return true;
    case 0x4befdd: fn_004befdd(c); return true;
    case 0x4befdf: fn_004befdf(c); return true;
    case 0x4befef: fn_004befef(c); return true;
    case 0x4beff5: fn_004beff5(c); return true;
    case 0x4beffc: fn_004beffc(c); return true;
    case 0x4bf003: fn_004bf003(c); return true;
    case 0x4bf008: fn_004bf008(c); return true;
    case 0x4bf00f: fn_004bf00f(c); return true;
    case 0x4bf018: fn_004bf018(c); return true;
    case 0x4bf01f: fn_004bf01f(c); return true;
    case 0x4bf026: fn_004bf026(c); return true;
    case 0x4bf02b: fn_004bf02b(c); return true;
    case 0x4bf031: fn_004bf031(c); return true;
    case 0x4bf039: fn_004bf039(c); return true;
    case 0x4bf040: fn_004bf040(c); return true;
    case 0x4bf04f: fn_004bf04f(c); return true;
    case 0x4bf055: fn_004bf055(c); return true;
    case 0x4bf05c: fn_004bf05c(c); return true;
    case 0x4bf063: fn_004bf063(c); return true;
    case 0x4bf068: fn_004bf068(c); return true;
    case 0x4bf06c: fn_004bf06c(c); return true;
    case 0x4bf06e: fn_004bf06e(c); return true;
    case 0x4bf075: fn_004bf075(c); return true;
    case 0x4bf07d: fn_004bf07d(c); return true;
    case 0x4bf084: fn_004bf084(c); return true;
    case 0x4bf089: fn_004bf089(c); return true;
    case 0x4bf08d: fn_004bf08d(c); return true;
    case 0x4bf08f: fn_004bf08f(c); return true;
    case 0x4bf096: fn_004bf096(c); return true;
    case 0x4bf09e: fn_004bf09e(c); return true;
    case 0x4bf0a5: fn_004bf0a5(c); return true;
    case 0x4bf0aa: fn_004bf0aa(c); return true;
    case 0x4bf0ac: fn_004bf0ac(c); return true;
    case 0x4bf0ae: fn_004bf0ae(c); return true;
    case 0x4bf0bf: fn_004bf0bf(c); return true;
    case 0x4bf0c5: fn_004bf0c5(c); return true;
    case 0x4bf0cc: fn_004bf0cc(c); return true;
    case 0x4bf0d3: fn_004bf0d3(c); return true;
    case 0x4bf0d8: fn_004bf0d8(c); return true;
    case 0x4bf0df: fn_004bf0df(c); return true;
    case 0x4bf0ed: fn_004bf0ed(c); return true;
    case 0x4bf0f4: fn_004bf0f4(c); return true;
    case 0x4bf0fb: fn_004bf0fb(c); return true;
    case 0x4bf100: fn_004bf100(c); return true;
    case 0x4bf106: fn_004bf106(c); return true;
    case 0x4bf10e: fn_004bf10e(c); return true;
    case 0x4bf115: fn_004bf115(c); return true;
    case 0x4bf124: fn_004bf124(c); return true;
    case 0x4bf12f: fn_004bf12f(c); return true;
    case 0x4bf138: fn_004bf138(c); return true;
    case 0x4bf140: fn_004bf140(c); return true;
    case 0x4bf150: fn_004bf150(c); return true;
    case 0x4bf158: fn_004bf158(c); return true;
    case 0x4bf16e: fn_004bf16e(c); return true;
    case 0x4bf173: fn_004bf173(c); return true;
    case 0x4bf177: fn_004bf177(c); return true;
    case 0x4bf17f: fn_004bf17f(c); return true;
    case 0x4bf187: fn_004bf187(c); return true;
    case 0x4bf195: fn_004bf195(c); return true;
    case 0x4bf19f: fn_004bf19f(c); return true;
    case 0x4bf1a7: fn_004bf1a7(c); return true;
    case 0x4bf1bb: fn_004bf1bb(c); return true;
    case 0x4bf1bf: fn_004bf1bf(c); return true;
    case 0x4bf1d9: fn_004bf1d9(c); return true;
    case 0x4bf1e5: fn_004bf1e5(c); return true;
    case 0x4bf1eb: fn_004bf1eb(c); return true;
    case 0x4bf1f9: fn_004bf1f9(c); return true;
    case 0x4bf200: fn_004bf200(c); return true;
    case 0x4bf205: fn_004bf205(c); return true;
    case 0x4bf20c: fn_004bf20c(c); return true;
    case 0x4bf213: fn_004bf213(c); return true;
    case 0x4bf21a: fn_004bf21a(c); return true;
    case 0x4bf221: fn_004bf221(c); return true;
    case 0x4bf228: fn_004bf228(c); return true;
    case 0x4bf22c: fn_004bf22c(c); return true;
    case 0x4bf240: fn_004bf240(c); return true;
    case 0x4bf24a: fn_004bf24a(c); return true;
    case 0x4bf264: fn_004bf264(c); return true;
    case 0x4bf26d: fn_004bf26d(c); return true;
    case 0x4bf296: fn_004bf296(c); return true;
    case 0x4bf2ac: fn_004bf2ac(c); return true;
    case 0x4bf2c0: fn_004bf2c0(c); return true;
    case 0x4bf2cc: fn_004bf2cc(c); return true;
    case 0x4bf2d3: fn_004bf2d3(c); return true;
    case 0x4bf2d8: fn_004bf2d8(c); return true;
    case 0x4bf2da: fn_004bf2da(c); return true;
    case 0x4bf2f0: fn_004bf2f0(c); return true;
    case 0x4bf2f5: fn_004bf2f5(c); return true;
    case 0x4bf2f7: fn_004bf2f7(c); return true;
    case 0x4bf30a: fn_004bf30a(c); return true;
    case 0x4bf30f: fn_004bf30f(c); return true;
    case 0x4bf311: fn_004bf311(c); return true;
    case 0x4bf328: fn_004bf328(c); return true;
    case 0x4bf32d: fn_004bf32d(c); return true;
    case 0x4bf32f: fn_004bf32f(c); return true;
    case 0x4bf348: fn_004bf348(c); return true;
    case 0x4bf34c: fn_004bf34c(c); return true;
    case 0x4bf360: fn_004bf360(c); return true;
    case 0x4bf369: fn_004bf369(c); return true;
    case 0x4bf377: fn_004bf377(c); return true;
    case 0x4bf380: fn_004bf380(c); return true;
    case 0x4bf386: fn_004bf386(c); return true;
    case 0x4bf390: fn_004bf390(c); return true;
    case 0x4bf3c9: fn_004bf3c9(c); return true;
    case 0x4bf3e5: fn_004bf3e5(c); return true;
    case 0x4bf3ef: fn_004bf3ef(c); return true;
    case 0x4bf40a: fn_004bf40a(c); return true;
    case 0x4bf41c: fn_004bf41c(c); return true;
    case 0x4bf42d: fn_004bf42d(c); return true;
    case 0x4bf4b9: fn_004bf4b9(c); return true;
    case 0x4bf4d5: fn_004bf4d5(c); return true;
    case 0x4bf4e1: fn_004bf4e1(c); return true;
    case 0x4bf4f0: fn_004bf4f0(c); return true;
    case 0x4bf4fc: fn_004bf4fc(c); return true;
    case 0x4bf510: fn_004bf510(c); return true;
    case 0x4bf51c: fn_004bf51c(c); return true;
    case 0x4bf523: fn_004bf523(c); return true;
    case 0x4bf528: fn_004bf528(c); return true;
    case 0x4bf52a: fn_004bf52a(c); return true;
    case 0x4bf540: fn_004bf540(c); return true;
    case 0x4bf545: fn_004bf545(c); return true;
    case 0x4bf547: fn_004bf547(c); return true;
    case 0x4bf55a: fn_004bf55a(c); return true;
    case 0x4bf55f: fn_004bf55f(c); return true;
    case 0x4bf561: fn_004bf561(c); return true;
    case 0x4bf578: fn_004bf578(c); return true;
    case 0x4bf57d: fn_004bf57d(c); return true;
    case 0x4bf57f: fn_004bf57f(c); return true;
    case 0x4bf59a: fn_004bf59a(c); return true;
    case 0x4bf5a1: fn_004bf5a1(c); return true;
    case 0x4bf5b1: fn_004bf5b1(c); return true;
    case 0x4bf5c3: fn_004bf5c3(c); return true;
    case 0x4bf5ca: fn_004bf5ca(c); return true;
    case 0x4bf5d9: fn_004bf5d9(c); return true;
    case 0x4bf5e0: fn_004bf5e0(c); return true;
    case 0x4bf5e8: fn_004bf5e8(c); return true;
    case 0x4bf5ef: fn_004bf5ef(c); return true;
    case 0x4bf5f5: fn_004bf5f5(c); return true;
    case 0x4bf5f8: fn_004bf5f8(c); return true;
    case 0x4bf600: fn_004bf600(c); return true;
    case 0x4bf61c: fn_004bf61c(c); return true;
    case 0x4bf629: fn_004bf629(c); return true;
    case 0x4bf62f: fn_004bf62f(c); return true;
    case 0x4bf636: fn_004bf636(c); return true;
    case 0x4bf644: fn_004bf644(c); return true;
    case 0x4bf651: fn_004bf651(c); return true;
    case 0x4bf655: fn_004bf655(c); return true;
    case 0x4bf702: fn_004bf702(c); return true;
    case 0x4bf724: fn_004bf724(c); return true;
    case 0x4bf72b: fn_004bf72b(c); return true;
    case 0x4bf72f: fn_004bf72f(c); return true;
    case 0x4bf740: fn_004bf740(c); return true;
    case 0x4bf750: fn_004bf750(c); return true;
    case 0x4bf774: fn_004bf774(c); return true;
    case 0x4bf779: fn_004bf779(c); return true;
    case 0x4bf784: fn_004bf784(c); return true;
    case 0x4bf78f: fn_004bf78f(c); return true;
    case 0x4bf79a: fn_004bf79a(c); return true;
    case 0x4bf7a5: fn_004bf7a5(c); return true;
    case 0x4bf7aa: fn_004bf7aa(c); return true;
    case 0x4bf7b1: fn_004bf7b1(c); return true;
    case 0x4bf7b8: fn_004bf7b8(c); return true;
    case 0x4bf7c5: fn_004bf7c5(c); return true;
    case 0x4bf7d2: fn_004bf7d2(c); return true;
    case 0x4bf7d4: fn_004bf7d4(c); return true;
    case 0x4bf7e9: fn_004bf7e9(c); return true;
    case 0x4bf7ee: fn_004bf7ee(c); return true;
    case 0x4bf804: fn_004bf804(c); return true;
    case 0x4bf825: fn_004bf825(c); return true;
    case 0x4bf832: fn_004bf832(c); return true;
    case 0x4bf834: fn_004bf834(c); return true;
    case 0x4bf839: fn_004bf839(c); return true;
    case 0x4bf840: fn_004bf840(c); return true;
    case 0x4bf842: fn_004bf842(c); return true;
    case 0x4bf848: fn_004bf848(c); return true;
    case 0x4bf883: fn_004bf883(c); return true;
    case 0x4bf8a7: fn_004bf8a7(c); return true;
    case 0x4bf8c7: fn_004bf8c7(c); return true;
    case 0x4bf8e4: fn_004bf8e4(c); return true;
    case 0x4bf8ec: fn_004bf8ec(c); return true;
    case 0x4bf904: fn_004bf904(c); return true;
    case 0x4bf90e: fn_004bf90e(c); return true;
    case 0x4bf922: fn_004bf922(c); return true;
    case 0x4bf941: fn_004bf941(c); return true;
    case 0x4bf95c: fn_004bf95c(c); return true;
    case 0x4bf96c: fn_004bf96c(c); return true;
    case 0x4bf971: fn_004bf971(c); return true;
    case 0x4bf976: fn_004bf976(c); return true;
    case 0x4bf988: fn_004bf988(c); return true;
    case 0x4bf99b: fn_004bf99b(c); return true;
    case 0x4bf9a4: fn_004bf9a4(c); return true;
    case 0x4bf9ac: fn_004bf9ac(c); return true;
    case 0x4bf9b2: fn_004bf9b2(c); return true;
    case 0x4bf9b7: fn_004bf9b7(c); return true;
    case 0x4bf9c7: fn_004bf9c7(c); return true;
    case 0x4bf9de: fn_004bf9de(c); return true;
    case 0x4bf9e9: fn_004bf9e9(c); return true;
    case 0x4bf9f4: fn_004bf9f4(c); return true;
    case 0x4bf9fc: fn_004bf9fc(c); return true;
    case 0x4bfa03: fn_004bfa03(c); return true;
    case 0x4bfa08: fn_004bfa08(c); return true;
    case 0x4bfa0c: fn_004bfa0c(c); return true;
    case 0x4bfa0e: fn_004bfa0e(c); return true;
    case 0x4bfa15: fn_004bfa15(c); return true;
    case 0x4bfa1d: fn_004bfa1d(c); return true;
    case 0x4bfa24: fn_004bfa24(c); return true;
    case 0x4bfa29: fn_004bfa29(c); return true;
    case 0x4bfa2b: fn_004bfa2b(c); return true;
    case 0x4bfa2d: fn_004bfa2d(c); return true;
    case 0x4bfa39: fn_004bfa39(c); return true;
    case 0x4bfa3c: fn_004bfa3c(c); return true;
    case 0x4bfa4a: fn_004bfa4a(c); return true;
    case 0x4bfa50: fn_004bfa50(c); return true;
    case 0x4bfa63: fn_004bfa63(c); return true;
    case 0x4bfa68: fn_004bfa68(c); return true;
    case 0x4bfa82: fn_004bfa82(c); return true;
    case 0x4bfa9b: fn_004bfa9b(c); return true;
    case 0x4bfaa8: fn_004bfaa8(c); return true;
    case 0x4bfaaa: fn_004bfaaa(c); return true;
    case 0x4bfaaf: fn_004bfaaf(c); return true;
    case 0x4bfab6: fn_004bfab6(c); return true;
    case 0x4bfab8: fn_004bfab8(c); return true;
    case 0x4bfaba: fn_004bfaba(c); return true;
    case 0x4bfadc: fn_004bfadc(c); return true;
    case 0x4bfaf9: fn_004bfaf9(c); return true;
    case 0x4bfb16: fn_004bfb16(c); return true;
    case 0x4bfb1e: fn_004bfb1e(c); return true;
    case 0x4bfb36: fn_004bfb36(c); return true;
    case 0x4bfb48: fn_004bfb48(c); return true;
    case 0x4bfb5c: fn_004bfb5c(c); return true;
    case 0x4bfb63: fn_004bfb63(c); return true;
    case 0x4bfb6d: fn_004bfb6d(c); return true;
    case 0x4bfb72: fn_004bfb72(c); return true;
    case 0x4bfb82: fn_004bfb82(c); return true;
    case 0x4bfb96: fn_004bfb96(c); return true;
    case 0x4bfb9e: fn_004bfb9e(c); return true;
    case 0x4bfbc7: fn_004bfbc7(c); return true;
    case 0x4bfbca: fn_004bfbca(c); return true;
    case 0x4bfbd9: fn_004bfbd9(c); return true;
    case 0x4bfbe0: fn_004bfbe0(c); return true;
    case 0x4bfbfa: fn_004bfbfa(c); return true;
    case 0x4bfc0f: fn_004bfc0f(c); return true;
    case 0x4bfc14: fn_004bfc14(c); return true;
    case 0x4bfc16: fn_004bfc16(c); return true;
    case 0x4bfc2b: fn_004bfc2b(c); return true;
    case 0x4bfc32: fn_004bfc32(c); return true;
    case 0x4bfc45: fn_004bfc45(c); return true;
    case 0x4bfc4e: fn_004bfc4e(c); return true;
    case 0x4bfc55: fn_004bfc55(c); return true;
    case 0x4bfc5b: fn_004bfc5b(c); return true;
    case 0x4bfc5f: fn_004bfc5f(c); return true;
    case 0x4bfc6a: fn_004bfc6a(c); return true;
    case 0x4bfc83: fn_004bfc83(c); return true;
    case 0x4bfc8f: fn_004bfc8f(c); return true;
    case 0x4bfca0: fn_004bfca0(c); return true;
    case 0x4bfca5: fn_004bfca5(c); return true;
    case 0x4bfca7: fn_004bfca7(c); return true;
    case 0x4bfcb0: fn_004bfcb0(c); return true;
    case 0x4bfcb4: fn_004bfcb4(c); return true;
    case 0x4bfccb: fn_004bfccb(c); return true;
    case 0x4bfcce: fn_004bfcce(c); return true;
    case 0x4bfcd8: fn_004bfcd8(c); return true;
    case 0x4bfcf5: fn_004bfcf5(c); return true;
    case 0x4bfcf9: fn_004bfcf9(c); return true;
    case 0x4bfcfe: fn_004bfcfe(c); return true;
    case 0x4bfd03: fn_004bfd03(c); return true;
    case 0x4bfd0f: fn_004bfd0f(c); return true;
    case 0x4bfd20: fn_004bfd20(c); return true;
    case 0x4bfd30: fn_004bfd30(c); return true;
    case 0x4bfd40: fn_004bfd40(c); return true;
    case 0x4bfd4b: fn_004bfd4b(c); return true;
    case 0x4bfd55: fn_004bfd55(c); return true;
    case 0x4bfd59: fn_004bfd59(c); return true;
    case 0x4bfd5d: fn_004bfd5d(c); return true;
    case 0x4bfd65: fn_004bfd65(c); return true;
    case 0x4bfd6c: fn_004bfd6c(c); return true;
    case 0x4bfd90: fn_004bfd90(c); return true;
    case 0x4bfd9b: fn_004bfd9b(c); return true;
    case 0x4bfda5: fn_004bfda5(c); return true;
    case 0x4bfda9: fn_004bfda9(c); return true;
    case 0x4bfdad: fn_004bfdad(c); return true;
    case 0x4bfdb5: fn_004bfdb5(c); return true;
    case 0x4bfdbc: fn_004bfdbc(c); return true;
    case 0x4bfdc4: fn_004bfdc4(c); return true;
    case 0x4bfdd0: fn_004bfdd0(c); return true;
    case 0x4bfdec: fn_004bfdec(c); return true;
    case 0x4bfdf5: fn_004bfdf5(c); return true;
    case 0x4bfe00: fn_004bfe00(c); return true;
    case 0x4bfe08: fn_004bfe08(c); return true;
    case 0x4bfe25: fn_004bfe25(c); return true;
    case 0x4bfe2c: fn_004bfe2c(c); return true;
    case 0x4bfe31: fn_004bfe31(c); return true;
    case 0x4bfe3b: fn_004bfe3b(c); return true;
    case 0x4bfe42: fn_004bfe42(c); return true;
    case 0x4bfe43: fn_004bfe43(c); return true;
    case 0x4bfe50: fn_004bfe50(c); return true;
    case 0x4bfe6c: fn_004bfe6c(c); return true;
    case 0x4bfe75: fn_004bfe75(c); return true;
    case 0x4bfe7d: fn_004bfe7d(c); return true;
    case 0x4bfe81: fn_004bfe81(c); return true;
    case 0x4bfe88: fn_004bfe88(c); return true;
    case 0x4bfe9b: fn_004bfe9b(c); return true;
    case 0x4bfea4: fn_004bfea4(c); return true;
    case 0x4bfeac: fn_004bfeac(c); return true;
    case 0x4bfeb6: fn_004bfeb6(c); return true;
    case 0x4bfeba: fn_004bfeba(c); return true;
    case 0x4bfec0: fn_004bfec0(c); return true;
    case 0x4bfeca: fn_004bfeca(c); return true;
    case 0x4bfece: fn_004bfece(c); return true;
    case 0x4bfed2: fn_004bfed2(c); return true;
    case 0x4bfee0: fn_004bfee0(c); return true;
    case 0x4bfef2: fn_004bfef2(c); return true;
    case 0x4bff01: fn_004bff01(c); return true;
    case 0x4bff08: fn_004bff08(c); return true;
    case 0x4bff11: fn_004bff11(c); return true;
    case 0x4bff20: fn_004bff20(c); return true;
    case 0x4bff2b: fn_004bff2b(c); return true;
    case 0x4bff46: fn_004bff46(c); return true;
    case 0x4bff4f: fn_004bff4f(c); return true;
    case 0x4bff56: fn_004bff56(c); return true;
    case 0x4bff64: fn_004bff64(c); return true;
    case 0x4bff74: fn_004bff74(c); return true;
    case 0x4bff7b: fn_004bff7b(c); return true;
    case 0x4bff87: fn_004bff87(c); return true;
    case 0x4bff8c: fn_004bff8c(c); return true;
    case 0x4bff93: fn_004bff93(c); return true;
    case 0x4bffa3: fn_004bffa3(c); return true;
    case 0x4bffa8: fn_004bffa8(c); return true;
    case 0x4bffb0: fn_004bffb0(c); return true;
    case 0x4bffb7: fn_004bffb7(c); return true;
    case 0x4bffbf: fn_004bffbf(c); return true;
    case 0x4bffc8: fn_004bffc8(c); return true;
    case 0x4bffca: fn_004bffca(c); return true;
    case 0x4bffd0: fn_004bffd0(c); return true;
    case 0x4bffe2: fn_004bffe2(c); return true;
    case 0x4bffe6: fn_004bffe6(c); return true;
    case 0x4bfff2: fn_004bfff2(c); return true;
    case 0x4bfffa: fn_004bfffa(c); return true;
    default: return false;
    }
}
